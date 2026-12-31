// Functions from 088D4000 on, in address order.
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088D4014u, compute_spaced_track_pose, Void, (Game &game, Ptr<Object_088D4014> output, Ptr<Object_088D2A74> object, s32 step)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_088D2F9C, record, 0u);

    clear_contact_record(game, &record);
    const u32 part = func_088DB5C4(game, object->header);
    const u32 count = func_088D9F80(game, object->header);
    if (part == 0u) {
        set_start_grid_pose(game, pointer_cast<Object_088D2F9C>(output), object, static_cast<u32>(step), 0xFFFFFFFFu);
        return;
    }
    // v0 stays the count's value for the clamp below (a non-positive count answers 1).
    float divisor = static_cast<float>(static_cast<s32>(count));
    u32 limit = count;
    if (static_cast<s32>(count) <= 0) {
        limit = 1u;
        divisor = 1.0f;
    }
    const s32 clamped = (step < static_cast<s32>(limit)) ? step : static_cast<s32>(limit) - 1;
    const float base = get_first_header_float(game, part);
    step = clamped;
    const float distance = hot::psp_mul(base / divisor, static_cast<float>(step));
    record.distance = distance;
    const Ptr<Object_088C9544_1> holder = pointer_cast<Object_088C9544_1>(object->header->race_session.channel.tail);
    compute_view_from_track(game, holder, &record, pointer_cast<Vector3>(&record.fC.x), 6u, distance, 0.0f);

    const u32 w0 = record.x;
    const u32 w1 = record.y;
    const u32 w2 = record.z;
    const u32 w3 = bits(record.fC.x);
    const u32 w4 = bits(record.fC.y);
    const u32 w5 = bits(record.fC.z);
    const u32 w6 = bits(record.distance);
    const u32 w7 = record.f1C;
    output->f0 = w0;
    output->f4 = w1;
    output->f8 = w2;
    output->fC = w3;
    output->f14 = w5;
    output->f10 = w4;
    output->f20 = 1u;
    output->f18 = w6;
    output->f1C = w7;
    record.f20 = 1u;
}

// get_start_pose_by_kind(out, obj, a2, a3 = kind): a default value d = sp + 0xFC and the 0x24-byte record sp + 0xD8 are made (clear_contact_record(out, obj, a2, a3), clear_contact_record(d, obj, a2, a3), r = set_start_grid_pose(sp + 0xD8, obj, a2, RaceParameter_rolling_player_grid(obj[0] + 4)), copy_contact_record(d, r) copies it into d). With t = the word 0x08CDD244 + 24 * kind and
// m = (kind == 7 ? 0 : a2): t = 0: construct_floor_snapped_pose(sp + 0xB4, obj, 0, m); 1: construct_floor_snapped_pose(sp + 0x90, obj, 1, m); 2 and 3: set_pose_from_table_entry(sp + 0x6C or sp + 0x48, obj, a2 (m), kind); 4: set_pose_from_current_entry(sp + 0x24, obj); 5: compute_spaced_track_pose(sp, obj, m); the built record is copied into out by copy_contact_record(out, record). If the byte out[0x20] is still 0, d is copied into out. v0 = out.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x088D414Cu, get_start_pose_by_kind, Void, (Game &game, Ptr<Object_088D2FC8> out, Ptr<Object_088D2A74> obj, u32 arg2, u32 kind)) {
    GT_FRAME(0x140u);
    GT_LOCAL(Object_088D2FC8, standard, 0xFCu);
    clear_contact_record(game, pointer_cast<Object_088D2F9C>(out));
    clear_contact_record(game, pointer_cast<Object_088D2F9C>(&standard));
    const u32 timing = RaceParameter_rolling_player_grid(game, obj->header + 4u);
    GT_LOCAL(Object_088D2F9C, built, 0xD8u);
    set_start_grid_pose(game, &built, obj, arg2, timing);
    copy_contact_record(game, &standard, pointer_cast<Object_088D2FC8>(&built));
    const u32 type = word(game, data_event_table + 24u * kind);
    const u32 m = kind == 7u ? 0u : arg2;
    Ptr<Object_088D2FC8> record = 0u;
    bool built_any = true;
    switch (type < 6u ? type : 6u) {
    case 0:
        record = frame.at(0xB4u);
        construct_floor_snapped_pose(game, record, obj, 0u, m);
        break;
    case 1:
        record = frame.at(0x90u);
        construct_floor_snapped_pose(game, record, obj, 1u, m);
        break;
    case 2:
        record = frame.at(0x6Cu);
        set_pose_from_table_entry(game, pointer_cast<Object_088D2F9C>(record), obj, m, kind);
        break;
    case 3:
        record = frame.at(0x48u);
        set_pose_from_table_entry(game, pointer_cast<Object_088D2F9C>(record), obj, m, kind);
        break;
    case 4:
        record = frame.at(0x24u);
        set_pose_from_current_entry(game, pointer_cast<Object_088D2F9C>(record), obj);
        break;
    case 5:
        record = frame.at(0u);
        compute_spaced_track_pose(game, pointer_cast<Object_088D4014>(record), obj, m);
        break;
    default:
        built_any = false;
        break;
    }
    if (built_any) (void)copy_contact_record(game, out, record);
    if (out->pose_kind == 0u) (void)copy_contact_record(game, out, &standard);
}

// 0x088D4310 (a0 = array base): for a non-null base, calls 0x08B09290 on the three 0x28-byte elements at base+0x50,
// base+0x28 and base+0x00 in that order. v0 is unchanged for a null base.
GT_FUNCTION(0x088D4310u, call_handler_on_three_elements, Void, (Game &game, u32 base)) {
    GT_FRAME(0x10u);
    if (base != 0u) {
        u32 element = base + 0x50u;
        for (u32 remaining = 3u; remaining > 0u; --remaining) {
            func_08B09290(game);
            element -= 0x28u;
        }
    }
}

GT_FUNCTION(0x088D435Cu, destroy_element_array, Void, (Game &game, u32 base)) {
    GT_FRAME(0x10u);
    if (base != 0u)
        for (u32 index = 3u; index != 0u; --index) func_08B09290(game);
}

GT_FUNCTION(0x088D43A8u, clear_record_storage, Void, (Game &game, Ptr<Object_088D43A8> self)) {
    GT_FRAME(0x10u);
    gt_libc_memset(game, pointer_cast<u8>(self), 0u, 0x78u);
    self->f7A = 0xFFu;
    self->f78 = 0u;
    self->f79 = 0u;
}

// reset_records_and_fields(this): func_08B09F98 on the three 40-byte entries from this, then reset_record_and_fields(this) (tail call).
GT_FUNCTION(0x088D441Cu, reset_records_and_fields, Void, (Game &game, Ptr<Object_088D43A8> self)) {
    {
        GT_FRAME(0x10u);
        for (u32 k = 0u; k < 3u; ++k) (void)func_08B09F98(game, address_of(self->records[k]));
    }
    reset_record_and_fields(game, self);
}

// Calls 0x08B09F98 three times with this, this + 0x28 and this + 0x50; then tail call 0x088D43E4 with this.
GT_FUNCTION(0x088D446Cu, reset_records_and_fields_alt, Word, (Game &game, Ptr<Object_088D43A8> self)) {
    GT_FRAME(0x10u);
    u32 node = self;
    for (u32 n = 0u; n < 3u; ++n) {
        func_08B09F98(game, node);
        node += 0x28u;
    }
    frame.close();
    return reset_record_and_fields(game, self);
}

