// Functions from 088A8000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// move_body_to_source_pose(this, source): moves the physics body of this's slot (+0x8 pool, index +0xC; get_element_3 /
// clear_element_flags) to the source's pose — position, velocity and spin from its virtuals +0x10..+0x1C, the
// orientation from func_08B4BAA8 — through update_position, set_angular_velocity and update_bounding_box.
GT_FUNCTION(0x088A81A0u, move_body_to_source_pose, Void, (Game &game, Ptr<Object_088A7C14> self, Ptr<Object_08899D84> source)) {
    if (source == 0u || self->bodies[0u].f4 == 0u || self->bodies[0u].f8 < 0) return;
    GT_FRAME(0x80u);
    const u32 position = frame.at(44u);
    GT_LOCAL(Vector4, matrix, 0x44u);
    const u32 velocity = frame.at(56u);
    GT_LOCAL(Object_08B4BA68_1, spin, 0x20u);
    (void)call_slot(game, source, 16u, {source, position});
    (void)call_pointer(game, source->method_table->f14, {source, address_of(matrix)});
    (void)call_pointer(game, source->method_table->f18, {source, velocity});
    (void)call_pointer(game, source->method_table->f1C, {source, address_of(spin)});
    (void)func_08B4BAA8(game, &matrix, &spin);
    const auto slot = static_cast<u32>(self->bodies[0u].f8);
    const Ptr<Object_08AFD67C> body = get_element_3(game, self->bodies[0u].f4, slot);
    for (u32 i = 0u; i < 3u; ++i) put(game, frame.at(20u + i * 4u), word(game, position + i * 4u));
    put(game, frame.at(4u), address_of(matrix));
    (void)update_position(game, body, frame.at(20u), func_08BAE240(game, frame.at(4u)));
    for (u32 i = 0u; i < 3u; ++i) put(game, frame.at(8u + i * 4u), word(game, velocity + i * 4u));
    body->f3C = word(game, frame.at(12u));
    body->f40 = word(game, frame.at(16u));
    body->f38 = word(game, frame.at(8u));
    put(game, frame.at(0u), address_of(spin));
    (void)set_angular_velocity(game, pointer_cast<Object_08AFD524>(body), func_08BAE248(game, frame.at(0u)));
    (void)update_bounding_box(game, body);
    clear_element_flags(game, self->bodies[0u].f4, static_cast<u32>(self->bodies[0u].f8));
}

// spawn_body_from_source_pose(this, source, a, b): with a, the source's pose (virtuals +0x10..+0x1C, orientation by
// func_08B4BAA8) becomes a new body in this's pool (+0x8, add_item_and_get_index); its index goes to +0xC and the body
// (get_element_3) is linked back (+0xDC) with flags 0x300.
GT_FUNCTION(0x088A82F8u, spawn_body_from_source_pose, Void, (Game &game, Ptr<Object_088A7C14> self, Ptr<Object_08899D84> source, Ptr<Object_088A82F8_2> a, u32 b)) {
    if (a == 0u) return;
    Frame frame(game, 0x70u);
    const u32 position = frame.at(28u);
    const u32 matrix = frame.at(52u);
    const u32 velocity = frame.at(40u);
    const u32 spin = frame.at(16u);
    (void)call_slot(game, source, 16u, {source, position});
    (void)call_pointer(game, source->method_table->f14, {source, matrix});
    (void)call_pointer(game, source->method_table->f18, {source, velocity});
    (void)call_pointer(game, source->method_table->f1C, {source, spin});
    (void)func_08B4BAA8(game, matrix, spin);
    put(game, frame.at(4u), b);
    put(game, frame.at(8u), 1u);
    put(game, frame.at(0u), 1u);
    const auto index = static_cast<s16>(add_item_and_get_index(game, self->bodies[0u].f4, a, position, matrix, velocity, spin, 0u, 1u));
    self->bodies[0u].f8 = static_cast<u16>(index);
    if (index < 0) return;
    const Ptr<Object_088A82F8_body> body = get_element_3(game, self->bodies[0u].f4, static_cast<u32>(static_cast<s32>(index)));
    body->source_pose = self;
    body->flags = static_cast<u16>(body->flags | 0x300u);
}

// capture_values_from_object(this, object): read_vectors_and_values(this, object); slot 0x40 of `object` fills this + 0x9C, slot 0x44 fills this + 0x54, slot 0x3C answers a pointer p: with p pack_virtual_answers(this + 0xAC, p), without it bit 0 of
// this[0x2B] is cleared; then this[0x2C] = slot 0x34 (float), this[0x2D] = slot 0x38 (float). v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): slot 0x3C answering 0 (pack_virtual_answers is skipped and bit 0 of the word at this + 0xAC is cleared: `lw v0,0xAC(s1); ins v0,zero,0,1; sw`).
GT_FUNCTION(0x088A84B0u, capture_values_from_object, Void, (Game &game, Ptr<Object_088A84B0> self, Ptr<Object_088A84B0_1> object)) {
    GT_FRAME(0x10u);
    read_vectors_and_values(game, self, object);
    call_pointer(game, object->vtable->f40, {object, self + 0x9Cu});
    call_pointer(game, object->vtable->f44, {object, self + 0x54u});
    const u32 pointer = call_pointer(game, object->vtable->f3C, {object}).v0;
    if (pointer != 0u) {
        pack_virtual_answers(game, address_of(self->virtual_answers), pointer);
    } else {
        self->virtual_answers &= ~1u;
    }
    GuestResult result = call_pointer(game, object->vtable->f34, {object});
    self->fB0 = result.f0;
    result = call_slot(game, object, 0x38u, {object});
    self->fB4 = result.f0;
}

GT_FUNCTION(0x088A8568u, func_088A8568, Word, (Game &game, Ptr<Object_088A8568> self)) {
    const Ptr<Object_088A8AC4_1> inner = self->right_value;
    return inner->f44;
}

// Class_08CC2590_get_blended_value with other constants:
GT_FUNCTION(0x088A8574u, Class_08CC2C68_get_first_blended_value, Float, (Game &game, Ptr<Object_088A8568> self)) {
    const Ptr<Object_088A8AC4_1> left = self->left_value;
    const Ptr<Object_088A8AC4_1> right = self->right_value;
    const float rightWeight = self->right_weight;
    const float leftValue = left->first_blended_value;
    const float rightValue = right->first_blended_value;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A859Cu, Class_08CC2C68_get_second_blended_value, Float, (Game &game, Ptr<Object_088A8568> self)) {
    const Ptr<Object_088A8AC4_1> left = self->left_value;
    const Ptr<Object_088A8AC4_1> right = self->right_value;
    const float rightWeight = self->right_weight;
    const float leftValue = left->second_blended_value;
    const float rightValue = right->second_blended_value;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A85C4u, Class_08CC2C68_get_third_blended_value, Float, (Game &game, Ptr<Object_088A8568> self)) {
    const Ptr<Object_088A8AC4_1> left = self->left_value;
    const Ptr<Object_088A8AC4_1> right = self->right_value;
    const float rightWeight = self->right_weight;
    const float leftValue = left->third_blended_value;
    const float rightValue = right->third_blended_value;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A85ECu, Class_08CC2C68_get_fourth_blended_value, Float, (Game &game, Ptr<Object_088A8568> self)) {
    const Ptr<Object_088A8AC4_1> left = self->left_value;
    const Ptr<Object_088A8AC4_1> right = self->right_value;
    const float rightWeight = self->right_weight;
    const float leftValue = left->fourth_blended_value;
    const float rightValue = right->fourth_blended_value;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A8614u, Class_08CC2C68_get_fifth_blended_value, Float, (Game &game, Ptr<Object_088A8568> self)) {
    const Ptr<Object_088A8AC4_1> left = self->left_value;
    const Ptr<Object_088A8AC4_1> right = self->right_value;
    const float rightWeight = self->right_weight;
    const float leftValue = left->fifth_blended_value;
    const float rightValue = right->fifth_blended_value;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A863Cu, func_088A863C, Word, (Game &, Ptr<Object_088A8568> self)) {
    return self + 20u;
}

// Copies four words at +0x9C of the object at +8 to a1.
GT_FUNCTION(0x088A8644u, Class_08CC2C68_copy_second_source_quad, Word, (Game &game, Ptr<Object_088A8568> self, Ptr<Object_088A8644_1> destination)) {
    const Ptr<Object_088A8AC4_1> object = self->right_value;
    const u32 fourth = object->quad_fourth;
    const u32 first = object->quad_first;
    const u32 second = object->quad_second;
    const u32 third = object->quad_third;
    destination->fC = fourth;
    destination->f0 = first;
    destination->f4 = second;
    destination->f8 = third;
    return object;
}

// Copies the 0x48 bytes at +0x54 of the member at +8 to a1.
GT_FUNCTION(0x088A866Cu, Class_08CC2C68_copy_second_source_block, Void, (Game &game, Ptr<Object_088A8568> self, Ptr<Object_088A866C_1> to)) {
    const Ptr<Object_088A8AC4_1> member = self->right_value;
    const u32 end = member + 0x94u;
    Ptr<Object_088A866C_from> from = address_of(member->second_source_block);
    do {
        const u32 a = from->f0;
        const u32 b = from->f4;
        const u32 c = from->f8;
        const u32 d = from->fC;
        to->f0 = a;
        to->f4 = b;
        to->f8 = c;
        to->fC = d;
        ++from;
        ++to;
    } while (from != end);
    const u32 high = from->f4;
    const u32 low = from->f0;
    to->f4 = high;
    to->f0 = low;
}

// Class_08CC2CB8_get_three_biased_values(this, float out[3]): the three blends of the source at +0xC with the bias at +0x34.
GT_FUNCTION(0x088A8B64u, Class_08CC2CB8_get_three_biased_values, Void, (Game &game, Ptr<Object_08899D84> self, Ptr<u32> out)) {
    if (self->car == 0u) return;
    GT_FRAME(0x10u);
    constexpr u32 kComponents[] = {0x08956184u, 0x08956098u, 0x0895601Cu};
    for (u32 i = 0; i < 3u; ++i) {
        const float value = call_address(game, kComponents[i], {self->car}, {self->blend_value}).f0;
        out[i] = std::bit_cast<u32>(value);
    }
}

