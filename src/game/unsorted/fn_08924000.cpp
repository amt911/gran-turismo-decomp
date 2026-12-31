// Functions from 08924000 on, in address order.
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x08924268 (self = a0, src = a1): the orientation pass of Class_08CC5F20_update_camera_orientation with its own coefficient tables
// (0x08CF2850 / 0x08CF2840) and without that function's 0x08CF3668 preamble. (src[0x50], src[0x54]) go to sp+0x60..;
// sp+0x68 / sp+0x6C are read without ever being written by this function (stack garbage the original reads too: both
// runs see the same RAM at the same address). self[0x2C] == 1 copies the pair and those two words to self+0xC..+0x18 and
// clears the flag. Then subtract_vector4 / the [-pi, pi] wrap / multiply_vector4_componentwise / subtract_vector4 / scale_vector4
// (f12 = D_08CDDD68) / add_vector4 update the vector at self+0x1C and then the one at self+0xC, self[0xC] and
// self[0x10] are wrapped again, and the matrix at src+0xC0 is built from sp+0x80 (identity with the position
// src[0x40..0x48] in its last column) and turned by rotate_about_y (f12 = self[0x10]) and rotate_about_x (f12 = self[0xC]).
// v0 is the last callee's.
GT_FUNCTION(0x08924268u, Class_08CC5F40_smooth_camera_orientation, Word, (Game &game, Ptr<Object_0892125C> self, Ptr<Object_08924268_1> src)) {
    constexpr float kPi = 3.14159274101257324f;
    constexpr float kTwoPi = 6.28318548202514648f;
    GT_FRAME(0xE0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const float x_in = src->x_input;
    const float y_in = src->y_input;
    const float z_extra = float_at(game, at(0x68u));
    const float w_extra = float_at(game, at(0x6Cu));
    put_float(game, at(0x60u), x_in);
    put_float(game, at(0x64u), y_in);
    const Ptr<Vector4> vector = address_of(self->orientation_vector);
    if (self->f2C == 1u) {
        self->orientation_vector.x = x_in;
        vector->y = y_in;
        vector->z = z_extra;
        vector->w = w_extra;
        self->f2C = 0u;
    }
    put_float(game, at(0x50u), x_in);
    put_float(game, at(0x54u), y_in);
    put_float(game, at(0x58u), z_extra);
    put_float(game, at(0x5Cu), w_extra);
    subtract_vector4(game, at(0x50u), at(0x50u), address_of(vector->x));
    // The four components wrapped into [-pi, pi], one by one (the branch targets skip the pair partner's reload).
    float x = float_at(game, at(0x50u));
    float y = float_at(game, at(0x54u));
    put_float(game, at(0x74u), y);
    const float z = float_at(game, at(0x58u));
    const float w = float_at(game, at(0x5Cu));
    put_float(game, at(0x70u), x);
    put_float(game, at(0x78u), z);
    put_float(game, at(0x7Cu), w);
    if (kPi < x) {
        put_float(game, at(0x70u), x - kTwoPi);
    } else if (x < -kPi) {
        put_float(game, at(0x70u), x + kTwoPi);
    }
    y = float_at(game, at(0x74u));
    if (kPi < y) {
        y = y - kTwoPi;
        put_float(game, at(0x74u), y);
    } else if (y < -kPi) {
        y = y + kTwoPi;
        put_float(game, at(0x74u), y);
    }
    const float wrapped_x = float_at(game, at(0x70u));
    put_float(game, at(0x34u), y);
    const float wrapped_w = float_at(game, at(0x7Cu));
    put_float(game, at(0x30u), wrapped_x);
    const Ptr<Vector4> rotation = address_of(self->rotation);
    const float wrapped_z = float_at(game, at(0x78u));
    put_float(game, at(0x3Cu), wrapped_w);
    put_float(game, at(0x38u), wrapped_z);
    multiply_vector4_componentwise(game, at(0x30u), at(0x30u), &g_camera_orientation_scale_30);
    // The vector at self+0x1C through the second table, then the product of the two turns.
    put_float(game, at(0x28u), rotation->z);
    put_float(game, at(0x2Cu), rotation->w);
    put_float(game, at(0x20u), rotation->x);
    put_float(game, at(0x24u), rotation->y);
    multiply_vector4_componentwise(game, at(0x20u), at(0x20u), &g_camera_orientation_scale_20);
    put_float(game, at(0x40u), float_at(game, at(0x30u)));
    put_float(game, at(0x44u), float_at(game, at(0x34u)));
    put_float(game, at(0x48u), float_at(game, at(0x38u)));
    put_float(game, at(0x4Cu), float_at(game, at(0x3Cu)));
    subtract_vector4(game, at(0x40u), at(0x40u), at(0x20u));
    put_float(game, at(0x10u), float_at(game, at(0x40u)));
    put_float(game, at(0x14u), float_at(game, at(0x44u)));
    put_float(game, at(0x18u), float_at(game, at(0x48u)));
    put_float(game, at(0x1Cu), float_at(game, at(0x4Cu)));
    // The same four floats go back to sp+0x70..0x7C, where nothing reads them again.
    put_float(game, at(0x70u), float_at(game, at(0x40u)));
    put_float(game, at(0x74u), float_at(game, at(0x44u)));
    put_float(game, at(0x78u), float_at(game, at(0x48u)));
    put_float(game, at(0x7Cu), float_at(game, at(0x4Cu)));
    scale_vector4(game, at(0x10u), g_frame_step);
    add_vector4(game, address_of(rotation->x), address_of(rotation->x), at(0x10u));
    put_float(game, at(0x4u), rotation->y);
    put_float(game, at(0x8u), rotation->z);
    put_float(game, at(0x0u), rotation->x);
    put_float(game, at(0xCu), rotation->w);
    scale_vector4(game, at(0x0u), g_frame_step);
    add_vector4(game, address_of(vector->x), address_of(vector->x), at(0x0u));
    float angle_x = vector->x;
    if (kPi < angle_x) {
        vector->x = angle_x - kTwoPi;
    } else if (angle_x < -kPi) {
        vector->x = angle_x + kTwoPi;
    }
    float angle_y = vector->y;
    const Ptr<float> second = address_of(vector->y);
    if (kPi < angle_y) {
        *second = angle_y - kTwoPi;
    } else if (angle_y < -kPi) {
        *second = angle_y + kTwoPi;
    }
    // The translation matrix from the position at src+0x40..0x48 (identity, the position in the last column).
    const u32 matrix = src + 0xC0u;
    put_float(game, at(0xB0u), src->f40);
    put_float(game, at(0xB4u), src->f44);
    put_float(game, at(0xB8u), src->f48);
    put_float(game, at(0xBCu), 1.0f);
    put_float(game, at(0x80u), 1.0f);
    put_float(game, at(0x94u), 1.0f);
    put_float(game, at(0xA8u), 1.0f);
    put(game, at(0x90u), 0u);
    put(game, at(0xA0u), 0u);
    put(game, at(0x84u), 0u);
    put(game, at(0xA4u), 0u);
    put(game, at(0x88u), 0u);
    put(game, at(0x98u), 0u);
    put(game, at(0x8Cu), 0u);
    put(game, at(0x9Cu), 0u);
    put(game, at(0xACu), 0u);
    func_08B4E9D4(game, matrix, at(0x80u));
    rotate_about_y(game, matrix, *second);
    return rotate_about_x(game, matrix, vector->x);
}

// 0x089248A8 (a0 = object, a2 / a3 = two words kept at +8 / +0xC): constructor. Vtable 0x08CC5FC0, ten members of 0x2C bytes
// initialised by 0x089263EC (the vtable words 0x08CC61C0 / 0x08CC6198 / 0x08CC6150 stored after each call), two runs of
// three by 0x08926398, four bound to 0x08CDDC60 by 0x08926488, two more by 0x08926514 (0x08CDDC18 when a3 == 2, else
// 0x08CDDC30), then three iterations of two virtual slot-8 calls. v0 = object + 0x1D0.
GT_FUNCTION(0x089248A8u, func_089248A8, Word, (Game &game, Ptr<Object_08920E78_1> self, u32 value, Ptr<Object_0891FC34_3> at_eight, u32 at_twelve)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08926440> member10 = address_of(self->ground_x);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    self->method_table = methods_08CC5FC0;
    Class_08CC6130_construct_2(game, pointer_cast<Object_08926398>(member10));
    self->ground_x.method_table = methods_08CC61C0;
    Class_08CC6130_construct_2(game, self + 0x3Cu);
    self->ground_y.method_table = methods_08CC61C0;
    Class_08CC6130_construct_2(game, address_of(self->f68));
    self->f68.method_table = pointer_cast<Object_08926398_0>(methods_08CC61C0);
    Class_08CC6130_construct_2(game, address_of(self->f94));
    self->f94.method_table = pointer_cast<Object_08926398_0>(methods_08CC61C0);
    Class_08CC6130_construct_2(game, self + 0xC0u);
    self->pitch_slip.method_table = methods_08CC61C0;
    Class_08CC6130_construct_2(game, self + 0xECu);
    self->yaw_slip.method_table = methods_08CC61C0;
    Class_08CC6130_construct_2(game, self + 0x118u);
    self->pitch_engine.method_table = methods_08CC6198;
    Class_08CC6130_construct_2(game, self + 0x144u);
    self->pitch_engine.extra_value.method_table = methods_08CC6150;
    Class_08CC6130_construct_2(game, self + 0x174u);
    self->yaw_engine.method_table = methods_08CC6198;
    Class_08CC6130_construct_2(game, self + 0x1A0u);
    self->yaw_engine.extra_value.method_table = methods_08CC6150;
    for (u32 i = 0; i < 3u; ++i) Class_08CC6130_construct(game, address_of(self->filters[i]));
    for (u32 i = 0; i < 3u; ++i) Class_08CC6130_construct(game, address_of(self->filters[i + 3u]));
    self->f8 = at_eight;
    self->fC = at_twelve;
    set_values_and_notify(game, pointer_cast<Object_08926488>(member10), &g_08CDDC60, 1u);
    set_values_and_notify(game, self + 0x3Cu, &g_08CDDC60, 1u);
    set_values_and_notify(game, self + 0xC0u, &g_08CDDC60, 1u);
    set_values_and_notify(game, self + 0xECu, &g_08CDDC60, 1u);
    if (at_twelve == 2u) {
        Class_08CC6198_set_values_and_reset_extra(game, address_of(self->pitch_engine), &g_08CDDC18, 1u);
        Class_08CC6198_set_values_and_reset_extra(game, address_of(self->yaw_engine), &g_08CDDC18, 1u);
    } else {
        Class_08CC6198_set_values_and_reset_extra(game, address_of(self->pitch_engine), &g_08CDDC30, 1u);
        Class_08CC6198_set_values_and_reset_extra(game, address_of(self->yaw_engine), &g_08CDDC30, 1u);
    }
    for (u32 i = 0; i < 3u; ++i) {
        const Ptr<Object_08926398> first = address_of(self->filters[i]);
        const Ptr<Object_08926398> second = address_of(self->filters[i + 3u]);
        call_pointer(game, first->method_table->f8, {first, data_08CDDC00, 1u});
        call_pointer(game, second->method_table->f8, {second, data_08CDDBE8, 1u});
    }
    self->f1D0.f0 = 0u;
    self->f1D0.y = 0u;
    self->f1D0.z = 0u;
    self->f1D0.w = 0u;
    return self + 0x1D0u;
}

// 0x08924DB8 (a0 = the object): the constructor of a 0x2E8-byte scene sub-object. 0x08926D60 builds the base, then the
// vtable (0x08CC5DC8) and every field up to +0x284 are written (the two float defaults 50.0f at +0x218 / +0x238 and
// 33.0f at +0x1F8, the 13 zeroed words +0x250..+0x280), and 36 sub-objects are allocated (0x08B62344) and built by
// their constructors; the ones at +0x250..+0x280 are the 13 wired here. v0 = the last constructor's answer.
GT_FUNCTION(0x08924DB8u, construct_scene_subobjects, Void, (Game &game, Ptr<Object_0891FC34_3> self)) {
    constexpr u32 kSmallVtable = methods_08CC5E20;
    constexpr u32 kSmallVtable2 = methods_08CC5E40;
    constexpr u32 kSmallVtable3 = methods_08CC5E60;
    GT_FRAME(0x20u);
    const Ptr<Object_0891FC34_2> tail = address_of(self->camera_state);
    const Ptr<Object_0891FC34_2> second_tail = address_of(self->f220);
    const Ptr<Object_08924DB8_first_quad> first_quad = self + 0x20Cu;
    const Ptr<Object_08924DB8_second_quad> second_quad = self + 0x22Cu;

    Class_08CC60B8_construct_2(game, pointer_cast<u32>(self));
    self->method_table = pointer_cast<Object_0891C64C_table>(methods_08CC5DC8);
    self->index = 0xFFFFFFFFu;
    self->target_vehicle = 0u;
    self->f24C[0u] = 0u;
    self->f24C[1u] = 0u;
    self->f24C[2u] = 0u;
    self->f24C[3u] = 0u;
    self->state = 0u;
    tail->f0 = 0u;
    tail->f4 = 0u;
    tail->f8 = 0u;
    first_quad->f0 = 0u;
    first_quad->f4 = 0u;
    first_quad->f8 = 0u;
    tail->f18 = 50.0f;
    tail->f1C = 0u;
    self->key = 0u;
    second_tail->f0 = 0u;
    second_tail->f4 = 0u;
    second_tail->f8 = 0u;
    second_quad->f0 = 0u;
    second_quad->f4 = 0u;
    second_quad->f8 = 0u;
    second_tail->f18 = 50.0f;
    second_tail->f1C = 0u;
    self->f1F8 = 33.0f;
    for (u32 i = 0u; i < 13u; ++i) self->slots[i].f0 = 0u;
    self->kind = 0u;

    // The sub-object sequence, in the constructor's order. The original keeps three scratch pointers: s0 = the object
    // just allocated (`built`), s1 = the one the next step takes (`holder`), s2 = the holder the +0x25C pair_value keeps
    // (`pair_value`). Each small object gets its vtable word and a zero at +4 straight after its allocation.

    // +0x250: 0x0891FC34 pair_value (1) under a 0x08922B98 / 0x08924B30 / 0x08920E78 / 0x0891FC94 chain.
    u32 built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built>(built)->f4 = 0u;
    u32 holder = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5E80_construct(game, holder, built, tail, self, 1u);
    built = static_cast<u32>(operator_new(game, 0x38u));
    Class_08CC5EA0_construct_2(game, built, holder, self);
    holder = static_cast<u32>(operator_new(game, 0x2E8u));
    construct_builder_chain_member(game, holder, built, self, 0u);
    built = static_cast<u32>(operator_new(game, 0x1D4u));
    Class_08CC5EE0_construct_2(game, built, holder, self, 0u);
    holder = static_cast<u32>(operator_new(game, 0x10u));
    Class_08CC5F00_construct(game, holder, built, self);
    built = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5F60_construct(game, built, holder, self);
    self->slots[0u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_0892020C>(built));

    // +0x254: the same chain with the 0x0891FC34 index 7 and 0x08922CF8 / 0x08924B30 / 0x08920E78 at 1.
    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v12>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built_v12>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5E80_construct(game, holder, built, tail, self, 7u);
    built = static_cast<u32>(operator_new(game, 0xF8u));
    Class_08CC5EC0_construct_2(game, built, holder, self);
    holder = static_cast<u32>(operator_new(game, 0x2E8u));
    construct_builder_chain_member(game, holder, built, self, 1u);
    built = static_cast<u32>(operator_new(game, 0x1D4u));
    Class_08CC5EE0_construct_2(game, built, holder, self, 1u);
    holder = static_cast<u32>(operator_new(game, 0x10u));
    Class_08CC5F00_construct(game, holder, built, self);
    built = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5F80_construct_2(game, built, holder, self);
    self->slots[1u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_0892063C>(built));

    // +0x25C: 0x089211D4 against a null first argument, then 0x0891FCD8 over the 0x0891FC34 holder of index 9.
    built = static_cast<u32>(operator_new(game, 0x30u));
    Class_08CC5F20_construct(game, built, 0u, self);
    holder = static_cast<u32>(operator_new(game, 0x10u));
    Class_08CC5F00_construct(game, holder, built, self);
    Ptr<Object_0891FC34> pair_value = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5E80_construct(game, pair_value, holder, tail, self, 9u);
    built = static_cast<u32>(operator_new(game, 0x10u));
    Class_08CC5FE0_construct(game, built, pair_value, tail, self);
    self->slots[3u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_0891FCD8>(built));

    // +0x260 and +0x264: two 0x0891FC34 holders of index 0x25.
    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v2>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built_v2>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0x10u));
    Class_08CC5F00_construct(game, holder, built, self);
    built = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5E80_construct(game, built, holder, tail, self, 0x25u);
    self->slots[4u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_0891FC34>(built));

    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v3>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built_v3>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0x10u));
    Class_08CC5F00_construct(game, holder, built, self);
    built = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5E80_construct(game, built, holder, tail, self, 0x25u);
    self->slots[5u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_0891FC34>(built));

    // +0x268: the 0x0891FC34 holder of index 0x25 and its 0x08920218 wrapper.
    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v4>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built_v4>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0x10u));
    Class_08CC5F00_construct(game, holder, built, self);
    pair_value = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5E80_construct(game, pair_value, holder, tail, self, 0x25u);
    built = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5F60_construct(game, built, pair_value, self);
    self->slots[6u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_0892020C>(built));

    // +0x26C: the 0x0891FC34 holder of index 0x27; its 0x2E8 body is the one at +0x258.
    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v5>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built_v5>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5E80_construct(game, holder, built, tail, self, 0x27u);
    self->slots[7u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_0891FC34>(holder));

    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v6>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built_v6>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5E80_construct(game, holder, built, tail, self, 7u);
    built = static_cast<u32>(operator_new(game, 0x2E8u));
    construct_builder_chain_member(game, built, holder, self, 2u);
    self->slots[2u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_08920E78_1>(built));

    // +0x278: the 0x0891FD28 pair_value under a 0x0891FC34 holder of index 0x27 against the second tail.
    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v7>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built_v7>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0xCu));
    Class_08CC5FA0_construct(game, holder, built, self);
    built = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CC5E80_construct(game, built, holder, second_tail, self, 0x27u);
    self->slots[10u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_0891FC34>(built));

    // +0x270: 0x08CC5E40 object under 0x0891FC94, then the 0x08925FE4 object with vtable 0x08CC5E60.
    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v8>(built)->f0 = kSmallVtable2;
    Ptr<Object_08924DB8_built_v8>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0x10u));
    Class_08CC5F00_construct(game, holder, built, self);
    built = static_cast<u32>(operator_new(game, 8u));
    func_08925FE4(game, pointer_cast<Object_08925FE4>(Ptr<u32>(built)), holder);
    *Ptr<u32>{built} = kSmallVtable3;
    self->slots[8u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<u32>(built));

    // +0x280 / 0x274 / 0x27C: the 0x089214F0 holder (0) over the 0x2E8 body of index 2, then two more holders (0, 1).
    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v9>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built_v9>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0x38u));
    Class_08CC6000_construct_2(game, holder, built, self, 0u);
    built = static_cast<u32>(operator_new(game, 0x2E8u));
    construct_builder_chain_member(game, built, holder, self, 2u);
    self->slots[12u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_08920E78_1>(built));

    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v10>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built_v10>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0x38u));
    Class_08CC6000_construct_2(game, holder, built, self, 0u);
    self->slots[9u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_08920468>(holder));

    built = static_cast<u32>(operator_new(game, 8u));
    Ptr<Object_08924DB8_built_v11>(built)->f0 = kSmallVtable;
    Ptr<Object_08924DB8_built_v11>(built)->f4 = 0u;
    holder = static_cast<u32>(operator_new(game, 0x38u));
    Class_08CC6000_construct_2(game, holder, built, self, 1u);
    self->slots[11u].f0 = pointer_cast<Object_0891FD68_object>(Ptr<Object_08920468>(holder));
}