GT_FUNCTION(0x088D44BCu, copy_record_block, Word, (Game &game, u32 destination, Ptr<Object_08844478_1> source_records)) {
    Ptr<Object_08844478_1> source = source_records;
    for (; source != source_records + 0x80u; ++source, destination += 0x10u) {
        const u32 first = source->f0;
        const u32 second = source->f4;
        const u32 third = source->f8;
        const u32 fourth = source->fC;
        put(game, destination, first);
        put(game, destination + 4u, second);
        put(game, destination + 8u, third);
        put(game, destination + 0xCu, fourth);
    }
    const u32 tail_high = source->f4;
    const u32 tail_low = source->f0;
    put(game, destination + 4u, tail_high);
    put(game, destination, tail_low);
    return tail_high;
}

// 0x088D4570 (a0 = array of 0x28-byte items, a1 = argument): three calls to 0x08B09F98 on items 0, 1, 2; then 0x088D43E4(a0),
// then a tail call 0x088D44BC(a0, a1). The loop decrement sits in the call's delay slot.
GT_FUNCTION(0x088D4570u, reset_and_copy_record_block_alt, Word, (Game &game, Ptr<Object_088D43A8> self, Ptr<Object_08844478_1> argument_value)) {
    {
        GT_FRAME(0x20u);
        u32 remaining = 3u;
        u32 item = self;
        do {
            remaining -= 1u;
            func_08B09F98(game, item);
            item += 0x28u;
        } while (remaining != 0u);
        reset_record_and_fields(game, self);
    }
    return copy_record_block(game, self, argument_value);
}

// 0x088D464C (a0 = this, a1 and a2 = two parameters): one stack record is built by 0x08B09F98 and fed the two parameters
// through 0x08B09660 and 0x08B096A4, handed to 0x088D45D8(this, record) and released by 0x08B09290(record).
// v0 = the release's result.
GT_FUNCTION(0x088D464Cu, add_candidate_from_string, Void, (Game &game, Ptr<Object_088D45D8> self, Ptr<u8> first, u32 second)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088D45D8_1, local_0, 0u);
    func_08B09F98(game, pointer_cast<Object_088D4768_1>(&local_0));
    copy_string_to_16_bytes(game, pointer_cast<u8>(&local_0), first);
    func_08B096A4(game, pointer_cast<Object_08B096A4>(&local_0), second);
    add_candidate_to_ring(game, self, &local_0);
    func_08B09290(game);
}

// 0x088D46C0 (a0 = self, a1 / a2 = out words, a3 = request): with request -1 the counter byte at +0x7A steps by one
// (and wraps to 0 from 3); otherwise the byte is the request. The index (signed byte x 40) selects an entry through
// 0x08B09658 (stored at a1) and 0x08B09530 (stored at a2). v0 = 1.
GT_FUNCTION(0x088D46C0u, select_slot_entry, Word, (Game &game, Ptr<Object_088D46C0> self, Ptr<Object_088D46C0_1> out_first, Ptr<Object_088D46C0_2> out_second, u32 request)) {
    GT_FRAME(0x10u);
    u32 value = request;
    if (request == 0xFFFFFFFFu) {
        const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s8>((self->f7A + 1u))));
        self->f7A = next;
        value = next;
        if (static_cast<s32>(next) >= 3) {
            self->f7A = 0u;
            value = 0u;
        }
    } else {
        self->f7A = request;
    }
    const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
    const u32 first = func_08B09658(game, self + index * 40u);
    out_first->f0 = first;
    const u32 again = static_cast<u32>(static_cast<s32>(static_cast<s8>(self->f7A)));
    const u32 second = func_08B09530(game, address_of(self->slot_entries[again]));
    out_second->f0 = second;
    return 1u;
}

GT_FUNCTION(0x088D47D4u, func_088D47D4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088D47DCu, func_088D47DC, Void, (Game &)) {
}

GT_FUNCTION(0x088D47E4u, func_088D47E4, Word, (Game &)) {
    return 102u;
}

GT_FUNCTION(0x088D47ECu, func_088D47EC, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x088D47F4u, func_088D47F4, DoubleWord, (Game &game, Ptr<Object_088D47F4> first)) {
    (void)first;
    return compute_crc64(game, first->f0, 0x118u);
}

// Constants: func_088D4800 -> 144, func_088D06A4 -> 464, func_088A1978 -> 16, func_08894020 -> 48.
GT_FUNCTION(0x088D4800u, func_088D4800, Word, (Game &)) {
    return 144u;
}

GT_FUNCTION(0x088D4808u, func_088D4808, Word, (Game &)) {
    return 96u;
}

GT_FUNCTION(0x088D4810u, func_088D4810, DoubleWord, (Game &game, Ptr<Object_088D4810> first)) {
    (void)first;
    return compute_crc64(game, first->f0, 0x60u);
}

GT_FUNCTION(0x088D481Cu, func_088D481C, Void, (Game &)) {
}

// copy_race_parameter(dest = a0, source = a1): a0 and a1 each point at a block pointer; 0x116 bytes of the source block go to the destination block in four pieces: [0, 0x60) by words (16 bytes per turn: four loads, then four stores), [0x60, 0x82) (0x20 bytes of words or of halfwords, then one halfword at 0x80), [0x82, 0x112) in 8-byte halfword turns or 16-byte word turns
// (halfwords when either address + 0x60 / + 0x82 is not word aligned), and the last four bytes at 0x112 (two halfwords or one word). v0 = a0.
// Branches the routes do not take (checked against the asm by hand): the halfword arm of the first piece (taken when a base is not word aligned; both were aligned) and the word arm of the second piece (taken when both bases are 2 mod 4; the halfword arm of the second piece, whose address + 0x82 is never word aligned for aligned bases, always ran).
GT_FUNCTION(0x088D4824u, copy_race_parameter, Void, (Game &game, Ptr<Object_08861CB0_1> dest_ref, Ptr<Object_0885BE70_1> source_ref)) {
    auto copy_words = [&](u32 from, u32 to, u32 count16) {
        for (u32 i = 0u; i < count16; ++i) {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            put(game, to, w0);
            put(game, to + 4u, w1);
            put(game, to + 8u, w2);
            put(game, to + 0xCu, w3);
            from += 0x10u;
            to += 0x10u;
        }
    };
    auto copy_halves = [&](u32 from, u32 to, u32 count8) {
        for (u32 i = 0u; i < count8; ++i) {
            const u32 h0 = u16_at(game, from);
            const u32 h1 = u16_at(game, from + 2u);
            const u32 h2 = u16_at(game, from + 4u);
            const u32 h3 = u16_at(game, from + 6u);
            put16(game, to, h0);
            put16(game, to + 2u, h1);
            put16(game, to + 4u, h2);
            put16(game, to + 6u, h3);
            from += 8u;
            to += 8u;
        }
    };
    Ptr<Object_088D4824_from_copy_words> source = source_ref->source;
    Ptr<Object_088D5AA8_result> target = dest_ref->inner;
    copy_words(source, target, 6u);
    source = source_ref->source;
    target = dest_ref->inner;
    if (((source + 0x60u) | (target + 0x60u)) & 3u) {
        copy_halves(source + 0x60u, target + 0x60u, 4u);
    } else {
        copy_words(source + 0x60u, target + 0x60u, 2u);
    }
    target->race_parameter_words[3u] = source->race_parameter_word;
    source = source_ref->source;
    target = dest_ref->inner;
    if (((source + 0x82u) | (target + 0x82u)) & 3u) {
        copy_halves(source + 0x82u, target + 0x82u, 18u);
        const u32 h1 = u16_at(game, source + 0x114u);
        const u32 h0 = u16_at(game, source + 0x112u);
        put16(game, target + 0x114u, h1);
        put16(game, target + 0x112u, h0);
    } else {
        copy_words(source + 0x82u, target + 0x82u, 9u);
        put(game, target + 0x112u, word(game, source + 0x112u));
    }
}