// Class_08CC2CB8_get_path_plane(this, float plane[4]) -> whether the path (+0xC) is set: the plane at its distance +0x34 —
// normal from the bank, heading and pitch sines / cosines (func_08956338 / blend_owner_third_value_by_progress / blend_base_z_by_progress
// through compute_sine_and_cosine), offset -(normal . position) (blend_first_progress_value / blend_second_progress_value / blend_third_progress_value).
GT_FUNCTION(0x088A8BE4u, Class_08CC2CB8_get_path_plane, Word, (Game &game, Ptr<Object_08899D84> self, Ptr<Vector4> plane)) {
    if (self->car == 0u) return 0u;
    GT_FRAME(0x50u);
    const auto sample = [&](u32 function) {
        return call_address(game, function, {self->car}, {self->blend_value}).f0;
    };
    for (const auto [function, at] : {std::pair{0x08956338u, 0u}, std::pair{0x089563A0u, 8u}, std::pair{0x08956408u, 16u}})
        (void)compute_sine_and_cosine(game, frame.at(at + 4u), frame.at(at), sample(function));
    const float first_cosine = float_at(game, frame.at(0u)), first_sine = float_at(game, frame.at(4u));
    const float second_cosine = float_at(game, frame.at(8u)), second_sine = float_at(game, frame.at(12u));
    const float third_cosine = float_at(game, frame.at(16u)), third_sine = float_at(game, frame.at(20u));
    const float tilt = hot::psp_mul(second_cosine, first_sine);
    const float normal_z = hot::psp_mul(tilt, third_cosine) - hot::psp_mul(second_sine, third_sine);
    const float normal_x = hot::psp_mul(tilt, third_sine) + hot::psp_mul(second_sine, third_cosine);
    const float normal_y = hot::psp_mul(second_cosine, first_cosine);
    plane->z = normal_z;
    plane->y = normal_y;
    plane->x = normal_x;
    const float position_x = sample(0x08955FB0u);
    const float stored_y = plane->y;
    const float position_y = sample(0x08955F44u);
    const float x_term = hot::psp_mul(normal_x, position_x), y_term = hot::psp_mul(stored_y, position_y);
    const float stored_z = plane->z;
    const float z_term = hot::psp_mul(stored_z, sample(0x08955ED8u));
    plane->w = -((x_term + y_term) + z_term);
    return 1u;
}

GT_FUNCTION(0x088A8D34u, func_088A8D34, Void, (Game &game, Ptr<Object_088A8D34> self, u32 value)) {
    self->f38 = value;
}

GT_FUNCTION(0x088A8D3Cu, func_088A8D3C, Word, (Game &game, Ptr<Object_08899D84> self)) {
    return self->f38;
}

GT_FUNCTION(0x088A8D44u, func_088A8D44, Word, (Game &game, Ptr<Object_08899D84> self)) {
    return self->f39;
}

// Class_08CC2CB8_fill_halved_and_negated_vectors(this, float a[3], float b[3]): b = (half of func_089552DC, func_089552E8, func_089552C8) and
// a = (-b[0], 0, -func_089552B4) for the object at +0xC.
GT_FUNCTION(0x088A8D4Cu, Class_08CC2CB8_fill_halved_and_negated_vectors, Void, (Game &game, Ptr<Object_08899D84> self, Ptr<Object_088A8D4C_1> a, Ptr<Object_088A8D4C_2> b)) {
    if (self->car == 0u) return;
    GT_FRAME(0x10u);
    const auto get = [&](u32 getter) { return call_address(game, getter, {self->car}).f0; };
    b->x = std::bit_cast<u32>(hot::psp_mul(get(0x089552DCu), 0.5f));
    b->y = std::bit_cast<u32>(get(0x089552E8u));
    b->z = std::bit_cast<u32>(get(0x089552C8u));
    a->y = 0u;
    a->x = b->x ^ 0x80000000u;
    a->z = std::bit_cast<u32>(get(0x089552B4u)) ^ 0x80000000u;
}

// Class_08CC2CB8_forward_to_member_virtual(this) -> the virtual +0x84 of the object at +0x8.
GT_FUNCTION(0x088A8DE0u, Class_08CC2CB8_forward_to_member_virtual, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A3654> object = self->inner_object;
    GT_FRAME(0x10u);
    return call_pointer(game, word(game, object->method_table[0u] + 0x84u), {object}).v0;
}

// Class_08CC2CB8_query_other_member_virtual(o): the virtual +0x64 of the object at o + 8.
GT_FUNCTION(0x088A8E08u, Class_08CC2CB8_query_other_member_virtual, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A3654> inner = self->inner_object;
    GT_FRAME(0x10u);
    return call_pointer(game, word(game, inner->method_table[0u] + 100u), {inner}).v0;
}

// Class_08CC2CB8_get_active_value_maybe_halved(this) -> the float at +0x30 (halved when func_08956530(the object at +0xC) holds), 0.0
// when inactive (+0x18) or without the object.
GT_FUNCTION(0x088A8E30u, Class_08CC2CB8_get_active_value_maybe_halved, Float, (Game &game, Ptr<Object_08899D84> self)) {
    u32 answer = 0u;
    if (self->is_active == 0u) return 0.0f;
    const Ptr<Car> object = self->car;
    if (object == 0u) return 0.0f;
    float value = self->active_value;
    {
        GT_FRAME(0x20u);
        answer = func_08956530(game, object);
    }
    if (answer != 0u) value = hot::psp_mul(value, 0.5f);
    return value;
}

GT_FUNCTION(0x088A8E88u, func_088A8E88, Word, (Game &)) {
    return 4u;
}

// func_0889FDF0 with other constants:
GT_FUNCTION(0x088A8E90u, func_088A8E90, Word, (Game &, Ptr<Object_08899D84> owner, u32 index)) {
    return (index << 5u) - (index << 2u) + owner + 0xA4u;
}

// Address of element a1 (12 bytes each) of the array at +0x114.
GT_FUNCTION(0x088A8EA8u, func_088A8EA8, Word, (Game &, Ptr<Object_08899D84> owner, u32 index)) {
    return (index << 4u) - (index << 2u) + owner + 0x114u;
}

GT_FUNCTION(0x088A8F2Cu, func_088A8F2C, Float, (Game &game, Ptr<Object_08899D84> self)) {
    return self->f1C;
}

// Class_08CC2CB8_get_braking_as_float(this) -> 1.0 when this->ptrC exists and is_braking holds for it, else 0.0.
GT_FUNCTION(0x088A8F34u, Class_08CC2CB8_get_braking_as_float, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> owner = self->car;
    float result = 0.0f;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        result = is_braking(game, owner) != 0u ? 1.0f : 0.0f;
    }
    return result;
}

// Element index of the float array at self+0x20.
GT_FUNCTION(0x088A8FD0u, func_088A8FD0, Float, (Game &game, Ptr<Object_08899D84> self, u32 index)) {
    return self->f20[index];
}

GT_FUNCTION(0x088A8FE0u, func_088A8FE0, Word, (Game &)) {
    return 4u;
}

// Class_08CC2CB8_get_truncated_value_as_float(this) -> (float)get_truncated_value_with_jitter(the object at +0xC); 0.0 without one.
GT_FUNCTION(0x088A8FE8u, Class_08CC2CB8_get_truncated_value_as_float, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) return 0.0f;
    GT_FRAME(0x10u);
    const u32 value = get_truncated_value_with_jitter(game, object);
    return static_cast<float>(static_cast<s32>(value));
}

GT_FUNCTION(0x088A901Cu, func_088A901C, Word, (Game &game, Ptr<Object_08899D84> self)) {
    return word(game, self + 424u);
}

GT_FUNCTION(0x088A9024u, func_088A9024, Word, (Game &game, Ptr<Object_08899D84> self)) {
    return word(game, self + 428u);
}

