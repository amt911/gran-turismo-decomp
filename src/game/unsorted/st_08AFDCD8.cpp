// Structured rewrites of functions from 08AFDCD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C4.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of a positioned object: (object, model, direction, position, velocity or null, offset or null, two flag bytes;
// on the stack a third flag byte, a kind half and a fourth flag byte). Copies the vectors, sets the flags and runs the first update.
GT_FUNCTION(0x08B00484u, construct_positioned_object, Word,
            (Game &game, Ptr<Object_08AFD67C> object, Ptr<Object_08B00484_1> model, u32 direction, Ptr<Object_08B00484_3> position, u32 velocity, Ptr<Object_08B00484_5> offset, u32 base_flags_word, u32 bit_four_flag)) {
    const u32 base_flags = base_flags_word & 0xFFu;
    const u32 flag_10 = bit_four_flag & 0xFFu;
    Frame frame(game, 0x60u);
    object->rotation_x = position->f0;
    object->rotation_y = position->f4;
    const u32 position_z = position->f8;
    const u32 flag_20 = u8_at(game, frame.at(0x60u));
    object->rotation_z = position_z;
    const u32 position_w = position->fC;
    const u32 flag_80_off = u8_at(game, frame.at(0x68u));
    object->rotation_w = position_w;
    for (u32 axis = 0u; axis < 12u; axis += 4u) put(game, object + 0x20u + axis, word(game, direction + axis));
    if (velocity != 0u) {
        for (u32 axis = 0u; axis < 12u; axis += 4u) put(game, object + 0x38u + axis, word(game, velocity + axis));
    } else {
        object->f38 = 0u;
        object->f40 = 0u;
        object->f3C = 0u;
    }
    object->f80 = 0u;
    object->f88 = 0u;
    object->f84 = 0u;
    object->f8C = 0u;
    object->f94 = 0u;
    object->f90 = 0u;

    const u32 flags = (flag_20 != 0u ? 0x20u : 0u) | base_flags | (flag_10 != 0u ? 0x10u : 0u) | (flag_80_off != 0u ? 0u : 0x80u);
    const u32 kind = word(game, frame.at(0x64u));
    object->pool = model;
    object->flags = flags;
    object->fEC = 0xFFFFu;
    object->fD0 = 0xFFFFFFFFu;
    object->fEA = 0xFFFFu;
    object->fE0 = kind;
    object->fD4 = 0u;
    object->fDC = 0u;
    const u32 model_x = model->f24.x;
    const u32 model_z = model->f24.z;
    const u32 model_y = model->f24.y;
    put_float(game, frame.at(0x14u), float_of(model_x));
    put_float(game, frame.at(0x18u), float_of(model_y));
    put_float(game, frame.at(0x1Cu), float_of(model_z));
    const u64 found = func_08BAE278(game, object, frame.at(0x14u));
    const Ptr<Vector4> low = static_cast<u32>(found);
    const Ptr<Vector3> high = static_cast<u32>(found >> 32);
    put(game, frame.at(0u), low);
    put(game, frame.at(4u), high);
    put(game, frame.at(0x30u), low);
    put(game, frame.at(0x34u), high);
    rotate_vector_by_quaternion(game, frame.at(0x20u), low, high);
    add_to_vector3(game, address_of(object->position), frame.at(0x20u));
    object->fE6 = 0x7FFFu;
    func_08AFEA88(game, object);
    if (offset != 0u) {
        const u32 offset_z = offset->f8;
        const u32 offset_x = offset->f0;
        const u32 offset_y = offset->f4;
        put_float(game, frame.at(0x10u), float_of(offset_z));
        put_float(game, frame.at(8u), float_of(offset_x));
        put_float(game, frame.at(0xCu), float_of(offset_y));
    } else {
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), 0u);
        put(game, frame.at(0x10u), 0u);
    }
    set_angular_velocity(game, pointer_cast<Object_08AFD524>(object), frame.at(8u));
    reset_to_unit_y(game, address_of(object->fB0));
    return update_bounding_box(game, object);
}

