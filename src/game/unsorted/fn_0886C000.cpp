// Functions from 0886C000 on, in address order.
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
GT_FUNCTION(0x0886C0C4u, func_0886C0C4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, self + 4u);
    const u32 owner = word(game, holder + 0x6Cu);
    if (owner != 0u) func_088B0754(game, owner);
    u32 node = word(game, word(game, self + 4u) + 4u);
    while (node != 0u) {
        const u32 object = word(game, node);
        call_pointer(game, word(game, word(game, object) + 0x10u), {object});
        node = word(game, node + 8u);
    }
}

// func_0886C12C(this, index, object): with d = this[4]: d[0x10 + 4 * index] = object; an old child d[0x1C + 4 * index] gets its virtual slot 0x2C called and is cleared. A non-null object with index 0 or 1 becomes the child d[0x1C] / d[0x20] (the answer of its virtual slot 0x18), which is then set up: slot 8 of the child
// with func_0887BD94(2 or 1), slot 0x14 (child, this), slot 0x18 (child, D_08B93AA0 / D_08B93AA8) and slot 0x28 (child). Then every listener of the list d[4] (each node {listener, ., next}) gets its virtual slot 8 called with (listener, index, object) - not for a null object or an index above 1, whose list is walked
// from d[4] straight away. v0 = the last call's answer, or d + 4 * index / 1 where no call ran after those loads.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (child != 0u)`; `} else`; `} else if (index == 1u)`
GT_FUNCTION(0x0886C12Cu, func_0886C12C, Void, (Game &game, u32 self, u32 index, u32 object)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    put(game, word(game, self + 4u) + (index << 2) + 0x10u, object);
    u32 holder = word(game, self + 4u);
    const u32 old = word(game, holder + (index << 2) + 0x1Cu);
    if (old != 0u) {
        call_slot(game, old, 0x2Cu, {old});
        low_word_before(game, word(game, self + 4u) + (index << 2)); answer = word(game, self + 4u) + (index << 2);
        put(game, answer + 0x1Cu, 0u);
        holder = word(game, self + 4u);
    }
    u32 head = 0u;  // s0 when the listener loop starts
    const auto bind = [&](u32 field, u32 kind, u32 constant) {
        const u32 made = call_pointer(game, word(game, word(game, object) + 0x18u), {object}).v0;
        put(game, holder + field, made);
        const u32 current = word(game, self + 4u);
        const u32 child = word(game, current + field);
        if (child != 0u) {
            const u32 method = word(game, word(game, child) + 8u);  // s0, the delay slot of the jal
            const u32 code = func_0887BD94(game, kind);
            call_address(game, method, {child, code});
            const u32 second = word(game, word(game, self + 4u) + field);
            call_pointer(game, word(game, word(game, second) + 0x14u), {second, self});
            const u32 third = word(game, word(game, self + 4u) + field);
            call_pointer(game, word(game, word(game, third) + 0x18u), {third, constant});
            const u32 fourth = word(game, word(game, self + 4u) + field);
            call_pointer(game, word(game, word(game, fourth) + 0x28u), {fourth});
            head = word(game, word(game, self + 4u) + 4u);
        } else {
            head = word(game, current + 4u);
        }
    };
    if (object == 0u) {
        head = word(game, holder + 4u);
    } else if (index == 0u) {
        bind(0x1Cu, 2u, 0x08B93AA0u);
    } else if (index == 1u) {
        bind(0x20u, 1u, 0x08B93AA8u);
    } else {
        head = word(game, holder + 4u);
    }
    while (head != 0u) {
        const u32 listener = word(game, head);
        call_address(game, word(game, word(game, listener) + 8u), {listener, index, object});
        head = word(game, head + 8u);
    }
}

// 0x0886C31C (a0 = a holder, a1 = a key): looks the key up in the tree at *(a0 + 4) + 0x1DC (0x08B93AE8); when it is absent
// or the key is below the found entry's key (word +0x10), 0x08B940D8 inserts it; v0 = the byte at +0x14 of the entry.
GT_FUNCTION(0x0886C31Cu, func_0886C31C, Word, (Game &game, u32 a0, u32 key)) {
    Frame frame(game, 0x30u);
    put(game, frame.at(0x10), key);
    const u32 owner = word(game, a0 + 4u);
    const u32 tree = owner + 0x1DCu;
    u32 entry = func_08B93AE8(game, tree, frame.at(0x10));
    const bool insert = owner + 0x1E0u == entry || static_cast<s32>(word(game, frame.at(0x10))) < static_cast<s32>(word(game, entry + 0x10u));
    if (insert) {
        put(game, frame.at(0), word(game, frame.at(0x10)));
        put8(game, frame.at(4), 0u);
        entry = func_08B940D8(game, tree, entry, frame.at(0));
    }
    return u8_at(game, entry + 0x14u);
}

