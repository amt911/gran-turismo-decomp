// Structured rewrites of functions from 08B036F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = pointer to an object o: resets each full table (count word equals the element count between begin and end:
// 240-byte elements at [o+0, o+4) vs o+0x10, 8-byte at [o+0x44, o+0x48) vs o+0x54, 84-byte at [o+0x60, o+0x64) vs
// o+0x70 and 6-byte at [o+0x7C, o+0x80) vs o+0x8C), writing 0xFFFF at group+2 and group+0, 0 at group+4, then
// calls the table's callee: 0x08C49A28, 0x08C49B00, 0x08C49C28, and 0x08C49D08 as a tail call for the last.
GT_FUNCTION(0x08B03A48u, reset_fully_free_tables, Void, (Game &game, Ptr<Object_0887ACD0_1> pointer)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08AFD994_1> object = pointer->body_simulation;
        const s32 first_bytes = signed_of(object->record_array.end - object->record_array.begin);
        const u32 first_count = static_cast<u32>(first_bytes >> 4) * 0xEEEEEEEFu;
        if (object->record_array.f10 == first_count) {
            put16(game, object + 0xEu, 0xFFFFu);
            object->record_array.f10 = 0u;
            put16(game, object + 0xCu, 0xFFFFu);
            copy_240_byte_records_and_shrink(game, object, pointer_cast<Object_08AFD524>(object->record_array.begin), pointer_cast<Object_08C46E38_1>(object->record_array.end));
        }
        const s32 second_bytes = signed_of(word(game, object + 0x48u) - bits(object->record_array.rest_limit));
        if (bits(object->record_array.f54) == static_cast<u32>(second_bytes >> 3)) {
            put16(game, object + 0x52u, 0xFFFFu);
            object->record_array.f54 = 0.0f;
            put16(game, object + 0x50u, 0xFFFFu);
            erase_eight_byte_range(game, object + 0x44u, bits(object->record_array.rest_limit), word(game, object + 0x48u));
        }
        const s32 third_bytes = signed_of(object->node_array.end - object->node_array.begin);
        const u32 third_count = static_cast<u32>(third_bytes >> 2) * 0x3CF3CF3Du;
        if (object->node_array.f10 == third_count) {
            put16(game, object + 0x6Eu, 0xFFFFu);
            object->node_array.f10 = 0u;
            put16(game, object + 0x6Cu, 0xFFFFu);
            erase_large_record_range(game, address_of(object->node_array), pointer_cast<Object_08C49C28_1>(object->node_array.begin), pointer_cast<Object_08C46E38_1>(object->node_array.end));
        }
        const s32 fourth_bytes = signed_of(word(game, object + 0x80u) - object->node_array.f1C);
        const u32 fourth_count = static_cast<u32>(fourth_bytes >> 1) * 0xAAAAAAABu;
        if (object->node_array.f2C == fourth_count) {
            put16(game, object + 0x8Au, 0xFFFFu);
            object->node_array.f2C = 0u;
            put16(game, object + 0x88u, 0xFFFFu);
              // v0 still holds the count multiplier
            frame.close();
            erase_six_byte_range(game, object + 0x7Cu, object->node_array.f1C, word(game, object + 0x80u));
            return;
        }
          // the failed fourth test leaves the multiplier in v0
    }
}

