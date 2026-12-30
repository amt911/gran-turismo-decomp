// Structured rewrites of functions from 08B18534 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B18534 {

using namespace gt::game::structured;

namespace {

// Copies `count` words (rounded up to a pair of words, 16 bytes at a time) from `source` to `destination`.
static void copy_words_r411(Runtime &rt, u32 destination, u32 source, u32 count) {
    u32 offset = 0u;
    while (offset < count) {
        put(rt, destination + offset * 4u, word(rt, source + offset * 4u));
        put(rt, destination + offset * 4u + 4u, word(rt, source + offset * 4u + 4u));
        offset += 2u;
    }
}

} // namespace

} // namespace st_08B18534
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B18534;

// Reads the console's MAC address into the 6-byte buffer `out` (a1) when `length` (a2) is at least 6: calls
// sceWlanGetEtherAddr (platform::wlan_get_ether_addr) into a stack buffer and copies the six bytes on success. Returns 1 on success, 0 otherwise.
GT_FUNCTION(0x08B31C14u, Class_08CDA730_get_mac_address, Word, (Game &game, Ptr<Object_08B31950>, Ptr<Object_08838DA8_1> out, u32 length)) {
    GT_FRAME(0x20u);
    u32 result = 0u;
    if (length >= 6u) {
        if (platform::wlan_get_ether_addr(game, frame.at(0u)) == 0) {
            put_unaligned(game, out, unaligned_word(game, frame.at(0u)));
            out->fifth_key_byte = u8_at(game, frame.at(4u));
            out->sixth_key_byte = u8_at(game, frame.at(5u));
            result = 1u;
        }
    }
    return result;
}

} // namespace gt::game
