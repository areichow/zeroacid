#include "engine_parameters.h"
#include "json_evented.h"
#include "original_drumvoices.h"
#include "cr78.h"
#include "sd606_params.h"
#include "w8_params.h"
extern "C" {
#include "9w9_engine.h"
}
#include "9w9_pots.h"
#include "9w9_params.h"

#include <algorithm>
#include <cstring>
#include <deque>
#include <memory>
#include <set>
#include <string_view>

namespace {
struct ChainParameter {
  std::string key;
  std::vector<std::string> options;
};

class ChainObserver : public JsonObserver {
public:
  std::vector<ChainParameter> parameters;
  void onObjectStart() override { ++objects_; }
  void onObjectEnd() override {
    if (--objects_ == 0 && !parameter_.key.empty()) {
      parameters.push_back(std::move(parameter_));
      parameter_ = {};
    }
  }
  void onArrayStart() override { inOptions_ = objects_ == 1 && property_ == "options"; }
  void onArrayEnd() override { inOptions_ = false; }
  void onNumber(int) override {}
  void onNumber(double) override {}
  void onBool(bool) override {}
  void onNull() override {}
  void onString(const std::string& value) override {
    if (inOptions_) parameter_.options.push_back(value);
    else if (objects_ == 1 && property_ == "key") parameter_.key = value;
  }
  void onObjectKey(const std::string& key) override { property_ = key; }
  void onObjectValueStart() override {}
  void onObjectValueEnd() override {}
private:
  ChainParameter parameter_;
  std::string property_;
  int objects_ = 0;
  bool inOptions_ = false;
};

struct Group {
  const char* prefix;
  const char* id;
  const char* title;
  ParameterScope scope;
};

constexpr Group master{"", "master", "Kit Master", ParameterScope::Master};
constexpr Group reverb{"rev", "reverb", "Kit Reverb", ParameterScope::Effect};
constexpr Group delay{"dly", "delay", "Kit Delay", ParameterScope::Effect};
constexpr Group kick{"bd", "kick", "Kick", ParameterScope::Voice};
constexpr Group snare{"sd", "snare", "Snare", ParameterScope::Voice};
constexpr Group closed{"ch", "closed-hat", "Closed Hat", ParameterScope::Voice};
constexpr Group open{"oh", "open-hat", "Open Hat", ParameterScope::Voice};
constexpr Group low{"lt", "low-tom", "Low Tom", ParameterScope::Voice};
constexpr Group mid{"mt", "mid-tom", "Mid Tom", ParameterScope::Voice};
constexpr Group high{"ht", "high-tom", "High Tom", ParameterScope::Voice};
constexpr Group cymbal{"cy", "cymbal", "Cymbal", ParameterScope::Voice};
constexpr Group rim{"rs", "rim", "Rim", ParameterScope::Voice};
constexpr Group clap{"cp", "clap", "Clap", ParameterScope::Voice};
constexpr Group closed9{"chh", closed.id, closed.title, closed.scope};
constexpr Group open9{"ohh", open.id, open.title, open.scope};
constexpr Group clap9{"hc", clap.id, clap.title, clap.scope};

const char* labelFor(std::string_view key) {
  static constexpr std::pair<std::string_view, const char*> labels[] = {
      {"tune", "Tune"}, {"tune2", "Second tune"}, {"decay", "Decay"},
      {"attack", "Attack"}, {"drive", "Drive"}, {"dist_type", "Distortion type"},
      {"level", "Level"}, {"snappy", "Snappy"}, {"tone", "Tone"}, {"noise", "Noise"},
      {"rev", "Reverb send"}, {"dly", "Delay send"}, {"choke", "Choke"},
      {"time", "Time"}, {"hpf", "High-pass"}, {"fdbk", "Feedback"},
      {"master_dist", "Distortion type"}, {"master_drive", "Drive"},
      {"comp", "Compression"}, {"master_comp", "Compression"}, {"volume", "Volume"},
      {"vel_depth", "Velocity depth"}, {"accent", "Accent"}, {"pitch", "Pitch"},
      {"sweep_depth", "Sweep depth"}, {"sweep_time", "Sweep time"},
      {"pitch_mod", "Pitch modulation"}, {"click_tone", "Click tone"},
      {"osc2_mix", "Second oscillator"}, {"noise_decay", "Noise decay"},
      {"noise_hp", "Noise high-pass"}, {"spread", "Spread"}, {"tone_decay", "Tone decay"},
      {"tail", "Tail level"}, {"saturation", "Drive"}, {"res", "Resonance"}
  };
  for (const auto& entry : labels) if (entry.first == key) return entry.second;
  return nullptr;
}

struct Catalog {
  std::set<std::string> strings;
  std::deque<std::vector<const char*>> choices;
  std::vector<EngineParameter> descriptors;

