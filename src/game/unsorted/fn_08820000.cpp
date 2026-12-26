// Functions from 08820000 on, in address order.
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08820A54u, func_08820A54, Void, (Game &game, u32 a0)) {
    {
        Frame frame(game, 0x10u);
        {
            u32 value = a0;
            gt_libc_page_heap_heap_lock(game, 0x08CE2AE0u);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = word(game, 0x08CE2ADCu);
            if (old != 0u) gt_core_object_release_weak(game, old);
            put(game, 0x08CE2ADCu, value);
        }
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CE2AE0u);
}

GT_FUNCTION(0x08820B68u, func_08820B68, Word, (Game &game, u32 a0)) {
    {
        Frame frame(game, 0x10u);
        {
            u32 value = a0;
            gt_libc_page_heap_heap_lock(game, 0x08CE2AE0u);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = word(game, 0x08CE2AD8u);
            if (old != 0u) gt_core_object_release_weak(game, old);
            put(game, 0x08CE2AD8u, value);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08CE2AE0u));
}

// func_08820BD4(): func_08B0ABC0(func_08B0979C(), 0, 0); func_08820A54(0); then a tail jump to func_08820B68(0).
GT_FUNCTION(0x08820BD4u, adhoc_init_01CC98_clearEventCallback, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08B0979C(game);
    func_08B0ABC0(game, object, 0u, 0u);
    func_08820A54(game, 0u);
    frame.close();
    return func_08820B68(game, 0u);
}

// func_08820C98(this): func_08B86FB0(the object *this, 0x08C99394, 0x08820C0C) and then (tail call) (the object, 0x08C993A8,
// 0x08820BD4); func_08A5BB7C(message) when the object is null.
GT_FUNCTION(0x08820C98u, func_08820C98, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 object = word(game, self);
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)func_08B86FB0(game, object, 0x08C99394u, 0x08820C0Cu);
    }
    const u32 object = word(game, self);
    if (object == 0u) {
        Frame frame(game, 0x10u);
        (void)gt_core_null_object_check(game);
    }
    return func_08B86FB0(game, object, 0x08C993A8u, 0x08820BD4u);
}

// 0x088212F8 (a0 and a1 = two keys): build each key in its own stack slot (0x088547C4 then 0x08854678, released with
// 0x08A5B9EC), turn both into sortable values with 0x088A7608 and answer the signed "first before second".
GT_FUNCTION(0x088212F8u, func_088212F8, Word, (Game &game, u32 first_argument, u32 second_argument)) {
    Frame frame(game, 0x30u);
    const u32 first_slot = frame.at(4u);
    func_088547C4(game, first_slot, first_argument);
    u32 holder = word(game, first_slot);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 first = func_08854678(game, holder);
    gt_core_holder_destroy(game, first_slot);
    const u32 second_slot = frame.at(0u);
    func_088547C4(game, second_slot, second_argument);
    holder = word(game, second_slot);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 second = func_08854678(game, holder);
    gt_core_holder_destroy(game, second_slot);
    const u32 first_key = CarParameter_power_scratch(game, first);
    const u32 second_key = CarParameter_power_scratch(game, second);
    return static_cast<s32>(first_key) < static_cast<s32>(second_key) ? 1u : 0u;
}

