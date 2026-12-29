// Native topology, register scheduling and reset contracts.
#define CATCH_CONFIG_PREFIX_ALL
#include "catch_amalgamated.hpp"
#include "dsp/yamaha_ymf262/voice.hpp"
#include <set>
using namespace YamahaYMF262;

namespace {
void setup(Voice& v, Mode mode, int algorithm, int route, int attack = 15) {
    v.reset(mode);
    for (int i : {0, 3, 8, 11, 16, 19, 17, 20, 18, 21}) {
        v.write(0x20 + i, 33 + i % 3);
        v.write(0x60 + i, attack << 4);
        v.write(0x80 + i, 15);
    }
    for (int ch : {0, 3, 6, 7, 8}) {
        v.write(0xc0 + ch, route * 16 + ((algorithm >> (ch == 3)) & 1));
        v.write(0xa0 + ch, 88 + ch * 7);
        v.write(0xb0 + ch, 18);
    }
    if (mode == RHYTHM) v.write(0xbd, 32);
    v.prepare();
    v.key(mode == RHYTHM ? algorithm : 32);
}
}  // namespace

CATCH_TEST_CASE("Native connections, drum keys and bus bits survive cold restores") {
    Voice v;
    for (auto mode : {TWO, FOUR, RHYTHM}) {
        std::set<std::vector<int>> sounds;
        int choices = mode == TWO ? 2 : mode == FOUR ? 4 : 5;
        for (int i = 0; i < choices; ++i) {
            std::vector<int> reference;
            for (int route : {15, 1, 2, 4, 8, 0}) {
                setup(v, mode, mode == RHYTHM ? 1 << i : i, route);
                for (int j = 0; j < 512; ++j) {
                    auto out = v.native();
                    if (route == 15) reference.push_back(out.data[0]);
                    for (int b = 0; b < 4; ++b)
                        CATCH_REQUIRE(out.data[b] == ((route & (1 << b)) ? reference[j] : 0));
                }
            }
            CATCH_CHECK(*std::max_element(reference.begin(), reference.end()) > 0);
            sounds.insert(reference);
        }
        CATCH_CHECK(int(sounds.size()) == choices);
    }
}

CATCH_TEST_CASE("Key-off survives saturated retriggers and rate zero never attacks") {
    Voice v;
    setup(v, TWO, 0, 3, 0);
    for (int i = 0; i < 2048; ++i) CATCH_REQUIRE(v.native().data[0] == 0);
    setup(v, FOUR, 0, 3);
    for (int i = 0; i < 29; ++i) CATCH_REQUIRE(v.key(32, true));
    CATCH_CHECK_FALSE(v.key(32, true));
    CATCH_REQUIRE(v.key(0));
    for (int i = 0; i < 2048; ++i) v.native();
    CATCH_CHECK(v.key_writes() == 60);
    for (int i = 0; i < 128; ++i) CATCH_REQUIRE(v.native().data[0] == 0);
}

CATCH_TEST_CASE("Pitch is clamped before conversion") {
    CATCH_CHECK(pitch(-100) == 1);
    CATCH_CHECK(pitch(100) == 8191);
    CATCH_CHECK(pitch(NAN) == pitch(0));
    CATCH_CHECK(pitch(0) == (3 * 1024 + 690));
}
