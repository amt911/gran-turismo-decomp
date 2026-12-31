// Functions that share the helpers of this file.
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void drop_string_reference(Game &game, Frame &frame, u32 data) {
    constexpr u32 kEmptyStreamText = &g_empty_string_sentinel;
    const u32 representation = data - 0xCu;
    if (representation == kEmptyStreamText) return;
    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) String_free_block(game, representation);
}

enum class StepKind { Callback, SameThird, ZeroThird, Third, SetS0, Record };

struct Step {
    u32 target;
    StepKind kind;
    u32 name;
    u32 callback;
    u32 extra;
};

u32 register_script_object(Game &game, u32 self, u32 frame_bytes, u32 text, const Step *steps, std::size_t count) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 name_method = 0u;
    Frame frame(game, frame_bytes);
    const u32 slot = frame.at(4u);
    answer = word(game, self);
    name_method = word(game, answer + 0x108u);
    String_from_text(game, slot, text, frame.at(1u));
    call_address(game, name_method, {self, slot});
    drop_string_reference(game, frame, word(game, slot));
    const u32 handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, self + 0x38u);
    result = previous;
    if (previous != 0u) result = gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    for (std::size_t i = 0; i < count; ++i) {
        const Step &step = steps[i];
        switch (step.kind) {
        case StepKind::Callback: result = call_address(game, step.target, {self, step.name, step.callback}).v0; break;
        case StepKind::SameThird: result = call_address(game, step.target, {self, step.name, step.callback, step.callback}).v0; break;
        case StepKind::ZeroThird: result = call_address(game, step.target, {self, step.name, step.callback, 0u}).v0; break;
        case StepKind::Third: result = call_address(game, step.target, {self, step.name, step.callback, step.extra}).v0; break;
        case StepKind::SetS0:
            result = call_address(game, step.target, {self, step.name, step.callback}).v0;
            break;
        case StepKind::Record: {
            const u32 first = word(game, step.callback);
            const u32 second = word(game, step.callback + 4u);
            const u32 record_slot = frame.at(step.extra);
            put(game, record_slot, first);
            put(game, record_slot + 4u, second);
            result = call_address(game, step.target, {self, step.name, record_slot, first, second}).v0;
            break;
        }
        }
    }
    return result;
}

// 0x08B78180: reads a line (up to a1 - 1 characters, newline included) into the buffer a0 from the chunk reader a2 (pointer at +0, bytes
// left at +4; 0x08B7B0CC refills when it is empty, 0x08B79998 finds the newline, 0x08B79A88 copies) and NUL-terminates it; returns the
// buffer, or 0 when nothing could be read (or the size is below 2).
void read_line(Game &game, u32 buffer, u32 size, u32 reader) {
    u32 answer = 0u;
    GT_FRAME(0x20u);
    u32 result = buffer;
    if (static_cast<s32>(size) < 2) {
        result = 0u;
    } else {
        u32 room = size - 1u;
        u32 cursor = buffer;
        for (;;) {
            u32 available = word(game, reader + 4u);
            if (available == 0u) {
                if (refill_read_buffer(game, reader) != 0u) {
                    if (result == cursor) result = 0u;
                    else put8(game, cursor, 0u);
                    break;
                }
                available = word(game, reader + 4u);
            }
            const u32 data = word(game, reader);
            if (room < available) available = room;
            const u32 found = find_byte_in_memory(game, data, 10u, available);
            if (found != 0u) {
                const u32 length = found + 1u - data;
                answer = word(game, reader + 4u) - length;
                put(game, reader, found + 1u);
                put(game, reader + 4u, answer);
                gt_libc_memcpy(game, cursor, data, length);
                put8(game, cursor + length, 0u);
                break;
            }
            const u32 remaining = word(game, reader + 4u);
            const u32 position = word(game, reader);
            const u32 target = cursor;
            cursor += available;
            put(game, reader, position + available);
            put(game, reader + 4u, remaining - available);
            gt_libc_memcpy(game, target, data, available);
            room -= available;
            if (room == 0u) {
                put8(game, cursor, 0u);
                break;
            }
        }
    }
}