// func_08B61534 with other constants:
GT_FUNCTION(0x088A904Cu, func_088A904C, Word, (Game &game, Ptr<Object_08899D84> self)) {
    return word(game, self + 0x1A0u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088A9058u, func_088A9058, Word, (Game &game, Ptr<Object_08899D84> self)) {
    return word(game, self + 420u);
}

GT_FUNCTION(0x088A9084u, func_088A9084, Word, (Game &)) {
    return 4u;
}

// Float forwarder for entry entry_index through the object at +0xC; 0.0 without one.
GT_FUNCTION(0x088A908Cu, Class_08CC2CB8_get_wheel_blend, Float, (Game &game, Ptr<Object_08899D84> self, u32 entry_index)) {
    const Ptr<Object_088A908C_entry> entry = entry_index + self;
    const Ptr<Car> object = self->car;
    if (object != 0u) {
        const u32 id = static_cast<u32>(entry->id);
        const float next_f0 = self->blend_value;
        return get_remapped_wheel_blend(game, object, id, next_f0);
    } else {
        return 0.0f;
    }
}

// Copies record record_index % 4 (24 bytes each, from +0x30, three words and a byte) to a1.
GT_FUNCTION(0x088A90B4u, Class_08CC2CB8_copy_indexed_record, Void, (Game &game, Ptr<Object_08899D84> self, Ptr<Object_088A90B4_1> out, u32 record_index)) {
    const u32 index = static_cast<u32>(static_cast<s32>(record_index) % 4);
    const Ptr<Object_088A90B4_record> record = self + (index << 5) - (index << 3) + 0x30u;
    const Ptr<Object_088A90B4_body> body = address_of(record->body);
    const u32 a = word(game, record + 0xCu);
    const u32 c = body->f8;
    const u32 b = body->f4;
    out->f0 = a;
    out->f4 = b;
    out->f8 = c;
    const u8 flag = body->fC;
    out->fC = flag;
}

// Class_08CC2CB8_copy_list_entry(this, float out[6], i): copies the 24-byte entry i of the list +0x3C of the record
// get_nested_member_word gives for the +0x270 of +0x8.
GT_FUNCTION(0x088A9104u, Class_08CC2CB8_copy_list_entry, Void, (Game &game, Ptr<Object_08899D84> self, u32 out, u32 i)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088A9104_record> record = get_nested_member_word(game, self->inner_object + 624u);
    const u32 entry = record->entry_array + 24u * i;
    for (u32 at = 0u; at < 24u; at += 4u) put(game, out + at, word(game, entry + at));
}

// Class_08CC2CB8_is_below_limit_or_flagged(this) -> whether the object at +12 exists and is_below_limit_or_flagged(it) holds.
// Branches the routes do not take (checked against the asm by hand): no object at +12 (0), the check holding (1).
GT_FUNCTION(0x088A922Cu, Class_08CC2CB8_is_below_limit_or_flagged, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    u32 answer = 0u;
    if (object != 0u) {
        GT_FRAME(0x10u);
        answer = is_below_limit_or_flagged(game, object) != 0u ? 1u : 0u;
    }
    return answer;
}

// Class_08CC2CB8_query_car_parameter(this) -> func_088A6C54 of +0x10, 0 without one.
GT_FUNCTION(0x088A9410u, Class_08CC2CB8_query_car_parameter, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A5928> object = self->car_parameters;
    if (object == 0u) return 0u;
    GT_FRAME(0x10u);
    return func_088A6C54(game, pointer_cast<Object_088A6C54>(object));
}

GT_FUNCTION(0x088A9444u, Class_08CC2CB8_get_car_color, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A5928> member = self->car_parameters;
    if (member == 0u) return 0u;
    return CarParameter_color(game, member);
}

GT_FUNCTION(0x088A9488u, Class_08CC2CB8_get_engine_sound_id, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A5928> member = self->car_parameters;
    if (member == 0u) return 0u;
    return get_engine_sound_id_2(game, member);
}

GT_FUNCTION(0x088A94A8u, Class_08CC2CB8_get_member_sound_id, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A5928> member = self->car_parameters;
    if (member == 0u) return 0u;
    return get_sound_id(game, member);
}

// Class_08CC2CB8_is_parameter_state_one(this) -> 1 when this->ptr10 exists and func_088A5984 of it is 1.
GT_FUNCTION(0x088A94C8u, Class_08CC2CB8_is_parameter_state_one, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A5928> p = self->car_parameters;
    u32 result = 0u;
    if (p != 0u) {
        GT_FRAME(0x10u);
        result = func_088A5984(game, p) == 1u ? 1u : 0u;
    }
    return result;
}

// Class_08CC2CB8_get_six_car_floats(this, float out[6]): get_value_limit_ratio(the object at +0xC, &out[1..5]) into out[0].
GT_FUNCTION(0x088A9524u, Class_08CC2CB8_get_six_car_floats, Word, (Game &game, Ptr<Object_08899D84> self, Ptr<u32> out)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) return object;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x0893AD80u, {object, out + 4u, out + 8u, out + 12u, out + 16u, out + 20u});
    }
    *out = std::bit_cast<u32>(result.f0);
    return result.v0;
}

// Class_08CC2CB8_get_virtual_value_as_byte(this, u8 *out) -> the virtual +0xBC of the object at +0x8, also stored as a byte at out.
GT_FUNCTION(0x088A9570u, Class_08CC2CB8_get_virtual_value_as_byte, Word, (Game &game, Ptr<Object_08899D84> self, Ptr<u8> out)) {
    const Ptr<Object_088A3654> object = self->inner_object;
    GT_FRAME(0x10u);
    const u32 value = call_pointer(game, word(game, object->method_table[0u] + 0xBCu), {object}).v0;
    *out = static_cast<u8>(value);
    return value;
}

// Class_08CC2DF8_call_child_virtual(this): v0 = 0, or vtable[32] of the child this[2] called on it (a1 passed on) when it is set.
GT_FUNCTION(0x088A964Cu, Class_08CC2DF8_call_child_virtual, Word, (Game &game, Ptr<Object_088A95A4> self)) {
    const Ptr<Object_088A95A4_result> child = self->child;
    if (child == 0u) return 0u;
    GT_FRAME(0x10u);
    return call_pointer(game, child->method_table->f20, {child}).v0;
}

GT_FUNCTION(0x088A9680u, func_088A9680, Word, (Game &)) {
    return 1u;
}

// Float forwarder through the object at +8; 1.0 without one.
GT_FUNCTION(0x088A9688u, Class_08CC2DF8_forward_float_or_one, Float, (Game &game, Ptr<Object_088A95A4> self)) {
    const Ptr<Object_088A95A4_result> object = self->child;
    if (object != 0u) return func_08956E84(game, object->car, self->index);
    return 1.0f;
}

// Class_08CC2DF8_forward_float_or_one with other constants:
GT_FUNCTION(0x088A96B0u, func_088A96B0, Float, (Game &game, Ptr<Object_088A95A4> self)) {
    const Ptr<Object_088A95A4_result> object = self->child;
    if (object != 0u) return func_08956E6C(game, object->car, self->index);
    return 1.0f;
}

// Forwards to the object held by +8 with the word at +4, or answers 0.0.
GT_FUNCTION(0x088A96D8u, Class_08CC2DF8_get_indexed_float_or_zero, Float, (Game &game, Ptr<Object_088A95A4> self)) {
    const Ptr<Object_088A95A4_result> holder = self->child;
    if (holder != 0u) return func_08956740(game, holder->car, self->index);
    return 0.0f;
}

// Class_08CC2DF8_interpolate_indexed_state_value(this): func_08946C58(owner, +0x4, x) with x the float +0x54 of get_indexed_state_member(object,
// +0x4), for the object at +0xC of +0x8 and its owner at +0xC; 0.0 without +0x8.
GT_FUNCTION(0x088A9730u, Class_08CC2DF8_interpolate_indexed_state_value, Float, (Game &game, Ptr<Object_088A95A4> self)) {
    Ptr<Object_088A9730_answer> answer = 0u;
    const Ptr<Object_088A95A4_result> holder = self->child;
    if (holder == 0u) return 0.0f;
    const u32 second = self->index;
    const Ptr<Car> object = holder->car;
    const Ptr<CarRecord> owner = object->record;
    {
        GT_FRAME(0x10u);
        answer = get_indexed_state_member(game, object, second);
    }
    const float interpolation_value = answer->interpolation_value;
    return func_08946C58(game, owner, second, interpolation_value);
}

GT_FUNCTION(0x088A9798u, func_088A9798, Word, (Game &, Ptr<Object_088A95A4> self)) {
    return self + 12u;
}

// Class_08CC2DF8_get_indexed_float_pair(this, float out[2]) -> get_wheel_negated_value / get_wheel_ramped_value(the object at +0xC of +0x8, +0x4).
GT_FUNCTION(0x088A97F8u, Class_08CC2DF8_get_indexed_float_pair, Void, (Game &game, Ptr<Object_088A95A4> self, Ptr<Object_088A97F8_1> out)) {
    const Ptr<Object_088A95A4_result> answer = self->child;
    if (answer == 0u) return;
    const Ptr<Car> object = answer->car;
    GT_FRAME(0x10u);
    GuestResult r = call_address(game, 0x0893A6BCu, {object, self->index});
    out->f0 = std::bit_cast<u32>(r.f0);
    r = call_address(game, 0x0893A764u, {object, self->index});
    out->f4 = std::bit_cast<u32>(r.f0);
}

