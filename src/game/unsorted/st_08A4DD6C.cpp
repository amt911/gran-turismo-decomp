// Structured rewrites of functions from 08A4DD6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4DD6C {

using namespace gt::game::structured;

// Reads three decimal digits from the string whose pointer is at *cursor_slot, advancing *cursor_slot after each byte
// (a non-digit adds 0) and returns the accumulated value masked to 16 bits; v1 is 2.
void func_08A4E01C(Runtime &rt, AllegrexContext &ctx) {
    const u32 cursor_slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 cursor = word(rt, cursor_slot);
    u32 value = 0u;
    for (unsigned i = 0u; i < 3u; ++i) {
        const u32 digit = u8_at(rt, cursor) - 0x30u;
        value = value * 10u + (digit < 10u ? digit : 0u);
        cursor += 1u;
        put(rt, cursor_slot, cursor);
    }
    value &= 0xFFFFu;
    give_pair(ctx, value, 2u);
}

} // namespace st_08A4DD6C
} // namespace gt::game

GT_DECOMP(0x08A4E01Cu, gt::game::st_08A4DD6C::func_08A4E01C, gt::ReturnKind::DoubleWord);
