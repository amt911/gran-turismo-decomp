// Structured rewrites of functions from 08B2C2E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2C2E0 {

using namespace gt::game::structured;

// Inserts the node a1 into the list owned by a0: a0's next (+4) becomes a1, a1's links are set, and the old next's back
// pointer is rewritten only when it is below the limit at a0+8. Returns whether that back pointer was rewritten.
void func_08B2C458(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    const u32 next = word(rt, node + 4u);
    const u32 old_next = word(rt, self + 4u);
    put(rt, self + 0xCu, old_next);
    put(rt, old_next, 0u);
    put(rt, old_next + 4u, next);
    const bool rewritten = next < word(rt, self + 8u);
    if (rewritten) put(rt, next, old_next);
    give(ctx, rewritten ? 1u : 0u);
}

// Links a1 in front of a2's next: a2+4 becomes a1+4, and a2 is written into a1's old next when it is below the limit at a0+8.
// Returns whether that write happened.
void func_08B2C484(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    const u32 prev = argument(ctx, 2);
    const u32 old_next = word(rt, prev + 4u);
    put(rt, node + 4u, old_next);
    const bool rewritten = old_next < word(rt, self + 8u);
    if (rewritten) put(rt, old_next, node);
    give(ctx, rewritten ? 1u : 0u);
}

// Size-class index of the size a1: bits = 32 - clz(a1 - 1), index = bits - 5 clamped to 0xF, or 0 when a1 == 0 or bits < 5.
void func_08B2C4A4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 size = argument(ctx, 1);
    const u32 bits = 32u - static_cast<u32>(std::countl_zero(size - 1u));
    u32 index = 0u;
    if (size != 0u && bits >= 5u) {
        const u32 scaled = bits - 5u;
        index = scaled < 0x10u ? scaled : 0xFu;
    }
    give(ctx, index);
}

// Whether any of bits 16, 17 and 19 of the global word at 0x08D68D5C is set.
void func_08B2DE00(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = (word(rt, 0x08D68D5Cu) & 0xB0000u) != 0u ? 1u : 0u;
    give(ctx, result);
}

// Calls 0x08B2E05C(a0) and stores its 64-bit result at 0x08D68D68 / 0x08D68D6C; returns the low word.
void func_08B2DE6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u64 result = call_wide(rt, ctx, 0x08B2E05Cu, {arg});
    put(rt, 0x08D68D68u, static_cast<u32>(result));
    put(rt, 0x08D68D6Cu, static_cast<u32>(result >> 32));
}

// Returns the 64-bit result of 0x08B2DF58 plus 0x7E90.
void func_08B2E030(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_wide(rt, ctx, 0x08B2DF58u);
    const u64 result = static_cast<u64>(given_high(ctx)) << 32 | given(ctx);
    const u64 sum = result + 0x7E90u;
    give_pair(ctx, static_cast<u32>(sum), static_cast<u32>(sum >> 32));
}

// Clamps a0 + 0x3F (signed): 0x10 below 0x10, 0x6F at or above 0x71, else the value itself.
void func_08B2E2C0(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const s32 value = static_cast<s32>(argument(ctx, 0) + 0x3Fu);
    const u32 clamped = value < 0x10 ? 0x10u : value < 0x71 ? static_cast<u32>(value) : 0x6Fu;
    give(ctx, clamped);
}

// Calls 0x08B346BC(0x08D690C4) and returns 0x1046A.
void func_08B2E964(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B346BCu, {0x08D690C4u});
    give(ctx, 0x1046Au);
}

// Tail call to 0x08B2EA38 with (1, 0xFFFF).
void func_08B2EA7C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B2EA38u, {1u, 0xFFFFu});
}

} // namespace st_08B2C2E0
} // namespace gt::game

GT_DECOMP(0x08B2C458u, gt::game::st_08B2C2E0::func_08B2C458, gt::ReturnKind::Word);
GT_DECOMP(0x08B2C484u, gt::game::st_08B2C2E0::func_08B2C484, gt::ReturnKind::Word);
GT_DECOMP(0x08B2C4A4u, gt::game::st_08B2C2E0::func_08B2C4A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B2DE00u, gt::game::st_08B2C2E0::func_08B2DE00, gt::ReturnKind::Word);
GT_DECOMP(0x08B2DE6Cu, gt::game::st_08B2C2E0::func_08B2DE6C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2E030u, gt::game::st_08B2C2E0::func_08B2E030, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B2E2C0u, gt::game::st_08B2C2E0::func_08B2E2C0, gt::ReturnKind::Word);
GT_DECOMP(0x08B2E964u, gt::game::st_08B2C2E0::func_08B2E964, gt::ReturnKind::Word);
GT_DECOMP(0x08B2EA7Cu, gt::game::st_08B2C2E0::func_08B2EA7C, gt::ReturnKind::Word);
