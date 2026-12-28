// Structured rewrites of functions from 08C74110 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C74110 {

using namespace gt::game::structured;

// Compare member (a0 = string, a1 = position, a2 = count, a3 = other characters, t0 = their number): a position past
// the length throws 0x08B5AEDC(0x08CB5830); 0x08B36170 compares the smaller of count and number, and a zero answer
// yields cut - number.
void func_08C741BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    const u32 number = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    put(rt, frame.at(0u), count);
    put(rt, frame.at(4u), number);
    if (length < position) {
        gt::throw_call(frame, ctx, 0x08B5AEDCu, 0x08C74240u, {text_08CB5830});  // the out-of-range throw: does not return
        return;
    }
    const u32 rest = length - position;
    const u32 cut = count < rest ? count : rest;
    put(rt, frame.at(0u), cut);
    const u32 compared = number < cut ? number : cut;
    const u32 answer = call(rt, ctx, guest::memcmp, {data + position, other, compared});
    const u32 difference = cut - number;
    give(ctx, answer == 0u ? difference : answer);
}

} // namespace st_08C74110
} // namespace gt::game

GT_DECOMP(0x08C741BCu, gt::game::st_08C74110::func_08C741BC, gt::ReturnKind::Word);
