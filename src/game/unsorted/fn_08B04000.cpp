// Functions from 08B04000 on, in address order.
#include "gt/globals/08CB4.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B046B8u, func_08B046B8, Void, (Game &game, Ptr<Object_0887ACD0_1> self, float dt)) {
    step_body_simulation(game, self->body_simulation, dt);
}

// Looks the two indices up with find_tagged_list_node_by_key and, on a non-zero answer, calls one of three functions, chosen by whether `other_index` is
// negative, above `index` or neither. One index is passed as its 240-byte entry, counted from the address in the owner's first word.
GT_FUNCTION(0x08B04908u, visit_pair_node, Word, (Game &game, Ptr<Object_08B04908> holder, u32 index, u32 other_index, u32 extra)) {
    u32 target = 0u;
    u32 arguments[5] = {0u, 0u, 0u, 0u, 0u};
    bool has_fifth_argument = true;
    {
        GT_FRAME(0x20u);
        if (static_cast<s32>(other_index) < 0) {
            const u32 found = find_tagged_list_node_by_key(game, holder->tagged_list, index, other_index);
            if (found == 0u) return 0u;
            target = 0x08B046C0u;
            arguments[0] = holder->tagged_list;
            arguments[1] = holder->tagged_list->record_array.begin + index * 240u;
            arguments[2] = found;
            arguments[3] = extra;
            has_fifth_argument = false;
        } else if (static_cast<s32>(index) < static_cast<s32>(other_index)) {
            const u32 found = find_tagged_list_node_by_key(game, holder->tagged_list, index, other_index);
            if (found == 0u) return 0u;
            target = 0x08B047D0u;
            arguments[0] = holder->tagged_list;
            arguments[1] = holder->tagged_list->record_array.begin + index * 240u;
            arguments[2] = other_index;
            arguments[3] = found;
            arguments[4] = extra;
        } else {
            const u32 found = find_tagged_list_node_by_key(game, holder->tagged_list, other_index, index);
            if (found == 0u) return 0u;
            target = 0x08B03CE4u;
            arguments[0] = holder->tagged_list;
            arguments[1] = index;
            arguments[2] = holder->tagged_list->record_array.begin + other_index * 240u;
            arguments[3] = found;
            arguments[4] = extra;
        }
    }
    if (has_fifth_argument) {
        return call_address(game, target, {arguments[0], arguments[1], arguments[2], arguments[3], arguments[4]}).v0;
    } else {
        return call_address(game, target, {arguments[0], arguments[1], arguments[2], arguments[3]}).v0;
    }
}

// 0x228 (0x08B04C78, a0 = object with an element array at +0x44, a1 = an index record with a halfword at +0xEC, a2, a3):
// a negative index answers the word at +0x44 unchanged. Otherwise the entry at word(object+0x44) + 8 * halfword(a1+0xEC)
// is walked: each one with a negative halfword at +2 goes through 0x08B046C0(object, a1, entry, a2) first, a negative
// halfword at +6 ends the walk and otherwise the next entry is word(object+0x44) + 8 * it. The frame's words at +0 ...
// +0x3C are four copies of (the word already at sp+0x10, this+0x44, the entry, 0) - the original reads that slot before
// writing it, and the copies are dead but written, so they are kept. v0 = the word at +0x44, or the halfword at +6.
GT_FUNCTION(0x08B04C78u, visit_unpaired_element_nodes, Void, (Game &game, Ptr<Object_08B03CE4> self, Ptr<Object_08B04C78_1> index_record, u32 arg2)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);
    const s32 index = index_record->index;
    if (index < 0) return;
    const Ptr<Object_08B04A40_links> base = address_of(self->links);
    Ptr<Object_08B03CE4_3> stored = pointer_cast<Object_08B03CE4_3>(self->links.records);
    Ptr<Object_08B03CE4_3> current = stored + static_cast<u32>(index) * 8u;
    const u32 value = local_10;
    local_30 = value;
    local_1C = 0u;
    local_18 = current;
    local_14 = base;
    local_20 = value;
    local_24 = base;
    local_28 = current;
    local_2C = 0u;
    local_0 = value;
    local_4 = base;
    local_8 = current;
    local_C = 0u;
    local_34 = base;
    local_38 = current;
    local_3C = 0u;
    for (;;) {
        if (current == 0u) {
            return;
        }
        if (current->key < 0) visit_chain_nodes(game, self, index_record, pointer_cast<Object_08B046C0_2>(current), arg2);
        const s32 next = current->next;
        if (next < 0) {
            return;
        }
        stored = pointer_cast<Object_08B03CE4_3>(self->links.records);
        current = stored + static_cast<u32>(next) * 8u;
    }
}

