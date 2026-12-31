// Functions from 08870000 on, in address order.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08870210u, func_08870210, Void, (Game &)) {
}

GT_FUNCTION(0x088703ACu, func_088703AC, Word, (Game &game, Ptr<Object_088703AC> self)) {
    return self->fC;
}

GT_FUNCTION(0x088703B4u, func_088703B4, Void, (Game &game, Ptr<Object_088703B4> self, Ptr<u32> source)) {
    copy_sixteen_words(game, self->word_buffer, source);
}

GT_FUNCTION(0x088703BCu, func_088703BC, Float, (Game &game, Ptr<Object_088703BC> self)) {
    return self->inner->f84;
}

GT_FUNCTION(0x088703C8u, func_088703C8, Word, (Game &game, Ptr<Object_088703C8> self, float value)) {
    const Ptr<Object_088703C8_result> inner = self->inner;
    inner->f84 = value;
    return self->inner;
}

// 0x088703D4 (a0 = this): when |*(body+0x84)| exceeds 0.000... (asm constant 0x3A83126F), 0x08B4F174 gets the scaled value
// and 0x08B4DBC4 the stack word; the body's +0x84 word is then zeroed (the body read again after the calls, and returned).
GT_FUNCTION(0x088703D4u, apply_pending_rotation, Word, (Game &game, Ptr<Object_088703D4> self)) {
    const float epsilon = std::bit_cast<float>(0x3A83126Fu);
    const float scale = std::bit_cast<float>(0x3C8EFA35u);
    GT_FRAME(0x50u);
    Ptr<Object_08B4DBC4> body = self->body;
    const float value = body->pending_rotation;
    if (epsilon < std::fabs(value)) {
        call_pointer(game, 0x08B4F174u, {frame.at(0)}, {hot::psp_mul(value, scale)});
        premultiply_matrix3x4_in_place(game, self->body, frame.at(0));
        body = self->body;
    }
    body->pending_rotation = 0.0f;
    return body;
}

// Stores the three floats at +0x30/+0x34/+0x38 of the object that `object` holds at +0xC.
GT_FUNCTION(0x08870448u, set_held_three_floats, Void, (Game &game, Ptr<Object_08870448> object, float first, float second, float third)) {
    const Ptr<Object_08870448_holder> holder = object->holder;
    holder->f30 = first;
    holder->f34 = second;
    holder->f38 = third;
}

GT_FUNCTION(0x08870464u, func_08870464, Void, (Game &game, Ptr<Object_0886AAA4_1> self, float value)) {
    const Ptr<Object_088737EC> inner = pointer_cast<Object_088737EC>(self->target);
    inner->f28.f8[0u] = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08870470u, func_08870470, Void, (Game &game, Ptr<Object_0886AAA4_1> self, float value)) {
    const Ptr<Object_088737EC> inner = pointer_cast<Object_088737EC>(self->target);
    inner->f28.fC = value;
}

GT_FUNCTION(0x0887047Cu, func_0887047C, Void, (Game &game, Ptr<Object_0886AAA4_1> self, float value)) {
    const Ptr<Object_088737EC> inner = pointer_cast<Object_088737EC>(self->target);
    inner->container.f0 = value;
}

// Copies a vector into the object at a0+0xC (+0x30).
GT_FUNCTION(0x08870488u, set_held_vector, Void, (Game &game, Ptr<Object_08870488> self, Ptr<Object_08870488_1> in)) {
    const Ptr<Object_08870488_first> first = self->fC;
    first->x = in->x;
    const u32 y = in->y;
    const Ptr<Object_08870488_first> second = self->fC;
    second->y = y;
    const Ptr<Object_08870488_first> third = self->fC;
    third->z = in->z;
}