// 0x08925A90: initialises the object at a0: the vtable 0x08CC6078 at +0, 0.1f at +0x20, and zero at +0x2C, +4, +8, +0xC, +0x10,
// +0x14, +0x18, +0x30, +0x34, +0x38, +0x1C, +0x24 and +0x28 (in that order); v0 = the vtable.
GT_FUNCTION(0x08925A90u, Class_08CC6078_construct, Void, (Game &game, Ptr<Object_08925A90> object)) {
    static constexpr u32 zeroed[] = {0x2Cu, 0x8u, 0x4u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u, 0x38u, 0x1Cu, 0x24u, 0x28u};
    const float default_value = std::bit_cast<float>(0x3DCCCCCDu);
    object->method_table = methods_08CC6078;
    object->thirds = default_value;
    for (const u32 offset : zeroed) put(game, object + offset, 0u);
}

GT_FUNCTION(0x08925AE4u, func_08925AE4, Word, (Game &game, Ptr<Object_08925A90> self)) {
    self->method_table = methods_08CC6078;
    return methods_08CC6078;
}

// 0x08925AF4: the same as 0x08925A90 (the object at a0 reset to the vtable 0x08CC6078, 0.1f at +0x20 and zeroes).
GT_FUNCTION(0x08925AF4u, Class_08CC6078_construct_2, Void, (Game &game, Ptr<Object_08925A90> object)) {
    static constexpr u32 zeroed[] = {0x2Cu, 0x8u, 0x4u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u, 0x38u, 0x1Cu, 0x24u, 0x28u};
    const float default_value = std::bit_cast<float>(0x3DCCCCCDu);
    object->method_table = methods_08CC6078;
    object->thirds = default_value;
    for (const u32 offset : zeroed) put(game, object + offset, 0u);
}

