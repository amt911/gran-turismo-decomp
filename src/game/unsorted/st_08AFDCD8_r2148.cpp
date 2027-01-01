// Structured rewrites of functions from 08AFDCD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFDCD8_r2148 {

using namespace gt::game::structured;

} // namespace st_08AFDCD8_r2148
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AFDCD8_r2148;

// For each enabled pair of the slot block at other+0xD8, builds the geometry record via 0x08B01F0C and fills its
// mid-point/scale fields. a0 = object, a1..a3 = arguments, t0 = table, t1 = argument, t2 = other, t3 = argument;
// stack: +0x160 = slot index, +0x164 = result word, +0x168 = mask. Returns the stack word at 0x164.
GT_FUNCTION(0x08AFDCD8u, add_edge_pair_contacts, Word,
            (Game &game, Ptr<Object_08AFD524> object, Ptr<Object_08AFD994_1> first_value, u32 second_value, u32 slot_number, Ptr<Vector4> table, u32 fifth_value, Ptr<Object_08AFD524> other, u32 last_value)) {
    Frame frame(game, 0x160u);
    const u32 slot_index = word(game, frame.at(0x160u));
    const u32 result_word = frame.at(0x164u);
    const u32 mask = word(game, frame.at(0x168u));
    const Ptr<Object_08B03170> slot = other->collision_shape + slot_index * 0x200u + 0x80u;
    const Ptr<Object_08B03170> object_slot = object->collision_shape + slot_number * 0x200u + 0x80u;
    const u32 count = bit_field(slot->packed_counts, 25, 5);
    put(game, frame.at(0x110u), slot_number);
    put(game, frame.at(0x108u), first_value);
    put(game, frame.at(0x104u), object_slot);
    put(game, frame.at(0x10Cu), second_value);
    put(game, frame.at(0x114u), fifth_value);
    put(game, frame.at(0x118u), last_value);
    if (count != 0u) {
        Ptr<Object_08AFDCD8_entries> entries = address_of(slot->f1C0);
        // The count is read again after every pair: the calls may change it.
        for (u32 pair = 0u; pair < bit_field(slot->packed_counts, 25, 5); ++pair, ++entries) {
            const u32 first_index = entries->f0;
            const u32 second_index = entries->f1;
            if (((1u << (first_index & 31u)) & mask) != 0u) continue;
            if ((mask & (1u << (second_index & 31u))) != 0u) continue;
            const Ptr<Vector4> first_vector = table + (first_index << 4);
            const Ptr<Vector4> second_vector = table + (second_index << 4);
            const u64 segment = func_08C45F44(game, second_vector, first_vector);
            put(game, frame.at(0x1Cu), frame.at(0x60u));
            put(game, frame.at(0x60u), static_cast<u32>(segment));
            put(game, frame.at(0x64u), static_cast<u32>(segment >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(segment));
            put(game, frame.at(0xF4u), static_cast<u32>(segment >> 32));
            subtract_vector4_2(game, frame.at(0xD4u), static_cast<u32>(segment), static_cast<u32>(segment >> 32));
            put_float(game, frame.at(0x80u), float_at(game, frame.at(0xD4u)));
            put_float(game, frame.at(0x84u), float_at(game, frame.at(0xD8u)));
            put_float(game, frame.at(0x88u), float_at(game, frame.at(0xDCu)));
            if (clip_segment_to_planes(game, word(game, frame.at(0x104u)), first_vector, frame.at(0x80u), frame.at(0x20u), frame.at(0x24u)) == 0u)
                continue;
            put_float(game, frame.at(0x74u), first_vector->x);
            put_float(game, frame.at(0x78u), first_vector->y);
            put_float(game, frame.at(0x7Cu), first_vector->z);
            put(game, frame.at(0x18u), first_vector);
            const u32 hit = find_nearest_segment_pair(game, word(game, frame.at(0x104u)), word(game, frame.at(0x114u)), frame.at(0x74u), frame.at(0x80u), frame.at(0x28u), frame.at(0x8Cu), frame.at(0x2Cu));
            put(game, frame.at(0x100u), hit);
            if (static_cast<s32>(hit) < 0) continue;
            if (float_at(game, frame.at(0x2Cu)) < float_at(game, frame.at(0x20u)))
                put(game, frame.at(0x2Cu), word(game, frame.at(0x20u)));
            if (float_at(game, frame.at(0x24u)) < float_at(game, frame.at(0x2Cu)))
                put(game, frame.at(0x2Cu), word(game, frame.at(0x24u)));
            put(game, frame.at(0x14u), first_vector);
            const float parameter = float_at(game, frame.at(0x2Cu));
            const u64 point = func_08C45EA8(game, frame.at(0x80u), parameter);
            put(game, frame.at(0x48u), static_cast<u32>(point));
            put(game, frame.at(0x4Cu), static_cast<u32>(point >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(point));
            put(game, frame.at(0xF4u), static_cast<u32>(point >> 32));
            const u64 shifted = func_08C46048(game, frame.at(0x14u), frame.at(0x48u));
            put(game, frame.at(0x50u), static_cast<u32>(shifted));
            put(game, frame.at(0x54u), static_cast<u32>(shifted >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(shifted));
            put(game, frame.at(0xF4u), static_cast<u32>(shifted >> 32));
            const u64 node = func_08C45F30(game, object, frame.at(0x50u));
            put(game, frame.at(0x58u), static_cast<u32>(node));
            put(game, frame.at(0x5Cu), static_cast<u32>(node >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(node));
            put(game, frame.at(0xF4u), static_cast<u32>(node >> 32));
            const Ptr<Vector3> position = word(game, word(game, static_cast<u32>(node >> 32)));
            put_float(game, frame.at(0xC8u), position->x);
            put_float(game, frame.at(0xCCu), position->y);
            put_float(game, frame.at(0xD0u), position->z);
            const Ptr<Object_08AFDCD8_extent> extent = word(game, static_cast<u32>(node >> 32) + 4u);
            scale_vector(game, frame.at(0xD4u), extent->f0, address_of(extent->f4));
            add_vector3_2(game, frame.at(0xBCu), frame.at(0xC8u), frame.at(0xD4u));
            rotate_vector_by_quaternion(game, frame.at(0x98u), word(game, frame.at(0x58u)), frame.at(0xBCu));
            const u64 basis = func_08BDCCB8(game, frame.at(0x98u), object + 0x20u);
            put(game, frame.at(0x40u), static_cast<u32>(basis));
            put(game, frame.at(0x44u), static_cast<u32>(basis >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(basis));
            put(game, frame.at(0xF4u), static_cast<u32>(basis >> 32));
            add_vector3_2(game, frame.at(0xA4u), static_cast<u32>(basis), static_cast<u32>(basis >> 32));
            const u64 world = func_08BAE278(game, object, frame.at(0x8Cu));
            put(game, frame.at(0x3Cu), static_cast<u32>(world >> 32));
            put(game, frame.at(0x38u), static_cast<u32>(world));
            put(game, frame.at(0xF4u), static_cast<u32>(world >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(world));
            const Ptr<Object_08AFDCD8_placed> placed = func_08BAE28C(game, frame.at(0x38u));
            put(game, frame.at(0x10u), placed);
            rotate_vector_by_quaternion(game, frame.at(0xD4u), placed->f0, placed->f4);
            negate_vector3(game, frame.at(0xB0u), frame.at(0xD4u));
            const u64 other_basis = func_08BAC270(game, frame.at(0xA4u), other + 0x20u);
            put(game, frame.at(0x30u), static_cast<u32>(other_basis));
            put(game, frame.at(0x34u), static_cast<u32>(other_basis >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(other_basis));
            put(game, frame.at(0xF4u), static_cast<u32>(other_basis >> 32));
            subtract_vectors(game, frame.at(0x68u), static_cast<u32>(other_basis), static_cast<u32>(other_basis >> 32));
            put(game, frame.at(0u), word(game, frame.at(0x160u)));
            put(game, frame.at(8u), frame.at(0x68u));
            put(game, frame.at(4u), pair);
            put(game, frame.at(0xCu), frame.at(0xB0u));
            const Ptr<Object_08B011F0_result> record = set_element_vectors_in_group_order(game, word(game, frame.at(0x108u)), result_word, 2u, word(game, frame.at(0x10Cu)), word(game, frame.at(0x110u)), word(game, frame.at(0x100u)), frame.at(0x98u), word(game, frame.at(0x118u)));
            if (record == 0u) break;
            record->angle = float_at(game, frame.at(0x28u));
            const float half = 0.5f;
            const Ptr<Object_088A82F8_2> mine = object->collision_shape;
            const Ptr<Object_088A82F8_2> theirs = other->collision_shape;
            const float sum_a = mine->y_coordinate + theirs->y_coordinate;
            const float sum_b = mine->x_coordinate + theirs->x_coordinate;
            record->f24 = sum_a * half;
            record->f28 = sum_b * half;
            const Ptr<Object_088A82F8_2> mine2 = object->collision_shape;
            const Ptr<Object_088A82F8_2> theirs2 = other->collision_shape;
            record->f2C = psp_mul(mine2->z_coordinate, theirs2->z_coordinate);
        }
    }
    return word(game, result_word);
}

// Passes two records (halfword at +2) on to 0x08B02D8C, the one whose halfword, shifted left 18 and taken as signed, is greater going first
// (in the order given when neither is); the first record given is also the fifth argument. Equal pointers return the first at once.
GT_FUNCTION(0x08B02F64u, merge_chains_in_key_order, Word, (Game &game, Ptr<Object_08AFD994_1> record, Ptr<Object_08AFD524> first, Ptr<Object_08B02F64_2> second, Ptr<Object_08AFD524> fourth, Ptr<Object_08B02F64_4>, Ptr<Object_08AFD524> sixth, Ptr<Object_08AFD524> seventh, Ptr<Object_08AFD994_1> eighth)) {
    if (first == second) {
        return first;
    }
    const s32 first_key = static_cast<s32>(u16_at(game, first + 2u) << 18);
    const s32 second_key = static_cast<s32>(u32(second->key) << 18);
    if (first_key < second_key) {
        return merge_element_chains(game, record, pointer_cast<Object_08B02D8C_1>(second), pointer_cast<Object_08B02D8C_2>(first), fourth, first, sixth, seventh,
                             pointer_cast<Object_08AFD524>(eighth));
    } else {
        return merge_element_chains(game, record, pointer_cast<Object_08B02D8C_1>(first), pointer_cast<Object_08B02D8C_2>(second), fourth, first, sixth, seventh,
                             pointer_cast<Object_08AFD524>(eighth));
    }
}

} // namespace gt::game

