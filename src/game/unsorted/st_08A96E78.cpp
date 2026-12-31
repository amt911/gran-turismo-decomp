// Structured rewrites of functions from 08A96E78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds an integer object at a stack temporary from ~(signed byte at self+0x14); if target (arg1) is not that temporary,
// resets target to the new object; releases the temporary. Returns the release's v0.
GT_FUNCTION(0x08A96E78u, bitwise_not_signed_byte, Word, (Game &game, Ptr<Object_08A96E78> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 0u);
    const s32 byte = self->f14;
    adhoc_new_integer_object(game, address_of(scratch), ~static_cast<u32>(byte));
    if (target != address_of(scratch)) {
        gt_core_holder_reset(game, target, scratch);
    }
    return gt_core_holder_destroy(game, &scratch);
}

// Calls 0x08B85EB8(self, text, &scratch) where text is 0x08CB22F8 if byte at arg1+0x14 is non-zero else 0x08CB2300; returns self.
GT_FUNCTION(0x08A976E0u, hBool_to_string_2, Word, (Game &game, Ptr<hBool> self, Ptr<Object_08A976E0_1> object)) {
    GT_FRAME(0x20u);
    const u32 text = object->f14 != 0u ? text_08CB22F8.address : text_08CB2300.address;
    String_from_text(game, pointer_cast<Object_08B85EB8>(self), text, frame.at(0u));
    return self;
}

// Calls 0x08B85EB8(self, text, &scratch) where text is 0x08CB22F8 if byte at arg1+0x14 is non-zero else 0x08CB2300; returns self.
GT_FUNCTION(0x08A97728u, hBool_to_string, Word, (Game &game, Ptr<hBool> self, Ptr<Object_08A97728_1> object)) {
    GT_FRAME(0x20u);
    const u32 text = object->f14 != 0u ? text_08CB22F8.address : text_08CB2300.address;
    String_from_text(game, pointer_cast<Object_08B85EB8>(self), text, frame.at(0u));
    return self;
}

// Builds a bool object at a stack temporary with value (byte at self+0x14 == 0); if target (arg1) is not the temporary,
// resets target to it; releases the temporary.
GT_FUNCTION(0x08A97F54u, logical_not_2, Word, (Game &game, Ptr<Object_08A97F54> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 0u);
    const u32 value = self->f14 == 0u ? 1u : 0u;
    adhoc_new_bool_object(game, address_of(scratch), value);
    if (target != address_of(scratch)) {
        gt_core_holder_reset(game, target, scratch);
    }
    return gt_core_holder_destroy(game, &scratch);
}

// Allocates a 0x14-byte object (0x08B62344), sets vtable 0x08CD1F30, base 0x08A76AA0(+4), vtable 0x08CD22B8,
// 0x08A76AAC(+8, &source), byte +0xC = 1 and word +0x10 = 0, calls 0x08A851CC(self, object); returns self.
GT_FUNCTION(0x08A9846Cu, create_indexed_iterator, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C1E594> object = static_cast<u32>(operator_new(game, 0x14u));
    object->method_table = methods_08CD1F30;
    Holder_make_empty(game, object + 4u);
    object->method_table = methods_08CD22B8;
    put(game, frame.at(0u), source);
    Holder_copy_2(game, object + 8u, frame.at(0u));
    put8(game, object + 0xCu, 1u);
    put(game, object + 0x10u, 0u);
    hIterator_new_object_for_2(game, self, object);
}

// a0 = self, a1 = a list header (begin at +0x14, end at +0x18). If begin == end calls 0x08A76AA0(self, begin); else
// 0x08A76ABC(&frame, begin), 0x08C2E0AC(header+0x14, header->begin), 0x08A76ABC(self, &frame), destroy frame. Returns self.
GT_FUNCTION(0x08A99050u, pop_first_element, Void, (Game &game, u32 self, Ptr<Object_08A99050_1> header)) {
    const Ptr<Object_08A99050_record> record = address_of(header->record);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08C2E0AC_1> begin = record->begin;
    const u32 end = record->f4;
    if (begin != end) {
        Holder_copy_3(game, address_of(local_0), pointer_cast<u32>(begin));
        erase_holder_at(game, pointer_cast<Object_08C2E0AC>(record), record->begin);
        Holder_copy_3(game, self, &local_0);
        gt_core_holder_destroy(game, &local_0);
    } else {
        Holder_make_empty(game, self);
    }
}