// Blends the object's (a0) left and right halves from sources a1 and a2: the source with the greater halfword +0xE6
// weighs 1.4 (the other 1.0), and the four vectors are normalised by the weighted sum. a3 is a table of 24-byte
// entries for 0x08B057F0.
GT_FUNCTION(0x08B06978u, prepare_two_body_constraint, Void, (Game &game, Ptr<Object_08B057F0_1> object, Ptr<Object_08AFD524> left, Ptr<Object_08AFD524> right, Ptr<Object_08AFEC54_1> table)) {
    GT_FRAME(0xA0u);
    put(game, frame.at(0x40u), table);

    const float left_angle = left->collision_shape->scale;
    const u64 left_turn = func_08C45E40(game, object, left_angle);
    put(game, frame.at(0x1Cu), static_cast<u32>(left_turn));
    put(game, frame.at(0x30u), static_cast<u32>(left_turn));
    put(game, frame.at(0x34u), static_cast<u32>(left_turn >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(left_turn >> 32));
    scale_vector3_2(game, address_of(object->vector_array[2u].x), frame.at(0x1Cu), static_cast<u32>(left_turn >> 32));
    const u64 left_vector = func_08C4AC84(game, object + 0xCu, left + 0x5Cu);
    put(game, frame.at(0x30u), static_cast<u32>(left_vector));
    put(game, frame.at(0x34u), static_cast<u32>(left_vector >> 32));
    put(game, frame.at(0x14u), static_cast<u32>(left_vector));
    put(game, frame.at(0x18u), static_cast<u32>(left_vector >> 32));
    multiply_matrix_by_vector(game, address_of(object->vector_array[3u].x), static_cast<u32>(left_vector), static_cast<u32>(left_vector >> 32));

    const float right_angle = right->collision_shape->scale;
    const u64 right_turn = func_08C45E40(game, object + 0x18u, right_angle);
    put(game, frame.at(0x0Cu), static_cast<u32>(right_turn));
    put(game, frame.at(0x30u), static_cast<u32>(right_turn));
    put(game, frame.at(0x34u), static_cast<u32>(right_turn >> 32));
    put(game, frame.at(0x10u), static_cast<u32>(right_turn >> 32));
    scale_vector3_2(game, address_of(object->vector_array[4u].x), frame.at(0x0Cu), static_cast<u32>(right_turn >> 32));
    const u64 right_vector = func_08C4AC84(game, object + 0x24u, right + 0x5Cu);
    put(game, frame.at(0x30u), static_cast<u32>(right_vector));
    put(game, frame.at(0x34u), static_cast<u32>(right_vector >> 32));
    put(game, frame.at(0x04u), static_cast<u32>(right_vector));
    put(game, frame.at(0x08u), static_cast<u32>(right_vector >> 32));
    multiply_matrix_by_vector(game, address_of(object->vector_array[5u].x), static_cast<u32>(right_vector), static_cast<u32>(right_vector >> 32));

    const s32 left_rank = left->rank;
    const s32 right_rank = right->rank;
    const float left_weight = right_rank < left_rank ? 1.4f : 1.0f;
    const float right_weight = left_rank < right_rank ? 1.4f : 1.0f;

    const float left_along0 = func_08BBBEC4(game, address_of(object->vector_array[2u]), address_of(object->first_vector));
    const float left_along1 = func_08BBBEC4(game, address_of(object->vector_array[3u]), address_of(object->second_vector));
    const float right_along0 = func_08BBBEC4(game, address_of(object->vector_array[4u]), address_of(object->vector_array[0u]));
    const float right_along1 = func_08BBBEC4(game, address_of(object->vector_array[5u]), address_of(object->vector_array[1u]));
    const float right_sum = right_along0 + right_along1;
    const float left_sum = left_along0 + left_along1;
    const float inverse = 1.0f / (left_weight * left_sum + right_weight * right_sum);

    for (u32 offset = 0x30u; offset <= 0x54u; offset += 0xCu) {
        put_float(game, frame.at(0u), inverse);
        scale_vector3_in_place(game, object + offset, frame.at(0u));
    }

    const float length = object->scale;
    const u32 left_index = bit_field(object->index, 12u, 10u);
    const float left_parameter = object->length;
    object->scale = psp_mul(inverse, length);
    add_scaled_vector_pair(game, word(game, frame.at(0x40u)) + left_index * 24u, object, left_parameter);
    const u32 right_index = object->index >> 22;
    const float right_parameter = object->length;
    const Ptr<Object_08AFEC54_1> entries = word(game, frame.at(0x40u));
    add_scaled_vector_pair(game, entries + right_index * 24u, object + 0x18u, right_parameter);
}

} // namespace gt::game