// 0x089B7E40: for a count a2 >= 2 builds the object behind the handle slots (0x089AB370 from the holder a3, 0x08A98674 from its next element,
// null message 0x08CA59EC), allocates one byte per element of its list (the list at +0x14 .. +0x18, 4-byte items; 0x08B35DA0) and fills each
// with the truth value of the holder-object's virtual +0x3C (item i fetched through virtual +0x84, null message 0x08CA5908), then hands the
// object, the second slot and the byte block to 0x089B7CF8 (null message 0x08CA5920) and releases and frees everything.
void collect_flags(Game &game, u32 argument_value, u32 count, u32 holder) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 method_table = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) < 2) return;
    GT_LOCAL(u32, first_slot, 4u);
    GT_LOCAL(u32, second_slot, 8u);
    GT_LOCAL(u32, scratch_slot, 0xCu);
    mRenderContext_holder_from(game, &first_slot, holder);
    hArray_holder_from(game, &second_slot, holder + 4u);
    u32 object = second_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 items = static_cast<u32>(static_cast<s32>(word(game, object + 0x18u) - word(game, object + 0x14u)) >> 2);
    const u32 flags = static_cast<u32>(gt_libc_malloc(game, items));
    if (static_cast<s32>(items) > 0) {
        object = second_slot;
        u32 index = 0u;
        do {
            if (object == 0u) gt_core_null_object_check(game);
            method_table = word(game, object);
            answer = word(game, method_table + 0x84u);
            call_pointer(game, answer, {address_of(scratch_slot), object, index});
            object = scratch_slot;
            if (object == 0u) gt_core_null_object_check(game);
            method_table = word(game, object);
            answer_2 = word(game, method_table + 0x3Cu);
            const u32 truth = call_pointer(game, answer_2, {object}).v0 != 0u ? 1u : 0u;
            method_table = flags + index;
            put8(game, flags + index, static_cast<u8>(truth));
            ++index;
            gt_core_holder_destroy(game, &scratch_slot);
            object = second_slot;
        } while (items != index);
    }
    mOptionMenu_holder_from_2(game, address_of(local_0), argument_value);
    const u32 target = local_0;
    if (target == 0u) gt_core_null_object_check(game);
    select_index_from_node_walk(game, target, first_slot, flags, items);
    gt_core_holder_destroy(game, &local_0);
    gt_libc_free(game, flags);
    gt_core_holder_destroy(game, &second_slot);
    gt_core_holder_destroy(game, &first_slot);
}

// 0x08A1BA98: for a count a2 > 0 reads a property through two handle slots (a1 passed to 0x08A1B570; the object behind slot sp + 0x10 gives
// a record through virtual +0xDC and +0xD8, null message 0x08CAA110 / 0x08CAA104), builds two strings from it (0x08A1B3B8 / 0x08A85B1C) into
// the slots at sp + 4 and sp, copies them to the destination members at +0x14 / +0x14 + 4 of the object behind slot sp + 0xC (0x08A5BAD8
// unless they already are the slots), copies the slot sp + 0xC itself to a0 and releases all four slots (0x08A5B9EC).
void read_property_pair(Game &game, u32 out, u32 argument_value, u32 count, u32 holder) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 vtable = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A1B3B8_1, local_14, 0x14u);
    if (static_cast<s32>(count) <= 0) return;
    GT_LOCAL(u32, result_slot, 0xCu);
    GT_LOCAL(u32, object_slot, 0x10u);
    ArrayObject_make(game, &result_slot, 2u);
    hByteData_holder_from(game, &object_slot, holder);
    u32 object = object_slot;
    if (object == 0u) gt_core_null_object_check(game);
    vtable = word(game, object);
    answer = word(game, vtable + 0xDCu);
    const u32 first = call_pointer(game, answer, {object, 0u}).v0;
    object = object_slot;
    local_14.buffer = first;
    if (object == 0u) gt_core_null_object_check(game);
    vtable = word(game, object);
    answer_2 = word(game, vtable + 0xD8u);
    GT_LOCAL(u32, text_slot, 8u);
    const u32 second = call_pointer(game, answer_2, {object}).v0;
    local_14.f4 = second;
    local_14.f8.f0 = 0u;
    mVoucher_holder_from(game, &text_slot, argument_value);
    object = text_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 text = func_08A1B3CC(game, object);
    gt_core_holder_destroy(game, &text_slot);
    const u32 target = result_slot;
    const u32 member = word(game, target + 0x14u);
    GT_LOCAL(u32, string_slot, 4u);
    const u32 built = func_08A1B3B8(game, text, &local_14);
    adhoc_new_integer_object(game, address_of(string_slot), built);
    if (member != address_of(string_slot)) gt_core_holder_reset(game, member, string_slot);
    gt_core_holder_destroy(game, &string_slot);
    const u32 target_again = result_slot;
    const u32 second_member = word(game, target_again + 0x14u) + 4u;
    GT_LOCAL(u32, zero_slot, 0u);
    adhoc_new_integer_object(game, address_of(zero_slot), local_14.f8.f0);
    if (second_member != address_of(zero_slot)) gt_core_holder_reset(game, second_member, zero_slot);
    gt_core_holder_destroy(game, &zero_slot);
    if (out != address_of(result_slot)) gt_core_holder_reset(game, out, result_slot);
    gt_core_holder_destroy(game, &object_slot);
    gt_core_holder_destroy(game, &result_slot);
}

} // namespace

