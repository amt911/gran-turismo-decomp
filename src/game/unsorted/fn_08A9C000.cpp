// Functions from 08A9C000 on, in address order.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_08A9C0A8(holder *out, list, bool queue) -> out: out = a new 164-byte object (func_08A7E88C with
// 0x08CF6FDC, vtable 0x08CB6FE0, +0x38..+0xA0 cleared; func_08A924F0); queued on the list (+0x2C, under the
// lock +0x4C) in a 12-byte node holding it (func_08A92500), or else its +0xC set from func_08A9219C.
GT_FUNCTION(0x08A9C0A8u, func_08A9C0A8, Void, (Game &game, Ptr<Object_08A9C0A8> out, Ptr<Object_08A9C0A8_1> list, u32 a2)) {
    const u32 queue = a2 & 0xFFu;
    GT_FRAME(0x30u);
    const Ptr<Object_089675A0> object = func_08A5BC20(game, 164u, 4u);
    (void)func_08A7E88C(game, pointer_cast<Object_08A7D4E4>(object), &g_08CF6FDC);
    object->f0 = methods_08CB6FE0;
    put(game, object + 56u, 0u);
    for (u32 offset = 60u; offset <= 160u; offset += 4u) put(game, object + offset, 0u);
    put(game, frame.at(0u), object);
    (void)func_08A924F0(game, out, frame.at(0u));
    if (queue != 0u) {
        (void)gt_libc_page_heap_heap_lock(game, list + 76u);
        const Ptr<Object_08A9C0A8_node> node = func_08A5BC20(game, 12u, 4u);
        if (node + 8u != 0u) (void)func_08A92500(game, address_of(node->f8), out);
        (void)func_08B5C078(game, pointer_cast<Object_089613A8>(node), address_of(list->f2C));
        (void)gt_libc_page_heap_heap_unlock(game, list + 76u);
    } else {
        const Ptr<Object_08A9C0A8_held> held = out->f0;
        if (held == 0u) (void)gt_core_null_object_check(game);
        held->fC = func_08A9219C(game);
    }
}

GT_FUNCTION(0x08A9C4C4u, func_08A9C4C4, Word, (Game &game, Ptr<Object_08A9C4C4> self)) {
    const u32 list = self + 0x4Cu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, list);
    const Ptr<Object_08A9C4C4_p> p = self->f78;
    if (p == 0u) gt_core_null_object_check(game);
    const u32 begin = p->f14;
    const u32 end = p->f18;
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    gt_libc_page_heap_heap_unlock(game, list);
    return count;
}

GT_FUNCTION(0x08A9C52Cu, func_08A9C52C, Word, (Game &game, Ptr<Object_08A9C52C> self)) {
    const u32 list = self + 0x4Cu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, list);
    const Ptr<Object_08A9C52C_p> p = self->f74;
    if (p == 0u) gt_core_null_object_check(game);
    const u32 begin = p->f14;
    const u32 end = p->f18;
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    gt_libc_page_heap_heap_unlock(game, list);
    return count;
}

// 0x08A9C594 (188 B): a call on this+0x4C, a call on the member at +0x78 (a constant when it is null), a call with sp, then either
// a call on the block at +0x14 or a counter update; the last call is on this+0x4C and its result is v0.
GT_FUNCTION(0x08A9C594u, func_08A9C594, Word, (Game &game, Ptr<Object_08A9C594> self, u32 a1)) {
    const u32 s2 = self + 0x4Cu;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    gt_libc_page_heap_heap_lock(game, s2);
    const Ptr<Object_08A9C594_field> field = self->f78;
    const Ptr<Object_08B8A03C> s0 = address_of(field->f14);
    if (field == 0u) gt_core_null_object_check(game);
    func_08A6D2D4(game, &sp, a1);
    const Ptr<Object_08B859C4_1> x = s0->f4;
    const u32 y = s0->f8;
    if (x == y) {
        func_08B8A03C(game, s0, x, &sp);
    } else {
        Ptr<Object_08B859C4_1> v1 = x;
        if (x != 0u) {
            func_08A76ABC(game, x, &sp);
            v1 = s0->f4;
        }
        s0->f4 = v1 + 4u;
    }
    gt_core_holder_destroy(game, &sp);
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, s2));
}

