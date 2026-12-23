// Structured rewrites of functions from 089E7F74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E7F74 {

using namespace gt::game::structured;

// Takes over up to `count` entries of `self`, walking its indices upwards from the current one (wrapping when flag 2 of +0x150
// is set), then hands the entry reached to 0x089E7C4C. Returns 1 when it did, 0 when the walk ran out.
void func_089E7F74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 remaining = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    s32 index = signed_of(call(rt, ctx, 0x089E4EA0u, {self}));
    const u32 span = call(rt, ctx, 0x089E4EC8u, {self});
    while (remaining > 0) {
        if (index < 0) {
            give(ctx, 0u);
            return;
        }
        ++index;
        if (index == s32_at(rt, self + 0x154u)) {
            if ((word(rt, self + 0x150u) & 2u) == 0u) {
                index = -1;
                continue;
            }
            index = 0;
        } else if (index < 0) {
            continue;
        }
        const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, static_cast<u32>(index), span});
        if (call(rt, ctx, 0x089E6C80u, {self, entry}) != 0u) continue;
        if (call(rt, ctx, 0x089E7520u, {self, entry}) == 0u) continue;
        --remaining;
        if (call(rt, ctx, 0x089E4EA0u, {self}) == static_cast<u32>(index)) index = -1;
    }
    if (index < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, static_cast<u32>(index), span});
    call(rt, ctx, 0x089E7C4Cu, {self, entry});
    give(ctx, 1u);
}

// Like 0x089E7F74 but walking the indices downwards (wrapping to the count at +0x154 when flag 2 of +0x150 is set). Returns 1
// when an entry was handed to 0x089E7C4C, 0 when the walk ran out.
void func_089E80A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 remaining = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    s32 index = signed_of(call(rt, ctx, 0x089E4EA0u, {self}));
    const u32 span = call(rt, ctx, 0x089E4EC8u, {self});
    while (remaining > 0) {
        if (index < 0) {
            give(ctx, 0u);
            return;
        }
        --index;
        if (index < 0) {
            if ((word(rt, self + 0x150u) & 2u) == 0u) {
                index = -1;
                continue;
            }
            index = signed_of(word(rt, self + 0x154u) - 1u);
            if (index < 0) continue;
        }
        const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, static_cast<u32>(index), span});
        if (call(rt, ctx, 0x089E6C80u, {self, entry}) != 0u) continue;
        if (call(rt, ctx, 0x089E7520u, {self, entry}) == 0u) continue;
        --remaining;
        if (call(rt, ctx, 0x089E4EA0u, {self}) == static_cast<u32>(index)) index = -1;
    }
    if (index < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, static_cast<u32>(index), span});
    call(rt, ctx, 0x089E7C4Cu, {self, entry});
    give(ctx, 1u);
}

// Writes the floats f12 and f13 at +0x18 and +0x1C of the record of `self` that 0x089E4DE0 picks, when its index is in range.
void func_089E8238(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const s32 index = signed_of(call(rt, ctx, 0x089E4DE0u, {self, argument(ctx, 1), argument(ctx, 2)}));
    if (index < 0) return;
    if (index >= signed_of(call(rt, ctx, 0x089E6B00u, {self}))) {
        give(ctx, 0u);
        return;
    }
    give(ctx, 1u);
    u32 record = call(rt, ctx, 0x089E5814u, {self, static_cast<u32>(index)});
    put_float(rt, record + 0x18u, first);
    record = call(rt, ctx, 0x089E5814u, {self, static_cast<u32>(index)});
    put_float(rt, record + 0x1Cu, second);
}

// Writes the floats f12 and f13 at +0x10 and +0x14 of the record of `self` that 0x089E4DE0 picks, when its index is in range.
void func_089E82BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const s32 index = signed_of(call(rt, ctx, 0x089E4DE0u, {self, argument(ctx, 1), argument(ctx, 2)}));
    if (index < 0) return;
    if (index >= signed_of(call(rt, ctx, 0x089E6B00u, {self}))) {
        give(ctx, 0u);
        return;
    }
    give(ctx, 1u);
    u32 record = call(rt, ctx, 0x089E5814u, {self, static_cast<u32>(index)});
    put_float(rt, record + 0x10u, first);
    record = call(rt, ctx, 0x089E5814u, {self, static_cast<u32>(index)});
    put_float(rt, record + 0x14u, second);
}

} // namespace st_089E7F74
} // namespace gt::game

GT_DECOMP(0x089E7F74u, gt::game::st_089E7F74::func_089E7F74, gt::ReturnKind::Word);
GT_DECOMP(0x089E80A4u, gt::game::st_089E7F74::func_089E80A4, gt::ReturnKind::Word);
GT_DECOMP(0x089E8238u, gt::game::st_089E7F74::func_089E8238, gt::ReturnKind::Word);
GT_DECOMP(0x089E82BCu, gt::game::st_089E7F74::func_089E82BC, gt::ReturnKind::Word);
