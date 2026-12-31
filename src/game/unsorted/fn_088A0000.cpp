// Functions from 088A0000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088A0088u, Class_08CC2590_get_blended_value_10, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f78;
    const float rightValue = right->f78;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

// Bit field of a word in the object at self+0xC.
GT_FUNCTION(0x088A00B0u, func_088A00B0, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = object->packed_flags;
    return (flags >> 25u) & 0x1u;
}

// Low 10 bits of a word in the object at self+0xC.
GT_FUNCTION(0x088A00C0u, func_088A00C0, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    return object->packed_flags & 0x3FFu;
}

// Class_08CC2590_get_blended_table_value with other constants:
GT_FUNCTION(0x088A00D0u, Class_08CC2590_get_blended_table_value_2, Float, (Game &game, Ptr<Object_0889FC80> self, u32 index)) {
    const u32 offset = index << 2;
    const Ptr<Object_088A00D0_first> first = self->left_object + offset;
    const Ptr<Object_088A00D0_second> second = self->right_object + offset;
    const float a = first->fC8;
    const float second_weight = self->right_weight;
    const float b = second->fC8;
    const float first_weight = self->left_weight;
    const float weighted = hot::psp_mul(second_weight, b);
    return hot::psp_mul(first_weight, a) + weighted;
}

// Bit field of a word in the object at self+0x8.
GT_FUNCTION(0x088A0104u, func_088A0104, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const u32 flags = object->fABC;
    return (flags >> 6u) & 0x7u;
}

GT_FUNCTION(0x088A0114u, Class_08CC2590_get_blended_table_value_3, Float, (Game &game, Ptr<Object_0889FC80> self, u32 index)) {
    const u32 offset = index << 2;
    const Ptr<Object_088A0114_first> first = self->left_object + offset;
    const Ptr<Object_088A0114_second> second = self->right_object + offset;
    const float a = first->f4E8;
    const float second_weight = self->right_weight;
    const float b = second->f4E8;
    const float first_weight = self->left_weight;
    const float weighted = hot::psp_mul(second_weight, b);
    return hot::psp_mul(first_weight, a) + weighted;
}

GT_FUNCTION(0x088A0148u, Class_08CC2590_get_blended_keyframe_vector, Void, (Game &game, Ptr<Object_0889FC80> self, Ptr<Vector3> out, u32 frame_index)) {
    // Blends the three floats of one of four key frames from two tracks with the weights at +0x10/+0x14.
    const u32 slot = static_cast<u32>(static_cast<s32>(frame_index) % 4);
    const u32 offset = (slot << 4) + 0x130u;
    const Ptr<Object_088A0148_track_a> track_a = self->left_object + offset;
    const Ptr<Object_088A0148_track_b> track_b = self->right_object + offset;
    const float weight_a = self->left_weight;
    const float weight_b = self->right_weight;
    const float a_x = track_a->x;
    const float b_x = track_b->x;
    const float x = hot::psp_mul(a_x, weight_a) + hot::psp_mul(b_x, weight_b);
    const float a_y = track_a->y;
    const float b_y = track_b->y;
    const float a_z = track_a->z;
    const float b_z = track_b->z;
    out->x = x;
    const float y_weight_a = self->left_weight;
    const float y_weight_b = self->right_weight;
    out->y = hot::psp_mul(a_y, y_weight_a) + hot::psp_mul(b_y, y_weight_b);
    const float z_weight_b = self->right_weight;
    const float z_weight_a = self->left_weight;
    const float b_z_term = hot::psp_mul(b_z, z_weight_b);
    out->z = hot::psp_mul(a_z, z_weight_a) + b_z_term;
}

// Bit field of a word in the object at self+0x8.
GT_FUNCTION(0x088A01E0u, func_088A01E0, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const u32 flags = object->fABC;
    return (flags >> 9u) & 0xfu;
}

// Copies the six words of record a2 (24 bytes each) to a1.
GT_FUNCTION(0x088A01F0u, Class_08CC2590_copy_indexed_six_words, Void, (Game &game, Ptr<Object_0889FC80> self, Ptr<Object_088A01F0_1> out, u32 index)) {
    const Ptr<Object_088A01F0_record> record = (index << 5) - (index << 3) + self->left_object;
    const u32 last = record->fEC;
    const u32 a = record->fD8;
    const u32 b = record->fDC;
    const u32 c = record->fE0;
    const u32 d = record->fE4;
    const u32 e = record->fE8;
    out->f14 = last;
    out->f0 = a;
    out->f4 = b;
    out->f8 = c;
    out->fC = d;
    out->f10 = e;
}

// Bit field of a word in the object at self+0xC.
GT_FUNCTION(0x088A0238u, func_088A0238, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = object->packed_flags;
    return (flags >> 10u) & 0xfu;
}

// Bit field of a word in the object at self+0xC.
GT_FUNCTION(0x088A0248u, func_088A0248, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = object->packed_flags;
    return (flags >> 14u) & 0x7fu;
}

// Bit field of a word in the object at self+0xC.
GT_FUNCTION(0x088A0274u, func_088A0274, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = object->packed_flags;
    return (flags >> 26u) & 0x1u;
}

// Bit field of a word in the object at self+0xC.
GT_FUNCTION(0x088A0284u, func_088A0284, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = object->packed_flags;
    return (flags >> 27u) & 0x1u;
}

// Bit field of a word in the object at self+0xC.
GT_FUNCTION(0x088A0294u, func_088A0294, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = object->packed_flags;
    return (flags >> 28u) & 0x1u;
}

// Bit field of a word in the object at self+0xC.
GT_FUNCTION(0x088A02A4u, func_088A02A4, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = object->packed_flags;
    return (flags >> 29u) & 0x1u;
}

// Bit field of a word in the object at self+0xC.
GT_FUNCTION(0x088A02B4u, func_088A02B4, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = object->packed_flags;
    return (flags >> 30u) & 0x1u;
}

// Top bit of a word in the object at self+0xC.
GT_FUNCTION(0x088A02C4u, func_088A02C4, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    return object->packed_flags >> 31u;
}

// func_088A00C0 with other constants:
GT_FUNCTION(0x088A02D4u, func_088A02D4, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    return object->fABC & 0x1u;
}

// Bit field of a word in the object at self+0xC.
GT_FUNCTION(0x088A02E4u, func_088A02E4, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = object->fABC;
    return (flags >> 1u) & 0x1u;
}