// 0x0886C3A4 (168 B): two calls on a0's block (the second gets the first's sp+4 out word), then a compare against 0x08D75298
// (the list head) with a release call; returns the word at +0x14 of the second result, or 0 when it is the object at +0x1F8.
GT_FUNCTION(0x0886C3A4u, func_0886C3A4, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    u32 s0 = word(game, self + 4u);
    func_08B93CD8(game, sp + 4u, a1, sp + 1u);
    s0 += 0x1F4u;
    const u32 s1 = func_08B93D94(game, s0, sp + 4u);
    const u32 v1 = word(game, sp + 4u);
    const u32 node = v1 - 0xCu;
    if (node != 0x08D75298u) {
        const u32 r = func_08B60804(game, v1 - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(r) <= 0) func_08B93554(game, node);
    }
    const u32 check = word(game, self + 4u) + 0x1F8u;
    u32 result = 0u;
    if (check != s1) result = word(game, s1 + 0x14u);
    return result;
}

// 0x0886CB54 (a0 = the object, a1 = the key, a2 = the value): an ordered-container insert. 0x08B93AE8 finds the node
// from the object's +0x1DC; the end node (+0x1E0) or a key below the node's +0x10 builds a new node with 0x08B940D8
// (its key at sp, a zero byte at sp + 4) and stores the value at +0x14; any other key stores the value in the node.
GT_FUNCTION(0x0886CB54u, func_0886CB54, Void, (Game &game, u32 self, u32 key, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 tree = word(game, self + 4u);
    const u32 owner = tree + 0x1DCu;
    const u32 end = tree + 0x1E0u;
    put(game, frame.at(0x10u), key);
    const u32 found = func_08B93AE8(game, owner, frame.at(0x10u));
    if (end == found || static_cast<s32>(key) < static_cast<s32>(word(game, found + 0x10u))) {  // `slt`: the keys are signed
        put(game, frame.at(0u), key);
        put8(game, frame.at(4u), 0u);
        const u32 node = func_08B940D8(game, owner, found, frame.at(0u));
        put8(game, node + 0x14u, value);
        return;
    }
    put8(game, found + 0x14u, value);
      // the comparison that sent it here
}

// 0x0886D0CC (self = this): tears down self and its sub-object, deleting the sub-object if present, then tail-calls the
// deleter 0x08B64654 for self itself.
GT_FUNCTION(0x0886D0CCu, func_0886D0CC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CBF748u);
    func_0886BF44(game, self, 0u);
    for (u32 round = 0u; round != 4u; ++round) func_0886B600(game);
    const u32 inner = word(game, self + 4u);
    if (inner != 0u) {
        for (u32 slot = 0u; slot != 3u; ++slot) {
            const u32 member = word(game, inner + 0x1Cu + 4u * slot);
            if (member == 0u) continue;
            call_virtual(game, member, 0x2Cu, {member});
            put(game, inner + 0x1Cu + 4u * slot, 0u);
        }
        const u32 part = inner + 0xF8u;
        func_08B95120(game, inner + 0x1F4u, word(game, inner + 0x1F4u + 8u));
        func_08B93D3C(game, inner + 0x1DCu, word(game, inner + 0x1DCu + 8u));
        func_08B95080(game, inner + 0x1C4u, word(game, inner + 0x1C4u + 8u));
        const u32 first_block = word(game, inner + 0x13Cu);
        put(game, inner + 0xF8u, 0x08CC6850u);
        if (first_block != 0u) release_block(game, first_block);
        put(game, part, 0x08CC6838u);
        func_08B28DC4(game, part + 0x18u);
        const u32 second_block = word(game, part + 0x10u);
        if (second_block != 0u) release_block(game, second_block);
        const u32 third_block = word(game, part + 8u);
        if (third_block != 0u) release_block(game, third_block);
        const u32 fourth_block = word(game, inner + 0xF4u);
        if (fourth_block != 0u) release_block(game, fourth_block);
        func_0887D4EC(game, inner + 0x88u);
        func_0890AFC0(game, inner + 0x60u);
        put(game, inner + 0x38u, 0x08CBFF08u);
        func_0887C8E8(game, inner + 0x3Cu);
        put(game, inner + 0x38u, 0x08CD7118u);
        put(game, inner, 0x08CBF758u);
        func_08B1FD74(game, inner);
        func_08B64654(game, inner);
    }
    frame.close();
    func_08B64654(game, self);
}

