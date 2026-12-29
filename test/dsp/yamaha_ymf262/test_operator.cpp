// OPL3 modulator and sample-rate conversion checks.
#define CATCH_CONFIG_PREFIX_ALL
#include "catch_amalgamated.hpp"
#include "dsp/yamaha_ymf262/voice.hpp"
#include <set>
using namespace YamahaYMF262;

namespace {
void start(Voice& v, int wave = 0, int mult = 1, int fb = 0, Mode mode = SINGLE) {
    v.reset(mode);
    v.write(0xc0, 17 + 2 * fb);
    v.write(0x20, 32 + mult);
    v.write(0x60, 240);
    v.write(0x80, 15);
    v.write(0xe0, wave);
    v.write(0xa0, pitch(0) & 255);
    v.write(0xb0, pitch(0) >> 8);
    v.prepare();
    v.key(32);
}
}  // namespace

CATCH_TEST_CASE("Zero PM matches the additive channel with only its modulator keyed audibly") {
    for (int fb = 0; fb < 8; ++fb) {
        Voice single, ref;
        start(single, 0, 1, fb);
        start(ref, 0, 1, fb, TWO);
        for (int i = 0; i < 4096; ++i) {
            if (i == 2048) {
                single.key(0);
                ref.key(0);
            }
            CATCH_REQUIRE(single.native().data[0] == ref.native().data[0]);
        }
    }
}

CATCH_TEST_CASE("All waveforms are distinct and multiplier duplicates follow the register table") {
    std::set<std::vector<int>> shapes;
    for (int wave = 0; wave < 8; ++wave) {
        Voice v;
        start(v, wave);
        std::vector<int> samples;
        for (int i = 0; i < 512; ++i) samples.push_back(v.native().data[0]);
        shapes.insert(samples);
    }
    CATCH_CHECK(shapes.size() == 8);
    double ratios[] = {.5, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 12, 12, 15, 15};
    for (int m = 0; m < 16; ++m) {
        Voice v;
        start(v, 0, m);
        int crossings = 0, last = 0;
        for (int i = 0; i < 16384; ++i) {
            const int now = v.native().data[0];
            crossings += now > 0 && last <= 0;
            last = now;
        }
        CATCH_CHECK(std::abs(crossings - 16384 * 261.625565 * ratios[m] / RATE) < 2);
    }
}

CATCH_TEST_CASE("Signed PM wraps, rejects invalid volts and catches sub-divider impulses") {
    for (int rate : {44100, 48000, 96000}) {
        Converter filter;
        filter.configure(rate);
        Voice dry, cycle, plus, minus, invalid;
        for (auto* v : {&dry, &cycle, &plus, &minus, &invalid}) start(*v);
        float a, b, c, d, e;
        for (int i = 0; i < 4096; ++i) {
            dry.process(filter, &a);
            cycle.process(filter, &b, 5, 1);
            plus.process(filter, &c, 1.25f, 1);
            minus.process(filter, &d, 1.25f, -1);
            invalid.process(filter, &e, NAN, 1);
            CATCH_REQUIRE(a == b);
            CATCH_REQUIRE(a == e);
            CATCH_REQUIRE(std::abs(c + d) < .001);
        }
        for (int offset = 0; offset < 16; ++offset) {
            float peak = 0;
            for (int i = 0; i < 128; ++i) {
                dry.process(filter, &a);
                cycle.process(filter, &b, i == offset ? 1.25f : 0, 1);
                peak = std::max(peak, std::abs(a - b));
            }
            CATCH_CHECK(peak > .05f);
        }
    }
}

CATCH_TEST_CASE("Reconstruction passband and stopband exclude chip-generated aliases") {
    for (double rate : {44100, 48000, 96000}) {
        Converter filter;
        filter.configure(rate);
        for (auto& taps : filter.kernel) {
            for (double hz : {1000., 15000., std::min(24000., rate / 2)}) {
                double re = 0, im = 0;
                for (int i = 0; i < Converter::TAPS; ++i) {
                    double phase = i * 6.283185307179586 * hz / RATE;
                    re += taps[i] * std::cos(phase);
                    im += taps[i] * std::sin(phase);
                }
                double gain = std::hypot(re, im);
                if (hz <= 15000)
                    CATCH_REQUIRE(std::abs(gain - 1) < .05);
                else
                    CATCH_REQUIRE(gain < .02);
            }
        }
    }
}

CATCH_TEST_CASE("KSL, KSR, percussive decay and both LFO depths change native output") {
    auto render = [](int flags, int depth, int ksl, int envelope, int sustain) {
        Voice v;
        start(v);
        v.write(0x20, flags | 1);
        v.write(0x40, ksl << 6);
        v.write(0x60, envelope);
        v.write(0x80, sustain);
        v.write(0xbd, depth);
        v.write(0xb0, 30);
        v.prepare();
        std::vector<int> result;
        for (int i = 0; i < 16384; ++i) result.push_back(v.native().data[0]);
        return result;
    };
    std::set<std::vector<int>> levels;
    for (int ksl = 0; ksl < 4; ++ksl) levels.insert(render(32, 0, ksl, 240, 15));
    CATCH_CHECK(levels.size() == 4);
    CATCH_CHECK(render(32, 0, 0, 128, 15) != render(48, 0, 0, 128, 15));
    CATCH_CHECK(render(32, 0, 0, 255, 255) != render(32, 0, 0, 255, 239));
    CATCH_CHECK(render(32, 0, 0, 240, 15).back() != 0);
    CATCH_CHECK(render(0, 0, 0, 240, 15).back() == 0);
    for (int flag : {64, 128}) {
        const auto shallow = render(32 | flag, 0, 0, 240, 15);
        CATCH_CHECK(shallow != render(32 | flag, flag, 0, 240, 15));
        CATCH_CHECK(shallow != render(32, 0, 0, 240, 15));
    }
}

CATCH_TEST_CASE("One radian PM produces first sidebands without moving the carrier") {
    // A 100 Hz sinusoidal offset at 5/(2*pi) V should produce J1(1)/J0(1)
    // ~= 0.575 on both sides of the quantized carrier. Hann suppresses leakage.
    const double tau = 6.283185307179586;
    const double hz = 690 * 8 * RATE / 1048576;
    for (int rate : {44100, 48000, 96000}) {
        Voice v;
        start(v);
        Converter filter;
        filter.configure(rate);
        double re[3]{}, im[3]{};
        for (int i = 0; i < rate; ++i) {
            float output;
            double t = tau * i / rate;
            v.process(filter, &output, 5 * std::sin(100 * t) / tau, 1);
            for (int k = 0; k < 3; ++k) {
                const double phase = t * (hz + (k - 1) * 100);
                re[k] += output * (1 - std::cos(t)) * std::cos(phase);
                im[k] += output * (1 - std::cos(t)) * std::sin(phase);
            }
        }
        const double carrier = std::hypot(re[1], im[1]);
        for (int k : {0, 2})
            CATCH_CHECK(std::abs(std::hypot(re[k], im[k]) / carrier - .575) < .01);
    }
}