// Class_08CC2E48_get_negated_fourth_indexed_value(this) -> -blend_fourth_indexed_value(source->blend (+0xC), this->index (+4), source->bias (+0x34))
// for the source at +0x8; 0.0 without one.
GT_FUNCTION(0x088A9858u, Class_08CC2E48_get_negated_fourth_indexed_value, Float, (Game &game, Ptr<Object_088A9858> self)) {
    const Ptr<Object_088A9858_source> source = self->source;
    if (source == 0u) return 0.0f;
    GT_FRAME(0x10u);
    const float value = blend_fourth_indexed_value(game, source->car, self->index, source->source_value);
    return std::bit_cast<float>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

// Float forwarder through the object at +8; 0.0 without one.
GT_FUNCTION(0x088A98FCu, Class_08CC2E48_get_second_indexed_value, Float, (Game &game, Ptr<Object_088A9858> self)) {
    const Ptr<Object_088A9858_source> object = self->source;
    if (object != 0u) {
        const u32 index = self->index;
        const float source_value = object->source_value;
        return blend_second_indexed_value(game, object->car, index, source_value);
    }
    return 0.0f;
}

// Class_08CC2E48_get_second_indexed_value with other constants:
GT_FUNCTION(0x088A9920u, Class_08CC2E48_get_first_indexed_value, Float, (Game &game, Ptr<Object_088A9858> self)) {
    const Ptr<Object_088A9858_source> object = self->source;
    if (object != 0u) {
        const u32 index = self->index;
        const float source_value = object->source_value;
        return blend_first_indexed_value(game, object->car, index, source_value);
    }
    return 0.0f;
}

// Class_08CC2E48_get_three_indexed_floats(this, float out[3]): blend_third_indexed_value / get_interpolated_row_value / get_wheel_half_base (owner +0xC, +0x4,
// the owner's float +0x34) for the object at +0x8, 0.0 without it.
GT_FUNCTION(0x088A9944u, Class_08CC2E48_get_three_indexed_floats, Void, (Game &game, Ptr<Object_088A9858> self, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    Ptr<u32> at = out;
    for (const u32 getter : {0x08955E54u, 0x08956650u, 0x089566F0u}) {
        float value = 0.0f;
        if (const Ptr<Object_088A9858_source> object = self->source; object != 0u)
            value = call_address(game, getter, {object->car, self->index}, {object->source_value}).f0;
        *at = std::bit_cast<u32>(value);
        ++at;
    }
}

GT_FUNCTION(0x088A99E0u, Class_08CC2E48_get_squared_blended_temperature, Float, (Game &game, Ptr<Object_088A9858> self)) {
    const Ptr<Object_088A9858_source> object = self->source;
    if (object != 0u) {
        const u32 index = self->index;
        const float source_value = object->source_value;
        return get_squared_blended_temperature(game, object->car, index, source_value);
    }
    return 0.0f;
}

GT_FUNCTION(0x088A9A04u, func_088A9A04, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088A9A0Cu, get_cached_object, Word, (Game &game, Ptr<Object_088A9A0C> self)) {
    GT_FRAME(0x10u);
    const u32 current = self->cached_object;
    u32 result = current;
    if (current == 0u) {
        const Ptr<Object_088A9A0C_owner> owner = self->owner;
        if (owner != 0u) self->cached_object = (result = func_0893C780(game, owner->car, self->cache_key));
    }
    return result;
}

// Class_08CC2E78_is_cached_object_flag_clear(this) -> 1 with an object whose byte +0x2C is clear, else 0 (no object: 0).
// Branches the routes do not take (checked against the asm by hand): no object (0), byte +0x2C set (0).
GT_FUNCTION(0x088A9A50u, Class_08CC2E78_is_cached_object_flag_clear, Word, (Game &game, Ptr<Object_088A9A0C> self)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_cached_object(game, self);
    }
    const bool answer = object != 0u && Ptr<Object_088A9A50_object>(object)->f2C == 0u;
    return answer ? 1u : 0u;
}

// Class_08CC2E78_get_cached_object_byte(this) -> the byte at +0x2D of get_cached_object(this)'s object, or 0.
GT_FUNCTION(0x088A9A88u, Class_08CC2E78_get_cached_object_byte, Word, (Game &game, Ptr<Object_088A9A0C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088A9A88_object> object = get_cached_object(game, self);
    return object != 0u ? u32(object->f2D) : 0u;
}

// Field 0x424u of the object at +0x8.
GT_FUNCTION(0x088A9B30u, func_088A9B30, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A3654> object = self->inner_object;
    return word(game, object + 0x424u);
}

// Word index of the array at +0x41C of the object at +8.
GT_FUNCTION(0x088A9B3Cu, func_088A9B3C, Word, (Game &game, Ptr<Object_08899D84> self, u32 index)) {
    const Ptr<Object_088A3654> owner = self->inner_object;
    const Ptr<u32> items = word(game, owner + 0x41Cu);
    return items[index];
}

GT_FUNCTION(0x088A9B54u, Class_08CC2CB8_get_car_record_float, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> answer = self->car;
    if (answer != 0u) {
        const Ptr<Object_088A9B54_answer_2> answer_2 = pointer_cast<Object_088A9B54_answer_2>(answer->record);
        return answer_2->car_record_float; }
    return 0.0f;
}

// Class_08CC2CB8_fill_car_snapshot(this, out): the virtual +0x50(this, out), then a snapshot of the car (+0xC) into out: +0x1B4,
// +0x1B8, the halves +0x1BC/+0x1BE, the values compute_slip_factor, compute_second_curve_limit, compute_first_curve_limit and
// get_scaled_value_and_level give, and three of its record's (+0x8) fields scaled.
GT_FUNCTION(0x088A9B70u, Class_08CC2CB8_fill_car_snapshot, Void, (Game &game, Ptr<Object_08899D84> self, Ptr<Object_088A9B70_1> out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u16, local_0, 0u);
    call_pointer(game, self->method_table->f50, {self, out});
    const Ptr<Car> car = self->car;
    if (car == 0u) return;
    const Ptr<Object_088A9B54_answer_2> owner = pointer_cast<Object_088A9B54_answer_2>(car->record);
    const Ptr<CarState> record = car->state;
    out->f4 = word(game, self + 436u);
    out->f8 = word(game, self + 440u);
    out->fC = u16_at(game, self + 444u);
    out->fE = u16_at(game, self + 446u);
    out->f10 = owner->f13FC;
    out->slip_factor = compute_slip_factor(game, car, address_of(out->f18));
    out->f1C = hot::psp_mul(static_cast<float>(static_cast<s32>(record->f736)), 0.0078125f);
    out->rpm_display = hot::psp_mul(static_cast<float>(static_cast<s32>(record->rpm_display)),
                                       std::bit_cast<float>(0x392AAAABu));
    out->f24 = bits(record->f5A0);
    out->second_curve_limit = compute_second_curve_limit(game, car, address_of(out->f2C));
    out->first_curve_limit = compute_first_curve_limit(game, car, &local_0);
    out->f34 = static_cast<float>(static_cast<s32>(local_0));
    out->scaled_value = get_scaled_value_and_level(game, car, 0u, 0u, 0u, 0u);
}

// Class_08CC2DF8_get_wheel_world_position(self, out): when self->f8 is null nothing happens. Otherwise three float getters fill a vector in the frame (self->f8 is reloaded before each
// call), transform_point_by_matrix4 transforms it in place with what is at self->f8 + 0x150, and the result goes to `out`.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null self->f8 (the `beqz` lands on the epilogue, v0 = 0).
GT_FUNCTION(0x088A9D3Cu, Class_08CC2DF8_get_wheel_world_position, Void, (Game &game, Ptr<Object_088A95A4> self, Ptr<Vector3> out)) {
    GT_FRAME(0x30u);
    Ptr<Object_088A95A4_result> object = self->child;
    if (object == 0u) return;
    const float local_x = blend_third_indexed_value(game, object->car, self->index, object->f34);
    object = self->child;
    const float local_y = get_interpolated_row_value(game, object->car, self->index, object->f34);
    object = self->child;
    const float local_z = get_wheel_half_base(game, object->car, self->index);
    put_float(game, frame.at(8u), local_z);
    put_float(game, frame.at(0u), local_x);
    put_float(game, frame.at(4u), local_y);
    transform_point_by_matrix4(game, frame.at(0u), address_of(self->child->f150), frame.at(0u));
    const float y = float_at(game, frame.at(4u)), z = float_at(game, frame.at(8u)), x = float_at(game, frame.at(0u));
    out->y = y;
    out->x = x;
    out->z = z;
}

// 0x088A9DF8: the entry number `entry_number` (0x20 bytes each) of the table at +0x32C of the word at self->f8. Two words are written to the frame,
// store_four_floats and store_three_floats build on them from the entry and from entry + 0x10, and the result is the entry's byte at +0x1C.
GT_FUNCTION(0x088A9DF8u, Class_08CC2CB8_read_table_entry, Word, (Game &game, Ptr<Object_08899D84> self, u32 entry_number, u32 first_word, u32 second_word)) {
    GT_FRAME(0x20u);
    const u32 entry_offset = entry_number << 5;
    const u32 buffer = frame.at(0u);
    put(game, buffer, first_word);
    put(game, buffer + 4u, second_word);
    const Ptr<Object_088A9DF8_entry> entry = word(game, self->inner_object + 0x32Cu) + entry_offset;
    store_four_floats(game, buffer, entry);
    store_three_floats(game, buffer + 4u, address_of(entry->f10));
    return entry->f1C;
}

// Class_08CC2CB8_get_mean_contact_values(this) -> {mean of blend_second_contact_value, mean of blend_first_contact_value} over the four entries of the +0xC
// object (at time 0), packed as two floats; {1, 1} without it.
GT_FUNCTION(0x088A9E48u, Class_08CC2CB8_get_mean_contact_values, DoubleWord, (Game &game, Ptr<Object_08899D84> self)) {
    float first = 1.0f, second = 1.0f;
    if (self->car != 0u) {
        GT_FRAME(0x40u);
        float sum_a = 0.0f, sum_b = 0.0f;
        for (u32 i = 0; i < 4u; ++i) {
            const float a = blend_first_contact_value(game, self->car, i, 0.0f);
            sum_a = sum_a + a;
            const float b = blend_second_contact_value(game, self->car, i, 0.0f);
            sum_b = sum_b + b;
        }
        second = hot::psp_mul(sum_a, 0.25f);
        first = hot::psp_mul(sum_b, 0.25f);
    }
    return pair(std::bit_cast<u32>(first), std::bit_cast<u32>(second));
}

// Class_08CC2CB8_get_remaining_progress_fraction(this) -> max(0, 1 - max(0, get_clamped_progress_difference(+0xC, 0.0))) when active (+0x18), else 0.0.
GT_FUNCTION(0x088A9F10u, Class_08CC2CB8_get_remaining_progress_fraction, Float, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u || self->is_active == 0u) return 0.0f;
    GT_FRAME(0x20u);
    const float r = get_clamped_progress_difference(game, object, 0.0f);
    const float clamped = 0.0f < r ? r : 0.0f;
    const float rest = 1.0f - clamped;
    return 0.0f < rest ? rest : 0.0f;
}

// Class_08CC2CB8_compute_direction_from_state_angles(this, float out[3]): a direction from two angles of the +0xC object's state (+0x8: angles
// +0x6FC / +0x700 through compute_sine_and_cosine's sine and cosine, weighted by +0x6F0 / +0x6F8, offset -+0x6F4).
GT_FUNCTION(0x088A9F98u, Class_08CC2CB8_compute_direction_from_state_angles, Void, (Game &game, Ptr<Object_08899D84> self, Ptr<Object_088A9F98_1> out)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) return;
    const Ptr<CarState> state = object->state;
    const float first = state->euler[0u], second = state->euler[1u];
    const float c = state->body_yaw_rate, d = state->body_pitch_rate, e = state->roll_rate;
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    (void)compute_sine_and_cosine(game, &local_4, &local_0, first);
    (void)compute_sine_and_cosine(game, &local_C, &local_8, second);
    const float p0 = local_0, p4 = local_4;
    const float p8 = local_8, p12 = local_C;
    const float horizontal_dot_term = hot::psp_mul(p0, p8);
    const float horizontal_cross_term = hot::psp_mul(p0, p12);
    out->direction_z = std::bit_cast<u32>(-e - hot::psp_mul(c, p4));
    out->direction_y = std::bit_cast<u32>(hot::psp_mul(d, p12) + hot::psp_mul(c, horizontal_dot_term));
    out->direction_x = std::bit_cast<u32>(hot::psp_mul(d, p8) - hot::psp_mul(c, horizontal_cross_term));
}