// Adds `value` (a string) under `key` in the tree of `writer` (at word(writer+4)+0x1C4), inserting the entry when it is not there.
// A zero key also converts the value and reports it, or the failure codes, through 0x0886C44C.
GT_FUNCTION(0x0886D3ACu, func_0886D3AC, Void, (Game &game, u32 writer, u32 key, u32 value)) {
    Frame frame(game, 0x150u);
    const u32 base = word(game, writer + 4u);
    put(game, frame.at(0x120u), key);
    const u32 tree = base + 0x1C4u;
    const u32 candidate = func_08B93AB0(game, tree, frame.at(0x120u));
    u32 element = candidate;
    if (base + 0x1C8u == candidate || s32_at(game, frame.at(0x120u)) < s32_at(game, candidate + 0x10u)) {
        const u32 new_key = word(game, frame.at(0x120u));
        const u32 empty = 0x08D75298u;  // the shared empty cell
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
    func_08B945C4(game, element + 0x14u, value, count);
    if (word(game, frame.at(0x120u)) != 0u) return;
    const u64 made = func_08930170(game, value);
    const u32 made_low = static_cast<u32>(made);
    const u32 made_high = static_cast<u32>(made >> 32);
    func_08930EBC(game, made_low, made_high, frame.at(8u), frame.at(0xCu));
    if (s32_at(game, frame.at(0xCu)) < 0) {
        const u32 second_code = word(game, frame.at(8u));
        if (static_cast<s32>(second_code) < 0) {
            func_0886C44C(game, writer, 0x08C9F764u, 0x08C8913Cu);
        } else {
            const u32 answer = func_0892C880(game, second_code);
            func_0886C44C(game, writer, 0x08C9F764u, answer);
        }
    } else {
        const u32 answer = func_0892C8B8(game, word(game, frame.at(0xCu)));
        func_0886C44C(game, writer, 0x08C9F764u, answer);
    }
    func_089311EC(game, made_low, made_high, frame.at(0x18u), 0x100u);
    func_0886C44C(game, writer, 0x08C9F774u, frame.at(0x18u));
}

// func_0886DEB8(o, x): func_0887C5A4(o + 100) and func_0886F86C(inner + 20) with x, then func_08873E94(inner + 40) with x (tail call).
GT_FUNCTION(0x0886DEB8u, func_0886DEB8, Word, (Game &game, u32 o, float x)) {
    {
        Frame frame(game, 0x20u);
        (void)func_0887C5A4(game, o + 100u);
        func_0886F86C(game);  // v0 holds this call's result at the tail call
    }
    return func_08873E94(game, word(game, o + 112u) + 40u, x);
}

// 0x0886E648 (a0 = object): the destructor. Store the vtable 0x08CBF770, run func_0886A8B8(+0, index 0..2, 0),
// func_0886AA0C for 2, 5 and 6, then release the member at +0x70 through the virtual at its vtable +0 (a1 = the
// word at +0x70) when +0x74 holds one; continue in the tail call func_0886A858(a0).
GT_FUNCTION(0x0886E648u, func_0886E648, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF770u);
    for (u32 index = 0u; index != 3u; ++index) func_0886A8B8(game, self, index, 0u);
    func_0886AA0C(game, self, 2u);
    func_0886AA0C(game, self, 5u);
    func_0886AA0C(game, self, 6u);
    const u32 member = word(game, self + 0x70u + 4u);
    if (member != 0u) {
        call_pointer(game, word(game, word(game, member)), {member, word(game, self + 0x70u)});
        put(game, self + 0x70u + 4u, 0u);
        put(game, self + 0x70u, 0u);
    }
    frame.close();
    return func_0886A858(game, self);
}

// 0x0886E6F8 (176 B): stores the vtable, three calls with a1 = 0..2 and a2 = 0, three calls with a1 = 2, 5, 6, then a release of
// the member at +0x74 and a tail call with a0 = this.
GT_FUNCTION(0x0886E6F8u, func_0886E6F8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBF770u);
        for (u32 i = 0; i < 3u; ++i) func_0886A8B8(game, self, i, 0u);
        func_0886AA0C(game, self, 2u);
        func_0886AA0C(game, self, 5u);
        func_0886AA0C(game, self, 6u);
        const u32 obj = word(game, self + 0x70u + 4u);
        if (obj != 0u) {
            call_pointer(game, word(game, word(game, obj)), {obj, word(game, self + 0x70u)});
            put(game, self + 0x70u + 4u, 0u);
            put(game, self + 0x70u, 0u);
        }
    }
    return func_0886A858(game, self);
}

