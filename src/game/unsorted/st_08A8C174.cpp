// Structured rewrites of functions from 08A8C174 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A8C174 {

using namespace gt::game::structured;

// self = a0, a1, a2 forwarded. Takes the object at self+0x30 (reports 0x08CB1CC0 through 0x08A5BB7C when null) and
// tail-calls 0x08A90644(object, a1, a2).
void func_08A8C5D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 object = word(rt, self + 0x30u);
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1CC0u});
    }
    tail_call(ctx, 0x08A90644u, {object, first, second});
}

// self = a0, arg = a1. Calls virtual +8 of the object at arg with (arg, word(self+0x78)), then takes word(self+0x30)
// (reports 0x08CB1CC0 when null) and tail-calls 0x08A907CC(object, arg).
void func_08A8C628(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    const u32 next = word(rt, self + 0x30u);
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, arg, 8u, {arg, word(rt, self + 0x78u)});
        if (next == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1CC0u});
    }
    tail_call(ctx, 0x08A907CCu, {next, arg});
}

// self = a0. Builds a temporary holder at frame+0 with 0x08A76AB4(temp, 0x08CF6ED8); when self is not that holder,
// 0x08A5BAD8(self, word(temp)) resets it; then destroys the temporary (0x08A5B9EC).
void func_08A8C6E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A76AB4u, {holder, 0x08CF6ED8u});
    if (self != holder) {
        call(rt, ctx, guest::holder_reset, {self, word(rt, holder)});
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// self = a0, value = a1, other = a2. Builds four stack holders: first (0x08A9DD14), second from the property of the
// object in first (0x08A9BC30, 0x08A7C0F0), third from 0x08CF6F04 and second (0x08A7B544), fourth from self and other
// (0x08A8CE2C). Calls virtual +0x28(self) on third's object and virtual +0x1C(value) on fourth's object, releasing
// first, then fourth, third and second.
void func_08A8D1E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 other = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(4u);
    const u32 third = frame.at(8u);
    const u32 fourth = frame.at(0xCu);
    call(rt, ctx, 0x08A9DD14u, {first});
    const u32 object = word(rt, first);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D6Cu});
    const u32 property = call(rt, ctx, 0x08A9BC30u, {object});
    call(rt, ctx, 0x08A7C0F0u, {second, property});
    call(rt, ctx, guest::holder_destroy, {first});
    call(rt, ctx, 0x08A7B544u, {third, 0x08CF6F04u, second});
    const u32 wrapper = word(rt, third);
    if (wrapper == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D74u});
    call_virtual(rt, ctx, wrapper, 0x28u, {wrapper, self});
    call(rt, ctx, 0x08A8CE2Cu, {fourth, self, other});
    const u32 result = word(rt, fourth);
    if (result != 0u) call_virtual(rt, ctx, result, 0x1Cu, {result, value});
    call(rt, ctx, guest::holder_destroy, {fourth});
    call(rt, ctx, guest::holder_destroy, {third});
    call(rt, ctx, guest::holder_destroy, {second});
}

