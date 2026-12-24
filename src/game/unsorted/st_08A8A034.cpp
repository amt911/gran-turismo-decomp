// Structured rewrites of functions from 08A8A034 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A8A034 {

using namespace gt::game::structured;

// a0 = cursor, a1 = name, a2 = selector, a3 = pointer. The stack slot at frame+8 starts as the empty-string marker.
// With selector 1: the pointer's virtual +0xC(frame+4, pointer) runs, 0x08B855E0(frame+8, frame+4), and the node at
// frame+4 is released unless it is the empty marker. Then 0x08A89AA0(frame+0xC, name) fills a holder (null is
// reported to 0x08A5BB7C), 0x08A89F54(holder, frame+8) runs, the holder is destroyed, and the node at frame+8 is
// released the same way.
void func_08A8A034(Runtime &rt, AllegrexContext &ctx) {
    const u32 name = argument(ctx, 1);
    const u32 selector = argument(ctx, 2);
    const u32 pointer_address = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 string_slot = frame.at(8u);
    const u32 scratch = frame.at(4u);
    put(rt, string_slot, 0x08D74FDCu);
    if (selector == 1u) {
        const u32 pointer = word(rt, pointer_address);
        if (pointer == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1AD4u});
        call_virtual(rt, ctx, pointer, 0xCu, {scratch, pointer});
        call(rt, ctx, 0x08B855E0u, {string_slot, scratch});
        const u32 head = word(rt, scratch);
        if (head - 0xCu != 0x08D74FD0u) {
            if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {head - 4u, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08B8542Cu, {head - 0xCu, frame.at(1u)});
        }
    }
    call(rt, ctx, 0x08A89AA0u, {frame.at(0xCu), name});
    const u32 holder = word(rt, frame.at(0xCu));
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1B60u});
    call(rt, ctx, 0x08A89F54u, {holder, string_slot});
    call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
    const u32 head = word(rt, string_slot);
    if (head - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {head - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {head - 0xCu, frame.at(0u)});
    }
}

// self = a0, arg = a1. Calls virtual +8 of the object at arg with (arg, word(self+0x78)), then takes word(self+0x30)
// (reports 0x08CB1CC0 when null) and tail-calls 0x08A907CC(object, arg).
void func_08A8C628(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    u32 next;
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, arg, 8u, {arg, word(rt, self + 0x78u)});
        next = word(rt, self + 0x30u);
        if (next == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1CC0u});
    }
    tail_call(ctx, 0x08A907CCu, {next, arg});
}

// self = a0, value = a1. Appends value to the vector at object+0x1C (object = word(self+0x30), reporting 0x08CB1E08
// when null) and returns the old element count (end - begin) / 4.
void func_08A907CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    put(rt, slot, value);
    const u32 probe = word(rt, self + 0x30u);
    if (probe == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1E08u});
    const u32 begin = word(rt, probe + 0x1Cu);
    const u32 range_end = word(rt, probe + 0x20u);
    const u32 count = static_cast<u32>(static_cast<s32>(range_end - begin) >> 2);
    const u32 object = word(rt, self + 0x30u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1E08u});
    const u32 vec = object + 0x1Cu;
    const u32 storage_end = word(rt, vec + 4u);
    const u32 capacity = word(rt, vec + 8u);
    if (storage_end == capacity) {
        call(rt, ctx, 0x08C2C09Cu, {vec, storage_end, slot, vec});
    } else {
        u32 next_end = storage_end;
        if (next_end != 0u) {
            put(rt, next_end, word(rt, slot));
            next_end = word(rt, vec + 4u);
        }
        put(rt, vec + 4u, next_end + 4u);
    }
    give(ctx, count);
}

// Appends the entry for range (the range's count is (end - first) / 4) to the object keyed by the third argument's word, then creates an integer
// object (0x08A85B1C) for the owner; answers the owner.
void func_08A9A048(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 range = argument(ctx, 1);
    const u32 key_address = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, range + 0x14u);
    const u32 last = word(rt, range + 0x18u);
    give(ctx, range);
    call(rt, ctx, 0x08A98CDCu, {range, word(rt, key_address), 0u, static_cast<u32>(signed_of(last - first) >> 2)});
    call(rt, ctx, 0x08A85B1Cu, {owner, given(ctx)});
    give(ctx, owner);
}

// Copies the current singleton (0x08A9DCB0(0)) into self (0x08A5BAB8), then answers the singleton when its byte +0x7C is
// nonzero, otherwise answers 0x08A9C340(singleton).
void func_08A9DD70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 first = call(rt, ctx, 0x08A9DCB0u, {0u});
    put(rt, frame.at(0u), first);
    call(rt, ctx, 0x08A5BAB8u, {self, frame.at(0u)});
    const u32 probe = call(rt, ctx, 0x08A9DCB0u, {0u});
    if (u8_at(rt, probe + 0x7Cu) != 0u) {
        give(ctx, probe);
        return;
    }
    const u32 made = call(rt, ctx, 0x08A9DCB0u, {0u});
    call(rt, ctx, 0x08A9C340u, {made});
}

// Dispatches on the second argument: 0 calls 0x08B77D5C(0); 1 calls the object at *second's vtable slot 0x3C and passes its result to 0x08B77D5C.
// v0 is 1 unless the last call left another value.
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
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB28D0u});
        const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
        call(rt, ctx, 0x08B77D5Cu, {result});
    }
}

} // namespace st_08A8A034
} // namespace gt::game

GT_DECOMP(0x08A8A034u, gt::game::st_08A8A034::func_08A8A034, gt::ReturnKind::Word);
GT_DECOMP(0x08A8C628u, gt::game::st_08A8A034::func_08A8C628, gt::ReturnKind::Word);
GT_DECOMP(0x08A907CCu, gt::game::st_08A8A034::func_08A907CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A9A048u, gt::game::st_08A8A034::func_08A9A048, gt::ReturnKind::Word);
GT_DECOMP(0x08A9DD70u, gt::game::st_08A8A034::func_08A9DD70, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0CACu, gt::game::st_08A8A034::func_08AA0CAC, gt::ReturnKind::Word);