// 0x088704B0 (self = object, a1 = destination): reads the pointer at +0xC, copies its four floats at +0x30..+0x3C into the
// frame, and calls 0x08B4B114(destination, source, x, y, z) -- that callee builds the matrix at a1 and never writes v0,
// so v0 stays the source pointer.
GT_FUNCTION(0x088704B0u, build_transform_matrix_2, Void, (Game &game, Ptr<Object_088704B0> self, Ptr<Object_088704B0_1> destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    const Ptr<Object_088704B0_source> source = self->source;
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    const float w = source->w;
    local_0 = x;
    local_4 = y;
    local_8 = z;
    local_C = w;
    build_matrix4_from_quaternion_translation(game, address_of(destination->matrix), pointer_cast<Object_08B4B114_1>(source), x, y, z);
}

// Reads four floats of the object at self+0xC (+0x30) into a1.
GT_FUNCTION(0x088704F4u, get_held_four_floats, Void, (Game &game, Ptr<Object_088704F4> self, Ptr<Object_088704F4_1> out)) {
    const Ptr<Object_088704F4_object> object = self->fC;
    out->f0 = object->f30;
    out->f4 = object->f34;
    out->f8 = object->f38;
    out->fC = object->f3C;
}

// 0x088711E8 (a0 = this): 0x0887E1E0(this) runs, vtable 0x08CBF948 at *this, then 0x08B62344(0xC0): +0x80 / +0x84
// zero, 0x08D752A4 at +0x88, +0x8C..+0x94 cleared, 0x08D752A4 at +0x8 of the three 0xC-byte records from +0x98,
// 0x08B4E648 on the object and on +0x40, the three byte heads at +0x98 cleared. *this + 0xC = the object and +0x10 gets
// the lazily-initialised static 0x08D75368 (guard 0x08D75360, vtable 0x08CBF970). result on the already-initialised paths
// is the relocated high half 0x08D70000 the `lui` left, otherwise 0x08B64494's answer.
GT_FUNCTION(0x088711E8u, func_088711E8, Word, (Game &game, Ptr<Object_08870210> self)) {
    GT_FRAME(0x10u);
    func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    self->method_table = methods_08CBF948;
    const Ptr<Object_0886CBE8_1> object = static_cast<u32>(operator_new(game, 0xC0u));
    object->child = 0u;
    object->f84 = 0u;
    object->text = table_shared_text;
    object->f8C = 0u;
    object->angle = 0.0f;
    object->rate = 0.0f;
    for (u32 index = 0u; index < 3u; ++index) object->pending_items[index].f8 = table_shared_text;
    func_08B4E648(game, object);
    func_08B4E648(game, object + 0x40u);
    for (u32 index = 0u; index < 3u; ++index) object->pending_items[index].f0 = 0u;
    self->owner = object;
    u32 result = 0x08D70000u;
    if (g_static_object_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_object_is_ready))) != 0u) {
        g_static_object_methods = methods_08CBF970;
        result = static_cast<u32>(cxa_guard_release(game, &g_static_object_is_ready));
    }
    self->f10 = &g_static_object_methods;
    return result;
}

GT_FUNCTION(0x088712F4u, func_088712F4, Void, (Game &)) {
}

// start_value_transition with other constants:
GT_FUNCTION(0x088712FCu, start_third_value_transition, Word, (Game &game, Ptr<Object_088712FC> object, float value, float second, float third)) {
    const Ptr<Object_088712FC_base> record = address_of(object->fC->f4C);
    const float current = record->current_value;
    record->fC = 0u;
    record->start_value = current;
    record->f1C = third;
    record->target_value = value;
    record->f14 = second;
    if (second <= third) record->current_value = value;
    const u32 flags = record->flags | 3u;
    record->flags = flags;
    return flags;
}