GT_FUNCTION(0x088A02F4u, Class_08CC2590_get_blended_value_11, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f7C;
    const float rightValue = right->f7C;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A031Cu, Class_08CC2590_get_blended_value_12, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f80;
    const float rightValue = right->f80;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A0344u, Class_08CC2590_get_blended_value_13, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f84;
    const float rightValue = right->f84;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A036Cu, Class_08CC2590_get_blended_value_14, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> left = self->left_object;
    const Ptr<Object_088A09DC_1> right = self->right_object;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f88;
    const float rightValue = right->f88;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

// Low 6 bits of a halfword in the object at self+0xC.
GT_FUNCTION(0x088A0394u, func_088A0394, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u32 flags = u16_at(game, object + 0xABEu);
    return flags & 0x3Fu;
}

GT_FUNCTION(0x088A03A4u, func_088A03A4, Float, (Game &game, Ptr<Object_0889FC80> self)) {
    return self->left_object->f8C;
}

// func_0889FD38 with other constants:
GT_FUNCTION(0x088A03B0u, func_088A03B0, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const u32 flags = object->fABC;
    return (flags >> 2u) & 0x1u;
}

// Field 0xAC0u of the object at +0x8.
GT_FUNCTION(0x088A03C0u, func_088A03C0, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    return static_cast<u32>(s8_at(game, object + 0xAC0u));
}

GT_FUNCTION(0x088A03CCu, func_088A03CC, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    return self->left_object + static_cast<std::uint32_t>(2757);
}

// A signed 24-bit value: the word without its low byte.
GT_FUNCTION(0x088A03D8u, func_088A03D8, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    const s32 value = static_cast<s32>(object->fAC0);
    return static_cast<u32>(value >> 8);
}

// Field 0xAC4u of the object at +0x8.
GT_FUNCTION(0x088A03E8u, func_088A03E8, Word, (Game &game, Ptr<Object_0889FC80> self)) {
    const Ptr<Object_088A09DC_1> object = self->left_object;
    return static_cast<u32>(object->fAC4);
}

// Copies a byte of the object at self+0xC to *destination; v0 is left with the object.
GT_FUNCTION(0x088A03F4u, func_088A03F4, Word, (Game &game, Ptr<Object_0889FC80> self, Ptr<u8> destination)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    const u8 value = u8_at(game, object + 0xA78u);
    *destination = value;
    return object;
}

// Copies the 0x3C bytes at +0xA78 of the object at +0xC to a1.
GT_FUNCTION(0x088A0404u, Class_08CC2590_copy_member_data_block, Word, (Game &game, Ptr<Object_0889FC80> self, Ptr<Object_088A0404_1> destination)) {
    const Ptr<Object_088A09DC_1> object = self->right_object;
    Ptr<Object_088A0404_source> source = address_of(object->source);
    const u32 end = object + 0xAA8u;
    for (; source != end; ++source, ++destination) {
        const u32 first = source->f0;
        const u32 second = source->f4;
        const u32 third = source->f8;
        const u32 fourth = source->fC;
        destination->f0 = first;
        destination->f4 = second;
        destination->f8 = third;
        destination->fC = fourth;
    }
    const u32 last = source->f8;
    const u32 head = source->f0;
    const u32 next = source->f4;
    destination->f8 = last;
    destination->f0 = head;
    destination->f4 = next;
    return last;
}

// Class_08CC2590_get_interpolated_quaternion(o, out): out = slerp_quaternions(o's words +8 and +12, the float +20) as four floats.
GT_FUNCTION(0x088A05D4u, Class_08CC2590_get_interpolated_quaternion, Void, (Game &game, Ptr<Object_0889FC80> o, Ptr<Object_088A05D4_1> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B4FC34, local_0, 0u);
    (void)slerp_quaternions(game, &local_0, o->left_object, o->right_object, o->right_weight);
    out->f4 = bits(local_0.quaternion.y);
    out->quaternion_x = bits(local_0.quaternion.x);
    out->quaternion_w = bits(local_0.quaternion.w);
    out->quaternion_z = bits(local_0.quaternion.z);
}

// Class_08CC2590_is_blended_vector_nonzero(self, a1): p = self[8], q = self[0xC] (two records with a four-float vector at +0x34), r = self[0x10], s = self[0x14] (floats). The vector sp[0x10..0x1C] = p's, rotated by scale_vector4(sp + 0x10; f12 = r); sp[0..0xC] = q's, rotated by scale_vector4(sp; f12 = s); sp[0x20..0x2C] = a copy of sp[0x10..0x1C];
// add_vector4(sp + 0x20, sp + 0x20, sp); sp[0x30] = a1 and store_four_words(sp + 0x30, sp + 0x20) leave in sp[0x30] a pointer to four floats: v0 = 0 when all four are 0.0f, else 1.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x088A0628u, Class_08CC2590_is_blended_vector_nonzero, Word, (Game &game, Ptr<Object_0889FC80> self, u32 a1)) {
    GT_FRAME(0x60u);
    const Ptr<Object_088A09DC_1> p = self->left_object;
    put(game, frame.at(0x30u), a1);
    const Ptr<Object_088A09DC_1> q = self->right_object;
    const float r = self->left_weight;
    const float s = self->right_weight;
    for (u32 i = 0u; i != 4u; ++i) put(game, frame.at(0x10u + 4u * i), p->vector[i]);
    scale_vector4(game, frame.at(0x10u), r);
    for (u32 i = 0u; i != 4u; ++i) put(game, frame.at(4u * i), q->vector[i]);
    scale_vector4(game, frame.at(0u), s);
    for (u32 i = 0u; i != 4u; ++i) put(game, frame.at(0x20u + 4u * i), word(game, frame.at(0x10u + 4u * i)));
    add_vector4(game, frame.at(0x20u), frame.at(0x20u), frame.at(0u));
    store_four_words(game, frame.at(0x30u), frame.at(0x20u));
    const Ptr<float> values = word(game, frame.at(0x30u));
    bool any = false;
    for (u32 i = 0u; i != 4u; ++i) any = any || values[i] != 0.0f;
    return any ? 1u : 0u;
}