// 0x08A9C7B8 (a0 = a result object, a2 = a second object): the global handle at 0x08CF6ED8 is taken through 0x08A90470 and 0x08A894C8 into a
// temporary, which is found by 0x08A8917C (with the second object and 1). When it is not found the temporary is released (0x08A5B9EC) and the
// result is returned. Else a new entry is built (0x08AA6740, 0x08AA61D8, and 0x08B7C6BC with the 0x08CB2668 string; a non-zero answer clears
// the byte at +0x14, else 0x08B7DF7C gives a count, and an array of 0x34-byte items from 0x08A5BC20 is filled through 0x08A90FE4 and 0x08A76AB4
// when the count is below 9, else 0x08AA6B80 runs). The result's word, when it is not the entry, is re-pointed (0x08A5BAD8) and the entry is
// released, the result's first word is handled with 0x08A9109C, and the temporary's word is passed to its virtual +0x11C, then the array of
// the frame is replaced (0x08C2FBF8, 0x08A5BC54 for the size) and 0x08C0DD50 runs. v0 = the result object. The callee-saved registers hold
// what the asm keeps in them (their stores land on the stack).
GT_FUNCTION(0x08A9C7B8u, func_08A9C7B8, Void, (Game &game, Ptr<u32> result, Ptr<Object_08A9BED4>, Ptr<u32> other)) {
    GT_FRAME(0x1070u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, temp, 0xCu);
    GT_LOCAL(Object_08AA61D8, entry, 0x18u);
    GT_LOCAL(u8, slot, 0x10u);

    func_08A90470(game, result, &g_08CF6ED8);
    func_08A894C8(game, address_of(temp), frame.at(0x44u));
    const Ptr<Object_08A8917C> handle = temp;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 found = func_08A8917C(game, handle, other, 1u);
    if (found == 0u) {
        gt_core_holder_destroy(game, &temp);
        return;
    }

    func_08AA6740(game, pointer_cast<Object_08AA6740>(&entry), address_of(temp));
    func_08AA61D8(game, &entry, address_of(slot), 8u);
    const u32 flag = func_08B7C6BC(game, &slot, text_08CB2668, 4u);
    if (flag != 0u) {
        put8(game, frame.at(0x14u), 0u);
    } else {
        const u32 count = func_08B7DF7C(game, frame.at(0x14u), 0u, 0xAu);
        put(game, frame.at(0x40u), count);
        if (static_cast<s32>(count) >= 9) func_08AA6B80(game, pointer_cast<Object_08AA6908_1>(&entry));
        const Ptr<Object_08A907CC> alloc = func_08A5BC20(game, 0x34u, 4u);
        func_08A90FE4(game, alloc, count);
        local_4 = alloc;
        func_08A76AB4(game, &local_8, address_of(local_4));
        if (result != address_of(local_8)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(result), local_8);
        gt_core_holder_destroy(game, &local_8);
        const Ptr<Object_08A8220C> first = *result;
        if (first == 0u) gt_core_null_object_check(game);
        func_08A9109C(game, pointer_cast<Object_08A907CC>(first), pointer_cast<Object_08A616DC_1>(&entry));
    }

    const Ptr<Object_08A9C7B8_handle2> handle2 = temp;
    if (handle2 == 0u) gt_core_null_object_check(game);
    const u32 method = handle2->f0->f11C;
    call_pointer(game, method, {handle2});
    func_08C2FBF8(game, word(game, frame.at(0x34u)), word(game, frame.at(0x38u)));
    const u32 begin = word(game, frame.at(0x34u));
    if (begin != 0u) func_08A5BC54(game, begin);
    func_08C0DD50(game, frame.at(0x1Cu), word(game, frame.at(0x24u)));
    gt_core_holder_destroy(game, pointer_cast<u32>(&entry));
    gt_core_holder_destroy(game, &temp);
}

// 0x08A9C998: build a record through 0x08A9109C (or copy the one already there) and drop the temporaries.
GT_FUNCTION(0x08A9C998u, func_08A9C998, Word, (Game &game, u32, Ptr<Object_08A9C998_1> self, u32 argument_value)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u8, local_10, 0x10u);
    GT_LOCAL(Object_08AA61D8, local_18, 0x18u);
    func_08A6B5E0(game, address_of(local_C), argument_value);
    func_08AA6740(game, pointer_cast<Object_08AA6740>(&local_18), address_of(local_C));
    func_08AA61D8(game, &local_18, address_of(local_10), 8u);
    if (func_08B7C6BC(game, &local_10, text_08CB2668, 4u) != 0u) {
        put8(game, frame.at(0x14u), 0u);
    } else {
        const u32 parsed = func_08B7DF7C(game, frame.at(0x14u), 0u, 0xAu);
        put(game, frame.at(0x40u), parsed);
        if (static_cast<s32>(parsed) >= 9) func_08AA6B80(game, pointer_cast<Object_08AA6908_1>(&local_18));
        const Ptr<Object_08A907CC> allocated = func_08A5BC20(game, 0x34u, 4u);
        // The constructor's result is dropped: the delay slot saved the raw allocation into the temporary.
        func_08A90FE4(game, allocated, parsed);
        local_4 = allocated;
        func_08A76AB4(game, &local_8, address_of(local_4));
        if (self != address_of(local_8)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), local_8);
        gt_core_holder_destroy(game, &local_8);
        const Ptr<Object_08A907CC> existing = self->f0;
        Ptr<Object_08A907CC> object = existing;
        if (object == 0u) {
            gt_core_null_object_check(game);
            object = 0u;
        }
        func_08A9109C(game, object, pointer_cast<Object_08A616DC_1>(&local_18));
    }
    const Ptr<Object_08A9C998_object> object = local_C;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A9C998_vtable> vtable = object->f0;
    call_pointer(game, vtable->f11C, {object});
    func_08C2FBF8(game, word(game, frame.at(0x34u)), word(game, frame.at(0x38u)));
    const u32 begin = word(game, frame.at(0x34u));
    if (begin != 0u) func_08A5BC54(game, begin);
    func_08C0DD50(game, frame.at(0x1Cu), word(game, frame.at(0x24u)));
    gt_core_holder_destroy(game, pointer_cast<u32>(&local_18));
    return gt_core_holder_destroy(game, &local_C);
}

