// Functions from 089B8000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x089B80AC (a0 = this, a1 = a handle, a2 = flag byte): takes a frame string (0x08A36C3C; null reports 0x08A5BB7C) and hands it to
// 0x08A34DA8(string, 0x08CA5918); the object 0x089BD4DC(this) is updated by the flag: set copies this + 0x138 from word +0x15C
// (0x08B207A4), clear runs 0x089AA910(a1) and, when the object has bit 0x80 at +0x138, 0x089A3130 / 0x089B5CD4 / 0x08B207A4, then
// 0x089B7A08 and 0x089B6E88 with a1; both end with 0x089A301C(object, this) and 0x089AB114(a1, 0). The bytes +0x158 / +0x159 are
// cleared and, with an object at +0x130, a frame string made of a1 is passed to its virtual slot 0xCC (object, string, 1, string).
// v0 = the last call's result (0 without the object).
GT_FUNCTION(0x089B80ACu, func_089B80AC, Void, (Game &game, u32 self, u32 handle, u32 a2)) {
    u32 answer = 0u;
    Frame frame(game, 0x40u);
    const u32 flag = a2 & 0xFFu;
    func_08A36C3C(game, frame.at(8u));
    u32 string = word(game, frame.at(8u));
    if (string == 0u) gt_core_null_object_check(game);
    func_08A34DA8(game, string, 0x08CA5918u);
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 object = func_089BD4DC(game, self);
    if (flag != 0u) {
        func_08B207A4(game, self + 0x138u, word(game, self + 0x15Cu));
    } else {
        if (func_089AA910(game, handle) != 0u && (word(game, object + 0x138u) & 0x80u) != 0u) {
            const u32 index = func_089A3130(game, object);
            const s32 slot = static_cast<s32>(func_089B5CD4(game, self, index));
            if (slot >= 0) func_08B207A4(game, self + 0x138u, static_cast<u32>(slot));
        }
        func_089B7A08(game, self, handle);
        func_089B6E88(game, self, handle);
    }
    func_089A301C(game, object, self);
    func_089AB114(game, handle, 0u);
    answer = word(game, self + 0x130u);
    put8(game, self + 0x158u, 0u);
    put8(game, self + 0x159u, 0u);
    if (answer == 0u) return;
    func_08A76AA0(game, frame.at(0xCu));
    func_08A76AA0(game, frame.at(0x10u));
    put(game, frame.at(0u), handle);
    func_08A76AAC(game, frame.at(4u), frame.at(0u));
    if (frame.at(0x10u) != frame.at(4u)) gt_core_holder_reset(game, frame.at(0x10u), word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));
    const u32 target = word(game, self + 0x130u);
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0xCCu, {target, frame.at(0xCu), 1u, frame.at(0x10u)});
    gt_core_holder_destroy(game, frame.at(0x10u));
    gt_core_holder_destroy(game, frame.at(0xCu));
}

// Constructs the object at a0: base constructor 0x089FF16C, then the vtables at +0 and +0x38 (v0 and v1 keep them); the word at +0x9C is zeroed.
// 0x089B8260: with a0's +0x124 empty or its +0x158 byte zero, 0x0896FE3C runs as a tail call (a0-a2 passed through);
// otherwise 0x089B80AC(a0, a1, 1) runs and the function returns 2 itself.
GT_FUNCTION(0x089B8260u, func_089B8260, Word, (Game &game, u32 object, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    if (word(game, object + 0x124u) == 0u || u8_at(game, object + 0x158u) == 0u)
        { frame.close();
          return func_0896FE3C(game, object, a1, a2);  }
    func_089B80AC(game, object, a1, 1u);
    return 2u;
}

// func_089B82F4(this, x): the hovered object (+0x120) loses bit 14 of +0xE0; with a list (+0x124) the
// cursor +0x138 is reset to its count (func_08A008BC, func_08B207AC) and func_089B7A08(this, x) runs for a
// non-empty one; +0x158 cleared.
GT_FUNCTION(0x089B82F4u, func_089B82F4, Void, (Game &game, u32 self, u32 x)) {
    if (const u32 hovered = word(game, self + 288u); hovered != 0u) put(game, hovered + 224u, word(game, hovered + 224u) & ~0x4000u);
    if (const u32 list = word(game, self + 292u); list != 0u) {
        Frame frame(game, 0x10u);
        const u32 count = func_08A008BC(game, list);
        (void)func_08B207AC(game, self + 312u, 0u, count);
        if (static_cast<s32>(count) > 0) (void)func_089B7A08(game, self, x);
    }
    put8(game, self + 344u, 0u);
}

// Registers the script methods of the option menu class on `object`: names it through its virtual method at +0x108,
// replaces the class handle at +0x38 (weak counts), then binds each attribute and method name to its handler.
GT_FUNCTION(0x089B837Cu, func_089B837C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 name = frame.at(4u);
    const u32 table = word(game, object);
    const u32 set_name = word(game, table + 0x108u);
    func_08B85EB8(game, name, 0x08CA5920u, frame.at(1u));
    call_address(game, set_name, {object, name});

    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != 0x08D74FD0u) {  // the shared empty string is not counted
        const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, representation);
    }

    const u32 handle = func_089A24E4(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    func_08B8850C(game, object, 0x08CF6F14u, 0x089B6B2Cu);
    func_08B8D51C(game, object, 0x08CA59F4u, 0x089B6B6Cu, 0u);
    func_08B878E8(game, object, 0x08CA58D0u, 0x089B6BECu, 0x089B6BECu);

    const u32 second_high = word(game, 0x08C8C9CCu);
    const u32 second_low = word(game, 0x08C8C9C8u);
    put(game, frame.at(0x14u), second_high);
    put(game, frame.at(0x10u), second_low);
    func_08BFE438(game, object, 0x08CA59FCu, frame.at(0x10u), 0u);

    func_08B87108(game, object, 0x08CA5A08u, 0x089B7FD8u);
    func_08B87108(game, object, 0x08CA5A14u, 0x089B6CE8u);
    func_08B87108(game, object, 0x08CA5A1Cu, 0x089B6E00u);
    func_08B87108(game, object, 0x08CA5A24u, 0x089B62BCu);
    func_08B87108(game, object, 0x08CA5A30u, 0x089B7E40u);

    const u32 source_high = word(game, 0x08C8C9C4u);
    const u32 source_low = word(game, 0x08C8C9C0u);
    put(game, frame.at(8u), source_low);
    put(game, frame.at(0xCu), source_high);
    func_08BFE2E8(game, object, 0x08CA5A40u, frame.at(8u));

    return func_08B87108(game, object, 0x08CA5A4Cu, 0x089B7988u);
}