// construct_weighted_source_blend(self = a0, first = a1, second = a2, t = f12): constructor. The two pointers default to each other
// (movz), 1 - t and t go to +0x10 / +0x14, four 0x1C-byte rows at +0x18 with vtable 0x08CC2C68 and four 0x14-byte
// rows at +0x88 with vtable 0x08CC3630. Four rounds then fill each row pair from construct_blend_2 (a0 = frame +0x14,
// the row's two sources at + (0x170 + i * 0xB8) + 8, f12 = t). v0 = 4.
GT_FUNCTION(0x088A09DCu, construct_weighted_source_blend, Word, (Game &game, Ptr<Object_0889FC80> self, Ptr<Object_088A09DC_1> first_arg, Ptr<Object_088A09DC_1> second_arg, float t)) {
    GT_FRAME(0x70u);
    const u32 sp = frame.at(0u);

    const float one_minus_t = 1.0f - t;
    const float blend_factor = t;
    const Ptr<Object_088A09DC_1> first = (first_arg == 0u) ? second_arg : first_arg;
    const Ptr<Object_088A09DC_1> second = (second_arg == 0u) ? first_arg : second_arg;

    self->method_table = methods_08CC2590;
    self->secondary_method_table = methods_08CC26B4;
    self->right_object = second;
    self->left_object = first;
    self->left_weight = one_minus_t;
    self->right_weight = t;

    Ptr<Object_088A8568> row = address_of(self->f18[0u]);
    for (u32 i = 0; i != 4u; ++i, ++row) {
        row->method_table = methods_08CC2C68;
        row->secondary_method_table = methods_08CC4110;
        row->f18 = 0u;
    }
    Ptr<Object_088A09DC_small> small = address_of(self->f88[0u]);
    for (u32 i = 0; i != 4u; ++i, ++small) small->method_table = methods_08CC3630;

    u32 source_offset = 0x170u;
    u32 aux_offset = 0x450u;
    Ptr<Object_088A8568> row2 = address_of(self->f18[0u]);
    Ptr<Object_088A09DC_small> small2 = address_of(self->f88[0u]);
    for (u32 i = 0; i != 4u; ++i) {
        const Ptr<Object_088A8AC4_1> source1 = self->left_object + source_offset + 8u;
        const Ptr<Object_088A8AC4_1> source2 = self->right_object + source_offset + 8u;
        construct_blend_2(game, sp + 0x14u, source1, source2, blend_factor);

        row2->left_value = word(game, sp + 0x18u);
        row2->left_weight = float_at(game, sp + 0x20u);
        row2->right_value = word(game, sp + 0x1Cu);
        row2->right_weight = float_at(game, sp + 0x24u);
        row2->f18 = word(game, sp + 0x2Cu);
        ++row2;

        const u32 cand1 = self->left_object + aux_offset + 8u;
        const u32 cand2 = self->right_object + aux_offset + 8u;
        const u32 chosen1 = (cand1 == 0u) ? cand2 : cand1;  // movz
        const u32 chosen2 = (cand2 != 0u) ? cand2 : cand1;  // movn
        small2->f4 = chosen1;
        small2->f8 = chosen2;
        small2->rest_weight = one_minus_t;
        small2->weight = blend_factor;
        ++small2;

        put(game, sp + 0x28u, methods_08CC2760);
        put(game, sp + 0x00u, methods_08CC2790);
        put(game, sp + 0x04u, chosen1);
        put(game, sp + 0x08u, chosen2);
        put_float(game, sp + 0x0Cu, one_minus_t);
        put_float(game, sp + 0x10u, blend_factor);
        put(game, sp + 0x14u, methods_08CBF428);

        source_offset += 0xB8u;
        aux_offset += 0x24u;
    }
    return 4u;
}

GT_FUNCTION(0x088A0FD4u, func_088A0FD4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC27C0;
    return methods_08CC27C0;
}

GT_FUNCTION(0x088A0FE4u, Class_08CC27C0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC27C0;
    return methods_08CC27C0;
}

GT_FUNCTION(0x088A0FF4u, Class_08CC27C0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC27C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x088A1128u, func_088A1128, Word, (Game &game, Ptr<Object_088A1128> self)) {
    self->method_table = methods_08CC27D0;
    return func_08B08340(game, pointer_cast<Object_088A10B4>(self));
}

GT_FUNCTION(0x088A1138u, Class_08CC27D0_destroy, Word, (Game &game, Ptr<Object_088A1128> self)) {
    self->method_table = methods_08CC27D0;
    return func_08B08340(game, pointer_cast<Object_088A10B4>(self));
}

GT_FUNCTION(0x088A1148u, Class_08CC27D0_destroy_and_free, Void, (Game &game, Ptr<Object_088A1128> self)) {
    self->method_table = methods_08CC27D0;
    {
        GT_FRAME(0x10u);
        func_08B08340(game, pointer_cast<Object_088A10B4>(self));
    }
    operator_delete(game, self);
}

// Clears the array of +0x14 words at +0x20.
GT_FUNCTION(0x088A12C8u, Class_08CC2800_clear_word_array, Word, (Game &game, Ptr<Object_08891080_2> self)) {
    u32 result = self->slot_count;
    if (static_cast<s32>(result) > 0) {
        s32 index = 0;
        do {
            const Ptr<u32> array = self->word_array;
            array[index] = 0u;
            ++index;
        } while (index < static_cast<s32>(self->slot_count));
        result = 0u;
    }
    return result;
}

GT_FUNCTION(0x088A1300u, func_088A1300, Word, (Game &)) {
    return 64u;
}

// Calls the same method on every element of the array at +8.
GT_FUNCTION(0x088A1324u, Class_08CC2800_call_on_every_element, Word, (Game &game, Ptr<Object_08891080_2> self)) {
    GT_FRAME(0x10u);
    const s32 count = static_cast<s32>(self->slot_count);
    if (count <= 0) return static_cast<u32>(count);
    s32 index = 0;
    u32 offset = 0u;
    bool more = true;
    while (more) {
        const Ptr<Object_088A1324_array> array = self->entries;
        ++index;
        func_088A3F90(game, array + offset);
        more = index < static_cast<s32>(self->slot_count);
        offset += 0x430u;
    }
    return 0u;
}

// Class_08CC2800_append_to_all_entry_lists(this, x): append_to_four_slot_list(entry i, x) for each 1072-byte entry of the array +0x8 (count +0x14).
GT_FUNCTION(0x088A1384u, Class_08CC2800_append_to_all_entry_lists, Void, (Game &game, Ptr<Object_08891080_2> self, u32 x)) {
    if (static_cast<s32>(self->slot_count) <= 0) return;
    GT_FRAME(0x20u);
    s32 i = 0;
    do {
        (void)append_to_four_slot_list(game, self->entries + 1072u * static_cast<u32>(i), x);
        ++i;
    } while (i < static_cast<s32>(self->slot_count));
}

GT_FUNCTION(0x088A1408u, func_088A1408, Void, (Game &game, Ptr<Object_08891080_2> self, u32 second, Ptr<Object_0889D8A0> first)) {
    self->f28 = first;
    self->f24 = second;
}

GT_FUNCTION(0x088A1414u, func_088A1414, Void, (Game &game, Ptr<Object_08891080_2> self, u32 second, u32 first)) {
    self->f30 = first;
    self->f2C = second;
}

// The byte at +0x20 of the object at +0x50, or 0 without one.
GT_FUNCTION(0x088A1420u, func_088A1420, Word, (Game &game, Ptr<Object_08891080_2> self)) {
    const Ptr<Object_088AF0F8> object = self->observer;
    return object != 0u ? u32(object->f20) : 0u;
}

// func_088852C4 with other constants:
GT_FUNCTION(0x088A1438u, func_088A1438, Void, (Game &game, Ptr<Object_08891080_2> first, u32 second)) {
    (void)first;
    (void)second;
    func_0894D038(game, first->world, second & 0xFFu);
}