// 0x08B04D5C: inner = *this (read before the call); v = func_2FFB98(self..a3); tail func_300C78(inner, v, a2, a3).
GT_FUNCTION(0x08B04D5Cu, visit_unpaired_nodes, Void, (Game &game, Ptr<Object_08B04D5C> self, u32 index, u32 third)) {
    const Ptr<Object_08B03CE4> inner = self->inner_chain;
    u32 value;
    {
        GT_FRAME(0x10u);
        value = get_element_2(game, pointer_cast<Object_08B03B98>(self), index);
    }
    visit_unpaired_element_nodes(game, inner, value, third);
}

// 0x08B053E8 (a0 = a container): 0x08B05370 on each of the lhu(+0x7E) elements of 0x200 bytes starting at +0x80 (v0 = 0).
GT_FUNCTION(0x08B053E8u, draw_all_element_lines, Void, (Game &game, Ptr<Object_088A82F8_2> self)) {
    GT_FRAME(0x10u);
    const u32 count = self->element_count;
    if (count == 0u) {
        return;
    }
    Ptr<Object_08B05370> element = address_of(self->element);
    for (u32 index = 0u;;) {
        draw_line_pairs(game, element);
        const u32 elements = self->element_count;
        index += 1u;
        if (index >= elements) {
            return;
        }
        ++element;
    }
}

GT_FUNCTION(0x08B055ECu, reset_to_unit_y, Void, (Game &game, Ptr<Vector4> self)) {
    self->y = 1.0f;
    for (const u32 offset : {0x1Cu, 0xCu, 0x8u, 0x0u, 0x10u, 0x14u, 0x18u}) put(game, self + offset, 0u);
}

// Stores the squares of two floats.
GT_FUNCTION(0x08B05618u, func_08B05618, Void, (Game &game, Ptr<Object_08B05618> self, float first, float second)) {
    const float first_squared = hot::psp_mul(first, first);
    const float second_squared = hot::psp_mul(second, second);
    self->first_squared = first_squared;
    self->second_squared = second_squared;
}

GT_FUNCTION(0x08B05788u, get_or_assign_index, Word, (Game &game, Ptr<Object_089AFA10_2> object, Ptr<Object_08AFD524> entry, u32 value)) {
    const s32 current = entry->assigned_index;
    if (current >= 0) { return static_cast<u32>(current);  }
    const u32 index = object->item_count;
    object->item_count = index + 1u;
    entry->assigned_index = index;
    put16(game, word(game, object + 0x24u) + (index << 1), value);
    const Ptr<Object_08AFEC54_1> record = object->records + index * 24u;
    record->f0.x = 0.0f;
    record->f0.y = 0.0f;
    record->f0.z = 0.0f;
    record->fC.x = 0.0f;
    record->fC.y = 0.0f;
    record->fC.z = 0.0f;
    return index;
}