// (record, first, second): adds the 14-bit field at +2 of `second` into the one at +2 of `first`, writes each node of the chain
// at *(record) + 240 * signed halfword `second[0]` its +0xEA halfword (the difference (first - record[0x7C]) / 3) stepping by
// 0x08C46D74's signed halfword index, then builds the two blocks on the frame, runs 0x08C48EC4 on them, copies second[0] to
// first[0], sets bit 15 of second+2 and returns `first`.
GT_FUNCTION(0x08B02D8Cu, merge_element_chains, Word, (Game &game, Ptr<Object_08AFD994_1> record, Ptr<Object_08B02D8C_1> first, Ptr<Object_08B02D8C_2> second, Ptr<Object_08AFD524>, Ptr<Object_08AFD524>, Ptr<Object_08AFD524>, Ptr<Object_08AFD524>, Ptr<Object_08AFD524>)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(Object_08C48EC4_1, local_0, 0u);
    const u32 block = frame.at(0x70u);
    const u32 first_flags = first->f2;
    const u32 second_flags = second->f2;
    const s32 first_field = signed_of(first_flags << 18) >> 18;
    const s32 second_field = signed_of(second_flags << 18) >> 18;
    first->f2 = with_bit_field(first_flags, static_cast<u32>(first_field + second_field), 0u, 14u);
    put8(game, frame.at(0x50u), static_cast<u32>(second_field));
    const Ptr<Object_08C470A4> record_offset = record->node_array.f1C;
    const u32 scaled = static_cast<u32>(signed_of(first - record_offset) >> 1) * 0xAAAAAAABu;
    const Ptr<Object_08AFD524> base = pointer_cast<Object_08AFD524>(record->record_array.begin);
    const Ptr<Object_08AFD524> walk_start = base + static_cast<u32>(second->index) * 240u;
    const u32 spill = word(game, frame.at(0x50u));
    put(game, frame.at(0x70u), spill);
    put(game, frame.at(0x78u), walk_start);
    put(game, frame.at(0x5Cu), 0u);
    put(game, frame.at(0x58u), walk_start);
    put(game, frame.at(0x54u), record);
    put(game, frame.at(0x60u), spill);
    put(game, frame.at(0x64u), record);
    put(game, frame.at(0x68u), walk_start);
    put(game, frame.at(0x6Cu), 0u);
    put(game, frame.at(0x74u), record);
    put(game, frame.at(0x7Cu), 0u);
    while (word(game, frame.at(0x78u)) != 0u) {
        const Ptr<Object_08AFD524> node = word(game, frame.at(0x78u));
        node->slot_index = scaled;
        put(game, frame.at(0x7Cu), node);
        const s32 step = static_cast<s16>(forward_variadic_call(game, node, block, record));
        u32 next = 0u;
        if (step >= 0) next = word(game, word(game, frame.at(0x74u))) + static_cast<u32>(step) * 240u;
        put(game, frame.at(0x78u), next);
    }
    const u32 first_k = static_cast<u32>(first->index);
    const u32 second_k = static_cast<u32>(second->index);
    put8(game, frame.at(0x30u), record);
    put8(game, frame.at(0x20u), record);
    const u32 first_offset = first_k * 240u;
    const u32 second_offset = second_k * 240u;
    const Ptr<Object_08AFD524> record_base = pointer_cast<Object_08AFD524>(record->record_array.begin);
    const u32 spilled_record = word(game, frame.at(0x30u));
    const u32 zero_record = word(game, frame.at(0x20u));
    const u32 end_a = record_base + second_offset;
    const u32 end_b = record_base + first_offset;
    local_0.zero_value = zero_record;
    local_0.one_value = record;
    put(game, frame.at(0x34u), record);
    put(game, frame.at(0x44u), record);
    put(game, frame.at(0x14u), record);
    put(game, frame.at(0x24u), record);
    put(game, frame.at(0x10u), spilled_record);
    put(game, frame.at(0x18u), end_b);
    local_0.two_value = end_a;
    put(game, frame.at(0x3Cu), 0u);
    put(game, frame.at(0x38u), end_b);
    put(game, frame.at(0x40u), spilled_record);
    put(game, frame.at(0x48u), end_b);
    put(game, frame.at(0x4Cu), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x28u), end_a);
    local_0.three_value = 0u;
    remove_member_from_node_table(game, frame.at(0x10u), &local_0, block);
    first->index = u16(second->index);
    second->f2 |= 0x8000u;
    return first;
}

} // namespace gt::game