GT_FUNCTION(0x088A152Cu, func_088A152C, Void, (Game &game, Ptr<Object_08891080_2> self, u32 second, u32 first)) {
    self->hook_context = first;
    self->hook = second;
}

GT_FUNCTION(0x088A155Cu, Class_08CC2800_get_entry_averages, Word, (Game &game, Ptr<Object_08891080_2> owner, u32 limit, Ptr<Object_088A155C_2> out)) {
    GT_FRAME(0x10u);
    const Ptr<World> target = owner->world;
    if (target == 0u || !(static_cast<s32>(limit) < static_cast<s32>(owner->slot_count))) {
        return 0u;
    }
    return get_entry_averages(game, target, limit, address_of(out->f0), address_of(out->f4), address_of(out->f8), address_of(out->fC), address_of(out->f10), address_of(out->f14));
}

GT_FUNCTION(0x088A15B0u, Class_08CC2800_fill_entry_span_summary, Word, (Game &game, Ptr<Object_08891080_2> self, u32 index, Ptr<Object_088A15B0_2> record)) {
    GT_FRAME(0x10u);
    const Ptr<World> sampler = self->world;
    if (sampler == 0u || !(static_cast<s32>(index) < static_cast<s32>(self->slot_count))) return 0u;
    const float answer = func_08959344(game);
    record->f34 = answer;
    func_0895935C(game);
    return get_entry_span_summary(game, self->world, index, address_of(record->f38), address_of(record->f3C), address_of(record->f40));
}

// Address of the a1-th used entry (index map of 16-bit slots), or 0.
GT_FUNCTION(0x088A164Cu, Class_08CC2800_get_nth_used_entry, Word, (Game &game, Ptr<Object_08891080_2> self, u32 skip)) {
    const s32 count = static_cast<s32>(self->slot_count);
    if (count > 0) {
        Ptr<s16> map = self->slot_map;
        for (s32 i = 0; i != count; ++i, ++map) {
            const s32 slot = *map;
            if (slot == -1) continue;
            if (skip == 0u) {
                return self->entries + static_cast<u32>(slot) * 0x430u;
            }
            --skip;
        }
    }
    return 0u;
}

// Clears two words of the object at +0x54 and goes on in 0894D6C0 with it.
GT_FUNCTION(0x088A16A8u, func_088A16A8, Void, (Game &game, Ptr<Object_08891080_2> self)) {
    const Ptr<World> first = self->world;
    first->recorder = 0u;
    const Ptr<World> second = self->world;
    second->listener = 0u;
    func_0894D6C0(game);
}

GT_FUNCTION(0x088A16C0u, Class_08CC2800_reset_active_entry_car, Void, (Game &game, Ptr<Object_08891080_2> self, u32 index, float step)) {
    // Asks entry `index` of the table whether it is active; if so forwards the time step to its target.
    Ptr<Car> target = 0u;
    {
        GT_FRAME(0x20u);
        const u32 slot = static_cast<u32>(static_cast<s16>(u16(self->slot_map[index])));
        const Ptr<Object_088A16C0_entry> entry = self->entries + ((((slot << 6) + (slot << 2)) - slot) << 4);
        if (call_pointer(game, entry->vtable->f7C, {entry, slot}).v0 == 0u) return;
        target = get_entry_member_2010(game, self->world, index);
    }
    reset_state_at_speed(game, target, step);
}

GT_FUNCTION(0x088A1760u, func_088A1760, Void, (Game &)) {
}

GT_FUNCTION(0x088A1768u, func_088A1768, Void, (Game &)) {
}

GT_FUNCTION(0x088A1770u, func_088A1770, Void, (Game &)) {
}

// Passes the record (1072 bytes) named by entry entry_index of the halfword table to 088A3978.
GT_FUNCTION(0x088A1778u, Class_08CC2800_forward_indexed_record, Word, (Game &game, Ptr<Object_08891080_2> self, u32 entry_index)) {
    const Ptr<s16> table = self->slot_map;
    const Ptr<Object_088A1324_array> records = self->entries;
    const Ptr<s16> at = address_of(table[entry_index]);
    const u32 index = static_cast<u32>(*at);
    return func_088A3978(game, records + index * 1072u);
}

GT_FUNCTION(0x088A17A8u, Class_08CC2800_release_active_entry, Void, (Game &game, Ptr<Object_08891080_2> self, u32 index)) {
    // For an active entry `index` of the table: notifies the listener, then releases the entry.
    Ptr<Object_088A16C0_entry> entry = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<s16> table = self->slot_map;
        const Ptr<Object_088A1324_array> base = self->entries;
        const u32 slot = static_cast<u32>(static_cast<s16>(u16(table[index])));
        entry = base + ((((slot << 6) + (slot << 2)) - slot) << 4);
        if (call_pointer(game, entry->vtable->f7C, {entry, base}).v0 == 0u) return;
        if (is_car_state_flag_set(game, pointer_cast<Object_088A3654>(entry)) == 0u) return;
        func_088AF2F8(game, self->observer, index);
    }
    call_virtual_and_set_flag(game, pointer_cast<Object_088A3654>(entry));
}

GT_FUNCTION(0x088A194Cu, func_088A194C, Word, (Game &game, Ptr<Object_08891080_2> self)) {
    return step_car_physics(game, self->world);
}

GT_FUNCTION(0x088A1954u, get_size_aligned_to_sixteen, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return (func_0894D6C8(game) + 15u) & ~15u;
}

GT_FUNCTION(0x088A1978u, func_088A1978, Word, (Game &)) {
    return 16u;
}

// fill_with_filler_bytes(_, buffer) -> buffer + n: the n = func_088A1978() bytes of buffer = 0xFE.
GT_FUNCTION(0x088A1980u, fill_with_filler_bytes, Word, (Game &game, u32, Ptr<u8> buffer)) {
    GT_FRAME(0x10u);
    const u32 n = func_088A1978(game);
    for (u32 k = 0u; static_cast<s32>(k) < static_cast<s32>(n); ++k) buffer[k] = 0xFEu;
    return buffer + n;
}

// compute_buffer_end(a0, base) -> base + func_088A1978(a0, base).
GT_FUNCTION(0x088A19CCu, compute_buffer_end, Void, (Game &game, u32, u32 base)) {
    GT_FRAME(0x10u);
    (void)(base + func_088A1978(game));
}

// func_088A3DB8 with other constants:
GT_FUNCTION(0x088A19F4u, func_088A19F4, Word, (Game &game, Ptr<Object_08891080_2> self)) {
    const Ptr<Object_088A11F8> object = self->record_map;
    return object == 0u ? 0u : u32(object->table);
}