// func_08A9CB38(this, key, value): func_08B344E0(this + 0x4C); n = func_08C2FB58(this + 0xC, key) (a lower-bound search; this + 0x10 is the end node). When n is not the end node the key string's length (the word at data - 0xC) is compared with the one of n's key (n[0x10]): func_08B36170(key data, n's key data,
// the smaller length) gives r (r, or when it is 0 the length difference, is the answer): a non-negative answer stores value at n[0x14]. Otherwise (the end node, or a negative answer) a new node comes from func_08C2FED8(this + 0xC, n, h) with the holder h at sp + 0xC filled by func_08B88F44(h, key) (sp[0x10] = 0 first), its value is stored at [0x14], and
// h's string data is released (func_08B60804(data - 4, -1), then func_08B8542C(data - 0xC, sp) when that is not positive; skipped when it is D_08D74FD0 + 0xC). func_08B3457C(this + 0x4C) ends the function.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the key being found with a non-negative answer (0x08A9CBDC bgezl: node[0x14] = value, 0x08A9CC48) never happened (every case inserted a new node), func_08B36170 never returned 0 (the length difference, 0x08A9CBD8, was never the answer) and the string data was never released by func_08B8542C (0x08A9CC38-0x08A9CC40: its reference count was never <= 0 at 0x08A9CC20-0x08A9CC24 bgtz, which was always taken). Read from the asm only: those three paths.
GT_FUNCTION(0x08A9CB38u, func_08A9CB38, Void, (Game &game, Ptr<Object_08A9CB38> self, Ptr<u32> key, Ptr<Object_08A5D460> value)) {
    u32 kept_s0 = 0u;
    GT_FRAME(0x50u);
    constexpr u32 empty = &g_08D74FD0;
    const u32 holder = frame.at(0xCu);
    kept_s0 = self + 0x10u;
    gt_libc_page_heap_heap_lock(game, self + 0x4Cu);
    const Ptr<Object_08B5F174> node = func_08C2FB58(game, address_of(self->fC), key);
      // the delay slot of the beq
    bool inserted = true;
    if (self + 0x10u != node) {
        const Ptr<Object_08838DA8_1> text = *key;
        u32 length = word(game, text - 0xCu);
        kept_s0 = length;
        put(game, frame.at(4u), length);
        const Ptr<Object_08838DA8_1> node_text = node->f10.f0;
        const u32 node_length = word(game, node_text - 0xCu);
        put(game, frame.at(8u), node_length);
        Ptr<Object_08A9CB38_shorter> shorter = node_length < length ? frame.at(8u) : frame.at(4u);
        const u32 difference = length - node_length;
        kept_s0 = difference;
        shorter = shorter->f0;
        const u32 order = gt_libc_memcmp(game, text, node->f10.f0, shorter);
        kept_s0 = order != 0u ? order : difference;
        if (signed_of(kept_s0) >= 0) {
            node->f10.f4 = value;  // the delay slot of the bgezl, only when taken
            inserted = false;
        }
    }
    if (inserted) {
        func_08B88F44(game, holder, key);
        put(game, frame.at(0x10u), 0u);  // the delay slot of the jal below
        const Ptr<Object_08B5F174> fresh = func_08C2FED8(game, address_of(self->fC), node, holder);
        const u32 data = word(game, holder);
        kept_s0 = data - 0xCu;
        if (data - 0xCu != empty) {
            const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
              // the delay slot of the bgtz
            if (signed_of(count) <= 0) (void)func_08B8542C(game, data - 0xCu);
        }
        fresh->f10.f4 = value;
    }
    gt_libc_page_heap_heap_unlock(game, self + 0x4Cu);
}

