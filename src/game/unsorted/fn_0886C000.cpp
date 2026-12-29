// Functions from 0886C000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x0886C0C4 (a0 = object): when the word at +0x6C of the object at +4 is set, 0x088B0754 runs on it; then the chain from the
// object's +4 is walked: each node's object gets its slot 0x10 method called, the next node is the word at +8. v0 = the last answer.
GT_FUNCTION(0x0886C0C4u, func_0886C0C4, Void, (Game &game, Ptr<Object_0886C0C4> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0886C0C4_holder> holder = self->f4;
    const Ptr<Object_088B0754> owner = holder->f6C;
    if (owner != 0u) func_088B0754(game, owner);
    Ptr<Object_0886C0C4_node> node = self->f4->f4;
    while (node != 0u) {
        const Ptr<Object_0886C0C4_object> object = node->f0;
        call_pointer(game, object->f0->f10, {object});
        node = node->f8;
    }
}

// func_0886C12C(this, index, object): with d = this[4]: d[0x10 + 4 * index] = object; an old child d[0x1C + 4 * index] gets its virtual slot 0x2C called and is cleared. A non-null object with index 0 or 1 becomes the child d[0x1C] / d[0x20] (the answer of its virtual slot 0x18), which is then set up: slot 8 of the child
// with func_0887BD94(2 or 1), slot 0x14 (child, this), slot 0x18 (child, D_08B93AA0 / D_08B93AA8) and slot 0x28 (child). Then every listener of the list d[4] (each node {listener, ., next}) gets its virtual slot 8 called with (listener, index, object) - not for a null object or an index above 1, whose list is walked
// from d[4] straight away. v0 = the last call's answer, or d + 4 * index / 1 where no call ran after those loads.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (child != 0u)`; `} else`; `} else if (index == 1u)`
GT_FUNCTION(0x0886C12Cu, func_0886C12C, Void, (Game &game, Ptr<Object_0886B344> self, u32 index, Ptr<Object_08869CCC_1> object)) {
    u32 answer = 0u;
    GT_FRAME(0x20u);
    self->f4->f10[index] = object;
    Ptr<Object_0886B344_object> holder = self->f4;
    const u32 old = holder->f1C[index];
    if (old != 0u) {
        call_slot(game, old, 0x2Cu, {old});
        low_word_before(game, self->f4 + (index << 2)); answer = self->f4 + (index << 2);
        put(game, answer + 0x1Cu, 0u);
        holder = self->f4;
    }
    Ptr<Object_0886C12C_head> head = 0u;  // s0 when the listener loop starts
    const auto bind = [&](u32 field, u32 kind, u32 constant) {
        const u32 made = call_pointer(game, object->f0->f18, {object}).v0;
        put(game, holder + field, made);
        const Ptr<Object_0886B344_object> current = self->f4;
        const Ptr<Object_0886C12C_child> child = word(game, current + field);
        if (child != 0u) {
            const u32 method = child->f0->f8;  // s0, the delay slot of the jal
            const u32 code = func_0887BD94(game, kind);
            call_address(game, method, {child, code});
            const Ptr<Object_0886C12C_second> second = word(game, self->f4 + field);
            call_pointer(game, second->f0->f14, {second, self});
            const Ptr<Object_0886C12C_third> third = word(game, self->f4 + field);
            call_pointer(game, third->f0->f18, {third, constant});
            const Ptr<Object_0886C12C_fourth> fourth = word(game, self->f4 + field);
            call_pointer(game, fourth->f0->f28, {fourth});
            head = self->f4->f4;
        } else {
            head = current->f4;
        }
    };
    if (object == 0u) {
        head = holder->f4;
    } else if (index == 0u) {
        bind(0x1Cu, 2u, 0x08B93AA0u);
    } else if (index == 1u) {
        bind(0x20u, 1u, 0x08B93AA8u);
    } else {
        head = holder->f4;
    }
    while (head != 0u) {
        const Ptr<Object_0886C12C_listener> listener = head->f0;
        call_address(game, listener->f0->f8, {listener, index, object});
        head = head->f8;
    }
}

// 0x0886C31C (a0 = a holder, a1 = a key): looks the key up in the tree at *(a0 + 4) + 0x1DC (0x08B93AE8); when it is absent
// or the key is below the found entry's key (word +0x10), 0x08B940D8 inserts it; v0 = the byte at +0x14 of the entry.
GT_FUNCTION(0x0886C31Cu, func_0886C31C, Word, (Game &game, Ptr<Object_0886AF24> a0, u32 key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_10, 0x10u);
    local_10 = key;
    const Ptr<Object_0886AF24_inner> owner = a0->f4;
    const Ptr<Object_089BA6E8_2> tree = owner + 0x1DCu;
    Ptr<Object_08B93AE8_result> entry = func_08B93AE8(game, tree, &local_10);
    const bool insert = owner + 0x1E0u == entry || static_cast<s32>(local_10) < static_cast<s32>(entry->f10);
    if (insert) {
        put(game, frame.at(0), local_10);
        put8(game, frame.at(4), 0u);
        entry = func_08B940D8(game, tree, pointer_cast<Object_08B5F174>(entry), frame.at(0));
    }
    return u8_at(game, entry + 0x14u);
}

// 0x0886C3A4 (168 B): two calls on a0's block (the second gets the first's sp+4 out word), then a compare against 0x08D75298
// (the list head) with a release call; returns the word at +0x14 of the second result, or 0 when it is the object at +0x1F8.
GT_FUNCTION(0x0886C3A4u, func_0886C3A4, Word, (Game &game, Ptr<Object_0886C3A4> self, u32 a1)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    Ptr<Object_0886C3A4_s0> s0 = self->f4;
    func_08B93CD8(game, sp + 4u, a1, sp + 1u);
    ++s0;
    const Ptr<Object_08B93D94_result> s1 = func_08B93D94(game, address_of(s0->f0[0u]), sp + 4u);
    const u32 v1 = word(game, sp + 4u);
    const u32 node = v1 - 0xCu;
    if (node != data_08D75298) {
        const u32 r = func_08B60804(game, v1 - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(r) <= 0) func_08B93554(game, node);
    }
    const u32 check = self->f4 + 0x1F8u;
    u32 result = 0u;
    if (check != s1) result = s1->f14;
    return result;
}

// 0x0886CB54 (a0 = the object, a1 = the key, a2 = the value): an ordered-container insert. 0x08B93AE8 finds the node
// from the object's +0x1DC; the end node (+0x1E0) or a key below the node's +0x10 builds a new node with 0x08B940D8
// (its key at sp, a zero byte at sp + 4) and stores the value at +0x14; any other key stores the value in the node.
GT_FUNCTION(0x0886CB54u, func_0886CB54, Void, (Game &game, Ptr<Object_0886CB54> self, u32 key, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_10, 0x10u);
    const Ptr<Object_0886CB54_tree> tree = self->f4;
    const Ptr<Object_089BA6E8_2> owner = address_of(tree->f1DC);
    const u32 end = tree + 0x1E0u;
    local_10 = key;
    const Ptr<Object_08B93AE8_result> found = func_08B93AE8(game, owner, &local_10);
    if (end == found || static_cast<s32>(key) < static_cast<s32>(found->f10)) {  // `slt`: the keys are signed
        put(game, frame.at(0u), key);
        put8(game, frame.at(4u), 0u);
        const Ptr<Object_0886CB54_node> node = func_08B940D8(game, owner, pointer_cast<Object_08B5F174>(found), frame.at(0u));
        node->f14 = value;
        return;
    }
    put8(game, found + 0x14u, value);
      // the comparison that sent it here
}

// 0x0886D0CC (self = this): tears down self and its sub-object, deleting the sub-object if present, then tail-calls the
// deleter 0x08B64654 for self itself.
GT_FUNCTION(0x0886D0CCu, func_0886D0CC, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    GT_FRAME(0x20u);
    self->f0 = methods_08CBF748;
    func_0886BF44(game, self, 0u);
    for (u32 round = 0u; round != 4u; ++round) func_0886B600(game);
    const Ptr<Object_08B93A2C> inner = pointer_cast<Object_08B93A2C>(self->f4);
    if (inner != 0u) {
        for (u32 slot = 0u; slot != 3u; ++slot) {
            const u32 member = inner->f1C[slot];
            if (member == 0u) continue;
            call_virtual(game, member, 0x2Cu, {member});
            inner->f1C[slot] = 0u;
        }
        const Ptr<Object_08961468> part = address_of(inner->fF8);
        func_08B95120(game, inner + 0x1F4u, inner->f1F4.f8);
        func_08B93D3C(game, inner + 0x1DCu, inner->f1DC.f8);
        func_08B95080(game, inner + 0x1C4u, inner->f1C4.f8);
        const u32 first_block = inner->fF8.f44;
        inner->fF8.f0 = methods_08CC6850;
        if (first_block != 0u) release_block(game, first_block);
        part->f0 = methods_08CC6838;
        func_08B28DC4(game, part + 0x18u);
        const u32 second_block = part->f10;
        if (second_block != 0u) release_block(game, second_block);
        const u32 third_block = part->f8;
        if (third_block != 0u) release_block(game, third_block);
        const u32 fourth_block = inner->fF4;
        if (fourth_block != 0u) release_block(game, fourth_block);
        func_0887D4EC(game, address_of(inner->f88));
        func_0890AFC0(game, address_of(inner->f60));
        inner->f38.f0 = methods_08CBFF08;
        func_0887C8E8(game, address_of(inner->f38.f4));
        inner->f38.f0 = methods_08CD7118;
        inner->f0 = methods_08CBF758;
        func_08B1FD74(game, pointer_cast<Object_08B1F928>(inner));
        func_08B64654(game, inner);
    }
    frame.close();
    func_08B64654(game, self);
}

// Adds `value` (a string) under `key` in the tree of `writer` (at word(writer+4)+0x1C4), inserting the entry when it is not there.
// A zero key also converts the value and reports it, or the failure codes, through 0x0886C44C.
GT_FUNCTION(0x0886D3ACu, func_0886D3AC, Void, (Game &game, Ptr<Object_0886C44C> writer, u32 key, Ptr<Object_08838DA8_1> value)) {
    GT_FRAME(0x150u);
    GT_LOCAL(Object_0883B6D4_2, local_8, 8u);
    GT_LOCAL(Object_0883B6D4_3, local_C, 0xCu);
    GT_LOCAL(u8, local_18, 0x18u);
    GT_LOCAL(Object_08B93AB0_1, local_120, 0x120u);
    const Ptr<Object_0886C44C_owner> base = writer->f4;
    local_120.f0 = key;
    const Ptr<Object_08B93AB0> tree = address_of(base->f1C4);
    const Ptr<Object_08B5F174> candidate = func_08B93AB0(game, tree, &local_120);
    Ptr<Object_08B5F174> element = candidate;
    if (base + 0x1C8u == candidate || s32_at(game, address_of(local_120)) < signed_of(candidate->f10.f0)) {
        const u32 new_key = local_120.f0;
        const u32 empty = data_08D75298;  // the shared empty cell
        put(game, frame.at(0x4u), empty + 0xCu);
        put(game, frame.at(0x10u), new_key);
        func_08B9432C(game, frame.at(0x14u), frame.at(0x4u));
        element = func_08B94ED0(game, tree, candidate, frame.at(0x10u));
        const u32 first_cell = word(game, frame.at(0x14u));
        if (first_cell - 0xCu != empty) {
            if (static_cast<s32>(func_08B60804(game, first_cell - 4u, 0xFFFFFFFFu)) <= 0) func_08B93554(game, first_cell - 0xCu);
        }
        const u32 second_cell = word(game, frame.at(0x4u));
        if (second_cell - 0xCu != empty) {
            if (static_cast<s32>(func_08B60804(game, second_cell - 4u, 0xFFFFFFFFu)) <= 0) func_08B93554(game, second_cell - 0xCu);
        }
    }
    const u32 count = gt_libc_strlen(game, value);
    func_08B945C4(game, element + 0x14u, pointer_cast<u8>(value), count);
    if (local_120.f0 != 0u) return;
    const u64 made = func_08930170(game, value);
    const u32 made_low = static_cast<u32>(made);
    const u32 made_high = static_cast<u32>(made >> 32);
    func_08930EBC(game, made_low, made_high, &local_8, &local_C);
    if (s32_at(game, address_of(local_C)) < 0) {
        const u32 second_code = local_8.f0;
        if (static_cast<s32>(second_code) < 0) {
            func_0886C44C(game, writer, text_08C9F764, table_08C8913C);
        } else {
            const u32 answer = func_0892C880(game, second_code);
            func_0886C44C(game, writer, text_08C9F764, answer);
        }
    } else {
        const u32 answer = func_0892C8B8(game, local_C.f0);
        func_0886C44C(game, writer, text_08C9F764, answer);
    }
    func_089311EC(game, made_low, made_high, &local_18, 0x100u);
    func_0886C44C(game, writer, text_08C9F774, &local_18);
}

// func_0886DEB8(o, x): func_0887C5A4(o + 100) and func_0886F86C(inner + 20) with x, then func_08873E94(inner + 40) with x (tail call).
GT_FUNCTION(0x0886DEB8u, func_0886DEB8, Word, (Game &game, Ptr<Object_0886DE00> o, float x)) {
    {
        GT_FRAME(0x20u);
        (void)func_0887C5A4(game, address_of(o->f64));
        func_0886F86C(game);  // v0 holds this call's result at the tail call
    }
    return func_08873E94(game, address_of(o->f70->f28), x);
}

// 0x0886E648 (a0 = object): the destructor. Store the vtable 0x08CBF770, run func_0886A8B8(+0, index 0..2, 0),
// func_0886AA0C for 2, 5 and 6, then release the member at +0x70 through the virtual at its vtable +0 (a1 = the
// word at +0x70) when +0x74 holds one; continue in the tail call func_0886A858(a0).
GT_FUNCTION(0x0886E648u, func_0886E648, Word, (Game &game, Ptr<Object_0886DE00> self)) {
    GT_FRAME(0x10u);
    self->f0 = methods_08CBF770;
    for (u32 index = 0u; index != 3u; ++index) func_0886A8B8(game, pointer_cast<Object_0886A8B8>(self), index, 0u);
    func_0886AA0C(game, pointer_cast<Object_0886AA0C>(self), 2u);
    func_0886AA0C(game, pointer_cast<Object_0886AA0C>(self), 5u);
    func_0886AA0C(game, pointer_cast<Object_0886AA0C>(self), 6u);
    const Ptr<Object_08B95540> member = self->f74;
    if (member != 0u) {
        call_pointer(game, *member->f0, {member, self->f70});
        self->f74 = 0u;
        self->f70 = 0u;
    }
    frame.close();
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

// 0x0886E6F8 (176 B): stores the vtable, three calls with a1 = 0..2 and a2 = 0, three calls with a1 = 2, 5, 6, then a release of
// the member at +0x74 and a tail call with a0 = this.
GT_FUNCTION(0x0886E6F8u, func_0886E6F8, Word, (Game &game, Ptr<Object_0886DE00> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = methods_08CBF770;
        for (u32 i = 0; i < 3u; ++i) func_0886A8B8(game, pointer_cast<Object_0886A8B8>(self), i, 0u);
        func_0886AA0C(game, pointer_cast<Object_0886AA0C>(self), 2u);
        func_0886AA0C(game, pointer_cast<Object_0886AA0C>(self), 5u);
        func_0886AA0C(game, pointer_cast<Object_0886AA0C>(self), 6u);
        const Ptr<Object_08B95540> obj = self->f74;
        if (obj != 0u) {
            call_pointer(game, *obj->f0, {obj, self->f70});
            self->f74 = 0u;
            self->f70 = 0u;
        }
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

// 0x0886E888 (a0 = self): base constructor 0x0886AD04, the vtable 0x08CBF770 at +0, a 0x3C-byte block built by
// 0x08871908(block), 0x0886FC04(block+0x14), 0x088744FC(block+0x28) and 0x0886F8B4(block+0x14, 1); the block is stored
// at +0x70 with the guarded global 0x08D752E8 (vtable 0x08CBF7A8) at +0x74 and the tail 0x0886AAA4(self, block) runs.
GT_FUNCTION(0x0886E888u, func_0886E888, Void, (Game &game, Ptr<Object_0886DE00> self, Ptr<u8> a1, u32 a2)) {
    GT_FRAME(0x20u);
    func_0886AD04(game, pointer_cast<Object_08854CAC>(self), a1, a2);
    self->f0 = methods_08CBF770;
    const Ptr<Object_08871338> block = static_cast<u32>(func_08B62344(game, 0x3Cu));
    func_08871908(game, block);
    func_0886FC04(game, block + 0x14u);
    func_088744FC(game, address_of(block->f28));
    func_0886F8B4(game);
    self->f70 = block;
    if (g_08D752E0 == 0) {
        if (static_cast<u32>(func_08B6441C(game, &g_08D752E0)) != 0u) {
            g_08D752E8 = methods_08CBF7A8;
            func_08B64494(game, pointer_cast<Object_08B64494>(&g_08D752E0));
        }
    }
    self->f74 = pointer_cast<Object_08B95540>(&g_08D752E8);
    frame.close();
    func_0886AAA4(game, pointer_cast<Object_0886A9C0>(self), pointer_cast<Object_0886AAA4_1>(self->f70));
}

GT_FUNCTION(0x0886E968u, func_0886E968, Void, (Game &)) {
}

GT_FUNCTION(0x0886E970u, func_0886E970, Void, (Game &)) {
}

GT_FUNCTION(0x0886E978u, func_0886E978, Void, (Game &game, Ptr<Object_0886E978> self)) {
    self->f140 = 0u;
}

// func_0886EB08(o, x): func_0887C5A4(o + 100) with x, then func_0886F86C(the object at o + 0x70, + 100) with x (tail call).
GT_FUNCTION(0x0886EB08u, func_0886EB08, Void, (Game &game, Ptr<Object_0886E980> o, float x)) {
    { GT_FRAME(0x20u); func_0887C5A4(game, address_of(o->f64)); }
    func_0886F86C(game);
}

// func_0886EB48(self, first, second) -> 1, or 0 when func_0886F874(self->+0x70 + 0x64, first, second) is 0: the object at
// +0x70 is set up first (func_0886A9A0(self, 5) == 0 runs func_0886AAA4(self, that + 0x64)) and released by func_0886AA0C.
GT_FUNCTION(0x0886EB48u, func_0886EB48, Void, (Game &game, Ptr<Object_0886E980> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    if (func_0886A9A0(game, pointer_cast<Object_0886A9A0>(self), 5u) == 0u) {
        func_0886AAA4(game, pointer_cast<Object_0886A9C0>(self), address_of(self->f70->f64));
    }
    if (func_0886F874(game) == 0u) {
        func_0886AA0C(game, pointer_cast<Object_0886AA0C>(self), 5u);
    }
}

// 0x0886EC54 (a0 = object, a1 = target, a2 = source): with a2 null or 0x08B7B8C4(a2, 0x08C9F790) non-zero, builds a value
// from the virtual at +0xC of the header at word(a0+0x70) with 0x08B4E734(target, sp) and 0x08B507B8(target); v0 = 1 then,
// 0 when the source was rejected.
GT_FUNCTION(0x0886EC54u, func_0886EC54, Word, (Game &game, Ptr<Object_0886E980> owner, Ptr<Object_0886CBE8_1> target, Ptr<u8> source)) {
    GT_FRAME(0x50u);
    const Ptr<Object_08872548_1> header = address_of(owner->f70->fC);
    bool build = true;
    if (source != 0u && static_cast<u32>(func_08B7B8C4(game, source, text_08C9F790)) == 0u) build = false;
    u32 result = 0u;
    if (build) {
        call_pointer(game, header->f0->fC, {frame.at(0), header});
        func_08B4E734(game, target, frame.at(0));
        func_08B507B8(game, target);
        result = 1u;
    }
    return result;
}

// func_0886F1B4(this): object = this[0x70 / 4]; list = object[0x130 / 4]; when list[-3] (the word at list - 0xC) is not 0, func_0886B9A4(this[7], 0, list);
// then a tail call of func_0886F0E0(object, 0) (a0 = this[0x70 / 4] re-read after the call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): list[-3] != 0 (the routes only see 0: the call func_0886B9A4(this[7], 0, list) and the object re-read before the tail call are checked against the asm only).
GT_FUNCTION(0x0886F1B4u, func_0886F1B4, Void, (Game &game, Ptr<Object_0886F1B4> self)) {
    const Ptr<Object_0886F0E0> object = self->f70;
    const Ptr<u8> list = object->f130;
    const u32 count = word(game, list - 0xCu);
    if (count != 0u) {
        GT_FRAME(0x10u);
        func_0886B9A4(game, self->f1C, 0u, list);
    }
    func_0886F0E0(game, self->f70);
}

// 0x0886F51C (a0 = self, a1 = flag byte, a2 = text, a3 = tag or 0, f16 = value): an empty text or an empty first byte
// tail-calls 0x0886F450(self) unchanged; otherwise the object at self+0x70 gets its +0x90 setup, +0x138 = flag and
// +0x13C = f16, then 0x08B945C4(self+0x70 + 0x130, text, 0x08B35F60(text)), and finally the same pair on the
// +0x134 member with `tag` (0 stands for 0x08C89158).
GT_FUNCTION(0x0886F51Cu, func_0886F51C, Void,
            (Game &game, Ptr<Object_0886F450> self, u32 a1, Ptr<u8> text, Ptr<u8> tag_in, float f0, float f1, float f2, float f3, float value)) {
    const u32 flag = a1 & 0xFFu;
    GT_FRAME(0x30u);
    if (text == 0u || s8(*text) == 0) {
        frame.close();
        func_0886F450(game, self);
        return;
    }
    func_08AF322C(game, address_of(self->f70->f90), f0, f1, f2, f3);
    put8(game, self->f70 + 0x138u, flag);
    self->f70->f13C = value;
    const u32 made = gt_libc_strlen(game, text);
    func_08B945C4(game, address_of(self->f70->f130), text, made);
    const Ptr<u8> tag = tag_in != 0u ? tag_in : table_08C89158;
    const Ptr<Object_089F09EC_1> member = self->f70 + 0x134u;
    const u32 made2 = gt_libc_strlen(game, tag);
    frame.close();
    func_08B945C4(game, member, tag, made2);
}

// 0x0886F710 (a0 = this): 0x0886AD04(this), vtable 0x08CBF7D8 at *this, 0x08B62344(0x1D0) initialised by 0x0887347C
// and 0x0886FC04(+0x64): vtable 0x08CD71E8 at +0x90, 1.0f at +0x84, 0x08D752A4 at +0x130 / +0x134, zero at +0x78,
// byte +0x7C, +0x80, byte +0x138, +0x13C, byte +0x140; the object goes to +0x70 and the lazily-initialised static
// 0x08D752F8 (guard 0x08D752F0, vtable 0x08CBF810) to +0x74. 0x0886AAA4(this, this[0x70]) is the tail call.
GT_FUNCTION(0x0886F710u, func_0886F710, Void, (Game &game, Ptr<Object_0886E980> self, Ptr<u8> a1, u32 a2)) {
    Ptr<Object_08872150> item = 0u;
    {
        GT_FRAME(0x20u);
        func_0886AD04(game, pointer_cast<Object_08854CAC>(self), a1, a2);
        self->f0 = methods_08CBF7D8;
        const Ptr<Object_08872150> object = static_cast<u32>(func_08B62344(game, 0x1D0u));
        func_0887347C(game, object);
        func_0886FC04(game, object + 0x64u);
        object->f90 = methods_08CD71E8;
        object->f84 = 1.0f;
        object->f130 = table_08D752A4;
        object->f134 = table_08D752A4;
        object->f78 = 0u;
        object->f7C = 0u;
        object->f80 = 0.0f;
        object->f138 = 0u;
        object->f13C = 0u;
        object->f140 = 0u;
        self->f70 = object;
        if (g_08D752F0->f0 == 0u && static_cast<u32>(func_08B6441C(game, pointer_cast<s8>(&g_08D752F0))) != 0u) {
            g_08D752F8 = methods_08CBF810;
            func_08B64494(game, &g_08D752F0);
        }
        item = self->f70;  // read again after the calls, before the store that follows
        self->f74 = &g_08D752F8;
    }
    func_0886AAA4(game, pointer_cast<Object_0886A9C0>(self), pointer_cast<Object_0886AAA4_1>(item));
}

GT_FUNCTION(0x0886F824u, func_0886F824, Void, (Game &)) {
}

GT_FUNCTION(0x0886F82Cu, func_0886F82C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F834u, func_0886F834, Void, (Game &)) {
}

GT_FUNCTION(0x0886F83Cu, func_0886F83C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F844u, func_0886F844, Void, (Game &)) {
}

GT_FUNCTION(0x0886F84Cu, func_0886F84C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F854u, func_0886F854, Void, (Game &)) {
}

GT_FUNCTION(0x0886F85Cu, func_0886F85C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F864u, func_0886F864, Void, (Game &)) {
}

GT_FUNCTION(0x0886F86Cu, func_0886F86C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F874u, func_0886F874, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F87Cu, func_0886F87C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F884u, func_0886F884, Void, (Game &)) {
}

GT_FUNCTION(0x0886F88Cu, func_0886F88C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F894u, func_0886F894, Void, (Game &)) {
}

GT_FUNCTION(0x0886F89Cu, func_0886F89C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8A4u, func_0886F8A4, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8ACu, func_0886F8AC, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8B4u, func_0886F8B4, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8BCu, func_0886F8BC, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8C4u, func_0886F8C4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x0886F8CCu, func_0886F8CC, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8D4u, func_0886F8D4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F8DCu, func_0886F8DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F8E4u, func_0886F8E4, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8ECu, func_0886F8EC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F8F4u, func_0886F8F4, Void, (Game &)) {
}

GT_FUNCTION(0x0886F8FCu, func_0886F8FC, Void, (Game &)) {
}

GT_FUNCTION(0x0886F904u, func_0886F904, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F90Cu, func_0886F90C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F914u, func_0886F914, Void, (Game &)) {
}

GT_FUNCTION(0x0886F91Cu, func_0886F91C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F924u, func_0886F924, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F92Cu, func_0886F92C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F934u, func_0886F934, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F93Cu, func_0886F93C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F944u, func_0886F944, Void, (Game &)) {
}

GT_FUNCTION(0x0886F94Cu, func_0886F94C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F954u, func_0886F954, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886F95Cu, func_0886F95C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F964u, func_0886F964, Void, (Game &)) {
}

GT_FUNCTION(0x0886F96Cu, func_0886F96C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F974u, func_0886F974, Void, (Game &)) {
}

GT_FUNCTION(0x0886F97Cu, func_0886F97C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F984u, func_0886F984, Void, (Game &)) {
}

GT_FUNCTION(0x0886F98Cu, func_0886F98C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F994u, func_0886F994, Void, (Game &)) {
}

GT_FUNCTION(0x0886F99Cu, func_0886F99C, Void, (Game &)) {
}

GT_FUNCTION(0x0886F9A4u, func_0886F9A4, Void, (Game &)) {
}

GT_FUNCTION(0x0886F9ACu, func_0886F9AC, Void, (Game &)) {
}

GT_FUNCTION(0x0886FA58u, func_0886FA58, Void, (Game &game, Ptr<Object_0886F824> self)) {
    GT_FRAME(0x10u);
    {
        func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
        self->f0 = methods_08CBF840;
    }
    self->f10 = 0u;
    self->fC = 0u;
}

// func_0886FC04(this): func_0887E1E0(this), this[0] = 0x08CBF868, this[0x10] = 0, this[0xC] = 0. v0 = 0x08CBF868.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x0886FC04u, func_0886FC04, Void, (Game &game, Ptr<Object_0886F85C> self)) {
    GT_FRAME(0x10u);
    func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    self->f0 = methods_08CBF868;
    self->f10 = 0u;
    self->fC = 0u;
}

GT_FUNCTION(0x0886FDB0u, func_0886FDB0, Void, (Game &game, Ptr<Object_0886FDB0> self)) {
    GT_FRAME(0x10u);
    {
        func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
        self->f0 = methods_08CBF890;
    }
    self->f10 = 0u;
    self->fC = 0u;
}

} // namespace gt::game