// Class_08CC2800_pass_rate_to_entry_member(this, g): func_08955490(get_entry_member_2010(the object at +0x54), g).
GT_FUNCTION(0x088A1A0Cu, Class_08CC2800_pass_rate_to_entry_member, Void, (Game &game, Ptr<Object_08891080_2> self, u32 index, float rate)) {
    u32 target;
    {
        GT_FRAME(0x20u);
        target = get_entry_member_2010(game, self->world, index);
    }
    func_08955490(game, target, rate);
}

// Class_08CC2800_activate_car_slot(this, i): with the slot index (half i of the table +0x10) not -1: the 1072-byte record of the array +0x8 gets its virtual +0x7C; when that is
// non-zero this's virtual +0x28(i) runs; then the record's virtual +0xE0 takes get_entry_member_2010(the object +0x54, i) after enable_car_slot / set_live_car_state_one, and
// +0x26C = this +0x48.
GT_FUNCTION(0x088A1AF4u, Class_08CC2800_activate_car_slot, Void, (Game &game, Ptr<Object_08891080_2> self, u32 index)) {
    const auto slot = static_cast<s32>(static_cast<s16>(u16(self->slot_map[index])));
    if (slot == -1) return;
    GT_FRAME(0x10u);
    const Ptr<Object_088A3654> record = self->entries + static_cast<u32>(slot) * 1072u;
    if (call_pointer(game, word(game, record->method_table[0u] + 124u), {record}).v0 != 0u) (void)call_slot(game, self, 40u, {self, index});
    (void)enable_car_slot(game, self->world, index);
    (void)set_live_car_state_one(game, self->world, index);
    const u32 value = get_entry_member_2010(game, self->world, index);
    (void)call_pointer(game, word(game, record->method_table[0u] + 224u), {record, value});
    bits(record->sub_object.f190.matrix.fB8[1u]) = self->f48;
}

// Stores the byte value at +0x20 of the object at +0x50, if there is one.
GT_FUNCTION(0x088A205Cu, func_088A205C, Word, (Game &game, Ptr<Object_08891080_2> self, u32 value)) {
    const Ptr<Object_088AF0F8> object = self->observer;
    if (object != 0u) object->f20 = static_cast<u8>(value & 0xFFu);
    return object;
}

// 0x088A2198 (a0 = object, a1 = count, a2 = owner): 0x08B083E4(a0, a1, a2); this->vtable = 0x08CC27D0; +0x3C = owner; +0x38 =
// count; for each i < count: word(word(this + 0x3C) + 0x7C * i + 4) = this. v0 = the last element, or the vtable if count <= 0.
GT_FUNCTION(0x088A2198u, Class_08CC27D0_construct_2, Word, (Game &game, Ptr<Object_088A1128> self, u32 count, Ptr<Object_088A2198_2> owner)) {
    Ptr<Object_088A2198_2> last = pointer_cast<Object_088A2198_2>(methods_08CC27D0);
    {
        GT_FRAME(0x10u);
        Class_08CD79E0_construct(game, pointer_cast<Object_088A10B4>(self));
        self->method_table = methods_08CC27D0;
        self->owner = owner;
        self->count = count;
        if (static_cast<s32>(count) > 0) {
            for (u32 i = 0u; i != count; ++i) {
                const Ptr<Object_088A2198_2> element = self->owner + i * 0x7Cu;
                element->f4 = self;
                last = element;
            }
        }
    }
    return last;
}

// snapshot_car_state_and_advance(this, _, n) -> n + get_size_aligned_to_sixteen(), after snapshot_car_state(the member +0x54, ...).
GT_FUNCTION(0x088A220Cu, snapshot_car_state_and_advance, Word, (Game &game, Ptr<Object_088A220C> self, u32 key, Ptr<Object_088A220C_2> n)) {
    GT_FRAME(0x10u);
    (void)snapshot_car_state(game, self->world, key, n);
    return n + get_size_aligned_to_sixteen(game);
}

// load_entry_from_buffer(this, key, base) -> base + get_size_aligned_to_sixteen() after load_entry_from_source(this->+0x54).
GT_FUNCTION(0x088A2240u, load_entry_from_buffer, Void, (Game &game, Ptr<Object_088A2240> self, u32 key, u32 base)) {
    GT_FRAME(0x10u);
    load_entry_from_source(game, self->world, key, base);
    (void)(base + get_size_aligned_to_sixteen(game));
}

// free_node_and_linked(self, index): unlinks the free node `index` of the table at self->+0xC (a signed byte link per node); when
// the node it pointed at is a real one, that node is marked -1 and clear_both_blocks_locked hands its 124-byte record (table
// self->+4) back. Then `index` itself is marked and its record handed back — a tail jump to clear_both_blocks_locked.
GT_FUNCTION(0x088A2364u, free_node_and_linked, Word, (Game &game, Ptr<Object_088A11F8> self, u32 index)) {
    GT_FRAME(0x10u);
    Ptr<s8> links = self->links;
    const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(links[index]))));
    if (next != 0xFFFFFFFFu) {
        links[next] = 0xFFFFFFFFu;
        clear_both_blocks_locked(game, self->records + next * 124u);
        links = self->links;
    }
    links[index] = 0xFFFFFFFFu;
    frame.close();
    return clear_both_blocks_locked(game, self->records + index * 124u);
}

GT_FUNCTION(0x088A2544u, set_value_and_clear_pointer, Word, (Game &game, Ptr<Object_088A2544> self, u32 value)) {
    u32 lock = 0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self->f4 + 4u);
        lock = self->f4 + 4u;
        self->fC = value;
        self->f8 = 0u;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// 0x08C76328 (self = base, a1 = from, value = to, a3 = object): a3 = *a3, t0 = word(a3 - 0xC),
// value = value - a1 and a1 = a1 - *self (the subtraction sits in the `j`'s delay slot), then 0x08C75FF8.
// 0x08869CCC (self = holder, a1 = value): store a1 at +0 of the object the word at self+4 points to, then
// 0x0886C12C(object + 0x4238, 0, the stored word); v0 = that object.
// 0x08869CE8: the same with the store and the value at +4 of that object and a1 = 1.
// 0x088A258C (self = table holder, a1 = index, value = value): self = word(self+4) + index * 124 (the
// `sll 7` minus `sll 2`), a1 = value, then 0x088A2544.
GT_FUNCTION(0x088A258Cu, set_record_value, Word, (Game &game, Ptr<Object_088A11F8> self, u32 index, u32 value)) {
    const Ptr<Object_088A0EB4> base = self->records;
    const Ptr<Object_088A2544> entry = base + (index << 7) - (index << 2);
    return set_value_and_clear_pointer(game, entry, value);
}