  const char* keep(const std::string& str) { return strings.insert(str).first->c_str(); }

  void add(int id, const Group& group, const char* key, Parameter control,
           int nativeHandle = 0, float rawDefault = 0) {
    descriptors.push_back({std::string(drumParameterEngineKey(id)) + "/" + group.id + "/" + key,
                           keep(key), id, group.scope, group.title, control, true,
                           nativeHandle, rawDefault});
  }

  template <typename Pots, typename Enums, size_t N>
  void addTables(int id, const char* json, const Pots& pots, const Enums& enums,
                 const Group (&groups)[N]) {
    ChainObserver chain;
    JsonVisitor().parse(std::string(json), chain);
    for (const auto& pot : pots) {
      const auto it = std::find_if(chain.parameters.begin(), chain.parameters.end(),
                                  [&](const auto& entry) { return entry.key == pot.key; });
      if (it == chain.parameters.end()) chain.parameters.push_back({pot.key, {}});
    }
    for (const auto& group : groups) {
      for (const auto& entry : chain.parameters) {
        for (size_t slot = 0; slot < std::size(pots); ++slot) {
          if (entry.key != pots[slot].key) continue;
          if (auto label = groupLabel(entry.key, group))
            add(id, group, pots[slot].key, Parameter(label, "", 0, 127, pots[slot].def, 1),
                static_cast<int>(slot));
          break;
        }
        for (size_t slot = 0; slot < std::size(enums); ++slot) {
          if (entry.key != enums[slot].key) continue;
          if (auto label = groupLabel(entry.key, group)) {
            if (static_cast<int>(entry.options.size()) == enums[slot].count)
              addEnum(id, group, entry, label, enums[slot].def, -1 - static_cast<int>(slot));
          }
          break;
        }
      }
    }
  }

  static const char* groupLabel(std::string_view key, const Group& group) {
    if (group.scope == ParameterScope::Master) {
      if (key == "master_dist" || key == "master_drive" || key == "comp" ||
          key == "master_comp" || key == "volume" || key == "accent" || key == "vel_depth")
        return labelFor(key);
      return nullptr;
    }
    if ((key == "hh_choke") && std::string_view(group.id) == closed.id) return "Choke";
    const auto prefix = std::string_view(group.prefix);
    if (key.size() <= prefix.size() || key.substr(0, prefix.size()) != prefix ||
        key[prefix.size()] != '_') return nullptr;
    key.remove_prefix(prefix.size() + 1);
    if (key.substr(0, 2) == "c_") key.remove_prefix(2);
    if (key == "volume" && group.scope == ParameterScope::Voice) return "Level";
    if (key == "pitch" && group.scope == ParameterScope::Voice) return "Pitch";
    return labelFor(key);
  }

  void addEnum(int id, const Group& group, const ChainParameter& entry, const char* label,
               int initial, int nativeHandle, float rawDefault = 0) {
    auto& options = choices.emplace_back();
    for (const auto& choice : entry.options) options.push_back(keep(choice));
    add(id, group, entry.key.c_str(), Parameter(label, "", options.data(), options.size(), initial),
        nativeHandle, rawDefault);
  }

