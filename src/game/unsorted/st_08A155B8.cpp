// Structured rewrites of functions from 08A155B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (object, point, point, float out_distance, float out_angle): returns 0 when `point` lies behind the object's slope
// (0.5 * (+0x14 + +0x1C) against 0.5 * (x + z)); otherwise measures the second point against the object's axis and
// writes the distance and the angle in degrees, returning 1 when the angle is below the object's limit at +0xC.
GT_FUNCTION(0x08A155B8u, measure_distance_and_angle, Word, (Game &game, Ptr<Object_08A15534> object, Ptr<Object_08A155B8_1> point, Ptr<Vector4> other, Ptr<float> out_distance, Ptr<float> out_angle)) {
    GT_FRAME(0x20u);
    *out_angle = 0.0f;
    *out_distance = 10000.0f;
    const float low = object->low_limit;
    const float high = object->high_limit;
    if (!(psp_mul(low + high, 0.5f) < psp_mul(point->f0 + point->f8, 0.5f))) {
        return 0u;
    }
    const float other_x = other->x;
    const float other_z = other->z;
    float dx;
    float dz;
    if (object->f10 == 0u) {
        dx = (other_x - low) + 1.0f;
        dz = (other_z - low) + 1.0f;
    } else {
        dx = (other_x - high) + 1.0f;
        dz = (other_z - high) + 1.0f;
    }
    const float along = other->w;
    const float limit = object->limit;
    const float other_along = other->y;
    float candidate;
    float distance;
    if (along <= limit) {
        // c.le along, limit; bc1fl skips this path when false or unordered
        candidate = std::fabs(dx) < std::fabs(dz) ? dx : dz;
        distance = limit - along;
    } else if (!(object->upper_limit <= other_along)) {
        if (0.0f <= dx) {
            if (0.0f <= dz && !(dx < dz)) dx = dz;
            *out_distance = dx;
            return 1u;
        }
        if (0.0f <= dz) {
            *out_distance = dz;
            return 1u;
        }
        return 0u;
    } else {
        candidate = std::fabs(dx) < std::fabs(dz) ? dx : dz;
        distance = other_along - object->upper_limit;
    }
    const float angle = psp_mul(compute_arctangent2_checked(game, distance, candidate) / float_of(0x40490FDBu), 180.0f);
    *out_distance = std::sqrt(psp_mul(candidate, candidate) + psp_mul(distance, distance));
    *out_angle = angle;
    return angle < object->angle_limit ? 1u : 0u;
}

// (object, ...): tail-calls 0x08A0D048 with the arguments shifted up one register; the word behind the object's word
// picks the order: zero passes (a1, a2, a3, t0, t1), non-zero (a1, t0, t1, a2, a3).
GT_FUNCTION(0x08A17EBCu, get_rectangle_in_order, Void, (Game &game, Ptr<Object_08A17EBC> object, Ptr<Object_08966DA4> first, u32 second, u32 third, u32 fourth, u32 fifth)) {
    const u32 flag = object->rectangle->f0;
    if (flag == 0u) {
        get_rectangle(game, first, second, third, fourth, fifth);
    } else {
        get_rectangle(game, first, fourth, fifth, second, third);
    }
}