// --- 0x088D4988: a0 / a1 each point at a pointer to a record; a fixed set of fields of *a1 is copied into *a0. v0 = the last source address read (src + 6).
GT_FUNCTION(0x088D4988u, copy_selected_fields, Void, (Game &game, Ptr<Object_08861CB0_1> to, Ptr<Object_08861CB0_1> from)) {
    auto copy8 = [&](u32 offset) { put8(game, to->inner + offset, u8_at(game, from->inner + offset)); };
    auto copy16 = [&](u32 offset) { put16(game, to->inner + offset, u16_at(game, from->inner + offset)); };
    auto copy32 = [&](u32 offset) { put(game, to->inner + offset, word(game, from->inner + offset)); };
    copy16(0x4);
    copy16(0x6);
    copy8(0x24);
    copy8(0x25);
    copy16(0x8);
    copy16(0xA);
    copy16(0xC);
    copy16(0xE);
    copy32(0x10);
    copy32(0x14);
    for (const u32 offset : {0x48u, 0x4Au, 0x4Bu, 0x4Eu, 0x50u, 0x55u, 0x4Du}) copy8(offset);
    for (u32 i = 0; i < 4u; ++i) {
        copy16(0x40u + 2u * i);
        copy8(0x58u + i);
    }
    copy8(0x60);
    for (u32 i = 0; i < 4u; ++i) {
        copy8(0x61u + i);
        copy16(0x66u + 2u * i);
    }
    for (const u32 offset : {0x6Eu, 0x6Fu, 0x70u, 0x72u, 0x73u, 0x74u, 0x71u, 0x76u, 0x77u}) copy8(offset);
    for (u32 i = 0; i < 4u; ++i) copy16(0x7Au + 2u * i);
}