GT_FUNCTION(0x089B86A4u, func_089B86A4, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BFE51C(game);
    }
    func_089B8580(game, object);
}

// func_08B1FE38 with other constants:
GT_FUNCTION(0x089B8778u, func_089B8778, Word, (Game &game, u32 a0, u32 a1)) {
    u32 node = word(game, a0 + 0xCu);
    if (node == 0u) {
        return 0u;
    }
    if (a1 == 0u) {
        return node;
    }
    u32 index = 0u;
    for (;;) {
        node = word(game, node + 0x54u);
        if (node == 0u) {
            return 0u;
        }
        ++index;
        if (a1 == index) {
            return node;
        }
    }
}

// func_089B87B8(): leave — releases it on the outermost exit (depth 1 -> 0).
GT_FUNCTION(0x089B87B8u, func_089B87B8, Word, (Game &game)) {
    constexpr u32 kNestedLockCount = 0x08CF4C54u;
    constexpr u32 kNestedLockMutex = 0x08CF4C2Cu;
    const u32 depth = word(game, kNestedLockCount);
    put(game, kNestedLockCount, depth - 1u);
    if (depth == 1u) return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kNestedLockMutex));
    return 1u;
}

GT_FUNCTION(0x089B87ECu, func_089B87EC, Word, (Game &game)) {
    return func_08B344EC(game, 0x08CF4C2Cu);
}

GT_FUNCTION(0x089B87F8u, func_089B87F8, Word, (Game &game)) {
    return func_08B34584(game, 0x08CF4C2Cu);
}

// func_089B883C with other constants:
GT_FUNCTION(0x089B8804u, func_089B8804, Word, (Game &game, u32 self, u32 owner)) {
    constexpr u32 kVtableEF10 = 0x08CCEF10u;
    put(game, self, kVtableEF10);
    put(game, self + 0x4u, owner);
    for (u32 offset = 0x8u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    return func_089BA6B0(game, owner, self);
}

// func_089B883C(this, owner): constructor (vtable, owner at +0x4, five cleared words), then
// func_089BA6B0(owner, this).
GT_FUNCTION(0x089B883Cu, func_089B883C, Word, (Game &game, u32 self, u32 owner)) {
    constexpr u32 kVtableEF10 = 0x08CCEF10u;
    put(game, self, kVtableEF10);
    put(game, self + 0x4u, owner);
    for (u32 offset = 0x8u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    return func_089BA6B0(game, owner, self);
}

GT_FUNCTION(0x089B8874u, func_089B8874, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCEF10u);
    return 0x08CCEF10u;
}

GT_FUNCTION(0x089B8884u, func_089B8884, Word, (Game &game, u32 a0)) {
    constexpr u32 kVtableEF10 = 0x08CCEF10u;
    put(game, a0, kVtableEF10);
    return kVtableEF10;
}

GT_FUNCTION(0x089B8894u, func_089B8894, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEF10u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x089B8900u, func_089B8900, Word, (Game &game, u32 a0, u32 a1)) {
    u32 node = word(game, a0 + 0xCu);
    if (node == 0u) {
        return 0u;
    }
    if (a1 == 0u) {
        return node;
    }
    u32 index = 0u;
    for (;;) {
        node = word(game, node + 0x54u);
        if (node == 0u) {
            return 0u;
        }
        ++index;
        if (a1 == index) {
            return node;
        }
    }
}

// Position of a node in the list at +0xC, or -1.
GT_FUNCTION(0x089B8940u, func_089B8940, Word, (Game &game, u32 a0, u32 wanted)) {
    u32 node = word(game, a0 + 0xCu);
    if (node == 0u) {
        return 0xFFFFFFFFu;
    }
    u32 position = 0u;
    while (node != wanted) {
        node = word(game, node + 0x54u);
        ++position;
        if (node == 0u) {
            position = 0xFFFFFFFFu;
            break;
        }
    }
    return position;
}

// func_089B8980(): enter — takes the lock at 0x08CF4C2C on the outermost entry (depth 0 -> 1).
GT_FUNCTION(0x089B8980u, func_089B8980, Void, (Game &game)) {
    constexpr u32 kNestedLockCount = 0x08CF4C54u;
    constexpr u32 kNestedLockMutex = 0x08CF4C2Cu;
    const u32 depth = word(game, kNestedLockCount);
    put(game, kNestedLockCount, depth + 1u);
      // the store-conditional's success flag
    if (depth == 0u) gt_libc_page_heap_heap_lock(game, kNestedLockMutex);
}

GT_FUNCTION(0x089B89B4u, func_089B89B4, Word, (Game &game, u32 a0, u32 wanted)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, a0 + 0xCu);
    while (node != 0u) {
        const u32 answer = func_08A7BCC0(game, node);
        if (word(game, answer) == word(game, wanted)) {
            return node;
        }
        node = word(game, node + 0x54u);
    }
    return 0u;
}

GT_FUNCTION(0x089B8A10u, func_089B8A10, Word, (Game &game, u32 a0, u32 wanted)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, a0 + 0xCu);
    while (node != 0u) {
        const u32 answer = func_08A7BCC0(game, node);
        if (word(game, answer) == word(game, wanted)) {
            return node;
        }
        node = word(game, node + 0x54u);
    }
    return 0u;
}

// func_089B8BA0(this) -> func_089B8A6C(this, the words at +0xC and +0x10).
GT_FUNCTION(0x089B8BA0u, func_089B8BA0, Word, (Game &game, u32 a0)) {
    return func_089B8A6C(game, a0, word(game, a0 + 0xCu), word(game, a0 + 0x10u));
}

// Tail calls with an argument derived from another.
GT_FUNCTION(0x089B8BACu, func_089B8BAC, Void, (Game &game, u32 a0, u32 a1)) {
    func_089B8A6C(game, a0, a1, a1);
}

// func_089B8BB4(a, b, c): c retained (func_08A5BA28) for func_089B8BAC(a, c) and func_089BA4D8(c, b)
// (when b), then released (func_08A5B970).
GT_FUNCTION(0x089B8BB4u, func_089B8BB4, Word, (Game &game, u32 a, u32 b, u32 c)) {
    {
        Frame frame(game, 0x10u);
        (void)gt_core_object_retain(game, c);
        func_089B8BAC(game, a, c);
        if (b != 0u) func_089BA4D8(game, c, b);
    }
    return gt_core_object_release(game, c);
}