// 0x0886E888 (a0 = self): base constructor 0x0886AD04, the vtable 0x08CBF770 at +0, a 0x3C-byte block built by
// 0x08871908(block), 0x0886FC04(block+0x14), 0x088744FC(block+0x28) and 0x0886F8B4(block+0x14, 1); the block is stored
// at +0x70 with the guarded global 0x08D752E8 (vtable 0x08CBF7A8) at +0x74 and the tail 0x0886AAA4(self, block) runs.
GT_FUNCTION(0x0886E888u, func_0886E888, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    func_0886AD04(game, self, a1, a2);
    put(game, self, 0x08CBF770u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x3Cu));
    func_08871908(game, block);
    func_0886FC04(game, block + 0x14u);
    func_088744FC(game, block + 0x28u);
    func_0886F8B4(game);
    put(game, self + 0x70u, block);
    if (s8_at(game, 0x08D752E0u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D752E0u)) != 0u) {
            put(game, 0x08D752E8u, 0x08CBF7A8u);
            func_08B64494(game, 0x08D752E0u);
        }
    }
    put(game, self + 0x74u, 0x08D752E8u);
    frame.close();
    func_0886AAA4(game, self, word(game, self + 0x70u));
}

GT_FUNCTION(0x0886E968u, func_0886E968, Void, (Game &)) {
}

GT_FUNCTION(0x0886E970u, func_0886E970, Void, (Game &)) {
}

GT_FUNCTION(0x0886E978u, func_0886E978, Void, (Game &game, u32 self)) {
    put8(game, self + 320u, 0u);
}

// func_0886EB08(o, x): func_0887C5A4(o + 100) with x, then func_0886F86C(the object at o + 0x70, + 100) with x (tail call).
GT_FUNCTION(0x0886EB08u, func_0886EB08, Void, (Game &game, u32 o, float x)) {
    { Frame frame(game, 0x20u); func_0887C5A4(game, o + 100u); }
    func_0886F86C(game);
}

// func_0886EB48(self, first, second) -> 1, or 0 when func_0886F874(self->+0x70 + 0x64, first, second) is 0: the object at
// +0x70 is set up first (func_0886A9A0(self, 5) == 0 runs func_0886AAA4(self, that + 0x64)) and released by func_0886AA0C.
GT_FUNCTION(0x0886EB48u, func_0886EB48, Void, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    if (func_0886A9A0(game, self, 5u) == 0u) {
        func_0886AAA4(game, self, word(game, self + 0x70u) + 0x64u);
    }
    if (func_0886F874(game) == 0u) {
        func_0886AA0C(game, self, 5u);
    }
}

// 0x0886EC54 (a0 = object, a1 = target, a2 = source): with a2 null or 0x08B7B8C4(a2, 0x08C9F790) non-zero, builds a value
// from the virtual at +0xC of the header at word(a0+0x70) with 0x08B4E734(target, sp) and 0x08B507B8(target); v0 = 1 then,
// 0 when the source was rejected.
GT_FUNCTION(0x0886EC54u, func_0886EC54, Word, (Game &game, u32 owner, u32 target, u32 source)) {
    Frame frame(game, 0x50u);
    const u32 header = word(game, owner + 0x70u) + 0xCu;
    bool build = true;
    if (source != 0u && static_cast<u32>(func_08B7B8C4(game, source, 0x08C9F790u)) == 0u) build = false;
    u32 result = 0u;
    if (build) {
        call_pointer(game, word(game, word(game, header) + 0xCu), {frame.at(0), header});
        func_08B4E734(game, target, frame.at(0));
        func_08B507B8(game, target);
        result = 1u;
    }
    return result;
}

// func_0886F1B4(this): object = this[0x70 / 4]; list = object[0x130 / 4]; when list[-3] (the word at list - 0xC) is not 0, func_0886B9A4(this[7], 0, list);
// then a tail call of func_0886F0E0(object, 0) (a0 = this[0x70 / 4] re-read after the call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): list[-3] != 0 (the routes only see 0: the call func_0886B9A4(this[7], 0, list) and the object re-read before the tail call are checked against the asm only).
GT_FUNCTION(0x0886F1B4u, func_0886F1B4, Void, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x70u);
    const u32 list = word(game, object + 0x130u);
    const u32 count = word(game, list - 0xCu);
    if (count != 0u) {
        Frame frame(game, 0x10u);
        func_0886B9A4(game, word(game, self + 0x1Cu), 0u, list);
    }
    func_0886F0E0(game, word(game, self + 0x70u));
}