GT_FUNCTION(0x088D4C0Cu, RaceParameter_set_auto_start_with_session, Word, (Game &game, Ptr<Object_088D4C0C> self, u32 value)) {
    const Ptr<Object_088D4C0C_result> result = self->f0;
    result->auto_start_with_session = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4C18u, RaceParameter_auto_end_session_with_finish, Word, (Game &game, Ptr<Object_08861CB0_1> self)) {
    const Ptr<Object_088D5AA8_result> inner = self->inner;
    return u8_at(game, inner + 74u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D4C28u, RaceParameter_set_auto_end_session_with_finish, Word, (Game &game, Ptr<Object_088D4C28> self, u32 value)) {
    const Ptr<Object_088D4C28_result> result = self->f0;
    result->auto_end_session_with_finish = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4C34u, RaceParameter_immediate_finish, Word, (Game &game, Ptr<Object_08861CB0_1> rules)) {
    const Ptr<Object_088D5AA8_result> inner = rules->inner;
    return u8_at(game, inner + 75u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D4C44u, RaceParameter_set_immediate_finish, Word, (Game &game, Ptr<Object_088D4C44> self, u32 value)) {
    const Ptr<Object_088D4C44_result> result = self->f0;
    result->f4B = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4C60u, RaceParameter_set_endless, Word, (Game &game, Ptr<Object_088D4C60> self, u32 value)) {
    const Ptr<Object_088D4C60_result> result = self->f0;
    result->endless = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4C78u, RaceParameter_set_course_layout_no, Word, (Game &game, Ptr<Object_088D4C78> self, u32 value)) {
    const Ptr<Object_088D4C78_result> result = self->f0;
    result->f24 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4C90u, RaceParameter_set_lucky_slot_id, Word, (Game &game, Ptr<Object_088D4C90> self, u32 value)) {
    const Ptr<Object_088D4C90_result> result = self->f0;
    result->lucky_slot_id = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4CACu, RaceParameter_set_online_on, Word, (Game &game, Ptr<Object_088D4CAC> self, u32 value)) {
    const Ptr<Object_088D4CAC_result> result = self->f0;
    result->f4C = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4CD0u, RaceParameter_set_grid_sort_type, Word, (Game &game, Ptr<Object_088D4CD0> self, u32 value)) {
    const Ptr<Object_088D4CD0_result> result = self->f0;
    result->grid_sort_type = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4CE8u, RaceParameter_accumulation, Word, (Game &game, Ptr<Object_088D4CE8> self)) {
    const u32 value = self->accumulation;
    return u8_at(game, value + 81u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D4CF8u, RaceParameter_set_accumulation, Word, (Game &game, Ptr<Object_088D4CF8> self, u32 value)) {
    const Ptr<Object_088D4CF8_result> result = self->f0;
    result->f51 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4D04u, func_088D4D04, Void, (Game &game, Ptr<Object_0885F844_1> self, u32 index, u32 value)) {
    const u32 base = self->base;
    put8(game, index + base + 0x58u, value);
}

GT_FUNCTION(0x088D4DACu, RaceParameter_set_with_ghost, Word, (Game &game, Ptr<Object_088D4DAC> self, u32 value)) {
    const Ptr<Object_088D4DAC_result> result = self->f0;
    result->with_ghost = static_cast<u8>(value);
    return result;
}

// func_088D4DB8(this) -> whether the byte at +0x54 of *this is nonzero.
GT_FUNCTION(0x088D4DB8u, func_088D4DB8, Word, (Game &game, Ptr<Object_088D4DB8> self)) {
    const u32 value = self->f0;
    return u8_at(game, value + 0x54u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D4DC8u, func_088D4DC8, Void, (Game &game, Ptr<Object_088D4DC8> self, u32 value)) {
    const Ptr<Object_088D4DC8_answer> answer = self->answer;
    answer->f54 = static_cast<u8>(value);
}

GT_FUNCTION(0x088D4DE4u, RaceParameter_set_disable_collision, Word, (Game &game, Ptr<Object_088D4DE4> self, u32 value)) {
    const Ptr<Object_088D4DE4_result> result = self->f0;
    result->disable_collision = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4DF0u, RaceParameter_penalty_condition, Word, (Game &game, Ptr<Object_08861CB0_1> body)) {
    const Ptr<Object_088D5AA8_result> inner = body->inner;
    return static_cast<u32>(s8_at(game, inner + 86u));
}

GT_FUNCTION(0x088D4DFCu, RaceParameter_set_penalty_condition, Word, (Game &game, Ptr<Object_088D4DFC> self, u32 value)) {
    const Ptr<Object_088D4DFC_result> result = self->f0;
    result->penalty_condition = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4E08u, func_088D4E08, Word, (Game &game, Ptr<Object_08861CB0_1> settings)) {
    const Ptr<Object_088D5AA8_result> inner = settings->inner;
    return u8_at(game, inner + 96u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D4E24u, func_088D4E24, Word, (Game &game, Ptr<u32> settings, u32 offset)) {
    return u8_at(game, offset + *settings + 0x61u);
}

GT_FUNCTION(0x088D4E34u, func_088D4E34, Word, (Game &game, Ptr<u32> settings, u32 offset)) {
    return func_088D4E24(game, settings, offset);
}

GT_FUNCTION(0x088D4E4Cu, get_first_boost_byte, Word, (Game &game, Ptr<Object_088D4E4C> self, u32 index)) {
    const u32 record = self->boost_record;
    return u8_at(game, record + (index == 1u ? 0x72u : 0x6Eu));
}

// get_first_boost_ratio(holder, side) -> side 1: the byte at +0x72 / 100; otherwise the byte at +0x6E / -100.
GT_FUNCTION(0x088D4E84u, get_first_boost_ratio, Float, (Game &game, Ptr<Object_08861CB0_1> self, u32 sign)) {
    const Ptr<Object_088D5AA8_result> object = self->inner;
    if (sign == 1u) {
        return static_cast<float>(static_cast<s32>(object->positive_boost_percent)) / 100.0f;
    } else {
        return static_cast<float>(static_cast<s32>(object->negative_boost_percent)) / -100.0f;
    }
}

GT_FUNCTION(0x088D4EC8u, get_second_boost_byte, Word, (Game &game, Ptr<Object_088D4EC8> self, u32 index)) {
    const u32 record = self->boost_record;
    return u8_at(game, record + (index == 1u ? 0x73u : 0x6Fu));
}

// get_second_boost_value(holder, which) -> the byte at +0x73 (which == 1) or +0x6F of *holder, as a float.
GT_FUNCTION(0x088D4F00u, get_second_boost_value, Float, (Game &game, Ptr<Object_08861CB0_1> self, u32 sign)) {
    const Ptr<Object_088D5AA8_result> object = self->inner;
    const u32 value = u8_at(game, object + (sign == 1u ? 0x73u : 0x6Fu));
    return static_cast<float>(static_cast<s32>(value));
}

GT_FUNCTION(0x088D4F2Cu, get_third_boost_byte, Word, (Game &game, Ptr<Object_088D4F2C> self, u32 index)) {
    const u32 record = self->boost_record;
    return u8_at(game, record + (index == 1u ? 0x74u : 0x70u));
}

// get_third_boost_value(holder, side) -> 10 × the byte at +0x74 (side 1) or +0x70.
GT_FUNCTION(0x088D4F64u, get_third_boost_value, Float, (Game &game, Ptr<Object_08861CB0_1> self, u32 sign)) {
    const Ptr<Object_088D5AA8_result> object = self->inner;
    const u32 at = sign == 1u ? 0x74u : 0x70u;
    return static_cast<float>(static_cast<s32>(u8_at(game, object + at))) * 10.0f;
}

GT_FUNCTION(0x088D4FB4u, RaceParameter_set_rolling_player_grid, Word, (Game &game, Ptr<Object_088D4FB4> converted, u32 value)) {
    const Ptr<Object_088D4FB4_result> result = converted->f0;
    result->rolling_player_grid = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4FC0u, func_088D4FC0, Word, (Game &game, Ptr<Object_08861CB0_1> self)) {
    const Ptr<Object_088D5AA8_result> inner = self->inner;
    return u8_at(game, inner + 0x75u);
}

GT_FUNCTION(0x088D4FCCu, func_088D4FCC, Word, (Game &game, Ptr<Object_088D4FCC> self, u32 value)) {
    const Ptr<Object_088D4FCC_result> result = self->f0;
    result->f75 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4FD8u, func_088D4FD8, Void, (Game &game, Ptr<Object_088D4FD8> self, u32 index, u32 value)) {
    set_clamped_field(game, address_of(self->record->f82), index, value);
}

GT_FUNCTION(0x088D4FE4u, func_088D4FE4, Void, (Game &game, Ptr<Object_088D4FE4> self, u32 slot, u32 value)) {
    set_slot_value_in_records(game, address_of(self->f0->f82), slot, value);
}

GT_FUNCTION(0x088D4FF0u, func_088D4FF0, Word, (Game &game, Ptr<Object_08861CB0_1> body)) {
    return func_088EF50C(game, address_of(body->inner->f82));
}

GT_FUNCTION(0x088D4FFCu, RaceParameter_academy_event, Word, (Game &game, Ptr<Object_088D4FFC> self)) {
    const u32 value = self->academy_event;
    return u8_at(game, value + 87u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D500Cu, RaceParameter_set_academy_event, Word, (Game &game, Ptr<Object_088D500C> self, u32 value)) {
    const Ptr<Object_088D500C_result> result = self->f0;
    result->academy_event = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D5018u, func_088D5018, Word, (Game &game, Ptr<Object_088D5018> self)) {
    const u32 value = self->f0;
    return __builtin_bswap32(word(game, value + 0u));
}

// 0x088D5108 (self = a pointer to the destination, a1 = the source; v0 = the source + 0x60): copies 0x60 bytes to
// *self in sixteen-byte steps, a word at a time when source and destination are both aligned and byte by byte (the
// unaligned lwl/lwr pair) otherwise, then answers the source plus the size 0x088D4808 reports (0x60).
GT_FUNCTION(0x088D5108u, read_header_from_buffer, Void, (Game &game, Ptr<Object_08861CB0_1> self, u32 source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088D5AA8_result> destination = self->inner;
    const auto unaligned = [&](Ptr<Object_088D5108_address_unaligned> address) {
        return u32(address->f0) | (u32(address->f1) << 8) | (u32(address->f2) << 16) | (u32(address->f3) << 24);
    };
    if (((source | destination) & 3u) != 0u) {
        for (u32 offset = 0u; offset != 0x60u; offset += 0x10u) {
            const u32 w0 = unaligned(source + offset);
            const u32 w1 = unaligned(source + offset + 4u);
            const u32 w2 = unaligned(source + offset + 8u);
            const u32 w3 = unaligned(source + offset + 0xCu);
            put(game, destination + offset, w0);
            put(game, destination + offset + 4u, w1);
            put(game, destination + offset + 8u, w2);
            put(game, destination + offset + 0xCu, w3);
        }
    } else {
        for (u32 offset = 0u; offset != 0x60u; offset += 0x10u) {
            const u32 w0 = word(game, source + offset);
            const u32 w1 = word(game, source + offset + 4u);
            const u32 w2 = word(game, source + offset + 8u);
            const u32 w3 = word(game, source + offset + 0xCu);
            put(game, destination + offset, w0);
            put(game, destination + offset + 4u, w1);
            put(game, destination + offset + 8u, w2);
            put(game, destination + offset + 0xCu, w3);
        }
    }
    {
        func_088D4808(game);
    }
}

// 0x088D51BC (a0 = the holder of the source blob, a1 = the destination): 0x088D47EC gives the blob's size, the
// destination is zeroed (0x08B36018) when that is longer than the 0x116 bytes copied, the blob (the word the holder
// points at) is copied and v0 = destination + size.
GT_FUNCTION(0x088D51BCu, pack_to_buffer, Void, (Game &game, Ptr<Object_088D51BC> holder, Ptr<u8> destination)) {
    GT_FRAME(0x10u);
    const u32 size = func_088D47EC(game);
    if (static_cast<s32>(size) > 0x116) gt_libc_memset(game, destination, 0u, size);
    const Ptr<u8> source = holder->source;
    for (u32 i = 0; i < 0x116u; ++i) destination[i] = source[i];
}

GT_FUNCTION(0x088D5938u, RaceParameter_time_to_finish, Word, (Game &game, Ptr<Object_0888BD14_1> self)) {
    const Ptr<Object_088D5938_kept_v1> inner = self->f0;
    return __builtin_bswap32(word(game, inner + 20u));
}

GT_FUNCTION(0x088D5948u, RaceParameter_set_time_to_finish, Word, (Game &game, Ptr<Object_088D5948> self, u32 time_to_finish)) {
    const Ptr<Object_088D5948_result> result = self->f0;
    const u32 swapped_time = __builtin_bswap32(time_to_finish);
    result->time_to_finish = swapped_time;
    return result;
}

GT_FUNCTION(0x088D5958u, RaceParameter_set_time_to_start, Void, (Game &game, Ptr<Object_088D5958> self, u32 time_to_start)) {
    const Ptr<Object_088D5958_answer> answer = self->answer;
    const u32 swapped_time = __builtin_bswap32(time_to_start);
    answer->time_to_start = swapped_time;
}

GT_FUNCTION(0x088D5968u, RaceParameter_set_class_id, Word, (Game &game, Ptr<Object_088D5968> self, u32 time_to_finish)) {
    const Ptr<Object_088D5968_result> result = self->f0;
    const u32 swapped_time = __builtin_bswap32(time_to_finish);
    result->class_id = swapped_time;
    return result;
}

// RaceParameter_set_time_to_finish with other constants:
GT_FUNCTION(0x088D5978u, func_088D5978, Word, (Game &game, Ptr<Object_088D5978> self, u32 value)) {
    const Ptr<Object_088D5978_result> result = self->f0;
    const u32 swapped_value = __builtin_bswap32(value);
    result->f20 = swapped_value;
    return result;
}

// 0x088D5A34 (a0 = a pointer to a holder, a1 = a value): stores the value's halfword bytes swapped at holder + 0xC and, at
// holder + 8, 0x0200 when the value is zero and 0 otherwise (`wsbh` of the halfword 2 is 0x0200). v0 = the holder.
GT_FUNCTION(0x088D5A34u, RaceParameter_set_complete_laps, Word, (Game &game, Ptr<Object_088D5A34> self, u32 value)) {
    const Ptr<Object_088D5A34_result> holder = self->f0;
    holder->complete_laps = (((value & 0xFFu) << 8) | ((value >> 8) & 0xFFu));
    const Ptr<Object_088D5A34_result> reloaded = self->f0;
    reloaded->f8 = value != 0u ? 0u : (((2u & 0xFFu) << 8) | ((2u >> 8) & 0xFFu));
    return reloaded;
}

// 0x088D5AA8 (self = object, limit_minutes = a halfword): v0 = the word at +0; stores limit_minutes bytes swapped at its +0xE.
GT_FUNCTION(0x088D5AA8u, RaceParameter_set_race_limit_minute, Word, (Game &game, Ptr<Object_08861CB0_1> self, u32 limit_minutes)) {
    const Ptr<Object_088D5AA8_result> holder = self->inner;
    holder->race_limit_minutes = static_cast<u16>(__builtin_bswap16(static_cast<u16>((limit_minutes))));
    return holder;
}

// Fills the record holder[0] with big-endian constants (word 0 = 0x66, halfwords 1 at +0xC and 4 at +0x18 / +0x1A / +0x36, words 0x1770 at +0x10 and
// 0xBB8 at +0x14, -1 at +0x20 / +0x28 / +0x2C, halfword 0x3E8 at +0x30 / +0x32 / +0x34, zero words at +0x1C / +0x38 / +0x3C), four -1 halfwords at +0x40
// with four zero bytes at +0x58, the bytes +0x25 = 0xFF, +0x4B = +0x49 = 1 and a run of zero bytes (+0x24, +0x26, +0x27, +0x48, +0x4A, +0x4C .. +0x57,
// +0x60 .. +0x64, +0x6E .. +0x70, +0x72 .. +0x79), four -1 halfwords at +0x66 and four at +0x7A, +0x71 = 0xFF; then the tail jump
// func_088EF51C(record + 0x82).
// Straight-line code and four counted loops: no branch is left for the routes to skip.
GT_FUNCTION(0x088D5AFCu, set_default_2, Word, (Game &game, Ptr<Object_08861CB0_1> holder)) {
    const Ptr<Object_088D5AA8_result> record = holder->inner;
    const u32 four = (((4u & 0x00FF00FFu) << 8) | ((4u >> 8) & 0x00FF00FFu));
    const u32 minus_one_word = __builtin_bswap32(0xFFFFFFFFu);
    const u32 thousand = (((0x3E8u & 0x00FF00FFu) << 8) | ((0x3E8u >> 8) & 0x00FF00FFu));
    const u32 first_word = __builtin_bswap32(0x66u);
    const u32 one = (((1u & 0x00FF00FFu) << 8) | ((1u >> 8) & 0x00FF00FFu));
    const u32 word_6000 = __builtin_bswap32(0x1770u);
    const u32 word_3000 = __builtin_bswap32(0xBB8u);
    const u32 zero_half = (((0u & 0x00FF00FFu) << 8) | ((0u >> 8) & 0x00FF00FFu));
    const u32 zero_word = __builtin_bswap32(0u);
    record->f0 = first_word;
    record->fC = one;
    const u32 minus_one_half = (((0xFFFFFFFFu & 0x00FF00FFu) << 8) | ((0xFFFFFFFFu >> 8) & 0x00FF00FFu));
    record->race_limit_minutes = zero_half;
    record->f10 = word_6000;
    record->f14 = word_3000;
    record->course_code_flag = four;
    record->f1C = zero_word;
    record->course_code_low = minus_one_word;
    record->packet_timeout_high = thousand;
    record->f4 = zero_half;
    record->f6 = zero_half;
    record->f8 = zero_half;
    record->fA = zero_half;
    record->f36 = four;
    record->f18 = four;
    record->big_endian_word = minus_one_word;
    record->course_code_high = minus_one_word;
    record->f30 = thousand;
    record->f32 = thousand;
    record->f38 = 0u;
    record->f3C = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        record->grid_list[i] = minus_one_half;
        record->f58[i] = 0u;
    }
    record->f4B = 1u;
    record->f25 = 0xFFFFFFFFu;
    const u32 later_minus_one_half = (((0xFFFFFFFFu & 0x00FF00FFu) << 8) | ((0xFFFFFFFFu >> 8) & 0x00FF00FFu));
    record->f48 = 0u;
    record->f49 = 1u;
    for (const u32 offset : {0x4Au, 0x4Cu, 0x4Du, 0x24u, 0x26u, 0x27u, 0x4Eu, 0x4Fu, 0x50u, 0x51u, 0x52u, 0x53u, 0x54u, 0x55u, 0x56u, 0x57u, 0x60u}) {
        put8(game, record + offset, 0u);
    }
    for (u32 i = 0u; i < 4u; ++i) {
        record->f61[i] = 0u;
        record->big_endian_table[i] = later_minus_one_half;
    }
    record->f71 = 0xFFFFFFFFu;
    for (const u32 offset : {0x6Eu, 0x6Fu, 0x70u, 0x72u, 0x73u, 0x74u, 0x75u, 0x76u, 0x77u, 0x78u, 0x79u}) put8(game, record + offset, 0u);
    for (u32 i = 0u; i < 4u; ++i) record->race_parameter_words[i] = (((0xFFFFFFFFu & 0x00FF00FFu) << 8) | ((0xFFFFFFFFu >> 8) & 0x00FF00FFu));
    return func_088EF51C(game, address_of(record->f82));
}

// release_owned_object(pair): deletes the owned object (+0x4, virtual +0x0 with +0x0) and clears both.
GT_FUNCTION(0x088D5CF0u, release_owned_object, Void, (Game &game, Ptr<Object_08861CB0_1> pair)) {
    const Ptr<Object_08BB8500> owner = pair->owner;
    if (owner == 0u) return;
    {
        GT_FRAME(0x10u);
        call_pointer(game, *owner->method_table, {owner, pair->inner});
    }
    pair->inner = 0u;
    pair->owner = 0u;
}

GT_FUNCTION(0x088D5D44u, RaceParameter_class_id, Word, (Game &game, Ptr<Object_088D5D44> self)) {
    const u32 value = self->class_id;
    return __builtin_bswap32(word(game, value + 28u));
}

// get_course_condition_2(this): spec_db::get_course_condition(get_course_code(this)) with its 64-bit result (tail call).
GT_FUNCTION(0x088D5EACu, get_course_condition_2, Word, (Game &game, u32 self)) {
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x088D5E80u, {self});
    }
    return SpecDB_get_course_condition(game, result.v0, result.v1);
}

// 0x088D6114 (self = one record, object = another): both are compared by their 64-bit value at +0x28 (each word byte
// reversed, `wsbw`, through the stack at sp) and by their signed byte at +0x4C; 1 when both agree, else 0.
GT_FUNCTION(0x088D6114u, is_same_course, Word, (Game &game, Ptr<Object_08861CB0_1> self, Ptr<Object_088D6114_1> object)) {
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_088D5AA8_result> left = self->inner;
    const Ptr<Object_088D6114_right> right = object->right;
    local_0 = right->f28;
    local_4 = right->f2C;
    const u32 left_high = __builtin_bswap32(left->course_code_low);
    const u32 left_low = __builtin_bswap32(left->course_code_high);
    if (__builtin_bswap32((local_4)) != left_high) {
        return 0u;
    }
    if (__builtin_bswap32((local_0)) != left_low) {
        return 0u;
    }
    const s32 left_byte = left->course_byte;
    const s32 right_byte = right->f4C;
    return left_byte == right_byte ? 1u : 0u;
}

// is_same_course_2() -> whether is_same_course() is not 0.
GT_FUNCTION(0x088D61A4u, is_same_course_2, Void, (Game &game, Ptr<Object_08861CB0_1> self, Ptr<Object_088D6114_1> object)) {
    GT_FRAME(0x10u);
    is_same_course(game, self, object) != 0u ? 1u : 0u;
}

// Returns the int result of the callee as a float: f1 holds the integer's bits, f0 its conversion.
GT_FUNCTION(0x088D61E0u, get_table_entry_as_float, Float, (Game &game, Ptr<Object_08861CB0_1> self, u32 index)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = get_big_endian_table_entry(game, self, index);
    }
    return static_cast<float>(static_cast<s32>(value));
}

// 0x088D6204 (self = object): v0 = the halfword at +0xA of word(self), bytes swapped and sign-extended from 16 bits
// (`wsbw` then `sra 16`).
GT_FUNCTION(0x088D6204u, RaceParameter_finish_type, Word, (Game &game, Ptr<Object_0888BD14_1> self)) {
    const Ptr<Object_088D5938_kept_v1> holder = self->f0;
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(
        __builtin_bswap16(static_cast<u16>((holder->finish_type))))));
}

// get_big_endian_table_value(this, i) -> the big-endian signed 16-bit value i of the table at *this + 0x7A.
GT_FUNCTION(0x088D6218u, get_big_endian_table_value, Word, (Game &game, Ptr<Object_08861CB0_1> self, u32 index)) {
    const u32 raw = self->inner->race_parameter_words[index];
    const u32 swapped = ((raw & 0xFFu) << 24) | ((raw >> 8) << 16);  // wsbw of a zero-extended half
    return static_cast<u32>(static_cast<s32>(swapped) >> 16);
}

// Converts the big-endian s16 rate of the record into a value per the byte divisor (180 when it is zero).
GT_FUNCTION(0x088D6234u, compute_value_from_rate, Word, (Game &game, Ptr<Object_088D6234> self)) {
    const Ptr<Object_088D6234_record> record = self->record;
    const u32 divisor = record->divisor;
    u32 result = 0xB4u;
    if (divisor != 0u) {
        const float scale = static_cast<float>(divisor) / std::bit_cast<float>(0x40666666u);
        const u32 raw = record->f66;
        const s32 swapped = static_cast<s16>(((raw & 0xFFu) << 8) | (raw >> 8));
        const float value = static_cast<float>(-swapped) / scale;
        result = static_cast<u32>(gt::trunc_word(hot::psp_mul(value, 60.0f)));
    }
    return result;
}

// has_ghost_or_race_type_two(x) -> whether race_parameter::with_ghost holds or race_parameter::race_type gives 2.
GT_FUNCTION(0x088D6310u, has_ghost_or_race_type_two, Word, (Game &game, u32 x)) {
    GT_FRAME(0x10u);
    if (RaceParameter_with_ghost(game, x) != 0u) return 1u;
    return RaceParameter_race_type(game, x) == 2u ? 1u : 0u;
}

// Class_08CC36F8_construct(holder *out): make_with_static — a 280-byte object (func_088EF524 on +0x82), static
// 0x08D75FE0 (vtable 0x08CC36F8) — then set_default_2(out).
GT_FUNCTION(0x088D65DCu, Class_08CC36F8_construct, Void, (Game &game, Ptr<Object_08861CB0_1> out)) {
    {
        GT_FRAME(0x10u);
        {
            const Ptr<Object_088D5AA8_result> object = static_cast<u32>(operator_new(game, 280u));
            (void)func_088EF524(game, address_of(object->f82));
            out->inner = object;
            if (g_race_parameter_block_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_race_parameter_block_is_ready))) != 0u) {
                g_race_parameter_block = methods_08CC36F8;
                (void)cxa_guard_release(game, &g_race_parameter_block_is_ready);
            }
            out->owner = pointer_cast<Object_08BB8500>(&g_race_parameter_block);
        }
    }
    set_default_2(game, out);
}

