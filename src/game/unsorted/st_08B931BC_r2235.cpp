// Structured rewrites of functions from 08B931BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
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

namespace gt::game {

using namespace structured;
using namespace st_08B931BC_r2235;

// Makes a 0x2C-byte bound-call object (vtable 0x08CCE4F8) holding the three pairs of words `first`, `second` and `third`, wraps
// it in a counted pointer and hands that to 0x08A7C5C8 for `out`.
GT_FUNCTION(0x08BF3EA4u, func_08BF3EA4, Word, (Game &game, u32 out, u32 a1, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), out);
    const u32 record = frame.at(8u);
    const u32 first_low = word(game, first), first_high = word(game, first + 4u);
    const u32 second_low = word(game, second);
    const u32 third_low = word(game, third);
    const u32 second_high = word(game, second + 4u);
    const u32 third_high = word(game, third + 4u);
    func_08A69B3C(game, record, a1);
    const u32 object = func_08A5BC20(game, 0x2Cu, 4u);
    func_08A98220(game, object, record);
    put(game, object, 0x08CCE4F8u);
    put(game, object + 0x18u, first_high);
    put(game, object + 0x14u, first_low);
    put(game, object + 0x20u, second_high);
    put(game, object + 0x1Cu, second_low);
    put(game, object + 0x28u, third_high);
    put(game, object + 0x24u, third_low);
    func_08A69D68(game, record);
    put(game, frame.at(0u), object);
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, word(game, frame.at(0x10u)), frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

} // namespace gt::game

GT_DECOMP(0x08C75268u, gt::game::st_08B931BC_r2235::func_08C75268, gt::ReturnKind::Word);
