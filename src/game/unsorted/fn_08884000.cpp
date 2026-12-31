// Functions from 08884000 on, in address order.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// start_named_item_if_targeted(this, a, b, c): v0 = 0 when this[2] is null; else tail call start_named_item_once(this[3], this[2], a, b & 255, c & 255, this), v0 = a.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[2] null (v0 = 0, no tail call; the argument masks in the delay slots are dead then).
GT_FUNCTION(0x088841D0u, start_named_item_if_targeted, Word, (Game &game, Ptr<Object_0887E1B0> self, u32 a, u32 first_byte, u32 second_byte)) {
    const Ptr<Object_0886AF24> target = self->f0.source;
    const u32 b = first_byte & 255u;
    if (target == 0u) {
        return 0u;
    }
    return start_named_item_once(game, pointer_cast<Object_0888244C>(self->f0.target), target, a, b);
}

// 0x08884208 (a0 = this): clears +0x4C / +0x50, 0x088A0BD8(this + 0x54, this + 0x130, 0, f12 = 0), 0x0889FBA0 on
// +0x130 and +0xC08, 1.0f at +0x16E8, +0x16EC's low two bits cleared with bit 2 set, -1 at +0x16F0, zeros at +0x16E0 /
// +0x16E4 / +0x16F4 / +0x16F8. Sixteen 0x26-byte rows from +0x171C (a zero byte, eighteen 0xFFFF halfwords), zeros at
// +0x40..+0x48 and four records of 0xB8 bytes from +0xDC4 (byte 1) with +0x16FC / +0x170C cleared each time. v0 ends as
// the walked pointer this + 0x2E0.
GT_FUNCTION(0x08884208u, reset_records_returning_pointer, Word, (Game &game, Ptr<Object_08884208> self)) {
    GT_FRAME(0x10u);
    const u32 list = self + 0x130u;
    self->f4C = 0u;
    self->f50 = 0u;
    reset_blend_from_source(game, address_of(self->blend), list, 0u, 0.0f);
    reset_records(game, list);
    reset_records(game, address_of(self->records));
    self->f16E8 = 1.0f;
    self->f16EC = (self->f16EC & ~3u) | 4u;
    self->f16F0 = 0xFFFFFFFFu;
    self->f16E0 = 0u;
    self->f16E4 = 0u;
    self->f16F4 = 0u;
    self->f16F8 = 0u;
    for (u32 row = 0u; row < 0x10u; ++row) {
        const Ptr<Object_08884208_base> base = address_of(self->row_records[row]);
        base->f0 = 0u;
        for (u32 index = 0u; index < 0x12u; ++index) base->f2[index] = 0xFFFFu;
    }
    for (u32 index = 0u; index < 3u; ++index) self->f40[index] = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        put8(game, self + 0xDC4u + index * 0xB8u, 1u);
        self->f16FC[index] = 0u;
        self->f170C[index] = 0u;
    }
    return self + 0x2E0u;
}

GT_FUNCTION(0x08884720u, reset_state_fields, Word, (Game &game, Ptr<Object_0886AAA4_1> self)) {
    const u32 answer = self->flags;
    self->target = 0x89u;
    const u32 answer_2 = (answer & ~6u) | 9u;
    self->flags = answer_2;
    put16(game, self + 0x12u, 0u);
    return answer_2;
}

GT_FUNCTION(0x08884740u, func_08884740, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF428;
    operator_delete(game, self);
}

GT_FUNCTION(0x08884750u, func_08884750, Void, (Game &)) {
}

// 0x08884A94: 0x0887E1E0(a0), the vtable 0x08CC16C0 at +0, then a tail call of 0x08884720(a0).
GT_FUNCTION(0x08884A94u, Class_08CC16C0_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    *self = methods_08CC16C0;
    frame.close();
    return reset_state_fields(game, self + 0u);
}

// func_XXXXXXXX (call_vtable_tail): see call_vtable_tail (callee, vtable, target).
GT_FUNCTION(0x08884AC8u, Class_08CC16C0_construct_2, Void, (Game &game, Ptr<u32> self)) {
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x0887E1E0u, {self});
        *self = methods_08CC16C0;
    }
    reset_state_fields(game, pointer_cast<Object_0886AAA4_1>(self));
}

