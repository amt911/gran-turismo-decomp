// Functions that share the helpers of this file.
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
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

// Formats `count` and `argument` through 0x0883B820 and the format string `format` (0x08B3767C: buffer, 0x100 bytes) into a string slot,
// builds the result slot from it (0x08A6D2D4), copies it to *a0 when that is another slot (0x08A5BAD8) and releases both strings. Returns
// (v0) the count when it is not positive.
void format_into_string(Game &game, u32 out, u32 count, u32 argument_value, u32 format) {
    Frame frame(game, 0x130u);
    const u32 text_slot = frame.at(4u);
    const u32 result_slot = frame.at(8u);
    const u32 buffer = frame.at(0xCu);
    if (static_cast<s32>(count) <= 0) return;
    const u32 value = get_maker_for_slot(game, count, argument_value);
    gt_libc_snprintf(game, buffer, 0x100u, format, value);
    String_from_text(game, text_slot, buffer, frame.at(1u));
    StringObject_make(game, result_slot, text_slot);
    if (out != result_slot) gt_core_holder_reset(game, out, word(game, result_slot));
    gt_core_holder_destroy(game, result_slot);
    drop_string_reference(game, frame, word(game, text_slot));
}

// Copies a record (a0 = destination, a1 = source): the byte at +8, three 0x180-byte elements from +0x38 (0x08932450 each), eight words
// from +0xC and four halfwords from +0x4B8. All source fields are read before the destination ones are written. Returns (v0) the
// halfword at +0x4BE.
u32 copy_record(Game &game, u32 destination, u32 source) {
    GT_FRAME(0x20u);
    const u32 flag = u8_at(game, source + 8u);
    put8(game, destination + 8u, static_cast<u8>(flag));
    for (u32 element = 0u; element != 3u; ++element) {
        copy_record_bytes(game, destination + 0x38u + element * 0x180u, source + 0x38u + element * 0x180u);
    }
    u32 words[8];
    for (u32 i = 0u; i != 8u; ++i) words[i] = word(game, source + 0xCu + i * 4u);
    const u32 last = u16_at(game, source + 0x4BEu);
    const u32 first = u16_at(game, source + 0x4B8u);
    const u32 second = u16_at(game, source + 0x4BAu);
    const u32 third = u16_at(game, source + 0x4BCu);
    put16(game, destination + 0x4BEu, static_cast<u16>(last));
    for (u32 i = 0u; i != 8u; ++i) put(game, destination + 0xCu + i * 4u, words[i]);
    put16(game, destination + 0x4B8u, static_cast<u16>(first));
    put16(game, destination + 0x4BAu, static_cast<u16>(second));
    put16(game, destination + 0x4BCu, static_cast<u16>(third));
    return last;
}

// Copies a record (a0 = destination, a1 = source): the byte at +8, three 0x180-byte elements from +0x38 (0x08932450 each), eight words
// from +0xC and four halfwords from +0x4B8. All source fields are read before the destination ones are written. Returns (v0) the
// halfword at +0x4BE.
void copy_record_void(Game &game, u32 destination, u32 source) {
    GT_FRAME(0x20u);
    const u32 flag = u8_at(game, source + 8u);
    put8(game, destination + 8u, static_cast<u8>(flag));
    for (u32 element = 0u; element != 3u; ++element) {
        copy_record_bytes(game, destination + 0x38u + element * 0x180u, source + 0x38u + element * 0x180u);
    }
    u32 words[8];
    for (u32 i = 0u; i != 8u; ++i) words[i] = word(game, source + 0xCu + i * 4u);
    const u32 last = u16_at(game, source + 0x4BEu);
    const u32 first = u16_at(game, source + 0x4B8u);
    const u32 second = u16_at(game, source + 0x4BAu);
    const u32 third = u16_at(game, source + 0x4BCu);
    put16(game, destination + 0x4BEu, static_cast<u16>(last));
    for (u32 i = 0u; i != 8u; ++i) put(game, destination + 0xCu + i * 4u, words[i]);
    put16(game, destination + 0x4B8u, static_cast<u16>(first));
    put16(game, destination + 0x4BAu, static_cast<u16>(second));
    put16(game, destination + 0x4BCu, static_cast<u16>(third));
}