// 0x08A9CC80 (a0 = self, a1 = arg): fills the holders at self+0x4C and self+0x48 and drains the two temporary lists: each
// non-sentinel head gets 0x08B60804(head-4, -1) and, when that is <= 0, 0x08B8542C(node, slot).
GT_FUNCTION(0x08A9CC80u, func_08A9CC80, Void, (Game &game, Ptr<Object_08A9CC80> self, u32 arg)) {
    const u32 sentinel = &g_08D74FD0;
    GT_FRAME(0x30u);
    const u32 holder_a = self + 0x4Cu;
    const Ptr<u32> holder_b = address_of(self->f48);
    GT_LOCAL(u32, slot_a, 4u);
    GT_LOCAL(u32, slot_b, 8u);
    gt_libc_page_heap_heap_lock(game, holder_a);
    func_08AA45F8(game, address_of(slot_a));
    func_08AA51E0(game, address_of(slot_b), address_of(slot_a), arg);
    func_08B855E0(game, holder_b, &slot_b);
    {
        const u32 head = slot_b;
        const u32 node = head - 0xCu;
        if (node != sentinel) {
            const s32 r = static_cast<s32>(func_08B60804(game, head - 4u, 0xFFFFFFFFu));
            if (r <= 0) {
                func_08B8542C(game, node);
            }
        }
    }
    {
        const u32 head = slot_a;
        const u32 node = head - 0xCu;
        if (node != sentinel) {
            const s32 r = static_cast<s32>(func_08B60804(game, head - 4u, 0xFFFFFFFFu));
            if (r <= 0) {
                func_08B8542C(game, node);
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, holder_a);
}

// ---- 0x08A9D2D8 ----
// (a0 = object, a1 = the name string object, a2 = a pointer to another string object): splits the name along its last '/'
// (0x08BFD224) and '.', keeps the directory in the frame string at +0x34 and the extension in +0x3C, and resolves the name
// through 08A9C7B8 / 08A5BAD8 into the object at frame +0x40; when that has entries, 08A9C1C0 consumes them. v0 = 1 when the
// name was already accepted (0x08A9C778) or the entry list was consumed, else 0. Every string temporary is released where
// the asm releases it (empty representation 0x08D74FD0, free through 08B8542C).
GT_FUNCTION(0x08A9D2D8u, func_08A9D2D8, Word, (Game &game, Ptr<Object_08A9BED4> a0, Ptr<u32> a1, Ptr<Object_08A9C1C0_3> a2)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(Object_08A9D2D8_slot_release_temp, local_1C, 0x1Cu);
    GT_LOCAL(Object_08A9D2D8_slot_release_temp, local_20, 0x20u);
    GT_LOCAL(Object_08A5CC14, local_24, 0x24u);
    GT_LOCAL(Object_08A9D2D8_slot_release_temp, local_28, 0x28u);
    GT_LOCAL(Object_08A5CC14, local_2C, 0x2Cu);
    GT_LOCAL(Object_08B8D8B4_1, local_30, 0x30u);
    GT_LOCAL(Object_08B89054, local_34, 0x34u);
    GT_LOCAL(Object_08B8D8B4_1, local_38, 0x38u);
    GT_LOCAL(Object_08A9D2D8_slot_release_temp, local_3C, 0x3Cu);
    GT_LOCAL(Object_08A5BAD8, local_40, 0x40u);
    GT_LOCAL(Object_08A9D2D8_slot_release_temp, local_4C, 0x4Cu);
    const Ptr<Object_08A9BED4> self = a0;  // s5
    const Ptr<u32> name = a1;  // s1
    const Ptr<Object_08A9C1C0_3> other = a2; // s4
    const u32 empty_rep = &g_08D74FD0;
    auto release_temp = [&](Ptr<Object_08A9D2D8_slot_release_temp> slot, u32 scratch) {
        const u32 data = slot->f0;
        const u32 header = data - 0xCu;
        if (header == empty_rep) return;
        if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
        func_08B8542C(game, header);
    };

    u32 object = other->f0; // s0: read before the null check, which only reports
    if (object == 0u) gt_core_null_object_check(game);
    if (func_08A7BDBC(game, object) == 0u) {
        object = other->f0;
        if (object == 0u) gt_core_null_object_check(game);
        func_08A7BE18(game, object, self->f34);
    }
    if (func_08A9C778(game, self, name, other) != 0u) {
        return 1u;
    }

    // Two copies of the "empty" name at frame +0x2C / +0x30, the second from the caller's name.
    const Ptr<u32> empty_value = func_08A5CC40(game);
    func_08B88F44(game, pointer_cast<Object_08B88F44>(&local_2C), empty_value);
    func_08B88F44(game, pointer_cast<Object_08B88F44>(&local_30), name);
    if (func_08AA43CC(game, name) == 0u) {
        const Ptr<u32> prefix = func_08A5CC40(game);
        func_08B89124(game, address_of(local_28), prefix, name);
        func_08B855E0(game, &local_30.f0, &local_28.f0);
        release_temp(&local_28, frame.at(0xBu));
    }

    // The last '/' (0xFFFFFFFF when absent) splits directory from base name.
    const u32 slash = func_08BFD224(game, &local_30.f0, 0x2Fu, 0xFFFFFFFFu);
    u32 start = 0u; // s1
    if (slash != 0xFFFFFFFFu) {
        start = slash + 1u;
        func_08B8D96C(game, pointer_cast<Object_08B8D96C>(&local_24), &local_30, 0u, start);
        func_08A5CC14(game, &local_24);
        release_temp(pointer_cast<Object_08A9D2D8_slot_release_temp>(&local_24), frame.at(0xAu));
    }
    func_08B8D96C(game, pointer_cast<Object_08B8D96C>(&local_34), &local_30, 0u, start);
    if (word(game, local_30.f0 - 0xCu) < start) {
        return static_cast<u32>(func_08B5AEDC(game, text_08CB2680));  // std::__throw_out_of_range: does not return
    }

    // The first '.' of the base name splits it from the extension (+0x3C); the frame +0x38 string holds the rest.
    func_08B8D96C(game, pointer_cast<Object_08B8D96C>(&local_38), &local_30, start, 0xFFFFFFFFu);
    local_3C.f0 = empty_rep + 0xCu;
    const u32 dot = func_08BFD224(game, &local_38.f0, 0x2Eu, 0xFFFFFFFFu); // s1
    if (dot == 0xFFFFFFFFu) {
        func_08B89054(game, &local_34, pointer_cast<Object_08B89054_1>(&local_38));
    } else {
        func_08B8D96C(game, pointer_cast<Object_08B8D96C>(&local_20), &local_38, 0u, dot);
        func_08B89054(game, &local_34, pointer_cast<Object_08B89054_1>(&local_20));
        release_temp(&local_20, frame.at(9u));
        if (word(game, local_38.f0 - 0xCu) < dot) {
            return static_cast<u32>(func_08B5AEDC(game, text_08CB2680));  // does not return
        }
        func_08B8D96C(game, pointer_cast<Object_08B8D96C>(&local_1C), &local_38, dot, 0xFFFFFFFFu);
        func_08B855E0(game, &local_3C.f0, &local_1C.f0);
        release_temp(&local_1C, frame.at(8u));
    }

    func_08A90470(game, &local_40.f0, &g_08CF6ED8);

    // With an extension in +0x3C, compare it (0x08B85EB8 finds the last '.' of it); a non-zero answer skips the second name.
    u32 comparison = 0u; // s0
    bool compared = false;
    if (word(game, local_3C.f0 - 0xCu) != 0u) {
        func_08B85EB8(game, frame.at(0xCu), text_08CB2698, frame.at(7u));
        const Ptr<Object_08838DA8_1> left = local_3C.f0;  // a0
        const Ptr<Object_08838DA8_1> right = word(game, frame.at(0xCu));  // s1
        const u32 left_length = word(game, left - 0xCu);  // a3
        put(game, frame.at(0x44u), left_length);
        const u32 right_length = word(game, right - 0xCu); // v1
        put(game, frame.at(0x48u), right_length);
        // `movz $t0, $v0, $a2`: the scratch word at 0x44 (the left length) is picked when the right one is not shorter.
        const Ptr<Object_08A9D2D8_pick> pick = right_length < left_length ? frame.at(0x48u) : frame.at(0x44u);
        const u32 difference = left_length - right_length; // s0
        const u32 answer = gt_libc_memcmp(game, left, right, pick->f0);
        comparison = answer != 0u ? answer : difference;
        compared = true;
        if (right - 0xCu != empty_rep) {
            if (static_cast<s32>(func_08B60804(game, right - 4u, 0xFFFFFFFFu)) <= 0)
                func_08B8542C(game, right - 0xCu);
        }
    }

    if (!compared || comparison == 0u) {
        func_08B88F44(game, pointer_cast<Object_08B88F44>(&local_4C), pointer_cast<u32>(&local_34));
        func_08BEED1C(game, pointer_cast<Object_08BEED1C>(&local_4C), text_08CB2698, 4u);
        func_08A9C7B8(game, &local_18, self, &local_4C.f0);
        gt_core_holder_reset(game, &local_40, local_18);
        gt_core_holder_destroy(game, &local_18);
        release_temp(&local_4C, frame.at(5u));
    }

    u32 result = 0u; // s2
    const Ptr<Object_08A9D2D8_resolved> resolved = local_40.f0;
    if (resolved != 0u) {
        const Ptr<Object_08A9D2D8_entries> entries = resolved->f30; // s0
        if (entries == 0u) gt_core_null_object_check(game);
        if ((static_cast<s32>(entries->f20 - entries->f1C) >> 2) != 0) {
            func_08A76AA0(game, address_of(local_10));
            func_08A9C1C0(game, address_of(local_14), self, &local_40.f0, other, address_of(local_10), 0u, 0u);
            gt_core_holder_destroy(game, &local_14);
            gt_core_holder_destroy(game, &local_10);
            result = 1u;
        }
    }
    gt_core_holder_destroy(game, &local_40.f0);
    release_temp(&local_3C, frame.at(4u));
    release_temp(pointer_cast<Object_08A9D2D8_slot_release_temp>(&local_38), frame.at(3u));
    release_temp(pointer_cast<Object_08A9D2D8_slot_release_temp>(&local_34), frame.at(2u));
    release_temp(pointer_cast<Object_08A9D2D8_slot_release_temp>(&local_30), frame.at(1u));
    func_08A5CC14(game, &local_2C);
    release_temp(pointer_cast<Object_08A9D2D8_slot_release_temp>(&local_2C), frame.at(0u));
    return result;
}

GT_FUNCTION(0x08A9D890u, func_08A9D890, Word, (Game &game, Ptr<Object_08A9BED4> a0, Ptr<u32> a1, Ptr<Object_08A9C1C0_3> a2)) {
    GT_FRAME(0x10u);
    return func_08A9D2D8(game, a0, a1, a2);
}

// 0x08A9D8AC (a0 = the key, a1 = the object, a2 = the value): under the object's +0x4C lock, 0x08A76AB4(key,
// 0x08CF6ED8) and 0x08A7BFD0(object's word at +0x38, key, value) (asserted at 0x08CB2570); v0 = the key after the lock
// releases.
GT_FUNCTION(0x08A9D8ACu, func_08A9D8AC, Void, (Game &game, Ptr<u32> key, Ptr<Object_08A9BED4> object, u32 value)) {
    GT_FRAME(0x20u);
    const u32 lock = object + 0x4Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    func_08A76AB4(game, key, &g_08CF6ED8);
    const Ptr<Object_08808D54> member = object->f38;
    if (member == 0u) gt_core_null_object_check(game);
    func_08A7BFD0(game, pointer_cast<Object_08A7BFD0>(member), key, value);
    gt_libc_page_heap_heap_unlock(game, lock);
}

// func_08A9D93C(self, key, target): looks key up (func_08A9D8AC(&found, self, name) over a fresh name); a hit is handed
// to func_08A7E99C(target object, &found, 0x08CF6FA0, 0x08CF6FDC) and returns 1. Otherwise creates a 0x38-byte entry
// (func_08A5BC20 / func_08A7E914), and if func_08A9D890(self, key, &found) accepts it, registers it (func_08A9BF4C),
// collects its members into a stack tree (func_08A7D1F8) and passes each node's +0x10 / +0x14 to target->slot 0x110;
// returns 1 then, 0 when not accepted. Null objects go to func_08A5BB7C(0x08CB2570) first.
GT_FUNCTION(0x08A9D93Cu, func_08A9D93C, Word, (Game &game, Ptr<Object_08A9BED4> self, u32 key, Ptr<Object_08A9D93C_2> target)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69654, name, 8u);
    GT_LOCAL(Object_08A5BAD8, found, 0xCu);
    const auto checked = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    func_08A69654(game, &name, key);
    func_08A9D8AC(game, &found.f0, self, address_of(name));
    u32 result = 1u;
    if (found.f0 != 0u) {
        const Ptr<Object_08808D54> object = checked(target->f0);
        func_08A7E99C(game, object, pointer_cast<Object_08A7E99C_1>(&found), &g_08CF6FA0, &g_08CF6FDC);
    } else {
        const Ptr<Object_08A7D4E4> entry = func_08A5BC20(game, 0x38u, 4u);
        func_08A7E914(game, entry, &name.f0);
        local_0 = entry;
        func_08A76AB4(game, &local_4, address_of(local_0));
        gt_core_holder_reset(game, &found, local_4);
        gt_core_holder_destroy(game, &local_4);
        result = 0u;
        if (func_08A9D890(game, self, key, pointer_cast<Object_08A9C1C0_3>(&found)) != 0u) {
            func_08A9BF4C(game, self, pointer_cast<Object_08A9BED4_2>(&found));
            const u32 owner = found.f0;
            const u32 tree = frame.at(0x10u);
            const u32 header = frame.at(0x14u);
            put(game, frame.at(0x24u), 0u);
            put(game, header, 0u);
            put(game, frame.at(0x18u), 0u);
            put(game, frame.at(0x1Cu), header);
            put(game, frame.at(0x20u), header);
            func_08A7D1F8(game, checked(owner), tree);
            for (u32 node = word(game, frame.at(0x1Cu)); node != header; node = func_08B5F100(game, node)) {
                const u32 object = checked(target->f0);
                call_virtual(game, object, 0x110u, {object, node + 0x10u, node + 0x14u});
            }
            func_08C00860(game, tree, word(game, frame.at(0x18u)));
            result = 1u;
        }
    }
    gt_core_holder_destroy(game, &found.f0);
    func_08A69D68(game, &name.f0);
    return result;
}

// 0x08A9DD14 (a0 = an argument): 0x08A9DCB0(0) gives a word that goes to the frame, 0x08A5BAB8(a0, frame); when the byte
// at +0x7C of a second 0x08A9DCB0(0) is zero, 0x08A9C340(that object).
GT_FUNCTION(0x08A9DD14u, func_08A9DD14, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    local_0.f0 = func_08A9DCB0(game, 0u);
    gt_core_holder_copy_2(game, self, &local_0);
    const Ptr<Object_08A9DD14_object> object = func_08A9DCB0(game, 0u);
    if (object->f7C != 0u) return;
    func_08A9C340(game, func_08A9DCB0(game, 0u));
}

// 0x08AEED10 (a0, a1, a2, a3, t0, t1, t2): under the semaphore at global +0x4F4 (locked with (sema, 1, 0)) the seven
// arguments are stored at entry `global +0x500 + (index << 5)` of a 32-byte record ring whose length is the word at +0x504,
// with a zero closing word; the index (+0x508) wraps, the counter at +0x510 is bumped, the semaphore at +0x4F8 is signalled
// and the one at +0x4F0 last, whose result is v0. A zero ring length makes the original break (div by zero).
// 0x08A9DFEC (a0 = this): stores the vtable at 0, tells 0x08A9DCB0(1), releases +0x78, +0x74, +0x4C, then the allocator
// blocks at +0x48 and +0x44 (each unless it is the empty sentinel 0x08D74FD0; 0x08B8542C takes the block with sp+1 or sp as
// its second argument), the handles at +0x40, +0x3C, +0x38, +0x34, then +0x2C and +0x24, the pair at +0xC (+0x14 as the
// second argument), and finally this to 0x08A5BB5C.
GT_FUNCTION(0x08A9DFECu, func_08A9DFEC, Word, (Game &game, Ptr<Object_08A9CEFC> self)) {
    GT_FRAME(0x20u);
    self->f0 = methods_08CD48C0;
    func_08A9DCB0(game, 1u);
    gt_core_holder_destroy(game, self + 0x78u);
    gt_core_holder_destroy(game, self + 0x74u);
    func_08B28DC4(game, self + 0x4Cu);
    const u32 first = word(game, self + 0x48u);
    if (first - 0xCu != &g_08D74FD0) {
        const u32 answer = func_08B60804(game, first - 4u, 0xFFFFFFFFu);
          // set in the branch's delay slot, taken or not
        if (static_cast<s32>(answer) <= 0)
            func_08B8542C(game, first - 0xCu);
    }
    const u32 second = word(game, self + 0x44u);
    if (second - 0xCu != &g_08D74FD0) {
        const u32 answer_2 = func_08B60804(game, second - 4u, 0xFFFFFFFFu);
          // set in the branch's delay slot, taken or not
        if (static_cast<s32>(answer_2) <= 0)
            func_08B8542C(game, second - 0xCu);
    }
    gt_core_holder_destroy(game, self + 0x40u);
    gt_core_holder_destroy(game, self + 0x3Cu);
    gt_core_holder_destroy(game, self + 0x38u);
    gt_core_holder_destroy(game, address_of(self->f34));
    func_08C2F9F0(game, self + 0x2Cu);
    func_08C2F9A4(game, address_of(self->f24));
    func_08C301B0(game, address_of(self->fC), self->fC.f8);
    return func_08A5BB5C(game, address_of(self->f0));
}

// Constructor: the base constructor with the same argument, then the vtable at +0, the given value at +0x20 and +0x24 cleared.
GT_FUNCTION(0x08A9E138u, func_08A9E138, Void, (Game &game, Ptr<Object_08A9E0F4> self, Ptr<u32> value)) {
    {
        GT_FRAME(0x10u);
        func_08A9E820(game, pointer_cast<Object_08A9E820>(self));
        self->f0 = methods_08CD48E0;
        self->f20 = value;
        self->f24 = 0u;
    }
}

// Reads the next word of the cursor at +0x24 and advances it.
GT_FUNCTION(0x08A9E17Cu, func_08A9E17C, Word, (Game &game, Ptr<Object_08A9E0F4> self)) {
    const Ptr<Object_08A9E17C_cursor> cursor = self->f24;
    self->f24 = cursor + 0x4u;
    return cursor->f0;
}

// va_arg of a 64-bit value: aligns the cursor at +0x24 to 8 and reads it.
GT_FUNCTION(0x08A9E190u, func_08A9E190, DoubleWord, (Game &game, Ptr<Object_08A9E0F4> self)) {
    const Ptr<Object_08A9E190_cursor> cursor = (self->f24 + 7u) & ~7u;
    self->f24 = address_of(cursor->f8);
    return pair(cursor->f0, cursor->f4);
}

// func_08A9E190 with other constants:
GT_FUNCTION(0x08A9E1E4u, func_08A9E1E4, DoubleWord, (Game &game, Ptr<Object_08A9E0F4> self)) {
    const Ptr<Object_08A9E1E4_cursor> cursor = (self->f24 + 7u) & ~7u;
    self->f24 = address_of(cursor->f8);
    return pair(cursor->f0, cursor->f4);
}

GT_FUNCTION(0x08A9E204u, func_08A9E204, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08A9E2A4u, func_08A9E2A4, Word, (Game &game, Ptr<Object_08A9E2A4> self, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB26FC, value);
    const u32 owner = self->f20;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    func_08BEED1C(game, owner, &temp, measured);
    return self;
}

// 0x08A9E358 (a0 = self, a1 = byte): appends the byte to the string object at self+0x20 (its data pointer at +0,
// size at -0xC, capacity at -8): grown through 0x08B864EC to size+1 when the capacity is short or the word at -4 is
// positive; the byte goes at the old end and a zero-like byte from 0x08CB7430 at the new end. v0 = self.
GT_FUNCTION(0x08A9E358u, func_08A9E358, Word, (Game &game, Ptr<Object_08A9E358> self, u32 byte)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A9E358_string> string = self->f20;
    Ptr<u8> data = string->f0;
    u32 size = word(game, data - 0xCu);
    const u32 need = size + 1u;
    const u32 capacity = word(game, data - 8u);
    if (capacity < need || static_cast<s32>(word(game, data - 4u)) > 0) {
        func_08B864EC(game, pointer_cast<u32>(string), need);
        data = string->f0;
        size = word(game, data - 0xCu);
    }
    data[size] = byte;
    put(game, data - 4u, 0u);
    put(game, data - 0xCu, need);
    data[need] = g_08CB7430;
    return self;
}

GT_FUNCTION(0x08A9E428u, func_08A9E428, Word, (Game &game, Ptr<Object_08A9E428> self, u32 a1, u32, u32, u32, u32, u32, u32)) {
    u32 value = static_cast<u32>(static_cast<s8>(a1));
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2700, value);
    const u32 owner = self->f20;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    func_08BEED1C(game, owner, &temp, measured);
    return self;
}