GT_FUNCTION(0x088D6910u, func_088D6910, Void, (Game &)) {
}

GT_FUNCTION(0x088D6918u, func_088D6918, Void, (Game &)) {
}

GT_FUNCTION(0x088D6920u, func_088D6920, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088D6958u, get_getting_pilot_flag, Word, (Game &game, Ptr<Object_088D6958> self, u32 chosen)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088D6958_found> found = get_selected_slot_object(game, self->slot_list, chosen);
    u32 value = 0u;
    if (found != 0u) value = found->fC;
    return value;
}

GT_FUNCTION(0x088D6984u, func_088D6984, Void, (Game &)) {
}

// Constants and readers: func_088D698C (-1), func_088B4390 (549), race_parameter::rolling_player_grid / race_parameter::penalty_level (the
// signed byte at +0x71 / +0x48 of *this), func_088B1A18 / func_088B19F4 (the byte at +0x32A / +0x328 of
// the object at +0x4).
GT_FUNCTION(0x088D698Cu, func_088D698C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x088D6994u, func_088D6994, Void, (Game &)) {
}

GT_FUNCTION(0x088D699Cu, func_088D699C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x088D69A4u, func_088D69A4, Void, (Game &)) {
}

GT_FUNCTION(0x088D69ACu, func_088D69AC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088D6A50u, set_entry_and_notify, Void, (Game &game, Ptr<Object_08865F04_2> table, u32 index, Ptr<Object_08860AD8_2> source)) {
    const Ptr<Object_088E4B6C_2> entry = table->entry_flags + (index << 3);
    const u32 first = source->f0;
    const u32 second = source->f2;
    const u32 third = source->f4;
    const u32 fourth = source->f6;
    put16(game, entry, first);
    entry->f2 = second;
    entry->f4 = third;
    entry->f6 = fourth;
    entry->f0 = 0u;
    const Ptr<Object_088DE24C_2> listener = table->race_session.channel.node.f4;
    if (listener != 0u) func_088E4B6C(game, listener, index, entry);
}