// (self): sets the vtable 0x08CD0658, destroys the holder at +0x24, releases the buffer at +4 unless it is the empty
// body 0x08D74FD0, then calls 0x0897D548 and 0x08B64654 on self.
GT_FUNCTION(0x08A19E50u, Class_08CD0658_destroy_and_free, Void, (Game &game, Ptr<Object_08A19688> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD0658;
    gt_core_holder_destroy(game, address_of(self->core_holder));
    const u32 buffer = self->string;
    const u32 body = buffer - 0xCu;
    if (body != &g_empty_string_sentinel) {
        const s32 uses_left = signed_of(exchange_and_add(game, buffer - 4u, 0xFFFFFFFFu));
        if (uses_left <= 0) String_free_block(game, body);
    }
    func_0897D548(game, address_of(self->method_table));
    operator_delete(game, self);
}

// (self): calls 0x08ACB0D8(self), clears self + 8 and tail-calls 0x08ACA948(self + 8).
GT_FUNCTION(0x08A1B320u, initialize_static_pair_and_slot, Word, (Game &game, Ptr<Object_08A1B320> self)) {
    {
        GT_FRAME(0x10u);
        make_object_static_pair_2(game, pointer_cast<Object_08ACB0D8>(self));
        self->f8 = 0u;
    }
    return set_slot_if_empty(game, address_of(self->f8));
}

// (self): calls 0x08ACB0D8(self), clears self + 8 and tail-calls 0x08ACA948(self + 8).
GT_FUNCTION(0x08A1B34Cu, initialize_static_pair_and_slot_2, Void, (Game &game, Ptr<Object_08A1B34C> self)) {
    {
        GT_FRAME(0x10u);
        make_object_static_pair_2(game, pointer_cast<Object_08ACB0D8>(self));
        self->f8 = 0u;
    }
    set_slot_if_empty(game, address_of(self->f8));
}

// (self): builds a name from 0x08CAA224, calls virtual +0x108 with it and releases it; obtains 0x08A76A94, retains it
// and stores it at self + 0x38 releasing the old one; registers 0x08B8850C, two 0x08B87108 handlers and 0x08B8D51C.
GT_FUNCTION(0x08A1C5CCu, mUsbPspCommPSP_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 name = frame.at(0x4u);
    const u32 handler = self->method_table->registration_method;
    String_from_text(game, name, text_08CAA224, frame.at(0x1u));
    call_address(game, handler, {self, name});
    const u32 text = word(game, name);
    if (text - 0xCu != &g_empty_string_sentinel) {
        const s32 uses_left = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses_left <= 0) String_free_block(game, text - 0xCu);
    }
    const Ptr<Object_08808D54> value = hObject_the_class(game);
    if (value != 0u) gt_core_object_retain_weak(game, value);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, value);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A1CA40u);
    register_native_method(game, self, text_08CAA278, 0x08A1C704u);
    register_native_method(game, self, text_08CAA28C, 0x08A1C3B0u);
    return register_attribute_with_one_handler(game, self, text_08CAA2A0, 0x08A1C408u, 0u);
}

// (object): zeroes 0x600 bytes at the object, stores the kind for the global index at 0x08D69524 at +4, calls
// 0x08B2ED74 for the record at +8, stores 0x600 at +0 and four 0x08B2E314 results at +0xC..+0x18.
GT_FUNCTION(0x08A1CDBCu, fill_info_block, Void, (Game &game, Ptr<Object_08A1CDBC> object)) {
    GT_FRAME(0x10u);
    gt_libc_memset(game, pointer_cast<u8>(object), 0u, 0x600u);
    const u32 index = g_language_setting->language_index;
    u32 kind = 0u;
    if (index < 0xDu) {
        const u32 entry = methods_08C8E464[index];
        switch (entry) {
        case 0x08A1CE08u: kind = 0xBu; break;
        case 0x08A1CE10u: kind = 0u; break;
        case 0x08A1CE18u: kind = 1u; break;
        case 0x08A1CE20u: kind = 2u; break;
        case 0x08A1CE28u: kind = 3u; break;
        case 0x08A1CE30u: kind = 4u; break;
        case 0x08A1CE38u: kind = 5u; break;
        case 0x08A1CE40u: kind = 6u; break;
        case 0x08A1CE48u: kind = 7u; break;
        case 0x08A1CE50u: kind = 8u; break;
        case 0x08A1CE58u: kind = 9u; break;
        case 0x08A1CE60u: kind = 0xAu; break;
        default: break;
        }
    }
    object->kind = kind;
    func_08B2ED74(game, 9u, object + 8u);
    object->f0 = 0x600u;
    object->first_priority = get_ranged_priority(game, 5u, 0xFFFFFFFFu);
    object->second_priority = get_ranged_priority(game, 3u, 2u);
    object->third_priority = get_ranged_priority(game, 3u, 0u);
    object->fourth_priority = get_ranged_priority(game, 6u, 0xFFFFFFFFu);
}

