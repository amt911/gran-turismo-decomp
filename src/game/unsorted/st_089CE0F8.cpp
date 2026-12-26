// Structured rewrites of functions from 089CE0F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Count of the object's entries from 0x089CDFC4, plus one when its word at +0x188 is set.
GT_FUNCTION(0x089CE0F8u, func_089CE0F8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 extra = word(game, object + 0x188u) != 0u ? 1u : 0u;
    const u32 count = func_089CDFC4(game, object);
    return extra + count;
}

// The entry count (0x089CE0F8) of the object, read under the lock at 0x08CF5134.
GT_FUNCTION(0x089CE124u, func_089CE124, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5134u);
    const u32 count = func_089CE0F8(game, object);
    gt_libc_page_heap_heap_unlock(game, 0x08CF5134u);
    return count;
}

// Turns (object, index) into a valid entry index or -1. With bit 2 of the flags at +0x14C the index wraps around the
// count; otherwise it must be inside the list.
GT_FUNCTION(0x089CE170u, func_089CE170, Word, (Game &game, u32 object, s32 index)) {
    Frame frame(game, 0x10u);
    const s32 count = signed_of(func_089CDFC4(game, object));
    if (count <= 0) {
        return 0xFFFFFFFFu;
    }
    if ((word(game, object + 0x14Cu) & 4u) != 0u) {
        s32 wrapped = remainder(index, count);
        if (wrapped < 0) wrapped += count;
        return static_cast<u32>(wrapped);
    }
    if (index >= 0 && index < signed_of(func_089CE0F8(game, object))) {
        return static_cast<u32>(index);
    }
    return 0xFFFFFFFFu;
}

// Only in mode 3 (third argument): builds three temporary holders from the argument block (fourth argument) and passes
// their values, with the result of the block object's virtual +0x3C, to 0x089CF330.
GT_FUNCTION(0x089CF6D4u, MListBox_setItemWidget, Word, (Game &game, u32, u32 a1, u32 mode, u32 block)) {
    Frame frame(game, 0x40u);
    if (mode != 3u) {
        return 3u;
    }
    const u32 first = frame.at(0x8u), second = frame.at(0xCu), third = frame.at(0x10u);
    func_089CD62C(game, first, a1);
    put(game, frame.at(0x4u), word(game, block + 4u));
    func_089AB244(game, second, frame.at(0x4u));
    put(game, frame.at(0x0u), word(game, block + 8u));
    func_08969188(game, third, frame.at(0x0u));
    const u32 value = word(game, first);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, block);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x3Cu, {object}).v0;
    func_089CF330(game, value, result, word(game, second), third);
    gt_core_holder_destroy(game, third);
    gt_core_holder_destroy(game, second);
    return gt_core_holder_destroy(game, first);
}

// Steps the object's current index (+0x198) forward by up to `steps` usable entries and moves to the result with
// 0x089CE914. Answers 1 when it moved, 0 otherwise.
GT_FUNCTION(0x089CFAB8u, func_089CFAB8, Word, (Game &game, u32 object, s32 steps)) {
    Frame frame(game, 0x20u);
    u32 index = word(game, object + 0x198u);
    if (steps <= 0) {
        return 0u;
    }
    s32 taken = 0;
    while (true) {
        const u32 wraps = word(game, object + 0x14Cu) & 4u;
        ++index;
        if (wraps == 0u) {
            const u32 count = func_089CE124(game, object);
            if (index == count) {
                if ((word(game, object + 0x14Cu) & 2u) == 0u) {
                    // Stop on the last entry.
                    index = func_089CE124(game, object) - 1u;
                    break;
                }
                index = 0u;
            }
            if (index == word(game, object + 0x198u)) {
                return 0u;
            }
        }
        if (func_089CF084(game, object, index) != 0u && func_089CF978(game, object, index) == 0u) continue;
        ++taken;
        if (taken == steps) break;
    }
    if (index == word(game, object + 0x198u)) {
        return 0u;
    }
    func_089CE914(game, object, index);
    return 1u;
}

// Only in mode 1 (third argument): makes a bool object from 0x089CFC00(value, the holder object's virtual +0x3C) and
// stores it in the target holder (first argument). The fourth argument is the holder.
GT_FUNCTION(0x089D1118u, MListBox_getItemVisible, Word, (Game &game, u32 target, u32 a1, u32 mode, u32 holder)) {
    Frame frame(game, 0x30u);
    if (mode != 1u) {
        return 1u;
    }
    const u32 temporary = frame.at(0x0u), source = frame.at(0x4u);
    func_089CD62C(game, source, a1);
    const u32 value = word(game, source);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 flag = func_089CFC00(game, value, result);
    adhoc_new_bool_object(game, temporary, flag);
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    gt_core_holder_destroy(game, temporary);
    return gt_core_holder_destroy(game, source);
}

// Mode (third argument) 0: formats the current value with 0x089CC8DC into the destination holder (first argument).
// Mode 1: builds a string from the text (fourth argument) and hands it to 0x089D2EA8 with the current value.
GT_FUNCTION(0x089D2EC4u, func_089D2EC4, Word, (Game &game, u32 destination, u32 a1, u32 mode, u32 text)) {
    Frame frame(game, 0x20u);
    const u32 built = frame.at(0x0u), source = frame.at(0x4u), string = frame.at(0x8u);
    if (mode == 0u) {
        func_089CD62C(game, source, a1);
        const u32 value = word(game, source);
        if (value == 0u) gt_core_null_object_check(game);
        func_089CC8DC(game, built, value);
        if (destination != built) gt_core_holder_reset(game, destination, word(game, built));
        gt_core_holder_destroy(game, built);
        return gt_core_holder_destroy(game, source);
    }
    if (mode != 1u) return 1u;
    func_089CD62C(game, source, a1);
    func_08A76ABC(game, string, text);
    const u32 value = word(game, source);
    if (value == 0u) gt_core_null_object_check(game);
    func_089D2EA8(game, value, string);
    gt_core_holder_destroy(game, string);
    return gt_core_holder_destroy(game, source);
}