// 0x0886F51C (a0 = self, a1 = flag byte, a2 = text, a3 = tag or 0, f16 = value): an empty text or an empty first byte
// tail-calls 0x0886F450(self) unchanged; otherwise the object at self+0x70 gets its +0x90 setup, +0x138 = flag and
// +0x13C = f16, then 0x08B945C4(self+0x70 + 0x130, text, 0x08B35F60(text)), and finally the same pair on the
// +0x134 member with `tag` (0 stands for 0x08C89158).
GT_FUNCTION(0x0886F51Cu, func_0886F51C, Void,
            (Game &game, u32 self, u32 a1, u32 text, u32 tag_in, float f0, float f1, float f2, float f3, float value)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x30u);
    if (text == 0u || s8_at(game, text) == 0) {
        frame.close();
        func_0886F450(game, self);
        return;
    }
    func_08AF322C(game, word(game, self + 0x70u) + 0x90u, f0, f1, f2, f3);
    put8(game, word(game, self + 0x70u) + 0x138u, flag);
    put_float(game, word(game, self + 0x70u) + 0x13Cu, value);
    const u32 made = gt_libc_strlen(game, text);
    func_08B945C4(game, word(game, self + 0x70u) + 0x130u, text, made);
    const u32 tag = tag_in != 0u ? tag_in : 0x08C89158u;
    const u32 member = word(game, self + 0x70u) + 0x134u;
    const u32 made2 = gt_libc_strlen(game, tag);
    frame.close();
    func_08B945C4(game, member, tag, made2);
}

// 0x0886F710 (a0 = this): 0x0886AD04(this), vtable 0x08CBF7D8 at *this, 0x08B62344(0x1D0) initialised by 0x0887347C
// and 0x0886FC04(+0x64): vtable 0x08CD71E8 at +0x90, 1.0f at +0x84, 0x08D752A4 at +0x130 / +0x134, zero at +0x78,
// byte +0x7C, +0x80, byte +0x138, +0x13C, byte +0x140; the object goes to +0x70 and the lazily-initialised static
// 0x08D752F8 (guard 0x08D752F0, vtable 0x08CBF810) to +0x74. 0x0886AAA4(this, this[0x70]) is the tail call.
GT_FUNCTION(0x0886F710u, func_0886F710, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    u32 item = 0u;
    {
        Frame frame(game, 0x20u);
        func_0886AD04(game, self, a1, a2);
        put(game, self, 0x08CBF7D8u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x1D0u));
        func_0887347C(game, object);
        func_0886FC04(game, object + 0x64u);
        put(game, object + 0x90u, 0x08CD71E8u);
        put_float(game, object + 0x84u, 1.0f);
        put(game, object + 0x130u, 0x08D752A4u);
        put(game, object + 0x134u, 0x08D752A4u);
        put(game, object + 0x78u, 0u);
        put8(game, object + 0x7Cu, 0u);
        put(game, object + 0x80u, 0u);
        put8(game, object + 0x138u, 0u);
        put(game, object + 0x13Cu, 0u);
        put8(game, object + 0x140u, 0u);
        put(game, self + 0x70u, object);
        if (u8_at(game, 0x08D752F0u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D752F0u)) != 0u) {
            put(game, 0x08D752F8u, 0x08CBF810u);
            func_08B64494(game, 0x08D752F0u);
        }
        item = word(game, self + 0x70u);  // read again after the calls, before the store that follows
        put(game, self + 0x74u, 0x08D752F8u);
    }
    func_0886AAA4(game, self, item);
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

GT_FUNCTION(0x0886FA58u, func_0886FA58, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_0887E1E0(game, self);
        put(game, self, 0x08CBF840u);
    }
    put(game, self + 0x10u, 0u);
    put(game, self + 0xCu, 0u);
}

// func_0886FC04(this): func_0887E1E0(this), this[0] = 0x08CBF868, this[0x10] = 0, this[0xC] = 0. v0 = 0x08CBF868.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x0886FC04u, func_0886FC04, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_0887E1E0(game, self);
    put(game, self, 0x08CBF868u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0xCu, 0u);
}

GT_FUNCTION(0x0886FDB0u, func_0886FDB0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_0887E1E0(game, self);
        put(game, self, 0x08CBF890u);
    }
    put(game, self + 0x10u, 0u);
    put(game, self + 0xCu, 0u);
}

} // namespace gt::game