// Sets a track's state depending on whether f15 is below f14: restart from f12 or stop at f13.
GT_FUNCTION(0x088714BCu, restart_first_value_transition, Void, (Game &game, Ptr<Object_088714BC> self, float start, float value, float end, float limit)) {
    const bool running = limit < end;
    const Ptr<Object_088714BC_again> track = address_of(self->fC->f4);
    const u32 flags = track->flags;
    track->start_value = running ? start : value;
    track->fC = 0u;
    const u32 first = bits(track->start_value);
    const u32 second = track->fC;
    track->flags = flags & ~3u;
    bits(track->target_value) = first;
    bits(track->f14) = second;
    bits(track->current_value) = first;
    bits(track->f1C) = second;
    if (running) {
        const Ptr<Object_088714BC_again> again = address_of(self->fC->f4);
        const u32 new_flags = again->flags;
        const float current = again->current_value;
        again->f1C = limit;
        again->flags = new_flags | 3u;
        again->start_value = current;
        again->target_value = value;
        again->f14 = end;
        again->fC = 0u;
    }
}

// The record is at +4 of the object that `object` holds at +0xC. When third < second: the float at +0x18 goes to +8 and 0 to +0xC, `third`, `value`
// and `second` are stored at +0x1C, +0x10 and +0x14, and the low two bits of the word at +0x20 are set. Otherwise: `value` at +8, 0 at +0xC, the low
// two bits of the word at +0x20 are cleared, and the words at +8 and +0xC are copied to +0x10/+0x14 and +0x18/+0x1C.
GT_FUNCTION(0x08871568u, set_first_value_transition, Void, (Game &game, Ptr<Object_08871568> object, float value, float second, float third)) {
    const Ptr<Object_08871568_record> record = address_of(object->fC->f4);
    const u32 flags = record->flags;
    if (third < second) {
        const float current = record->current_value;
        record->f1C = third;
        record->target_value = value;
        record->f14 = second;
        record->flags = flags | 3u;
        record->start_value = current;
        record->fC = 0u;
        return;
    }
    record->start_value = value;
    const u32 cleared_flags = (flags >> 2) << 2;
    record->fC = 0u;
    const u32 low = bits(record->start_value);
    const u32 high = record->fC;
    record->flags = cleared_flags;
    bits(record->target_value) = low;
    bits(record->f14) = high;
    bits(record->current_value) = low;
    bits(record->f1C) = high;
}

GT_FUNCTION(0x088715D8u, start_second_value_transition, Word, (Game &game, Ptr<Object_088715D8> object, float value, float second, float third)) {
    const Ptr<Object_088715D8_base> record = address_of(object->base_owner->f28);
    const float current = record->current_value;
    record->fC = 0u;
    record->start_value = current;
    record->f1C = third;
    record->target_value = value;
    record->f14 = second;
    if (second <= third) record->current_value = value;
    const u32 flags = record->flags | 3u;
    record->flags = flags;
    return flags;
}

GT_FUNCTION(0x08871794u, func_08871794, Word, (Game &game, Ptr<Object_08871338> self)) {
    GT_FRAME(0x20u);
    func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    self->method_table = methods_08CBF9A0;
    const Ptr<Object_088713A4_bound_holder> holder = static_cast<u32>(operator_new(game, 0x70u));
    holder->child = 0u;
    holder->first_part.f0 = float_of(0x3F800000u);
    const Ptr<Object_08871794_a2> first_entry = address_of(holder->first_part);
    const u32 first_flags = first_entry->flags;
    first_entry->f8 = 0u;
    first_entry->fC = 0u;
    first_entry->flags = first_flags & ~7u;
    first_entry->f18 = 0.0f;
    first_entry->f1C = 0u;
    first_entry->f10 = 0u;
    first_entry->f14 = 0u;
    first_entry->f4 = float_of(0x40000000u);
    holder->second_part.f0 = 0.0f;
    const Ptr<Object_08871794_a1> second_entry = address_of(holder->second_part);
    const u32 second_flags = second_entry->flags;
    second_entry->f8 = 0u;
    second_entry->fC = 0u;
    second_entry->flags = second_flags & ~7u;
    second_entry->f18 = 0.0f;
    second_entry->f10 = 0u;
    second_entry->f1C = 0u;
    second_entry->f14 = 0u;
    second_entry->f4 = float_of(0x3F800000u);
    holder->third_part.f0 = 0.0f;
    const Ptr<Object_08871794_a3> third_entry = address_of(holder->third_part);
    const u32 third_flags = third_entry->flags;
    third_entry->f8 = 0u;
    third_entry->fC = 0u;
    third_entry->f4 = float_of(0x3F800000u);
    third_entry->f18 = 0.0f;
    third_entry->f1C = 0u;
    third_entry->flags = third_flags & ~7u;
    third_entry->f10 = 0u;
    third_entry->f14 = 0u;
    first_entry->flags |= 4u;
    self->bound_holder = holder;
    u32 result = static_cast<u32>(g_shared_object_is_ready);
    if (result == 0u) {
        result = static_cast<u32>(cxa_guard_acquire(game, &g_shared_object_is_ready));
        if (result != 0u) {
            g_shared_object_methods = methods_08CBF9C8;
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_shared_object_is_ready)));
        }
    }
    self->shared_object = &g_shared_object_methods;
    return result;
}