GT_FUNCTION(0x08884AFCu, func_08884AFC, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

// store_vtable rows
GT_FUNCTION(0x08884B0Cu, func_08884B0C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF428;
    return methods_08CBF428;
}

// Copies the word at +0x16C of the source to the destination.
GT_FUNCTION(0x08884B80u, func_08884B80, Word, (Game &game, Ptr<Object_08884B80> self, Ptr<Object_08884B80_1> object)) {
    const u32 value = object->f16C;
    self->f0 = value;
    return value;
}

// Copies the float at +0x168 of the source to the destination.
GT_FUNCTION(0x08884B8Cu, func_08884B8C, Float, (Game &game, Ptr<float> destination, Ptr<Object_08884B8C_1> object)) {
    const float value = object->f168;
    *destination = value;
    return value;
}

GT_FUNCTION(0x08884B98u, release_held_object_via_virtual, Void, (Game &game, Ptr<Object_088737EC> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08884B98_object> object = bits(self->f48.f0);
    if (object != 0u) {
        call_pointer(game, object->method_table->f8, {object});
        self->f48.f0 = 0.0f;
    }
}

// Bit test in a table at self + 0x198: for a1 (signed) in [0, 0x400), returns bit (a1 & 31) of the word at
// self + 0x198 + 4*(a1 >> 5); otherwise 0. v1 = (a1 < 0x400) signed on every path.
GT_FUNCTION(0x08884D6Cu, is_flag_set, Word, (Game &game, Ptr<Object_088737EC> self, s32 index)) {
    const bool small = index < 0x400;
    if (index < 0 || !small) return 0u;
    const Ptr<u32> slot = address_of(self->flag_bits[static_cast<s32>((static_cast<u32>(index))) >> 5u]);
    return static_cast<u32>(static_cast<s32>(*slot) >> (static_cast<u32>(index) & 31u)) & 1u;
}

GT_FUNCTION(0x08884DA0u, fill_all_flags, Void, (Game &game, Ptr<Object_088737EC> owner, u32 fill_flag)) {
    const Ptr<Object_08884DA0_base> base = owner + 0x198u;
    if ((fill_flag & 0xFFu) != 0u) {
        for (u32 index = 0u; index < 0x1Fu; ++index) base->flag_bitmaps[index].flags = 0xFFFFFFFFu;
        base->f7C = 0xFFFFFFFFu;
    } else {
        for (u32 index = 0u; index < 0x20u; ++index) base->flag_bitmaps[index].flags = 0u;
    }
}

GT_FUNCTION(0x08884EE8u, func_08884EE8, Word, (Game &game, u32 size)) {
    return allocate_with_retry(game, size);
}

GT_FUNCTION(0x08884EF0u, func_08884EF0, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

GT_FUNCTION(0x08884FF4u, wait_for_global_object_ready, Void, (Game &game, Ptr<Object_088737EC>, Ptr<Object_0886A9C0> entity)) {
    GT_FRAME(0x10u);
    const u32 key = get_child_checked(game, entity, 5u);
    if (key != 0u) {
        const Ptr<Object_08884FF4_object> object = func_0886F8D4(game);
        if (object != 0u)
            while (call_pointer(game, object->method_table->f8C, {object}).v0 == 0u) {
            }
    }
}

GT_FUNCTION(0x08885258u, func_08885258, Void, (Game &)) {
}

GT_FUNCTION(0x08885260u, func_08885260, Void, (Game &game, Ptr<Object_0886AAA4_1> self)) {
    clear_state_and_run_scripts(game, pointer_cast<Object_088737EC>(self->target));
}

GT_FUNCTION(0x08885268u, func_08885268, Word, (Game &game, Ptr<Object_0886AAA4_1> self)) {
    const Ptr<Object_088737EC> inner = pointer_cast<Object_088737EC>(self->target);
    return word(game, inner + 72u);
}

// Field 0x4Cu of the object at +0xC.
GT_FUNCTION(0x08885274u, func_08885274, Word, (Game &game, Ptr<Object_08885274> self)) {
    const Ptr<Object_08885274_object> object = self->fC;
    return object->f4C;
}

GT_FUNCTION(0x08885280u, func_08885280, Void, (Game &)) {
}

GT_FUNCTION(0x08885288u, func_08885288, Void, (Game &game, Ptr<Object_0886AAA4_1> self, u32 enabled)) {
    const Ptr<Object_088737EC> inner = pointer_cast<Object_088737EC>(self->target);
    const u32 enabled_byte = enabled & 0xFFu;
    const u32 answer = ((word(game, inner + 0x78u) & ~(1u << 14u)) | (((enabled_byte) & 1u) << 14u));
    put(game, inner + 0x78u, answer);
}

GT_FUNCTION(0x088852A0u, func_088852A0, Void, (Game &game, Ptr<Object_088852A0> self, u32 value, Ptr<u8> destination)) {
    set_named_entry_enabled(game, self->named_entry, value, destination);
}

GT_FUNCTION(0x088852A8u, func_088852A8, Word, (Game &game, Ptr<Object_088852A8> self, u32 value)) {
    const Ptr<Object_088852A8_result> inner = self->inner;
    inner->f74 = value;
    return self->inner;
}

GT_FUNCTION(0x088852B4u, func_088852B4, Void, (Game &game, Ptr<Object_0886AAA4_1> self, u32 extra)) {
    set_frame_number(game, pointer_cast<Object_088737EC>(self->target), extra);
}

GT_FUNCTION(0x088852BCu, func_088852BC, Void, (Game &game, Ptr<Object_088852BC> self, u32 index)) {
    select_one_or_all_flags(game, self->flags, index);
}

GT_FUNCTION(0x088852C4u, func_088852C4, Void, (Game &game, Ptr<Object_088852C4> first, u32 second)) {
    (void)first;
    (void)second;
    fill_all_flags(game, first->flag_bitmap, second & 0xFFu);
}

GT_FUNCTION(0x088852D0u, func_088852D0, Void, (Game &game, Ptr<Object_088852C4> first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    set_flag_bit_2(game, first->flag_bitmap, second, third & 0xFFu);
}

// The block at word(self + 0xC) + 0x50. index < 0 clears its +0x10 and bit 0 of its flags at +0x14; otherwise index is
// stored at +0x10 and bit 0 is set. v1 = the block; v0 = the new flags word.
GT_FUNCTION(0x088852DCu, set_optional_index, Void, (Game &game, Ptr<Object_0886AAA4_1> self, u32 index)) {
    const Ptr<Object_08AF6474_2> block = self->target + 0x50u;
    u32 flags = block->flags;
    if (static_cast<s32>(index) < 0) {
        block->optional_index = 0u;
        flags &= ~1u;
    } else {
        block->optional_index = index;
        flags |= 1u;
    }
    block->flags = flags;
}

GT_FUNCTION(0x08885310u, func_08885310, Void, (Game &game, Ptr<Object_0886AAA4_1> self)) {
    wait_for_global_object_ready(game, pointer_cast<Object_088737EC>(self->target), self->f4);
}

// Field 0x40u of the object at +0xC.
GT_FUNCTION(0x0888549Cu, func_0888549C, Word, (Game &game, Ptr<Object_0888549C> self)) {
    const Ptr<Object_0888549C_object> object = self->fC;
    return object->f40;
}

GT_FUNCTION(0x08885558u, call_if_child_exists, Word, (Game &game, Ptr<Object_08885558> self)) {
    u32 result = 0u;
    u32 found = 0u;
    {
        GT_FRAME(0x10u);
        found = (result = get_child(game, self->f4, 5u));
    }
    if (found != 0u) return func_0886F8EC(game);
    return result;
}

// 0x088855A0 (self = a0): when self +0x40 is set, clears the half at +0x9A and bit 0 of the word at +0x28 of the object at
// +0x44; with the count at +0x7A positive it accumulates an AABB from 0x088854DC's output (upper bounds at +0..+8, lower ones
// at +0xC..+0x14) and fills the eight 3-float blocks from self +0x9C, counting them at +0x9A. v0 = 8 (or the +0x44 word when
// the count is not positive). The count is read again after each call to 0x088854DC.
GT_FUNCTION(0x088855A0u, compute_bounding_box_corners, Void, (Game &game, Ptr<Object_088737EC> self)) {
    GT_FRAME(0x50u);
    const Ptr<Object_088853F0_1> guard = self->container.f8[0u];
    put16(game, self + 0x9Au, 0u);
    if (guard == 0u) {
        return;
    }
    const Ptr<Object_08AF7FF8_1> config = bits(self->container.fC);
    config->flags &= ~1u;
    const s32 count = s16_at(game, self + 0x7Au);
    if (count <= 0) {
        return;
    }
    const float minus_max = std::bit_cast<float>(0xFF7FFFFFu);
    const float plus_max = std::bit_cast<float>(0x7F7FFFFFu);
    config->flags |= 1u;
    put_float(game, frame.at(8u), minus_max);
    put_float(game, frame.at(0x14u), plus_max);
    put_float(game, frame.at(0u), minus_max);
    put_float(game, frame.at(4u), minus_max);
    put_float(game, frame.at(0xCu), plus_max);
    put_float(game, frame.at(0x10u), plus_max);
    for (u32 index = 0u; static_cast<s32>(index) < s16_at(game, self + 0x7Au); ++index) {
        const u32 accepted = copy_listed_entry_words(game, self, frame.at(0x18u), index);
        if (accepted == 0u) continue;
        for (u32 i = 0u; i < 3u; ++i) {
            const float source = float_at(game, frame.at(0x18u) + i * 4u);
            const float above = source + 1.2f;
            const float below = source - 1.2f;
            const float upper = float_at(game, frame.at(0u) + i * 4u);
            const float lower = float_at(game, frame.at(0xCu) + i * 4u);
            put_float(game, frame.at(0u) + i * 4u, above <= upper ? upper : above);
            put_float(game, frame.at(0xCu) + i * 4u, lower <= below ? lower : below);
        }
    }
    const float upper_x = float_at(game, frame.at(0u));
    const float upper_y = float_at(game, frame.at(4u));
    const float upper_z = float_at(game, frame.at(8u));
    const float lower_x = float_at(game, frame.at(0xCu));
    const float lower_y = float_at(game, frame.at(0x10u));
    const float lower_z = float_at(game, frame.at(0x14u));
    for (u32 outer = 0u; outer < 2u; ++outer) {
        for (u32 inner = 0u; inner < 2u; ++inner) {
            for (u32 pick = 0u; pick < 2u; ++pick) {
                const Ptr<Vector3> block = self + 0x9Cu + outer * 0x30u + inner * 0x18u + pick * 0xCu;
                block->x = outer != 0u ? lower_x : upper_x;
                block->y = inner != 0u ? lower_y : upper_y;
                block->z = pick != 0u ? lower_z : upper_z;
                put16(game, self + 0x9Au, u16_at(game, self + 0x9Au) + 1u);
            }
        }
    }
}

GT_FUNCTION(0x0888598Cu, func_0888598C, Void, (Game &game, Ptr<Object_0888598C> self)) {
    detach_and_release_archive(game, self->archive);
}

// With a listener: when `first_value` is set, reports `self` (through a stack slot) to it; when `report` is set, then reports to it every
// item of `self` whose flag 4 at +0x2E is clear. The count and the item order come from the object at self+0x48, or else from self+0x40.
GT_FUNCTION(0x08885F78u, report_items_to_listener, Void, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_08885F78_1> listener, u32 first_value, u32 report)) {
    GT_FRAME(0x40u);
    if (listener == 0u) return;
    const bool has_object = bits(self->f48.f0) != 0u;
    const Ptr<Object_08BA6614> temp_slot = has_object ? frame.at(4u) : frame.at(0xCu);
    const Ptr<Object_08BA6BA4> item_slot = has_object ? frame.at(0u) : frame.at(8u);
    GT_LOCAL(Object_08BA6BA4_1, counter_slot, 0x10u);
    Ptr<Object_08885F78_1> second_argument = listener;  // still in a1 when the count method is called
    if (first_value != 0u) {
        temp_slot->source = self;
        const Ptr<Object_08BA61DC> value = create_owner_record(game, temp_slot);
        second_argument = call_address(game, 0x08AF1DC8u, {listener, value, first_value}).a1;
    }
    if (report == 0u) return;
    u32 count = 0u;
    const Ptr<Object_08884B98_object> object = bits(self->f48.f0);
    if (object != 0u) {
        count = call_virtual(game, object, 0x48u, {object, second_argument}).v0;
    } else {
        const Ptr<Object_088853F0_1> container = self->container.f8[0u];
        if (container != 0u) count = container->entry_count;
    }
    if (static_cast<s32>(count) <= 0) return;
    counter_slot.f0 = 0u;
    u32 counter = 0u;
    for (;;) {
        u32 index = counter;
        const Ptr<Object_08884B98_object> mapper = bits(self->f48.f0);
        if (mapper != 0u) index = call_virtual(game, mapper, 0x4Cu, {mapper, index, index}).v0;
        const Ptr<Object_08AF8CAC> entry = word(game, self->container.f8[0u] + 0x30u) + index * 0x30u;
        if (entry != 0u && (entry->flags & 4u) == 0u) {
            item_slot->f0 = self;
            const Ptr<Object_08BA60BC> answer = create_owner_record_with_value(game, item_slot, &counter_slot);
            func_08AF1DC8(game, listener, answer, report);
        }
        counter = counter_slot.f0 + 1u;
        counter_slot.f0 = counter;
        if (static_cast<s32>(counter) >= static_cast<s32>(count)) return;
    }
}

// 0x0888619C (a0 = object, a1 = handler table, a2 = key, a3 = entity): refresh the object from the entity's records when both
// object words +0x40 / +0x44 are set. Pending bit 12 of +0x78 is cleared after the 0x0886B120 / 0x0886BAEC checks; the record
// with tag 3 must have bit 3 of its +4 word; the tag 4 record updates 0x08B4E9E0; the tag 5 record picks the slot (object +0x2B0 +
// 6 * index) whose two halfwords are filled from the controller's string table (0x08CDD048..0x08CDD050) the first time, and
// whose positions (object +0x174 .. +0x180) are read back; then the object's flags are cleared, its transform rebuilt and the
// three handlers of the tag 3 record (+0, +4 bits) called.
GT_FUNCTION(0x0888619Cu, refresh_from_entity_records, Void, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_0888619C_1> handlers, u32 key, Ptr<Object_0886A9C0> entity)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08885790_1, local_0, 0u);
    GT_LOCAL(Object_088854DC_1, local_C, 0xCu);
    if (self->container.f8[0u] == 0u) return;
    if (bits(self->container.fC) == 0u) return;
    if (((word(game, self + 0x78u) >> 12) & 1u) != 0u) {
        if (func_0886B120(game, key) != 0u) return;
        if (func_0886BAEC(game, key) != 0u) return;
        put(game, self + 0x78u, word(game, self + 0x78u) & ~(1u << 12));
    }
    const Ptr<Object_0888619C_record3> record3 = get_child(game, pointer_cast<Object_0886A9A0>(entity), 3u);
    if (record3 == 0u) return;
    const Ptr<Object_0888619C_state> state = address_of(record3->state);
    if (((state->secondary_flags >> 3) & 1u) == 0u) return;
    const u32 record4 = get_child(game, pointer_cast<Object_0886A9A0>(entity), 4u);
    func_08B4E648(game, self);
    if (record4 != 0u) {
        const Ptr<u32> value = func_088703AC(game, record4);
        copy_sixteen_words(game, pointer_cast<u32>(self), value);
    }
    const u32 record5 = get_child(game, pointer_cast<Object_0886A9A0>(entity), 5u);
    if (record5 != 0u) {
        if (bits(self->f48.f0) != 0u) wait_for_global_object_ready(game, self, entity);
        else func_0886F8CC(game);  // a1 = entity: the beqz's delay slot sets it on both paths
        const u32 resolver = func_0886F8D4(game);
        if (resolver != 0u) {
            const u32 index = func_0886F8DC(game);
            const u32 chooser = func_0886F8D4(game);
            const Ptr<Object_0888619C_halves> halves = address_of(self->halves[index]);
            if (self->halves[index].f0 == 0u && chooser != 0u) {
                self->halves[index].f0 = 1u;
                const u32 count = call_virtual(game, chooser, 0x40u, {chooser}).v0;
                const u32 method = static_cast<s32>(count) > 0 ? 0x54u : 0x60u;
                bool run = static_cast<s32>(count) > 0;
                if (!run) run = static_cast<s32>(call_virtual(game, chooser, 0x44u, {chooser}).v0) > 0;
                if (run) {
                    Ptr<u32> cursor = table_entity_records;
                    u32 target = halves;
                    for (;;) {
                        const Ptr<s8> text = *cursor;
                        ++cursor;
                        if (text == 0u) break;
                        if (*text == 0) break;
                        const u32 result = call_virtual(game, chooser, method, {chooser, text}).v0;
                        put16(game, target + 2u, static_cast<u16>(result));
                        target += 2u;
                        if (cursor == data_entity_records_end) break;
                    }
                }
            }
            const s32 first = s16(halves->f2[0u]);
            if (first >= 0) {
                const Ptr<Object_0888619C_point> point = call_virtual(game, resolver, 0xC4u, {resolver, 0u, static_cast<u32>(first)}).v0;
                put(game, self + 0x174u, point->f0);
                put(game, self + 0x178u, point->f4);
            }
            const s32 second = halves->f4;
            if (second >= 0) {
                const Ptr<Object_0888619C_point_v2> point = call_virtual(game, resolver, 0xC4u, {resolver, 0u, static_cast<u32>(second)}).v0;
                put(game, self + 0x17Cu, point->f0);
                put(game, self + 0x180u, point->f4);
            }
        }
    }
    compute_bounding_box_corners(game, self);
    get_transformed_point(game, self, &local_0);
    put(game, self + 0x78u, word(game, self + 0x78u) & ~(1u << 15));
    const Ptr<Object_08AF6474_2> block = self + 0x50u;
    block->flags &= ~2u;
    if (s16_at(game, self + 0x7Au) > 0) {
        copy_listed_entry_words(game, self, &local_C, 0u);
        const float x = float_of(local_C.x);
        const float y = float_of(local_C.y);
        const float z = float_of(local_C.z);
        block->flags |= 2u;
        block->z = z;
        block->x = x;
        block->y = y;
    }
    func_08884FE4(game, self);
    const u32 flags = state->flags;
    const u32 mask = state->secondary_flags;
    const u32 high = flags & 0xFFFFEFFAu;
    const u32 low = flags & 0x1005u;
    if ((mask & 1u) != 0u) report_items_to_listener(game, self, handlers->handler_1, high, low);
    if (((state->secondary_flags >> 1) & 1u) != 0u) {
        report_items_to_listener(game, self, handlers->f8, state->flags, 0u);
    }
    if (((state->secondary_flags >> 2) & 1u) != 0u) report_items_to_listener(game, self, handlers->handler_3, high, low);
}

GT_FUNCTION(0x08886A60u, Class_08CC16E8_construct, Void, (Game &game, Ptr<Object_0886AAA4_1> self)) {
    GT_FRAME(0x10u);
    func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    self->method_table = pointer_cast<Object_0886AAA4_table>(methods_08CC16E8);
    const Ptr<Object_088737EC> block = static_cast<u32>(operator_new(game, 0x320u));
    construct_subobject_block(game, block);
    self->target = pointer_cast<Object_08880D70>(block);
}

// Class_08CC16E8_construct_2 (a0 = object): func_0887E1E0(object) sets the base vtable, 0x08CC16E8 replaces it, operator_new(0x320)
// allocates an 0x320-byte sub-object initialised by construct_subobject_block, and it is kept at +0xC; v0 is that call's.
GT_FUNCTION(0x08886AB0u, Class_08CC16E8_construct_2, Word, (Game &game, Ptr<Object_0886AAA4_1> self)) {
    GT_FRAME(0x10u);
    func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    self->method_table = pointer_cast<Object_0886AAA4_table>(methods_08CC16E8);
    const Ptr<Object_088737EC> block = static_cast<u32>(operator_new(game, 0x320u));
    const u32 result = construct_subobject_block(game, block);
    self->target = pointer_cast<Object_08880D70>(block);
    return result;
}

// 0x08886B00 (a0 = object, a1 = source, a2 = text): with bit 0 of *(*(object+0x68)+0x26) clear, assigns the text to the
// string at object+0x184 and splits it at the first ':' and the first '%' into three byte buffers in the frame (before
// the ':', between '%' and the ':', and the rest). A text equal to 0x08CA06C0 formats the last buffer through
// 08B37640 into the frame string at +0x100 and, when 0886AF64(source) is set, a variant into +0x180; a text equal to
// 0x08CA0700 copies the buffer through 08B7BB6C; anything else keeps the source text itself. The record
// *(object+0x68) gets bit 0x10000 set, 0886B0A4 / 0886B0C8 fill its +8 / +4, the chosen name (and the variant) fill
// +0xC (+0x10) with the mode byte at +0x24, then 08BA7404, object+0x188 = the middle buffer, 0886BC14 and 08885994.
// v0 = 1, or 0 when the flag was set.
GT_FUNCTION(0x08886B00u, set_source_from_text, Word, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_0886AF24> source, Ptr<u8> text)) {
    GT_FRAME(0x230u);
    const Ptr<Object_08BA7404> holder = self + 0x68u;

    if ((u16_at(game, self->second_node.f8[0u] + 0x26u) & 1u) != 0u) {
        return 0u;
    }
    const u32 length = gt_libc_strlen(game, text);
    assign_chars_2(game, self + 0x184u, text, length);
    put8(game, frame.at(0x40u), 0u);
    put8(game, frame.at(0x20u), 0u);
    put8(game, frame.at(0u), 0u);

    u32 start = 0u;               // fp
    u32 rest = 0u;                // s1: zero on the empty-text path
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(*text))) != 0u) {
        u32 colon = 0xFFFFFFFFu;    // s1
        u32 percent = 0xFFFFFFFFu;  // s3
        u32 index = 0u;             // s0
        u32 tail = 0u;              // s6: zeroed by every turn of the loop, the last included
        u32 c = static_cast<u32>(static_cast<s32>(static_cast<s8>(*text)));
        for (;;) {
            if (c == 0x3Au) {
                colon = index;
            } else if (c == 0x25u) {
                percent = index;
            }
            index += 1u;
            c = static_cast<u32>(static_cast<s32>(static_cast<s8>(text[index])));
            if (c == 0u) break;
        }
        if (colon != 0xFFFFFFFFu) {
            gt_libc_memcpy(game, frame.at(0u), text, colon);
            start = colon + 1u;
            put8(game, frame.at(0u) + colon, 0u);
            tail = start;
        }
        rest = index - tail;
        if (percent != 0xFFFFFFFFu) {
            const u32 middle = index - percent - 1u;
            gt_libc_memcpy(game, frame.at(0x20u), address_of(text[percent + 1u]), middle);
            put8(game, frame.at(0x20u) + middle, 0u);
            rest = percent - tail;
        }
    }
    gt_libc_memcpy(game, frame.at(0x40u), address_of(text[start]), rest);
    put8(game, frame.at(0x40u) + rest, 0u);

    Ptr<u8> chosen = text;  // s2
    Ptr<u8> variant = 0u;   // s3
    if (gt_libc_strcmp(game, frame.at(0u), text_08CA06C0) == 0u) {
        // "/character/%s" — the callee's saved a3 / t0-t3 are the original's leftovers from the strcmp above and the
        // format takes a single argument, so nothing reads them.
        gt_libc_sprintf(game, frame.at(0x100u), text_08CA06C8, frame.at(0x40u));
        const u32 picked = func_0886AF64(game, source);
        chosen = frame.at(0x100u);
        if (picked != 0u) {
            gt_libc_sprintf(game, frame.at(0x180u), text_08CA06D8, frame.at(0x40u));
            variant = frame.at(0x180u);
        }
    } else if (gt_libc_strcmp(game, frame.at(0u), text_08CA0700) == 0u) {
        libc_strcpy(game, frame.at(0x100u), frame.at(0x40u));
        chosen = frame.at(0x100u);
    }

    const Ptr<Object_08886B00_first_record> record = holder->source_record;
    record->text_flag |= 0x00010000u;
    // The record is read before each call (the delay slot of its jal).
    const Ptr<Object_08886B00_first_record> first_record = holder->source_record;
    const u32 first = func_0886B0A4(game, source);
    first_record->f8 = first;
    const Ptr<Object_08886B00_first_record> second_record = holder->source_record;
    const u32 second = func_0886B0C8(game, source);
    second_record->f4 = second;
    const Ptr<Object_08886B00_first_record> target = holder->source_record;
    if (variant != 0u) {
        put8(game, target + 0x24u, 2u);
        const u32 variant_length = gt_libc_strlen(game, variant);
        assign_chars_2(game, address_of(target->text), variant, variant_length);
        const u32 chosen_length = gt_libc_strlen(game, chosen);
        assign_chars_2(game, target + 0x10u, chosen, chosen_length);
    } else {
        put8(game, target + 0x24u, 1u);
        const u32 chosen_length = gt_libc_strlen(game, chosen);
        assign_chars_2(game, address_of(target->text), chosen, chosen_length);
    }
    build_source_record_from_holder(game, holder);
    const u32 middle_length = gt_libc_strlen(game, frame.at(0x20u));
    assign_chars_2(game, address_of(self->string), frame.at(0x20u), middle_length);
    increment_held_first_counter(game, source);
    swap_in_ready_back_buffer(game, self, source);
    return 1u;
}

