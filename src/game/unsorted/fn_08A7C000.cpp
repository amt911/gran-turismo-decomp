// Functions from 08A7C000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A7C054u, func_08A7C054, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_08A5D438(game, sp);
    call_pointer(game, word(game, word(game, self) + 0x10Cu), {self, sp, a1});
    call_pointer(game, word(game, word(game, self) + 0x118u), {self, sp, a2});
    const u32 flag = word(game, sp);
    gt_core_holder_destroy(game, sp);
    return (flag != 0u) ? 1u : 0u;
}

GT_FUNCTION(0x08A7C0D8u, func_08A7C0D8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A7C0E0u, func_08A7C0E0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A7C0E8u, func_08A7C0E8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A7C0F0u, func_08A7C0F0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

// func_08A7C0F8(x, y) -> func_08A9D93C(the registry (func_08A9DD14), y, a holder of x (func_08A7C0E0)).
GT_FUNCTION(0x08A7C0F8u, func_08A7C0F8, Word, (Game &game, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    (void)func_08A9DD14(game, frame.at(4u));
    put(game, frame.at(0u), x);
    (void)func_08A7C0E0(game, frame.at(8u), frame.at(0u));
    const u32 registry = word(game, frame.at(4u));
    if (registry == 0u) (void)gt_core_null_object_check(game);
    const u32 result = func_08A9D93C(game, registry, y, frame.at(8u));
    (void)gt_core_holder_destroy(game, frame.at(8u));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    return result;
}

GT_FUNCTION(0x08A7C230u, func_08A7C230, Word, (Game &game, u32 self)) {
    constexpr u32 kLockF450 = 0x08CFF450u;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLockF450);
    u32 object = word(game, self + 0x1Cu);
    if (object != 0u && word(game, object + 0x4u) == 0u) object = 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLockF450);
    return object;
}

GT_FUNCTION(0x08A7C28Cu, func_08A7C28C, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A7BC88(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A7C2F8u, func_08A7C2F8, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A7BC88(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A7C3A4u, func_08A7C3A4, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A7C2F8(game, out, source);
}

// 0x08A7C3E4: call 0x08A76AB4; tail 0x08A7C2F8.
GT_FUNCTION(0x08A7C3E4u, func_08A7C3E4, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, object, 0x08CF6ED8u);
    }
    return func_08A7C2F8(game, object, argument_value);
}

// func_08A7C424(this, holder) -> whether this's virtual +0x10C(&result, &key) leaves a result, for the key
// the held object's virtual +0x5C builds.
GT_FUNCTION(0x08A7C424u, func_08A7C424, Word, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x30u);
    (void)func_08A5D438(game, frame.at(4u));
    const u32 handler = word(game, word(game, self) + 0x10Cu);
    const u32 object = word(game, holder);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x5Cu), {frame.at(0u), object});
    (void)call_address(game, handler, {self, frame.at(4u), frame.at(0u)});
    (void)func_08A69D68(game, frame.at(0u));
    const u32 result = word(game, frame.at(4u));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    return result != 0u ? 1u : 0u;
}

// func_08A7C4CC(out, a, p) -> out: emptied, then func_08A7BFD0(a, out, &v) with v = *p's virtual +0x5C.
GT_FUNCTION(0x08A7C4CCu, func_08A7C4CC, Word, (Game &game, u32 out, u32 a, u32 p)) {
    Frame frame(game, 0x20u);
    (void)func_08A76AA0(game, out);
    const u32 object = word(game, p);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x5Cu), {frame.at(0u), object});
    (void)func_08A7BFD0(game, a, out, frame.at(0u));
    (void)func_08A69D68(game, frame.at(0u));
    return out;
}

