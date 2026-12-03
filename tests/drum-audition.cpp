// SPDX-License-Identifier: MIT
#include "miniacid_engine.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <vector>

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    const std::string folder = argv[1];
    for (const auto& kit : MiniAcid(44100, nullptr).getAvailableDrumEngines()) {
        const auto render = [&](int lane, bool accent, bool fill) {
            std::srand(78);
            MiniAcid engine(44100, nullptr);
            engine.init();
            engine.setDrumEngine(kit);
            engine.setParameter(MiniAcidParamId::DrumVolume, 1);
            engine.setExternalMonitor(true);
            const int frames = lane >= 0 ? 88200 : 4 * 44100 + 22050;
            std::vector<int16_t> pcm(frames);
            if (lane >= 0) {
                engine.triggerExternalDrum(lane, accent);
                engine.generateAudioBuffer(pcm.data(), pcm.size());
            } else {
                for (int step = 0; step < 32; ++step) {
                    const int pos = step % 16;
                    const bool strong = pos % 4 == 0;
                    if (fill && kit == "CR-78") {
                        if (pos % 4 == 0) engine.triggerExternalDrum(6, strong);
                        if (pos % 4 == 1) engine.triggerExternalDrum(4, false);
                        if (pos % 4 == 2) engine.triggerExternalDrum(5, pos == 14);
                        if (pos % 4 == 3) engine.triggerExternalDrum(7, false);
                    } else if (fill) {
                        if (pos == 0 || pos == 3 || pos == 7 || pos == 10)
                            engine.triggerExternalDrum(0, strong);
                        if (pos == 4 || pos == 12) engine.triggerExternalDrum(1, true);
                        engine.triggerExternalDrum(pos == 6 || pos == 14 ? 3 : 2, strong);
                        if (pos == 12) engine.triggerExternalDrum(7, true);
                        if (pos == 13 || pos == 15) engine.triggerExternalDrum(pos == 13 ? 4 : 5, false);
                        if (pos == 3) engine.triggerExternalDrum(6, false);
                    } else {
                        if (pos == 0 || pos == 7 || pos == 10) engine.triggerExternalDrum(0, strong);
                        if (pos == 4 || pos == 12) engine.triggerExternalDrum(1, strong);
                        if (pos % 2 == 0) engine.triggerExternalDrum(pos == 6 || pos == 14 ? 3 : 2, strong);
                        if (pos == 12) engine.triggerExternalDrum(7, true);
                        if (pos == 13 || pos == 15) engine.triggerExternalDrum(pos == 13 ? 4 : 5, false);
                        if (pos == 3) engine.triggerExternalDrum(6, false);
                    }
                    const int start = step * 44100 / 8;
                    const int end = (step + 1) * 44100 / 8;
                    if (fill && kit != "CR-78" && (pos == 3 || pos == 11)) {
                        const int middle = (start + end) / 2;
                        engine.generateAudioBuffer(pcm.data() + start, middle - start);
                        engine.triggerExternalDrum(0, true);
                        engine.generateAudioBuffer(pcm.data() + middle, end - middle);
                    } else {
                        engine.generateAudioBuffer(pcm.data() + start, end - start);
                    }
                }
                engine.generateAudioBuffer(pcm.data() + 176400, 22050);
            }
            const auto name = folder + "/" + kit + "-" +
                (lane < 0 ? (fill ? (kit == "CR-78" ? "fill" : "busy") : "groove") : std::to_string(lane) + (accent ? "-a" : "-n")) + ".pcm";
            FILE* file = std::fopen(name.c_str(), "wb");
            if (!file) std::exit(3);
            const auto count = std::fwrite(pcm.data(), sizeof(int16_t), pcm.size(), file);
            if (std::fclose(file) || count != pcm.size()) std::exit(4);
        };
        for (int lane = 0; lane < 8; ++lane) {
            render(lane, false, false);
            render(lane, true, false);
        }
        render(-1, false, false);
        render(-1, false, true);
    }
}
