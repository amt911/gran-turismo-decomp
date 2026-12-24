// Structured rewrites of functions from 088DB2E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DB2E4 {

using namespace gt::game::structured;

// Scans the indices below the count 0x088D9F80(self) returns (asked again before each check) for the first one
// 0x088DB2C8(self, index) accepts; returns that index, or -1 when the count runs out first.
void func_088DB2E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 index = 0u;
    for (;;) {
        const u32 count = call(rt, ctx, 0x088D9F80u, {self});
        if (index >= count) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        if (call(rt, ctx, 0x088DB2C8u, {self, index}) != 0u) {
            give(ctx, index);
            return;
        }
        ++index;
    }
}

// Returns 1 when the object's slot at +0x640 is already set. Otherwise the slot is refilled from +0x63C under the heap lock
// (0x088E412C, heap_lock, heap_unlock, 0x088E4160); when it is then set, 0x088E58DC(slot) decides: 0 releases the slot
// (virtual +0x70 of +0x148, then 0x088E49D0, slot cleared; result 0), else it finishes it (0x088E4B08, 0x088E4B34, the same
// virtual, 0x088E49C8, 0x088E5148, 0x088E4718; result 1).
void func_088DC1F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 pending = object + 0xC8u;
    u32 result = 1u;
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, object + 0x640u) == 0u) {
        put8(rt, object + 0x5BCu, 1u);
        put(rt, object + 0x5B0u, 0u);
        call(rt, ctx, 0x088E412Cu, {1u});
        call(rt, ctx, 0x08B344E0u, {pending});
        const u32 loaded = word(rt, object + 0x63Cu);
        put(rt, object + 0x640u, loaded);
        call(rt, ctx, 0x08B3457Cu, {pending});
        call(rt, ctx, 0x088E4160u, {});
        const u32 slot = word(rt, object + 0x640u);
        result = 0u;
        if (slot != 0u) {
            if (call(rt, ctx, 0x088E58DCu, {slot}) == 0u) {
                const u32 owner = word(rt, object + 0x148u);
                const u32 value = call_virtual(rt, ctx, owner, 0x70u, {owner});
                call(rt, ctx, 0x088E49D0u, {word(rt, object + 0x640u), value});
                put(rt, object + 0x640u, 0u);
            } else {
                call(rt, ctx, 0x088E4B08u,
                     {word(rt, object + 0x640u), 0x088DE6F8u, 0x088DB990u, 0x088E15BCu, object, word(rt, object + 0x124u)});
                call(rt, ctx, 0x088E4B34u, {word(rt, object + 0x640u), 0x088DC128u, object});
                const u32 owner = word(rt, object + 0x148u);
                const u32 value = call_virtual(rt, ctx, owner, 0x70u, {owner});
                call(rt, ctx, 0x088E49C8u, {word(rt, object + 0x640u), value});
                call(rt, ctx, 0x088E5148u, {word(rt, object + 0x640u), 0u, 0u});
                call(rt, ctx, 0x088E4718u, {word(rt, object + 0x640u), 0x088DCBD4u, object});
                result = 1u;
            }
        }
    }
    give(ctx, result);
}

} // namespace st_088DB2E4
} // namespace gt::game

GT_DECOMP(0x088DB2E4u, gt::game::st_088DB2E4::func_088DB2E4, gt::ReturnKind::Word);
GT_DECOMP(0x088DC1F0u, gt::game::st_088DB2E4::func_088DC1F0, gt::ReturnKind::Word);