// result = a0, self = a1, container_ref = a2, key = a3, tag = t0. Looks up key in container_ref's map at +0x24; when an
// entry is present and (tag == 8 or the node at entry+0x14 is of tag 8) it calls 0x08AAE5F0(container, key), else
// 0x08AAE214(result, &node) for a non-8 node. Otherwise copies a holder to frame+0x10 (0x08A5BAB8), makes a node of
// tag 5/1 (0x48 bytes, 0x08AAEBF0) or another tag (0x24 bytes, 0x08AAEB30), inserts it and stores the new holder
// with 0x08AAE678(container, key, &slot); then copies the slot into result (0x08AAE214) and releases it.
void func_08A8D308(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 self = argument(ctx, 1);
    const u32 container_ref = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    const u32 tag = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 object = word(rt, container_ref);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D54u});
    const u32 found = call(rt, ctx, 0x08C2B010u, {object + 0x24u, key});
    const u32 container = word(rt, container_ref);
    if (container == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D54u});
    const u32 header = container + 0x28u;
    if (found != header) {
        if (tag == 8u) {
            const u32 target = word(rt, container_ref);
            if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D54u});
            call(rt, ctx, 0x08AAE5F0u, {target, key});
        } else {
            const u32 node_ref = found + 0x14u;
            const u32 node = word(rt, found + 0x14u);
            if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D60u});
            if (word(rt, node + 0x14u) != 8u) {
                call(rt, ctx, 0x08AAE214u, {result, node_ref});
                give(ctx, result);
                return;
            }
            const u32 target = word(rt, container_ref);
            if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D54u});
            call(rt, ctx, 0x08AAE5F0u, {target, key});
        }
    }
    const u32 slot = frame.at(0x10u);
    call(rt, ctx, guest::holder_copy_2, {slot, 0x08CF6ED8u});
    if (tag == 5u || tag == 1u) {
        const u32 first = word(rt, self + 0x78u);
        const u32 node = call(rt, ctx, 0x08A5BC20u, {0x48u, 4u});
        call(rt, ctx, 0x08AAEBF0u, {node, container_ref, key, tag, self + 0x74u, first});
        put(rt, node, 0x08CD5618u);
        put(rt, node + 0x34u, node + 0x28u);
        put(rt, node + 0x38u, 0u);
        put(rt, node + 0x28u, 0u);
        put(rt, node + 0x2Cu, 0u);
        put(rt, node + 0x30u, node + 0x28u);
        put(rt, node + 0x44u, 0u);
        put(rt, node + 0x3Cu, 0u);
        put(rt, node + 0x40u, 0u);
        put(rt, frame.at(4u), node);
        call(rt, ctx, 0x08AAE204u, {frame.at(0xCu), frame.at(4u)});
        if (slot != frame.at(0xCu)) {
            call(rt, ctx, guest::holder_reset, {slot, word(rt, frame.at(0xCu))});
        }
        call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
    } else {
        const u32 second = word(rt, self + 0x78u);
        const u32 node = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
        call(rt, ctx, 0x08AAEB30u, {node, container_ref, key, tag, self + 0x74u, second});
        put(rt, frame.at(0u), node);
        call(rt, ctx, guest::holder_copy_2, {frame.at(8u), frame.at(0u)});
        call(rt, ctx, guest::holder_reset, {slot, word(rt, frame.at(8u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    }
    const u32 target = word(rt, container_ref);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1D54u});
    call(rt, ctx, 0x08AAE678u, {target, key, slot});
    call(rt, ctx, 0x08AAE214u, {result, slot});
    call(rt, ctx, guest::holder_destroy, {slot});
    give(ctx, result);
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
        call(rt, ctx, 0x08C2C09Cu, {vec, storage_end, slot});
    } else {
        if (storage_end != 0u) put(rt, storage_end, word(rt, slot));
        put(rt, vec + 4u, storage_end + 4u);
    }
    give(ctx, count);
}

// self = a0. When the object at self+0x30 (reporting 0x08CB1E08 when null) has a non-empty range at +0x1C/+0x20, makes
// a 0x3C-byte block (0x08A5BC20 with 4), initialises it (0x08AB50FC), copies its holder into self+0x30 via a stack
// slot, and releases the slot. Then weak-releases the owner at self+0x14 (0x08A5B930) and clears it.
void func_08A90888(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    const u32 block_slot = frame.at(0u);
    const u32 field = self + 0x30u;
    const u32 object = word(rt, field);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1E08u});
    const u32 begin = word(rt, object + 0x1Cu);
    const u32 end = word(rt, object + 0x20u);
    if (static_cast<s32>(end - begin) >> 2 != 0) {
        const u32 block = call(rt, ctx, 0x08A5BC20u, {0x3Cu, 4u});
        call(rt, ctx, 0x08AB50FCu, {block});
        put(rt, block_slot, block);
        call(rt, ctx, guest::holder_copy_2, {slot, block_slot});
        if (field != slot) {
            call(rt, ctx, guest::holder_reset, {field, word(rt, slot)});
        }
        call(rt, ctx, guest::holder_destroy, {slot});
    }
    const u32 owner = word(rt, self + 0x14u);
    give(ctx, owner);
    if (owner != 0u) call(rt, ctx, guest::object_release_weak, {owner});
    put(rt, self + 0x14u, 0u);
}

} // namespace st_08A8C174
} // namespace gt::game

GT_DECOMP(0x08A8C5D0u, gt::game::st_08A8C174::func_08A8C5D0, gt::ReturnKind::Word);
GT_DECOMP(0x08A8C628u, gt::game::st_08A8C174::func_08A8C628, gt::ReturnKind::Word);
GT_DECOMP(0x08A8C6E4u, gt::game::st_08A8C174::func_08A8C6E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A8D1E0u, gt::game::st_08A8C174::func_08A8D1E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A8D308u, gt::game::st_08A8C174::func_08A8D308, gt::ReturnKind::Word);
GT_DECOMP(0x08A907CCu, gt::game::st_08A8C174::func_08A907CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A90888u, gt::game::st_08A8C174::func_08A90888, gt::ReturnKind::Word);