GT_FUNCTION(0x088214CCu, adhoc_init_01D3BC_getGtbVersion, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 value = func_088A364C(game);
    adhoc_new_integer_object(game, temporary, value);
    if (self != temporary) gt_core_holder_reset(game, self, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

GT_FUNCTION(0x08821514u, adhoc_init_01D3BC_isDevelopVersion, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    adhoc_new_integer_object(game, slot, 0u);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x08821558 (a0 = a pointer to the object pointer, a1 = a value, a2 = a byte selector): a frame pair is filled
// with a tag (0x08CBE7B0 when a2, else 0x08CBE7E0) and a1, handed to the object's func_08A997D0, and retagged
// 0x08CBE7C8; a null object is reported through func_08A5BB7C(0x08C99660) and used. v0 = 0x08CBE7C8.
GT_FUNCTION(0x08821558u, func_08821558, Void, (Game &game, u32 self, u32 value, u32 a2)) {
    const u32 which = a2 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 object = word(game, self);
    if (object == 0u) gt_core_null_object_check(game);
    if (which != 0u) {
        put(game, frame.at(8u), 0x08CBE7B0u);
        put(game, frame.at(0xCu), value);
        func_08A997D0(game, object, frame.at(8u));
        put(game, frame.at(8u), 0x08CBE7C8u);
    } else {
        put(game, frame.at(0u), 0x08CBE7E0u);
        put(game, frame.at(4u), value);
        func_08A997D0(game, object, frame.at(0u));
        put(game, frame.at(0u), 0x08CBE7C8u);
    }
}

// 0x0882160C (a0 = an object, a1 = how many, a2 = a holder; nothing): with a positive count, builds a value at
// frame+4 (0x08A98674) and a string at frame+0 (0x08A983E8), then formats it (0x08821558) with the tag 0x08821ADC
// and a flag that is 1 for a count of exactly one and otherwise a virtual +0x3C predicate on the holder's object
// (asserted with 0x08C995EC), releasing both frame slots afterwards.
GT_FUNCTION(0x0882160Cu, adhoc_init_01D3BC_sortLabelList, Void, (Game &game, u32, u32 count, u32 holder)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 slot = frame.at(4u);
    func_08A98674(game, slot, holder);
    func_08A983E8(game, frame.at(0u), slot);
    u32 flag;
    if (count == 1u) {
        flag = 1u;
    } else {
        const u32 object = word(game, holder + 4u);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 vtable = word(game, object);
        flag = call_pointer(game, word(game, vtable + 0x3Cu), {object, slot, holder}).v0 != 0u ? 1u : 0u;
    }
    func_08821558(game, frame.at(0u), 0x08821ADCu, flag);
    gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, slot);
}

// func_08821C4C(count, args): builds a sorted table from a script list and hands it to a result. For each element of
// the list func_08A98674(args) the element's 64-bit key (slot 0x84 then 0x50) is printed into a 128-byte buffer
// (func_08930A9C) and parsed into half-words (func_08821A98); the table entry (0x18 bytes: the key and that half-word
// vector, copied twice by value through func_08B8A654 as the original does) is assigned in place (func_08B8AD88). The
// table is sorted (func_08B8BF44 with depth 2 x floor(log2 n), then func_08B8B33C), copied (func_08B8AF08) and given to
// func_08A983E8's result by func_08B8A8A8 with a flag: count 1, or args[1]->slot 0x3C. Each temporary vector is
// destroyed (func_08B8A644 / func_08B8A9E0) and freed (func_08A5BC54) where the original does it. Count <= 0 does nothing.
GT_FUNCTION(0x08821C4Cu, adhoc_init_01D3BC_sortCarCodeListByName, Void, (Game &game, u32, u32 count, u32 args)) {
    Frame frame(game, 0x140u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    put(game, at(0x100u), count);
    put(game, at(0x104u), args);
    if (signed_of(count) <= 0) return;
    const auto checked = [&](u32 object, u32 message) {
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    // a vector {begin, end, capacity} at `slot`: destroy its range, then free its storage (elements of 2 or 8 bytes)
    const auto drop = [&](u32 slot, u32 destroy, u32 tag, u32 shift) {
        call_address(game, destroy, {word(game, slot), word(game, slot + 4u), tag});
        const u32 begin = word(game, slot);
        if (begin != 0u)
            func_08A5BC54(game, begin);
    };
    // a copy of the vector at `from` into `to` (elements of `mask`-aligned size) through `copier`
    const auto copy_vector = [&](u32 to, u32 from_begin, u32 from_end, u32 mask,
                                 u32 copier, u32 tag) {
        const u32 bytes = (from_end - from_begin) & ~mask;
        put(game, to, 0u);
        put(game, to + 4u, 0u);
        put(game, to + 8u, 0u);
        const u32 block = func_08A5BC20(game, bytes, 4u);
        put(game, to + 8u, block + bytes);
        put(game, to, block);
        put(game, to + 4u, block);
        put(game, to + 4u, call_address(game, copier, {from_begin, from_end, block, tag}).v0);
    };
    const u32 list_ref = at(0x14u);
    func_08A98674(game, list_ref, args);
    const u32 list = checked(word(game, list_ref), 0x08C99660u);
    const u32 n = static_cast<u32>(signed_of(word(game, list + 0x18u) - word(game, list + 0x14u)) >> 2);
    const u32 table = at(0x30u);
    const u32 table_bytes = n * 24u;
    put(game, table, 0u);
    put(game, table + 4u, 0u);
    put(game, table + 8u, 0u);
    const u32 block = func_08A5BC20(game, table_bytes, 4u);
    put(game, table + 8u, block + table_bytes);
    put(game, at(0x48u), 0u);
    put(game, at(0x4Cu), 0u);
    put(game, table, block);
    put(game, table + 4u, block);
    put(game, at(0x50u), 0u);
    put(game, at(0x54u), 0u);
    put(game, at(0x58u), 0u);
    func_08B8AA60(game, block, n, at(0x48u));
    drop(at(0x50u), 0x08B8A644u, at(8u), 1u);
    put(game, table + 4u, n * 24u + word(game, table));
    const u32 text = at(0x78u);
    for (u32 i = 0u;; ++i) {
        const u32 begin = word(game, table);
        const u32 entries = static_cast<u32>(signed_of(word(game, table + 4u) - begin) >> 3) * 0xAAAAAAABu;
        if (!(i < entries)) break;
        const u32 source = checked(word(game, list_ref), 0x08C99660u);
        call_virtual(game, source, 0x84u, {at(0x10u), source, i});
        const u32 element = checked(word(game, at(0x10u)), 0x08C995ECu);
        const GuestResult both = call_virtual(game, element, 0x50u, {element});
        const u32 key_low = both.v0;
        const u32 key_high = both.v1;
        gt_core_holder_destroy(game, at(0x10u));
        put8(game, text, u8_at(game, 0x08C87F3Cu));
        gt_libc_memset(game, text + 1u, 0u, 0x7Fu);
        func_08930A9C(game, key_low, key_high, text, 0x80u);
        const u32 parsed = at(0x3Cu);
        put(game, parsed, 0u);
        put(game, parsed + 4u, 0u);
        put(game, parsed + 8u, 0u);
        func_08821A98(game, parsed, text);
        const u32 entry = i * 24u + word(game, table);
        copy_vector(at(0x24u), word(game, parsed), word(game, parsed + 4u), 1u, 0x08B8A654u, at(7u));
        put(game, at(0x60u), key_low);
        put(game, at(0x64u), key_high);
        copy_vector(at(0x68u), word(game, at(0x24u)), word(game, at(0x28u)), 1u, 0x08B8A654u, at(6u));
        put(game, entry + 4u, word(game, at(0x64u)));
        put(game, entry, word(game, at(0x60u)));
        func_08B8AD88(game, entry + 8u, at(0x68u));
        drop(at(0x68u), 0x08B8A644u, at(5u), 1u);
        drop(at(0x24u), 0x08B8A644u, at(4u), 1u);
        drop(parsed, 0x08B8A644u, at(3u), 1u);
    }
    const u32 first = word(game, table);
    const u32 last = word(game, table + 4u);
    if (last != first) {
        u32 entries = static_cast<u32>(signed_of(last - first) >> 3) * 0xAAAAAAABu;
        u32 depth = 0u;
        if (entries != 1u) {
            do {
                entries = static_cast<u32>(signed_of(entries) >> 1);
                ++depth;
            } while (entries != 1u);
            depth <<= 1;
        }
        func_08B8BF44(game, first, last, depth);
        func_08B8B33C(game, first, last);
    }
    u32 flag = 1u;
    if (word(game, at(0x100u)) != 1u) {
        const u32 option = checked(word(game, word(game, at(0x104u)) + 4u), 0x08C995ECu);
        flag = call_virtual(game, option, 0x3Cu, {option}).v0 != 0u ? 1u : 0u;
    }
    const u32 result = at(0xCu);
    func_08A983E8(game, result, list_ref);
    copy_vector(at(0x18u), word(game, table), word(game, table + 4u), 7u, 0x08B8AF08u, at(2u));
    func_08B8A8A8(game, result, at(0x18u), flag);
    drop(at(0x18u), 0x08B8A9E0u, at(1u), 3u);
    gt_core_holder_destroy(game, result);
    drop(table, 0x08B8A9E0u, at(0u), 3u);
    gt_core_holder_destroy(game, list_ref);
}

GT_FUNCTION(0x0882214Cu, func_0882214C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), word(game, 0x08CE2B1Cu));
    func_08A53224(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08822184u, func_08822184, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), word(game, 0x08CE2B18u));
    func_08A53224(game, self, frame.at(0u));
    return self;
}

// func_088221BC(this) -> this, after func_08A53224(this, &(the word at 0x08CE2B14)) with the word copied to a frame.
GT_FUNCTION(0x088221BCu, func_088221BC, Void, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x20u);
    kept_v1 = word(game, 0x08CE2B14u);
    put(game, frame.at(0u), kept_v1);
    func_08A53224(game, self, frame.at(0u));
}

GT_FUNCTION(0x088221F4u, func_088221F4, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = a0;
        put(game, slot, word(game, 0x08CE2B10u));
        func_08A53224(game, self, slot);
    }
}

} // namespace gt::game
