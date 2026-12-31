// Structured rewrites of functions from 088A3F70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The constructor shared by 0x088A8AC4 and 0x088A8B14: two source pointers that stand in for each other when null, and the
// weights 1 - t and t.
static u32 build_blend_726(Game &game, u32 self, u32 first, u32 second, float weight) {
    const u32 from = first != 0u ? first : second;
    const u32 to = second != 0u ? second : first;
    put(game, self, methods_08CC2C68);
    put(game, self + 0x18u, to != 0u ? to + 0xACu : 0u);
    put(game, self + 4u, from);
    put_float(game, self + 0xCu, 1.0f - weight);
    put_float(game, self + 0x10u, weight);
    put(game, self + 0x14u, methods_08CC4110);
    put(game, self + 8u, to);
    return methods_08CC4110;
}

// Passes the question to the object at +0x18 of self, or answers 0.0 without one.
GT_FUNCTION(0x088A3F70u, Class_08CC29A8_query_car_float_or_zero, Float, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Car> object = self->car;
    if (object != 0u) return func_0893BE10(game, object);
    return 0.0f;
}

// Appends value to the list of up to four words at +0x300 of a0 (count at +0x310). Returns whether there was room.
GT_FUNCTION(0x088A3F98u, append_to_four_slot_list, Void, (Game &game, Ptr<Object_088A3654> list, u32 value)) {
    const s32 count = signed_of(bits(list->sub_object.f190.matrix.fC8[38u]));
    const bool has_room = count < 4;
    if (!has_room) return;
    bits(list->sub_object.f190.matrix.fC8[count + 34u]) = value;
    bits(list->sub_object.f190.matrix.fC8[38u]) = static_cast<u32>(count) + 1u;
}

// Runs 0x088A5F60 on the member at +8 of a0 and, when that is not 0, 0x088A3FF0 on a0. Returns the first result.
GT_FUNCTION(0x088A4068u, apply_settings_if_same_car, Void, (Game &game, Ptr<Object_088A3654> self, Ptr<Object_088A4068_1> source)) {
    GT_FRAME(0x10u);
    const u32 result = copy_settings_if_same_car(game, address_of(self->car_parameter), source);
    if (result != 0u) cache_car_color_and_name(game, self);
}

// Copies a float to *torque_out and a halfword (as a word) to *halfword_out from the parameter block at +0x4C8 of *a0.
GT_FUNCTION(0x088A5A6Cu, CarParameter_torque, Void, (Game &game, Ptr<Object_088A5A6C> holder, Ptr<float> torque_out, Ptr<u32> halfword_out)) {
    const Ptr<Object_088A5A6C_float_block> float_block = holder->root->float_block;
    *torque_out = float_block->torque;
    const Ptr<Object_088A5A6C_root> root = holder->root;
    const Ptr<Object_088A5A6C_float_block> half_block = root->float_block;
    *halfword_out = half_block->f1B3A;
}

// The address of the 0x180-byte entry of *container selected by its signed byte at +8; the entries start at +0x38.
GT_FUNCTION(0x088A65E8u, get_selected_parameter_block, Word, (Game &game, Ptr<Object_088A65E8> container)) {
    const Ptr<Object_088A65E8_table> table = container->table;
    const s32 index = table->index;
    return table + 0x38u + static_cast<u32>(index) * 0x180u;
}

// Resets the record at a0: the big-endian 0x65 at +4, its flags, its three 0x180-byte entries and the block at +0xC.
GT_FUNCTION(0x088A70CCu, reset_car_parameter_record, Word, (Game &game, Ptr<Object_088A5450> self)) {
    GT_FRAME(0x20u);
    self->level_records.f0 = __builtin_bswap32(0x65u);
    for (u32 offset = 8u; offset <= 0xBu; ++offset) put8(game, self + offset, 0u);
    u32 entry = self + 0x30u;
    for (u32 index = 0u; index < 3u; ++index, entry += 0x180u) {
        reset_car_setup(game, entry + 8u);
        put(game, entry + 8u, 0xFFFFFFFFu);
        put(game, entry + 0xCu, 0xFFFFFFFFu);
    }
    reset_block(game, self + 0xCu);
    self->f4BE = 0u;
    put8(game, self + 0x2Du, 0xFFu);
    put(game, self + 0x30u, 0u);
    put8(game, self + 0x2Cu, 0u);
    put8(game, self + 0x2Eu, 0u);
    put8(game, self + 0x2Fu, 0u);
    self->f4B8 = 0u;
    self->f4BA = 0u;
    self->f4BC = 0u;
    return 0u;
}

// Compares (0x088A76F8) the records that self and object point to.
GT_FUNCTION(0x088A78B4u, compare_settings_records, Word, (Game &game, Ptr<Object_088A78B4> self, Ptr<Object_088A78B4_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088A76F8> left = self->left_record;
    const Ptr<Object_088A76F8_1> right = object->right_record;
    return are_car_parameter_records_equal(game, left, right);
}

// Builds at a0 a blend of the sources a1 and a2 (each stands in for the other when null) with the weight f12.
GT_FUNCTION(0x088A8AC4u, construct_blend, Word, (Game &game, Ptr<Object_088A8568> self, Ptr<Object_088A8AC4_1> first, Ptr<Object_088A8AC4_1> second, float weight)) {
    return build_blend_726(game, self, first, second, weight);
}

// Builds at a0 a blend of the sources a1 and a2 (each stands in for the other when null) with the weight f12.
GT_FUNCTION(0x088A8B14u, construct_blend_2, Void, (Game &game, Ptr<Object_088A8568> self, Ptr<Object_088A8AC4_1> first, Ptr<Object_088A8AC4_1> second, float weight)) {
    build_blend_726(game, self, first, second, weight);
}

// Passes the call to the object at +0xC of self, when there is one.
GT_FUNCTION(0x088A8BC8u, Class_08CC2CB8_get_car_velocity, Word, (Game &game, Ptr<Object_08899D84> self, Ptr<Object_088A444C> out)) {
    const Ptr<Car> object = self->car;
    if (object != 0u) return get_velocity(game, object, out);
    return object;
}

// The 64-bit car code of the object at +0x10 of self, or -1 without one.
GT_FUNCTION(0x088A8EC0u, Class_08CC2CB8_get_car_code, DoubleWord, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A5928> object = self->car_parameters;
    const u64 result = pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    if (object != 0u) return CarParameter_car_code(game, object);
    return result;
}

} // namespace gt::game
