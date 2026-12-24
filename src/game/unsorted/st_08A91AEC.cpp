// Structured rewrites of functions from 08A91AEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A91AEC {

using namespace gt::game::structured;

// Takes the object at self+0x1C (when null, checks the default 0x08CB208C via 0x08A5BB7C),
// then tail-jumps to its slot 0xD8 with a0 = the object.
void func_08A939B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB208Cu});
    const u32 target = word(rt, word(rt, object) + 0xD8u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Stores `value` (a1) into the word table at 0x08D40674 + 4*`index` (a0) when index < 0x20, otherwise asserts when the
// flag word at 0x08CDFB3C is odd. Returns the table slot address in v0.
void func_08ADEA5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = 0x08D40674u + index * 4u;
    if (index >= 0x20u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x2C9u, 0x08C9101Cu, index});
            return;
        }
        give(ctx, 0x08CE0000u);
        return;
    }
    put(rt, slot + 0x234u, value);
    give(ctx, slot);
}

} // namespace st_08A91AEC
} // namespace gt::game

GT_DECOMP(0x08A939B0u, gt::game::st_08A91AEC::func_08A939B0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADEA5Cu, gt::game::st_08A91AEC::func_08ADEA5C, gt::ReturnKind::Word);