// 0x089B8C18 (a0 = object, a1 = an argument): the list at +0xC of the object; every node goes to 0x089B8BB4(object, a1)
// and the next node is its word at +0x54 (read before the call).
GT_FUNCTION(0x089B8C18u, func_089B8C18, Void, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, self + 0xCu); node != 0u;) {
        const u32 next = word(game, node + 0x54u);
        func_089B8BB4(game, self, argument_value, node);
        node = next;
    }
}

// 0x089B8DA0 (a0 = self, a1 = a flag, a2 = an object, a3 = an extra value): 0x08A5BA28(object); the object's +0x48 member
// through 0x089B8BB4(member, flag, object) when set; with the flag, 0x089BA6CC(object, self), 0x089BAA60(object, flag) and
// 0x089BA6CC(object, 0); 0x089B8C6C(self, object, extra); the virtual +0x190 of the object at self's +4 with (it, object); then
// the tail call 0x08A5B970(object).
GT_FUNCTION(0x089B8DA0u, func_089B8DA0, Word, (Game &game, u32 self, u32 flag, u32 object, u32 extra)) {
    Frame frame(game, 0x20u);
    gt_core_object_retain(game, object);
    const u32 member = word(game, object + 0x48u);
    if (member != 0u) func_089B8BB4(game, member, flag, object);
    if (flag != 0u) {
        func_089BA6CC(game, object, self);
        func_089BAA60(game, object, flag);
        func_089BA6CC(game, object, 0u);
    }
    func_089B8C6C(game, self, object, extra);
    const u32 owner = word(game, self + 4u);
    call_virtual(game, owner, 0x190u, {owner, object});
    frame.close();
    return gt_core_object_release(game, object);
}

// func_089B8E5C(a0, a1, object, other): func_08A5BA28(object); func_089B8BB4(a0, a1, other); func_089B8DA0(a0, a1, object,
// other->+0x54 read before); then a tail jump to func_08A5B970(object).
GT_FUNCTION(0x089B8E5Cu, func_089B8E5C, Word, (Game &game, u32 first, u32 second, u32 object, u32 other)) {
    Frame frame(game, 0x20u);
    gt_core_object_retain(game, object);
    const u32 field = word(game, other + 0x54u);
    func_089B8BB4(game, first, second, other);
    func_089B8DA0(game, first, second, object, field);
    frame.close();
    return gt_core_object_release(game, object);
}

// func_089B8F30(a, b): func_089B8C6C(a, b, 0) (tail call).
GT_FUNCTION(0x089B8F30u, func_089B8F30, Void, (Game &game, u32 a0, u32 a1)) {
    func_089B8C6C(game, a0, a1, 0u);
}

GT_FUNCTION(0x089B92A4u, func_089B92A4, Word, (Game &game)) {
    return word(game, 0x08CF4C7Cu);
}

GT_FUNCTION(0x089B92B0u, func_089B92B0, Word, (Game &game)) {
    return func_089B92A4(game);
}

GT_FUNCTION(0x089B92B8u, func_089B92B8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4C7Cu, answer);
    return result;
}