// func_08A7C5C8(this, p) -> this's virtual +0x110 (this, func_08A5D444(*p), p).
GT_FUNCTION(0x08A7C5C8u, func_08A7C5C8, Void, (Game &game, u32 self, u32 p)) {
    const u32 method = word(game, word(game, self) + 0x110u);
    const u32 object = word(game, p);
    u32 value;
    {
        Frame frame(game, 0x20u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        value = func_08A5D444(game, object);
    }
    call_address(game, method, {self, value, p});
}

GT_FUNCTION(0x08A7C63Cu, func_08A7C63C, Void, (Game &game, u32 self, u32 holder, u32 text)) {
    // Gets the object's name and passes it with a1's second argument to the handler.
    Frame frame(game, 0x30u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x5Cu), {frame.at(4u), object});
    func_08A76ABC(game, frame.at(0u), text);
    func_08C2045C(game, self, frame.at(4u), frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    func_08A69D68(game, frame.at(4u));
}

GT_FUNCTION(0x08A7C82Cu, func_08A7C82C, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    (void)func_08A74F00(game, frame.at(0u), a1, a2);
    (void)func_08A7C5C8(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A7C868(this) -> func_08A5B9EC(&local), after func_08A74A4C(&local) and func_08A7C5C8(this,
// &local): a temporary built, filled and destroyed.
GT_FUNCTION(0x08A7C868u, func_08A7C868, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    (void)func_08A74A4C(game, frame.at(0u), a1, a2);
    (void)func_08A7C5C8(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// Calls 08A69654 on the local slot, 08A74F00 on the slot copy, 08A7C5C8 on this, 08A5B9EC and 08A69D68 on the copy and the slot.
GT_FUNCTION(0x08A7C8A4u, func_08A7C8A4, Void, (Game &game, u32 self, u32 a1, u32 extra)) {
    Frame frame(game, 0x20u);
    const u32 frame_base = frame.at(0u);
    const u32 buffer = frame_base + 4u;
    func_08A69654(game, frame_base, a1);
    func_08A74F00(game, buffer, frame_base, extra);
    func_08A7C5C8(game, self, buffer);
    gt_core_holder_destroy(game, buffer);
    func_08A69D68(game, frame_base);
}

GT_FUNCTION(0x08A7C910u, func_08A7C910, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 pair_value = sp + 4u;
    func_08A69654(game, sp, a1);
    func_08A74A4C(game, pair_value, sp, a2);
    func_08A7C5C8(game, a0, pair_value);
    gt_core_holder_destroy(game, pair_value);
    func_08A69D68(game, sp);
}

GT_FUNCTION(0x08A7C97Cu, func_08A7C97C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 pair_value = sp + 4u;
    func_08A69B3C(game, sp, a1);
    func_08A74F00(game, pair_value, sp, a2);
    func_08A7C5C8(game, a0, pair_value);
    gt_core_holder_destroy(game, pair_value);
    func_08A69D68(game, sp);
}

GT_FUNCTION(0x08A7C9E8u, func_08A7C9E8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 pair_value = sp + 4u;
    func_08A69B3C(game, sp, a1);
    func_08A74A4C(game, pair_value, sp, a2);
    func_08A7C5C8(game, a0, pair_value);
    gt_core_holder_destroy(game, pair_value);
    func_08A69D68(game, sp);
}

// 0x08A7CA54 (a0 = object, a1 = source, a2 = value): 0x08A924F0(sp+4, &value), 0x08A91A38(sp+8, source, sp+4), the pair
// goes to 0x08A7C5C8(object, sp+8), then both temporaries are released, the first one last.
GT_FUNCTION(0x08A7CA54u, func_08A7CA54, Void, (Game &game, u32 self, u32 source, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(4);
    const u32 second = frame.at(8);
    put(game, frame.at(0), value);
    func_08A924F0(game, first, frame.at(0));
    func_08A91A38(game, second, source, first);
    func_08A7C5C8(game, self, second);
    gt_core_holder_destroy(game, second);
    gt_core_holder_destroy(game, first);
}

GT_FUNCTION(0x08A7CAD4u, func_08A7CAD4, Void, (Game &game, u32 self, u32 a1, u32 x)) {
    Frame frame(game, 0x20u);
    (void)func_08A69B3C(game, frame.at(0u), a1);
    (void)func_08A7CA54(game, self, frame.at(0u), x);
    (void)func_08A69D68(game, frame.at(0u));
}

// 0x08A7CB5C (76 B): builds a block at sp, 0x08A7CB20(a0, sp, a2), then 0x08A69D68(sp).
GT_FUNCTION(0x08A7CB5Cu, func_08A7CB5C, Void, (Game &game, u32 self, u32 a1, u32 third)) {
    Frame frame(game, 0x20u);
    func_08A69B3C(game, frame.at(0u), a1);
    func_08A7CB20(game, self, frame.at(0u), third);
    func_08A69D68(game, frame.at(0u));
}

// func_08A7CBA8(this) -> func_08A5B9EC(&local), with the local built by func_08A7B544 and filled by
// func_08A7C5C8(this, &local) (as func_08A7C868).
GT_FUNCTION(0x08A7CBA8u, func_08A7CBA8, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    (void)func_08A7B544(game, frame.at(0u), a1, a2);
    (void)func_08A7C5C8(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A7CBE4 / func_08A7CAD4(this, _, x): a local made by func_08A69B3C, func_08A7CBA8 / func_08A7CA54(this,
// local, x), then the local released (func_08A69D68).
GT_FUNCTION(0x08A7CBE4u, func_08A7CBE4, Void, (Game &game, u32 self, u32 a1, u32 x)) {
    Frame frame(game, 0x20u);
    (void)func_08A69B3C(game, frame.at(0u), a1);
    (void)func_08A7CBA8(game, self, frame.at(0u), x);
    (void)func_08A69D68(game, frame.at(0u));
}

// func_08A7CC30(this, x): func_08A7C5C8(this, &v) for v = func_08A91A38(func_08A7BCC0(x), the wrapper
// func_08A924F0 makes of x).
GT_FUNCTION(0x08A7CC30u, func_08A7CC30, Void, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x30u);
    put(game, frame.at(0u), x);
    (void)func_08A924F0(game, frame.at(4u), frame.at(0u));
    const u32 kind = func_08A7BCC0(game, x);
    (void)func_08A91A38(game, frame.at(8u), kind, frame.at(4u));
    (void)func_08A7C5C8(game, self, frame.at(8u));
    (void)gt_core_holder_destroy(game, frame.at(8u));
    gt_core_holder_destroy(game, frame.at(4u));
}

// func_08A7CE50(this, holder): func_08A7C5C8(this, &v) for the value func_08A7B544(&v, func_08A7BCC0(object),
// holder) builds from the held object.
GT_FUNCTION(0x08A7CE50u, func_08A7CE50, Void, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 kind = func_08A7BCC0(game, object);
    (void)func_08A7B544(game, frame.at(0u), kind, holder);
    (void)func_08A7C5C8(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A7D140(_, a, mode, key): in mode 1, the object func_08A7C3A4 gives gets its virtual +0x108 with
// func_08A6BF80 of the value func_08A6C410 makes of key.
GT_FUNCTION(0x08A7D140u, func_08A7D140, Void, (Game &game, u32, u32 a1, u32 mode, u32 key)) {
    if (mode != 1u) return;
    Frame frame(game, 0x30u);
    (void)func_08A7C3A4(game, frame.at(0u), a1);
    (void)func_08A6C410(game, frame.at(4u), key);
    const u32 target = word(game, frame.at(0u));
    if (target == 0u) (void)gt_core_null_object_check(game);
    const u32 handler = word(game, word(game, target) + 0x108u);
    const u32 source = word(game, frame.at(4u));
    if (source == 0u) (void)gt_core_null_object_check(game);
    const u32 value = func_08A6BF80(game, source);
    (void)call_address(game, handler, {target, value});
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A7D1F8(this, out): func_08C27DC8(out, +0x2C, +0x24) under the registry lock.
GT_FUNCTION(0x08A7D1F8u, func_08A7D1F8, Void, (Game &game, u32 self, u32 a1)) {
    constexpr u32 kRegistryLock = 0x08CFF450u;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kRegistryLock);
        (void)func_08C27DC8(game, a1, word(game, self + 44u), self + 36u);
    }
    gt_libc_page_heap_heap_unlock(game, kRegistryLock);
}

// func_08A7D24C(self = a0): clears a list under a lock. v0 = [0x08CF6FDC]; when self[0x18] already equals it nothing is done (and v0 is that word). Otherwise func_08B344E0(0x08CFF450) takes the lock, a temporary at sp is made from self + 0x18 (func_08A6972C), self + 0x18 is set to [0x08CF6FDC] (func_08A6A23C(self + 0x18, 0x08CF6FDC)) and every node of the list at self + 0x20 (sentinel self + 0x24, first node at s4[0xC],
// next node func_08B5F100(node), node payload at node[0x14], a null payload reports through func_08A5BB7C(0x08CB1358)) gets func_08AAD700(0x08CF705C, self, func_08A5D444(payload)) and func_08A5D460(payload, self). The list is then emptied: func_08C00860(self + 0x20, self[0x28]), self[0x30] = self[0x2C] = sentinel, self[0x34] = 0, self[0x28] = 0; func_08A6A23C(self + 0x18, sp), func_08A69D68(sp) and func_08B3457C(0x08CFF450) end it.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (payload == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1358u});`.
GT_FUNCTION(0x08A7D24Cu, func_08A7D24C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 s6 = self + 0x18u;
    const u32 reference = word(game, 0x08CF6FDCu);
    if (word(game, self + 0x18u) == reference) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, 0x08CFF450u);
    func_08A6972C(game, frame.at(0u), s6);
    const u32 s4 = self + 0x20u;
    func_08A6A23C(game, s6, 0x08CF6FDCu);
    const u32 s3 = self + 0x24u;
    u32 node = word(game, s4 + 0xCu);
    if (node != s3) {
        do {
            u32 payload = word(game, node + 0x14u);
            if (payload == 0u) (void)gt_core_null_object_check(game);
            const u32 text = func_08A5D444(game, payload);
            func_08AAD700(game, 0x08CF705Cu, self, text);
            payload = word(game, node + 0x14u);
            if (payload == 0u) (void)gt_core_null_object_check(game);
            func_08A5D460(game, payload, self);
            node = func_08B5F100(game, node);
        } while (s3 != node);
    }
    const u32 root = word(game, s4 + 8u);
    func_08C00860(game, s4, root);
    put(game, s4 + 0x10u, s3);
    put(game, s4 + 0x14u, 0u);
    put(game, s4 + 0xCu, s3);
    put(game, s4 + 8u, 0u);
    func_08A6A23C(game, s6, frame.at(0u));
    func_08A69D68(game, frame.at(0u));
    gt_libc_page_heap_heap_unlock(game, 0x08CFF450u);
}

// func_08A7D398(this): func_08A77FF8(this), func_08A7D24C(this), then func_08A7BE18(this, 0).
GT_FUNCTION(0x08A7D398u, func_08A7D398, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A77FF8(game, self);
        (void)func_08A7D24C(game, self);
    }
    return func_08A7BE18(game, self, 0u);
}

// 0x08A7D418 (a0 = a result, a1 = an argument): a new 0x2C-byte object (0x08B62344), vtable 0x08CD4108 (after 0x08CD1F30 for
// 0x08A76AA0(+4)), 0x08A76AAC(+8, frame word = a1), an empty list at +0xC (head +0x10) filled by 0x08A7D1F8(a1, list); the first
// and last links go to +0x24 / +0x28 and 0x08A851CC(result, object) takes it; v0 = the result.
GT_FUNCTION(0x08A7D418u, func_08A7D418, Word, (Game &game, u32 result, u32 argument_value)) {
    Frame frame(game, 0x30u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x2Cu));
    put(game, object, 0x08CD1F30u);
    func_08A76AA0(game, object + 4u);
    const u32 list = object + 0xCu;
    const u32 head = object + 0x10u;
    put(game, object, 0x08CD4108u);
    put(game, frame.at(0), argument_value);
    func_08A76AAC(game, object + 8u, frame.at(0));
    put(game, list + 0xCu, head);
    put(game, list + 0x10u, head);
    put(game, list + 0x14u, 0u);
    put(game, list + 4u, 0u);
    put(game, list + 8u, 0u);
    put(game, object + 0x24u, 0u);
    put(game, object + 0x28u, 0u);
    func_08A7D1F8(game, argument_value, list);
    const u32 first = word(game, list + 0xCu);
    put(game, object + 0x28u, head);
    put(game, object + 0x24u, first);
    func_08A851CC(game, result, object);
    return result;
}

// func_08A7D4E4(this): destructor — vtable, func_08C00860(this + 0x20, +0x28), func_08A5B930(+0x1C),
// func_08A69D68(this + 0x18), then func_08A780B0(this).
GT_FUNCTION(0x08A7D4E4u, func_08A7D4E4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CB6DA8u);
    {
        Frame frame(game, 0x10u);
        (void)func_08C00860(game, self + 0x20u, word(game, self + 0x28u));
        if (const u32 object = word(game, self + 0x1Cu); object != 0u) (void)gt_core_object_release_weak(game, object);
        func_08A69D68(game, self + 0x18u);
    }
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A7D53Cu, func_08A7D53C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CB6DA8u);
        func_08C00860(game, self + 0x20u, word(game, self + 0x28u));
        const u32 member = word(game, self + 0x1Cu);
        if (member != 0u) gt_core_object_release_weak(game, member);
        func_08A69D68(game, self + 0x18u);
    }
    return func_08A780B0(game, self);
}

// func_08A7D594(this): deleting destructor of func_08A7E914's objects — the tree +0x20 erased (func_08C00860),
// the reference +0x1C released, the value +0x18 destroyed, base func_08A780B0, 56 bytes freed.
GT_FUNCTION(0x08A7D594u, func_08A7D594, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CB6DA8u);
    {
        Frame frame(game, 0x10u);
        (void)func_08C00860(game, self + 32u, word(game, self + 40u));
        if (const u32 reference = word(game, self + 28u); reference != 0u) (void)gt_core_object_release_weak(game, reference);
        (void)func_08A69D68(game, self + 24u);
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

// func_08A7D5FC(this, holder *out, key): under the registry lock, out = what the registry holds for (this,
// key) (func_08AAD8BC); when it holds nothing, out = the null value (func_08A5D414), then key's entry of the
// map +0x20, and the registry takes it (func_08AAD93C).
GT_FUNCTION(0x08A7D5FCu, func_08A7D5FC, Word, (Game &game, u32 self, u32 out, u32 key)) {
    constexpr u32 kRegistryLock = 0x08CFF450u;
    constexpr u32 kRegistry = 0x08CF705Cu;
    constexpr u32 kNullValue = 0x08CF6ED8u;
    Frame frame(game, 0x30u);
    (void)gt_libc_page_heap_heap_lock(game, kRegistryLock);
    if (func_08AAD8BC(game, kRegistry, out, self, key) == 0u) {
        (void)func_08A5D414(game, frame.at(0u), kNullValue);
        if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
        (void)gt_core_holder_destroy(game, frame.at(0u));
        const u32 map = self + 32u;
        if (word(game, map + 20u) != 0u) {
            if (const u32 it = func_08C27D1C(game, map, key); it != self + 36u && out != it + 20u)
                (void)gt_core_holder_reset(game, out, word(game, it + 20u));
        }
        (void)func_08AAD93C(game, kRegistry, self, key, out);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kRegistryLock));
}

GT_FUNCTION(0x08A7D708u, func_08A7D708, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08A7D5FC(game, a0, a1, a2);
}

GT_FUNCTION(0x08A7D710u, func_08A7D710, Void, (Game &game, u32 result, u32 list, u32 out, u32 source)) {
    constexpr u32 kNullRef = 0x08CF6ED8u;
    Frame frame(game, 0x80u);
    put(game, frame.at(0x40u), result);  // the asm reloads a0 from this slot before 0x08A7C0E0 / 0x08A7C0F0
    const s32 count = static_cast<s32>(func_08A759BC(game, source));
    if (count <= 0) {
        func_08A7C0E0(game, word(game, frame.at(0x40u)), kNullRef);
        return;
    }
    func_08A759E0(game, frame.at(0x30u), source, 0u);
    u32 tag = word(game, 0x08CF6F04u);
    u32 value = word(game, frame.at(0x30u));
    func_08A69D68(game, frame.at(0x30u));
    if (value == tag) {
        const u32 key = frame.at(0x28u);
        const u32 holder = frame.at(0x24u);
        func_08A759E0(game, key, source, 0u);
        func_08A9DD14(game, holder);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 name = func_08A9BC30(game, object);
        func_08A7B544(game, frame.at(0x2Cu), key, name);
        {
            u32 holder = frame.at(0x2Cu);
            if (out != holder) gt_core_holder_reset(game, out, word(game, holder));
        }
        gt_core_holder_destroy(game, frame.at(0x2Cu));
        gt_core_holder_destroy(game, holder);
        func_08A69D68(game, key);
    } else {
        func_08A759E0(game, frame.at(0x20u), source, 0u);
        tag = word(game, 0x08CF6F18u);
        value = word(game, frame.at(0x20u));
        func_08A69D68(game, frame.at(0x20u));
        if (value == tag) {
            const u32 key = frame.at(0x18u);
            func_08A759E0(game, key, source, 0u);
            {
                u32 destination = frame.at(0x14u);
                u32 slot = frame.at(0x10u);
                put(game, slot, list);
                func_08A7C0E0(game, destination, slot);
            }
            func_08A7B544(game, frame.at(0x1Cu), key, frame.at(0x14u));
            {
                u32 holder = frame.at(0x1Cu);
                if (out != holder) gt_core_holder_reset(game, out, word(game, holder));
            }
            gt_core_holder_destroy(game, frame.at(0x1Cu));
            gt_core_holder_destroy(game, frame.at(0x14u));
            func_08A69D68(game, key);
        } else {
            const u32 table = word(game, list);
            const u32 method = word(game, table + 0x10Cu);
            func_08A759E0(game, frame.at(0xCu), source, 0u);
            call_address(game, method, {list, out, frame.at(0xCu)});
            func_08A69D68(game, frame.at(0xCu));
        }
    }

    if (word(game, out) == 0u) {
        func_08A7C0E0(game, word(game, frame.at(0x40u)), kNullRef);
        return;
    }
    const u32 chain = frame.at(0x34u);
    const u32 scratch = frame.at(0x38u);
    {
        u32 slot = frame.at(8u);
        put(game, slot, list);
        func_08A7C0E0(game, chain, slot);
    }
    func_08A76AA0(game, scratch);
    bool emptied = false;
    if (count >= 2) {
        u32 item = word(game, out);
        for (s32 index = 1;;) {
            if (item == 0u) gt_core_null_object_check(game);
            const u32 table = word(game, item);
            const u32 method = word(game, table + 0x1Cu);
            func_08A76AA0(game, frame.at(4u));
            call_address(game, method, {item, scratch, frame.at(4u)});
            gt_core_holder_destroy(game, frame.at(4u));
            func_08A7C28C(game, chain, scratch);
            const u32 next = word(game, chain);
            if (next == 0u) gt_core_null_object_check(game);
            const u32 next_table = word(game, next);
            const u32 append = word(game, next_table + 0x10Cu);
            func_08A759E0(game, frame.at(0u), source, static_cast<u32>(index));
            call_address(game, append, {next, out, frame.at(0u)});
            func_08A69D68(game, frame.at(0u));
            item = word(game, out);
            if (item == 0u) {
                emptied = true;
                break;
            }
            ++index;
            if (index == count) break;
        }
    }
    if (emptied) {
        func_08A7C0E0(game, word(game, frame.at(0x40u)), kNullRef);
    } else {
        func_08A7C0F0(game, word(game, frame.at(0x40u)), chain);
    }
    gt_core_holder_destroy(game, scratch);
    gt_core_holder_destroy(game, chain);
}

// func_08A7DA34(out, scope, holder *result, key) -> out: when func_08A759BC(key) is positive, the scopes from
// scope (next func_08A7C230) are asked (func_08A7D710) until result is set — out then wraps the answer
// (func_08A7C0F0) — else out = the shared default (func_08A7C0E0 with kLookupTable).
GT_FUNCTION(0x08A7DA34u, func_08A7DA34, Void, (Game &game, u32 out, u32 scope, u32 result, u32 key)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x30u);
    if (static_cast<s32>(func_08A759BC(game, key)) > 0) {
        for (u32 node = scope; node != 0u;) {
            (void)func_08A7D710(game, frame.at(0u), node, result, key);
            if (word(game, result) != 0u) {
                (void)func_08A7C0F0(game, out, frame.at(0u));
                (void)gt_core_holder_destroy(game, frame.at(0u));
                return;
            }
            node = func_08A7C230(game, node);
            (void)gt_core_holder_destroy(game, frame.at(0u));
        }
    }
    (void)func_08A7C0E0(game, out, kLookupTable);
}

GT_FUNCTION(0x08A7DB1Cu, func_08A7DB1C, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 slot = sp + 4u;
    func_08A5D438(game, slot);
    func_08A7DA34(game, sp, self, slot, a1);
    gt_core_holder_destroy(game, sp);
    call_pointer(game, word(game, word(game, self) + 0x118u), {self, slot, a2});
    const u32 flag = word(game, slot);
    gt_core_holder_destroy(game, slot);
    return (flag != 0u) ? 1u : 0u;
}

// func_08A7DBB0(this, x, y) -> whether this's virtual +0x114(x, &result) leaves a result, after
// func_08A7DA34(&t, this, &result, y).
GT_FUNCTION(0x08A7DBB0u, func_08A7DBB0, Void, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    (void)func_08A5D438(game, frame.at(4u));
    (void)func_08A7DA34(game, frame.at(0u), self, frame.at(4u), y);
    (void)gt_core_holder_destroy(game, frame.at(0u));
    call_pointer(game, word(game, word(game, self) + 0x114u), {self, x, frame.at(4u)});
    (void)gt_core_holder_destroy(game, frame.at(4u));
}

// func_08A7DCD8(this, a, b) -> whether the holder word of the local {func_08A5D438} is positive after func_08A7D710(&t, this, &local, b), the
// virtual +0x114(this, a, &local); the locals released.
GT_FUNCTION(0x08A7DCD8u, func_08A7DCD8, Void, (Game &game, u32 self, u32 a, u32 b)) {
    Frame frame(game, 0x30u);
    const u32 local = frame.at(4u);
    (void)func_08A5D438(game, local);
    (void)func_08A7D710(game, frame.at(0u), self, local, b);
    (void)gt_core_holder_destroy(game, frame.at(0u));
    call_pointer(game, word(game, word(game, self) + 276u), {self, a, local});
    (void)gt_core_holder_destroy(game, local);
}

// func_08A7DD6C(_, out, holder): with no object, out = a fresh func_08A76AA0 value; otherwise the object's
// virtual +0x1C(out, &fresh).
GT_FUNCTION(0x08A7DD6Cu, func_08A7DD6C, Void, (Game &game, u32, u32 out, u32 holder)) {
    Frame frame(game, 0x20u);
    if (word(game, holder) == 0u) {
        (void)func_08A76AA0(game, frame.at(0u));
        if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    } else {
        (void)func_08A76AA0(game, frame.at(4u));
        const u32 object = word(game, holder);
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, out, frame.at(4u)});
        gt_core_holder_destroy(game, frame.at(4u));
    }
}

// func_08A7DE18(this, key): under the registry lock, removes key's entry from the map +0x20 (header +0x24):
// the registry forgets this (func_08AAD700 with func_08A5D444 of the value), the value detaches
// (func_08A5D460), the 24-byte node is unlinked (func_08B5F444) and freed, the count +0x34 drops.
GT_FUNCTION(0x08A7DE18u, func_08A7DE18, Void, (Game &game, u32 self, u32 key)) {
    constexpr u32 kRegistryLock = 0x08CFF450u;
    constexpr u32 kRegistry = 0x08CF705Cu;
    const u32 map = self + 32u, header = self + 36u;
    {
        Frame frame(game, 0x20u);
        (void)gt_libc_page_heap_heap_lock(game, kRegistryLock);
        if (word(game, map + 20u) != 0u) {
            if (const u32 it = func_08C27D74(game, map, key); it != header) {
                u32 value = word(game, it + 20u);
                if (value == 0u) (void)gt_core_null_object_check(game);
                (void)func_08AAD700(game, kRegistry, self, func_08A5D444(game, value));
                value = word(game, it + 20u);
                if (value == 0u) (void)gt_core_null_object_check(game);
                (void)func_08A5D460(game, value, self);
                const u32 node = func_08B5F444(game, it, header);
                (void)gt_core_holder_destroy(game, node + 20u);
                (void)func_08A69D68(game, node + 16u);
                (void)func_08A5BC54(game, node);
                put(game, map + 20u, word(game, map + 20u) - 1u);
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, kRegistryLock);
}

// 0x08A7E450 (a0 = self, a1 = other): when the two differ, self's sub-object at +0x18 is compared with 0x08A6A23C,
// the link at +0x1C is replaced by other's (releasing the old ones through 0x08A5BA08 / 0x08A5B930) and +0x20 is
// copied through 0x08C280A0. v0 = self.
GT_FUNCTION(0x08A7E450u, func_08A7E450, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    if (self != other) {
        func_08A6A23C(game, self + 0x18u, other + 0x18u);
        const u32 other_link = word(game, other + 0x1Cu);
        if (other_link != 0u) gt_core_object_retain_weak(game, other_link);
        const u32 self_link = word(game, self + 0x1Cu);
        if (self_link != 0u) gt_core_object_release_weak(game, self_link);
        put(game, self + 0x1Cu, word(game, other + 0x1Cu));
        func_08C280A0(game, self + 0x20u, other + 0x20u);
    }
    return self;
}

// 08A7E5E8: own copy of the shared body. At the 08C27F70 call a1 holds the source word at +0x28 and a2 the
// address self + 0x24, both loaded just before the branch.
GT_FUNCTION(0x08A7E5E8u, func_08A7E5E8, Word, (Game &game, u32 self, u32 src)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08A782D8(game, self, src);
    put(game, self, 0x08CB6DA8u);
    const u32 counter = 0x08CFF05Cu;
    const u32 old = word(game, counter);
    put(game, counter, old + 1u);
    put(game, self + 0x14u, old);
    result = func_08A6972C(game, self + 0x18u, src + 0x18u);
    const u32 a0v = word(game, src + 0x1Cu);
    put(game, self + 0x1Cu, a0v);
    if (a0v != 0u) result = gt_core_object_retain_weak(game, a0v);
    const u32 s0 = self + 0x20u;
    const u32 s2b = src + 0x20u;
    put(game, s0 + 8u, 0u);
    const u32 a2v = self + 0x24u;
    const u32 a1v = word(game, s2b + 8u);
    put(game, s0 + 0x14u, 0u);
    put(game, s0 + 4u, 0u);
    put(game, s0 + 0xCu, a2v);
    put(game, s0 + 0x10u, a2v);
    if (a1v != 0u) {
        const u32 r = func_08C27F70(game, s0, a1v, a2v);
        put(game, self + 0x28u, r);
        u32 node = r;
        for (;;) {
            const u32 nxt = word(game, node + 8u);
            if (nxt == 0u) break;
            node = nxt;
        }
        put(game, self + 0x2Cu, node);
        u32 n = word(game, self + 0x28u);
        for (;;) {
            const u32 nxt = word(game, n + 0xCu);
            if (nxt == 0u) break;
            n = nxt;
        }
        put(game, s0 + 0x10u, n);
        const u32 tail = word(game, s2b + 0x14u);
        put(game, s0 + 0x14u, tail);
        return tail;
    }
    return result;
}

// func_08A7E7E8(this, a, b): unless a is the shared value at 0x08CF6FDC, func_08A5D424's object for b gets
// virtual +0x30(this); then func_08A7E6E0(this, a, b).
GT_FUNCTION(0x08A7E7E8u, func_08A7E7E8, Void, (Game &game, u32 self, u32 a, u32 b)) {
    if (word(game, a) == word(game, 0x08CF6FDCu)) return;
    Frame frame(game, 0x30u);
    (void)func_08A5D424(game, frame.at(0u), b);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x30u), {object, self});
    (void)gt_core_holder_destroy(game, frame.at(0u));
    func_08A7E6E0(game, self, a, b);
}

// func_08A7E88C(this, x): base func_08A76ACC(this, x), the vtable, a fresh id (+0x14) from the counter at
// 0x08CFF05C, func_08A6972C(this + 0x18, x), then an empty tree at +0x20.
GT_FUNCTION(0x08A7E88Cu, func_08A7E88C, Void, (Game &game, u32 self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A76ACC(game, self);
        put(game, self, 0x08CB6DA8u);
        const u32 id = word(game, 0x08CFF05Cu);
        put(game, 0x08CFF05Cu, id + 1u);
        put(game, self + 0x14u, id);
        (void)func_08A6972C(game, self + 0x18u, x);
    }
    const u32 header = self + 0x24u;
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x30u, header);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, header);
}

