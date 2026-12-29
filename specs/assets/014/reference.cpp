// Run the same register trace against three independently built binaries.
#include <cstdio>
#ifdef NUKED
#include "opl3.h"
#elif defined(UPSTREAM)
#include "ymfm_opl.h"
#else
#include "dsp/yamaha_ymf262/voice.hpp"
#endif

int main() {
    for (int preset = 0; preset < 19; ++preset) {
        bool single = preset >= 11, rhythm = preset >= 6 && !single;
        bool four = preset >= 2 && preset < 6;
#ifdef NUKED
        opl3_chip chip;
        OPL3_Reset(&chip, 49716);
#elif defined(UPSTREAM)
        ymfm::ymfm_interface host;
        ymfm::ymf262 chip(host);
        chip.reset();
#else
        using namespace YamahaYMF262;
        Voice chip;
        chip.reset(single ? SINGLE : rhythm ? RHYTHM : four ? FOUR : TWO);
#endif
        auto tick = [&](int r = -1, int v = 0, bool save = false) {
#ifdef NUKED
            if (r >= 0) OPL3_WriteReg(&chip, r, v);
            int16_t data[4];
            OPL3_Generate4Ch(&chip, data);
#elif defined(UPSTREAM)
            if (r >= 0) {
                chip.write(r >> 7 & 2, r);
                chip.write_data(v);
            }
            ymfm::ymf262::output_data out;
            chip.generate(&out);
            auto data = out.data;
#else
            if (r >= 0 && r != 0x104 && r != 0x105) chip.write(r, v);
            auto out = chip.native();
            auto data = out.data;
#endif
            if (save) std::printf("%d %d %d %d\n", data[0], data[1], data[2], data[3]);
        };
        tick(0x105, 1);
        if (four) tick(0x104, 1);
        int offsets[] = {0, 3, 8, 11, 16, 19, 17, 20, 18, 21};
        for (int i = rhythm ? 4 : 0; i < (rhythm ? 10 : four ? 4 : single ? 1 : 2); ++i) {
            int op = offsets[i];
            tick(0x20 + op, 0x21 + (i % 3));
            tick(0x40 + op, single ? 0 : (i % 2 ? 4 : 18));
            tick(0x60 + op, 0xf0);
            tick(0x80 + op, 0x0f);
        }
        if (rhythm) {
            for (int i = 6; i <= 8; ++i) {
                tick(0xc0 + i, 0xf0);
                tick(0xa0 + i, 0x58 + i * 7);
                tick(0xb0 + i, 0x12);
            }
            tick(0xbd, 0x20 | (1 << (preset - 6)));
        } else {
            tick(0xc0, single ? 0x11 + 2 * (preset - 11) : 0xf0 + (preset & 1));
            if (four) tick(0xc3, 0xf0 + ((preset - 2) >> 1));
            tick(0xa0, 0x58);
            tick(0xb0, 0x32);
        }
        for (int i = 0; i < 4096; ++i) tick(-1, 0, true);
        tick(rhythm ? 0xbd : 0xb0, rhythm ? 0x20 : 0x12);
        for (int i = 0; i < 2048; ++i) tick(-1, 0, true);
    }
}