GT_FUNCTION(0x089B92DCu, func_089B92DC, Word, (Game &game)) {
    put(game, 0x08CF4C7Cu, 0u);
    return ((0x08CF4C7Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089B9370u, func_089B9370, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089B94ACu, func_089B94AC, Void, (Game &game, u32 self, u32 owner)) {
    // Registers the name of every child of a1's list into the set at +0x64.
    Frame frame(game, 0x30u);
    func_089BD1E0(game, self, owner);
    if (owner == 0u) return;
    u32 child = word(game, owner + 0x70u);
    while (child != 0u) {
        func_08A77444(game, frame.at(0u), child);
        func_089BB3A8(game, frame.at(4u), frame.at(0u));
        gt_core_holder_destroy(game, frame.at(0u));
        func_089B8F30(game, self + 0x64u, word(game, frame.at(4u)));
        gt_core_holder_destroy(game, frame.at(4u));
        child = word(game, child + 0x54u);
    }
}

GT_FUNCTION(0x089B95B4u, func_089B95B4, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089B92B0(game);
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

GT_FUNCTION(0x089B9660u, func_089B9660, Void, (Game &game, u32 out, u32 source)) {
    func_089BAC44(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089B95B4(game, out, source);
}

GT_FUNCTION(0x089B96A0u, func_089B96A0, Word, (Game &game, u32 self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        func_089BAC44(game, self, 0x08CF6ED8u);
    }
    return func_089B95B4(game, self, name);
}

GT_FUNCTION(0x089B96E0u, func_089B96E0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BAC34(game, a0, a1);
}

GT_FUNCTION(0x089B96E8u, func_089B96E8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BAC34(game, a0, a1);
}

GT_FUNCTION(0x089B96F0u, func_089B96F0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BAC44(game, a0, a1);
}

GT_FUNCTION(0x089B96F8u, func_089B96F8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BAC44(game, a0, a1);
}

// func_089B9794 with other constants:
GT_FUNCTION(0x089B9700u, func_089B9700, Word, (Game &game, u32 destination, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 temporary = frame.at(8u);
    const u32 slot = frame.at(4u);
    func_089B9660(game, temporary, a1);
    const u32 object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    put(game, frame.at(0u), word(game, object + 0x74u));
    func_08A76AAC(game, slot, frame.at(0u));
    if (destination != slot) gt_core_holder_reset(game, destination, word(game, slot));
    gt_core_holder_destroy(game, slot);
    return gt_core_holder_destroy(game, temporary);
}

// 0x089B9794 / 0x08A024C8: the temporary at frame+8, the word it holds at +0x70 / +0xF8 in frame+0, the value at
// frame+4.
GT_FUNCTION(0x089B9794u, func_089B9794, Word, (Game &game, u32 destination, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 temporary = frame.at(8u);
    const u32 slot = frame.at(4u);
    func_089B9660(game, temporary, a1);
    const u32 object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    put(game, frame.at(0u), word(game, object + 0x70u));
    func_08A76AAC(game, slot, frame.at(0u));
    if (destination != slot) gt_core_holder_reset(game, destination, word(game, slot));
    gt_core_holder_destroy(game, slot);
    return gt_core_holder_destroy(game, temporary);
}

// 0x089B9828 (size 0x80): func_089B932C, then func_089BAC44(this, &block).
GT_FUNCTION(0x089B9828u, func_089B9828, Word, (Game &game, u32 container)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x80u, 4u);
    func_089B932C(game, object);
    put(game, frame.at(0u), object);
    return func_089BAC44(game, container, frame.at(0u));
}

GT_FUNCTION(0x089B9878u, func_089B9878, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x80u, 0x4u);
    func_089B932C(game, object);
    put(game, frame.at(0u), object);
    func_089BAC44(game, out, frame.at(0u));
}

GT_FUNCTION(0x089B98C8u, func_089B98C8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089B9878(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089B9990u, func_089B9990, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCA7C8u);
        put(game, self + 0x38u, 0x08CCA978u);
        func_089B8884(game, self + 0x64u);
        func_089BBAC8(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089B9C6Cu, func_089B9C6C, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76D14u + 0x8u);
    func_08BE9B60(game, 0x08D76D14u, argument_value);
}

GT_FUNCTION(0x089B9CBCu, func_089B9CBC, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08BFE5F4(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x089B9D00u, func_089B9D00, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BFE5F4(game);
    }
    func_089B9B48(game, object);
}

GT_FUNCTION(0x089B9E60u, func_089B9E60, Word, (Game &game)) {
    return word(game, 0x08CF4CB8u);
}

GT_FUNCTION(0x089B9E6Cu, func_089B9E6C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4CB8u, answer);
    return result;
}

GT_FUNCTION(0x089B9E90u, func_089B9E90, Word, (Game &game)) {
    put(game, 0x08CF4CB8u, 0u);
    return ((0x08CF4CB8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089B9E9Cu, func_089B9E9C, Word, (Game &game)) {
    return func_089B9E60(game);
}

GT_FUNCTION(0x089B9EA4u, func_089B9EA4, Void, (Game &game, u32 self, u32 x)) {
    constexpr u32 kVtableC990 = 0x08CBC990u;
    {
        Frame frame(game, 0x10u);
        (void)func_089FD978(game, self);
    }
    put(game, self + 0x1Cu, x);
    put(game, self, kVtableC990);
}

// 0x089B9EE4 (a0 = this, a1 = name): 0x089FD978(this, name), then a1 is stored at +0x1C and the vtable at +0
// (v0 = that vtable); v1 stays the callee's.
GT_FUNCTION(0x089B9EE4u, func_089B9EE4, Word, (Game &game, u32 self, u32 name)) {
    Frame frame(game, 0x10u);
    func_089FD978(game, self);
    put(game, self + 0x1Cu, name);
    put(game, self, 0x08CBC990u);
    return 0x08CBC990u;
}

GT_FUNCTION(0x089B9F24u, func_089B9F24, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF4CA4u, 0x08CA5BACu, 0x20u, 0x089B9E6Cu, 0x089BA0A0u, 0x089B9E90u);
    }
    return 0xFFFFu;
}

// Builds a named object, lets the virtual at +0x108 fill it, swaps the held child and registers three handlers.
GT_FUNCTION(0x089B9F80u, func_089B9F80, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 method = word(game, word(game, self) + 0x108u);
    const u32 name = frame.at(4u);
    func_08B85EB8(game, name, 0x08CA5C04u, frame.at(1u));
    call_address(game, method, {self, name});
    const u32 data = word(game, name);
    const u32 rep = data - 0xCu;
    if (rep != 0x08D74FD0u) {
        const s32 refs = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (refs <= 0) func_08B8542C(game, rep);
    }
    const u32 created = func_089FD934(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, created);
    func_08B8D51C(game, self, 0x08CA5C10u, 0x089BA2F8u, 0u);
    func_08B8D51C(game, self, 0x08CA5C18u, 0x089BA264u, 0u);
    return func_08B8D51C(game, self, 0x08CA5C20u, 0x089BA264u, 0u);
}

GT_FUNCTION(0x089BA0ACu, func_089BA0AC, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_089B9E9C(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x089BA118u, func_089BA118, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FDAC0(game, a0, a1);
}

GT_FUNCTION(0x089BA120u, func_089BA120, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FDAC0(game, a0, a1);
}

GT_FUNCTION(0x089BA128u, func_089BA128, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FDAB0(game, a0, a1);
}

GT_FUNCTION(0x089BA130u, func_089BA130, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FDAB0(game, a0, a1);
}

GT_FUNCTION(0x089BA1E4u, func_089BA1E4, Void, (Game &game, u32 out, u32 source)) {
    func_089FDAB0(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089BA138(game, out, source);
}

GT_FUNCTION(0x089BA224u, func_089BA224, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_089FDAB0(game, self, 0x08CF6ED8u);
    }
    return func_089BA138(game, self, argument_value);
}

// 0x089BA264: the temporary at frame+0, the object's virtual slot 0x114 at frame+4, the slot at frame+8.
GT_FUNCTION(0x089BA264u, func_089BA264, Word, (Game &game, u32 destination, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 argument_value = frame.at(4u);
    const u32 slot = frame.at(8u);
    func_089BA1E4(game, temporary, a1);
    const u32 object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    put(game, argument_value, call_virtual(game, object, 0x114u, {object}).v0);
    func_08A76AAC(game, slot, argument_value);
    if (destination != slot) gt_core_holder_reset(game, destination, word(game, slot));
    gt_core_holder_destroy(game, slot);
    return gt_core_holder_destroy(game, temporary);
}

GT_FUNCTION(0x089BA380u, func_089BA380, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBC990u);
    return func_089FDE00(game, self);
}

GT_FUNCTION(0x089BA390u, func_089BA390, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBC990u);
    return func_089FDE00(game, self);
}

GT_FUNCTION(0x089BA3A0u, func_089BA3A0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBC990u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x089FDE00u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089BA3DCu, func_089BA3DC, Word, (Game &game)) {
    return word(game, 0x08CF4CE4u);
}

GT_FUNCTION(0x089BA3E8u, func_089BA3E8, Word, (Game &game)) {
    return func_089BA3DC(game);
}

GT_FUNCTION(0x089BA3F0u, func_089BA3F0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4CE4u, answer);
    return result;
}

GT_FUNCTION(0x089BA414u, func_089BA414, Word, (Game &game)) {
    put(game, 0x08CF4CE4u, 0u);
    return ((0x08CF4CE4u + 0x8000u) & 0xFFFF0000u);
}

// 0x089BA420 (a0 = object, a1 = a second object read through its vtable): when the object's virtual +0x178 answers
// non-zero, the second object's word +0x17C is called with (a1 = the second object's vtable word, the virtual's
// second answer); then the object's virtual +0x16C, likewise, ends in a tail call of the second object's +0x170
// slot. The second `+0x178` / `+0x16C` call is reached with a1 = `lw a1, 0x0(s2)` (the vtable word), not the object;
// and the `jalr $s0` handler call runs with v0 and a1 both the virtual's answer, not v0 = the target.
GT_FUNCTION(0x089BA420u, func_089BA420, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    if (call_pointer(game, word(game, word(game, self) + 0x178u), {self, other}).v0 != 0u) {
        const u32 other_vtable = word(game, other);
        const u32 handler = word(game, other_vtable + 0x17Cu);
        const u32 argument_value = call_pointer(game, word(game, word(game, self) + 0x178u), {self, other_vtable}).v0;
        call_address(game, handler, {other, argument_value});
    }
    if (call_pointer(game, word(game, word(game, self) + 0x16Cu), {self}).v0 != 0u) {
        const u32 other_vtable = word(game, other);
        const u32 handler = word(game, other_vtable + 0x170u);
        const u32 argument_value = call_pointer(game, word(game, word(game, self) + 0x16Cu), {self, other_vtable}).v0;
        frame.close();
        call_address(game, handler, {other, argument_value});
    }
}

// func_089BA4D8(this, x): for a non-null x, virtual +0x164(x), then virtual +0x154(the object of x's +0x14's
// +0x14) when there is one.
GT_FUNCTION(0x089BA4D8u, func_089BA4D8, Void, (Game &game, u32 self, u32 x)) {
    if (x == 0u) return;
    {
        Frame frame(game, 0x10u);
        call_address(game, word(game, word(game, self) + 0x164u), {self, x});
    }
    const u32 link = word(game, x + 0x14u);
    if (link == 0u) return;
    const u32 object = word(game, link + 0x14u);
      // v0 on the empty exit
    if (object == 0u) return;
      // v0: the vtable, at the jump
    call_address(game, word(game, word(game, self) + 0x154u), {self, object});
}

GT_FUNCTION(0x089BA54Cu, func_089BA54C, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Sets flag bit 8 and clears bit 9 at +0x60.
GT_FUNCTION(0x089BA588u, func_089BA588, Word, (Game &game, u32 self)) {
    const u32 flags = (word(game, self + 0x60u) | 0x100u) & ~0x200u;
    put(game, self + 0x60u, flags);
    return flags;
}

// func_089BA59C(this): when func_08A76E88(this) is 0, sets the low two bits of +0x60 to 1.
GT_FUNCTION(0x089BA59Cu, func_089BA59C, Word, (Game &game, u32 self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08A76E88(game, self);
    }
    if (result == 0u) {
        result = (word(game, self + 0x60u) & ~3u) | 1u;
        put(game, self + 0x60u, result);
    }
    return result;
}

GT_FUNCTION(0x089BA5D4u, func_089BA5D4, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x60u) & 3u;
    if (answer == 1u) func_08A7805C(game, a0);
}

GT_FUNCTION(0x089BA5F8u, func_089BA5F8, Word, (Game &game, u32 self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08A76E88(game, self);
    }
    if (result == 0u) {
        result = (word(game, self + 0x60u) & ~3u) | 2u;
        put(game, self + 0x60u, result);
    }
    return result;
}

GT_FUNCTION(0x089BA630u, func_089BA630, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x60u) & 3u;
    if (answer == 2u) func_08A7805C(game, a0);
}

GT_FUNCTION(0x089BA654u, func_089BA654, Word, (Game &game, u32 self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08A76E88(game, self);
    }
    if (result == 0u) {
        result = (word(game, self + 0x60u) & ~3u) | 3u;
        put(game, self + 0x60u, result);
    }
    return result;
}

GT_FUNCTION(0x089BA68Cu, func_089BA68C, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x60u) & 3u;
    if (answer == 3u) func_08A7805C(game, a0);
}