  void add9W9() {
    constexpr Group groups[] = {master, reverb, delay, kick, snare, closed9, open9, mid, high, rim, clap9};
    auto factory = std::make_unique<w9_engine_t>();
    w9_engine_init(factory.get(), 44100, nullptr);
    ChainObserver chain;
    JsonVisitor().parse(std::string(w9_chain_params_json), chain);
    for (const auto& pot : g_w9_pots) {
      const auto it = std::find_if(chain.parameters.begin(), chain.parameters.end(),
                                  [&](const auto& entry) { return entry.key == pot.key; });
      if (it == chain.parameters.end()) chain.parameters.push_back({pot.key, {}});
    }
    for (const auto& group : groups) {
      for (const auto& entry : chain.parameters) {
        const char* label = groupLabel(entry.key, group);
        if (!label) continue;
        const char* key = entry.key.c_str();
        const int handle = w9_engine_control_handle(key);
        float raw = 0, position = 0;
        if (handle < 0 || !w9_engine_get_raw(factory.get(), key, &raw) ||
            !w9_engine_get_param(factory.get(), key, &position) ||
            !w9_engine_set_param(factory.get(), key, position)) continue;
        if (!entry.options.empty())
          addEnum(7, group, entry, label, static_cast<int>(position), handle, raw);
        else
          add(7, group, key, Parameter(label, "", 0, 127, position, 1), handle, raw);
      }
    }
    w9_engine_free(factory.get());
  }

  Catalog() {
    constexpr Group groups606[] = {master, reverb, delay, kick, snare, closed, open, low, high, cymbal, clap};
    constexpr Group groups808[] = {master, reverb, delay, kick, snare, closed, open, mid, high, rim, clap};
    const auto addNative = [&](int id, const DrumSynthVoice& voice) {
      const auto& param = voice.parameter(DrumParamId::MainVolume);
      add(id, master, "volume", Parameter("Volume", "", param.min(), param.max(), param.value(), param.step()));
    };
    addNative(0, OriginalTR808DrumSynthVoice(44100));
    addNative(1, TR909DrumSynthVoice(44100));
    addNative(2, OriginalTR606DrumSynthVoice(44100));
    addNative(3, TR808DrumSynthVoice(44100, TR808DrumSynthVoice::Clap::Early));
    addNative(4, CR78DrumSynthVoice(44100));
    addTables(5, sd606_chain_params_json, g_sd606_pots, g_sd606_enums, groups606);
    addTables(6, w8_chain_params_json, g_w8_pots, g_w8_enums, groups808);
    add9W9();
  }
};
}

const char* drumParameterEngineKey(int engine) {
  static constexpr const char* keys[] = {"808", "909", "606", "808-early", "cr-78", "6w6", "8w8", "9w9"};
  return keys[engine];
}

const std::vector<EngineParameter>& kitParameters() {
  static const Catalog catalog;
  return catalog.descriptors;
}

ParameterRange kitParameterRange(int engine) {
  static const auto ranges = [] {
    std::array<ParameterRange, 8> result{};
    const auto& catalog = kitParameters();
    int handle = 0;
    for (int id = 0; id < 8; ++id) {
      result[id].first = handle;
      while (handle < static_cast<int>(catalog.size()) && catalog[handle].engine == id) ++handle;
      result[id].last = handle;
    }
    return result;
  }();
  return ranges[engine];
}

int kitParameterHandle(const std::string& key) {
  const auto& catalog = kitParameters();
  for (size_t i = 0; i < catalog.size(); ++i)
    if (catalog[i].key == key) return static_cast<int>(i);
  return -1;
}

const EngineParameter& synthParameterDescriptor(TB303ParamId id) {
  static const auto catalog = [] {
    const TB303Voice factory(44100);
    constexpr const char* labels[] = {"Cutoff", "Resonance", "Env amount", "Env decay",
                                      "Oscillator", "Filter type", "Volume", "Delay", "Distortion"};
    constexpr const char* groups[] = {"Filter", "Filter", "Filter", "Filter", "Oscillator", "Filter", "Output", "Effects", "Effects"};
    std::array<EngineParameter, static_cast<int>(TB303ParamId::Count)> result;
    for (size_t i = 0; i < result.size(); ++i) {
      const bool effect = i >= static_cast<int>(TB303ParamId::Delay);
      const auto id = static_cast<TB303ParamId>(i);
      const char* key = synthParameterKey(id);
      result[i] = {key, std::strrchr(key, '/') + 1, 0,
                   effect ? ParameterScope::Effect : ParameterScope::Track, groups[i], factory.parameter(id).withLabel(labels[i]), true, static_cast<int>(i)};
    }
    return result;
  }();
  return catalog[static_cast<int>(id)];
}
