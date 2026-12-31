// Structured rewrites of functions from 089192D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (a0 = object, arg1, arg3 = value): 0x089261BC picks between the 3 and 0xC data blocks of 0x089277A4(word(object+0x1E0), kind);
// copies the 0x1D0 bytes at source+0x10 to object+0x10, then the four floats at object+0x50 to object+0x1E4. v0 = object+0x50.
GT_FUNCTION(0x089192D8u, Class_08CC5B40_copy_selected_data_block, Word, (Game &game, Ptr<Object_08918EF4> object, Ptr<Object_08865F04_2> arg1, u32, u32 arg3)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 choice = is_entry_vehicle_with_flag(game, object, arg1, arg3);
    u32 source;
    if (choice != 0u) {
        source = func_089277A4(game, object->f1E0, 0x3u);
    } else {
        source = func_089277A4(game, object->f1E0, 0xCu);
    }
    for (u32 offset = 0x10u; offset != 0x1E0u; offset += 0x10u) {
        const u32 first = word(game, source + offset);
        const u32 second = word(game, source + offset + 0x4u);
        const u32 third = word(game, source + offset + 0x8u);
        const u32 fourth = word(game, source + offset + 0xCu);
        put(game, object + offset, first);
        put(game, object + offset + 0x4u, second);
        put(game, object + offset + 0x8u, third);
        put(game, object + offset + 0xCu, fourth);
    }
    const Ptr<Vector4> floats = address_of(object->f50);
    const Ptr<Vector4> copy = address_of(object->f1E4);
    copy->x = floats->x;
    copy->y = floats->y;
    copy->z = floats->z;
    copy->w = floats->w;
    return floats;
}

