// Structured rewrites of functions from 08B2C2E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2C2E0 {

using namespace gt::game::structured;

// Returns the 64-bit result of 0x08B2DF58 plus 0x7E90.
void func_08B2E030(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_wide(rt, ctx, 0x08B2DF58u);
    const u64 result = static_cast<u64>(given_high(ctx)) << 32 | given(ctx);
    const u64 sum = result + 0x7E90u;
    give_pair(ctx, static_cast<u32>(sum), static_cast<u32>(sum >> 32));
}

} // namespace st_08B2C2E0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2C2E0;

// Inserts the node a1 into the list owned by a0: a0's next (+4) becomes a1, a1's links are set, and the old next's back
// pointer is rewritten only when it is below the limit at a0+8. Returns whether that back pointer was rewritten.
GT_FUNCTION(0x08B2C458u, func_08B2C458, Void, (Game &game, u32 self, u32 node)) {
    const u32 next = word(game, node + 4u);
    const u32 old_next = word(game, self + 4u);
    put(game, self + 0xCu, old_next);
    put(game, old_next, 0u);
    put(game, old_next + 4u, next);
    const bool rewritten = next < word(game, self + 8u);
    if (rewritten) put(game, next, old_next);
}

// Links a1 in front of a2's next: a2+4 becomes a1+4, and a2 is written into a1's old next when it is below the limit at a0+8.
// Returns whether that write happened.
GT_FUNCTION(0x08B2C484u, func_08B2C484, Void, (Game &game, u32 self, u32 node, u32 prev)) {
    const u32 old_next = word(game, prev + 4u);
    put(game, node + 4u, old_next);
    const bool rewritten = old_next < word(game, self + 8u);
    if (rewritten) put(game, old_next, node);
}

// Size-class index of the size a1: bits = 32 - clz(a1 - 1), index = bits - 5 clamped to 0xF, or 0 when a1 == 0 or bits < 5.
GT_FUNCTION(0x08B2C4A4u, func_08B2C4A4, Word, (Game &, u32, u32 size)) {
    const u32 bits = 32u - static_cast<u32>(std::countl_zero(size - 1u));
    u32 index = 0u;
    if (size != 0u && bits >= 5u) {
        const u32 scaled = bits - 5u;
        index = scaled < 0x10u ? scaled : 0xFu;
    }
    return index;
}

// Whether any of bits 16, 17 and 19 of the global word at 0x08D68D5C is set.
GT_FUNCTION(0x08B2DE00u, func_08B2DE00, Word, (Game &game)) {
    const u32 result = (word(game, 0x08D68D5Cu) & 0xB0000u) != 0u ? 1u : 0u;
    return result;
}

// Calls 0x08B2E05C(a0) and stores its 64-bit result at 0x08D68D68 / 0x08D68D6C; returns the low word.
GT_FUNCTION(0x08B2DE6Cu, func_08B2DE6C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u64 result = func_08B2E05C(game);
    put(game, 0x08D68D68u, static_cast<u32>(result));
    put(game, 0x08D68D6Cu, static_cast<u32>(result >> 32));
    return static_cast<u32>(result);
}

// Clamps a0 + 0x3F (signed): 0x10 below 0x10, 0x6F at or above 0x71, else the value itself.
GT_FUNCTION(0x08B2E2C0u, func_08B2E2C0, Word, (Game &, u32 a0)) {
    const s32 value = static_cast<s32>(a0 + 0x3Fu);
    const u32 clamped = value < 0x10 ? 0x10u : value < 0x71 ? static_cast<u32>(value) : 0x6Fu;
    return clamped;
}

// Calls 0x08B346BC(0x08D690C4) and returns 0x1046A.
GT_FUNCTION(0x08B2E964u, func_08B2E964, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08B346BC(game, 0x08D690C4u);
    return 0x1046Au;
}

// Tail call to 0x08B2EA38 with (1, 0xFFFF).
GT_FUNCTION(0x08B2EA7Cu, func_08B2EA7C, Void, (Game &game)) {
    func_08B2EA38(game, 1u, 0xFFFFu);
}

} // namespace gt::game

GT_DECOMP(0x08B2E030u, gt::game::st_08B2C2E0::func_08B2E030, gt::ReturnKind::DoubleWord);