// Mode (third argument) 0: formats the current value with 0x089CC908 into the destination holder (first argument).
// Mode 1: builds a string from the text (fourth argument) and hands it to 0x089D2FB0 with the current value.
GT_FUNCTION(0x089D2FCCu, func_089D2FCC, Word, (Game &game, u32 destination, u32 a1, u32 mode, u32 text)) {
    Frame frame(game, 0x20u);
    const u32 built = frame.at(0x0u), source = frame.at(0x4u), string = frame.at(0x8u);
    if (mode == 0u) {
        func_089CD62C(game, source, a1);
        const u32 value = word(game, source);
        if (value == 0u) gt_core_null_object_check(game);
        func_089CC908(game, built, value);
        if (destination != built) gt_core_holder_reset(game, destination, word(game, built));
        gt_core_holder_destroy(game, built);
        return gt_core_holder_destroy(game, source);
    }
    if (mode != 1u) return 1u;
    func_089CD62C(game, source, a1);
    func_08A76ABC(game, string, text);
    const u32 value = word(game, source);
    if (value == 0u) gt_core_null_object_check(game);
    func_089D2FB0(game, value, string);
    gt_core_holder_destroy(game, string);
    return gt_core_holder_destroy(game, source);
}

// Sets up the object (first argument): sends it a formatted text through virtual +0x108, keeps a weak reference to the
// handle of 0x08965418 at +0x38 and registers its handlers.
GT_FUNCTION(0x089D64B8u, func_089D64B8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(0x4u);
    const u32 method = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, text, 0x08CA6E2Cu, frame.at(0x1u));
    call_pointer(game, method, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 references = signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (references <= 0) func_08B8542C(game, header);
    }
    const u32 handle = func_08965418(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    func_08B8A004(game, object, 0x08CF6F24u, 0x089D5E94u);
    func_08B8D51C(game, object, 0x08CA6E38u, 0x089D60F4u, 0u);
    func_08B878E8(game, object, 0x08CA6E44u, 0x089D6190u, 0x089D6190u);
    func_08B878E8(game, object, 0x08CA6E4Cu, 0x089D6284u, 0x089D6284u);
    return func_08B8D51C(game, object, 0x08CA6E54u, 0x089D6070u, 0u);
}

// Destructor of the object: sets its vtables, drops the reference of the string at +0x78 (unless it is the shared empty
// one) and runs the base destructor 0x08A101F8.
GT_FUNCTION(0x089D8CB0u, func_089D8CB0, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 data = word(game, object + 0x78u);
    put(game, object, 0x08CBCDE0u);
    const u32 header = data - 0xCu;
    put(game, object + 0x38u, 0x08CBCFCCu);
    if (header != 0x08D74FD0u) {
        const s32 references = signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (references <= 0) func_08B8542C(game, header);
    }
    return func_08A101F8(game, object);
}

// Value (+8) of the item at `index` (virtual +0x1D0). With the byte at +0x8C set the index counts from the end
// (virtual +0x1C8 is the count) and the answer is whether the value is zero.
GT_FUNCTION(0x089DA370u, func_089DA370, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 table = word(game, object);
    const u32 reversed = u8_at(game, object + 0x8Cu);
    const u32 getter = word(game, table + 0x1D0u);
    if (reversed != 0u) {
        const u32 count = call_pointer(game, word(game, table + 0x1C8u), {object, index}).v0;
        index = count - index - 1u;
    }
    const u32 item = call_address(game, getter, {object, index}).v0;
    const u32 value = word(game, item + 8u);
    if (u8_at(game, object + 0x8Cu) != 0u) {
        return value == 0u ? 1u : 0u;
    } else {
        return value;
    }
}

// Under the lock at 0x08CF5428, rebuilds the holder at +0x13C from the text at +0x134 when forced (second argument) or
// still empty, then sets the word at +0x1B8.
GT_FUNCTION(0x089DB454u, func_089DB454, Word, (Game &game, u32 object, u32 a1)) {
    const u32 force = a1 & 0xFFu;
    Frame frame(game, 0x30u);
    gt_libc_page_heap_heap_lock(game, 0x08CF5428u);
    if (force != 0u || word(game, object + 0x13Cu) == 0u) {
        const u32 text = word(game, object + 0x134u);
        const u32 length = word(game, text - 0xCu);
        const u32 target = object + 0x13Cu;
        if (length != 0u) {
            const u32 built = frame.at(0x4u);
            const u32 made = func_089BD4DC(game, object);
            const u32 flags = word(game, object + 0x140u);
            func_089A50A0(game, built, made, object + 0x134u, bit_field(flags, 2u, 1u), bit_field(flags, 1u, 1u), flags & 1u);
            if (target != built) gt_core_holder_reset(game, target, word(game, built));
            gt_core_holder_destroy(game, built);
        } else {
            const u32 empty = frame.at(0x0u);
            func_089E4C14(game, empty, 0x08CF6ED8u);
            if (target != empty) gt_core_holder_reset(game, target, word(game, empty));
            gt_core_holder_destroy(game, empty);
        }
    }
    put(game, object + 0x1B8u, 1u);
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08CF5428u));
}

} // namespace gt::game