// 0x088A28C4 (a0 = this, a1, a2): a stack object is built by 0x088A79AC(sp, 0) and fed a2 through 0x088A5820, handed to
// 0x088A2898(this, a1, sp) whose result is kept, and released by 0x088A7548. v0 = the kept result.
GT_FUNCTION(0x088A28C4u, create_car_from_code, Word, (Game &game, Ptr<Object_08891080_2> self, u32 second, Ptr<Object_08838DA8_1> third)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0881AFA0_1, local_0, 0u);
    create_car_parameter(game, &local_0, 0u);
    set_car_code_2(game, address_of(local_0), third);
    const Ptr<Object_088A3710> result = create_car_with_value(game, self, second, address_of(local_0));
    release_info_and_object(game, &local_0);
    return result;
}

// 0x088A2934 (a0 = an object, a1 = the output block): under the lock 0x08B344E0(*(object + 4) + 4) a set object (+8) has the 13 words at
// +0x10 (or at +0x44 when the byte +0x78 is set) copied to the block and v0 = 1; the lock is released (0x08B3457C); 0 otherwise.
GT_FUNCTION(0x088A2934u, copy_active_block_locked, Word, (Game &game, Ptr<Object_088A2934> self, u32 out)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    gt_libc_page_heap_heap_lock(game, self->f4 + 4u);
    if (self->f8 != 0u) {
        const u32 source = self + (self->f78 == 0u ? 0x10u : 0x44u);
        for (u32 offset = 0u; offset < 13u * 4u; offset += 4u) put(game, out + offset, word(game, source + offset));
        result = 1u;
    }
    gt_libc_page_heap_heap_unlock(game, self->f4 + 4u);
    return result;
}

// ---- 0x088A2A1C: the signed byte at this->+0xC + a1 (or a1 when that byte is -1) scales a this->+4 entry
// by 124; v0 = 0x088A2934(this->+4 + value * 124, out). ----
GT_FUNCTION(0x088A2A1Cu, Class_08CC27E8_copy_record_active_block, Word, (Game &game, Ptr<Object_088A11F8> self, u32 index, u32 out)) {
    GT_FRAME(0x10u);
    const u32 raw = static_cast<u32>(self->links[index]);
    const u32 value = (~raw) != 0u ? raw : index;
    const u32 scaled = (value << 7u) - (value << 2u);
    return copy_active_block_locked(game, self->records + scaled, out);
}

// Passes the record (124 bytes) of slot a1, remapped unless -1, to 088A2A64 with source.
GT_FUNCTION(0x088A2AE8u, Class_08CC27E8_set_record_alternate_block, Word, (Game &game, Ptr<Object_088A11F8> self, u32 slot, Ptr<Object_088A2A64_1> source)) {
    const Ptr<s8> map = self->links;
    const Ptr<Object_088A0EB4> records = self->records;
    const u32 mapped = static_cast<u32>(map[slot]);
    u32 index = slot;
    if (~mapped != 0u) index = mapped;
    return set_alternate_block(game, records + index * 124u, source);
}

// 0x088A3070 (a0 = this): destructor: vtable 0x08CC27E8; 0x08B61FC0 frees the buffer at +0xC; the object at +8 is released
// through its vtable slot 4; the array at +4 (count in the word before it, elements of 0x7C bytes) is destroyed last to first
// through each element's vtable slot 0 and its header freed with 0x08B61FC0; vtable 0x08CC2990.
GT_FUNCTION(0x088A3070u, Class_08CC27E8_destroy, Word, (Game &game, Ptr<Object_088A11F8> self)) {
    GT_FRAME(0x10u);
    const Ptr<s8> buffer = self->links;
    self->method_table = pointer_cast<Object_089590A4_table>(methods_08CC27E8);
    if (buffer != 0u) operator_delete_array(game, buffer);
    const Ptr<Object_088A10B4> held = self->table;
    if (held != 0u) call_virtual(game, held, 4u, {held});
    const Ptr<Object_088A0EB4> array = self->records;
    if (array != 0u) {
        const u32 count = word(game, array - 4u);
        const Ptr<Object_088A0EB4> end = array + count * 0x7Cu;
        Ptr<Object_088A0EB4> current = end;
        if (array != end) {
            u32 element = end - 0x7Cu;
            do {
                current = element;
                const Ptr<Object_088A3070_table> table = Ptr<Object_088A0EB4>(element)->f0;
                const u32 target = table->target;
                low_word_before(game, table); call_address(game, target, {element});
                element -= 0x7Cu;
            } while (self->records != current);
        }
        operator_delete_array(game, current - 4u);
    }
    self->method_table = pointer_cast<Object_089590A4_table>(methods_08CC2990);
    return methods_08CC2990;
}

// construct_slot_array_holder with other constants:
GT_FUNCTION(0x088A313Cu, construct_with_slot_count, Void, (Game &game, Ptr<Object_08891080_2> self, u32 count)) {
    self->method_table = pointer_cast<Object_0887B1F4_table_v2>(methods_08CC2800);
    self->f4 = methods_08CC2898;
    self->slot_entries = 0u;
    for (u32 offset = 8u; offset <= 92u; offset += 4u) {
        if (offset == 24u || offset == 64u) continue;
        put(game, self + offset, 0u);
    }
    self->is_initialized = 0u;
    self->has_built = 0u;
    allocate_slot_arrays(game, self, count);
}

// construct_slot_array_holder(this): vtables 0x08CC2800 (+0x0) and 0x08CC2898 (+0x4), the members cleared, then allocate_slot_arrays(this) (tail call).
GT_FUNCTION(0x088A31B4u, construct_slot_array_holder, Void, (Game &game, Ptr<Object_08891080_2> self, u32 count)) {
    self->method_table = pointer_cast<Object_0887B1F4_table_v2>(methods_08CC2800);
    self->f4 = methods_08CC2898;
    self->slot_entries = 0u;
    for (u32 offset = 8u; offset <= 92u; offset += 4u) {
        if (offset == 24u || offset == 64u) continue;
        put(game, self + offset, 0u);
    }
    self->is_initialized = 0u;
    self->has_built = 0u;
    allocate_slot_arrays(game, self, count);
}