// For the list [self+0x14, self+0x18) (4-byte stride), for each cursor after the first: asks 0x08B7AD4C for a value,
// takes index value % ((cursor-begin)/4 + 1), copies element at that index into a frame slot (0x08A76ABC), resets the old
// cursor element (0x08A5BAD8) if it is not the element, resets the element if not the slot, and destroys the slot.
GT_FUNCTION(0x08A990D4u, shuffle_elements, Void, (Game &game, Ptr<Object_08A990D4> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, slot, 0u);
    const u32 end = self->end;
    const Ptr<Object_08A990D4_begin> begin = self->begin;
    u32 cursor = begin + 4u;
    if (begin != end && end != cursor) {
        s32 stride = signed_of(cursor - begin);
        do {
            const u32 value = get_random_number_2(game);
            const s32 divisor = (stride >> 2) + 1;
            const u32 index_offset = static_cast<u32>(remainder(signed_of(value), divisor)) * 4u;
            const Ptr<Object_08A990D4_element> element = begin + index_offset;
            stride += 4;
            Holder_copy_3(game, address_of(slot), cursor);
            if (element != cursor) {
                gt_core_holder_reset(game, cursor, element->f0);
            }
            cursor += 4u;
            if (element != address_of(slot)) {
                gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(element), slot);
            }
            gt_core_holder_destroy(game, &slot);
        } while (end != cursor);
    }
}

// a0 = out, skip_flag = flag. When flag is 0: 0x08A98674(&temp) fills temp; a zero temp[0] logs 0x08CB23CC; 0x08A9846C(&temp[1], temp[0]);
// if out != &temp[1] resets out to temp[1]; destroys temp[1] and temp[0]. Non-zero flag returns at once, v0 untouched.
GT_FUNCTION(0x08A9932Cu, hArray_iterator_with_index, Void, (Game &game, u32 out, Ptr<Object_0881E0AC_3> source, u32 skip_flag)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, scratch, 0u);
    if (skip_flag != 0u) return;
    hArray_holder_from(game, &scratch, source);
    const u32 owner = scratch;
    if (owner == 0u) gt_core_null_object_check(game);
    create_indexed_iterator(game, address_of(local_4), owner);
    if (out != address_of(local_4)) {
        gt_core_holder_reset(game, out, local_4);
    }
    gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &scratch);
}

// a2 = mode, a3 = holder. Mode 0: 0x08A98674(&scratch); item = scratch[0] (logged if zero); 0x08A997D0(item, &frame) with
// frame = 0x08CD4890; holder_destroy(scratch) with scratch = 0x08CBE7C8. Mode 1: same with holder copied by
// 0x08A76ABC(&slot, holder) and frame = 0x08CD48A8, then holder_destroy(slot) and holder_destroy(scratch). Other: v0 = 1.
GT_FUNCTION(0x08A99864u, Array_sort, Word, (Game &game, u32, Ptr<Object_0881E0AC_3> source, u32 mode, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, scratch, 4u);
    if (mode == 0u) {
        hArray_holder_from(game, &scratch, source);
        const Ptr<Object_08A997D0> item = scratch;
        if (item == 0u) gt_core_null_object_check(game);
        put(game, frame.at(0u), methods_08CD4890);
        sort_with_comparator(game, item, frame.at(0u));
        put(game, frame.at(0u), methods_08CBE7C8);
        return gt_core_holder_destroy(game, &scratch);
    } else if (mode == 1u) {
        GT_LOCAL(u32, slot, 0xCu);
        hArray_holder_from(game, &scratch, source);
        const Ptr<Object_08A997D0> item = scratch;
        if (item == 0u) gt_core_null_object_check(game);
        put(game, frame.at(8u), methods_08CD48A8);
        Holder_copy_3(game, address_of(slot), holder);
        sort_with_comparator(game, item, frame.at(8u));
        put(game, frame.at(8u), methods_08CD48A8);
        gt_core_holder_destroy(game, &slot);
        put(game, frame.at(8u), methods_08CBE7C8);
        return gt_core_holder_destroy(game, &scratch);
    } else {
        return 1u;
    }
}

} // namespace gt::game