// Number of 32-byte elements of the vector at +0x32C of the object at +8.
GT_FUNCTION(0x088AA05Cu, func_088AA05C, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A3654> owner = self->inner_object;
    const u32 begin = word(game, owner + 0x32Cu);
    const u32 end = word(game, owner + 0x330u);
    return static_cast<u32>(static_cast<s32>(end - begin) >> 5);
}

// Class_08CC2DF8_get_indexed_rotation_quaternion(self, out): when self->f8 is null nothing happens. Otherwise three float getters give the angles from which quaternion_from_euler_add_y builds a
// quaternion in
// the frame, func_08B4B864 combines it with what is at self->f8 + 0x190, and it is scaled to length 1 and written to `out`.
// Float argument registers of the callees were checked by hand: the three getters read f12, quaternion_from_euler_add_y f12 / f13 / f14, scale_vector4 f12.
// Branches the routes do not take (checked against the asm by hand): self->f8 == 0 (the early return with v0 = 0).
GT_FUNCTION(0x088AA074u, Class_08CC2DF8_get_indexed_rotation_quaternion, Void, (Game &game, Ptr<Object_088A95A4> self, Ptr<Object_088AA074_1> out)) {
    GT_FRAME(0x30u);
    Ptr<Object_088A95A4_result> object = self->child;
    if (object == 0u) return;
    GT_LOCAL(Vector4, q, 0u);
    const float minus_angle_x = blend_fourth_indexed_value(game, object->car, self->index, object->f34);
    object = self->child;
    const float angle_y = blend_first_indexed_value(game, object->car, self->index, object->f34);
    object = self->child;
    const float angle_z = blend_second_indexed_value(game, object->car, self->index, object->f34);
    quaternion_from_euler_add_y(game, address_of(q), -minus_angle_x, angle_y, angle_z);
    func_08B4B864(game, &q, self->child + 0x190u);
    const float length_squared = get_squared_length_vector4(game, &q);
    const float scale = 1.0f / std::sqrt(length_squared);
    scale_vector4(game, &q.x, scale);
    const u32 y_bits = bits(q.y);
    const u32 z_bits = bits(q.z);
    const u32 w_bits = bits(q.w);
    const u32 x_bits = bits(q.x);
    out->quaternion_y = y_bits;
    out->quaternion_x = x_bits;
    out->quaternion_w = w_bits;
    out->quaternion_z = z_bits;
}

// Class_08CC2CB8_get_nested_record_word(this) -> the word at +0x38 of get_nested_member_word(&this->ptr8->member270), or 0.
GT_FUNCTION(0x088AA15Cu, Class_08CC2CB8_get_nested_record_word, Word, (Game &game, Ptr<Object_08899D84> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088AA15C_member> member = get_nested_member_word(game, self->inner_object + 0x270u);
    return member != 0u ? u32(member->record_word) : 0u;
}

// Class_08CC2CB8_get_base_rotation_quaternion(this, float out[4]): the rotation quaternion_from_euler_add_w builds from three angles of the +0xC
// object at time +0x34 (blend_base_vector_x, blend_base_vector_z and the negated blend_base_vector_y); nothing without it.
GT_FUNCTION(0x088AA18Cu, Class_08CC2CB8_get_base_rotation_quaternion, Void, (Game &game, Ptr<Object_08899D84> self, u32 out)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) return;
    GT_FRAME(0x30u);
    const float a = blend_base_vector_x(game, object, self->blend_value);
    const float b = blend_base_vector_z(game, self->car, self->blend_value);
    const float c = blend_base_vector_y(game, self->car, self->blend_value);
    quaternion_from_euler_add_w(game, frame.at(0u), a, b, -c);
    for (u32 i = 0; i < 16u; i += 4u) put(game, out + i, word(game, frame.at(i)));
}

// update_particle_effects(self, dt): when self->fC is null only self->f38 = 0 happens. Otherwise the virtual slot 0x10 of self fills a vector in the frame, slot 0x14
// (self, self + 0x190) runs, build_matrix4_from_quaternion_translation and get_scaled_record_values follow. With the byte at self + 0x1B0 zero or self->f38 set, build_power_torque_summary fills a record that is
// copied to self + 0x1B4 .. 0x1BE and the byte at self + 0x1B0 is set.
// self->f9C says whether the level of get_shift_light_level is above 0.1; particles may start only when it has just become so and the level is not below a random draw.
// Each of the four particles (self->f3C) that is active advances its progress by its rate times dt and ends when the progress passes 1; an inactive one, when
// particles may start, is started from four random draws. Finally self->f38 = 0.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots
// included): `if (word(rt, self + 0xCu) == 0u) {`; `if (byte_u(rt, self + 0x1B0u) == 0u || byte_u(rt, self + 0x38u) != 0u) {`; `if
// (std::bit_cast<float>(0x3DCCCCCDu) < level) {`; `if (spawn) {`; `if (byte_u(rt, p + 0x20u) != 0u) {`; `if (0.0f < old || c <= 0.0f) active = 0u;`; `if
// (1.0f < c) {`; `} else if (spawn) {`
GT_FUNCTION(0x088AA230u, update_particle_effects, Void, (Game &game, Ptr<Object_08899D84> self, float dt)) {
    GT_FRAME(0x140u);
    GT_LOCAL(u32, level_argument, 0u);
    GT_LOCAL(Object_08948D04_1, record, 0x10u);
    if (self->car == 0u) {
        self->f38 = 0u;
        return;
    }
    const Ptr<Object_088AA230_block> block = address_of(self->f190);
    call_pointer(game, self->method_table->f10, {self, frame.at(4u)});
    call_pointer(game, self->method_table->f14, {self, block});
    build_matrix4_from_quaternion_translation(game, address_of(block->matrix), address_of(self->transform), float_at(game, frame.at(4u)),
                  float_at(game, frame.at(8u)), float_at(game, frame.at(0xCu)));
    get_scaled_record_values(game, self->car, self + 0x1A0u, self + 0x1A4u, self + 0x1A8u, self + 0x1ACu);
    if (u8_at(game, self + 0x1B0u) == 0u || self->f38 != 0u) {
        const Ptr<Car> owner = self->car;
        build_power_torque_summary(game, address_of(owner->record->engine), &record, 0u);
        const u32 first_half = record.first_half;
        const u32 second_half = record.second_half;
        put16(game, self + 0x1BCu, first_half);
        put(game, self + 0x1B4u, bits(record.base_time));
        put(game, self + 0x1B8u, bits(record.f4));
        put16(game, self + 0x1BEu, second_half);
        put8(game, self + 0x1B0u, 1u);
    }
    level_argument = 0u;  // the delay slot of the jal
    const float level = get_shift_light_level(game, self->car, &level_argument);
    const u32 generator = self + 0xA0u;
    const auto draw = [&]() {
        const u32 state = step_random_state(game, generator);
        return convert_bits_to_unit_float(game, state);
    };
    u32 above;
    bool spawn;
    if (std::bit_cast<float>(0x3DCCCCCDu) < level) {
        above = 1u;
        spawn = self->spawn_flag == 0u;
    } else {
        above = 0u;
        spawn = false;
    }
    self->spawn_flag = above;
    if (spawn) {
        const u32 state = step_random_state(game, generator);
        const float threshold = convert_bits_to_unit_float(game, state);
        spawn = !(level < threshold);
    }
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);
    for (u32 i = 0u; i != 4u; ++i) {
        if (self->particle_effects[i].f14 != 0u) {
            const float previous = self->particle_effects[i].f0;
            const float progress = previous + hot::psp_mul(self->particle_effects[i].f10, dt);
            u32 just_crossed_zero = 1u;
            if (0.0f < previous || progress <= 0.0f) just_crossed_zero = 0u;
            self->particle_effects[i].fC = just_crossed_zero;
            self->particle_effects[i].f0 = progress;
            if (1.0f < progress) {
                self->particle_effects[i].f14 = 0u;
                self->particle_effects[i].f0 = 0.0f;
            }
        } else if (spawn) {
            self->particle_effects[i].f14 = 1u;
            const float rate_draw = draw();
            self->particle_effects[i].f10 = 1.0f / (hot::psp_mul(rate_draw, tenth) + tenth);
            const float delay_draw = draw();
            const float minus_rate = -self->particle_effects[i].f10;
            // starts below zero, by a random delay
            self->particle_effects[i].f0 = hot::psp_mul(hot::psp_mul(delay_draw, std::bit_cast<float>(0x3CA3D70Au)) + std::bit_cast<float>(0x3C23D70Au), minus_rate);
            const float third_draw = draw();
            self->particle_effects[i].f8 = hot::psp_mul(third_draw, std::bit_cast<float>(0x43B40000u));
            const float fourth_draw = draw();
            self->particle_effects[i].f4 = hot::psp_mul(fourth_draw, std::bit_cast<float>(0x3ECCCCCDu)) + std::bit_cast<float>(0x3F4CCCCDu);
        }
    }
    self->f38 = 0u;
}

GT_FUNCTION(0x088AA6C8u, func_088AA6C8, Word, (Game &game, Ptr<Object_088AA698> object)) {
    const Ptr<Object_0889C2C0_2> inner = object->owner;
    return inner->f4C != 0u ? 1u : 0u;
}

// get_nested_member_word(holder) -> the word at +0x10 of the object's +0x4C member, or 0.
GT_FUNCTION(0x088AA6D8u, get_nested_member_word, Word, (Game &game, Ptr<Object_088AA698> self)) {
    const Ptr<Object_088AA6D8_member> member = self->owner->f4C;
    return member != 0u ? u32(member->member_word) : 0u;
}

