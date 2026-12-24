// Structured rewrites of functions from 08AF464C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF464C {

using namespace gt::game::structured;

// Calls 0x08AF6D14(self); if it returns non-zero, tail-calls 0x08AF7504(self) after closing the frame, otherwise
// returns that result (v0 from the first call).
void func_08AF75A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 holds = call(rt, ctx, 0x08AF6D14u, {self});
    give(ctx, holds);
    if (holds != 0u) {
        tail_call(ctx, 0x08AF7504u, {self});
    }
}

// When +0x34 of the object is set, gets a [begin, end) range of 8-byte entries from 0x08AF9DF0(object, a3, a2, a3) and
// calls 0x08AFA208(object, a1, low byte of a2, entry +4, t0) on each.
void func_08AFA2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 selector = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    if (word(rt, object + 0x34u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u64 range = call_wide(rt, ctx, 0x08AF9DF0u, {object, key, selector, key});
    const u32 end = static_cast<u32>(range >> 32);
    put(rt, frame.at(0x10u), static_cast<u32>(range));
    put(rt, frame.at(0x14u), end);
    put(rt, frame.at(0u), static_cast<u32>(range));
    put(rt, frame.at(4u), end);
    for (u32 entry = static_cast<u32>(range); entry != end; entry += 8u) {
        call(rt, ctx, 0x08AFA208u, {object, target, selector & 0xFFu, word(rt, entry + 4u), extra});
    }
}

} // namespace st_08AF464C
} // namespace gt::game

GT_DECOMP(0x08AF75A0u, gt::game::st_08AF464C::func_08AF75A0, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA2BCu, gt::game::st_08AF464C::func_08AFA2BC, gt::ReturnKind::Word);
