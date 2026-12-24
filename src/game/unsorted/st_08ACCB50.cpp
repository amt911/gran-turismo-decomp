// Structured rewrites of functions from 08ACCB50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACCB50 {

using namespace gt::game::structured;

// For each of the signed count (+0x32C) entries of 0xF0 bytes starting at self (a0): locks the object at entry + 0x4A0
// with 0x08B344E0, stores -0.05 at entry + 0x4FC and unlocks the object with 0x08B3457C. The count is read again after
// each unlock; returns the count test's v0.
void func_08ACD1F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const s32 count = s32_at(rt, self + 0x32Cu);
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    const float rate = float_of(0xBD4CCCCDu);
    u32 entry = self;
    for (s32 index = 0;; ++index) {
        const u32 object = entry + 0x4A0u;
        call(rt, ctx, 0x08B344E0u, {object});
        put_float(rt, entry + 0x4FCu, rate);
        call(rt, ctx, 0x08B3457Cu, {object});
        entry += 0xF0u;
        const s32 remaining = s32_at(rt, self + 0x32Cu);
        if (index + 1 >= remaining) {
            give(ctx, 0u);  // the failed `index < count` test
            return;
        }
    }
}

// Releases the object at owner+0x14+8 (clearing the slot) and tail-calls 0x08AD6398 with a0 = self->0x29C, a1 = the object;
// returns the slot's value (0 when empty) in v0 when there is nothing to release.
void func_08AD203C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 slot = owner + 0x14u;
    const u32 object = word(rt, slot + 8u);
    if (object == 0u) {
        give(ctx, object);
        return;
    }
    put(rt, slot + 8u, 0u);
    give(ctx, object);
    tail_call(ctx, 0x08AD6398u, {word(rt, self + 0x29Cu), object});
}

} // namespace st_08ACCB50
} // namespace gt::game

GT_DECOMP(0x08ACD1F8u, gt::game::st_08ACCB50::func_08ACD1F8, gt::ReturnKind::Word);
GT_DECOMP(0x08AD203Cu, gt::game::st_08ACCB50::func_08AD203C, gt::ReturnKind::Word);