GT_FUNCTION(0x08A9E484u, func_08A9E484, Word, (Game &game, Ptr<Object_08A9E484> self, u32 a1, u32, u32, u32, u32, u32, u32)) {
    u32 value = a1 & 0xFFu;
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2704, value);
    const u32 owner = self->f20;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    func_08BEED1C(game, owner, &temp, measured);
    return self;
}

GT_FUNCTION(0x08A9E4E0u, func_08A9E4E0, Word, (Game &game, Ptr<Object_08A9E4E0> self, u32 a1, u32, u32, u32, u32, u32, u32)) {
    u32 value = static_cast<u32>(static_cast<s16>(a1));
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2700, value);
    const u32 owner = self->f20;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    func_08BEED1C(game, owner, &temp, measured);
    return self;
}

GT_FUNCTION(0x08A9E53Cu, func_08A9E53C, Word, (Game &game, Ptr<Object_08A9E53C> self, u32 a1, u32, u32, u32, u32, u32, u32)) {
    u32 value = a1 & 0xFFFFu;
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2704, value);
    const u32 owner = self->f20;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    func_08BEED1C(game, owner, &temp, measured);
    return self;
}

GT_FUNCTION(0x08A9E598u, func_08A9E598, Word, (Game &game, Ptr<Object_08A9E598> self, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2700, value);
    const u32 owner = self->f20;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    func_08BEED1C(game, owner, &temp, measured);
    return self;
}