// 0x08B05DC4 (a0 = this, record_count, entry_count): four vectors resized to a size derived from record_count / entry_count: after 0x08C4B740(this), 0x08C4B7A0(this + 0xC),
// 0x08C4B800(this + 0x18), 0x08C4B860(this + 0x24) and the word +0x30 = entry_count, the vector at +0 (0x70-byte elements) gets record_count + 6 elements, the
// one at +0xC (24-byte) entry_count + 2, the one at +0x18 (4-byte) record_count + 6 and the one at +0x24 (2-byte) entry_count + 2: a larger one is cut
// (erase calls 0x08C4B284 / 0x08C4B43C / 0x08C4B174 / 0x08C49930), a smaller one grown with the frame's fill block (0x08C4C0A0 /
// 0x08C4BD80 / 0x08C4BB10 / 0x08C4B8C0). The element counts come from the byte differences. v0 = the last call's result.
GT_FUNCTION(0x08B05DC4u, resize_work_arrays, Void, (Game &game, Ptr<Object_08B05DC4> self, u32 record_count, u32 entry_count)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u16, local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08C4B43C> second = address_of(self->fC);
    const Ptr<Object_089E8408_current> third = address_of(self->f18);
    const Ptr<Object_089AFA10_2> fourth = address_of(self->f24);
    func_08C4B740(game, self);
    drain_container_2(game, second);
    step_four_byte_work_vector(game, third);
    func_08C4B860(game, fourth);
    const u32 end = self->end;
    const u32 begin = self->begin;
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 4) * 0xB6DB6DB7u;
    const u32 wanted = record_count + 6u;
    self->f24.records = pointer_cast<Object_08AFEC54_1>(Ptr<Object_08B039F8_2>(entry_count));
    if (wanted < size) erase_112_byte_records(game, self, begin + wanted * 0x70u, end);
    else insert_112_byte_copies(game, self, end, wanted - size, frame.at(0x20u));
    Ptr<Object_08C4AF5C> second_end = pointer_cast<Object_08C4AF5C>(second->end);
    Ptr<Object_08C498C4> second_begin = second->begin;
    const u32 second_size = static_cast<u32>(static_cast<s32>(second_end - second_begin) >> 3) * 0xAAAAAAABu;
    const u32 second_wanted = entry_count + 2u;
    if (second_wanted < second_size) erase_24_byte_records(game, second, second_begin + second_wanted * 24u, second_end);
    else insert_24_byte_copies(game, second, second_end, second_wanted - second_size, &local_8);
    Ptr<Object_08C4B014> third_end = third->f0[1u];
    const Ptr<Object_089DCCD0_begin> third_begin = third->f0[0u];
    const u32 third_size = static_cast<u32>(static_cast<s32>(third_end - third_begin) >> 2);
    put16(game, frame.at(2u), 0u);
    put16(game, frame.at(4u), 0u);
    // The asm loaded a3 = the end word before this call (lw a3, 4(s3)), so a3 is passed too.
    if (wanted < third_size) erase_halfword_pairs(game, third, third_begin + wanted * 4u, third_end);
    else insert_four_byte_copies(game, third, third_end, wanted - third_size, frame.at(2u));
    const Ptr<Object_08C46F94_1> fourth_end = fourth->end;
    const Ptr<Object_08B00E90_base> fourth_begin = pointer_cast<Object_08B00E90_base>(fourth->begin);
    const u32 fourth_size = static_cast<u32>(static_cast<s32>(fourth_end - fourth_begin) >> 1);
    local_0 = 0u;
    // The asm loaded a3 = the end word before this call (lw a3, 4(s4)), so a3 is passed too.
    if (second_wanted < fourth_size) erase_halfword_range_2(game, fourth, fourth_begin + second_wanted * 2u, pointer_cast<u8>(fourth_end));
    else insert_halfword_copies_2(game, fourth, fourth_end, second_wanted - fourth_size, address_of(local_0));
}

// The sum of the two 0x08BBBEC4 samples, minus `weight` clamped to [-cap, cap] times `scale`.
GT_FUNCTION(0x08B05F9Cu, compute_dot_sum_minus_clamp, Float, (Game &game, Ptr<Object_08B057F0_1> self, Ptr<Object_08AFD524> object, float scale, float cap, float weight)) {
    GT_FRAME(0x20u);
    const float first = func_08BBBEC4(game, address_of(self->first_vector), address_of(object->velocity));
    const float second = func_08BBBEC4(game, address_of(self->second_vector), address_of(object->f50));
    const float sum = first + second;
    float clamped = (weight < -cap) ? -cap : weight;
    if (!(clamped < cap)) clamped = cap;
    return sum - clamped * scale;
}

// Finishes the transform `self`: converts the float at word(source+0xD8)+0x60 into the record at self+0x30, packs source+0x5C into self+0xC,
// sums the two heights, stores 1/total into both records, scales self+0x64 by it and calls 0x08B057F0 on the entry of `array` that
// bits 12..21 of word(self+0x6C) select.
GT_FUNCTION(0x08B062BCu, prepare_one_body_constraint, Void, (Game &game, Ptr<Object_08B057F0_1> self, Ptr<Object_08AFD524> source, Ptr<Object_08AFEC54_1> array)) {
    GT_FRAME(0x60u);
    const u64 converted = func_08C45E40(game, self, source->collision_shape->scale);
    const u32 converted_low = static_cast<u32>(converted);
    const Ptr<float> converted_high = static_cast<u32>(converted >> 32);
    put(game, frame.at(0xCu), converted_low);
    put(game, frame.at(0x10u), converted_high);
    put(game, frame.at(0x20u), converted_low);
    put(game, frame.at(0x24u), converted_high);
    scale_vector3_2(game, address_of(self->vector_array[2u].x), frame.at(0xCu), converted_high);
    const u64 packed = func_08C4AC84(game, self + 0xCu, source + 0x5Cu);
    const Ptr<Vector3> packed_low = static_cast<u32>(packed);
    const Ptr<Vector3> packed_high = static_cast<u32>(packed >> 32);
    put(game, frame.at(0x20u), packed_low);
    put(game, frame.at(0x24u), packed_high);
    put(game, frame.at(4u), packed_low);
    put(game, frame.at(8u), packed_high);
    multiply_matrix_by_vector(game, address_of(self->vector_array[3u].x), packed_low, packed_high);
    float total = func_08BBBEC4(game, address_of(self->vector_array[2u]), address_of(self->first_vector));
    total = total + func_08BBBEC4(game, address_of(self->vector_array[3u]), address_of(self->second_vector));
    const float scale = 1.0f / total;
    put_float(game, frame.at(0u), scale);
    scale_vector3_in_place(game, address_of(self->vector_array[2u]), frame.at(0u));
    put_float(game, frame.at(0u), scale);
    scale_vector3_in_place(game, address_of(self->vector_array[3u]), frame.at(0u));
    const float scaled = psp_mul(scale, self->f64);
    const u32 index = bit_field(self->index, 12u, 10u);
    const float length = self->length;
    self->f64 = scaled;
    add_scaled_vector_pair(game, array + index * 24u, self, length);
}

