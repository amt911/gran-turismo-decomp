// Structured rewrites of functions from 08B3A5E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Runs 0x08B3DF80(a0, a1, 1, 0), then continues in the hook at 0x08D694EC with (a0, a1, 0) if one is installed.
GT_FUNCTION(0x08B3A6ACu, build_object_1_0_with_hook, Void, (Game &game, u32 first, u32 second)) {
    u32 hook;
    {
        GT_FRAME(0x10u);
        func_08B3DF80(game);
        hook = g_build_object_1_hook;
          // the upper half of the hook's address
    }
    if (hook != 0u) call_address(game, hook, {first, second, 0u});
}

// Constructor: builds the base with 0x08B3E0AC(a0, a2, a3), then stores a1 at +0x2C and the vtable 0x08CDA960.
GT_FUNCTION(0x08B3DFD0u, Class_08CDA960_construct_2, Void, (Game &game, Ptr<Object_08B3DFD0> object, u32 value, u32 a2, u32 a3)) {
    GT_FRAME(0x10u);
    Class_08CDA980_construct(game, object, a2, a3);
    const u32 vtable = methods_08CDA960;
    object->f2C = value;
    object->method_table = vtable;
}

// Copies from from into the object's buffer (+4, size at +0xC), then keeps a2 and a3 at +0x18 and +0x1C.
GT_FUNCTION(0x08B3E670u, copy_into_buffer, Void, (Game &game, Ptr<Object_08B3E670> object, Ptr<u8> from, u32 field_18, u32 field_1C)) {
    GT_FRAME(0x10u);
    gt_libc_memcpy(game, object->f4, from, object->length);
    object->f18 = field_18;
    object->f1C = field_1C;
}

// Runs 0x08B3E714 on each of the 32 entries of 0x18 bytes starting at a0.
GT_FUNCTION(0x08B3EAE4u, clear_all_entries, Void, (Game &game, Ptr<Object_08B3E714> entry)) {
    GT_FRAME(0x10u);
    for (u32 index = 0u; index < 32u; ++index, ++entry) reset_command_request(game, entry);
}

// Copies a 0x16-byte record from a1 to a0: eight halves followed by six bytes.
GT_FUNCTION(0x08B3F7CCu, copy_record_4, Word, (Game &game, Ptr<Object_08B3F7CC> target, Ptr<Object_08B3F7CC> source)) {
    const u32 tail = unaligned_word(game, source + 0x10u);
    const u32 field_0 = source->f0;
    const u32 field_2 = source->key;
    const u32 field_4 = u16_at(game, source + 4u);
    put_unaligned(game, target + 0x10u, tail);
    const u32 byte_14 = u8_at(game, source + 0x14u);
    const u32 field_6 = u16_at(game, source + 6u);
    const u32 field_C = u16_at(game, source + 0xCu);
    put8(game, target + 0x14u, byte_14);
    const u32 field_E = u16_at(game, source + 0xEu);
    const u32 field_8 = u16_at(game, source + 8u);
    const u32 byte_15 = u8_at(game, source + 0x15u);
    const u32 field_A = u16_at(game, source + 0xAu);
    target->f0 = field_0;
    put8(game, target + 0x15u, byte_15);
    target->key = field_2;
    put16(game, target + 4u, field_4);
    put16(game, target + 6u, field_6);
    put16(game, target + 8u, field_8);
    put16(game, target + 0xAu, field_A);
    put16(game, target + 0xCu, field_C);
    put16(game, target + 0xEu, field_E);
    return byte_15;
}

// When the object's method +0x94 answers -1, returns its byte +0xBA; otherwise whether methods +0x94 and +0x90 agree.
GT_FUNCTION(0x08B40238u, check_object_method_agreement, Word, (Game &game, Ptr<Object_08B08450> object)) {
    GT_FRAME(0x10u);
    if (call_virtual(game, object, 0x94u, {object}).v0 == 0xFFFFFFFFu) {
        return object->flags[4u];
    }
    const u32 current = call_virtual(game, object, 0x94u, {object}).v0;
    const u32 other = call_virtual(game, object, 0x90u, {object}).v0;
    return current == other ? 1u : 0u;
}