GT_FUNCTION(0x089B7E40u, MOptionMenu_setInsensitive, Void, (Game &game, u32, u32 argument_value, u32 count, Ptr<Object_089B7E40_3> holder)) {
    collect_flags(game, argument_value, count, holder);
}

GT_FUNCTION(0x08A1BA98u, MVoucher_indexLoadFile, Void, (Game &game, u32 out, u32 argument_value, u32 count, u32 holder)) {
    read_property_pair(game, out, argument_value, count, holder);
}

// 0x08A3DC54: registers a script object (builds its string 0x08CAD8CC, then ten `target(object, name, callback)` registrations: 0x08B8850C, 0x08B8A004 and eight 0x08B87108).
GT_FUNCTION(0x08A3DC54u, mGpb_register_members, Word, (Game &game, Ptr<Object_08A3DC54> self)) {
    constexpr Step steps[] = {
        {0x08B8850Cu, StepKind::Callback, &g_method_symbol, 0x08A3E6BCu, 0u},
        {0x08B8A004u, StepKind::Callback, table_member_registrations, 0x08A3E424u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CAD918, 0x08A3E424u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CAD920, 0x08A3DA14u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CAD928, 0x08A3E350u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CAD938, 0x08A3E250u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CAD93C, 0x08A3E02Cu, 0u},
        {0x08B87108u, StepKind::Callback, text_08CAD948, 0x08A3DE1Cu, 0u},
        {0x08B87108u, StepKind::Callback, text_08CAD954, 0x08A3D940u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CAD964, 0x08A3D8F0u, 0u},
    };
    return register_script_object(game, self, 0x30u, text_08CAD8CC, steps, std::size(steps));
}

// 0x08A7EF54: registers a script object (builds its string 0x08CB13D8, then twelve registrations: 0x08B8850C, 0x08B8A004, one 0x08B878E8 with the callback also as a3, nine 0x08B87108).
GT_FUNCTION(0x08A7EF54u, hModule_register_members, Word, (Game &game, Ptr<Object_08A3DC54> self)) {
    constexpr Step steps[] = {
        {0x08B8850Cu, StepKind::Callback, &g_method_symbol, 0x08A7FCD0u, 0u},
        {0x08B8A004u, StepKind::Callback, table_member_registrations, 0x08A7D140u, 0u},
        {0x08B878E8u, StepKind::SameThird, text_08CB13E0, 0x08A7F258u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CB13E8, 0x08A7F140u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CB13F0, 0x08A7CEC8u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CB1400, 0x08A7CD30u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CB140C, 0x08A7C6D4u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CB141C, 0x08A7CFE8u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CB142C, 0x08A7EB58u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CB1434, 0x08A7FBE8u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CB1444, 0x08A7E2B0u, 0u},
        {0x08B87108u, StepKind::Callback, text_08CB1454, 0x08A7D3CCu, 0u},
    };
    return register_script_object(game, self, 0x20u, text_08CB13D8, steps, std::size(steps));
}

GT_FUNCTION(0x08B78180u, read_line_for_script, Void, (Game &game, Ptr<u8> buffer, u32 size, Ptr<Object_08B6197C_1> reader)) {
    read_line(game, buffer, size, reader);
}

} // namespace gt::game