// Two calls to the lookup at the global 0x089624EC (first with this->+0x10 of the object at *this), then the
// answer's field 0x68 compared with the second call's result: is_equal = !(equal), or 0 when the answer is null.
GT_FUNCTION(0x088AA6F4u, has_free_block_size_changed, Word, (Game &game, Ptr<Object_088AA6F4> self)) {
    GT_FRAME(0x10u);
    const u32 holder = self->f0;
    const Ptr<Object_088AA6F4_found> found = func_089624EC(game, holder + 0x10u);
    const Ptr<Object_088AA6F4_answer> answer = found->answer;
    u32 is_equal = 1u;
    if (answer != 0u) {
        const u32 second = get_largest_free_block_size(game, address_of(answer->largest_free_block));
        is_equal = ((second ^ answer->previous_block_size) == 0u) ? 1u : 0u;
    }
    return is_equal ^ 1u;
}

// func_088AA744(this) -> *this + 0x5C when its byte at +0x2DC is set, else 0.
GT_FUNCTION(0x088AA744u, func_088AA744, Word, (Game &game, Ptr<Object_088AA698> self)) {
    const Ptr<Object_0889C2C0_2> object = self->owner;
    const u32 value = object->f2DC;
    return value != 0u ? object + 0x5Cu : 0u;
}

// get_other_nested_word(this) -> the word at +0x8 of the object at +0x54 of *this, 0 without one.
GT_FUNCTION(0x088AA758u, get_other_nested_word, Word, (Game &game, Ptr<Object_088AA698> self)) {
    const Ptr<Object_088AA758_object> object = self->owner->f54;
    const u32 value = object != 0u ? u32(object->nested_word) : 0u;
    return value;
}

GT_FUNCTION(0x088AAAE0u, func_088AAAE0, Void, (Game &game, Ptr<Object_088AA698> self, u32 data, float scale_x, float scale_y, float scale_z, float scale_w)) {
    func_088AA774(game, self->owner, data, scale_x, scale_y, scale_z, scale_w);
}

// 0x088AAE08 (a0 = self, a1 = second, a2 = third): fills a 0x20-byte local (0x088A6088, 0x088A0DD4), runs 0x08BAC9EC on the
// object's +0x4C, and when it produced an object decrements the counters at +4 and +8 (stopping at one the first time) and
// runs its virtuals +8 and +0xC. v0 = 0 without an object, 1 when a counter was not the last, else the last virtual's.
GT_FUNCTION(0x088AAE08u, queue_model_load_job, Void, (Game &game, Ptr<Object_088AA698> self, u32 second, Ptr<Object_0881AFA0_1> third)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08BAC9EC_7, local_0, 0u);
    GT_LOCAL(u8, local, 8u);
    const u32 value = get_selected_model_code_2(game, third);
    format_value_by_index(game, 0xAu, 0u, value, address_of(local), 0x20u);
    const Ptr<Object_0889C2C0_2> owner = self->owner;
    local_0.f0 = 0u;
    local_0.f4 = 0u;
    queue_load_job_with_callback(game, owner + 0x4Cu, owner, address_of(local), text_08CA097C, second, 0x08BAC228u, 0x10u, &local_0);
    const Ptr<Object_088AAE08_object> object = local_0.f4;
    if (object == 0u) return;  // v0 = the call's result, as the original leaves it
    const u32 old = object->f4;
    object->f4 = old - 1u;
    if (old != 1u) {
        return;
    }
    call_pointer(game, object->method_table->f8, {object});
    const u32 old_second = object->f8;
    object->f8 = old_second - 1u;
    if (old_second != 1u) {
        return;
    }
    call_pointer(game, object->method_table->fC, {object});
}

GT_FUNCTION(0x088AB024u, func_088AB024, Void, (Game &game, Ptr<Object_088AA698> self)) {
    release_shared_references(game, self->owner);
}

// The parent takes this/a1/a2/a3; the words at +0 and +4..+0x1C are cleared, the block at +0x20 is built, +0x48 set to
// -1, the byte at +0x2DC cleared and the words +0x4C..+0x58 cleared; v0 is -1.
GT_FUNCTION(0x088AB18Cu, construct_object_with_light_mutex, Word, (Game &game, Ptr<Object_088AB18C> self)) {
    GT_FRAME(0x10u);
    self->f0 = 0u;
    for (u32 offset = 0x4u; offset <= 0x1Cu; offset += 4u) put(game, self + offset, 0u);
    LightMutex_create(game, address_of(self->light_mutex));
    self->light_mutex.channel.waiters = 0xFFFFFFFFu;
    self->f2DC = 0u;
    for (u32 offset = 0x4Cu; offset <= 0x58u; offset += 4u) put(game, self + offset, 0u);
    return 0xFFFFFFFFu;
}

// Same shape as guarded_singleton, written out: the asm's `lui $v0/$v1, 0xA` (relocated, high half of
// 0x08D75Fxx) is the value both registers keep, so v0 on the guard-set path is 0x08D70000, not the raw 0x08D70000.
GT_FUNCTION(0x088AB2F0u, Class_08CC2EA8_construct, Word, (Game &game, Ptr<Object_088AB2F0> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088AB1F0> obj = static_cast<u32>(operator_new(game, 0x02E0u));
    reset_object_with_light_mutex(game, obj);
    self->f0 = obj;
    u32 result = 0x08D70000u;
    const Ptr<s8> guard = table_shared_instance_is_ready;
    const Ptr<u32> slot = table_shared_instance_object;
    if (*guard == 0) {
        const u32 answer = static_cast<u32>(cxa_guard_acquire(game, guard));
        result = answer;
        if (answer != 0u) {
            *slot = methods_08CC2EA8;
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(guard)));
        }
    }
    self->slot = slot;
    return result;
}

// func_08910C0C with other constants:
GT_FUNCTION(0x088AB38Cu, func_088AB38C, Void, (Game &game, float value)) {
    bits(g_08CDD110) = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x088AB398u, func_088AB398, Void, (Game &game, float value)) {
    bits(g_08CE301C) = std::bit_cast<u32>(value);
}

// func_08910C18 with other constants:
GT_FUNCTION(0x088AB3A4u, func_088AB3A4, Float, (Game &game)) {
    return g_08CDD110;
}

GT_FUNCTION(0x088AB3B0u, func_088AB3B0, Float, (Game &game)) {
    return g_08CE301C;
}

// Copies one global float to its neighbour.
GT_FUNCTION(0x088AB3BCu, func_088AB3BC, Word, (Game &game)) {
    const float value = g_08CDD110;
    g_impulse_bend = value;
    return 0x08CE0000u;
}

// func_088AB3BC with other constants:
GT_FUNCTION(0x088AB3D0u, func_088AB3D0, Word, (Game &game)) {
    const float value = g_08CE301C;
    g_impulse_bend = value;
    return 0x08CE0000u;
}

GT_FUNCTION(0x088AB3E4u, func_088AB3E4, Void, (Game &game, float value)) {
    bits(g_impulse_restitution) = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x088AB3F0u, func_088AB3F0, Float, (Game &game)) {
    return g_impulse_restitution;
}

GT_FUNCTION(0x088AB3FCu, func_088AB3FC, Void, (Game &game, float value)) {
    bits(g_box_corner_scale) = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x088AB408u, func_088AB408, Float, (Game &game)) {
    return g_box_corner_scale;
}

GT_FUNCTION(0x088AB414u, func_088AB414, Void, (Game &game, float value)) {
    bits(g_projection_gain) = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x088AB420u, func_088AB420, Float, (Game &game)) {
    return g_projection_gain;
}

GT_FUNCTION(0x088AB42Cu, func_088AB42C, Word, (Game &game, Ptr<Object_088AB42C> self)) {
    self->method_table = methods_08CC2ED8;
    return methods_08CC2ED8;
}

GT_FUNCTION(0x088AB43Cu, Class_08CC2ED8_destroy, Word, (Game &game, Ptr<Object_088AB42C> self)) {
    self->method_table = methods_08CC2ED8;
    return methods_08CC2ED8;
}

GT_FUNCTION(0x088AB44Cu, Class_08CC2ED8_destroy_and_free, Void, (Game &game, Ptr<Object_088AB42C> self)) {
    self->method_table = methods_08CC2ED8;
    operator_delete(game, self);
}

// reset_contact_state(this): resets the contact state — +0x3C8 = 2, ids +0x3CC / +0x3D0 = -1, counters cleared and
// the flag bytes +0x438..+0x43F cleared.
GT_FUNCTION(0x088AB45Cu, reset_contact_state, Void, (Game &game, Ptr<Object_088AB45C> self)) {
    self->f3C8 = std::bit_cast<u32>(2.0f);
    self->f3D0 = 0xFFFFFFFFu;
    self->f438 = 0u;
    self->f3CC = 0xFFFFFFFFu;
    for (const u32 at : {980u, 1004u, 984u, 988u, 1000u}) put(game, self + at, 0u);
    for (const u32 at : {1081u, 1082u, 1084u, 1085u, 1087u}) self->contact_flags[at] = 0u;
}

// Bit lookup for a pair of records: a0 is self and a1 the owner (or 0). For a1 == 0, self's byte +0x43A selects the
// table at 0x08C89D08 with bit word +0x3E8, else +0x43B selects 0x08C89CF8 with +0x3DC. For a1 != 0, self's +0x439 with
// owner == self's +0x3D4 selects 0x08C89CF8 with self's +0x3CC; else the owner's +0x439 with self == owner's +0x3D4
// selects 0x08C89D08 with the owner's +0x3D0. A miss returns 0; otherwise the word at table + a2 * 4 is tested at the bit
// named by the selected word, and v0 is 1 when that bit is set.
GT_FUNCTION(0x088AB4A4u, is_pair_flag_set, Word, (Game &game, Ptr<Object_088AB4A4> self, Ptr<Object_088AB4A4_1> owner, u32 index)) {
    bool hit = true;
    Ptr<u32> table = 0u;
    u32 bit = 0u;
    if (owner == 0u) {
        if (self->f43A != 0u) {
            bit = self->f3E8;
            table = table_pair_flags_2;
        } else if (self->f43B != 0u) {
            bit = self->f3DC;
            table = table_pair_flags;
        } else {
            hit = false;
        }
    } else if (self->has_partner != 0u && owner == self->partner) {
        bit = self->f3CC;
        table = table_pair_flags;
    } else if (owner->has_partner != 0u && owner->partner == self) {
        bit = owner->f3D0;
        table = table_pair_flags_2;
    } else {
        hit = false;
    }
    if (!hit) {
        return 0u;
    }
    const u32 flags = table[index];
    return (flags & (1u << (bit & 31u))) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088AB560u, is_first_pair_flag_set, Word, (Game &game, Ptr<Object_088AB4A4> self, Ptr<Object_088AB4A4_1> owner)) {
    GT_FRAME(0x10u);
    return is_pair_flag_set(game, self, owner, 0u);
}

