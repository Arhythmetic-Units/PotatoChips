// YM2612 integer render regression.
// Copyright (c) 2026 Christian Kauten. MIT license; see docs/licenses/MIT-TESTS.txt.
#include "catch_amalgamated.hpp"
#include "dsp/yamaha_ym2612/feedback_operator.hpp"
#include "dsp/yamaha_ym2612/voice4op.hpp"

namespace {
using YamahaYM2612::FeedbackOperator;
using YamahaYM2612::Voice4Op;

/// Compare integer samples before Rack clipping or voltage conversion.
template<typename Sink>
void render(float rate, Sink emit) {
    for (int algorithm = 0; algorithm < 8; ++algorithm) {
        for (int feedback = 0; feedback < 8; ++feedback) {
            Voice4Op voice(rate);
            FeedbackOperator single(rate);
            voice.set_algorithm(algorithm);
            voice.set_feedback(feedback);
            single.set_feedback(feedback);
            voice.set_lfo(feedback);
            single.set_lfo(algorithm);
            single.set_attack_rate(28);
            single.set_decay_rate(21);
            single.set_sustain_level(7);
            single.set_sustain_rate(18);
            single.set_release_rate(12);
            single.set_multiplier(algorithm);
            single.set_detune(feedback);
            single.set_am_sensitivity(algorithm);
            single.set_fm_sensitivity(feedback);
            single.set_ssg_enabled(algorithm & 1);
            for (int i = 0; i < 4; ++i) {
                voice.set_attack_rate(i, 31 - i);
                voice.set_decay_rate(i, 24 - i);
                voice.set_total_level(i, i * 3);
                voice.set_sustain_level(i, 5 + i);
                voice.set_sustain_rate(i, 12 + i);
                voice.set_release_rate(i, 15 - i);
                voice.set_rate_scale(i, i);
                voice.set_multiplier(i, i + 1);
                voice.set_detune(i, feedback + i);
                voice.set_am_sensitivity(i, i);
                voice.set_fm_sensitivity(i, algorithm + i);
                voice.set_ssg_enabled(i, i & 1);
            }
            for (int n = 0; n < 4096; ++n) {
                const bool soft = n >= 2048;
                for (int i = 0; i < 4; ++i) {
                    voice.set_frequency(i, (110 + 97 * i) * (1 << (n / 1024)));
                    voice.set_gate(i, (n + i * 59) % 997 < 900, soft);
                }
                single.set_frequency(n < 2048 ? 261.625f : 1750.f);
                single.set_gate(n % 953 < 850, soft);
                if (n == 3072) voice.set_algorithm(algorithm ^ 3);
                emit(voice.step(), single.step((n * 31 % 16385) - 8192));
            }
        }
    }
}
}  // namespace

TEST_CASE("YM2612 routing, feedback and modulation preserve pre-rebuild samples") {
    // Integer stream checksums recorded at 57a01ed6, before clipping.
    struct Reference {
        float rate;
        uint64_t voice;
        uint64_t single;
    };
    const Reference references[] = {
        {44100, 5202008253389267326ULL, 2373131946228588564ULL},
        {48000, 1143888776421694290ULL, 688452788396415646ULL},
        {96000, 16130632650034101505ULL, 13053355940337000449ULL}
    };
    for (const auto& reference : references) {
        CAPTURE(reference.rate);
        uint64_t voice = 0;
        uint64_t single = 0;
        render(reference.rate, [&](int16_t a, int16_t b) {
            voice = voice * 65599 + static_cast<uint16_t>(a);
            single = single * 65599 + static_cast<uint16_t>(b);
        });
        CHECK(voice == reference.voice);
        CHECK(single == reference.single);
    }
}