// solve_constraints_and_update_resting(a, b, c): build_and_solve_constraints(a, b, c), then update_chain_resting_flags(a, b, c).
GT_FUNCTION(0x08B07F6Cu, solve_constraints_and_update_resting, Void, (Game &game, Ptr<Object_089AFA10_2> a, Ptr<Object_08AFD994_1> b, Ptr<Object_08B059D0_2> c, float f0)) {
    {
        GT_FRAME(0x10u);
        build_and_solve_constraints(game, a, b, address_of(c->f0), f0);
    }
    update_chain_resting_flags(game, a, b, c);
}

// A debug dump of `count` records of 0x70 bytes: the pairwise sums for matching ids, then one value per record.
GT_FUNCTION(0x08B07FB4u, dump_record_coupling_matrix, Word, (Game &game, u32 records, u32 count_arg, u32, u32, u32, u32, u32, u32)) {
    const s32 count = static_cast<s32>(count_arg);
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = records;
    format_variadic_message(game, text_08CB4B14);
    Ptr<Object_08B07FB4_carried> last_carried = 0;
    if (count > 0) {
        Ptr<Object_08B07FB4_row> row = local_0;
        s32 rows = 0;
        do {
            format_variadic_message(game, data_coupling_matrix_format);
            Ptr<Object_08B07FB4_carried> column = local_0;
            s32 columns = 0;
            do {
                Ptr<Object_08B07FB4_carried> carried = column;
                u32 other = column->other_index;
                u32 own = row->f6C;
                auto distance = [&](u32 left, u32 right) {
                    const GuestResult result = call_address(game, 0x08BBBEC4u, {left, right});
                    carried = result.a1;
                    return result.f0;
                };
                ++columns;
                float total = 0.0f;
                if ((own & 0x003FF000u) == (other & 0x003FF000u)) {
                    float part = distance(row + 0x30u, column);
                    part = part + distance(row + 0x3Cu, column + 0xCu);
                    other = column->other_index;
                    own = row->f6C;
                    total = part + total;
                }
                carried = column + 0x18u;
                if (((own >> 12) & 0x3FFu) == (other >> 22)) {
                    float part = distance(row + 0x30u, column + 0x18u);
                    part = part + distance(row + 0x3Cu, column + 0x24u);
                    other = column->other_index;
                    own = row->f6C;
                    total = total + part;
                }
                carried = column;
                if ((own >> 22) == ((other >> 12) & 0x3FFu)) {
                    float part = distance(row + 0x48u, column);
                    part = part + distance(row + 0x54u, column + 0xCu);
                    total = total + part;
                }
                const u32 other_top = column->other_index >> 22;
                const u32 own_top = row->f6C >> 22;
                carried = column + 0x18u;
                u32 first_arg = row + 0x48u;
                if (own_top == other_top) {
                    float part = distance(row + 0x48u, column + 0x18u);
                    part = part + distance(row + 0x54u, column + 0x24u);
                    total = total + part;
                    first_arg = row + 0x54u;
                }
                last_carried = carried;
                const GuestResult converted = call_address(game, 0x08B70F28u, {first_arg, carried, own, other}, {total});
                ++column;
                format_variadic_message(game, text_08CB4B20, converted.a1, converted.v0, converted.v1);
            } while (count != columns);
            format_variadic_message(game, text_08CB4B28);
            ++rows;
            ++row;
        } while (count != rows);
    }
    format_variadic_message(game, text_08CB4B2C);
    if (count > 0) {
        Ptr<Object_08B07FB4_record> record = local_0;
        s32 index = 0;
        do {
            const float value = record->f64;
            ++index;
            const u32 format = index == 1 ? 0x08CB0000u : text_08CB4B20.address;
            const GuestResult converted = call_address(game, 0x08B70F28u, {format, last_carried}, {value});
            ++record;
            format_variadic_message(game, text_08CB4B20, converted.a1, converted.v0, converted.v1);
        } while (count != index);
    }
    frame.close();
    return format_variadic_message(game, text_08CB4B34);
}

} // namespace gt::game