// func_089BA6CC(this, x): +0x48 = x, +0x4C = x's word at +0x4 (0 for a null x).
GT_FUNCTION(0x089BA6CCu, func_089BA6CC, Void, (Game &game, u32 a0, u32 x)) {
    u32 answer = 0u;
    put(game, a0 + 0x48u, x);
    if (x == 0u) {
        put(game, a0 + 0x4Cu, 0u);
        return;
    }
    answer = word(game, x + 0x4u);
    put(game, a0 + 0x4Cu, answer);
}

GT_FUNCTION(0x089BA6E8u, func_089BA6E8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08A7ED20(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x089BA6F0u, func_089BA6F0, Void, (Game &)) {
}

GT_FUNCTION(0x089BA6F8u, func_089BA6F8, Void, (Game &)) {
}

GT_FUNCTION(0x089BA700u, func_089BA700, Void, (Game &)) {
}

GT_FUNCTION(0x089BA708u, func_089BA708, Void, (Game &game, u32 self, u32 replacement)) {
    Frame frame(game, 0x10u);
    if (replacement != 0u) gt_core_object_retain_weak(game, replacement);
    const u32 previous = word(game, self + 0x3Cu);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x3Cu, replacement);
}

GT_FUNCTION(0x089BA928u, func_089BA928, Word, (Game &game, u32 self, u32 listener)) {
    u32 result = 0u;
    // Notifies the listener, then calls every child of every group of this object with it.
    Frame frame(game, 0x10u);
    const u32 vtable = word(game, listener);
    low_word_before(game, vtable);    const u32 notify = word(game, vtable + 8u);
 low_word_before(game, vtable);
    result = call_address(game, notify, {listener, self}).v0;
    u32 group = word(game, self + 0x44u);
    while (group != 0u) {
        u32 child = word(game, group + 0xCu);
        while (child != 0u) {
            result = call_pointer(game, word(game, word(game, child) + 0x134u), {child, listener}).v0;
            child = word(game, child + 0x54u);
        }
        group = word(game, group + 0x18u);
    }
    return result;
}

// 0x089BA9B4: first node of the list at a0 + 0x4C whose word at +0x60 has bit 3 set; 0 when the list ends.
GT_FUNCTION(0x089BA9B4u, func_089BA9B4, Word, (Game &game, u32 a0)) {
    u32 node = word(game, a0 + 0x4Cu);
    while (node != 0u) {
        if ((word(game, node + 0x60u) & 8u) != 0u) break;
        node = word(game, node + 0x4Cu);
    }
    return node;
}