// Copy the three floats at source into the block at self+0x5C (offsets 0x18, 0x1C, 0x20; f0 gets the third).
GT_FUNCTION(0x088723B8u, set_block_vector, Void, (Game &game, Ptr<Object_088723B8> self, Ptr<Vector3> source)) {
    const Ptr<Object_088723B8_block> block = self->block;
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    const Ptr<Object_088723B8_base> base = address_of(block->vector);
    base->x = bits_of(x);
    base->z = bits_of(z);
    base->y = bits_of(y);
}

GT_FUNCTION(0x088723DCu, func_088723DC, Void, (Game &game, Ptr<Object_088723DC> self, u32 value)) {
    const Ptr<Object_088723DC_inner> inner = self->inner;
    inner->f10 = value;
}

GT_FUNCTION(0x088723E8u, func_088723E8, Word, (Game &game, Ptr<Object_088723E8> self)) {
    return self->f5C + 8u;
}

// Forwards the members at +0x5C and +8 and the address of +0xC.
GT_FUNCTION(0x08872470u, func_08872470, Void, (Game &game, Ptr<Object_08872470> self)) {
    const Ptr<Object_0886AF24> second = self->f8;
    const Ptr<Object_088723F4> first = self->f5C;
    refresh_matrix_from_path(game, first, second);
}

// Class_08CBFA00_build_view_matrix(out, obj): out = the matrix Class_08CD72C0_build_look_at_from_fields builds from obj + 12; when bits 0 and 1 of the word at obj[23]'s +0x100 are both set it is
// multiplied (multiply_matrix4) by the matrix at obj[23] + 0x130 and copied (copy_matrix4_vfpu) to out. v0 = out.
// Branches the routes do not take (checked against the asm by hand): the multiplying path (both bits set): the matrix is built in the frame (+0), the
// product goes to +0x40, a2 = obj[23] + 0x130 is loaded after the first call and added in the delay slot of the second, the copy gets (out, frame + 0x40) and
// the function leaves through the `j` with v0 = out. The routes only reach the single call with the destination `out`.
GT_FUNCTION(0x08872484u, Class_08CBFA00_build_view_matrix, Word, (Game &game, Ptr<Object_08872150> out, Ptr<Object_0886F0E0> obj)) {
    GT_FRAME(0x90u);
    const u32 flags = obj->f5C->f100;
    if ((flags & 1u) != 0u && ((flags >> 1) & 1u) != 0u) {
        (void)Class_08CD72C0_build_look_at_from_fields(game, frame.at(0u), address_of(obj->view_matrix));
        const u32 basis = obj->f5C + 0x130u;
        (void)multiply_matrix4(game, frame.at(0x40u), frame.at(0u), basis);
        (void)copy_matrix4_vfpu(game, out, frame.at(0x40u));
    } else {
        (void)Class_08CD72C0_build_look_at_from_fields(game, pointer_cast<Object_08872548_1>(out), address_of(obj->view_matrix));
    }
    return out;
}

