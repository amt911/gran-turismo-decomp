// Structured rewrites of functions from 088676F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088676F0 {

using namespace gt::game::structured;

// (self, source): passes a retained copy of the counted pair at *source to 0x0886BB40(base + 0x4238, ...) and releases it.
void func_0886A3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 base = word(rt, self + 4u);
    const u32 control = word(rt, source + 4u);
    put(rt, frame.at(4u), control);
    put(rt, frame.at(0u), word(rt, source));
    retain_block(rt, ctx, control);
    (void)call(rt, ctx, 0x0886BB40u, {base + 0x4238u, frame.at(0u), control});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

} // namespace st_088676F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088676F0;

// (self): calls the virtual at +0x30 (with 0), +0x10 and +0 of the members at +0x1BC and +0x1C0, then tail-calls the
// +0x1C0 member's virtual at +0.
GT_FUNCTION(0x08869148u, func_08869148, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, self + 0x1BCu);
        call_virtual(game, first, 0x30u, {first, 0u});
        const u32 second = word(game, self + 0x1C0u);
        call_virtual(game, second, 0x30u, {second, 0u});
        call_virtual(game, word(game, self + 0x1BCu), 0x10u, {word(game, self + 0x1BCu)});
        call_virtual(game, word(game, self + 0x1C0u), 0x10u, {word(game, self + 0x1C0u)});
        call_virtual(game, word(game, self + 0x1BCu), 0u, {word(game, self + 0x1BCu)});
        const u32 last = word(game, self + 0x1C0u);
        const u32 target = word(game, word(game, last));
        frame.close();
        call_address(game, target, {last});
    }
}

// (self): 0x08869CCC(self, 0), 0x08869CE8(self, 0), then the block at word(self + 4) + 0x4238 is initialised
// (0x0886BFC0, 0x0886BF44) and stepped four times (0x0886B600).
GT_FUNCTION(0x08869D70u, func_08869D70, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08869CCC(game, self, 0u);
    func_08869CE8(game, self, 0u);
    func_0886BFC0(game, word(game, self + 4u) + 0x4238u);
    func_0886BF44(game, word(game, self + 4u) + 0x4238u, 0u);
    for (u32 remaining = 4u; remaining != 0u; --remaining) (void)func_0886B600(game);
}

// (self): stores the vtable word 0x08CBF680; a non-null helper at +8 gets its vtable's first method called with
// (helper, word(self + 4)), then +4 and +8 are cleared. v0 = the vtable when no helper is present.
GT_FUNCTION(0x0886A2ECu, func_0886A2EC, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF680u);
    const u32 helper = word(game, self + 8u);
    if (helper == 0u) return 0x08CBF680u;
    result = call_virtual(game, helper, 0u, {helper, word(game, self + 4u)}).v0;
    put(game, self + 8u, 0u);
    put(game, self + 4u, 0u);
    return result;
}

// (self): stores the vtable word 0x08CBF680; a non-null helper at +8 gets its vtable's first method called with
// (helper, word(self + 4)), then +4 and +8 are cleared. v0 = the vtable when no helper is present.
GT_FUNCTION(0x0886A348u, func_0886A348, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF680u);
    const u32 helper = word(game, self + 8u);
    if (helper == 0u) return 0x08CBF680u;
    result = call_virtual(game, helper, 0u, {helper, word(game, self + 4u)}).v0;
    put(game, self + 8u, 0u);
    put(game, self + 4u, 0u);
    return result;
}

// (self, object): tail-calls the object's virtual at +0x20 with (object, self + 0x64); v0 is the vtable when object is null.
GT_FUNCTION(0x0886A9E0u, func_0886A9E0, Void, (Game &game, u32 self, u32 object)) {
    if (object == 0u) return;
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x20u);
    call_address(game, target, {object, self + 0x64u});
}

// (self): tail-calls the virtual at +0x74 of the object at word(self + 4) with (word(table + 0x78)); v0 = table + 0x74 on return.
GT_FUNCTION(0x0886B1ACu, func_0886B1AC, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const u32 table = word(game, self + 4u);
    const u32 target = word(game, table + 0x74u);
    if (target == 0u) return;
    call_address(game, target, {word(game, table + 0x78u), a1, a2, a3});
}

// (self): under guest::heap_lock(0x08CE2E30) calls 0x08B1FBEC(0x08CE2E58 + 12 * word(0x08CE2E88), self), then unlocks.
GT_FUNCTION(0x0886B5A4u, func_0886B5A4, Void, (Game &game, u32 self)) {
    constexpr u32 kRecord = 0x08CE2E30u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, kRecord);
        const u32 index = word(game, 0x08CE2E88u);
        func_08B1FBEC(game, 0x08CE2E58u + index * 12u, self);
        frame.close();
        gt_libc_page_heap_heap_unlock(game, kRecord);
    }
}

} // namespace gt::game

GT_DECOMP(0x0886A3A4u, gt::game::st_088676F0::func_0886A3A4, gt::ReturnKind::Word);