// Constructor (a0 = the object, allocate_block & 0xFF = whether a block is allocated): base constructor 0x088EE6C0, vtable 0x08CC38B8, a table of
// -1 / 0 fields from +0x558, a handle from 0x08B0979C (a 4-byte block from 0x08B0A458 into +0x538 when asked; 0x08B0980C into +0xA8)
// and four (-1, 0) pairs at +0x598 / +0x5A8. Returns (v0) 4.
void construct_slot_object(Game &game, u32 object, u32 allocate_block) {
    const bool allocate = (allocate_block & 0xFFu) != 0u;
    GT_FRAME(0x10u);
    Class_08CC3970_construct(game, object);
    put(game, object, methods_08CC38B8);
    put(game, object + 0x58Cu, 0xFFFFFFFFu);
    put(game, object + 0x594u, 0x64u);
    put(game, object + 0x558u, 0xFFFFFFFFu);
    put(game, object + 0x55Cu, 0xFFFFFFFFu);
    for (u32 offset = 0x560u; offset <= 0x574u; offset += 4u) put(game, object + offset, 0u);
    for (u32 offset = 0x578u; offset <= 0x584u; offset += 4u) put(game, object + offset, 0xFFFFFFFFu);
    put8(game, object + 0x588u, 0u);
    put(game, object + 0x590u, 0u);
    put8(game, object + 0x5B8u, 0u);
    put8(game, object + 0x5B9u, 0u);
    const u32 handle = func_08B0979C(game);
    if (allocate) put(game, object + 0x538u, get_object_for_kind(game, handle, 4u));
    put(game, object + 0xA8u, func_08B0980C(game, handle));
    for (u32 i = 0u; i != 4u; ++i) {
        put(game, object + 0x598u + i * 4u, 0xFFFFFFFFu);
        put(game, object + 0x5A8u + i * 4u, 0u);
    }
}

// For a1 == 2 (v0 = 2 otherwise): asks the holder's member (virtual +0xC, null message 0x08CB2F34) for a string into the slot at sp + 8,
// builds the slot at sp + 4 from it and the holder's next element with `build`, copies it to *a0 when that is another slot (0x08A5BAD8)
// and releases both slots (0x08A5B9EC, then the string reference).
void bind_member_pair(Game &game, u32 out, u32 kind, u32 holder, u32 build) {
    u32 answer = 0u;
    u32 member_methods = 0u;
    Frame frame(game, 0x30u);
    const u32 build_slot = frame.at(4u);
    const u32 string_slot = frame.at(8u);
    if (kind != 2u) return;
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    member_methods = word(game, member);
    answer = word(game, member_methods + 0xCu);
    call_pointer(game, answer, {string_slot, member});
    call_address(game, build, {build_slot, string_slot, holder + 4u});
    if (out != build_slot) gt_core_holder_reset(game, out, word(game, build_slot));
    gt_core_holder_destroy(game, build_slot);
    drop_string_reference(game, frame, word(game, string_slot));
}

// For a count a2 >= 2 (signed; a1 is kept for the build): asks the two holder members (virtual +0x3C, null message 0x08C9CB80) for a value
// each, builds the object into the slot at sp (0x08847008 from a1, null message 0x08C9CBBC), takes its handle (0x08846E50), releases
// the slot (0x08A5B9EC) and calls `apply` with the handle and both values.
void apply_two_member_values(Game &game, u32 argument_value, u32 count, u32 holder, u32 apply) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, slot, 0u);
    if (static_cast<s32>(count) < 2) return;
    const u32 first = word(game, holder);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_value = call_virtual(game, first, 0x3Cu, {first, argument_value, 0u}).v0;
    const u32 second = word(game, holder + 4u);
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_value = call_virtual(game, second, 0x3Cu, {second}).v0;
    mRaceParameter_holder_from(game, &slot, argument_value);
    const u32 object = slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 handle = func_08846E50(game, object);
    gt_core_holder_destroy(game, &slot);
    call_address(game, apply, {handle, first_value, second_value});
}