GT_FUNCTION(0x08925B48u, Class_08CC6078_destroy, Word, (Game &game, Ptr<Object_08925A90> self)) {
    self->method_table = methods_08CC6078;
    return methods_08CC6078;
}

GT_FUNCTION(0x08925B58u, Class_08CC6078_destroy_and_free, Void, (Game &game, Ptr<Object_08925A90> self)) {
    self->method_table = methods_08CC6078;
    operator_delete(game, self);
}

GT_FUNCTION(0x08925B68u, func_08925B68, Void, (Game &game, Ptr<Object_08925A90> self, u32 value)) {
    self->record_index = value;
}

GT_FUNCTION(0x08925B70u, set_value_and_pointer, Void, (Game &game, Ptr<Object_08925A90> self, u32 value, Ptr<Object_08865F04_1> extra)) {
    GT_FRAME(0x10u);
    func_08925B68(game, self, value);
    self->record_table = extra;
}

GT_FUNCTION(0x08925BA4u, func_08925BA4, Void, (Game &)) {
}

// Whether the word at self+0x30 has any bit of mask.
GT_FUNCTION(0x08925BACu, func_08925BAC, Word, (Game &game, Ptr<Object_08925A90> self, u32 mask)) {
    const u32 flags = self->second_state_flags;
    return (flags & mask) != 0u ? 1u : 0u;
}

// func_08925BAC with other constants:
GT_FUNCTION(0x08925BBCu, func_08925BBC, Word, (Game &game, Ptr<Object_08925A90> self, u32 mask)) {
    const u32 flags = self->second_added_state_flags;
    return (flags & mask) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08925BECu, func_08925BEC, Word, (Game &game, Ptr<Object_08925A90> self, u32 mask)) {
    const u32 flags = self->state_flags;
    return (flags & mask) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08925BFCu, func_08925BFC, Word, (Game &game, Ptr<Object_08925BFC> self, u32 mask)) {
    const u32 flags = self->flags;
    return (flags & mask) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08925C0Cu, func_08925C0C, Word, (Game &game, Ptr<Object_08925A90> self, u32 mask)) {
    const u32 flags = self->added_state_flags;
    return (flags & mask) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08925C1Cu, func_08925C1C, Word, (Game &game, Ptr<Object_08925C1C> self, u32 mask)) {
    const u32 flags = self->flags;
    return (flags & mask) != 0u ? 1u : 0u;
}

