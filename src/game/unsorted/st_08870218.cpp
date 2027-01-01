// Structured rewrites of functions from 08870218 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08870218 {

using namespace gt::game::structured;

namespace {

// Clears the two pairs of words at +8 and +0x10..+0x1C of one part of the object 0x08871908 builds, and its low three flag bits.
static void reset_part_310(Game &game, u32 part) {
    for (u32 offset = 8u; offset <= 0x1Cu; offset += 4u) put(game, part + offset, 0u);
    put(game, part + 0x20u, word(game, part + 0x20u) & ~7u);
}

} // namespace

} // namespace st_08870218
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08870218;

// Destructor of the object at self: releases the child at +0x80 of the object at self+0xC (virtual +0x2C), then the object at
// self+0x10 (virtual +0, with the one at self+0xC), and continues in the base destructor 0x08B64654.
GT_FUNCTION(0x08870218u, Class_08CBF948_destroy_and_free, Void, (Game &game, Ptr<Object_08870210> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0886CBE8_1> owner = self->owner;
        self->method_table = methods_08CBF948;
        const Ptr<Object_08870218_child> child = owner->child;
        if (child != 0u) {
            call_virtual(game, child, 0x2Cu, {child});
            self->owner->child = 0u;
        }
        const Ptr<u32> next = self->f10;
        if (next != 0u) {
            call_virtual(game, next, 0u, {next, self->owner});
            self->f10 = 0u;
            self->owner = 0u;
        }
        self->method_table = methods_08CBF428;
    }
    operator_delete(game, self);
}

// Destructor of a node: releases the object at self+0x10 (virtual +0, with the one at self+0xC), clears both links and continues
// in the base destructor 0x08B64654.
GT_FUNCTION(0x08871338u, Class_08CBF9A0_destroy_and_free, Void, (Game &game, Ptr<Object_08871338> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CBF9A0;
        const Ptr<u32> next = self->shared_object;
        if (next != 0u) {
            call_virtual(game, next, 0u, {next, self->bound_holder});
            self->shared_object = 0u;
            self->bound_holder = 0u;
        }
        self->method_table = methods_08CBF428;
    }
    operator_delete(game, self);
}

// Unless flag (a1) is set: replaces the child held by the holder at self+0xC with the one object (a2) creates (its virtual +0x18),
// and binds the new child to self.
GT_FUNCTION(0x088713A4u, Class_08CBF9A0_replace_child, Void, (Game &game, Ptr<Object_08871338> self, u32 flag, u32 object)) {
    Ptr<Object_088713A4_attached> child = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x20u);
        if (flag != 0u) return;
        Ptr<Object_088713A4_bound_holder> holder = self->bound_holder;
        const Ptr<Object_088713A4_attached> old_child = holder->child;
        if (old_child != 0u) {
            call_virtual(game, old_child, 0x2Cu, {old_child});
            self->bound_holder->child = 0u;
            holder = self->bound_holder;
        }
        Ptr<Object_088713A4_attached> created = 0u;
        if (object != 0u) created = call_virtual(game, object, 0x18u, {object}).v0;
        holder->child = created;
        const Ptr<Object_088713A4_bound_holder> bound_holder = self->bound_holder;
        child = bound_holder->child;
        if (child == 0u) {
            return;
        }
        const u32 attach = child->table->f8;
        const u32 manager = get_offset_table_value(game, 5u);
        call_address(game, attach, {child, manager});
        const Ptr<Object_088713A4_attached> attached = self->bound_holder->child;
        call_virtual(game, attached, 0x14u, {attached, self});
        const Ptr<Object_088713A4_bound_holder> named_holder = self->bound_holder;
        const Ptr<Object_088713A4_attached> named = named_holder->child;
        call_virtual(game, named, 0x18u, {named, 0x08B96774u, named_holder});
        child = self->bound_holder->child;
        const Ptr<Object_088713A4_table> table = child->table;
        target = table->target;
    }
    call_address(game, target, {child});
}