// Copies the 8-byte entry forwarded of the table into a2.
GT_FUNCTION(0x088D6AA0u, get_entry, Word, (Game &game, Ptr<Object_088D6AA0> self, u32 forwarded, Ptr<Object_0885E668_2> target)) {
    const Ptr<Object_088D6AA0_entry> table = self->f598;
    const Ptr<Object_088D6AA0_entry> entry = table + (forwarded << 3);
    const u16 fourth = entry->f6;
    const u16 first = entry->f0;
    const u16 second = entry->f2;
    const u16 third = entry->f4;
    target->f6 = fourth;
    target->f0 = first;
    target->f2 = second;
    target->f4 = third;
    return first;
}

GT_FUNCTION(0x088D6B38u, query_child_or_true, Word, (Game &game, Ptr<Object_088D6AD0> self)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_088E49D8> member = self->child;
        u32 result = 1u;
        if (member != 0u) result = func_088E49D8(game, member);
        return result;
    }
}

// When the owner at self + 0x640 is absent, or 0x088E5218(owner) is non-zero: 0x088D4988(self + 4, a1), then
// 0x088DC974(self, 0x088D4CDC(self + 4)), and 0x088D5028(self + 4, *(self + 0x130) + 0x5C) is tail called; otherwise it
// returns with the owner test's own v0.
GT_FUNCTION(0x088D6B6Cu, apply_settings_and_sort_grid, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0885F844_1> value)) {
    Ptr<Object_08861CB0_1> list = 0u;
    Ptr<u8> item = 0u;
    bool tail = false;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088DE24C_2> owner = self->race_session.channel.node.f4;
        if (owner == 0u || is_match_confirmed(game, pointer_cast<u32>(owner)) != 0u) {
            list = address_of(self->course_codes[0u]);
            copy_selected_fields(game, list, pointer_cast<Object_08861CB0_1>(value));
            sort_grid_order(game, self, RaceParameter_grid_sort_type(game, list));
            item = word(game, self + 0x130u) + 0x5Cu;
            tail = true;
        }
    }
    if (tail) write_header_to_buffer(game, list, item);
}

