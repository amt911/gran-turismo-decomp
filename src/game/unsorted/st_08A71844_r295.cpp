// Structured rewrites of functions from 08A71844 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A71844_r295 {

using namespace gt::game::structured;

// Initialises the object (argument 0): formats a text (0x08CB0A24) into the frame slot, passes it to virtual +0x108,
// releases the text, replaces the handle at +0x38 and registers five name/handler pairs and the four-argument pair 0x08CB0A58.
void func_08A71844(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB0A24u, frame.at(1u)});
    call_virtual(rt, ctx, object, 0x108u, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, header);
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A34u, 0x08A71370u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A3Cu, 0x08A70F80u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A44u, 0x08A7150Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A48u, 0x08A70FD4u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A50u, 0x08A71594u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB0A58u, 0x08A71294u, 0x08A71294u});
}

// (self, arg): when the object at self + 8 exists, tail-calls its virtual +0x108(owner, arg, strlen(arg)).
// Without one it returns with the registers unchanged.
void func_08A7677C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 8u);
    if (owner == 0u) return;
    const u32 table = word(rt, owner);
    const u32 length = call(rt, ctx, guest::strlen, {arg});
    const u32 target = word(rt, table + 0x108u);
    tail_call(ctx, target, {owner, arg, length});
}

// With a2 == 1: 0x08A82F70 fills the frame slot with a handle; the object *a3 gets its vtable +0x40 method called and
// 0x08A82C24(handle, -, result, vtable) follows; the slot is released. Otherwise v0 = 1.
void func_08A82FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 cell = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    give(ctx, 1u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A82F70u, {scratch});
        const u32 handle = word(rt, scratch);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB16C0u});
        const u32 inner = word(rt, cell);
        if (inner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
        const u32 vtable = word(rt, inner);
        const u32 target = word(rt, vtable + 0x40u);
        const u32 result = call(rt, ctx, target, {inner});
        call(rt, ctx, 0x08A82C24u, {handle, 0u, result, vtable});
        call(rt, ctx, guest::holder_destroy, {scratch});
    }
}

// Sets the vtable at self+0 to 0x08CBEA58, calls virtual slot +4 of the object at self+0x14 when it is set, then tail-calls
// 0x08A780B0(self) after closing its frame.
void func_08A85278(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0x14u);
    put(rt, self, 0x08CBEA58u);
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) call_virtual(rt, ctx, object, 4u, {object});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// Dispatches on the second argument: 0 calls 0x08B77D5C(0); 1 calls the object at *third's vtable slot 0x3C and passes
// its result to 0x08B77D5C. v0 is 1 unless the last call left another value.
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    u32 mode = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (mode == 0u) {
        call(rt, ctx, 0x08B77D5Cu, {0u});
        mode = argument(ctx, 1);  // the original tests the register as the callee left it
    }
    give(ctx, 1u);
    if (mode == 1u) {
        const u32 object = word(rt, argument(ctx, 2));
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB28D0u});
        const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
        call(rt, ctx, 0x08B77D5Cu, {result});
    }
}

// `self` (argument 0) and `ref` (argument 1, a pointer to an object): with a null *ref tail-calls 0x08AAAB6C(self,
// word(0x08CDF804)). Otherwise gets r = (*ref)->vtable[0xEC](*ref), s3 = 0x08AA9AC8(self, r), calls *ref's vtable +0xEC
// again (reporting a null *ref through 0x08A5BB7C with 0x08CB30B8), hands that to 0x08AAAB6C(self, r2), and tail-calls
// s3->vtable[8](s3, self, ref).
void func_08AAACF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 ref = argument(ctx, 1);
    u32 target, handler;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first = word(rt, ref);
        if (first == 0u) {
            give(ctx, 0u);
            tail_call(ctx, 0x08AAAB6Cu, {self, word(rt, 0x08CDF804u)});
        }
        const u32 value = call_virtual(rt, ctx, first, 0xECu, {first});
        handler = call(rt, ctx, 0x08AA9AC8u, {self, value});
        const u32 second = word(rt, ref);
        give(ctx, 0x08CB30B8u);
        if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B8u});
        const u32 again = call_virtual(rt, ctx, second, 0xECu, {second});
        (void)call(rt, ctx, 0x08AAAB6Cu, {self, again});
        const u32 table = word(rt, handler);
        give(ctx, table);
        target = word(rt, table + 8u);
    }
    tail_call(ctx, target, {handler, self, ref});
}

} // namespace st_08A71844_r295
} // namespace gt::game

GT_DECOMP(0x08A71844u, gt::game::st_08A71844_r295::func_08A71844, gt::ReturnKind::Word);
GT_DECOMP(0x08A7677Cu, gt::game::st_08A71844_r295::func_08A7677C, gt::ReturnKind::Word);
GT_DECOMP(0x08A82FB0u, gt::game::st_08A71844_r295::func_08A82FB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A85278u, gt::game::st_08A71844_r295::func_08A85278, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0CACu, gt::game::st_08A71844_r295::func_08AA0CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AAACF4u, gt::game::st_08A71844_r295::func_08AAACF4, gt::ReturnKind::Word);