// (a0 = object): runs 0x08926C2C(object), then stores 10.0f at object+0xA8; v0 is the call's result.
GT_FUNCTION(0x0891A508u, Class_08CC5B98_reset_rig_and_set_ten, Word, (Game &game, Ptr<Object_0891A454> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 result = reset_camera_rig(game, pointer_cast<Object_08926C2C>(self));
    self->ten = 10.0f;
    return result;
}

// (a0 = object): virtual call slot 0x44 of the object with (object), then tail-calls 0x089262EC with word(object+0x1F8).
GT_FUNCTION(0x0891A660u, Class_08CC5BF0_call_virtual_then_forward, Word, (Game &game, Ptr<Object_0891A568> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call_virtual(game, self, 0x44u, {self});
    frame.close();
    return call_method_along_chain(game, pointer_cast<Object_089262EC>(self->child));
}

// (self = owner): tail-calls virtual slot 0x14 on the member pointer at owner+0x1FC with the same arguments.
GT_FUNCTION(0x0891C64Cu, func_0891C64C, Word, (Game &game, Ptr<Object_0891C614> self)) {
    const Ptr<Object_0891FC34_3> member = self->member_list;
    const Ptr<Object_0891C64C_table> table = member->method_table;
    low_word_before(game, table);
    return call_address(game, table->f14, {member}).v0;
}

// (self = owner): tail-calls virtual slot 0x1C on the member pointer at owner+0x1FC with the same arguments.
GT_FUNCTION(0x0891C660u, func_0891C660, Word, (Game &game, Ptr<Object_0891C614> self)) {
    const Ptr<Object_0891FC34_3> member = self->member_list;
    const Ptr<Object_0891C64C_table> table = member->method_table;
    low_word_before(game, table);
    return call_address(game, table->f1C, {member}).v0;
}

// (self = owner): if the member pointer at owner+0x1FC is null, returns it (v0 = 0); else tail-calls its virtual slot 0x38.
GT_FUNCTION(0x0891C67Cu, Class_08CC5D18_call_member_virtual_if_present, Word, (Game &game, Ptr<Object_0891C614> self)) {
    const Ptr<Object_0891FC34_3> object = self->member_list;
    if (object == 0u) {
        return object;
    }
    const Ptr<Object_0891C64C_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->member_call_handler, {object}).v0;
}

// (a0 = this): 0x08926C2C(this), then this+0x224 = -1, byte +0x22C = 0, +0x218 = +0x21C = +0x228 = 0; v0 = -1.
GT_FUNCTION(0x0891C724u, Class_08CC5D70_reset_rig_and_state, Word, (Game &game, Ptr<Object_0891C6A0> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    reset_camera_rig(game, pointer_cast<Object_08926C2C>(self));
    self->mode_index = 0xFFFFFFFFu;
    self->f22C = 0u;
    self->elapsed_time = 0.0f;
    self->phase_index = 0u;
    self->scaled_value = 0u;
    return 0xFFFFFFFFu;
}

// (a0 = object): 0x08926C2C(object), then clears three records at +0x1F8, +0x204, +0x210 (third +8 = 1.0f) and +0x238, +0x23C; v0 = object+0x1F8.
GT_FUNCTION(0x0891C840u, Class_08CC5CC0_reset_rig_and_vectors, Word, (Game &game, Ptr<Object_0891C578> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    reset_camera_rig(game, pointer_cast<Object_08926C2C>(self));
    const Ptr<Vector3> first = address_of(self->row_a);
    const Ptr<Vector3> second = address_of(self->row_b);
    const Ptr<Vector3> third = address_of(self->row_c);
    first->z = 0.0f;
    first->y = 0.0f;
    second->z = 0.0f;
    second->y = 0.0f;
    third->z = 1.0f;
    third->y = 0.0f;
    first->x = 0.0f;
    second->x = 0.0f;
    self->phase = 0u;
    third->x = 0.0f;
    self->step_accumulator = 0.0f;
    return first;
}

// (a0 = object): 0x08926D60(object), vtable 0x08CC5D70 at +0, fields zeroed, 46.0f at +0x210, -1 at +0x224; v0 = -1.
GT_FUNCTION(0x0891E198u, Class_08CC5D70_construct, Word, (Game &game, Ptr<Object_0891C6A0> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    Class_08CC60B8_construct_2(game, pointer_cast<u32>(self));
    self->method_table = pointer_cast<Object_0891C6A0_0>(methods_08CC5D70);
    self->eye.f0[0u] = 0u;
    self->eye.f0[2u] = 0u;
    self->eye.f0[1u] = 0u;
    self->eye.f0[3u] = 0u;
    self->eye.f0[5u] = 0u;
    self->eye.f0[4u] = 0u;
    self->f210 = 46.0f;
    self->mode_index = 0xFFFFFFFFu;
    self->mode = 0u;
    self->f214 = 0.0f;
    self->elapsed_time = 0.0f;
    self->phase_index = 0u;
    self->f220 = 0u;
    self->scaled_value = 0u;
    self->f22C = 0u;
    self->weight = 0.0f;
    self->phase = 0.0f;
    return 0xFFFFFFFFu;
}

// (a0 = this, arg1, arg2 = b, arg3 = c, arg4 = d): base constructor 0x08925FE4(this, arg1), vtable 0x08CC5E80 at +0, +0xC = d, +0x8 = c, +0x10 = b.
GT_FUNCTION(0x0891FC34u, Class_08CC5E80_construct, Void, (Game &game, Ptr<Object_0891FC34> self, u32 arg1, Ptr<Object_0891FC34_2> b, Ptr<Object_0891FC34_3> c, u32 d)) {
    GT_FRAME(0x20u);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), arg1);
    self->flags = d;
    self->method_table = methods_08CC5E80;
    self->scene = c;
    self->position = b;
}

// (a0 = self, arg1..arg3, arg4): 0x08925FE4(self, arg1, arg2, arg3), vtable 0x08CC5E80 at +0,
// +0xC = arg4, +0x8 = arg3, +0x10 = arg2; v0 = 0x08CC5E80.
GT_FUNCTION(0x08920154u, Class_08CC5E80_construct_2, Word, (Game &game, Ptr<Object_0891FC34> self, u32 arg1, Ptr<Object_0891FC34_2> arg2, Ptr<Object_0891FC34_3> arg3, u32 arg4)) {
    GT_FRAME(0x20u);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), arg1);
    self->flags = arg4;
    self->method_table = methods_08CC5E80;
    self->scene = arg3;
    self->position = arg2;
    return methods_08CC5E80;
}

// (a0 = self, arg1, arg2 = value): base constructor 0x08925FE4(self, arg1), then +8 = value and vtable 0x08CC5FA0 at +0; v0 = 0x08CC5FA0.
GT_FUNCTION(0x089203D8u, Class_08CC5FA0_construct_2, Word, (Game &game, Ptr<Object_0891FD28> self, u32 arg1, Ptr<Object_0891FC34_3> value)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), arg1);
    self->f8 = value;
    self->method_table = methods_08CC5FA0;
    return methods_08CC5FA0;
}

} // namespace gt::game