GT_FUNCTION(0x08A9E5F4u, func_08A9E5F4, Word, (Game &game, Ptr<Object_08A9E5F4> self, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, temp, 0u);
    gt_libc_sprintf(game, address_of(temp), text_08CB2704, value);
    const u32 owner = self->f20;
    const u32 measured = gt_libc_strlen(game, address_of(temp));
    func_08BEED1C(game, owner, &temp, measured);
    return self;
}

// 0x08A9E650 (a0 = object): formats the constant string 0x08CB2708 into a 0x30-byte frame buffer, then
// 0x08BEED1C(word(a0 + 0x20), buffer, length). v0 = a0.
GT_FUNCTION(0x08A9E650u, func_08A9E650, Word, (Game &game, Ptr<Object_08A9E650> self, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    gt_libc_sprintf(game, address_of(local_0), text_08CB2708);
    const u32 member = self->f20;
    const u32 length = gt_libc_strlen(game, address_of(local_0));
    func_08BEED1C(game, member, &local_0, length);
    return self;
}

// 0x08A9E6A8: the same shape as 0x08A9E650 with the constant string 0x08CB2710.
GT_FUNCTION(0x08A9E6A8u, func_08A9E6A8, Word, (Game &game, Ptr<Object_08A9E6A8> self, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    gt_libc_sprintf(game, address_of(local_0), text_08CB2710);
    const u32 member = self->f20;
    const u32 length = gt_libc_strlen(game, address_of(local_0));
    func_08BEED1C(game, member, &local_0, length);
    return self;
}

// 0x08A9E700 (a0 = this): 0x08B70F28(this) answers a pair (v0, v1) handed to 0x08B3767C(sp, 0x20, 0x08CB2718, a3, v0, v1);
// the text 0x08B35F60 formats from sp goes to the member at +0x20 through 0x08BEED1C(member, sp, text). v0 = this.
GT_FUNCTION(0x08A9E700u, func_08A9E700, Word, (Game &game, Ptr<Object_08A9E700> self, float f0)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    const u64 pair = func_08B70F28(game, f0);
    gt_libc_snprintf(game, address_of(local_0), 0x20u, text_08CB2718, 0u, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    const u32 member = self->f20;
    const u32 text = gt_libc_strlen(game, address_of(local_0));
    func_08BEED1C(game, member, &local_0, text);
    return self;
}

// 0x08A9E768: format into a 0x40-byte local (fmt 0x08CB2720, with a2/a3 passed on), read this->+0x20 as the
// object, get the result of 0x08B35F60 on the local, then pass both to 0x08BEED1C; v0 = this.
GT_FUNCTION(0x08A9E768u, func_08A9E768, Word, (Game &game, Ptr<Object_08A9E768> self, u32, u32 a2, u32 a3, u32, u32, u32, u32)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u8, local_0, 0u);
    gt_libc_snprintf(game, address_of(local_0), 0x40u, text_08CB2720, a3, a2, a3);
    const u32 object = self->f20;
    const u32 value = gt_libc_strlen(game, address_of(local_0));
    func_08BEED1C(game, object, &local_0, value);
    return self;
}

// 0x08A9E7CC (a0 = object, a1 = text): length = strlen(a1); then 0x08BEED1C(word(a0 + 0x20), a1, length). v0 = a0.
GT_FUNCTION(0x08A9E7CCu, func_08A9E7CC, Word, (Game &game, Ptr<Object_08A9E7CC> self, Ptr<u8> text)) {
    GT_FRAME(0x10u);
    const u32 member = self->f20;
    const u32 length = gt_libc_strlen(game, text);
    func_08BEED1C(game, member, text, length);
    return self;
}

GT_FUNCTION(0x08A9E820u, func_08A9E820, Void, (Game &game, Ptr<Object_08A9E820> a0)) {
    constexpr u32 kVtable4918 = methods_08CD4918;
    {
        a0->f0 = kVtable4918;
    }
    a0->f1C = 0u;
}

GT_FUNCTION(0x08A9E834u, func_08A9E834, Word, (Game &game, Ptr<Object_08A9E834> a0)) {
    a0->f0 = methods_08CD4918;
    a0->f1C = 0u;
    return methods_08CD4918;
}

// func_08A9E848 / func_08A9E820(this): the vtable (and, for the second, a cleared word at +0x1C).
GT_FUNCTION(0x08A9E848u, func_08A9E848, Word, (Game &game, Ptr<u32> a0)) {
    constexpr u32 kVtable4918 = methods_08CD4918;
    *a0 = kVtable4918;
    return kVtable4918;
}

// func_08A9E848 with other constants:
GT_FUNCTION(0x08A9E858u, func_08A9E858, Word, (Game &game, Ptr<Object_08A9E834> a0)) {
    constexpr u32 kVtable4918 = methods_08CD4918;
    a0->f0 = kVtable4918;
    return kVtable4918;
}

GT_FUNCTION(0x08A9E868u, func_08A9E868, Void, (Game &game, Ptr<Object_08A9E834> self)) {
    self->f0 = methods_08CD4918;
    func_08B64654(game, self);
}

// func_08B52814 with other constants:
GT_FUNCTION(0x08A9E878u, func_08A9E878, Word, (Game &, Ptr<Object_08A9E834>, Ptr<Object_08A9E834>, u32 a2)) {
    return a2;
}

GT_FUNCTION(0x08A9E880u, func_08A9E880, Word, (Game &game, Ptr<Object_08A9E880> cursor_slot)) {
    u32 result = 0u;
    u32 cursor = cursor_slot->f0;
    u32 digit = (static_cast<u32>(static_cast<s8>(*Ptr<u8>{cursor})) - 0x30u) & 0xFFu;
    u32 value = 0u;
    if (digit < 10u) {
        ++cursor;
        for (;;) {
            const u32 next = (static_cast<u32>(static_cast<s8>(*Ptr<u8>{cursor})) - 0x30u) & 0xFFu;
            value = digit + value * 10u;
            digit = next;
            if (!(digit < 10u)) break;
            ++cursor;
        }
    }
    result = value;
    cursor_slot->f0 = cursor;
    return result;
}

// Copies the word at +8 to +4 and returns 0.
GT_FUNCTION(0x08A9E8D8u, func_08A9E8D8, Word, (Game &game, Ptr<Object_08A9E8D8> self)) {
    const u32 value = self->f8;
    self->f4 = value;
    return 0u;
}

// func_08A9F9CC(const char *text, char **end) -> the 64-bit number in text (func_08B7E518), its base from the
// prefix: 0x / 0X hex, 0b / 0B binary, 0 octal, else decimal; 0 for the marker byte 2.
GT_FUNCTION(0x08A9F9CCu, func_08A9F9CC, DoubleWord, (Game &game, Ptr<Object_08838DA8_1> text, Ptr<u32> end)) {
    const auto at = [&](u32 i) { return s8_at(game, text + i); };
    const s32 first = at(0u);
    if (first == 2) {
        return pair(0u, 0u);
    }
    Ptr<Object_08838DA8_1> from = text;
    u32 base = 10u;
    if (first == '0') {
        const s32 second = at(1u);
        const auto digit = static_cast<u32>(at(2u));
        if (second == 'x' || second == 'X') {
            if (digit - 48u < 10u || digit - 65u < 6u || digit - 97u < 6u) from = text + 2u, base = 16u;
        } else if (second == 'b' || second == 'B') {
            if (digit - 48u < 2u) from = text + 2u, base = 2u;
        } else if (static_cast<u32>(second - 48) < 8u) {
            from = text + 1u, base = 8u;
        }
    }
    return func_08B7E518(game, pointer_cast<s8>(from), end, base);
}

// 0x08A9FB90 (a0 = a string, a1 = the output of 0x08B7E4CC): 0 for a null string; 1 when the string does not start with the
// prefix at 0x08CB278C; 0 when it does not start with the prefix at 0x08CB2794; otherwise the number after the prefix is
// read by 0x08B7E4CC in the base the text gives (0x, 0X hex; 0b, 0B binary; a leading 0 octal; else decimal), and the result is
// whether that read succeeded.
GT_FUNCTION(0x08A9FB90u, func_08A9FB90, Word, (Game &game, Ptr<Object_08838DA8_1> text, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (text != 0u) {
        if (func_08B7C6BC(game, pointer_cast<u8>(text), text_08CB278C, 4u) == 0u) {
            result = 1u;
        } else if (func_08B7C6BC(game, pointer_cast<u8>(text), text_08CB2794, 4u) != 0u) {
            u32 base = 10u;
            Ptr<Object_08838DA8_1> digits = text;
            if (static_cast<u32>(s8_at(game, text)) == 0x30u) {
                const u32 second = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (text + 1u)))));
                digits = text + 1u;
                if (second == 0x78u || second == 0x58u) {
                    const u32 third = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (text + 2u)))));
                    const bool hex_digit = (third - 0x30u) < 10u || (third - 0x41u) < 6u || (third - 0x61u) < 6u;
                    digits = hex_digit ? Ptr<Object_08838DA8_1>(text + 2u) : text;
                    if (hex_digit) base = 16u;
                } else if (second == 0x62u || second == 0x42u) {
                    const u32 third = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (text + 2u)))));
                    if ((third - 0x30u) < 2u) {
                        digits = text + 2u;
                        base = 2u;
                    } else {
                        digits = text;
                    }
                } else if ((second - 0x30u) < 8u) {
                    base = 8u;
                } else {
                    digits = text;
                }
            }
            result = func_08B7E4CC(game, pointer_cast<s8>(digits), out, base) != 0u ? 1u : 0u;
        }
    }
    return result;
}