// func_08A7E914(this, x): constructor — base func_08A76ACC, vtable 0x08CB6DA8, +0x14 = the next id (counter
// at 0x08CFF05C), +0x18 = x (kHolderFrom), +0x1C cleared and an empty tree at +0x20.
GT_FUNCTION(0x08A7E914u, func_08A7E914, Void, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x10u);
    (void)func_08A76ACC(game, self);
    put(game, self, 0x08CB6DA8u);
    const u32 id = word(game, 0x08CFF05Cu);
    put(game, 0x08CFF05Cu, id + 1u);
    put(game, self + 20u, id);
    (void)func_08A6972C(game, self + 24u, x);
    put(game, self + 28u, 0u);
    put(game, self + 48u, self + 36u);
    put(game, self + 52u, 0u);
    put(game, self + 36u, 0u);
    put(game, self + 40u, 0u);
    put(game, self + 44u, self + 36u);
}

// func_08A7E99C(result, holder, type, key): when the word type->+0 is the table type 0x08CF6FA0, holder->+0
// (func_08A5BB7C(0x08CB1360) when 0) fills a frame tree map through func_08A7D1F8, and every (key +0x10, value +0x14) node
// in order (func_08B5F100 steps) goes to func_08A7E360(result, &key, &value); func_08C00860 frees the tree. Otherwise
// holder->+0's virtual slot 0x10C(object, &value, type) fills a value object, and when it is set func_08A7E360(result,
// type when key->+0 is the type 0x08CF6FDC else key, &value); the value object is destroyed.
GT_FUNCTION(0x08A7E99Cu, func_08A7E99C, Void, (Game &game, u32 result, u32 holder, u32 type, u32 key)) {
    Frame frame(game, 0x40u);
    const u32 value = frame.at(0u);
    if (word(game, type) == word(game, 0x08CF6FA0u)) {
        const u32 object = word(game, holder);
        const u32 header = frame.at(4u);
        put(game, frame.at(0x14u), 0u);
        put(game, header, 0u);
        put(game, header + 4u, 0u);
        put(game, header + 8u, header);
        put(game, header + 0xCu, header);
        if (object == 0u) gt_core_null_object_check(game);
        func_08A7D1F8(game, object, value);
        for (u32 node = word(game, header + 8u); node != header;) {
            func_08A7E360(game, result, node + 0x10u, node + 0x14u);
            node = func_08B5F100(game, node);
        }
        func_08C00860(game, value, word(game, header + 4u));
        return;
    }
    func_08A5D438(game, value);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x10Cu, {object, value, type});
    if (word(game, value) != 0u) {
        const u32 which = word(game, key) == word(game, 0x08CF6FDCu) ? type : key;
        func_08A7E360(game, result, which, value);
    }
    gt_core_holder_destroy(game, value);
}

