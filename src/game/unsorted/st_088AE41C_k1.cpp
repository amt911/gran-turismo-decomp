// Structured rewrites of functions from 088AE41C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AE41C_k1 {

using namespace gt::game::structured;

namespace {

// Inserts the low `size` bits of value at `position` of the flag word at settings + 0x34; v1 is left holding the new word.
static void set_setting_bits_r01(Runtime &rt, AllegrexContext &ctx, u32 settings, u32 value, unsigned position, unsigned size) {
    const u32 flags = with_bit_field(word(rt, settings + 0x34u), value, position, size);
    put(rt, settings + 0x34u, flags);
    give_pair(ctx, value, flags);
}

} // namespace

} // namespace st_088AE41C_k1
} // namespace gt::game