// Finds a free slot for the index, records a handle, and either forwards to the handler at +0x640 or marks the slot in use.
GT_FUNCTION(0x088D6C00u, enter_car_into_race, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    GT_FRAME(0x20u);
    const s32 limit = static_cast<s32>(func_088D9F80(game, self));
    const s32 count = static_cast<s32>(func_088DAA8C(game, self));
    if (!(count < limit)) return;
    if (signed_of(self->entry_slots[index].f4) < 0) {
        self->entry_slots[index].f0 = 0u;
        self->entry_slots[index].f4 = 0u;
    }
    const Ptr<Object_088DE24C_2> owner = self->race_session.channel.node.f4;
    if (owner != 0u) {
        frame.close();
        return forward_active_slot_to_session(game, owner, index);
    }
    const s32 state = signed_of(self->entry_slots[index].f4);
    if (state > 0) return;
    if (state == 0 && self->entry_slots[index].f0 != 0u) return;
    self->entry_slots[index].f0 = 0xFFFFFFFFu;
    self->entry_slots[index].f4 = 0xFFFFFFFFu;
    u32 slot = 0u;
    for (;;) {
        const s32 slots = static_cast<s32>(func_088DAA8C(game, self));
        if (!(static_cast<s32>(slot) < slots)) return;
        const Ptr<Object_088D6C00_slot_address> slot_address = slot + word(game, self + 0x130u);
        if (slot_address->f50 == -1) break;
        ++slot;
    }
    const u64 handle = get_time_milliseconds(game, self);
    const u32 record = self->slot_table + ((index * 0x5Fu) << 3);
    self->entry_slots[index].f0 = static_cast<u32>(handle);
    self->entry_slots[index].f4 = static_cast<u32>(handle >> 32);
    set_mirrored_index(game, record, slot);
    const Ptr<Object_088D6C00_slot_address_v2> slot_address = slot + word(game, self + 0x130u);
    slot_address->f50 = index;
}

// 0x088D6DC0 (a0 = object): when the word at +0x640 is set, 0x088DAA84(object) == 0 gives v1 = 1; otherwise 0x088DAADC(object)
// == 0 gives v1 = 1, and a nonzero answer stores -1 at +0x2C, zeroes the bytes at +0x1D, +0x26 and +0x1C, and gives v1 = 0.
GT_FUNCTION(0x088D6DC0u, check_race_session_state, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (self->race_session.channel.node.f4 != 0u) {
        if (func_088DAA84(game, self) == 0u) {
            result = 1u;
        } else if (func_088DAADC(game, self) == 0u) {
            result = 1u;
        } else {
            self->slot_mask[0u].bitmask[0u] = 0xFFFFFFFFu;
            put8(game, self + 0x1Du, static_cast<u8>(0u));
            put8(game, self + 0x26u, static_cast<u8>(0u));
            put8(game, self + 0x1Cu, static_cast<u8>(0u));
            result = 0u;
        }
    }
    return result;
}

// Hands the object that get_slot finds at `index` to set_attached_pending_kind, with the low byte of `flag_word`.
GT_FUNCTION(0x088D6E2Cu, set_slot_pending_kind, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index, u32 flag_word)) {
    u32 found;
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        found = get_slot(game, self, index);
    }
    set_attached_pending_kind(game, found, flag);
}

GT_FUNCTION(0x088D6E58u, mark_course_entry_pending, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    if (func_088FE2A4(game, word(game, self + 20u)) == 0u) return;
    if (func_088D9E58(game, self) == 0u) put8(game, self + 32u, 1u);
}

// set_flag_if_state_holds(this): the byte +0x21 = 1 when func_088D9E58(this) is non-zero; mark_course_entry_pending(this): the byte +0x20 = 1
// when func_088FE2A4(the object +0x14) is non-zero and func_088D9E58(this) is 0.
GT_FUNCTION(0x088D6E9Cu, set_flag_if_state_holds, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    if (func_088D9E58(game, self) != 0u) put8(game, self + 33u, 1u);
}

// schedule_delayed_deadline(self, delta, flag, value) -> 0 or 1: unless func_088DAA84(self, delta, flag, value) holds, a set time
// (64-bit at self->+0x130 + 0x38) is cleared with +0x40 and set_state_byte(self, 2, 0, 0) runs (0 when none was set).
// Otherwise t = the 64-bit get_time_milliseconds(self) + delta; when func_088DAADC agrees and t has reached the limit at
// self->+0x130 + 0x40, nothing more happens. Else the byte self->+0x5B9 may be set to !flag (when self->+0x640 is set,
// is_busy_2 of it agrees and the byte +0x13 of the timer block is clear), the timer's +0x40 becomes t (or 0 when
// +0x5B9 is set and +0x13 clear), self->+0x2C = value; the byte self->+0x26 = flag in both kept paths.
GT_FUNCTION(0x088D6FD4u, schedule_delayed_deadline, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 delta, u32 flag_word, u32 value)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    if (func_088DAA84(game, self) == 0u) {
        const Ptr<Object_088DC180> timer = word(game, self + 0x130u);
        if ((timer->start_deadline_low | timer->start_deadline_high) == 0u) {
            return 0u;
        }
        timer->start_deadline_low = 0u;
        timer->start_deadline_high = 0u;
        const Ptr<Object_088DC180> block = word(game, self + 0x130u);
        block->delayed_deadline_low = 0u;
        block->delayed_deadline_high = 0u;
        set_state_byte(game, self, 2u);
        put8(game, self + 0x26u, flag);
        return 1u;
    }
    const u64 both = get_time_milliseconds(game, self);
    const u32 now = static_cast<u32>(both);
    const u32 low = now + delta;
    const u32 carry = low < now ? 1u : 0u;
    const u32 high = static_cast<u32>(both >> 32) + carry;
    if (func_088DAADC(game, self) != 0u) {
        const Ptr<Object_088DC180> block = word(game, self + 0x130u);
        const u32 limit_high = block->delayed_deadline_high;
        const bool before = high < limit_high || (limit_high == high && low < block->delayed_deadline_low);
        if (!before) {
            return 1u;
        }
    }
    const Ptr<Object_088DE24C_2> watcher = self->race_session.channel.node.f4;
    Ptr<Object_088DC180> block = word(game, self + 0x130u);
    if (watcher != 0u) {
        const u32 agreed = is_busy_2(game, watcher);
        block = word(game, self + 0x130u);
        if (agreed != 0u && block->finish_flag == 0u) self->race_blocked = flag ^ 1u;
    }
    if (self->race_blocked != 0u && block->finish_flag == 0u) {
        block->delayed_deadline_low = 0u;
        block->delayed_deadline_high = 0u;
    } else {
        block->delayed_deadline_low = low;
        block->delayed_deadline_high = high;
    }
    self->slot_mask[0u].bitmask[0u] = value;
    put8(game, self + 0x26u, flag);
    return 1u;
}

