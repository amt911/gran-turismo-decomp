// Structured rewrites of functions from 0886ECD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, arg, command): unless 0x0886B1CC accepts self+0x1C, asks 0x0886A9A0 for objects 2 and 5 and dispatches on the command's tag
// (DCOP, DCOT, POSX, POSY, POSZ, CAMS, CMOF, ANIM) to the matching scene setter or handler.
GT_FUNCTION(0x0886ECD4u, Class_08CBF7D8_handle_tagged_command, Void, (Game &game, Ptr<Object_0886E980> self, Ptr<Object_0886ECD4_1> arg, u32 command)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(Object_08AC2A8C_1, local_3C, 0x3Cu);
    if (handle_tagged_message(game, self->message_handler, arg, command) != 0u) return;
    const Ptr<Object_088725E4> mode2 = get_child(game, pointer_cast<Object_0886A9A0>(self), 2u);
    const u32 mode5 = get_child(game, pointer_cast<Object_0886A9A0>(self), 5u);
    const u32 tag = func_08AC2690(game, command);
    if (tag == 0x44434F50u) {
        lookup_variable_stride_entry(game, frame.at(0x10u), command, 0u);
        store_value_with_fallback(game, frame.at(0x10u), frame.at(0u), 0u);
        func_08AC26DC(game);
        lookup_variable_stride_entry(game, frame.at(0xCu), command, 1u);
        read_kind_four_or_default(game, frame.at(0xCu), &local_3C, 0u);
        func_08AC26DC(game);
        set_flag_and_text_2(game, self->child, u8_at(game, frame.at(0u)), local_3C.f0);
        return;
    }
    if (tag == 0x44434F54u) {
        lookup_variable_stride_entry(game, frame.at(8u), command, 0u);
        store_value_with_fallback(game, frame.at(8u), frame.at(0u), 0u);
        func_08AC26DC(game);
        lookup_variable_stride_entry(game, frame.at(4u), command, 1u);
        read_kind_four_or_default(game, frame.at(4u), &local_3C, 0u);
        func_08AC26DC(game);
        set_item_flag_and_name(game, self->child, u8_at(game, frame.at(0u)), local_3C.f0);
        return;
    }
    if (tag == 0x504F5358u || tag == 0x504F5359u || tag == 0x504F535Au) {
        if (mode2 == 0u) return;
        const u32 first = frame.at(tag == 0x504F5358u ? 0x38u : tag == 0x504F5359u ? 0x30u : 0x28u);
        const u32 second = frame.at(tag == 0x504F5358u ? 0x34u : tag == 0x504F5359u ? 0x2Cu : 0x24u);
        lookup_variable_stride_entry(game, first, command, 0u);
        func_08AC28E8(game, first);
        func_08AC26DC(game);
        lookup_variable_stride_entry(game, second, command, 1u);
        const u32 value = func_08AC2900(game, second);
        func_08AC26DC(game);
        invoke_method_by_dotted_path(game, self->message_handler, frame.at(0x40u), value);
        return;
    }
    if (tag == 0x43414D53u) {
        GT_LOCAL(Object_08AC2894, first, 0x20u);
        const Ptr<Object_08872150> scene = self->child;
        lookup_variable_stride_entry(game, address_of(first), command, 0u);
        const u32 flag = has_nonzero_target_word(game, &first);
        scene->f7C = flag;
        func_08AC26DC(game);
        GT_LOCAL(Object_08AC28E8, second, 0x1Cu);
        const Ptr<Object_08872150> target = self->child;
        lookup_variable_stride_entry(game, address_of(second), command, 1u);
        const float value = func_08AC28E8(game, &second);
        target->f80 = value;
        func_08AC26DC(game);
        const Ptr<Object_08872150> current = self->child;
        current->f84 = 1.0f;
        return;
    }
    if (tag == 0x434D4F46u) {
        lookup_variable_stride_entry(game, frame.at(0x18u), command, 0u);
        store_value_with_fallback(game, frame.at(0x18u), frame.at(0u), 0u);
        func_08AC26DC(game);
        lookup_variable_stride_entry(game, frame.at(0x14u), command, 1u);
        read_kind_four_or_default(game, frame.at(0x14u), &local_3C, 0u);
        func_08AC26DC(game);
        set_enabled_and_path(game, self->child, u8_at(game, frame.at(0u)), local_3C.f0);
        return;
    }
    if (tag != 0x414E494Du) {
        // The last tag the original compared with on the way out.
        if (tag < 0x44434F50u) {
        } else if (tag < 0x504F5358u) {
        }
        return;
    }
    if (mode5 == 0u) return;
    if (mode2 != 0u) {
        const Ptr<Object_0886ECD4_table> table = arg->table;
        const u32 method = table->method;
        const u32 source = func_08AC26BC(game, command);
        const float fallback = call_address(game, method, {arg, source}).f0;
        const Ptr<Object_08872150> scene = self->child;
        set_value_transition(game, mode2, scene->f7C, scene->f80, fallback, scene->f84);
    }
    const Ptr<Object_08872150> scene = self->child;
    scene->f7C = 0u;
    const u32 block = frame.at(0x40u);
    const u32 flags = with_bit_field(word(game, block), 2u, 5u, 3u);
    put(game, block, flags);
    func_0886F854(game);
    func_0886F894(game);
}