// A property with a check (a1 passed to the filler, a2 the mode, a3 a holder): mode 0 fills the handle slot (0x08A93C88) and hands the
// object to 0x08A93DD4; mode 1 asks the holder's member (virtual +0xD4, null message 0x08CB208C) and, when that is non-zero, fills the
// slot again from a1 and hands the object and the holder to 0x08A93CC8; any other mode returns 1.
u32 checked_property(Game &game, u32 argument_value, u32 mode, u32 holder) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 member_methods = 0u;
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, slot, 4u);
        hByteStream_holder_from_2(game, address_of(slot), argument_value);
        const u32 object = slot;
        if (object == 0u) gt_core_null_object_check(game);
        open_empty_buffer(game, object);
        return gt_core_holder_destroy(game, &slot);
    }
    if (mode != 1u) return 1u;
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    member_methods = word(game, member);
    answer = word(game, member_methods + 0xD4u);
    if ((result = call_pointer(game, answer, {member}).v0) == 0u) return result;
    GT_LOCAL(u32, slot, 0u);
    hByteStream_holder_from_2(game, address_of(slot), argument_value);
    const u32 object = slot;
    if (object == 0u) gt_core_null_object_check(game);
    attach_source(game, object, holder);
    return gt_core_holder_destroy(game, &slot);
}

// For a count a2 > 0 (signed): builds an object into the slot at sp + 4 (0x088297A8, null message 0x08C9A2F8), asks it for a value
// (0x088294D0), releases the slot, converts the value (0x0885E710), asks the holder's member (virtual +0xC, null message 0x08C9A2B4) for a
// string into the slot at sp + 8, hands the converted value and the string to `apply` and drops the string reference.
void apply_member_text(Game &game, u32 source, u32 count, u32 holder, u32 apply) {
    u32 answer = 0u;
    u32 member_methods = 0u;
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(4u);
    const u32 text_slot = frame.at(8u);
    if (static_cast<s32>(count) <= 0) return;
    mOrganizer_holder_from(game, slot, source);
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = func_088294D0(game, object);
    gt_core_holder_destroy(game, slot);
    const u32 converted = func_0885E710(game, value);
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    member_methods = word(game, member);
    answer = word(game, member_methods + 0xCu);
    call_pointer(game, answer, {text_slot, member});
    call_address(game, apply, {converted, word(game, text_slot)});
    drop_string_reference(game, frame, word(game, text_slot));
}

// Copy-constructs `count` 0x14-byte elements at a0 (a2 = the source element, kept for every one): for a non-null element 0x08B9432C copies
// the head, the vector at +4 / +8 / +0xC (begin / end / capacity end) is rebuilt as a copy of the source's (sixteen-byte items: 0x08B35DA0
// for the storage, 0x08BBEC68 for the items; it returns the new end) and the word at +0x10 is copied.
void construct_vector_array(Game &game, u32 first, u32 count, u32 source) {
    u32 answer = 0u;
    GT_FRAME(0x30u);
    if (count == 0u) return;
    u32 element = first;
    u32 done = 0u;
    do {
        ++done;
        if (element != 0u) {
            copy_construct_string(game, element, source);
            const u32 begin = word(game, source + 4u);
            const u32 end = word(game, source + 8u);
            const u32 items = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
            put(game, element + 8u, 0u);
            put(game, element + 4u, 0u);
            put(game, element + 0xCu, 0u);
            u32 bytes = 0u;
            u32 block = 0u;
            if (items != 0u) {
                bytes = items << 4;
                block = static_cast<u32>(gt_libc_malloc(game, bytes));
            }
            put(game, element + 8u, block);
            put(game, element + 4u, block);
            put(game, element + 0xCu, block + bytes);
            const u32 copied_end = copy_construct_records_to(game, begin, end, block);
            put(game, element + 8u, copied_end);
            answer = word(game, source + 0x10u);
            put(game, element + 0x10u, answer);
        }
        element += 0x14u;
    } while (done != count);
}

} // namespace