// 0x088D7158 (a0 = object, flag_word = a byte): two precondition checks, the byte `flag_word ^ 1` written at +0x13 of the word at +0x130
// (after 0x088E4120 on the member at +0x640 when the byte is 0), then either the 0x088D6FD4 path (which sets +0x1F) or
// 0x088DDB6C; v0 = v1 = 1 on both, 0 when a check fails.
GT_FUNCTION(0x088D7158u, request_race_finish, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    if (func_088D9E58(game, self) == 0u) {
        return 0u;
    }
    if (func_088DA0BC(game, self) == 0u) {
        return 0u;
    }
    const Ptr<Object_088DE24C_2> inner = self->race_session.channel.node.f4;
    if (inner != 0u && flag == 0u) func_088E4120(game, inner);
    const Ptr<Object_088DC180> holder = word(game, self + 0x130u);
    holder->finish_flag = flag ^ 1u;
    if (func_088DAA84(game, self) != 0u) {
        schedule_delayed_deadline(game, self, 0u, 0u, 0xFFFFFFFFu);
        put8(game, self + 0x1Fu, 1u);
    } else {
        finish_race(game, self);
    }
    return 1u;
}

GT_FUNCTION(0x088D76ECu, drop_slot_request, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    u32 tail_argument = 0u;
    bool tail = false;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088DE24C_2> listener = self->race_session.channel.node.f4;
        if (listener != 0u) {
            const Ptr<Object_088D76EC_record> record = get_slot(game, self, index);
            if (record->request_kind == 1u) {
                tail = true;
                tail_argument = record->tail_argument;
            }
        }
    }
    if (tail) func_088E4704(game, self->race_session.channel.node.f4, tail_argument);
}

// set_first_busy_flag(this, flag) -> 1 and byte +0x5B6 = flag when +0x640 is 0 or flag is 0, else 0.
GT_FUNCTION(0x088D7744u, set_first_busy_flag, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 raw_flag)) {
    const u32 flag = raw_flag & 255u;
    if (self->race_session.channel.node.f4 == 0u || flag == 0u) {
        self->first_busy_flag = flag;
    }
}

// set_second_busy_flag(this, flag) -> 1 after storing the flag byte at +0x5B7, unless the child at +0x640
// exists and the flag is set (then 0).
GT_FUNCTION(0x088D776Cu, set_second_busy_flag, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    if (self->race_session.channel.node.f4 == 0u || flag == 0u) {
        self->second_busy_flag = static_cast<u8>(flag);
    }
}

// func_088D78D8(this, flag): byte +0x5B8 = flag, byte +0x25 = flag ^ 1.
GT_FUNCTION(0x088D78D8u, func_088D78D8, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 raw_flag)) {
    const u32 flag = raw_flag & 255u;
    self->gated_state = flag;
    put8(game, self + 37u, flag ^ 1u);
}

// Starts slot `index` of `self`: prepares it when needed, runs 0x088E84B0 and, when 0x088E8A84 accepts `arg`, runs the slot
// with `flag` (low byte). Returns 1 when it ran, else 0.
GT_FUNCTION(0x088D7B04u, start_entry_slot, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index, Ptr<Object_088A3710> arg, u32 flag)) {
    GT_FRAME(0x20u);
    flag &= 0xFFu;
    if (signed_of(index) < 0) {
        return 0u;
    }
    if (!(signed_of(index) < signed_of(func_088D9F80(game, self)))) {
        return 0u;
    }
    const Ptr<Object_088E7E94> slot = address_of(self->slot_table->entries[index]);
    if (slot->is_player == 0u) {
        if (func_088DA4C8(game, self, 1u) == 0u) {
            return 0u;
        }
        const s32 limit = signed_of(func_088D9F80(game, self));
        const bool below = signed_of(func_088DAA8C(game, self)) < limit;
        if (below) {
            const s32 state = signed_of(self->entry_slots[index].f4);
            if (state < 0) {
                return 0u;
            }
            if (state == 0 && self->entry_slots[index].f0 == 0u) {
                return 0u;
            }
        } else {
            set_mirrored_index(game, slot, index);
        }
        get_driving_line_disp_flags(game);
        set_all_entry_flags(game);
    } else {
        const s32 limit = signed_of(func_088D9F80(game, self));
        const bool below = signed_of(func_088DAA8C(game, self)) < limit;
        if (!below) {
            gt_libc_page_heap_heap_lock(game, self + 0xC8u);
            set_mirrored_index(game, slot, index);
            gt_libc_page_heap_heap_unlock(game, self + 0xC8u);
        }
    }
    func_088E84B0(game);
    if (slot->entry_type == 1u) {
        return 0u;
    }
    acquire_lock_and_set_object(game, self, 1u, 0u);
    u32 ran = 0u;
    if (set_owner(game, slot, arg) != 0u) {
        const s32 limit = signed_of(func_088D9F80(game, self));
        const bool below = signed_of(func_088DAA8C(game, self)) < limit;
        if (below) sync_index_from_mirror(game, slot);
        set_mask_bit(game, pointer_cast<Object_088D1858_2>(self->race_session.channel.head), index, flag);
        ran = 1u;
    }
    stop_race_session_and_unlock(game, self, 0u, 0u);
    return ran;
}

// is_slot_loaded(this, i) -> whether entry i (0x2F8 bytes, table at +0xC0) has its word at +0xC and its
// byte at +0x10 set.
GT_FUNCTION(0x088D7F54u, is_slot_loaded, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 mode)) {
    const Ptr<Object_088E7E94> entry = address_of(self->slot_table->entries[mode]);
    return (entry->linked_object != 0u && entry->is_loaded != 0u) ? 1u : 0u;
}

GT_FUNCTION(0x088D7F94u, func_088D7F94, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088D7F9Cu, func_088D7F9C, Word, (Game &game, Ptr<Object_088D7F9C> self)) {
    return self->f650;
}

GT_FUNCTION(0x088D7FA4u, func_088D7FA4, Word, (Game &game, Ptr<Object_088D7FA4> self)) {
    return self->f654;
}

GT_FUNCTION(0x088D7FACu, func_088D7FAC, Word, (Game &game, Ptr<Object_088D7FAC> self)) {
    return self->f658;
}

// can_enter_course_2(this) -> whether func_088D9FAC holds and func_088FE2A4 of +0x14 too.
GT_FUNCTION(0x088D7FB4u, can_enter_course_2, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    if (func_088D9FAC(game, self) == 0u) return 0u;
    return func_088FE2A4(game, word(game, self + 20u)) != 0u ? 1u : 0u;
}

// are_all_slots_loaded(this) -> 0 when an entry (760 bytes from the array +0xC0) with its +0xC set has its byte +0x10 clear, else 1 (over the
// func_088D9F80(this) entries).
GT_FUNCTION(0x088D7FF8u, are_all_slots_loaded, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    for (s32 i = 0;; ++i) {
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (!(i < count)) {
            return 1u;
        }
        const Ptr<Object_088E7E94> entry = address_of(self->slot_table->entries[i]);
        if (entry->linked_object != 0u && entry->is_loaded == 0u) {
            return 0u;
        }
    }
}

} // namespace gt::game