// (out holder, count, args): a script native; does nothing for count <= 0. Takes the object at args[0], calls its
// virtual +0xDC and +0xD8, fills four words through 0x08A1EC18, calls 0x08AF771C and 0x08AF7B0C, builds two strings
// from 0x08CF6ED8, puts them into a map cell (0x08A6BA44 / 0x08A6BBE8) and moves the result into `out`.
GT_FUNCTION(0x08A1F328u, MAX_LAPTIME1000_LoadTextureSetFromMemory, Void, (Game &game, u32 out, s32 count, Ptr<Object_08A1F328_2> args)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A1EC18_3, local_8, 8u);
    GT_LOCAL(Object_08A1EC18_5, local_10, 0x10u);
    if (count <= 0) return;
    const auto object = [&]() {
        const u32 value = args->f0;
        if (value == 0u) gt_core_null_object_check(game);
        return value;
    };
    u32 object_handle = object();
    const u32 slot_dc = Ptr<Object_08A1F328_object_handle>(object_handle)->f0->fDC;
    const Ptr<Object_08A1EC18> primary = call_pointer(game, slot_dc, {object_handle, 0u}).v0;
    object_handle = object();
    const u32 slot_d8 = Ptr<Object_08A1F328_object_handle_v2>(object_handle)->f0->fD8;
    const u32 secondary = call_pointer(game, slot_d8, {object_handle}).v0;
    put(game, frame.at(4u), 0u);
    local_8.f0 = 0u;
    put(game, frame.at(0xCu), 0u);
    local_10.f0 = 0u;
    split_buffer_into_copies(game, primary, secondary, frame.at(4u), &local_8, frame.at(0xCu), &local_10);
    const Ptr<Object_0890153C> target = word(game, frame.at(4u));
    relocate_track_block(game, target, word(game, frame.at(0xCu)));
    place_all_textures(game, target, 0xFFFFFFFFu);
    GT_LOCAL(Object_08A5BAD8, name_one, 0x14u);
    GT_LOCAL(u32, scratch, 0x20u);
    Holder_copy_2(game, address_of(name_one), &g_empty_holder);
    create_blob_holder_2(game, &scratch, pointer_cast<Object_0880D054_2>(target), local_8.f0, 0u);
    if (address_of(name_one) != address_of(scratch)) gt_core_holder_reset(game, &name_one, scratch);
    gt_core_holder_destroy(game, &scratch);
    GT_LOCAL(Object_08A5BAD8, name_two, 0x18u);
    Holder_copy_2(game, address_of(name_two), &g_empty_holder);
    create_blob_holder_2(game, &scratch, word(game, frame.at(0xCu)), local_10.f0, 0u);
    if (address_of(name_two) != address_of(scratch)) gt_core_holder_reset(game, &name_two, scratch);
    gt_core_holder_destroy(game, &scratch);
    GT_LOCAL(u32, cell, 0x1Cu);
    func_08A6BA44(game, &cell);
    u32 slot = get_or_insert_value_by_text(game, &cell, text_08CAA624);
    if (slot != address_of(name_one)) gt_core_holder_reset(game, slot, name_one.core);
    slot = get_or_insert_value_by_text(game, &cell, text_08CAA62C);
    if (slot != address_of(name_two)) gt_core_holder_reset(game, slot, name_two.core);
    Holder_copy_3(game, address_of(local_0), &cell);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &cell);
    gt_core_holder_destroy(game, &name_two.core);
    gt_core_holder_destroy(game, &name_one.core);
}

} // namespace gt::game