// Initialises the node in the slot at a0: gives it a new 0x70-byte object of three parts, and sets up once the shared static
// object at 0x08D7537C that the node points to.
GT_FUNCTION(0x08871908u, func_08871908, Void, (Game &game, Ptr<Object_08871338> self)) {
    GT_FRAME(0x20u);
    func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
    self->method_table = methods_08CBF9A0;
    const Ptr<Object_088713A4_bound_holder> block = static_cast<u32>(operator_new(game, 0x70u));
    block->child = 0u;
    const Ptr<Object_08871794_a2> first_part = address_of(block->first_part);
    first_part->f0 = 1.0f;
    reset_part_310(game, first_part);
    first_part->f4 = 2.0f;
    const Ptr<Object_08871794_a1> second_part = address_of(block->second_part);
    second_part->f0 = 0.0f;
    reset_part_310(game, second_part);
    second_part->f4 = 1.0f;
    const Ptr<Object_08871794_a3> third_part = address_of(block->third_part);
    third_part->f0 = 0.0f;
    reset_part_310(game, third_part);
    third_part->f4 = 1.0f;
    first_part->flags |= 4u;
    self->bound_holder = block;
    const Ptr<s8> guard = &g_shared_object_is_ready;
    const Ptr<u32> shared = &g_shared_object_methods;
    const s32 initialised = *guard;
    if (initialised != 0) {
    } else if (static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        *shared = methods_08CBF9C8;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    self->shared_object = shared;
}

// Destructor of the object at self: releases the object at self+0x60 (virtual +0, with the value at self+0x5C), destroys the
// member at self+0xC and continues in the base destructor 0x08B64654.
GT_FUNCTION(0x08872150u, Class_08CBFA00_destroy_and_free, Void, (Game &game, Ptr<Object_08872150> self)) {
    {
        GT_FRAME(0x10u);
        self->vectors.method_table = pointer_cast<Object_08872548_table>(methods_08CBFA2C);
        self->position.x = float_of(methods_08CBFA00);
        const Ptr<u32> owned = self->pair_slot.vtable;
        if (owned != 0u) {
            call_virtual(game, owned, 0u, {owned, self->pair_slot.pair});
            self->pair_slot.vtable = 0u;
            self->pair_slot.pair = 0u;
        }
        self->vectors.method_table = pointer_cast<Object_08872548_table>(methods_08CD7310);
        func_08AF484C(game, self + 0xCu);
        self->position.x = float_of(methods_08CBF428);
    }
    operator_delete(game, self);
}

// Builds two 4-float vectors, {0, 0, -f12, 1} and {0, 1, 0, 0}, transforms both by the matrix made from the position (a1) and the
// three angles (a2), and hands the position and both results to the member at self+0xC.
GT_FUNCTION(0x088726B8u, set_position_target_and_up, Void, (Game &game, u32 self, Ptr<Object_088726B8_1> position, Ptr<Vector3> angles, float number)) {
    const float depth = -number;
    GT_FRAME(0xD0u);
    GT_LOCAL(Object_08AF43D0_1, point, 0u);
    const u32 up = frame.at(0x10u);
    const u32 matrix = frame.at(0x20u);
    const u32 translation = frame.at(0x60u);
    const u32 member = self + 0xCu;
    point.z = bits_of(depth);
    point.w = bits_of(1.0f);
    put_float(game, up + 4u, 1.0f);
    point.x = 0u;
    point.y = 0u;
    put(game, up, 0u);
    put(game, up + 8u, 0u);
    put(game, up + 0xCu, 0u);
    func_08B4E648(game, matrix);
    const u32 x = position->x;
    const u32 y = position->y;
    const u32 z = position->z;
    put(game, translation + 0x30u, x);
    put(game, translation + 0x34u, y);
    put(game, translation + 0x38u, z);
    put_float(game, translation + 0x3Cu, 1.0f);
    put_float(game, translation, 1.0f);
    put_float(game, translation + 0x14u, 1.0f);
    put_float(game, translation + 0x28u, 1.0f);
    put(game, translation + 0x10u, 0u);
    put(game, translation + 0x20u, 0u);
    put(game, translation + 4u, 0u);
    put(game, translation + 0x24u, 0u);
    put(game, translation + 8u, 0u);
    put(game, translation + 0x18u, 0u);
    put(game, translation + 0xCu, 0u);
    put(game, translation + 0x1Cu, 0u);
    put(game, translation + 0x2Cu, 0u);
    func_08B4E9D4(game, matrix, translation);
    rotate_about_y(game, matrix, angles->y);
    rotate_about_x(game, matrix, angles->x);
    rotate_about_z(game, matrix, angles->z);
    transform_vector4_by_matrix(game, address_of(point), matrix, address_of(point));
    // The second matrix is made from whatever that call left in a1: the original does not load it again.
    func_08B4E648(game, matrix);
    rotate_about_y(game, matrix, angles->y);
    rotate_about_x(game, matrix, angles->x);
    rotate_about_z(game, matrix, angles->z);
    transform_vector4_by_matrix(game, up, matrix, up);
    set_position_3(game, member, pointer_cast<Object_08AF43B4_1>(position));
    set_forward_vector(game, member, &point);
    set_up_vector(game, member, up);
}

// When the byte at self+0x74 is set, hands the matrices made from self+0x80 and self+0xC0 to the target (a1) and clears it.
GT_FUNCTION(0x088728C0u, apply_pending_view_matrices, Void, (Game &game, Ptr<Object_08872054> self, Ptr<Object_08872548_1> output)) {
    GT_FRAME(0x90u);
    const u32 pending = self->pending;
    if (pending == 0u) return;
    const u32 first = frame.at(0x40u);
    GT_LOCAL(Object_08AF4504_1, second, 0u);
    copy_matrix4_vfpu(game, first, self + 0x80u);
    set_look_at_pulled_back(game, output, first, 1.0f);
    copy_matrix4_vfpu(game, address_of(second), self + 0xC0u);
    get_perspective_parameters(game, pointer_cast<Object_08872834_1>(output), &second);
    self->pending = 0u;
}

// Sets bit 1 of the flags of the object at self+0x5C to enabled (enabled_word), then assigns the C string (a2) to its member at +0x104 when
// it is not empty; otherwise 0x08B958A8 builds a temporary string from that member, which is released at once.
GT_FUNCTION(0x08873194u, set_enabled_and_path, Void, (Game &game, Ptr<Object_08872150> self, u32 enabled_word, Ptr<u8> source)) {
    const u32 enabled = enabled_word & 0xFFu;
    GT_FRAME(0x20u);
    const u32 empty_string = data_shared_empty_cell;
    const Ptr<Object_08872548> object = self->pair_slot.pair;
    object->options = with_bit_field(object->options, enabled, 1u, 1u);
    if (source != 0u && *source != 0u) {
        const Ptr<Object_08872548> target = self->pair_slot.pair;
        const u32 length = gt_libc_strlen(game, source);
        assign_chars_2(game, address_of(target->name), source, length);
        return;
    }
    const Ptr<Object_08872548> target = self->pair_slot.pair;
    put(game, frame.at(4u), empty_string + 0xCu);
    swap_string_data(game, frame.at(4u), address_of(target->name));
    const u32 data = word(game, frame.at(4u));
    const u32 string = data - 0xCu;
    if (string == empty_string) return;
    if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    free_memory_3(game, string);
}

// Releases the shared pointers whose control blocks are at self+0x18 and then self+0x10; the last destroy call is a tail call.
GT_FUNCTION(0x08873FA4u, release_two_shared_pointers_2, Void, (Game &game, Ptr<Object_08873FA4> self)) {
    Ptr<Object_08873FA4_block> block = 0u;
    {
        GT_FRAME(0x10u);
        release_block(game, self->block_id);
        block = self->block;
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const Ptr<Object_08873FA4_table> table = block->method_table;
    const u32 target = table->target;
    call_address(game, target, {block});
}

} // namespace gt::game