// Clears two 16-byte blocks of the member at +0x5C.
GT_FUNCTION(0x08872514u, clear_two_member_blocks, Void, (Game &game, Ptr<Object_08872514> self)) {
    const Ptr<Object_08872514_first> first = self->f5C;
    first->f110 = 0u;
    first->f11C = 0u;
    first->f114 = 0u;
    first->f118 = 0u;
    const Ptr<Object_08872514_first> second = self->f5C;
    second->f120 = 0u;
    second->f12C = 0u;
    second->f124 = 0u;
    second->f128 = 0u;
}

// 0x088725E4 (a0 = object, flag_word = a flag, f12 / f13 = the low / high of a range, f14 = a value): the packet at +0x5C + 0x24
// takes 0 / 0 (or 1.0f / 0 with the flag clear) and its span keeps the previous coordinate; with the flag set the
// range goes into +0x10 / +0x14 / +0x1C, 1.0f into +0x10 and +0x18 (the latter only when low <= high) and +0x20 gets
// the low two bits set; tail call 0x08872548(+0x5C, a0 + 0xC).
GT_FUNCTION(0x088725E4u, set_value_transition, Void, (Game &game, Ptr<Object_088725E4> self, u32 flag_word, float low, float high, float value)) {
    const u32 flag = flag_word & 0xFFu;
    const float one = 1.0f;
    if (flag != 0u) {
        const bool ordered = low <= high;
        const Ptr<Object_088725E4_packet> packet = address_of(self->source->packet);
        const u32 flags = packet->flags & ~3u;
        packet->f8 = 0.0f;
        packet->fC = 0u;
        const u32 x = bits(packet->f8);
        const u32 y = packet->fC;
        packet->flags = flags;
        bits(packet->first_x) = x;
        bits(packet->first_y) = y;
        bits(packet->second_x) = x;
        bits(packet->second_y) = y;
        self->source->packet.f4 = value;
        const Ptr<Object_088725E4_packet> span = address_of(self->source->packet);
        const float previous = span->second_x;
        span->fC = 0u;
        span->f8 = previous;
        span->second_y = high;
        span->first_x = one;
        span->first_y = low;
        if (ordered) span->second_x = one;
        span->flags |= 3u;
    } else {
        const Ptr<Object_088725E4_packet> packet = address_of(self->source->packet);
        const u32 flags = packet->flags & ~3u;
        packet->f8 = one;
        packet->fC = 0u;
        const u32 x = bits(packet->f8);
        const u32 y = packet->fC;
        packet->flags = flags;
        bits(packet->first_x) = x;
        bits(packet->first_y) = y;
        bits(packet->second_x) = x;
        bits(packet->second_y) = y;
    }
    copy_state_from_source(game, self->source, address_of(self->state));
}

// 0x088728B0: tail call copy_two_matrices(word(a0 + 0x5C), a0 + 0xC).
GT_FUNCTION(0x088728B0u, func_088728B0, Void, (Game &game, Ptr<Object_0886F0E0> self)) {
    copy_two_matrices(game, self->f5C, address_of(self->view_matrix));
}

GT_FUNCTION(0x08872940u, Class_08CBFA00_get_target_position, Word, (Game &game, Ptr<Object_08872150> output, Ptr<Object_08872940_1> self)) {
    GT_FRAME(0x60u);
    const Ptr<Object_08854CAC> found = find_first_matching_item(game, self->item_list, text_08C9F8A0, 0u);
    const u32 kind = self->kind_source->f10;
    if (kind < 2u && found != 0u) {
        // The object's virtual at +0x28 (object, frame, name) leaves a vector in the frame at +0x30.
        const u32 function = found->method_table->f28;
        call_pointer(game, function, {found, frame.at(0u), text_08C9F8A4});
        const Ptr<Object_0886E9FC_vtable> x = word(game, frame.at(0x30u));
        const u32 y = word(game, frame.at(0x34u));
        const u32 z = word(game, frame.at(0x38u));
        bits(output->position.y) = y;
        bits(output->position.x) = x;
        bits(output->position.z) = z;
    } else if (kind == 2u || kind == 3u) {
        bits(output->position.z) = self->position_z;
        bits(output->position.x) = self->position_x;
        bits(output->position.y) = self->position_y;
        if (kind == 3u) {
            put(game, frame.at(8u), self->frame_z);
            put(game, frame.at(4u), self->frame_y);
            put(game, frame.at(0u), self->frame_x);
            subtract_vector3(game, address_of(output->position.x), address_of(output->position.x), frame.at(0u));
            const float scale = self->kind_source->f14;
            const float squared = get_squared_length_vector3(game, address_of(output->position));
            const float length = std::sqrt(squared);
            scale_vector3(game, address_of(output->position.x), scale / length);
            add_vector3(game, address_of(output->position.x), address_of(output->position.x), frame.at(0u));
        }
    } else {
        output->position.x = 0.0f;
        output->position.y = 0.0f;
        output->position.z = 0.0f;
    }
    add_vector3(game, address_of(output->position.x), address_of(output->position.x), address_of(self->kind_source->f18));
    return output;
}

