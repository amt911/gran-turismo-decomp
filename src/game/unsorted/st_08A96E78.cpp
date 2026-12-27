// Structured rewrites of functions from 08A96E78 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08A96E78u, func_08A96E78, Word, (Game &game, Ptr<Object_08A96E78> self, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 scratch = frame.at(0u);
    const s32 byte = self->f14;
    adhoc_new_integer_object(game, scratch, ~static_cast<u32>(byte));
    if (target != scratch) {
        gt_core_holder_reset(game, target, word(game, scratch));
    }
    return gt_core_holder_destroy(game, scratch);
}

// Calls 0x08B85EB8(self, text, &scratch) where text is 0x08CB22F8 if byte at arg1+0x14 is non-zero else 0x08CB2300; returns self.
GT_FUNCTION(0x08A976E0u, func_08A976E0, Word, (Game &game, Ptr<Object_08A9737C> self, Ptr<Object_08A976E0_1> a1)) {
    Frame frame(game, 0x20u);
    const Ptr<u8> text = a1->f14 != 0u ? 0x08CB22F8u : 0x08CB2300u;
    func_08B85EB8(game, pointer_cast<Object_08B85EB8>(self), text, frame.at(0u));
    return self;
}

// Calls 0x08B85EB8(self, text, &scratch) where text is 0x08CB22F8 if byte at arg1+0x14 is non-zero else 0x08CB2300; returns self.
GT_FUNCTION(0x08A97728u, func_08A97728, Word, (Game &game, Ptr<Object_08A9737C> self, Ptr<Object_08A97728_1> a1)) {
    Frame frame(game, 0x20u);
    const Ptr<u8> text = a1->f14 != 0u ? 0x08CB22F8u : 0x08CB2300u;
    func_08B85EB8(game, pointer_cast<Object_08B85EB8>(self), text, frame.at(0u));
    return self;
}

// Builds a bool object at a stack temporary with value (byte at self+0x14 == 0); if target (arg1) is not the temporary,
// resets target to it; releases the temporary.
GT_FUNCTION(0x08A97F54u, func_08A97F54, Word, (Game &game, Ptr<Object_08A97F54> self, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 scratch = frame.at(0u);
    const u32 value = self->f14 == 0u ? 1u : 0u;
    adhoc_new_bool_object(game, scratch, value);
    if (target != scratch) {
        gt_core_holder_reset(game, target, word(game, scratch));
    }
    return gt_core_holder_destroy(game, scratch);
}

// Allocates a 0x14-byte object (0x08B62344), sets vtable 0x08CD1F30, base 0x08A76AA0(+4), vtable 0x08CD22B8,
// 0x08A76AAC(+8, &source), byte +0xC = 1 and word +0x10 = 0, calls 0x08A851CC(self, object); returns self.
GT_FUNCTION(0x08A9846Cu, func_08A9846C, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08C1E594> object = static_cast<u32>(func_08B62344(game, 0x14u));
    object->f0 = 0x08CD1F30u;
    func_08A76AA0(game, object + 4u);
    object->f0 = 0x08CD22B8u;
    put(game, frame.at(0u), source);
    func_08A76AAC(game, object + 8u, frame.at(0u));
    put8(game, object + 0xCu, 1u);
    put(game, object + 0x10u, 0u);
    func_08A851CC(game, self, object);
}

// a0 = self, a1 = a list header (begin at +0x14, end at +0x18). If begin == end calls 0x08A76AA0(self, begin); else
// 0x08A76ABC(&frame, begin), 0x08C2E0AC(header+0x14, header->begin), 0x08A76ABC(self, &frame), destroy frame. Returns self.
GT_FUNCTION(0x08A99050u, func_08A99050, Void, (Game &game, u32 self, Ptr<Object_08A99050_1> header)) {
    const Ptr<Object_08A99050_record> record = address_of(header->f14);
    Frame frame(game, 0x20u);
    const Ptr<Object_08C2E0AC_1> begin = record->f0;
    const u32 end = record->f4;
    if (begin != end) {
        func_08A76ABC(game, frame.at(0u), pointer_cast<Object_08808608>(begin));
        func_08C2E0AC(game, pointer_cast<Object_08C2E0AC>(record), record->f0);
        func_08A76ABC(game, self, frame.at(0u));
        gt_core_holder_destroy(game, frame.at(0u));
    } else {
        func_08A76AA0(game, self);
    }
}

// For the list [self+0x14, self+0x18) (4-byte stride), for each cursor after the first: asks 0x08B7AD4C for a value,
// takes index value % ((cursor-begin)/4 + 1), copies element at that index into a frame slot (0x08A76ABC), resets the old
// cursor element (0x08A5BAD8) if it is not the element, resets the element if not the slot, and destroys the slot.
GT_FUNCTION(0x08A990D4u, func_08A990D4, Void, (Game &game, Ptr<Object_08A990D4> self)) {
    Frame frame(game, 0x30u);
    const u32 slot = frame.at(0u);
    const u32 end = self->f18;
    const Ptr<Object_08A990D4_begin> begin = self->f14;
    u32 cursor = begin + 4u;
    if (begin != end && end != cursor) {
        s32 stride = signed_of(cursor - begin);
        do {
            const u32 value = func_08B7AD4C(game);
            const s32 divisor = (stride >> 2) + 1;
            const u32 index_offset = static_cast<u32>(remainder(signed_of(value), divisor)) * 4u;
            const Ptr<Object_08A990D4_element> element = begin + index_offset;
            stride += 4;
            func_08A76ABC(game, slot, cursor);
            if (element != cursor) {
                gt_core_holder_reset(game, cursor, element->f0);
            }
            cursor += 4u;
            if (element != slot) {
                gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(element), word(game, slot));
            }
            gt_core_holder_destroy(game, slot);
        } while (end != cursor);
    }
}

