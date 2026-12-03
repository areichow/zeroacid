// SPDX-License-Identifier: MIT
#include "midi_input.h"
#include "midi_timeline.h"

#include <cassert>
#include <vector>

int main() {
    model::MidiParser parser;
    std::vector<model::MidiMessage> messages;
    for (const uint8_t byte : {0x90, 60, 96, 0xf8, 61, 97, 0xf0, 1, 2, 0xf7, 62, 98, 0x80, 61, 0})
        parser.byte(byte, [&](auto message) { messages.push_back(message); });
    assert(messages.size() == 3);
    assert(messages[1].status == 0x90 && messages[1].first == 61 && messages[1].second == 97);
    assert(messages[2].status == 0x80 && messages[2].first == 61);

    MiniAcid engine(44100, nullptr);
    engine.init();
    model::ExternalSettings settings;
    model::MidiInput input;
    const auto initial = model::synth_controls(engine);
    input.receive(engine, settings, {0xb2, 70, 127});
    assert(model::synth_controls(engine) == initial);
    for (const auto cc : model::synth_cc) {
        input.receive(engine, settings, {0xb0, cc, 127});
        input.receive(engine, settings, {0xb1, cc, 0});
    }
    const auto endpoints = model::synth_controls(engine);
    for (const auto value : endpoints[0]) assert(value == 127);
    for (const auto value : endpoints[1]) assert(value == 0);
    assert(engine.parameter303(TB303ParamId::Oscillator, 0).value() == 5);
    assert(engine.parameter303(TB303ParamId::FilterType, 0).value() == 3);
    input.receive(engine, settings, {0x90, 65, 110});
    input.receive(engine, settings, {0xb0, 120, 0});
    input.panic(engine);
    assert(!engine.isPlaying());

    model::MidiTimeline sequence;
    model::MidiStep audible{};
    sequence.transport(true);
    sequence.push({512, {60, -1}});
    sequence.presented.store(511);
    assert(!sequence.pop(audible));
    sequence.presented.store(512);
    assert(sequence.pop(audible) && audible.note[0] == 60);
    sequence.push({513, {61, -1}});
    sequence.transport(false);
    sequence.transport(true);
    sequence.presented.store(514);
    assert(!sequence.pop(audible));
    for (int i = 0; i < 129; ++i) sequence.push({515, {62, -1}});
    assert(sequence.overflow.load());
}