// func_089BAA60(this, x): for a non-null x, virtual +0x150(the object of x's +0x14's +0x14) when there is
// one, then virtual +0x160(x).
GT_FUNCTION(0x089BAA60u, func_089BAA60, Void, (Game &game, u32 self, u32 x)) {
    if (x == 0u) return;
    if (const u32 link = word(game, x + 0x14u); link != 0u) {
        if (const u32 object = word(game, link + 0x14u); object != 0u) {
            Frame frame(game, 0x10u);
            (void)call_address(game, word(game, word(game, self) + 0x150u), {self, object});
        }
    }
    call_address(game, word(game, word(game, self) + 0x160u), {self, x});
}

// func_089BA9B4 with other constants:
GT_FUNCTION(0x089BAADCu, func_089BAADC, Word, (Game &game, u32 a0)) {
    u32 node = word(game, a0 + 0x4Cu);
    while (node != 0u) {
        if ((word(game, node + 0x60u) & 8u) != 0u) break;
        node = word(game, node + 0x4Cu);
    }
    return node;
}

// func_089BAB0C(this) -> this->ptr3C when it and its +4 word are set, else this.
GT_FUNCTION(0x089BAB0Cu, func_089BAB0C, Word, (Game &game, u32 self)) {
    const u32 link = word(game, self + 0x3Cu);
    u32 result = self;
    if (link != 0u && word(game, link + 0x4u) != 0u) result = word(game, link + 0x4u) != 0u ? link : 0u;
    return result;
}

// The child at +0x3C when it is populated (0 when it emptied), else the object itself.
GT_FUNCTION(0x089BAB48u, func_089BAB48, Word, (Game &game, u32 self)) {
    u32 result = self;
    const u32 child = word(game, self + 0x3Cu);
    if (child != 0u && word(game, child + 0x4u) != 0u) {
        const u32 current = word(game, self + 0x3Cu);
        if (current != 0u) result = word(game, current + 0x4u) != 0u ? current : 0u;
    }
    return result;
}

GT_FUNCTION(0x089BAC14u, func_089BAC14, Void, (Game &game, u32 a0)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u; func_08A7C0D8(game, a0, kLookupTable); }

GT_FUNCTION(0x089BAC20u, func_089BAC20, Word, (Game &game, u32 a0)) {
    return func_08A7C0D8(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x089BAC2Cu, func_089BAC2C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A7C0E8(game, a0, a1);
}

GT_FUNCTION(0x089BAC34u, func_089BAC34, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7C0E8(game, a0, a1);
}

GT_FUNCTION(0x089BAC3Cu, func_089BAC3C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7C0D8(game, a0, a1);
}

GT_FUNCTION(0x089BAC44u, func_089BAC44, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7C0D8(game, a0, a1);
}

GT_FUNCTION(0x089BAC4Cu, func_089BAC4C, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        func_089C9C34(game, slot);
        const u32 first = word(game, slot);
        gt_core_holder_destroy(game, slot);
        return first;
    }
}

// 0x089BAC80: a0 = func_089BAC4C(a0), tail call into func_089C4DD8.
GT_FUNCTION(0x089BAC80u, func_089BAC80, Word, (Game &game)) {
    u32 first;
    {
        Frame frame(game, 0x10u);
        first = func_089BAC4C(game);
    }
    return func_089C4DD8(game, first);
}

GT_FUNCTION(0x089BACA0u, func_089BACA0, Word, (Game &game, u32 self)) {
    return word(game, self + 88u) + static_cast<std::uint32_t>(4);
}

// func_089BACAC(this, name): a lookup of `name` (a string cell: its length is the word at data - 0xC) in the registry s4 = this[0x4C]. With an empty name or a null registry: sp = func_08A69654(sp, name), func_08A7BCC8(this, sp), func_08A69D68(sp) and done. Otherwise p = func_08A7BCC0(this, name), the pair of holders sp + 0x1C = func_08A6972C(_, p) and
// sp + 0x20 = func_08A69654(_, name), func_08A5D438(sp + 0x24) and func_08A7D5FC(s4, sp + 0x24, sp + 0x1C) find the entry e = sp[0x24]. With an entry: func_08A76AA0(sp + 0x28), its virtual slot 0x1C (e, sp + 0x28, sp + 0x18 (func_08A76AA0 first)) fills sp + 0x28 and sp + 0x18 is destroyed; when sp[0x28] is this itself and the two holders differ (sp[0x1C] != sp[0x20]) func_08A5BA28(this), func_08A7DE18(s4, sp + 0x1C),
// func_08A7F5FC(sp + 0x14, s4, sp + 0x20), func_08A7BCC8(this, sp + 0x14) (destroyed with func_08A69D68), func_08A18F14(sp + 0x10, this), func_08A7C5C8(s4, sp + 0x10) (destroyed) and func_08A5B970(this) run; when sp[0x28] is something else the same without func_08A5BA28 / func_08A7DE18 (func_08A7F5FC(sp + 0xC, s4, sp + 0x20), func_08A7BCC8(this, sp + 0xC), func_08A69D68(sp + 0xC),
// func_08A18F14(sp + 8, this), func_08A7C5C8(s4, sp + 8), destroy); sp + 0x28 is destroyed. Without an entry: func_08A7BCC8(this, sp + 0x20) when the holders differ, then func_08A18F14(sp + 4, this), func_08A7C5C8(s4, sp + 4), destroy. At the end sp + 0x24 is destroyed and the holders sp + 0x20 / sp + 0x1C get func_08A69D68. v0 = the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, word(rt, name) - 0xCu) == 0u || registry == 0u) {`; `if (word(rt, found) != 0u) {`; `if (entry == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5CA0u});`; `if (word(rt, result) != self) {`; `} else if (word(rt, first) != word(rt, second)) {`; `if (word(rt, first) != word(rt, second)) (void)call_set(rt, ctx, 0x08A7BCC8u, {self, second});`
GT_FUNCTION(0x089BACACu, func_089BACAC, Void, (Game &game, u32 self, u32 name)) {
    Frame frame(game, 0x60u);
    const u32 registry = word(game, self + 0x4Cu);
    if (word(game, word(game, name) - 0xCu) == 0u || registry == 0u) {
        func_08A69654(game, frame.at(0u), name);
        func_08A7BCC8(game, self, frame.at(0u));
        func_08A69D68(game, frame.at(0u));
        return;
    }
    const u32 first = frame.at(0x1Cu), second = frame.at(0x20u), found = frame.at(0x24u);
    const u32 path = func_08A7BCC0(game, self);
    func_08A6972C(game, first, path);
    func_08A69654(game, second, name);
    func_08A5D438(game, found);
    func_08A7D5FC(game, registry, found, first);
    if (word(game, found) != 0u) {
        const u32 result = frame.at(0x28u);
        func_08A76AA0(game, result);
        const u32 entry = word(game, found);
        if (entry == 0u) (void)gt_core_null_object_check(game);
        const u32 slot = word(game, word(game, entry) + 0x1Cu);  // read in the delay slot of the jal
        const u32 scratch = frame.at(0x18u);
        func_08A76AA0(game, scratch);
        call_address(game, slot, {entry, result, scratch});
        gt_core_holder_destroy(game, scratch);
        if (word(game, result) != self) {
            const u32 local = frame.at(0xCu);
            func_08A7F5FC(game, local, registry, second);
            func_08A7BCC8(game, self, local);
            func_08A69D68(game, local);
            func_08A18F14(game, frame.at(8u), self);
            func_08A7C5C8(game, registry, frame.at(8u));
            gt_core_holder_destroy(game, frame.at(8u));
        } else if (word(game, first) != word(game, second)) {
            gt_core_object_retain(game, self);
            const u32 local = frame.at(0x14u);
            func_08A7DE18(game, registry, first);
            func_08A7F5FC(game, local, registry, second);
            func_08A7BCC8(game, self, local);
            func_08A69D68(game, local);
            func_08A18F14(game, frame.at(0x10u), self);
            func_08A7C5C8(game, registry, frame.at(0x10u));
            gt_core_holder_destroy(game, frame.at(0x10u));
            gt_core_object_release(game, self);
        }
        gt_core_holder_destroy(game, result);
    } else {
        if (word(game, first) != word(game, second)) (void)func_08A7BCC8(game, self, second);
        func_08A18F14(game, frame.at(4u), self);
        func_08A7C5C8(game, registry, frame.at(4u));
        gt_core_holder_destroy(game, frame.at(4u));
    }
    gt_core_holder_destroy(game, found);
    func_08A69D68(game, second);
    func_08A69D68(game, first);
}

