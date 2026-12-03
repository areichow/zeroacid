// SPDX-License-Identifier: MIT
#include "miniacid_engine.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>

namespace {

class FixtureStorage final : public SceneStorage {
public:
    explicit FixtureStorage(const char* path) : path_(path) {}

    void initializeStorage() override {}
    bool readScene(std::string& out) override {
        std::ifstream file(path_);
        if (!file) return false;
        out.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
        return true;
    }
    bool readScene(SceneManager& manager) override {
        std::string json;
        if (!readScene(json) || !manager.loadScene(json)) {
            std::fprintf(stderr, "Could not load ADV fixture %s\n", path_);
            std::exit(1);
        }
        return true;
    }
    bool writeScene(const std::string&) override { return false; }
    bool writeScene(const SceneManager&) override { return false; }
    std::vector<std::string> getAvailableSceneNames() const override { return {}; }
    std::string getCurrentSceneName() const override { return {}; }
    bool setCurrentSceneName(const std::string&) override { return false; }

private:
    const char* path_;
};

bool write_fixture(const char* path) {
    SceneManager scene;
    scene.loadDefaultScene();
    scene.setBpm(120);
    scene.setSynthDelayEnabled(0, true);
    scene.setSynthStep(0, 1, 60, true, false);
    scene.setDrumReverbMix(0.5f);
    scene.setDrumReverbDecay(0.6f);
    auto& lane = scene.editCurrentSynthPattern(0).automation[static_cast<int>(TB303ParamId::Cutoff)];
    if (!lane.ensureCapacity(3)) return false;
    lane.enabled = true;
    lane.nodeCount = 3;
    lane.nodes()[0] = {0, 24};
    lane.nodes()[1] = {8, 96};
    lane.nodes()[2] = {16, 24};
    std::ofstream file(path);
    file << scene.dumpCurrentScene();
    return bool(file);
}

void measure_scene(const char* path) {
    FixtureStorage storage(path);
    MiniAcid engine(SAMPLE_RATE, &storage);
    engine.init();
    engine.start();
    const auto cutoff = [&] { return engine.parameter303(TB303ParamId::Cutoff).value(); };
    float last_cutoff = cutoff();
    int step = -1;
    int peak_frame = -1;
    float peak_cutoff = 0;
    int64_t energy = 0;
    int frames = 0;
    for (; frames <= SAMPLE_RATE * 3; ++frames) {
        int16_t sample;
        engine.generateAudioBuffer(&sample, 1);
        const int next_step = engine.currentStep();
        if (step == 15 && next_step == 0) break;
        step = next_step;
        energy += int64_t(sample) * sample;
        const float value = cutoff();
        if (value != last_cutoff) {
            if (peak_frame < 0) std::printf("automation_first_s %.9f\n", double(frames) / SAMPLE_RATE);
            if (value > peak_cutoff) {
                peak_cutoff = value;
                peak_frame = frames;
            }
            last_cutoff = value;
        }
    }
    std::printf("loop_s %.9f\nautomation_peak_s %.9f\nautomation_peak_hz %.5f\nscene_rms %.5f\n",
                double(frames) / SAMPLE_RATE, double(peak_frame) / SAMPLE_RATE,
                peak_cutoff, std::sqrt(double(energy) / frames));
}

void measure_kick() {
    TR808DrumSynthVoice kick(SAMPLE_RATE);
    kick.triggerKick(false);
    constexpr int window = SAMPLE_RATE / 100;
    double rms[100]{}, peak = 0;
    for (double& block : rms) {
        for (int i = 0; i < window; ++i) {
            const auto sample = kick.processKick();
            block += sample * sample;
        }
        if (block > peak) peak = block;
    }
    int last = 0;
    for (int i = 0; i < 100; ++i)
        if (rms[i] > peak * .01) last = i;
    std::printf("kick_s %.9f\n", double(last) / 100);
}

void measure_voice() {
    TB303Voice voice(SAMPLE_RATE);
    // Measure the rising edges of a square through the high-pass filter, so
    // resonant ripples in the low-pass output don't count as oscillator cycles.
    voice.setParameter(TB303ParamId::Oscillator, 1);
    voice.setParameter(TB303ParamId::FilterType, 2);
    voice.setParameter(TB303ParamId::Cutoff, 700);
    voice.setParameter(TB303ParamId::Resonance, 0.05f);
    voice.setParameter(TB303ParamId::EnvAmount, 0);
    voice.startNote(220, false, false);
    const int slide_frame = SAMPLE_RATE / 4;
    double a = -1;
    double b = -1;
    int cycles = 0;
    double slide90 = -1;
    double last_edge = -1;
    float previous = 0;
    for (int i = 0; i < SAMPLE_RATE / 2; ++i) {
        if (i == slide_frame) voice.startNote(440, false, true);
        const float sample = voice.process();
        if (sample - previous > 0.35f) {
            const double edge = i;
            if (i > SAMPLE_RATE / 16 && i < slide_frame) {
                if (a < 0) a = edge;
                else ++cycles;
                b = edge;
            }
            if (last_edge >= slide_frame && slide90 < 0 && SAMPLE_RATE / (edge - last_edge) >= 418) {
                slide90 = (edge - slide_frame) / SAMPLE_RATE;
            }
            last_edge = edge;
        }
        previous = sample;
    }
    std::printf("pitch_hz %.6f\nslide_s %.9f\n", cycles * SAMPLE_RATE / (b - a), slide90);
}

void measure_effects() {
    TempoDelay delay(SAMPLE_RATE);
    delay.setBpm(120);
    delay.setBeats(0.5);
    delay.setMix(1);
    delay.setEnabled(true);
    DrumReverb reverb;
    reverb.setSampleRate(SAMPLE_RATE);
    reverb.setMix(1);
    reverb.setDecay(0.6f);
    int first_echo = -1;
    int first_reflection = -1;
    for (int i = 0; i < SAMPLE_RATE; ++i) {
        const float impulse = i == 0 ? 1.0f : 0.0f;
        const float echoed = delay.process(impulse);
        const float reverbed = reverb.process(impulse);
        if (i && first_echo < 0 && std::abs(echoed) > 1e-5f) first_echo = i;
        if (i && first_reflection < 0 && std::abs(reverbed) > 1e-5f) first_reflection = i;
    }
    std::printf("echo_s %.9f\nreflection_s %.9f\n",
                double(first_echo) / SAMPLE_RATE, double(first_reflection) / SAMPLE_RATE);
}

} // namespace

int main(int argc, char** argv) {
    if (argc == 3 && std::string(argv[1]) == "--fixture") return write_fixture(argv[2]) ? 0 : 1;
    if (argc != 2) return 2;
    measure_scene(argv[1]);
    measure_kick();
    measure_voice();
    measure_effects();
}