// Clears bit 0 of the flags (+0x100) of the member at self+0x5C, scales the source's float answer (slot 0x1C) by 0x0886B0F8 and 60 and
// passes it on; when 0886B444(+8, 3) is zero and 0886A9A0(+4, 5) finds an object, applies its data and sets bit 0 again.
GT_FUNCTION(0x08872E18u, update_member_look_at_view, Void, (Game &game, Ptr<Object_08872E18> self, u32 source)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08872548_1> block = address_of(self->block);
    const Ptr<Object_08872054> member = self->member;
    member->f100 &= ~1u;
    float scale = call_virtual(game, source, 0x1Cu, {source}).f0;
    scale = scale * get_value_unless_flagged(game, self->scale_id);
    apply_pending_view_matrices(game, self->member, block);
    update_eased_value(game, self->member, scale * 60.0f);
    if (is_flag_bit_set(game, self->scale_id, 3u) == 0u) {
        const u32 found = get_child(game, self->parent_id, 5u);
        if (found != 0u) {
            func_0886F8CC(game);
            func_0886F8E4(game);
            const Ptr<Object_08872054> target = self->member;
            const Ptr<Object_08872AC8_2> data = func_0886F8D4(game);
            blend_look_at_view(game, target, block, data);
            const u32 flags = self->member->f100 | 1u;
            self->member->f100 = flags;
        }
    }
    frame.close();
    func_0890AEBC(game);
}

// Prints three vectors of an object (at +0x20, +0x2C, +0x38) and then the float at +0x10 to `target`, each float turned into a double.
GT_FUNCTION(0x08872F28u, Class_08CBFA00_append_vectors_and_float, Void, (Game &game, Ptr<Object_08872150> object, Ptr<Object_08871614_1> target)) {
    GT_SHARED_FRAME(0x40u);
    float last = 0.0f;
    const auto print_vector = [&](Ptr<Vector3> vector, u32 format, bool read_last) {
        const u64 x = float_to_double(game, vector->x);
        const u64 y = float_to_double(game, vector->y);
        const u64 z = float_to_double(game, vector->z);
        if (read_last) last = object->vectors.f4;
        append_formatted_string_2(game, target, format, static_cast<u32>(x), static_cast<u32>(x >> 32), static_cast<u32>(y), static_cast<u32>(y >> 32), static_cast<u32>(z), static_cast<u32>(z >> 32));
    };
    print_vector(address_of(object->vectors.f14), text_08C9F8F4, true);
    print_vector(address_of(object->vectors.f20), text_08C9F910, false);
    print_vector(address_of(object->vectors.f2C), text_08C9F92C, false);
    const u64 value = float_to_double(game, last);
    frame.close();
    append_formatted_string_2(game, target, text_08C9F948, static_cast<u32>(value), static_cast<u32>(value >> 32));
}

