// Structured rewrites of functions from 08879FC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08879FC8 {

using namespace gt::game::structured;

// Looks up the object for self's first word; if 0x0886A950 accepts it for the key at 0x08CA008C, 0x0886AB7C is run on it.
// Then continues in 0x08879E14 with the same self and second argument.
void func_08879FC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 found = call(rt, ctx, 0x0886B2F4u, {word(rt, self), second});
        if (found != 0u && call(rt, ctx, 0x0886A950u, {found, 0x08CA008Cu}) != 0u) {
            call(rt, ctx, 0x0886AB7Cu, {found});
        }
    }
    tail_call(ctx, 0x08879E14u, {self, second});
}

} // namespace st_08879FC8
} // namespace gt::game

GT_DECOMP(0x08879FC8u, gt::game::st_08879FC8::func_08879FC8, gt::ReturnKind::Word);