// Releases the two owned objects at self+4 and self+8 (virtual 0x2C, field cleared), runs 0x08880874(self), releases the shared block at self+0x34,
// stores the vtable 0x08CBF368 at self+0x20, releases the block at self+0x18 and then the one at self+0x10 (its destroy is a tail call).
GT_FUNCTION(0x08880BACu, destroy_object_before_free, Void, (Game &game, Ptr<Object_08880874> self)) {
    u32 last;
    u32 table;
    {
        GT_FRAME(0x10u);
        const u32 first = self->f4;
        if (first != 0u) {
            call_virtual(game, first, 0x2Cu, {first});
            self->f4 = 0u;
        }
        const u32 second = self->f8;
        if (second != 0u) {
            call_virtual(game, second, 0x2Cu, {second});
            self->f8 = 0u;
        }
        release_owner_and_clear_flag(game, self);
        release_block(game, self->owner);
        const u32 block = self->block;
        self->method_table = methods_08CBF368;
        release_block(game, block);
        last = self->last;
        if (last == 0u) return;
        if (!count_down(game, last + 4u)) return;
        call_virtual(game, last, 8u, {last});
        if (!count_down(game, last + 8u)) return;
        table = Ptr<Object_088809E8_last>(last)->f0;
    }
    call_address(game, Ptr<Object_08880BAC_table>(table)->fC, {last});
}

// (dest, src): copies the four floats at src+0x10..+0x1C to dest+0..+0xC, calls 0x08B4A7EC(dest, a stack block holding the floats at
// src+0x30..+0x38 and a zero word) and stores the negated result at dest+0xC.
GT_FUNCTION(0x088822CCu, build_plane_from_normal_point, Void, (Game &game, Ptr<Vector4> dest, Ptr<Object_088822CC_1> src)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    dest->x = src->x;
    dest->y = src->y;
    bits(local_0.w) = 0u;
    dest->z = src->z;
    dest->w = src->w;
    const float z = src->point_z;
    const float x = src->point_x;
    const float y = src->point_y;
    local_0.z = z;
    local_0.x = x;
    local_0.y = y;
    const float result = -dot_vector4(game, dest, &local_0);
    dest->w = result;
}

// Detaches the object (a0): when its flag at +0x40 is set, closes and clears its handle at +0x44, clears the entry at
// table + (byte +0x25) * 8 + 0x10 and releases the reference-counted child at its +8, then clears +0x40. +0x18C is always cleared.
GT_FUNCTION(0x088858B0u, detach_and_release_archive, Void, (Game &game, Ptr<Object_088737EC> self)) {
    GT_FRAME(0x10u);
    if (self->container.f8[0u] != 0u) {
        const Ptr<Object_08AF7FF8_1> handle = bits(self->container.fC);
        if (handle != 0u) {
            pass_size_to_callback_if_unflagged(game, self->container.f8[0u], handle, 0x08884EF0u);
            self->container.fC = 0.0f;
        }
        const Ptr<Object_08AF8590> table = self->second_node.f8[0u];
        const u32 offset = u8_at(game, table + 0x25u) * 8u + 0x10u;
        const Ptr<Object_088858B0_slot> slot = table + offset;
        const u32 child = slot->child;
        slot->f4 = 0u;
        slot->child = 0u;
        release_block(game, child);
        self->container.f8[0u] = 0u;
    }
    put(game, self + 0x18Cu, 0u);
}

} // namespace gt::game