// 0x08925C2C (a0 = an object; returns a float): the record at word(+4) + 0x268 * word(+0xC) gives, through its word at +0x60,
// 0x08B21590(that + 4); the answer minus 0x80 is scaled by 1/128 (f0, and v0 = the integer).
GT_FUNCTION(0x08925C2Cu, Class_08CC6078_get_normalized_record_value, Float, (Game &game, Ptr<Object_08925A90> self, u32 a1)) {
    const Ptr<Object_08865F04_1> record = self->record_table + self->record_index * 0x268u;
    u32 level = 0u;
    {
        GT_FRAME(0x10u);
        level = get_signed_entry(game, address_of(record->record->f4), a1) - 0x80u;
    }
    return static_cast<float>(static_cast<s32>(level)) * float_of(0x3C000000u);
}

GT_FUNCTION(0x08925C7Cu, func_08925C7C, Void, (Game &game, Ptr<Object_08925C7C> self, u32 mask)) {
    const u32 answer = self->f10 & ~mask;
    self->f10 = answer;
}

GT_FUNCTION(0x08925C90u, func_08925C90, Float, (Game &game, Ptr<Object_08925A90> self)) {
    return self->seconds;
}

GT_FUNCTION(0x08925C98u, func_08925C98, Float, (Game &game, Ptr<Object_08925A90> self)) {
    return self->thirds;
}

// refresh_state_from_record(self): refresh a scene object's state from its record. The record's index is
// self[+4] + self[+0xC] * 0x268 (a zero index returns at once); 0x0892BB10 turns an index into the record.
// Its word +0x28 and +0x24 are kept with the previous ones (the +0x14 / +0x28 words say which bits were already
// seen), the floats at the record's +0x2C block come from 0x089299C8 / 0x089299D0, and the object's own virtual
// slots (0x18 with 1, 2, 0x20, 4, 8 — or 0x28 with 8, 0xA, 0xC and 0x1C with 0x12 when self[+8] is set) answer
// a feature mask at +0x30. +0x38 is the mask with the +0x34 bits cleared.
GT_FUNCTION(0x08925D10u, refresh_state_from_record, Void, (Game &game, Ptr<Object_08925A90> self)) {
    GT_FRAME(0x10u);
    const auto record_index = [&] { return self->record_table + self->record_index * 0x268u; };
    const auto query = [&](u32 slot, u32 argument) {
        return call_virtual(game, self, slot, {self, argument}).v0 != 0u;
    };
    if (record_index() == 0u) return;
    self->previous_state_flags = self->state_flags;
    const u32 first_field = Ptr<Object_08925D10_given>(func_0892BB10(game, record_index()))->f28;
    self->state_flags = first_field;
    self->added_state_flags = first_field & ~self->previous_state_flags;
    const Ptr<Object_08925D10_seconds> seconds = func_0892BB10(game, record_index());
    self->seconds = func_089299C8(game, address_of(seconds->f2C));
    const Ptr<Object_08925D10_thirds> thirds = func_0892BB10(game, record_index());
    self->thirds = func_089299D0(game, address_of(thirds->thirds_data));
    self->mask = self->f24;
    const u32 fourth_field = Ptr<Object_08925D10_given_v2>(func_0892BB10(game, record_index()))->f24;
    self->filtered_value = fourth_field & ~self->mask;
    self->second_previous_state_flags = self->second_state_flags;
    self->f24 = fourth_field;
    self->second_state_flags = 0u;
    if (self->f8 == 0u) {
        if (query(0x18u, 1u)) self->second_state_flags |= 1u;
        if (query(0x18u, 2u)) self->second_state_flags |= 2u;
        if (query(0x18u, 0x20u)) self->second_state_flags |= 4u;
        const u32 flags = self->second_state_flags;
        if ((flags & 6u) == 0u) {
            if (query(0x18u, 4u)) self->second_state_flags |= 8u;
            if (query(0x18u, 8u)) self->second_state_flags |= 0x10u;
        }
    } else {
        if (query(0x28u, 8u)) self->second_state_flags |= 1u;
        if (query(0x1Cu, 0x12u)) self->second_state_flags |= 2u;
        if (query(0x28u, 0xAu)) self->second_state_flags |= 0x20u;
        if (query(0x28u, 0xCu)) self->second_state_flags |= 0x80u;
    }
    self->second_added_state_flags = self->second_state_flags & ~self->second_previous_state_flags;
}