GT_FUNCTION(0x088AB57Cu, is_second_pair_flag_set, Word, (Game &game, Ptr<Object_088AB4A4> self, Ptr<Object_088AB4A4_1> owner)) {
    GT_FRAME(0x10u);
    return is_pair_flag_set(game, self, owner, 1u);
}

GT_FUNCTION(0x088AB598u, is_pair_flag_two_set, Word, (Game &game, Ptr<Object_088AB4A4> self, Ptr<Object_088AB4A4_1> owner)) {
    GT_FRAME(0x10u);
    return is_pair_flag_set(game, self, owner, 2u);
}

// is_pair_flag_three_set(a, b) -> is_pair_flag_set(a, b, 3).
GT_FUNCTION(0x088AB5B4u, is_pair_flag_three_set, Word, (Game &game, Ptr<Object_088AB4A4> self, Ptr<Object_088AB4A4_1> owner)) {
    GT_FRAME(0x10u);
    return is_pair_flag_set(game, self, owner, 3u);
}

// visit_segments_near_points(self, context, shape_first, shape_second): the bounding box of the points at f18 of the entries from self->f64, y negated,
// handed with (shape_first, shape_second, self->f4.fC, context) to visit_segments_in_rectangle(box, 0x088AC1D4, self).
GT_FUNCTION(0x088AB6C4u, visit_segments_near_points, Void, (Game &game, Ptr<Object_088AB42C> self, u32 context, u32 shape_first, u32 shape_second)) {
    float max_x = self->outline.neighbour.x, min_x = max_x;
    float max_y = self->outline.neighbour.y, min_y = max_y;
    Ptr<Object_088AB6C4_entry> entry = address_of(self->outline);
    for (int i = 0; i < 8; ++i, ++entry) {
        const float x = entry->neighbour.x;
        if (x < min_x) min_x = x;
        if (max_x < x) max_x = x;
        const float y = entry->neighbour.y;
        if (y < min_y) min_y = y;
        if (max_y < y) max_y = y;
    }
    GT_FRAME(0x30u);
    const u32 box = frame.at(0u);
    const u32 values[8] = {std::bit_cast<u32>(min_x), std::bit_cast<u32>(-max_y),
                                     std::bit_cast<u32>(max_x), std::bit_cast<u32>(-min_y),
                                     shape_first, shape_second, bits(self->pose.fC), context};
    for (u32 i = 0; i < 8u; ++i) put(game, box + 4u * i, values[i]);
    visit_segments_in_rectangle(game, box, 0x088AC1D4u, self);
}

// place_wheel_points_at_pose(this, pose, fresh): rotates the eight wheel offsets (68-byte entries from +0x60, x +0x4,
// y +0x8) by the pose angle (+0x10, compute_sine_and_cosine) and places them at the pose (+0x4, +0x8) — into
// +0x14 / +0x18 when fresh, else +0x1C / +0x20.
GT_FUNCTION(0x088AB798u, place_wheel_points_at_pose, Void, (Game &game, Ptr<Object_088AB42C> self, Ptr<Object_088AB798_1> pose, u32 fresh_flags)) {
    const bool fresh = (fresh_flags & 0xFFu) != 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    (void)compute_sine_and_cosine(game, &local_0, &local_4, pose->angle);
    const float py = pose->y, px = pose->x;
    const float s = local_4, c = local_0;
    u32 entry = self + 96u;
    for (int i = 0; i < 8; ++i, entry += 68u) {
        const float x = float_at(game, entry + 4u), y = float_at(game, entry + 8u);
        const float ny = py + (hot::psp_mul(x, c) + hot::psp_mul(y, s));
        const float nx = px + (hot::psp_mul(x, s) - hot::psp_mul(y, c));
        put(game, entry + (fresh ? 24u : 32u), std::bit_cast<u32>(ny));
        put(game, entry + (fresh ? 20u : 28u), std::bit_cast<u32>(nx));
    }
}

// multiply_matrix2_by_perpendicular(float out[2], a, const float v[2]): out = (v[1], -v[0]), then multiply_matrix2_by_vector_copy(out, a, out)
// (tail call).
GT_FUNCTION(0x088AB868u, multiply_matrix2_by_perpendicular, Void, (Game &game, Ptr<Object_088AB868> out, Ptr<Vector4> matrix, Ptr<Object_088AB868_2> v)) {
    const u32 x = bits(v->x);
    const u32 y = bits(v->y);
    out->x = y;
    out->y = x ^ 0x80000000u;
    multiply_matrix2_by_vector_copy(game, out, matrix, pointer_cast<Object_088AB868_2>(out));
}

// find_nearest_segment_hit(self, context, shape_first, shape_second): eight entries of 0x44 bytes at self + 0x64 (two points {x, y} at +0x10 and +0x18) and eight of
// 0x28 bytes at self + 0x284 are reset (entry byte +0x24 = 0, float +0x28 = 2.0f; second list byte +0x1D = 0, float +0x20 = 2.0f) while the bounding box of the
// sixteen points is taken, starting from the point {self[0x74], self[0x78]}. The block {min x, -max y, max x, -min y, shape_first, shape_second, self[0x10],
// context} is given to visit_segments_in_rectangle(block, 0x088ABD7C (the callback), self), which may set the entries' bytes and floats. Then the best (smallest) float is
// searched: for i = 0..7 an entry whose byte +0x24 is set and whose word +0x20 is zero offers its float +0x28, a second-list entry whose byte +0x1D is set
// offers its float +0x20 (as index i + 8); the first offer is taken when it is below 2.0f, later ones when they are strictly below the best.
// No offer: 0. Otherwise self[0x3C8] = self[4] + best * (self[0x18] - self[4]) and 1 with: an index j below 8 sets self[0x3E8] = j, self[0x43A] = 1,
// self[0x3EC] = self[0x98 + 0x44 * j], self[0x3E0] / self[0x3E4] = the floats at self + 0x90 + 0x44 * j and + 4, and the byte self[0x43C] = 1 (j < 4) or
// self[0x43D] = 1; an index j - 8 = k below 3 or in 4..6 sets self[0x43B] = 1, self[0x3DC] = k, self[0x43C] = 1 (k < 3) and self[0x43D] = 1 (k - 4 unsigned
// below 3).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots
// included): `if (byte_u(rt, entry + 0x24u) != 0u && word(rt, entry + 0x20u) == 0u) {`; `if (offer < best) {`; `if (byte_u(rt, other + 0x1Du) != 0u) {`; `if
// (index < 0) {`; `if (index < 8) {`; `if (index < 4) put8(rt, self + 0x43Cu, 1u);`; `if (signed_of(k) < 3) put8(rt, self + 0x43Cu, 1u);`; `if (word(rt,
// self + 0x3DCu) - 4u < 3u) put8(rt, self + 0x43Du, 1u);`
GT_FUNCTION(0x088AB884u, find_nearest_segment_hit, Word, (Game &game, Ptr<Object_088AB42C> self, u32 context, u32 shape_first, u32 shape_second)) {
    GT_FRAME(0x40u);
    const Ptr<Object_088AB6C4_entry> entries = address_of(self->outline);
    const Ptr<Object_088AB868_2> others = self + 0x284u;
    float min_x = self->outline.point.x, max_x = min_x;
    float min_y = self->outline.point.y, max_y = min_y;
    const float no_offer = 2.0f;
    for (u32 i = 0u; i != 8u; ++i) {
        const Ptr<Object_088AB6C4_entry> entry = entries + 0x44u * i;
        const Ptr<Object_088AB868_2> other = others + 0x28u * i;
        for (Ptr<Object_088AB884_point> point = address_of(entry->point); point <= entry + 0x18u; ++point) {
            const float x = point->x, y = point->y;
            if (x < min_x) min_x = x;
            if (max_x < x) max_x = x;
            if (y < min_y) min_y = y;
            if (max_y < y) max_y = y;
        }
        entry->f24 = 0u;
        entry->f28 = no_offer;
        put8(game, other + 0x1Du, 0u);
        other->offer = no_offer;
    }
    put_float(game, frame.at(0x18u), self->pose.fC);
    put_float(game, frame.at(0u), min_x);
    put_float(game, frame.at(4u), -max_y);
    put_float(game, frame.at(8u), max_x);
    put_float(game, frame.at(0xCu), -min_y);
    put(game, frame.at(0x10u), shape_first);
    put(game, frame.at(0x14u), shape_second);
    put(game, frame.at(0x1Cu), context);  // the delay slot of the jal
    visit_segments_in_rectangle(game, frame.at(0u), 0x088ABD7Cu, self);
    float best = no_offer;
    s32 index = -1;
    for (u32 i = 0u; i != 8u; ++i) {
        const Ptr<Object_088AB6C4_entry> entry = entries + 0x44u * i;
        const Ptr<Object_088AB868_2> other = others + 0x28u * i;
        if (entry->f24 != 0u && entry->f20 == 0u) {
            const float offer = entry->f28;
            if (offer < best) {
                best = offer;
                index = static_cast<s32>(i);
            }
        }
        if (u8_at(game, other + 0x1Du) != 0u) {
            const float offer = other->offer;
            if (offer < best) {
                best = offer;
                index = static_cast<s32>(i + 8u);
            }
        }
    }
    if (index < 0) {
        return 0u;
    }
    // linear interpolation from self->f4.f0 to self->f18.f0
    const float start = self->pose.f0;
    self->hit_distance = start + hot::psp_mul(best, self->wheel_pose.f0 - start);
    if (index < 8) {
        const u32 entry_offset = static_cast<u32>(index) * 0x44u;
        bits(self->contact_result.f8) = static_cast<u32>(index);
        self->f43A = 1u;
        bits(self->contact_result.fC) = word(game, self + entry_offset + 0x98u);
        bits(self->contact_result.x) = word(game, self + entry_offset + 0x80u + 0x10u);
        bits(self->contact_result.y) = word(game, self + entry_offset + 0x80u + 0x14u);
        if (index < 4) self->f43C = 1u;
        else self->f43D = 1u;
        return 1u;
    }
    const u32 other_index = static_cast<u32>(index) - 8u;
    self->f43B = 1u;
    self->other_index = other_index;
    if (signed_of(other_index) < 3) self->f43C = 1u;
    if (self->other_index - 4u < 3u) self->f43D = 1u;
    return 1u;
}