// func_089BB1E8(this): the flag word +96 loses bit 8 and gains bit 9; then, when func_089BAF28(this) answers nonzero, func_089BAF40(this, this[22] + 4)
// (tail call); else v0 = 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): func_089BAF28 answering 0 (v0 = 0, no tail call).
GT_FUNCTION(0x089BB1E8u, func_089BB1E8, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    put(game, self + 96u, (word(game, self + 96u) & ~0x100u) | 0x200u);
    {
        Frame frame(game, 0x10u);
        answer = func_089BAF28(game, self);
    }
    if (answer == 0u) return;
    func_089BAF40(game, self, word(game, self + 88u) + 4u);
}

GT_FUNCTION(0x089BB23Cu, func_089BB23C, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        func_089C9C34(game, slot);
        const u32 first = word(game, slot);
        gt_core_holder_destroy(game, slot);
        return first;
    }
}

// 0x089BB270: a0 = func_089BB23C(a0), then a tail call into func_089C4FD4 with it (sp popped in the j delay slot).
GT_FUNCTION(0x089BB270u, func_089BB270, Word, (Game &game)) {
    u32 first;
    {
        Frame frame(game, 0x10u);
        first = func_089BB23C(game);
    }
    return func_089C4FD4(game, first);
}

GT_FUNCTION(0x089BB2FCu, func_089BB2FC, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089BA3E8(game);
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

GT_FUNCTION(0x089BB3A8u, func_089BB3A8, Void, (Game &game, u32 out, u32 source)) {
    func_08A7C0D8(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089BB2FC(game, out, source);
}

// func_089BB3E8(this, x) -> this, after func_089BB3A8(this, &a value func_08A77444 built) and
// func_089BA9E4(*this, x).
GT_FUNCTION(0x089BB3E8u, func_089BB3E8, Void, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x20u);
    (void)func_08A77444(game, frame.at(0u), x);
    (void)func_089BB3A8(game, self, frame.at(0u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    (void)func_089BA9E4(game, word(game, self), x);
}

GT_FUNCTION(0x089BB4C4u, func_089BB4C4, Word, (Game &game, u32 self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        func_08A7C0D8(game, self, 0x08CF6ED8u);
    }
    return func_089BB2FC(game, self, name);
}

GT_FUNCTION(0x089BB504u, func_089BB504, Word, (Game &game, u32, u32 a1, u32 a2)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = 1u;
    if (a1 == 1u) {
        const u32 object = word(game, a2);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 flag = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0 != 0u ? 1u : 0u;
        result = flag;
        put8(game, 0x08CF4D4Cu, flag);
    }
    return result;
}

GT_FUNCTION(0x089BB55Cu, func_089BB55C, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x40u);
    func_089BA708(game, self, other);
    u32 list = word(game, self + 0x44u);
    u32 other_list = word(game, other + 0x44u);  // the branch's delay slot: loaded even when `list` is null
    if (list != 0u) {
        do {
            u32 child = word(game, list + 0xCu);
            u32 other_child = word(game, other_list + 0xCu);  // delay slot of the null test on child
            if (child != 0u) {
                do {
                    func_089BB55C(game, child, other_child);
                    child = word(game, child + 0x54u);
                    other_child = word(game, other_child + 0x54u);  // delay slot
                } while (child != 0u);
            }
            list = word(game, list + 0x18u);
            other_list = word(game, other_list + 0x18u);  // delay slot
        } while (list != 0u);
    }
    const u32 ref_a = frame.at(8);
    const u32 ref_b = frame.at(0xC);
    const u32 bound = frame.at(4);
    func_08A76AA0(game, ref_a);
    func_08A5D438(game, ref_b);
    {
        const u32 table = word(game, other);
        const u32 method = word(game, table + 0x10Cu);
        call_address(game, method, {other, ref_b, 0x08CF6F30u});
    }
    const u32 found = word(game, ref_b);
    if (found != 0u) {
        const u32 method = word(game, word(game, found) + 0x1Cu);
        put(game, frame.at(0), self);
        func_089BAC3C(game, bound, frame.at(0));
        call_address(game, method, {found, ref_a, bound});
        gt_core_holder_destroy(game, bound);
    }
    if (word(game, ref_a) != 0u) {
        const u32 ref_c = frame.at(0x10);
        func_08A76AA0(game, ref_c);
        const u32 target = word(game, ref_a);
        if (target == 0u) gt_core_null_object_check(game);
        const u32 method = word(game, word(game, target) + 0xCCu);
        call_address(game, method, {target, ref_c, 0u, 0u});
        gt_core_holder_destroy(game, ref_c);
    }
    gt_core_holder_destroy(game, ref_b);
    gt_core_holder_destroy(game, ref_a);
}

// func_089BB6C0(holder *out, node, a, b) -> out: the node's context (func_08A77444, func_089BB3A8) with
// func_089BB55C; then the node's handler (its virtual +0x10C with 0x08CF6F24) builds a value
// (its virtual +0x1C) whose virtual +0xCC gets (a, b).
GT_FUNCTION(0x089BB6C0u, func_089BB6C0, Void, (Game &game, u32 out, u32 node, u32 a, u32 b)) {
    Frame frame(game, 0x30u);
    (void)func_08A77444(game, frame.at(0u), node);
    (void)func_089BB3A8(game, out, frame.at(0u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    (void)func_089BB55C(game, word(game, out), node);
    (void)func_08A76AA0(game, frame.at(4u));
    (void)func_08A5D438(game, frame.at(8u));
    (void)call_address(game, word(game, word(game, node) + 268u), {node, frame.at(8u), 0x08CF6F24u});
    if (const u32 handler = word(game, frame.at(8u)); handler != 0u)
        (void)call_address(game, word(game, word(game, handler) + 28u), {handler, frame.at(4u), out});
    if (word(game, frame.at(4u)) != 0u) {
        (void)func_08A76AA0(game, frame.at(12u));
        const u32 value = word(game, frame.at(4u));
        if (value == 0u) (void)gt_core_null_object_check(game);
        (void)call_address(game, word(game, word(game, value) + 204u), {value, frame.at(12u), a, b});
        (void)gt_core_holder_destroy(game, frame.at(12u));
    }
    (void)gt_core_holder_destroy(game, frame.at(8u));
    (void)gt_core_holder_destroy(game, frame.at(4u));
}

// Base-class constructor / destructor pairs of the display tree: func_089BB804 (constructor),
// func_089BBAC8 (destructor), func_089BD168 (members released).
GT_FUNCTION(0x089BB804u, func_089BB804, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    (void)func_08A7E88C(game, self, 0x08CF6FDCu);
    put(game, self, 0x08CB8F58u);
    put(game, self + 0x38u, 0x08CB90F4u);
    for (u32 offset = 0x3Cu; offset <= 0x54u; offset += 4u) put(game, self + offset, 0u);
    (void)func_08A696E4(game, self + 0x58u);
    put(game, self + 0x5Cu, 0u);
    answer = word(game, self + 0x60u) & ~0x3FFu;
    put(game, self + 0x60u, answer);
}

// func_089BB8F4(this, holder *out, const key *k): after func_08A76E3C, searches this and its parents (+0x4C)
// for k — a node that answers (func_08A7C230 false) with k as its key gives func_08A18F14's value, otherwise
// each node's virtual +0x10C(out, k) — until out is set.
GT_FUNCTION(0x089BB8F4u, func_089BB8F4, Void, (Game &game, u32 self, u32 out, u32 key)) {
    Frame frame(game, 0x30u);
    (void)func_08A76E3C(game, self, out, key);
    if (word(game, out) != 0u) return;
    for (u32 node = self; node != 0u; node = word(game, node + 76u)) {
        if (func_08A7C230(game, node) == 0u &&
            word(game, func_08A7BCC0(game, node)) == word(game, key)) {
            (void)func_08A18F14(game, frame.at(0u), node);
            if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
            gt_core_holder_destroy(game, frame.at(0u));
            return;
        }
        call_address(game, word(game, word(game, node) + 0x10Cu), {node, out, key});
        if (word(game, out) != 0u) return;
    }
}

// Makes the 0x240-byte list at self+0x5C on first use (words +0x10 and +0xC point to block+4; +0x14, +0x4, +0x8 cleared).
// Then func_08A7BCC0(*param), func_08A6972C(sp+8, that), func_089FCC10(sp+0xC, param), func_08BFE9FC(list, sp+8); the
// byte of its v1 result goes to a stack temporary; then func_08A5B9EC(sp+0xC) and func_08A69D68(sp+8). Returns the last v0.
GT_FUNCTION(0x089BB9DCu, func_089BB9DC, Void, (Game &game, u32 self, u32 param)) {
    Frame frame(game, 0x40u);
    u32 list = word(game, self + 0x5Cu);
    if (list == 0u) {
        const u32 block = func_08A5BC20(game, 0x240u, 4u);
        put(game, block + 0x10u, block + 4u);
        put(game, block + 0x14u, 0u);
        put(game, block + 4u, 0u);
        put(game, block + 8u, 0u);
        put(game, block + 0xCu, block + 4u);
        put(game, self + 0x5Cu, block);
        list = block;
    }
    const u32 object = word(game, param);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = func_08A7BCC0(game, object);
    func_08A6972C(game, frame.at(8u), first);
    func_089FCC10(game, frame.at(0xCu), param);
    const u64 both = func_08BFE9FC(game, list, frame.at(8u));
    put(game, frame.at(0x14u), static_cast<u32>(both >> 32));
    const u32 low_byte = u8_at(game, frame.at(0x14u));
    const u32 result = static_cast<u32>(both);
    put(game, frame.at(0u), result);
    put8(game, frame.at(4u), low_byte);
    put(game, frame.at(0x10u), result);
    gt_core_holder_destroy(game, frame.at(0xCu));
    func_08A69D68(game, frame.at(8u));
}

GT_FUNCTION(0x089BBAC8u, func_089BBAC8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CB8F58u);
    put(game, self + 0x38u, 0x08CB90F4u);
    {
        Frame frame(game, 0x10u);
        (void)func_08A69D68(game, self + 0x58u);
        for (const u32 member : {0x40u, 0x3Cu})
            if (const u32 object = word(game, self + member); object != 0u) (void)gt_core_object_release_weak(game, object);
        func_0897D548(game, self + 0x38u);
    }
    return func_08A7D4E4(game, self);
}

// func_089BBED8(this, out, holder): with no object, out = a fresh func_08A76AA0 value; otherwise the object's
// virtual +0x1C(out, &v) for v = func_08A76AAC(&this).
GT_FUNCTION(0x089BBED8u, func_089BBED8, Void, (Game &game, u32 self, u32 out, u32 holder)) {
    Frame frame(game, 0x20u);
    if (word(game, holder) == 0u) {
        (void)func_08A76AA0(game, frame.at(0u));
        if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    } else {
        put(game, frame.at(4u), self);
        (void)func_08A76AAC(game, frame.at(8u), frame.at(4u));
        const u32 object = word(game, holder);
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, out, frame.at(8u)});
        gt_core_holder_destroy(game, frame.at(8u));
    }
}

} // namespace gt::game