// 0x08873260 (a0 = this, flag_word = a flag byte, a2 = a name): bit 3 of the command block's +0x100 word comes from the flag's
// low bit and the four words at +0x120 are cleared. An empty name goes through the local at sp+4 (0x08B958A8 into
// block+0x10C, released by 0x08B60804 / 0x08B93554); a name goes through 0x08B35F60 and 0x08B945C4(block+0x10C, name,
// index). With the flag set, 0x08AF43D0(this + 0xC, block + 0x120) finishes. v0 = the last call's (nothing is set when
// neither branch calls).
GT_FUNCTION(0x08873260u, set_item_flag_and_name, Void, (Game &game, Ptr<Object_08872150> self, u32 flag_word, Ptr<u8> name)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x30u);
    const Ptr<Object_08872548> first_block = self->pair_slot.pair;
    first_block->options = (first_block->options & ~8u) | ((flag & 1u) << 3u);
    const Ptr<Object_08AF43D0_1> command = address_of(self->pair_slot.pair->f120);
    command->x = 0u;
    command->w = 0u;
    command->y = 0u;
    command->z = 0u;
    if (name == 0u || s8(*name) == 0) {
        const u32 local = frame.at(4u);
        put(game, local, table_shared_text);
        swap_string_data(game, local, self->pair_slot.pair + 0x10Cu);
        const u32 value = word(game, local);
        const u32 inner = value - 0xCu;
        if (inner != data_shared_empty_cell) {
            const u32 released = exchange_and_add(game, value - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(released) <= 0) free_memory_3(game, inner);
        }
    } else {
        const u32 index = gt_libc_strlen(game, name);
        assign_chars_2(game, self->pair_slot.pair + 0x10Cu, name, index);
    }
    if (flag != 0u) set_forward_vector(game, address_of(self->vectors), address_of(self->pair_slot.pair->f120));
}