// a0 = out, a2 = flag. When flag is 0: 0x08A98674(&temp) fills temp; a zero temp[0] logs 0x08CB23CC; 0x08A9846C(&temp[1], temp[0]);
// if out != &temp[1] resets out to temp[1]; destroys temp[1] and temp[0]. Non-zero flag returns at once, v0 untouched.
GT_FUNCTION(0x08A9932Cu, func_08A9932C, Void, (Game &game, u32 out, Ptr<Object_0881E0AC_3> a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 scratch = frame.at(0u);
    if (a2 != 0u) return;
    func_08A98674(game, scratch, a1);
    const u32 owner = word(game, scratch);
    if (owner == 0u) gt_core_null_object_check(game);
    func_08A9846C(game, frame.at(4u), owner);
    if (out != frame.at(4u)) {
        gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    }
    gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, scratch);
}

// a2 = mode, a3 = holder. Mode 0: 0x08A98674(&scratch); item = scratch[0] (logged if zero); 0x08A997D0(item, &frame) with
// frame = 0x08CD4890; holder_destroy(scratch) with scratch = 0x08CBE7C8. Mode 1: same with holder copied by
// 0x08A76ABC(&slot, holder) and frame = 0x08CD48A8, then holder_destroy(slot) and holder_destroy(scratch). Other: v0 = 1.
GT_FUNCTION(0x08A99864u, Array_sort, Word, (Game &game, u32, Ptr<Object_0881E0AC_3> a1, u32 mode, Ptr<Object_08808608> holder)) {
    Frame frame(game, 0x30u);
    const u32 scratch = frame.at(4u);
    if (mode == 0u) {
        func_08A98674(game, scratch, a1);
        const Ptr<Object_08A997D0> item = word(game, scratch);
        if (item == 0u) gt_core_null_object_check(game);
        put(game, frame.at(0u), 0x08CD4890u);
        func_08A997D0(game, item, frame.at(0u));
        put(game, frame.at(0u), 0x08CBE7C8u);
        return gt_core_holder_destroy(game, scratch);
    } else if (mode == 1u) {
        const u32 slot = frame.at(0xCu);
        func_08A98674(game, scratch, a1);
        const Ptr<Object_08A997D0> item = word(game, scratch);
        if (item == 0u) gt_core_null_object_check(game);
        put(game, frame.at(8u), 0x08CD48A8u);
        func_08A76ABC(game, slot, holder);
        func_08A997D0(game, item, frame.at(8u));
        put(game, frame.at(8u), 0x08CD48A8u);
        gt_core_holder_destroy(game, slot);
        put(game, frame.at(8u), 0x08CBE7C8u);
        return gt_core_holder_destroy(game, scratch);
    } else {
        return 1u;
    }
}

} // namespace gt::game
