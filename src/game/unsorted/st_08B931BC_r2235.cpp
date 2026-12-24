// Structured rewrites of functions from 08B931BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B931BC_r2235 {

using namespace gt::game::structured;

namespace {

// Sets $s0 and returns what it held: the unwinder reads it from a callee's frame on a throw, and the vocabulary has no access to it.
static u32 exchange_s0_r2235(AllegrexContext &ctx, u32 value) {
    const u32 before = ctx.gpr[16];
    ctx.gpr[16] = value;
    return before;
}

} // namespace

// Makes a 0x2C-byte bound-call object (vtable 0x08CCE4F8) holding the three pairs of words `first`, `second` and `third`, wraps
// it in a counted pointer and hands that to 0x08A7C5C8 for `out`.
void func_08BF3EA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), out);
    const u32 record = frame.at(8u);
    const u32 first_low = word(rt, first), first_high = word(rt, first + 4u);
    const u32 second_low = word(rt, second);
    const u32 third_low = word(rt, third);
    const u32 second_high = word(rt, second + 4u);
    const u32 third_high = word(rt, third + 4u);
    call(rt, ctx, 0x08A69B3Cu, {record});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x08A98220u, {object, record});
    put(rt, object, 0x08CCE4F8u);
    put(rt, object + 0x18u, first_high);
    put(rt, object + 0x14u, first_low);
    put(rt, object + 0x20u, second_high);
    put(rt, object + 0x1Cu, second_low);
    put(rt, object + 0x28u, third_high);
    put(rt, object + 0x24u, third_low);
    call(rt, ctx, 0x08A69D68u, {record, first_low});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {word(rt, frame.at(0x10u)), frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// String member (a0 = string, a1 = position, a2 = count): cuts count to what is left past position, calls
// 0x08C74B68(string, position, taken, 0) and returns the string; a position past the length throws
// (0x08B5AEDC with the text at 0x08CB5908).
void func_08C75268(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 length = word(rt, word(rt, string) - 0xCu);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 callers_s0 = exchange_s0_r2235(ctx, string);
    if (length < position) {
        give(ctx, 1u);
        throw_call(frame, ctx, 0x08B5AEDCu, 0x08C752BCu, {0x08CB5908u});  // the out-of-range throw: does not return
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    call(rt, ctx, 0x08C74B68u, {string, position, taken, 0u});
    exchange_s0_r2235(ctx, callers_s0);
    give(ctx, string);
}

} // namespace st_08B931BC_r2235
} // namespace gt::game

GT_DECOMP(0x08BF3EA4u, gt::game::st_08B931BC_r2235::func_08BF3EA4, gt::ReturnKind::Word);
GT_DECOMP(0x08C75268u, gt::game::st_08B931BC_r2235::func_08C75268, gt::ReturnKind::Word);