// 0x0887336C (a0 = object): a destructor. It stamps 0x08CBFA2C at +0xC and 0x08CBFA00 at +0, releases the object at +0x60
// through its vtable slot 0 (the string at +0x5C goes as a1; both words are cleared), re-stamps +0xC with 0x08CD7310 and
// runs 0x08AF484C(+0xC), then leaves 0x08CBF428 in both +0 and v0.
GT_FUNCTION(0x0887336Cu, destroy_member_with_string, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->record_holder = pointer_cast<Object_088737EC>(methods_08CBFA2C);
    self->method_table = methods_08CBFA00;
    const u32 member = self->second_array[2u].f10;  // s1 + 4: s1 is the object's +0x5C
    if (member != 0u) {
        call_virtual(game, member, 0u, {member, self->second_array[2u].fC});
        self->second_array[2u].f10 = 0u;
        self->second_array[2u].fC = 0u;
    }
    self->record_holder = pointer_cast<Object_088737EC>(methods_08CD7310);
    func_08AF484C(game, self + 0xCu);
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

// 0x088733F4 (a0 = an object): resets the vtable words (+0 and +0xC), releases the member at +0x5C + 4 through its virtual
// slot 0, clears both members, then 0x08AF484C(+0xC) and the final vtable word 0x08CBF428 (also v0).
GT_FUNCTION(0x088733F4u, Class_08CBFA00_destroy, Word, (Game &game, Ptr<Object_08872150> self)) {
    GT_FRAME(0x10u);
    self->vectors.method_table = pointer_cast<Object_08872548_table>(methods_08CBFA2C);
    self->position.x = float_of(methods_08CBFA00);
    const Ptr<u32> member = self->pair_slot.vtable;
    if (member != 0u) {
        call_virtual(game, member, 0u, {member, self->pair_slot.pair});
        self->pair_slot.vtable = 0u;
        self->pair_slot.pair = 0u;
    }
    self->vectors.method_table = pointer_cast<Object_08872548_table>(methods_08CD7310);
    func_08AF484C(game, self + 0xCu);
    self->position.x = float_of(methods_08CBF428);
    return methods_08CBF428;
}

// 08873634: constructor. Sets the vtables, builds a 0x170-byte object, installs it at self+0x5C,
// runs the once-only init of the shared table at 0x08D75398, then tail-calls 08872548(object, self+0xC).
GT_FUNCTION(0x08873634u, func_08873634, Word, (Game &game, Ptr<Object_08872150> self)) {
    const Ptr<Object_08872548_1> member = address_of(self->vectors);
    const Ptr<Object_088721DC_pair_slot> slot = address_of(self->pair_slot);
    {
    // The frame lives until the tail call's delay slot restores sp (asm: addiu $sp in the j delay slot),
    // so 08872548 runs with the caller's sp, not this function's.
    GT_FRAME(0x20u);

    func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    Class_08CD72C0_construct(game, member);
    self->position.x = float_of(methods_08CBFA00);
    self->vectors.method_table = pointer_cast<Object_08872548_table>(methods_08CBFA2C);
    const Ptr<Object_08872548> obj = static_cast<u32>(operator_new(game, 0x170u));
    obj->f0 = 0u;
    obj->last = 0u;
    create_default_settings_2(game, address_of(obj->settings));

    const Ptr<Object_088725E4_packet> packet = address_of(obj->packet);
    const Ptr<s8> table_flag = &g_table_flag_is_ready;
    const Ptr<u32> vt_b = &g_shared_methods_table;
    const u32 name_a1 = table_shared_text;

    obj->f14 = std::bit_cast<float>(0x40400000u);
    obj->f10 = 0u;
    packet->f0 = 0u;
    packet->f8 = std::bit_cast<float>(0x3F800000u);
    packet->fC = 0u;
    const u32 f_a2 = bits(packet->f8);
    const u32 f_a3 = packet->fC;
    packet->flags = (packet->flags >> 3) << 3;
    bits(packet->first_x) = f_a2;
    bits(packet->first_y) = f_a3;
    packet->f4 = std::bit_cast<float>(0x3F800000u);
    bits(packet->second_x) = f_a2;
    bits(packet->second_y) = f_a3;
    obj->options = (obj->options >> 4) << 4;
    put(game, obj + 0x10Cu, name_a1);
    obj->name.string_data = name_a1;
    put(game, obj + 0x108u, name_a1);
    obj->f74 = 0u;
    obj->f18 = 0u;
    obj->f20 = 0u;
    obj->f1C = 0u;
    packet->flags |= 4u;
    slot->pair = obj;

    if (*table_flag == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, table_flag)) != 0) {
            *vt_b = methods_08CBFA60;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(table_flag));
        }
    }
    slot->vtable = vt_b;

    call_pointer(game, 0x08AF4468u, {member}, {std::bit_cast<float>(0x3F800000u)});
    call_pointer(game, 0x08AF4470u, {member}, {std::bit_cast<float>(0x43480000u)});
    call_pointer(game, 0x08AF4460u, {member}, {std::bit_cast<float>(0x3FE1E1E2u)});
    }

    return copy_state_from_source(game, slot->pair, member);
}

GT_FUNCTION(0x088738DCu, func_088738DC, Void, (Game &game, Ptr<Object_0886AAA4_1> self, u32 value)) {
    const Ptr<Object_088737EC> inner = pointer_cast<Object_088737EC>(self->target);
    inner->f8 = value;
}

GT_FUNCTION(0x088738E8u, func_088738E8, Word, (Game &game, Ptr<Object_088738E8> self, u32 mode, u32 source)) {
    return replace_held_object(game, self->held_object, mode, source);
}

// Leaf: stores `value` at +4 of the object at +0xC of `self` and returns that object (read before the store).
GT_FUNCTION(0x088738F0u, func_088738F0, Word, (Game &game, Ptr<Object_088738F0> self, u32 value)) {
    const Ptr<Object_088738F0_result> inner = self->inner;
    inner->f4 = value;
    return inner;
}

GT_FUNCTION(0x08873E94u, func_08873E94, Word, (Game &game, Ptr<Object_088738E8> self, float x)) {
    return advance_ready_slots(game, self->held_object, self->f8, x);
}

} // namespace gt::game