// func_08A7EAD8(this, a, b, c): two holders made by func_08A69654(&h1, b) and func_08A69654(&h0, c); func_08A7E99C(this, a, &h1, &h0);
// both released (func_08A69D68).
GT_FUNCTION(0x08A7EAD8u, func_08A7EAD8, Void, (Game &game, u32 self, u32 a, u32 b, u32 c)) {
    Frame frame(game, 0x30u);
    (void)func_08A69654(game, frame.at(4u), b);
    (void)func_08A69654(game, frame.at(0u), c);
    (void)func_08A7E99C(game, self, a, frame.at(4u), frame.at(0u));
    (void)func_08A69D68(game, frame.at(0u));
    (void)func_08A69D68(game, frame.at(4u));
}

// func_08A7EB58(_, first, mode, pair): mode 2 builds values from pair and first (func_08A7C3A4), takes the value
// (pair+4)->slot 0x5C and calls func_08A7E99C(first value's object, pair value, it, 0x08CF6FDC); mode 3 takes the
// slot-0x5C values of pair+4 and pair+8 and passes both. Null objects go to func_08A5BB7C with the message
// 0x08CB1360 / 0x08CB1350 first. Any other mode returns 3.
GT_FUNCTION(0x08A7EB58u, Module_import, Word, (Game &game, u32, u32 first, u32 mode, u32 pair)) {
    Frame frame(game, 0x40u);
    const auto object_at = [&](u32 address) {
        const u32 object = word(game, address);
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    if (mode == 2u) {
        const u32 paired = frame.at(0x14u);
        const u32 held = frame.at(0x10u);
        const u32 value = frame.at(0xCu);
        func_08A7C3A4(game, paired, pair);
        func_08A7C3A4(game, held, first);
        const u32 target = word(game, held);
        if (target == 0u) gt_core_null_object_check(game);
        const u32 source = object_at(pair + 4u);
        call_virtual(game, source, 0x5Cu, {value, source});
        func_08A7E99C(game, target, paired, value, 0x08CF6FDCu);
        func_08A69D68(game, value);
        gt_core_holder_destroy(game, held);
        return gt_core_holder_destroy(game, paired);
    }
    if (mode != 3u) {
        return 3u;
    }
    const u32 paired = frame.at(0x14u);
    const u32 held = frame.at(8u);
    const u32 value = frame.at(4u);
    const u32 other = frame.at(0u);
    func_08A7C3A4(game, paired, pair);
    func_08A7C3A4(game, held, first);
    const u32 target = word(game, held);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 source = object_at(pair + 4u);
    call_virtual(game, source, 0x5Cu, {value, source});
    const u32 second = object_at(pair + 8u);
    call_virtual(game, second, 0x5Cu, {other, second});
    func_08A7E99C(game, target, paired, value, other);
    func_08A69D68(game, other);
    func_08A69D68(game, value);
    gt_core_holder_destroy(game, held);
    return gt_core_holder_destroy(game, paired);
}

// With exactly one argument reads a property of it, then stores the string result in the output.
GT_FUNCTION(0x08A7F140u, Module_load, Word, (Game &game, u32 output, u32 a1, u32 count, u32 values)) {
    Frame frame(game, 0x30u);
    u32 value = 0u;
    if (count == 1u) {
        func_08A7C3A4(game, frame.at(0xCu), a1);
        const u32 target = word(game, frame.at(0xCu));
        if (target == 0u) gt_core_null_object_check(game);
        const u32 source = word(game, values);
        if (source == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, source);
        call_pointer(game, word(game, table + 0xCu), {frame.at(8u), source});
        value = func_08A7C194(game, target, frame.at(8u));
        const u32 text = word(game, frame.at(8u));
        const u32 header = text - 0xCu;
        if (header != 0x08D74FD0u) {
            if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
                func_08B8542C(game, header);
        }
        gt_core_holder_destroy(game, frame.at(0xCu));
    }
    adhoc_new_bool_object(game, frame.at(4u), value);
    if (output != frame.at(4u)) gt_core_holder_reset(game, output, word(game, frame.at(4u)));
    return gt_core_holder_destroy(game, frame.at(4u));
}

// 0x08A7F870 (a0 = self, a1, a2): two local blocks, destructed in order; returns self.
GT_FUNCTION(0x08A7F870u, func_08A7F870, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 l1 = frame.at(0u);
    const u32 l2 = l1 + 4u;
    func_08A69654(game, l1, a2);
    func_08A7F5FC(game, l2, a1, l1);
    func_08B88F44(game, self, word(game, l2) + 4u);
    func_08A69D68(game, l2);
    func_08A69D68(game, l1);
    return self;
}

// func_08A7FD4C(self, out, seq): n = func_08A759BC(seq); a probe value of seq (func_08A759E0(frame, seq, 0), tag compared with
// the words at 0x08CF6F04 / 0x08CF6F18) picks how the result value object `out` is made: tag 1: func_08A9DD14 +
// func_08A9BC30 give a value func_08A7B544(frame, probe, v) assigned to out; tag 2: func_08A7C0E0 + func_08A7B544; else with fewer
// than 2 items seq the owner's virtual slot 0x10C(self, out, probe), or, walking the chain self, func_08A7C230(self), ... that
// slot 0x10C(object, out, probe) until out is set. If out is still empty a default value (func_08A5BC20(0x38, 4) block,
// func_08A7E914, func_08A76AB4, func_08A7B544) is assigned and func_08A7C5C8(self, out) runs. For n >= 2 each further index i (1 ..
// n - 1) is offered the same way (func_08A7C28C(iterator, frame + 0x60), slot 0x10C(object, out, probe(seq, i)); func_08A7C5C8
// fallback) until out is set; the frame values are destroyed (func_08A5B9EC / func_08A69D68).
GT_FUNCTION(0x08A7FD4Cu, func_08A7FD4C, Void, (Game &game, u32 self, u32 out, u32 seq)) {
    Frame frame(game, 0xB0u);
    constexpr u32 kProbe = 0x08A759E0u;
    constexpr u32 kProbeDestroy = 0x08A69D68u;
    const u32 count = func_08A759BC(game, seq);
    put(game, frame.at(0x70u), count);
    call_address(game, kProbe, {frame.at(0x58u), seq, 0u});
    u32 tag = word(game, 0x08CF6F04u);
    u32 probed = word(game, frame.at(0x58u));
    call_address(game, kProbeDestroy, {frame.at(0x58u)});
    const auto value_or_null = [&](u32 address, u32 message) {
        const u32 object = word(game, address);
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    // The temporary value made by func_08A7B544 goes to out (assigned unless it is out), then it is destroyed.
    const auto finish_value = [&](u32 temporary) {
        if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    };
    if (probed == tag) {
        call_address(game, kProbe, {frame.at(0x50u), seq, 0u});
        func_08A9DD14(game, frame.at(0x4Cu));
        const u32 source = value_or_null(frame.at(0x4Cu), 0x08CB1348u);
        const u32 converted = func_08A9BC30(game, source);
        func_08A7B544(game, frame.at(0x54u), frame.at(0x50u), converted);
        finish_value(frame.at(0x54u));
        gt_core_holder_destroy(game, frame.at(0x4Cu));
        call_address(game, kProbeDestroy, {frame.at(0x50u)});
    } else {
        call_address(game, kProbe, {frame.at(0x48u), seq, 0u});
        tag = word(game, 0x08CF6F18u);
        probed = word(game, frame.at(0x48u));
        call_address(game, kProbeDestroy, {frame.at(0x48u)});
        if (probed == tag) {
            call_address(game, kProbe, {frame.at(0x40u), seq, 0u});
            put(game, frame.at(0x38u), self);
            func_08A7C0E0(game, frame.at(0x3Cu), frame.at(0x38u));
            func_08A7B544(game, frame.at(0x44u), frame.at(0x40u), frame.at(0x3Cu));
            finish_value(frame.at(0x44u));
            gt_core_holder_destroy(game, frame.at(0x3Cu));
            call_address(game, kProbeDestroy, {frame.at(0x40u)});
        } else {
            const u32 seq_size = static_cast<u32>(signed_of(word(game, seq + 4u) - word(game, seq)) >> 2);
            if (seq_size < 2u) {
                const u32 slot = word(game, word(game, self) + 0x10Cu);
                call_address(game, kProbe, {frame.at(0x34u), seq, 0u});
                call_address(game, slot, {self, out, frame.at(0x34u)});
                call_address(game, kProbeDestroy, {frame.at(0x34u)});
            } else if (self != 0u) {
                u32 object = self;
                for (;;) {
                    const u32 slot = word(game, word(game, object) + 0x10Cu);
                    call_address(game, kProbe, {frame.at(0x30u), seq, 0u});
                    call_address(game, slot, {object, out, frame.at(0x30u)});
                    call_address(game, kProbeDestroy, {frame.at(0x30u)});
                    if (word(game, out) != 0u) break;
                    object = func_08A7C230(game, object);
                    if (object == 0u) break;
                }
            }
        }
    }
    if (word(game, out) == 0u) {
        call_address(game, kProbe, {frame.at(0x28u), seq, 0u});
        call_address(game, kProbe, {frame.at(0x20u), seq, 0u});
        const u32 block = func_08A5BC20(game, 0x38u, 4u);
        func_08A7E914(game, block, frame.at(0x20u));
        put(game, frame.at(4u), block);
        func_08A76AB4(game, frame.at(0x24u), frame.at(4u));
        func_08A7B544(game, frame.at(0x2Cu), frame.at(0x28u), frame.at(0x24u));
        finish_value(frame.at(0x2Cu));
        gt_core_holder_destroy(game, frame.at(0x24u));
        call_address(game, kProbeDestroy, {frame.at(0x20u)});
        call_address(game, kProbeDestroy, {frame.at(0x28u)});
        func_08A7C5C8(game, self, out);
    }
    if (signed_of(count) < 2) return;
    func_08A76AB4(game, frame.at(0x5Cu), 0x08CF6ED8u);
    func_08A76AA0(game, frame.at(0x60u));
    u32 index = 1u;
    do {
        const u32 object = value_or_null(out, 0x08CB1358u);
        const u32 slot = word(game, word(game, object) + 0x1Cu);
        func_08A76AA0(game, frame.at(0x1Cu));
        call_address(game, slot, {object, frame.at(0x60u), frame.at(0x1Cu)});
        gt_core_holder_destroy(game, frame.at(0x1Cu));
        if (func_08A7C28C(game, frame.at(0x5Cu), frame.at(0x60u)) != 0u) {
            const u32 target = value_or_null(frame.at(0x5Cu), 0x08CB1360u);
            const u32 target_slot = word(game, word(game, target) + 0x10Cu);
            call_address(game, kProbe, {frame.at(0x18u), seq, index});
            call_address(game, target_slot, {target, out, frame.at(0x18u)});
            call_address(game, kProbeDestroy, {frame.at(0x18u)});
            if (word(game, out) == 0u) {
                call_address(game, kProbe, {frame.at(0x10u), seq, index});
                call_address(game, kProbe, {frame.at(8u), seq, index});
                const u32 block = func_08A5BC20(game, 0x38u, 4u);
                func_08A7E914(game, block, frame.at(8u));
                put(game, frame.at(0u), block);
                func_08A76AB4(game, frame.at(0xCu), frame.at(0u));
                func_08A7B544(game, frame.at(0x14u), frame.at(0x10u), frame.at(0xCu));
                finish_value(frame.at(0x14u));
                gt_core_holder_destroy(game, frame.at(0xCu));
                call_address(game, kProbeDestroy, {frame.at(8u)});
                call_address(game, kProbeDestroy, {frame.at(0x10u)});
                const u32 last = value_or_null(frame.at(0x5Cu), 0x08CB1360u);
                func_08A7C5C8(game, last, out);
            }
        }
        ++index;
    } while (count != index);
    gt_core_holder_destroy(game, frame.at(0x60u));
    gt_core_holder_destroy(game, frame.at(0x5Cu));
}

} // namespace gt::game
