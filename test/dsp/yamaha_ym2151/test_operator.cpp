// Isolated M1 against the full OPM channel and independent PM expectations.
// Copyright 2026 Arhythmetic Units. SPDX-License-Identifier: MIT
#define CATCH_CONFIG_PREFIX_ALL
#include "catch_amalgamated.hpp"
#include "dsp/yamaha_ym2151/operator.hpp"
#include <complex>
using YamahaYM2151::Conversion;
using YamahaYM2151::Operator;

namespace {
void tone(Operator& op) {
    op.pitch(0);
    op.write(0x40, 1);
    op.write(0x80, 31);
    op.write(0xe0, 15);
    op.key(true);
}
}  // namespace

CATCH_TEST_CASE("M1 equals algorithm seven through the YM3012 DAC") {
    for (int fb = 0; fb < 8; ++fb) {
        ymfm::ymfm_interface bus;
        ymfm::ym2151 chip(bus);
        chip.reset();
        Operator op;
        auto write = [&](int address, int value) {
            op.write(address, value);
            chip.write_address(address);
            chip.write_data(value);
        };
        write(0x20, 0xc7 | (fb << 3));
        write(0x28, 0x3e);
        write(0x40, fb & 1 ? 0x7f : 0);
        write(0x80, 31);
        write(0xa0, 128);
        write(0xc0, (fb % 4) << 6);
        write(0xe0, 15);
        write(0x18, 240);
        write(0x19, 32);
        write(0x19, 255);
        write(0x1b, fb % 4);
        write(0x38, 0x71);
        for (int i = 0; i < 8192; ++i) {
            if (i == 0 || i == 6000) {
                chip.write_address(8);
                chip.write_data(i ? 0 : 8);
                op.key(!i);
            }
            ymfm::ym2151::output_data expected, actual;
            chip.generate(&expected);
            actual.data[0] = actual.data[1] = op.native_step(0);
            actual.roundtrip_fp();
            CATCH_REQUIRE(actual.data[0] == expected.data[0]);
        }
    }
}

CATCH_TEST_CASE("DC cycles wrap, opposite PM amounts invert phase offsets and gain is fixed") {
    for (double hz : {44100., 48000., 96000.}) {
        Conversion rate;
        rate.prepare(hz);
        Operator plain, cycle, negative, reverse, quarter;
        for (auto op : {&plain, &cycle, &negative, &reverse, &quarter}) tone(*op);
        float peak = 0;
        for (int i = 0; i < 4096; ++i) {
            const float x = plain.process(rate, 10, 0);
            const float y = cycle.process(rate, 5, 1);
            const float z = negative.process(rate, -1.25, 1);
            const float w = reverse.process(rate, 1.25, -1);
            const float v = quarter.process(rate, 1.25, 1);
            if (i < 128) continue;
            CATCH_REQUIRE(x == y);
            CATCH_REQUIRE(z == w);
            CATCH_REQUIRE(z == -v);
            peak = std::max(peak, std::abs(x));
        }
        CATCH_CHECK(peak == Catch::Approx(5).margin(.03));
    }
}

CATCH_TEST_CASE("Low-index sine PM sidebands follow J1/J0") {
    const double tau = 6.283185307179586;
    for (int hz : {44100, 48000, 96000}) {
        Conversion rate;
        rate.prepare(hz);
        Operator op;
        tone(op);
        std::complex<double> bins[3]{};
        for (int i = 0; i < hz; ++i) {
            const double t = tau * i / hz;
            const float sample = op.process(rate, 5 * .2 / tau * std::sin(100 * t), 1);
            for (int j = 0; j < 3; ++j)
                bins[j] += double(sample) * std::polar(1., -(161.625565 + 100 * j) * t);
        }
        for (int j : {0, 2})
            CATCH_CHECK(std::abs(bins[j] / bins[1]) == Catch::Approx(.100503).margin(.004));
        op.key(false);
        float tail = 0;
        for (int i = 0; i < hz / 4; ++i) tail = op.process(rate, 0, 0);
        CATCH_CHECK(tail == 0);
    }
}

CATCH_TEST_CASE("Full FIFO always delivers the final release") {
    Operator op;
    tone(op);
    for (int i = 0; i < 31; ++i) CATCH_REQUIRE(op.key(true, true));
    CATCH_CHECK_FALSE(op.key(true, true));
    CATCH_REQUIRE(op.key(false));
    for (int i = 0; i < 16000; ++i) op.native_step(0);
    CATCH_CHECK(op.key_writes() == 64);
    CATCH_CHECK(op.native_step(0) == 0);
    op.reset();
    tone(op);
    Operator fresh;
    tone(fresh);
    for (int i = 0; i < 512; ++i) CATCH_REQUIRE(op.native_step(0) == fresh.native_step(0));
}

CATCH_TEST_CASE("Conversion follows ideal high-rate sine fixtures and rejects ultrasonic PM") {
    // Sample an independent 32x host-rate oscillator at the nearest delayed
    // grid point. Bound its phase error with linear interpolation.
    const double tau = 6.283185307179586;
    for (int hz : {44100, 48000, 96000}) {
        Conversion rate;
        rate.prepare(hz);
        for (int frequency : {1000, 8000, 12000, 32000}) {
            if (frequency * 2 >= hz) continue;
            YamahaYM2151::SampleHistory input, output;
            const double omega = tau * frequency / (32 * hz);
            const double delay = 32 * (11 + 12 * hz / (3579545. / 64));
            double phase = 0, error = 0;
            for (int n = 0; n < 8320; ++n) {
                input.push(std::sin(omega * (32 * n)));
                phase += rate.ratio;
                while (phase >= 1) {
                    phase -= 1;
                    output.push(input.read(rate.input, phase / rate.ratio));
                }
                const double t = n * 32 - delay;
                const double a = std::floor(t);
                const double ideal = frequency > 20000 ? 0 :
                    (1 - (t - a)) * std::sin(omega * a) + (t - a) * std::sin(omega * (a + 1));
                const double difference = output.read(rate.output, 1 - phase) - ideal;
                if (n >= 128) error += difference * difference;
            }
            CATCH_CHECK(std::sqrt(error / 8192) < (frequency > 20000 ? .001 : .02));
        }
    }
}

CATCH_TEST_CASE("AM and PM depths operate independently and reset restores noise state") {
    for (int wave = 0; wave < 4; ++wave) {
        Operator plain, amplitude, pitch;
        auto configure = [&](Operator& op, int am, int pm) {
            tone(op);
            op.write(0x18, 250);
            op.write(0x19, am);
            op.write(0x19, 128 | pm);
            op.write(0x1b, wave);
            op.write(0x38, 0x71);
            op.write(0xa0, 128);
        };
        configure(plain, 0, 0);
        configure(amplitude, 96, 0);
        configure(pitch, 0, 96);
        int am_changes = 0, pm_changes = 0;
        for (int i = 0; i < 8192; ++i) {
            const int x = plain.native_step(0);
            am_changes += amplitude.native_step(0) != x;
            pm_changes += pitch.native_step(0) != x;
        }
        CATCH_CHECK(am_changes > 100);
        CATCH_CHECK(pm_changes > 100);
        amplitude.reset();
        Operator clean;
        configure(amplitude, 96, 96);
        configure(clean, 96, 96);
        for (int i = 0; i < 4096; ++i)
            CATCH_REQUIRE(amplitude.native_step(0) == clean.native_step(0));
    }
}
