// Linear conversion probe. Use the same PM conversion for both output designs.
// Copyright 2026 Arhythmetic Units. SPDX-License-Identifier: MIT
#include "dsp/yamaha_ym2151/operator.hpp"
#include <complex>
#include <cstdio>
using namespace YamahaYM2151;

namespace {
const double pi = 3.141592653589793;
struct Stage {
    SampleHistory input, output;
    float history[32]{};
    double phase = 0, previous = 0, current = 0;

    double run(const Conversion& rate, double x, const double* legacy) {
        input.push(x);
        phase += rate.ratio;
        while (phase >= 1) {
            phase -= 1;
            float value = input.read(rate.input, phase / rate.ratio);
            if (legacy) {
                std::copy_backward(history, history + 31, history + 32);
                history[0] = value;
                previous = current;
                current = 0;
                for (int i = 0; i < 32; ++i) current += history[i] * legacy[i];
            } else {
                output.push(value);
            }
        }
        return legacy ? previous + phase * (current - previous)
                      : output.read(rate.output, 1 - phase);
    }
};
}  // namespace

int main() {
    std::puts("rate,filter,hz,stages,gain_db,residual_db,delay_ms");
    for (int hz : {44100, 48000, 96000}) {
        Conversion rate;
        rate.prepare(hz);
        double taps[32], sum = 0;
        for (int i = 0; i < 32; ++i) {
            double x = i - 15.5;
            double a = 2 * pi * i / 31;
            taps[i] = std::sin(2 * pi * std::min(20000., hz * .4) * x / Conversion::NATIVE_RATE)
                    / (pi * x) * (.42 - .5 * std::cos(a) + .08 * std::cos(2 * a));
            sum += taps[i];
        }
        for (auto& tap : taps) tap /= sum;
        for (bool legacy : {false, true})
            for (int f : {1000, 8000, 12000, 16000, 18000, 20000, 32000, 40000}) {
                if (2 * f >= hz) continue;
                Stage stages[4];
                std::complex<double> bin[4]{};
                double power[4]{};
                const double omega = 2 * pi * f / hz;
                for (int i = -1024; i < hz; ++i) {
                    auto ref = std::polar(1., -omega * i);
                    double x = ref.real();
                    for (int j = 0; j < 4; ++j) {
                        x = stages[j].run(rate, x, legacy ? taps : nullptr);
                        if (i >= 0) {
                            bin[j] += x * ref * (2. / hz);
                            power[j] += 2 * x * x / hz;
                        }
                    }
                }
                for (int j : {0, 1, 3}) {
                    double expected = (11. + (legacy ? 16.5 : 12.) / rate.ratio) * (j + 1);
                    double delay = -std::arg(bin[j]) / omega;
                    delay += std::round((expected - delay) * f / hz) * hz / f;
                    std::printf("%d,%s,%d,%d,%.3f,%.3f,%.5f\n", hz, legacy ? "voice" : "sinc",
                                f, j + 1, 20 * std::log10(std::abs(bin[j])),
                                10 * std::log10(std::max(1e-16, power[j] - std::norm(bin[j]))),
                                delay * 1000 / hz);
                }
            }
    }
}