// Class_08CC2800_destroy_and_free(self), a destructor: both vtable stores at +0 and +4, release_resources(self), the release of the object at
// +0x5C (first virtual slot, self->+0x58 as the argument) with both pointers cleared, then the +4 and +0 vtable stores
// and a tail jump to operator_delete(self).
GT_FUNCTION(0x088A34BCu, Class_08CC2800_destroy_and_free, Void, (Game &game, Ptr<Object_08891080_2> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_0887B1F4_table_v2>(methods_08CC2800);
    self->f4 = methods_08CC2898;
    release_resources(game, pointer_cast<Object_088A322C>(self));
    const Ptr<Object_088A34BC_member_slot> member_slot = address_of(self->member_slot);
    const u32 member = member_slot->member;
    if (member != 0u) {
        call_virtual(game, member, 0u, {member, member_slot->f0});
        member_slot->member = 0u;
        member_slot->f0 = 0u;
    }
    self->f4 = methods_08CC28E0;
    self->method_table = pointer_cast<Object_0887B1F4_table_v2>(methods_08CC28F8);
    frame.close();
    operator_delete(game, self);
}

// --- 132-byte functions
// 0x08804028: run the static constructors once (guard byte at 0x08CE1400): while the word the cursor at 0x08CDC504 points at
// is non-zero, advance the cursor and call it; then func_08B76A84(0x08C7C430) and the guard byte = 1.
// 0x0885BF5C: scan the entries of the object at a0 + 4: -1 at (*a0)+0x10, then the index of the first entry check_replay_entry_fields accepts.
// 0x088A3544: destructor shape: vtables, a base call, a virtual call (slot 0) on the member at +0x5C with +0x58 when set, the member
// fields cleared, then the final vtables (v0 / v1).
GT_FUNCTION(0x088A3544u, Class_08CC2800_destroy, Word, (Game &game, Ptr<Object_08891080_2> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_0887B1F4_table_v2>(methods_08CC2800);
    self->f4 = methods_08CC2898;
    release_resources(game, pointer_cast<Object_088A322C>(self));
    const u32 member = self->member_slot.member;
    if (member != 0u) {
        call_virtual(game, member, 0u, {member, self->member_slot.f0});
        self->member_slot.f0 = 0u;
        self->member_slot.member = 0u;
    }
    self->method_table = pointer_cast<Object_0887B1F4_table_v2>(methods_08CC28F8);
    self->f4 = methods_08CC28E0;
    return methods_08CC28F8;
}

// 0x088A35C8 (a0 = object): a derived destructor: the vtable word 0x08CC2800 at +0 and 0x08CC2898 at +4 (stored in the
// call's delay slot, before the base destructor runs); 0x088A322C(object); the member at +0x5C released through its own
// vtable slot 0 with +0x58 as the argument (both cleared after), then the class's base vtable words 0x08CC28F8 at +0 and
// 0x08CC28E0 at +4. v0 = 0x08CC28F8, the word the original ends with.
GT_FUNCTION(0x088A35C8u, destroy_derived_slot_holder, Word, (Game &game, Ptr<Object_088A35C8> self)) {
    const Ptr<Object_088A35C8_member_slot> member_slot = address_of(self->member_slot);  // the original takes s1 = a0 + 0x58 and addresses the pair through it
    GT_FRAME(0x10u);
    self->method_table = methods_08CC2800;
    self->secondary_method_table = methods_08CC2898;
    release_resources(game, pointer_cast<Object_088A322C>(self));
    const Ptr<Object_088A35C8_member> member = member_slot->member;
    if (member != 0u) {
        call_pointer(game, *member->callback, {member, member_slot->f0});
        member_slot->f0 = 0u;
        member_slot->member = 0u;
    }
    self->method_table = methods_08CC28F8;
    self->secondary_method_table = methods_08CC28E0;
    return methods_08CC28F8;
}

// func_088A364C() -> 127.
GT_FUNCTION(0x088A364Cu, func_088A364C, Word, (Game &)) {
    return 127u;
}

GT_FUNCTION(0x088A3654u, func_088A3654, Word, (Game &, Ptr<Object_088A3654> self)) {
    return self + 488u;
}

// True when the object at +0x1E4 exists and its flag at +0x439 is set.
GT_FUNCTION(0x088A365Cu, Class_08CC29A8_is_object_first_flag_set, Word, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Object_088AF28C_result> object = self->sub_object.f190.matrix.state.f0;
    const u32 result = object != 0u && object->f439 != 0u ? 1u : 0u;
    return result;
}

// Class_08CC29A8_is_object_first_flag_set with other constants:
GT_FUNCTION(0x088A3680u, Class_08CC29A8_is_object_second_flag_set, Word, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Object_088AF28C_result> object = self->sub_object.f190.matrix.state.f0;
    const u32 result = object != 0u && object->f43A != 0u ? 1u : 0u;
    return result;
}

// func_08B3F7A8 with other constants:
GT_FUNCTION(0x088A36A4u, func_088A36A4, Word, (Game &game, Ptr<Object_088A3654> self)) {
    put8(game, self + 0x2F8u, static_cast<u8>(1u));
    return 1u;
}

GT_FUNCTION(0x088A36B0u, func_088A36B0, Void, (Game &game, Ptr<Object_088A3654> self)) {
    put8(game, self + 760u, 0u);
}

GT_FUNCTION(0x088A36B8u, func_088A36B8, Word, (Game &game, Ptr<Object_088A3654> self)) {
    return u8_at(game, self + 760u);
}

GT_FUNCTION(0x088A3700u, func_088A3700, Void, (Game &game, Ptr<Object_088A3654> self, u32 value)) {
    put8(game, self + 617u, value);
}

GT_FUNCTION(0x088A3708u, func_088A3708, Word, (Game &game, Ptr<Object_088A3654> self)) {
    return u8_at(game, self + 617u);
}

// 0x0885F428: j 0x0885F3FC; lw self, 0x0(self)
// 0x08891560: j 0x088910E4; lw self, 0x0(self)
// 0x088A3710: j 0x088A5E5C; addiu self, self, 0x8
GT_FUNCTION(0x088A3710u, func_088A3710, Void, (Game &game, Ptr<Object_088A3710> self, Ptr<Object_088A3710_1> writer)) {
    write_parameter_slot_entries(game, address_of(self->car_parameters), writer);
}

// call_virtual_and_set_flag(this): the virtual at +0x30 with (this, 0), then sets the byte at +0x59.
GT_FUNCTION(0x088A3718u, call_virtual_and_set_flag, Word, (Game &game, Ptr<Object_088A3654> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = call_pointer(game, word(game, self->method_table[0u] + 0x30u), {self, 0u}).v0;
    }
    self->sub_object.f39 = 1u;
    return result;
}

GT_FUNCTION(0x088A3794u, Class_08CC29A8_forward_to_member, Word, (Game &game, Ptr<Object_088A3654> owner)) {
    const Ptr<Object_088AA698> member = owner + 0x270u;
    {
        GT_FRAME(0x10u);
        {
            const u32 result = func_088AA6C8(game, member);
            return result;
        }
    }
}

// is_car_state_flag_set(this) -> 1 when this->ptr18 exists and the byte at +2 of its ptr8 is set.
GT_FUNCTION(0x088A3844u, is_car_state_flag_set, Word, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Car> owner = self->car;
    return (owner != 0u && owner->state->f2 != 0u) ? 1u : 0u;
}

GT_FUNCTION(0x088A3978u, func_088A3978, Word, (Game &game, Ptr<Object_088A3654> self)) {
    return release_loaded_model(game, self + 792u);
}

GT_FUNCTION(0x088A3980u, func_088A3980, Void, (Game &game, Ptr<Object_088A3654> self, u32 first, u32 second)) {
    func_088A7C6C(game, self + 792u, first, second);
}

// Sets up an object's sub-block at +0x20, runs its virtual +0x30, then dispatches a list of
// handlers at +0x300 (or none) through their vtable +0x8.
GT_FUNCTION(0x088A3988u, Class_08CC29A8_update_effects_and_handlers, Word, (Game &game, Ptr<Object_088A3654> self)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    const Ptr<Object_08899D84> sub = address_of(self->sub_object);
    update_particle_effects(game, sub, std::bit_cast<float>(0x3C888889u));
    sub->is_active = u8_at(game, self + 0x269u);
    if (is_car_state_flag_set(game, self) == 0u) {
        move_body_to_source_pose(game, self + 0x318u, sub);
    }
    const Ptr<Object_088A3988_vtable> vtable = self->method_table[0u];
    call_pointer(game, vtable->method, {self, 0u});
    const Ptr<Object_088AF28C_result> target = self->sub_object.f190.matrix.state.f0;
    if (target != 0u) {
        target->f43E = u8_at(game, self + 0x2F8u);
    }
    if ((result = is_car_state_flag_set(game, self)) != 0u) return result;
    s32 count = static_cast<s32>(bits(self->sub_object.f190.matrix.fC8[38u]));
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_088A3988_handler> handler = bits(self->sub_object.f190.matrix.fC8[index + 34u]);
        if (handler == 0u) continue;
        call_pointer(game, handler->method_table->f8, {handler, self->car, self, sub, self + 0x270u});
        count = static_cast<s32>(bits(self->sub_object.f190.matrix.fC8[38u]));  // a handler may add or remove some
    }
    return 0u;  // the loop's last comparison
}

// Class_08CC29A8_get_speed_kmh(this) -> 3.6 * the length of the vector get_velocity(the object at +0x18) gives, 0.0
// without the object (a speed in km/h).
GT_FUNCTION(0x088A3A8Cu, Class_08CC29A8_get_speed_kmh, Float, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) return 0.0f;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_088A444C, local_0, 0u);
    get_velocity(game, object, &local_0);
    const float x = float_of(local_0.x), y = float_of(local_0.z), z = float_of(local_0.f8);
    const float sum = hot::psp_mul(x, x) + hot::psp_mul(y, y) + hot::psp_mul(z, z);
    return hot::psp_mul(std::sqrt(sum), std::bit_cast<float>(0x40666666u));
}

