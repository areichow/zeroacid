#include "engine_parameters.h"
#include "sd606_params.h"

const std::vector<EngineParameter>& kitParameters() {
  static const std::vector<EngineParameter> catalog = [] {
    for (const auto& pot : g_sd606_pots) {
      if (std::string(pot.key) == "bd_decay") {
        return std::vector<EngineParameter>{{"6w6/kick/bd_decay", pot.key, 5,
            ParameterScope::Voice, "Kick", Parameter("Decay", "", 0, 127, pot.def, 1)}};
      }
    }
    return std::vector<EngineParameter>{};
  }();
  return catalog;
}

int kitParameterHandle(const std::string& key) {
  const auto& catalog = kitParameters();
  for (size_t i = 0; i < catalog.size(); ++i) {
    if (catalog[i].key == key) return static_cast<int>(i);
  }
  return -1;
}

const EngineParameter& synthParameterDescriptor(TB303ParamId id) {
  static const TB303Voice factory(44100);
  static const EngineParameter cutoff{"303/track/cutoff", "cutoff", 0,
      ParameterScope::Track, "Filter", factory.parameter(TB303ParamId::Cutoff)};
  (void)id;
  return cutoff;
}