// func_08A9FCD8(text, char **end) -> the integer func_08B7E4CC parses with the base its prefix gives: "0x"/"0X"
// + hex digit (16), "0b"/"0B" + binary digit (2), "0" + octal digit (8), else 10; 0 for an empty text.
GT_FUNCTION(0x08A9FCD8u, func_08A9FCD8, Word, (Game &game, Ptr<Object_08838DA8_1> text, Ptr<u32> end)) {
    auto at = [&](u32 i) { return static_cast<u32>(s8_at(game, text + i)); };
    const u32 first = at(0u);
    if (first == 0u) {
        return 0u;
    }
    Ptr<Object_08838DA8_1> start = text;
    u32 base = 10u;
    if (first == '0') {
        const u32 second = at(1u);
        if (second == 'x' || second == 'X') {
            const u32 d = at(2u);
            if (d - '0' < 10u || d - 'A' < 6u || d - 'a' < 6u) start = text + 2u, base = 16u;
        } else if (second == 'b' || second == 'B') {
            if (at(2u) - '0' < 2u) start = text + 2u, base = 2u;
        } else if (second - '0' < 8u) {
            start = text + 1u, base = 8u;
        }
    }
    return func_08B7E4CC(game, pointer_cast<s8>(start), end, base);
}

} // namespace gt::game