// func_08873E94 with other constants:
GT_FUNCTION(0x08886E7Cu, func_08886E7C, Word, (Game &game, Ptr<Object_0886AAA4_1> self)) {
    return reload_source_from_text(game, pointer_cast<Object_088737EC>(self->target), self->source);
}

// func_08ACF14C with other constants:
GT_FUNCTION(0x08886E98u, func_08886E98, Float, (Game &)) {
    return std::bit_cast<float>(0x3FE38E39u);
}

GT_FUNCTION(0x08886EACu, func_08886EAC, Void, (Game &)) {
}

GT_FUNCTION(0x08886EB4u, func_08886EB4, Float, (Game &)) {
    return std::bit_cast<float>(0x3DCCCCCDu);
}

GT_FUNCTION(0x08886EC8u, func_08886EC8, Float, (Game &)) {
    return std::bit_cast<float>(0x459C4000u);
}

GT_FUNCTION(0x08886F54u, func_08886F54, Word, (Game &)) {
    return 0u;
}

// Copies the three floats that virtual +0x14 of the member at +4 answers to a1.
GT_FUNCTION(0x08886F74u, Class_08CC1860_get_member_vector, Void, (Game &game, Ptr<Object_08886E88> self, Ptr<Object_08886F74_1> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08887054_1> member = self->member;
    const u32 method = member->method_table->f14;
    call_pointer(game, method, {frame.at(0x0u), member, member});
    const u32 y = word(game, frame.at(0x4u));
    const u32 z = word(game, frame.at(0x8u));
    const u32 x = word(game, frame.at(0x0u));
    out->y = y;
    out->x = x;
    out->z = z;
}

GT_FUNCTION(0x08886FC4u, func_08886FC4, Word, (Game &game, Ptr<Object_08886E88> self)) {
    return self->f8;
}

GT_FUNCTION(0x08886FE0u, func_08886FE0, Word, (Game &)) {
    return 0u;
}

// func_0890AF20 with other constants:
GT_FUNCTION(0x08886FE8u, func_08886FE8, Void, (Game &game, Ptr<Object_08886E88>, Ptr<Object_08886FE8_1> object)) {
    constexpr u32 kOne = 0x3F800000u;
    object->f8 = kOne;
    object->f0 = kOne;
    object->f4 = kOne;
}

// Writes the vector (1, 1, 1) and returns 0.
GT_FUNCTION(0x08887000u, Class_08CC1860_get_ones_vector, Word, (Game &game, Ptr<Object_08886E88>, Ptr<Vector3> out)) {
    out->z = 1.0f;
    out->x = 1.0f;
    out->y = 1.0f;
    return 0u;
}

// func_08959344 with other constants:
GT_FUNCTION(0x0888701Cu, func_0888701C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08887024u, func_08887024, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0888702Cu, func_0888702C, Void, (Game &)) {
}

GT_FUNCTION(0x08887034u, func_08887034, Void, (Game &)) {
}

GT_FUNCTION(0x0888703Cu, func_0888703C, Void, (Game &)) {
}

GT_FUNCTION(0x08887044u, func_08887044, Void, (Game &)) {
}

GT_FUNCTION(0x0888704Cu, func_0888704C, Word, (Game &)) {
    return 0u;
}

// Class_08CC1860_construct_2 with other constants:
GT_FUNCTION(0x08887054u, Class_08CC1860_construct, Word, (Game &game, Ptr<Object_08886E88> self, Ptr<Object_08887054_1> value)) {
    self->method_table = methods_08CC1860;
    self->member = value;
    self->f8 = 1u;
    self->fC = 0u;
    return 1u;
}

GT_FUNCTION(0x08887074u, Class_08CC1860_construct_2, Void, (Game &game, Ptr<Object_08886E88> self, Ptr<Object_08887054_1> found)) {
    self->method_table = methods_08CC1860;
    self->member = found;
    self->f8 = 1u;
    self->fC = 0u;
}

GT_FUNCTION(0x08887094u, func_08887094, Word, (Game &game, Ptr<Object_08887094> self, u32 index)) {
    return self->base + index * 8u;
}

GT_FUNCTION(0x088870A4u, func_088870A4, Word, (Game &game, Ptr<Object_088870A4> self)) {
    const u32 value = self->begin;
    return static_cast<u32>(static_cast<s32>(self->end - value) >> 3);
}

GT_FUNCTION(0x088870B8u, func_088870B8, Word, (Game &game, Ptr<Object_088870B8> self)) {
    return func_088870A4(game, pointer_cast<Object_088870A4>(self));
}

// Tail-calls virtual +0x28 of item `index` of the current group's list, when there is one.
GT_FUNCTION(0x088870C0u, invoke_group_item_method, Word, (Game &game, Ptr<Object_088870C0> self, u32 index)) {
    const u32 group = self->group;
    if (static_cast<s32>(group) < 0) return 0u;
    const Ptr<Object_088870C0_record> record = self + (group << 4) - (group << 2) + 0x20u;
    const Ptr<Object_088870C0_begin> begin = record->begin;
    const u32 end = record->end;
    if (!(static_cast<s32>(index) < (static_cast<s32>(end - begin) >> 3))) return 0u;
    const Ptr<Object_088870C0_object> object = begin[index].f0;
    if (object == 0u) return 0u;
    const Ptr<Object_088870C0_table> table = object->method_table;
    const u32 method = table->method;
    low_word_before(game, method);
    return call_pointer(game, method, {object, begin, group, index}).v0;
}

// Copies a reference-counted pair to *a0 and takes a reference.
GT_FUNCTION(0x0888712Cu, Class_08CC1918_get_current_group_item, Word, (Game &game, Ptr<Object_0888712C> out, Ptr<Object_0888712C_1> self, u32 index)) {
    const u32 bank = self->f54;
    const Ptr<Object_0888712C_pair_value> pair_value = self->bank_tables[bank].f0 + index * 8u;
    out->method_table = pair_value->method_table;
    const Ptr<Object_0888712C_counter> counter = pair_value->counter;
    out->counter = counter;
    if (counter != 0u) counter->reference_count += 1u;
    return out;
}

// Walks the items 0 .. count-1 of `collection` (count from virtual 0x24, items as {object, counted block} from virtual 0x28). An item whose
// `source` entry accepts it has its object's virtual 0x10 run, is handed to the global manager (0x08CFFAAC, virtual 0x1C) and released.
// `argument` is passed on to the collection and the object; `source` or `key` null does nothing.
GT_FUNCTION(0x088871DCu, submit_accepted_items, Void, (Game &game, Ptr<Object_088871DC> collection, u32 argument, u32 source, u32 key)) {
    if (source == 0u || key == 0u) return;
    GT_FRAME(0x60u);
    GT_LOCAL(u32[2], local_0, 0u);
    GT_LOCAL(u32[2], local_8, 8u);
    const u32 count = call_virtual(game, collection, 0x24u, {collection, argument, source, key}).v0;
    if (signed_of(count) <= 0) return;
    for (u32 index = 0u; index != count; ++index) {
        call_virtual(game, collection, 0x28u, {frame.at(0x10u), collection, index, key});
        bool accepted = false;
        if (word(game, frame.at(0x10u)) != 0u) {
            const u32 entry = call_virtual(game, source, 0x18u, {source, index, index, key}).v0;
            accepted = call_virtual(game, entry, 0xCu, {entry, index, index, key}).v0 != 0u &&
                       call_virtual(game, entry, 0x10u, {entry, index, index, key}).v0 != 0u;
        }
        if (accepted) {
            const u32 selected = call_virtual(game, source, 0x20u, {source, index, index, key}).v0;
            const u32 selected_other = call_virtual(game, source, 0x24u, {source, index, index, key}).v0;
            put(game, frame.at(0x28u), selected_other);
            if (selected != 0u) {
                put(game, frame.at(0x20u), 0u);
                const u32 kind = call_virtual(game, key, 0x64u, {key}).v0;
                put(game, frame.at(0x24u), index == kind ? 1u : 0u);
                const u32 holder = collection->holder;
                if (holder != 0u) {
                    call_virtual(game, holder, 0xCu, {address_of(local_8[0]), holder, index});
                    put(game, frame.at(0x20u), local_8[0]);
                    release_block(game, local_8[1]);
                }
                const u32 object = word(game, frame.at(0x10u));
                const u32 other = word(game, frame.at(0x28u));
                call_virtual(game, object, 0x10u, {object, argument, selected, other, key, word(game, frame.at(0x20u)), word(game, frame.at(0x24u))});
                const u32 manager = g_global_manager;
                local_0[0] = word(game, frame.at(0x10u));
                local_0[1] = word(game, frame.at(0x14u));
                retain_block(game, local_0[1]);
                call_virtual(game, manager, 0x1Cu, {manager, address_of(local_0[0])});
                release_block(game, local_0[1]);
            }
        }
        release_block(game, word(game, frame.at(0x14u)));
    }
}

GT_FUNCTION(0x088877D4u, func_088877D4, Void, (Game &game, Ptr<Object_08887678> container, u32 argument_value, Ptr<Object_08887678_2> source)) {
    notify_container_entries_2(game, container, argument_value, source);
}

GT_FUNCTION(0x08887F0Cu, func_08887F0C, Void, (Game &game, Ptr<Object_088870B8> container, Ptr<Object_088877DC_1> table_owner, Ptr<Object_088877DC_2> source)) {
    sync_elements_with_source(game, container, table_owner, source);
}

// Refills the vector of {word, shared holder} elements at +8 of the slot the container picks: it is resized to the
// source's count, then every element is assigned from the source's element. The third argument only goes on to func_08887F0C.
GT_FUNCTION(0x08887F14u, Class_08CC1918_refill_slot_element_list, Void, (Game &game, Ptr<Object_0888712C> self, Ptr<Object_088877DC_1> request, Ptr<Object_088877DC_2> extra)) {
    GT_FRAME(0x40u);
    func_08887F0C(game, pointer_cast<Object_088870B8>(self), request, extra);
    const Ptr<Object_08B1BE48> key = request->key;
    if (key == 0u) return;

    const Ptr<Object_08B1C2BC> container = address_of(self->container);
    update_second_word_if_given_2(game, pointer_cast<Object_08B1BE50>(container), key);
    const u32 slot_index = container->slot_index;
    set_bit_3(game, pointer_cast<Object_08B1BE50>(container), slot_index);
    const u32 count = func_088870A4(game, pointer_cast<Object_088870A4>(self));
    const Ptr<Object_08BA7D2C> elements = address_of(self->slot_element_lists[slot_index]);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    const Ptr<Object_08BA76B8_1> end = elements->end;
    const Ptr<Object_08BA7C74> begin = pointer_cast<Object_08BA7C74>(self->slot_element_lists[slot_index].begin);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    if (count < size) {
        erase_shared_holder_pair_range(game, elements, begin + count * 8u, pointer_cast<Object_08BA7D2C_2>(self->slot_element_lists[slot_index].end));
    } else {
        insert_n_shared_pairs(game, elements, self->slot_element_lists[slot_index].end, count - size, frame.at(0u));
    }
    release_block(game, word(game, frame.at(4u)));

    if (static_cast<s32>(count) <= 0) return;
    u32 index = 0u;
    do {
        const Ptr<Object_08887F14_source> source = func_08887094(game, pointer_cast<Object_08887094>(self), index);
        const u32 holder = source->holder;
        const u32 payload = source->payload;
        retain_block(game, holder);
        const Ptr<Object_08BA76B8> element = elements->begin + index * 8u;
        const u32 current = element->current;
        element->payload = payload;
        if (holder != current) {
            retain_block(game, holder);
            release_block(game, element->current);
            element->current = holder;
        }
        release_block(game, holder);
        ++index;
    } while (count != index);
}

} // namespace gt::game