GT_FUNCTION(0x08925F98u, release_owned_object_pointer, Word, (Game &game, Ptr<Object_08925F98> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0892623C_1> object = self->f4;
    self->method_table = methods_08CC6110;
    u32 result = methods_08CC6110;
    if (object != 0u) {
        result = call_slot(game, object, 4u, {object}).v0;
        self->f4 = 0u;
    }
    return result;
}

GT_FUNCTION(0x08925FE4u, func_08925FE4, Void, (Game &game, Ptr<Object_08925FE4> self, u32 value)) {
    constexpr u32 kVtable6110 = methods_08CC6110;
    self->f4 = value;
    {
        self->method_table = kVtable6110;
    }
}

GT_FUNCTION(0x08925FF8u, func_08925FF8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC60B8;
    return methods_08CC60B8;
}

// Advances a counter, held at 3; false when it was held.
GT_FUNCTION(0x0892607Cu, advance_capped_counter_2, Word, (Game &game, Ptr<Object_0892607C> self)) {
    const u32 next = self->counter + 1u;
    u32 advanced = 1u;
    const bool below = static_cast<s32>(next) < 4;
    self->counter = next;
    if (!below) {
        self->counter = 3u;
        advanced = 0u;
    }
    return advanced;
}

GT_FUNCTION(0x089260A8u, Class_08CC60B8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC60B8;
    return methods_08CC60B8;
}

GT_FUNCTION(0x089260B8u, Class_08CC60B8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC60B8;
    operator_delete(game, self);
}

// func_089260D8(this): +0x1F4 = 0, then the virtual +0x44 (tail call).
GT_FUNCTION(0x089260D8u, func_089260D8, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    const u32 target = self->method_table->f44;
    self->f1F4 = 0u;
    return call_address(game, target, {self}).v0;
}

GT_FUNCTION(0x089260ECu, func_089260EC, Word, (Game &game, Ptr<Object_089260EC> self)) {
    return func_089273D8(game, self->f1E0);
}

// compute_half_scaled_cosine(..., y, z) -> compute_cosine_2(...) * (y * 0.5) * z (PSP float products).
GT_FUNCTION(0x089260FCu, compute_half_scaled_cosine, Float, (Game &game, float pitch, float y, float z)) {
    GT_FRAME(0x20u);
    const float r = compute_cosine_2(game, pitch);
    return hot::psp_mul(hot::psp_mul(r, hot::psp_mul(y, 0.5f)), z);
}

// 0x08926140 (f12 = x): calls 0x08B66604 with x / 2 * 0x3C8EFA35 (pi / 180); takes 1 / its result, times 0x3ED1F42C and
// 0x4013CD46, as 1 / that, the argument of 0x08B65F0C; answers twice that result times 0x42652EE1 (180 / pi).
GT_FUNCTION(0x08926140u, rescale_view_angle, Float, (Game &game, float clamped)) {
    GT_FRAME(0x10u);
    const float half_input = clamped * 0.5f;
    const float half_angle_radians = half_input * std::bit_cast<float>(0x3C8EFA35u);
    const float answer = compute_tangent_2(game, half_angle_radians);
    const float inverse = 1.0f / answer;
    const float scale = (inverse * std::bit_cast<float>(0x3ED1F42Cu)) * std::bit_cast<float>(0x4013CD46u);
    const float inverse_scale = 1.0f / scale;
    const float answer_2 = compute_arctangent_2(game, inverse_scale);
    const float doubled = answer_2 + answer_2;
    return doubled * std::bit_cast<float>(0x42652EE1u);
}

GT_FUNCTION(0x0892623Cu, func_0892623C, Word, (Game &game, Ptr<Object_08925F98> self, Ptr<Object_0892623C_1> value)) {
    self->f4 = value;
    self->method_table = methods_08CC6110;
    return methods_08CC6110;
}

GT_FUNCTION(0x08926250u, Class_08CC6110_destroy, Word, (Game &game, Ptr<Object_08925F98> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0892623C_1> object = self->f4;
    self->method_table = methods_08CC6110;
    u32 result = methods_08CC6110;
    if (object != 0u) {
        result = call_slot(game, object, 4u, {object}).v0;
        self->f4 = 0u;
    }
    return result;
}

GT_FUNCTION(0x0892629Cu, Class_08CC6110_destroy_and_free, Void, (Game &game, Ptr<Object_08925F98> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0892623C_1> member = self->f4;
        self->method_table = methods_08CC6110;
        if (member != 0u) {
            call_pointer(game, member->table_pointer->f4, {member});
            self->f4 = 0u;
        }
    }
    operator_delete(game, self);
}

// call_method_along_chain(this): call_method_along_chain(the child +0x4) first when set, then the virtual +0xC(this) (tail call).
GT_FUNCTION(0x089262ECu, call_method_along_chain, Word, (Game &game, Ptr<Object_089262EC> self)) {
    {
        GT_FRAME(0x10u);
        const u32 child = self->f4;
        if (child != 0u) (void)call_method_along_chain(game, child);
    }
    low_word_before(game, self->f0);   // v0 holds the vtable when the tail call starts
    return call_address(game, self->f0->fC, {self}).v0;
}

// apply_argument_along_chain(this, x): recursively on the child at +0x4 first, then the virtual +0x10 (this, x).
GT_FUNCTION(0x0892632Cu, apply_argument_along_chain, Word, (Game &game, Ptr<Object_0892632C> self, u32 x)) {
    const u32 answer = self->answer;
    if (answer != 0u) {
        GT_FRAME(0x10u);
        (void)apply_argument_along_chain(game, answer, x);
    }
    low_word_before(game, self->f0);
    const Ptr<Object_0892632C_answer_2> answer_2 = self->f0;
    low_word_before(game, answer_2);
    return call_address(game, answer_2->call_target, {self, x}).v0;
}

GT_FUNCTION(0x0892637Cu, func_0892637C, Word, (Game &game, u32 self, u32 argument)) {
    return apply_argument_along_chain(game, self, argument);
}

GT_FUNCTION(0x08926384u, func_08926384, Void, (Game &game, Ptr<Object_08926384> self, float fill_value)) {
    const u32 value = std::bit_cast<u32>(fill_value);
    self->fC = 0u;
    for (const u32 offset : {0x10u, 0x4u, 0x8u}) put(game, self + offset, value);
}

// Class_08CC6130_construct(this): the vtable, func_08926384(this, 0.0), then the scales +0x14 / +0x1C = 1.0 and the
// rest cleared.
GT_FUNCTION(0x08926398u, Class_08CC6130_construct, Void, (Game &game, Ptr<Object_08926398> self)) {
    self->method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
    {
        GT_FRAME(0x10u);
        func_08926384(game, pointer_cast<Object_08926384>(self), 0.0f);
    }
    const u32 one = std::bit_cast<u32>(1.0f);
    self->f1C = one;
    self->limit = 0.0f;
    self->f14 = one;
    self->f18 = 0u;
    self->high_limit = 0.0f;
    self->low_limit = 0.0f;
}

// Class_08CC6130_construct_2(this): constructor — vtable 0x08CC6130, func_08926384(this, 0), scales +0x14 / +0x1C = 1, the
// rest cleared.
GT_FUNCTION(0x089263ECu, Class_08CC6130_construct_2, Void, (Game &game, Ptr<Object_08926398> self)) {
    self->method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
    {
        GT_FRAME(0x10u);
        (void)func_08926384(game, pointer_cast<Object_08926384>(self), 0.0f);
    }
    const u32 one = std::bit_cast<u32>(1.0f);
    self->f1C = one;
    self->limit = 0.0f;
    self->f14 = one;
    for (const u32 at : {24u, 36u, 40u}) put(game, self + at, 0u);
}

// +0x4 = first, +0x10 = +0x8 = second, +0xC = 0.
GT_FUNCTION(0x08926440u, func_08926440, Void, (Game &game, Ptr<Object_08926440> self, float first, float second)) {
    self->f4 = first;
    self->last_time = second;
    self->rate = 0.0f;
    self->f8 = std::bit_cast<u32>(second);
}

// Static initialiser: seeds a global with 0x12345678.
GT_FUNCTION(0x08926454u, init_static_magic_value, Word, (Game &game, u32 initialise, u32 priority)) {
    u32 result = 0xFFFFu;
    if (initialise == 1u) {
        result = 0x12340000u;
        if (priority == 0xFFFFu) {
            result = 0x12345678u;
            g_08CF28A8->random_state = 0x12345678u;
        }
    }
    return result;
}

// set_values_and_notify(this, float src[6], notify): copies the six floats (the fourth scaled by the factor at
// 0x08CDDD68), then the virtual +0x10 when notify.
GT_FUNCTION(0x08926488u, set_values_and_notify, Word, (Game &game, Ptr<Object_08926488> self, Ptr<Object_08926488_1> src, u32 notify)) {
    for (u32 i = 0; i < 3u; ++i) self->f14[i] = src->f0[i];
    const u32 notify_flag = notify & 0xFFu;
    const float notify_amount = 0.0f;
    self->f24 = src->f10;
    const float scaled = hot::psp_mul(src->frame_scaled_value, g_frame_step);
    self->scaled_value = std::bit_cast<u32>(scaled);
    self->f28 = src->f14;
    if (notify_flag == 0u) return 0x08CE0000u;
    low_word_before(game, self->f0);
    const Ptr<Object_08926488_answer> answer = self->f0;
    low_word_before(game, answer);
    return call_address(game, answer->method_address, {self, src, notify_flag}, {notify_amount}).v0;
}

// Class_08CC6198_set_values_and_reset_extra(this, x, flag): set_values_and_notify(this, x, flag), then Class_08CC6150_set_values_and_clear_field(this + 0x2C, the
// table at 0x08CDDD50).
GT_FUNCTION(0x08926514u, Class_08CC6198_set_values_and_reset_extra, Word, (Game &game, Ptr<Object_08926514> self, Ptr<Object_08926488_1> src, u32 notify)) {
    {
        GT_FRAME(0x10u);
        set_values_and_notify(game, pointer_cast<Object_08926488>(self), src, notify & 0xFFu);
    }
    return Class_08CC6150_set_values_and_clear_field(game, address_of(self->extra_value), &g_extra_value_reset);
}

// Stores three floats, the first scaled by a global factor.
GT_FUNCTION(0x08926548u, set_three_floats, Void, (Game &game, Ptr<Object_08926548> self, float first, float second, float third)) {
    const float factor = g_frame_step;
    self->f28 = second;
    const float scaled_first = hot::psp_mul(factor, first);
    self->f24 = third;
    self->first_scaled_value = scaled_first;
}

// Newton-style refinement of the value at +0xC of the object at a0: at most five rounds (v0 counts the rounds left) of a step taken from the
// remainder that starts at the float at 0x08CDDD68 (the step is 0x3C88AB7C while the remainder is at least that, else the remainder itself)
// and shrinks by it; the value is rewritten each round, and the loop stops when the remainder falls below 0x3727C5AC. f0 = the last value.
GT_FUNCTION(0x08926564u, integrate_value_in_substeps, Void, (Game &game, Ptr<Object_08926564> self, float scale)) {
    const float start = self->start_value;
    const float a = self->f14;
    const float term = hot::psp_mul(a, scale);
    const float factor = self->factor;
    const float divisor = self->divisor;
    const float epsilon = std::bit_cast<float>(0x3C88AB7Cu);
    const float tiny = std::bit_cast<float>(0x3727C5ACu);
    float remaining = g_frame_step;
    float ratio = 1.0f;
    float value = start;
    u32 rounds = 5u;
    for (;;) {
        const bool big = epsilon <= remaining;
        const float factor_value = hot::psp_mul(factor, value);
        float step = epsilon;
        --rounds;
        if (!big) step = remaining;
        if (0.0f < remaining) ratio = step / remaining;
        float next = hot::psp_mul(ratio, term);
        remaining = remaining - step;
        next = next + factor_value;
        const bool done = remaining < tiny;
        next = next / divisor;
        next = hot::psp_mul(step, next);
        next = value + next;
        value = next;
        self->start_value = value;
        if (done || rounds == 0u) break;
    }
}

// Steps a damped value towards the target f12 (step limit, velocity cap and floor) and returns it.
GT_FUNCTION(0x08926610u, Class_08CC61E0_step_damped_value, Float, (Game &game, Ptr<Object_08926610> self, float target)) {
    const u32 frozen = g_frozen_flag;
    if (frozen != 0u) {
        return self->current_value;
    }
    const float previous = self->previous_value;
    const float limit = self->limit;
    float delta = target - previous;
    self->f10 = previous;
    if (0.0f < limit) {
        const float low = -limit;
        if (delta < low) delta = low;
        if (limit < delta) delta = limit;
    }
    const float goal = previous + delta;
    float position = self->current_value;
    float velocity = self->velocity;
    const float stiffness = self->stiffness;
    const float error = goal - position;
    const float damping = self->damping;
    const float mass = self->mass;
    self->previous_value = goal;
    const float drag = hot::psp_mul(damping, velocity);
    const float spring = hot::psp_mul(stiffness, error);
    const float step = g_frame_step;
    const float cap = self->cap;
    const float acceleration = hot::psp_mul((spring + drag) / mass, step);
    velocity = velocity + acceleration;
    self->velocity = velocity;
    if (0.0f < cap && cap < velocity) self->velocity = cap;
    const float floor = self->floor;
    if (0.0f < floor) {
        const float low = -floor;
        if (self->velocity < low) self->velocity = low;
    }
    const float current = self->previous_value;
    if (0.0f < current - position) {
        const float rate = g_frame_step;
        position += hot::psp_mul(self->velocity, rate);
        self->current_value = position;
    } else {
        self->velocity = 0.0f;
        position = hot::psp_mul(position, std::bit_cast<float>(0x3F4CCCCDu));
        self->current_value = position;
        if (position < current) self->current_value = current;
    }
    return self->current_value;
}

// Copies four floats into the vector at +0x1E4.
GT_FUNCTION(0x0892675Cu, set_vector, Word, (Game &game, Ptr<Object_0892675C> self, Ptr<Object_0892675C_1> source)) {
    const Ptr<Object_0892675C_result> destination = address_of(self->vector_result);
    destination->f0 = source->f0;
    destination->f4 = source->f4;
    destination->f8 = source->f8;
    destination->fC = source->fC;
    return destination;
}

// Turns the object's heading (+4) by its turn step (+0xC) times a global rate, after noting the new target angle (+8, old one to +0x10).
// The difference between target and heading, wrapped to +-pi, goes to integrate_value_in_substeps. Returns the heading; a global byte freezes it.
GT_FUNCTION(0x08926784u, Class_08CC6178_turn_heading_toward_angle, Float, (Game &game, Ptr<Object_08926784> self, float angle)) {
    GT_FRAME(0x10u);
    constexpr float kPi = float_of(0x40490FDBu);
    constexpr float kTwoPi = float_of(0x40C90FDBu);
    if (g_frozen_flag != 0u) return self->heading;
    const float previous = self->previous_heading;
    float delta = angle - self->heading;
    self->previous_heading = angle;
    self->saved_heading = previous;
    bool wrapped = false;
    if (kPi < delta) {
        delta -= kTwoPi;
        wrapped = true;
    } else if (delta < -kPi) {
        delta += kTwoPi;
        wrapped = true;
    }
    if (wrapped) {
        if (kPi < delta) delta -= kTwoPi;
        else if (delta < -kPi) delta += kTwoPi;
    }
    integrate_value_in_substeps(game, pointer_cast<Object_08926564>(self), delta);
    const float rate = g_frame_step;
    const float turn = self->turn;
    const float step = std::isnan(turn) ? turn + turn : psp_mul(turn, rate);
    const float base = self->heading;
    // With two NaNs the sum keeps the one of the step, as the original does.
    float heading = std::isnan(step) ? step + step : base + step;
    self->heading = heading;
    if (kPi < heading) {
        heading -= kTwoPi;
        self->heading = heading;
    } else if (heading < -kPi) {
        heading += kTwoPi;
        self->heading = heading;
    }
    return heading;
}

// step_toward_target_3(this, target) -> this's +0x4 after one step: unless the pause flag (0x08CF28AC) is set, +0x8
// moves towards target by at most +0x20 (saved first in +0x10) and integrate_value_in_substeps(this, the move from +0x4);
// then the rate +0xC is clamped to [-(+0x28), +0x24] (each bound when > 0) and +0x4 += rate * 0x08CDDD68.
GT_FUNCTION(0x0892690Cu, step_toward_target_3, Float, (Game &game, Ptr<Object_08926398> self, float target)) {
    if (g_frozen_flag != 0u) {
        return self->target;
    }
    const float limit = self->limit;
    const float current = self->current_value;
    self->current_bits = std::bit_cast<u32>(current);
    float step = target - current;
    float next;
    if (0.0f < limit) {
        if (step < -limit) step = -limit;
        next = limit < step ? current + limit : current + step;
    } else {
        next = current + step;
    }
    self->current_value = next;
    {
        GT_FRAME(0x10u);
        (void)integrate_value_in_substeps(game, pointer_cast<Object_08926564>(self), next - self->target);
    }
    float rate = self->rate;
    if (const float high = self->high_limit; 0.0f < high && high < rate) {
        rate = high;
        self->rate = high;
    }
    if (const float low = self->low_limit; 0.0f < low && rate < -low) {
        rate = -low;
        self->rate = rate;
    }
    const float moved = self->target + hot::psp_mul(rate, g_frame_step);
    self->target = moved;
    return moved;
}

// Class_08CC61C0_update_and_get_clamped(this, t) -> +0x4 clamped to [-1, 1] (+0x4 itself unclamped): unless the flag at
// 0x08CF28AC freezes it, integrate_value_in_substeps(this, t - last) runs, last = t and +0x4 grows by +0xC times the
// step at 0x08CDDD68.
GT_FUNCTION(0x08926A14u, Class_08CC61C0_update_and_get_clamped, Float, (Game &game, Ptr<Object_08926440> self, float t)) {
    if (g_frozen_flag != 0u) {
        return self->f4;
    }
    {
        GT_FRAME(0x20u);
        (void)integrate_value_in_substeps(game, pointer_cast<Object_08926564>(self), t - self->last_time);
    }
    const float value = self->f4 + hot::psp_mul(self->rate, g_frame_step);
    self->last_time = t;
    self->f4 = value;
    return value < -1.0f ? -1.0f : (1.0f < value ? 1.0f : value);
}

// 0x08926AB8: copies the four floats at self+0x1E4 into dest (f0 = the last float).
GT_FUNCTION(0x08926AB8u, get_vector, Void, (Game &game, Ptr<Object_08926AB8> self, Ptr<Object_08926AB8_1> dest)) {
    const Ptr<Vector4> source = address_of(self->vector);
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    const float w = source->w;
    dest->x = bits_of(x);
    dest->y = bits_of(y);
    dest->z = bits_of(z);
    dest->w = bits_of(w);
}

// Class_08CC60B8_construct_2 with other constants:
GT_FUNCTION(0x08926D3Cu, Class_08CC60B8_construct, Word, (Game &game, Ptr<u32> self)) {
    constexpr u32 kVtable60B8 = methods_08CC60B8;
    *self = kVtable60B8;
    return reset_camera_rig(game, pointer_cast<Object_08926C2C>(self));
}

GT_FUNCTION(0x08926D60u, Class_08CC60B8_construct_2, Void, (Game &game, Ptr<u32> self)) {
    constexpr u32 kVtable60B8 = methods_08CC60B8;
    *self = kVtable60B8;
    reset_camera_rig(game, pointer_cast<Object_08926C2C>(self));
}

// Class_08CC6198_step_angle_follower(self, f12 = angle, f13 = blend) -> f0: a follower of an angle. When the byte at D_08CF28AC + 0 (0x08CF28AC) is non-zero nothing happens and f0 = self[4]. Otherwise k = 1.0f, or with blend <= 1.0f k = Class_08CC6150_step_random_eased_value(self + 0x2C, f12 = blend) * 0x3F666666 + 0x3F19999A; self[0x10] = the old self[8] and self[8] = angle; delta = angle - old self[8] wrapped once into [-pi, pi] (pi = 0x40490FDB, 2 pi = 0x40C90FDB) and
// d = angle - self[4] wrapped twice the same way (each wrap is one subtraction or addition of 2 pi when the value is beyond +-pi); g = (delta * 5.0f + d) * clamp(blend, 0, 1) (blend < 0 gives 0 * (delta * 5.0f + d)); integrate_value_in_substeps(self, f12 = k * g) runs; then self[4] += self[0xC] * D_08CDDD68 (the float at 0x08CDDD68) wrapped once into [-pi, pi] and stored; f0 = self[4].
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (byte_u(rt, 0x08CF28ACu) != 0u) {`; `if (blend <= 1.0f) {`; `if (pi < value) return value - two_pi;`; `if (value < -pi) return value + two_pi;`; `if (blend < 0.0f) {`; `if (!(1.0f < blend)) g = blend;`; `if (pi < heading) {`; `} else if (heading < -pi) {`
GT_FUNCTION(0x08926EA0u, Class_08CC6198_step_angle_follower, Float, (Game &game, Ptr<Object_08926514> self, float angle, float blend)) {
    if (g_frozen_flag != 0u) {
        return self->heading;
    }
    const float pi = std::bit_cast<float>(0x40490FDBu), two_pi = std::bit_cast<float>(0x40C90FDBu);
    float k = 1.0f;
    if (blend <= 1.0f) {
        const float shaped = Class_08CC6150_step_random_eased_value(game, address_of(self->extra_value), blend);
        k = hot::psp_mul(shaped, std::bit_cast<float>(0x3F666666u)) + std::bit_cast<float>(0x3F19999Au);
    }
    const float old_angle = self->old_angle;
    self->old_angle = angle;
    self->saved_angle = old_angle;
    const auto wrap = [&](float value) {
        if (pi < value) return value - two_pi;
        if (value < -pi) return value + two_pi;
        return value;
    };
    const float scaled = hot::psp_mul(wrap(angle - old_angle), 5.0f);
    const float d = wrap(wrap(angle - self->heading));  // the second wrap changes nothing when the first did not
    {
        const float sum = scaled + d;
        float g;
        if (blend < 0.0f) {
            g = hot::psp_mul(0.0f, sum);
        } else {
            g = 1.0f;
            if (!(1.0f < blend)) g = blend;
            g = hot::psp_mul(g, sum);
        }
        const float drive_force = hot::psp_mul(k, g);
        integrate_value_in_substeps(game, pointer_cast<Object_08926564>(self), drive_force);
        float heading = self->heading + hot::psp_mul(self->turn_rate, g_frame_step);
        self->heading = heading;
        if (pi < heading) {
            heading -= two_pi;
            self->heading = heading;
        } else if (heading < -pi) {
            heading += two_pi;
            self->heading = heading;
        }
        return heading;
    }
}

GT_FUNCTION(0x08927120u, func_08927120, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    return self->current_entry;
}

// Stores the byte value at 0x08CF28B4.
GT_FUNCTION(0x0892713Cu, func_0892713C, Word, (Game &game, u32 value)) {
    g_08CF28B4 = static_cast<u8>(value);
    return 0x08CF0000u;
}

// initialize_entries_with_owner(this): for each of the 13 objects +0x1F70..: its virtual +0xC(object), then its +0x1E0 = this; +0x12FC = 1, +0xEFC = this +
// 0x4E0, set_current_entry(this, 0), byte +0x1FCE = 1 and the state words cleared.
GT_FUNCTION(0x089271E8u, initialize_entries_with_owner, Void, (Game &game, Ptr<Object_0891FC34_3> self, u32 owner)) {
    GT_FRAME(0x10u);
    for (u32 k = 0u; k < 13u; ++k) {
        const Ptr<Object_089271E8_object> object = self->entries[k];
        call_pointer(game, object->f0->fC, {object, owner});
        put(game, self->entries[k] + 480u, self);
    }
    self->second_tables.list = 1u;
    self->fD00.member_list = self + 1248u;
    (void)set_current_entry(game, self, 0u);
    self->enabled = 1u;
    self->mode = 0u;
    self->f1FB0 = 0u;
    self->counter = 0u;
    self->selector = 0u;
    self->f1FCD = 0u;
}

GT_FUNCTION(0x089272ECu, func_089272EC, Void, (Game &game, Ptr<Object_0891FC34_3> self, u32 value, Ptr<Object_08865F04_1> extra)) {
    set_value_and_pointer(game, address_of(self->state_record), value, extra);
}

GT_FUNCTION(0x089272FCu, func_089272FC, Void, (Game &game, Ptr<Object_089272FC> element, u32 value)) {
    func_08925B68(game, address_of(element->f1FD4), value);
}

// Runs 0x089191DC on the two sub-objects at +0x4E0 and +0xF00.
GT_FUNCTION(0x08927304u, set_tables_on_both_parts, Word, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08907AA0> first, Ptr<Object_08907AA0> second)) {
    {
        GT_FRAME(0x10u);
        set_tables_and_reset_state(game, address_of(self->first_tables), first, second);
    }
    return set_tables_and_reset_state(game, address_of(self->second_tables), first, second);
}

// set_record_list(this, i, list) -> the word +0xC of record i (16 bytes at +0x2180): it takes list (+0x4) and the
// count of entries of `list` (8-byte entries from +0x4 until a -1 word) at +0x8; +0xC is cleared when the list
// changed; +0x10 = +0xC (the result).
GT_FUNCTION(0x08927350u, set_record_list, Void, (Game &game, Ptr<Object_0891FC34_3> self, u32 index, Ptr<Object_08927350_2> list)) {
    self->modes[index].count = 0u;
    const u32 previous = self->modes[index].records;
    self->modes[index].records = pointer_cast<Object_089274C8_record>(list);
    if (list->entry.record_id != 0xFFFFFFFFu) {
        u32 count = 1u;
        Ptr<Object_08927350_entry> entry = address_of(list->entry);
        for (;;) {
            ++entry;
            self->modes[index].count = count;
            if (entry->record_id == 0xFFFFFFFFu) break;
            ++count;
        }
    }
    if (previous != list) self->modes[index].current_index = 0u;
    const u32 answer = self->modes[index].current_index;
    self->modes[index].next_index = answer;
}

// is_neither_flag_set(this) -> 1 when neither byte at +0x1FBC nor +0x1FBD is set.
GT_FUNCTION(0x089273B4u, is_neither_flag_set, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    return (self->flag_a == 0u && self->flag_b == 0u) ? 1u : 0u;
}

// call_on_all_entries(this): func_089260D8 on each of the 13 objects +0x1F70..
GT_FUNCTION(0x089273F0u, call_on_all_entries, Void, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x10u);
    for (u32 k = 0u; k < 13u; ++k) (void)func_089260D8(game, self->entries[k]);
}

// set_value_and_notify_entries(this, v): when v differs from +0x1FB0, byte +0x1FC5 = 1 and the virtual +0x1C of each of the 13
// objects +0x1F70.. runs; then +0x1FB0 = +0x20C8 = v.
GT_FUNCTION(0x08927440u, set_value_and_notify_entries, Void, (Game &game, Ptr<Object_0891FC34_3> self, u32 value)) {
    if (self->f1FB0 != value) {
        self->pending_flag = 1u;
        GT_FRAME(0x20u);
        for (u32 k = 0u; k < 13u; ++k) {
            const Ptr<Object_08927440_object> object = self->entries[k];
            call_pointer(game, object->method_table->f1C, {object});
        }
    }
    self->f1FB0 = value;
    self->state_copy.f70 = value;
}

// Byte self+0x1FCF set: nothing (returns that byte). Otherwise a record (entry word +0 plus word +8 << 3) feeds
// self+0x1FB4 / self+0x1FA4 and the table at self+0x1F70 (indexed by the record's first word): the slot's
// vtable +0x18 is called with (object, word record+4); then self+0x1FC5 = 1, self+0x1FAC / +0x1FA8 take the record.
// Returns word record+4 on that path.
GT_FUNCTION(0x089274C8u, select_entry_from_record, Word, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08927148_1> entry)) {
    GT_FRAME(0x10u);
    const u32 done = self->locked_flag;
    if (done != 0u) return done;
    const Ptr<Object_089274C8_record> record = entry->records + (entry->current_index << 3);
    self->previous_entry = self->current_entry;
    const Ptr<Object_0891FC34_3> object = self->entries[record->entry_index];
    self->current_entry = object;
    const Ptr<Object_0891C64C_table> table = object->method_table;
    const u32 method = table->method;
    call_pointer(game, method, {object, record->f4, table});
    self->pending_flag = 1u;
    const u32 second = record->f4;
    const Ptr<Object_08927148_1> first = record->entry_index;
    self->f1FAC = second;
    self->f1FA8 = first;
    return second;
}

GT_FUNCTION(0x089275A8u, func_089275A8, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    return self->f1FB0;
}

// 0x089275B0 (a0 = object, a1 = list): picks the next entry of the list `a1` for the object: the position is the one 0x088DA1C8 answers
// for 0x089275A8(object), moved by the sum of two virtual answers (slot 0x28 of two members of 0x089273D8(object), arguments 1 and 2:
// -1 / +1) and wrapped into [0, count-1], and moved on while 0x088E1ADC refuses the entry; when the position changed
// the entry is handed to 0x08927440 and the byte at +0x1FC5 becomes 1. v0 = 1 when it changed, else 0.
GT_FUNCTION(0x089275B0u, cycle_selected_entry, Word, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08865F04_2> list)) {
    GT_FRAME(0x20u);
    s32 step = 0;
    const u32 current = func_089275A8(game, self);
    s32 position = static_cast<s32>(find_position_of_id(game, list, current));
    const Ptr<Object_08925C7C> first = func_089273D8(game, self);
    func_08925C7C(game, first, 0x20u);
    const Ptr<Object_08925BCC> second = func_089273D8(game, self);
    clear_flag_bits(game, second, 4u);
    const u32 third = func_089273D8(game, self);
    const u32 backward = call_virtual(game, third, 0x28u, {third, 1u}).v0;
    if (backward != 0u) step = -1;
    const u32 fourth = func_089273D8(game, self);
    const u32 forward = call_virtual(game, fourth, 0x28u, {fourth, 2u}).v0;
    if (forward != 0u) step = 1;
    position = static_cast<s32>(static_cast<u32>(position) + static_cast<u32>(step));
    if (position < 0) position = static_cast<s32>(func_088DA168(game, list) - 1u);
    if (static_cast<s32>(func_088DA168(game, list) - 1u) < position) position = 0;
    const u32 now = func_089275A8(game, self);
    if (static_cast<s32>(find_position_of_id(game, list, now)) == position) {
        return 0u;
    }
    for (;;) {
        const u32 entry = get_id_at_position(game, list, static_cast<u32>(position));
        if (get_record_status_flags(game, list, entry) == 0u) break;
        position = static_cast<s32>(static_cast<u32>(position) + static_cast<u32>(step));
        if (position < 0) position = static_cast<s32>(func_088DA168(game, list) - 1u);
        if (static_cast<s32>(func_088DA168(game, list) - 1u) < position) position = 0;
    }
    const u32 again = func_089275A8(game, self);
    if (static_cast<s32>(find_position_of_id(game, list, again)) == position) {
        return 0u;
    }
    const u32 entry = get_id_at_position(game, list, static_cast<u32>(position));
    set_value_and_notify_entries(game, self, entry);
    self->pending_flag = 1u;
    return 1u;
}

GT_FUNCTION(0x0892778Cu, func_0892778C, Word, (Game &game, Ptr<Object_0891FC34_3> self, u32 index)) {
    return self->entries[index];
}

GT_FUNCTION(0x0892779Cu, func_0892779C, Word, (Game &, u32 self)) {
    return self + 8148u;
}

GT_FUNCTION(0x089277A4u, func_089277A4, Word, (Game &game, Ptr<Object_0891FC34_3> self, u32 index)) {
    return self->entries[index];
}

GT_FUNCTION(0x089277B4u, func_089277B4, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    return self->current_entry;
}

GT_FUNCTION(0x0892795Cu, get_masked_flags, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0892795C_object> object = func_089277B4(game, self);
    const u32 value = call_pointer(game, object->method_table->f28, {object}).v0;
    return value & ~table_flag_masks[self->mask_index];
}

// Unless the time is below 1e-6, forwards the float to the child object's method at +0x40.
GT_FUNCTION(0x08927B04u, forward_nonnegligible_amount, Word, (Game &game, Ptr<Object_0891FC34_3> self, float amount)) {
    u32 result = 0u;
    Ptr<Object_08927B04_child> child = 0u;
    u32 method = 0u;
    {
        GT_FRAME(0x20u);
        const u64 both = float_to_double(game, amount);
        const u32 low = static_cast<u32>(both);
        const u32 high = static_cast<u32>(both >> 32);
        const s32 order = static_cast<s32>((result = compare_double_sign_or_threshold(game, low, high, 0xA0B5ED8Du, 0x3EB0C6F7u)));
        if (order < 0) return result;
        child = func_08927120(game, self);
        method = child->method_table->f40;
    }
    return call_address(game, method, {child}, {amount}).v0;
}

GT_FUNCTION(0x08927BC8u, is_slot_usable_2, Word, (Game &game, Ptr<Object_0891FC34_3> self, u32 index)) {
    GT_FRAME(0x10u);
    return is_slot_usable(game, self, index);
}

// func_08927E44(this) -> this + 0x2058; Class_08CC58E0_get_indexed_element_value(this, i) -> the word at +0x70 of
// func_08927E44(the object i at +0x8).
GT_FUNCTION(0x08927E44u, func_08927E44, Word, (Game &, Ptr<Object_0891FC34_3> object)) {
    return object + 0x2058u;
}

// 0x08927ED8: a chain of three virtual tests on the objects of a0; returns 1 when all pass and the final steps ran, else 0.
GT_FUNCTION(0x08927ED8u, validate_and_commit_entry_kind, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x10u);
    const u32 first = func_089273D8(game, self);
    const u32 r1 = call_virtual(game, first, 0x28u, {first, 8u}).v0;
    if (r1 == 0u) {
        return 0u;
    }
    const u32 second = func_089273D8(game, self);
    const u32 r2 = call_virtual(game, second, 0x1Cu, {second, 0x13u}).v0;
    if (r2 == 0u) {
        return 0u;
    }
    const u32 kind = forward_to_object_method(game, self);
    if (kind == 2u) {
        set_current_entry(game, self, self->default_entry);
    } else {
        // The kind is asked for again; that answer is the one kept.
        self->default_entry = forward_to_object_method(game, self);
        set_current_entry(game, self, 2u);
    }
    const Ptr<Object_08925BCC> obj = func_089273D8(game, self);
    clear_flag_bits(game, obj, 1u);
    return 1u;
}

} // namespace gt::game