// Class_08CC2ED8_construct(this): constructor — vtable 0x08CC2ED8, +0x3C4 = 1.0, +0x3C8 = 2.0, other members and bytes cleared,
// gt_libc_memset(+0x4, 189, 72) and gt_libc_memset(+0x4C, 189, 72) (tail call).
GT_FUNCTION(0x088ABB20u, Class_08CC2ED8_construct, Void, (Game &game, Ptr<Object_088AB42C> self)) {
    self->method_table = methods_08CC2ED8;
    self->radius = float_of(0x3F800000u);
    self->hit_distance = float_of(0x40000000u);
    for (const u32 offset : {972u, 980u, 984u, 988u, 1000u, 1004u, 1016u, 1020u, 1048u}) put(game, self + offset, 0u);
    for (const u32 offset : {1080u, 1081u, 1082u, 1083u, 1084u, 1085u, 1087u}) put8(game, self + offset, 0u);
    {
        GT_FRAME(0x10u);
        (void)gt_libc_memset(game, self + 4u, 189u, 72u);
    }
    gt_libc_memset(game, self + 76u, 189u, 72u);
}

// 0x088ABBE4 (a0 = this): constructor. Floats 1.0 / 2.0 at +0x3C4 / +0x3C8, zeroed fields up to +0x43F; memset(this + 4, 0xBD, 0x48)
// then a tail call of memset(this + 0x4C, 0xBD, 0x48). (Two empty counting loops of the original are not reproduced.)
GT_FUNCTION(0x088ABBE4u, Class_08CC2ED8_construct_2, Word, (Game &game, Ptr<Object_088AB42C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC2ED8;
        self->radius = 1.0f;
        self->hit_distance = 2.0f;
        self->inner_index = 0u;
        self->other_body = 0u;
        self->f3D8 = 0u;
        self->other_index = 0u;
        self->contact_result.f8 = 0.0f;
        self->contact_result.fC = 0.0f;
        self->contact_result.f18 = 0.0f;
        self->contact_result.f1C = 0.0f;
        self->impulse_strength = 0.0f;
        for (u32 offset = 0x438u; offset <= 0x43Du; ++offset) put8(game, self + offset, 0u);
        self->f43F = 0u;
        gt_libc_memset(game, self + 4u, 0xBDu, 0x48u);
    }
    return gt_libc_memset(game, self + 0x4Cu, 0xBDu, 0x48u);
}

// set_pose(this, const pose *p): takes a pose — scale +0x18 = 1, position, heading and velocity
// (+0x8..+0x14, +0x3C..+0x48, +0x434); the wheel positions are rotated into place (place_wheel_points_at_pose) the first
// time (+0x438), else carried over; the contact flags +0x431, +0x43C, +0x43D, +0x43F cleared.
GT_FUNCTION(0x088ABCA8u, set_pose, Void, (Game &game, Ptr<Object_088AB42C> self, Ptr<Object_088ABCA8_1> pose)) {
    self->wheel_pose.f0 = 1.0f;
    self->pose.f0 = 0.0f;
    const u32 placed = self->f438;
    constexpr u32 kMoves[][2] = {{12u, 4u}, {8u, 0u}, {16u, 8u}, {20u, 32u}, {64u, 16u},
                                           {60u, 12u}, {68u, 20u}, {72u, 44u}, {1076u, 56u}};
    for (const auto &move : kMoves) put(game, self + move[0], word(game, pose + move[1]));
    if (placed != 0u) {
        Ptr<Object_088ABCA8_entry> entry = self + 112u;
        for (int i = 0; i < 8; ++i, ++entry) {
            const u32 x = entry->x;
            const u32 y = entry->y;
            bits(entry->forward.x) = x;
            bits(entry->forward.y) = y;
        }
    } else {
        GT_FRAME(0x10u);
        (void)place_wheel_points_at_pose(game, self, address_of(self->pose), 1u);
        self->f438 = 1u;
    }
    self->f43F = 0u;
    self->f43C = 0u;
    self->f43D = 0u;
    self->f439 = 0u;
}

// Tests a moving point against the eight-sided outline: records the earliest edge crossing in the
// eight segments and, when the body asks for it, in the eight corner slots.
GT_FUNCTION(0x088ABD7Cu, find_outline_edge_crossings, Void, (Game &game, Ptr<Object_088ABD7C> body, Ptr<Object_088ABD7C_1> outline)) {
    const s32 link = body->link;
    u32 previous = body + 0x10u;
    if (link < 0) previous += static_cast<u32>(link) << 4;
    const float old_y = float_at(game, previous + 8u);
    const float new_y = body->y;
    const float old_x = float_at(game, previous);
    const float from_y = -old_y;
    const float to_y = -new_y;
    const float to_x = body->x;
    const float move_x = old_x - to_x;
    const float move_y = from_y - to_y;
    const float length = std::sqrt(hot::psp_mul(move_x, move_x) + hot::psp_mul(move_y, move_y));
    Ptr<Object_088ABD7C_corner> segment = address_of(outline->first_corner);
    for (u32 index = 0u; index < 8u; ++index, ++segment) {
        if (segment->skip_flag != 0u) continue;
        const float bx = segment->bx;
        const float by = segment->by;
        const float side_end = hot::psp_mul(move_x, by - to_y) - hot::psp_mul(move_y, bx - to_x);
        if (0.0f <= side_end) continue;
        const float ax = segment->ax;
        const float ay = segment->ay;
        const float rel_x = ax - to_x;
        const float rel_y = ay - to_y;
        const float side_start = hot::psp_mul(move_x, rel_y) - hot::psp_mul(move_y, rel_x);
        if (side_start <= 0.0f) continue;
        const float edge_x = bx - ax;
        const float edge_y = by - ay;
        if (hot::psp_mul(rel_y, edge_x) - hot::psp_mul(rel_x, edge_y) < 0.0f) continue;
        const float at_old = hot::psp_mul(edge_x, ay - from_y) - hot::psp_mul(edge_y, ax - old_x);
        if (0.0f < at_old) continue;
        const float span = side_start - side_end;
        float fraction = 1.0f;
        if (span != 0.0f) fraction = side_start / span;
        if (!(fraction < segment->fraction_threshold)) continue;
        segment->fraction_threshold = fraction;
        segment->f24 = 1u;
        segment->body = body;
        if (length == 0.0f) {
            segment->f30 = 0.0f;
            segment->f2C = 1.0f;
        } else {
            segment->f2C = move_x / length;
            segment->f30 = move_y / length;
        }
    }
    if ((body->flags & 1u) == 0u) {
        return;
    }
    Ptr<Object_088ABD7C_corner> corner = address_of(outline->first_corner);
    Ptr<Object_088ABD7C_corner> last = address_of(outline->last_corner);
    for (u32 index = 7u; index != 15u; ++index, last = corner, ++corner) {
        const float px = last->bx;
        const float py = last->by;
        const float cx = corner->bx;
        const float cy = corner->by;
        const float side_end = hot::psp_mul(cx - px, to_y - py) - hot::psp_mul(cy - py, to_x - px);
        if (side_end <= 0.0f) continue;
        const float qy = last->ay;
        const float qx = last->ax;
        const float dx = corner->ax;
        const float dy = corner->ay;
        const float point_x = to_x - qx;
        const float far_x = dx - qx;
        const float far_y = dy - qy;
        const float point_y = to_y - qy;
        const float side_far = hot::psp_mul(far_x, point_y) - hot::psp_mul(far_y, point_x);
        if (0.0f <= side_far) continue;
        const float near_x = px - qx;
        const float near_y = py - qy;
        const float top_x = cx - dx;
        const float top_y = cy - dy;
        const float first = hot::psp_mul(far_y, near_x) - hot::psp_mul(far_x, near_y);
        const float side_left = hot::psp_mul(point_y, near_x) - hot::psp_mul(point_x, near_y);
        const float side_right = hot::psp_mul(top_x, to_y - dy) - hot::psp_mul(top_y, to_x - dx);
        if (first < 0.0f) {
            if (0.0f < side_left) continue;
            if (0.0f < side_right) continue;
        }
        const float turn = hot::psp_mul(far_y, top_x) - hot::psp_mul(far_x, top_y);
        if (turn < 0.0f) {
            if (side_left < 0.0f) continue;
            if (side_right < 0.0f) continue;
        } else if (side_left < 0.0f) {
            continue;
        }
        if (0.0f < side_right) continue;
        const float span = side_far - side_end;
        float fraction = 1.0f;
        if (span != 0.0f) fraction = side_far / span;
        const Ptr<Object_088ABD7C_slot> slot = address_of(outline->slots[index & 7u]);
        if (fraction < slot->fraction_threshold) {
            slot->fraction_threshold = fraction;
            slot->body = body;
            slot->f1D = 1u;
        }
    }
    // The loop leaves the pointer to the last segment it looked at.
}

} // namespace gt::game
