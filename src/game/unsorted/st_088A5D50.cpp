// Structured rewrites of functions from 088A5D50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B4.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// `object` (a0): allocates a 0x18-byte record, initialises it with 0x0892F820 and keeps it at object+0x4C0; resolves the
// level record object+0x38+384*(s8)(object+8) through 0x08932558 and tail-calls 0x0892FCE0(record, -, low, high).
GT_FUNCTION(0x088A5D50u, create_level_record_data, Void, (Game &game, Ptr<Object_088A5450> object)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        const Ptr<Object_0892C4B8_1> made = static_cast<u32>(operator_new(game, 0x18u));
        Class_08CC6798_construct_2(game, made);
        object->level_record = made;
        const s32 level = s8(object->level_records.f4[0u]);
        const Ptr<Object_0892C9F0> record = object + static_cast<u32>(level) * 384u + 0x38u;
        const u64 both = func_08932558(game, record);
        const u32 low = static_cast<u32>(both);
        const u32 high = static_cast<u32>(both >> 32);
        frame.close();
        load_record_data_by_key(game, made, 0u, low, high);
    }
}

// `object` (a0): calls 0x08AF569C(object); returns -1 when it gives 0, else (found - word(object+0x9C)) >> 7 (signed).
GT_FUNCTION(0x088A7C20u, find_element_index_by_key, Word, (Game &game, Ptr<Object_088A7C20> object, u32 key, u32 a2, u32 a3)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 found = find_128_byte_element_by_key(game, object, key, a2, a3);
    if (found == 0u) {
        return 0xFFFFFFFFu;
    }
    const s32 difference = signed_of(found - object->entries_base);
    return static_cast<u32>(difference >> 7);
}

// `self` (a0), `value` (a1): when self+0x30 is set and the halfword at +0xE0 of 0x08B03BB4(self+8) is 0x1000,
// tail-calls slot 8 of self+0x30's vtable with (self+0x30, self+0x2C, value); otherwise returns 0 or 0x1000 in v0.
GT_FUNCTION(0x088A7C78u, Class_08CC2C30_forward_value_if_type_matches, Word, (Game &game, Ptr<Object_088A7C78> self, u32 value)) {
    if (self->f30 == 0u) {
        return 0u;
    }
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const Ptr<Object_088A7C78_entry> entry = get_element_3(game, self->elements, value);
    if (entry->type != 0x1000) {
        return 0x1000u;
    }
    const Ptr<Object_088A7C78_object> object = self->f30;
    const Ptr<Object_088A7C78_table> table = object->table;
    const u32 method = table->method;
    frame.close();
    low_word_before(game, table);
    return call_address(game, method, {object, self->f2C, value}).v0;
}

// `source` (a0), `target` (a1): converts the vector at source (words +4, +8 and float +0x10) through 0x08B4FC34 into a
// frame buffer and stores the four floats at target+4, target, target+0xC and target+8.
GT_FUNCTION(0x088A86BCu, Class_08CC2C68_interpolate_stored_quaternions, Void, (Game &game, Ptr<Object_088A8568> source, Ptr<Vector4> target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B4FC34, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    slerp_quaternions(game, &local_0, pointer_cast<Object_088A09DC_1>(source->left_value), pointer_cast<Object_088A09DC_1>(source->right_value), source->right_weight);
    target->y = local_0.quaternion.y;
    target->x = local_0.quaternion.x;
    target->w = local_0.quaternion.w;
    target->z = local_0.quaternion.z;
}

// `object` (a0), `slot` (a1): blends the 4-float blocks at word(object+4)+0x34 and word(object+8)+0x34 scaled by the
// floats at object+0xC and +0x10 (0x08B4A6A0, 0x08B4A890), writes the result through 0x08BADAA8 and returns 0 in v0
// (1 if any float is non-zero) and the last float read in f0.
GT_FUNCTION(0x088A8710u, Class_08CC2C68_blend_vectors_and_check_nonzero, Word, (Game &game, Ptr<Object_088A8568> object, u32 slot)) {
    GT_FRAME(0x60u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{20u, 0x50u}, {31u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}});
    put(game, frame.at(0x30u), slot);
    const Ptr<Object_088A8AC4_1> first = object->left_value;
    const Ptr<Object_088A8AC4_1> second = object->right_value;
    const float input_x = object->left_weight;
    const float input_y = object->right_weight;
    const u32 vec_a = frame.at(0x10u);
    const u32 vec_b = frame.at(0x0u);
    const u32 pack = frame.at(0x20u);
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_float(game, vec_a + offset, float_at(game, first + 0x34u + offset));
    }
    scale_vector4(game, vec_a, input_x);
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_float(game, vec_b + offset, float_at(game, second + 0x34u + offset));
    }
    scale_vector4(game, vec_b, input_y);
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_float(game, pack + offset, float_at(game, vec_a + offset));
    }
    add_vector4(game, pack, pack, vec_b);
    store_four_words(game, frame.at(0x30u), pack);
    const Ptr<Vector4> result = word(game, frame.at(0x30u));
    float last = result->x;
    if (last != 0.0f) {
        return 1u;
    }
    last = result->y;
    if (last != 0.0f) {
        return 1u;
    }
    last = result->z;
    if (last != 0.0f) {
        return 1u;
    }
    last = result->w;
    const u32 returned = last == 0.0f ? 0u : 1u;
    return returned;
}

// `owner` (self): if its member at +8 is non-null, tail-calls that member's virtual slot 0x18 with the member as self.
GT_FUNCTION(0x088A95A4u, Class_08CC2DF8_call_member_virtual, Word, (Game &game, Ptr<Object_088A95A4> self)) {
    const Ptr<Object_088A95A4_result> object = self->child;
    if (object == 0u) return object;
    const Ptr<Object_088A95A4_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {object}).v0;
}

} // namespace gt::game