// Adds an entry to the list at a0 + 0x8DC: a1 record to copy, a2 word, flag_word flag byte, t0 id (-1: take one from the list;
// 0: id 0, only with the flag set). Returns the id, or -1 when nothing was added.
GT_FUNCTION(0x08B402E4u, add_list_entry, Word, (Game &game, Ptr<Object_08B08450> object, Ptr<Object_08B3F7CC> source, u32 field_8, u32 flag_word, u32 requested)) {
    GuestResult both{};
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x30u);
    const Ptr<Object_08B3EBF4> list = address_of(object->slot_map);
    u32 id = 0u;
    u32 stamp_low = 0u;
    u32 stamp_high = 0u;
    if (requested == 0xFFFFFFFFu) {
        const u32 free_id = get_next_free_id(game, list);
        if (signed_of(free_id) < 0) {
            return 0xFFFFFFFFu;
        }
        id = free_id & 0xFFFFu;
    } else if (requested != 0u) {
        if (signed_of(requested) < 0) {
            return 0xFFFFFFFFu;
        }
        id = requested & 0xFFFFu;
    } else {
        if (flag == 0u) {
            return 0xFFFFFFFFu;
        }
        const Ptr<Object_08B46270> clock = object->owner;
        stamp_low = (both = call_virtual(game, clock, 0x3Cu, {clock})).v0;
        stamp_high = both.v1;
    }
    const Ptr<Object_08B3E788> entry = allocate_aligned_block_3(game, address_of(object->allocator), 0x50u, 0x10u);
    if (entry != 0u) reset_both_records(game, entry);
    entry->id = id;
    entry->f8 = field_8;
    entry->f4 = flag;
    copy_record_4(game, address_of(entry->record), source);
    const GuestResult both_2 = call_virtual(game, object, 0x8Cu, {object, 0u});
    const u32 time_low = both_2.v0;
    put(game, entry + 0x30u, time_low);
    entry->f34 = both_2.v1;
    entry->stamp_low = stamp_low;
    entry->stamp_high = stamp_high;
    insert_item(game, list, address_of(entry->id));
    return entry->id;
}

// Under the lock at a0 + 0x12C: takes what 0x08B3F2B8 finds in the list at a0 + 0x8DC and, if anything, passes it to
// 0x08B3E7FC(a1, found). Returns 1 then, else 0.
GT_FUNCTION(0x08B4043Cu, copy_first_flagged_record, Word, (Game &game, Ptr<Object_08B08450> object, Ptr<Object_08B3E788> record)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(object->mutex);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B3F2B8_result> found = find_first_flagged_element(game, address_of(object->slot_map));
    u32 taken = 0u;
    if (found != 0u) {
        taken = 1u;
        copy_record_fields(game, record, pointer_cast<Object_08B3E7FC_1>(found));
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return taken;
}

// Under the lock at a0 + 0x12C: if method +0xBC says so runs method +0x48; if method +0xA4 says so runs method +0x4C of
// the object at +0xB0. Clears the byte at +0xB7.
GT_FUNCTION(0x08B40718u, Class_08CDA9A0_run_locked_object_callbacks, Word, (Game &game, Ptr<Object_08B08450> object)) {
    const Ptr<Object_08ACD7F4_1> lock = address_of(object->mutex);
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (call_virtual(game, object, 0xBCu, {object}).v0 != 0u) call_virtual(game, object, 0x48u, {object});
        if (call_virtual(game, object, 0xA4u, {object}).v0 != 0u) {
            const Ptr<Object_08B46270> child = object->owner;
            if (child != 0u) {
                call_virtual(game, child, 0x4Cu, {child});
            }
        }
        object->flags[1u] = 0u;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// If object a0 is active (method +0xA4) and not busy (method +0xA0) and 0x08B4043C yields a record, marks the result at a3
// (byte 1, word +4 = a1) and hands the record to 0x08B40950 with a2, a3, t0 and the byte t1. Returns its answer, else 0.
GT_FUNCTION(0x08B40A74u, send_tagged_to_flagged_record, Void, (Game &game, Ptr<Object_08B08450> object, u32 tag, u32 second, Ptr<Object_08B40A74_3> result, u32 third, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08B3E788, record, 0u);
    if (call_virtual(game, object, 0xA4u, {object}).v0 != 0u && call_virtual(game, object, 0xA0u, {object}).v0 == 0u) {
        reset_both_records(game, &record);
        if (copy_first_flagged_record(game, object, &record) != 0u) {
            result->f0 = 1u;
            result->tag = tag;
            send_to_entry(game, object, pointer_cast<Object_08B40950_1>(&record), second, result, third, flag);
            return;
        }
    }
}

} // namespace gt::game