GT_FUNCTION(0x0882D580u, MOrganizer_setWorldCameraMotion, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_member_text(game, source, count, holder, 0x08917960u);
}

GT_FUNCTION(0x0882D66Cu, MOrganizer_setCarCameraMotion, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    apply_member_text(game, source, count, holder, 0x08917958u);
}

GT_FUNCTION(0x0883DCD8u, MSpecDB_getMakerCode, Void, (Game &game, u32 out, u32 count, u32 argument_value)) {
    format_into_string(game, out, count, argument_value, text_08C9C490);
}

GT_FUNCTION(0x0883DDB8u, MSpecDB_getMakerLabel, Void, (Game &game, u32 out, u32 count, u32 argument_value)) {
    format_into_string(game, out, count, argument_value, text_08C9C478);
}

GT_FUNCTION(0x088475D8u, MRaceParameter_setPenaltyParameter, Void, (Game &game, u32, u32 argument_value, u32 count, u32 holder)) {
    apply_two_member_values(game, argument_value, count, holder, 0x088D4FD8u);
}

GT_FUNCTION(0x088476BCu, MRaceParameter_setPenaltyTime, Void, (Game &game, u32, u32 argument_value, u32 count, u32 holder)) {
    apply_two_member_values(game, argument_value, count, holder, 0x088D4FE4u);
}

GT_FUNCTION(0x088A5580u, copy_record_returning_word, Word, (Game &game, Ptr<Object_088A5450> destination, Ptr<Object_088A5450> source)) {
    return copy_record(game, destination, source);
}

GT_FUNCTION(0x088A5660u, copy_record_void_2, Void, (Game &game, Ptr<Object_088A5450> destination, Ptr<Object_088A5450> source)) {
    copy_record_void(game, destination, source);
}

GT_FUNCTION(0x088EAFA8u, initialize_slot_object_base, Void, (Game &game, Ptr<Object_088EAA34> object, u32 allocate_block)) {
    construct_slot_object(game, object, allocate_block);
}

GT_FUNCTION(0x088EB088u, func_088EB088, Void, (Game &game, Ptr<Object_088EB088> object, u32 allocate_block)) {
    construct_slot_object(game, object, allocate_block);
}

GT_FUNCTION(0x08A93E5Cu, adhoc_init_290338_open, Word, (Game &game, u32, u32 argument_value, u32 mode, u32 holder)) {
    return checked_property(game, argument_value, mode, holder);
}

GT_FUNCTION(0x08A93F44u, get_checked_property, Word, (Game &game, u32, u32 argument_value, u32 mode, u32 holder)) {
    return checked_property(game, argument_value, mode, holder);
}

GT_FUNCTION(0x08AA8088u, adhoc_init_2A2D68_Pack, Void, (Game &game, u32 out, u32 kind, u32 holder)) {
    bind_member_pair(game, out, kind, holder, 0x08AA7464u);
}

GT_FUNCTION(0x08AA8D20u, adhoc_init_2A2D68_Unpack, Void, (Game &game, u32 out, u32 kind, u32 holder)) {
    bind_member_pair(game, out, kind, holder, 0x08AA8168u);
}

GT_FUNCTION(0x08BBF554u, construct_vector_copies, Void, (Game &game, Ptr<Object_088B0AA0> first, u32 count, Ptr<Object_08BBF554_2> source)) {
    construct_vector_array(game, first, count, source);
}

} // namespace gt::game