// Class_08CC29A8_query_car_or_true(this) -> func_08955380(this->ptr18), or 1 without ptr18.
GT_FUNCTION(0x088A3AF0u, Class_08CC29A8_query_car_or_true, Word, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Car> owner = self->car;
    u32 result = 1u;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        result = func_08955380(game, owner);
    }
    return result;
}

// func_0891A558 with other constants:
GT_FUNCTION(0x088A3B84u, func_088A3B84, Void, (Game &game, Ptr<Object_088A3B84> self, float value)) {
    self->f3C = std::bit_cast<u32>(value);
}

// is_action_allowed_2(this) -> is_action_allowed(this->ptr18), or -1 without it.
GT_FUNCTION(0x088A3B8Cu, is_action_allowed_2, Word, (Game &game, Ptr<Object_088A3B8C> detail, u32 kind)) {
    const Ptr<Car> owner = detail->car;
    if (owner != 0u) return is_action_allowed(game, owner, kind);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x088A3D68u, Class_08CC29A8_query_car_or_zero, Word, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Car> member = self->car;
    if (member == 0u) return 0u;
    return func_0893AD74(game, member);
}

GT_FUNCTION(0x088A3DB8u, func_088A3DB8, Word, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Car> object = self->car;
    return object == 0u ? 0u : u32(object->record);
}

// Class_08CC29A8_get_car_float_or_one() -> the float at +0x1358 of func_088A3DB8()'s car, or 1.0 without one.
GT_FUNCTION(0x088A3DD0u, Class_08CC29A8_get_car_float_or_one, Float, (Game &game, Ptr<Object_088A3654> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088A3DB8_result> car = func_088A3DB8(game, self);
    return car != 0u ? float(car->f1358) : 1.0f;
}

// 4 when the word at self+0x18 is set, else 0.
GT_FUNCTION(0x088A3DFCu, func_088A3DFC, Word, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Car> value = self->car;
    return value != 0u ? 4u : 0u;
}

// Class_08CC29A8_has_nonzero_entry_kind(this, i) -> whether that entry's kind (func_08954670) is non-zero; 0 without ptr18.
GT_FUNCTION(0x088A3E0Cu, Class_08CC29A8_has_nonzero_entry_kind, Word, (Game &game, Ptr<Object_088A3654> self, u32 index)) {
    const Ptr<Car> owner = self->car;
    u32 result = 0u;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        const Ptr<Object_08954618> entry = func_0893C780(game, owner, index);
        result = func_08954670(game, entry) != 0u ? 1u : 0u;
    }
    return result;
}

// Class_08CC29A8_is_entry_low_bit_set(this, i) -> bit 0 of the byte at +0x2F of this->ptr18's entry i; 0 without ptr18.
GT_FUNCTION(0x088A3E48u, Class_08CC29A8_is_entry_low_bit_set, Word, (Game &game, Ptr<Object_088A3654> self, u32 index)) {
    const Ptr<Car> owner = self->car;
    u32 result = 0u;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        const Ptr<Object_088A3E48_entry> entry = func_0893C780(game, owner, index);
        result = entry->flags & 1u;
    }
    return result;
}

GT_FUNCTION(0x088A3F90u, func_088A3F90, Void, (Game &game, Ptr<Object_088A3F90> self)) {
    self->f310 = 0u;
}

GT_FUNCTION(0x088A3FC0u, func_088A3FC0, Word, (Game &, Ptr<Object_088A3654> self)) {
    return self + 696u;
}

GT_FUNCTION(0x088A3FC8u, func_088A3FC8, Word, (Game &, Ptr<Object_088A3654> self)) {
    return self + 712u;
}

GT_FUNCTION(0x088A3FD0u, func_088A3FD0, Word, (Game &, Ptr<Object_088A3654> self)) {
    return self + 728u;
}

GT_FUNCTION(0x088A3FD8u, func_088A3FD8, Word, (Game &, Ptr<Object_088A3654> self)) {
    return self + 744u;
}

GT_FUNCTION(0x088A3FE0u, func_088A3FE0, Word, (Game &game, Ptr<Object_088A3654> self)) {
    return CarParameter_race_class_id(game, self + 0x8u);
}

GT_FUNCTION(0x088A3FE8u, func_088A3FE8, Word, (Game &game, Ptr<Object_088A3654> self, u32 race_class_id)) {
    return CarParameter_set_race_class_id(game, address_of(self->car_parameter), race_class_id);
}

} // namespace gt::game
