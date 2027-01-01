// Functions that share the helpers of this file.
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The FPU's operations where both sides are not a number: the first one, made quiet, is the result, whatever order the host takes them in.
float add_first(float first, float second) { return std::isnan(first) ? first + first : first + second; }
float mul_first(float first, float second) { return std::isnan(first) ? first + first : psp_mul(first, second); }

} // namespace

// Picks a float by the kind byte of the record for self's index: 2 ramps by a value of the object at self+8, 3 is the record's
// +0xC unless a flag is set, 4 hands over to 0x08954F18 with half of `amount`; any other kind gives 0.
GT_FUNCTION(0x08958410u, get_value_by_record_kind, Float, (Game &game, Ptr<Car> self, u32 amount)) {
    GT_FRAME(0x10u);
    const u32 index = self->record->suspension_type;
    const Ptr<Object_08958410_record> record = index * 24u + &g_suspension_record_table;
    const u32 kind = record->kind;
    if (kind == 2u) {
        const Ptr<CarState> object = self->state;
        const float high = record->high_threshold;
        const float current = object->speed;
        if (high <= current) return record->max_value;
        const float low = record->low_threshold;
        if (!(low < current)) return 0.0f;
        return psp_mul(record->max_value, current - low) / (high - low);
    }
    if (kind == 4u) {
        frame.close();
        return func_08954F18(game, self, static_cast<u32>(static_cast<s32>(amount) >> 1));
    }
    if (kind != 3u) return 0.0f;
    const Ptr<Object_08958410_result> result = get_indexed_state_member(game, self, amount);
    const u32 flag = u8_at(game, result->fE9 + table_record_kind_map);
    return flag != 0u ? 0.0f : float(record->max_value);
}

// Has 0x08B2A0EC turn (hue, saturation, value) into three floats and packs them, x 255 and truncated, as bytes with 0xFF on top.
GT_FUNCTION(0x08B2A230u, convert_hsv_to_packed_color, Word, (Game &game, float hue, float saturation, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    convert_hsv_to_rgb_2(game, &local_0, &local_4, &local_8, hue, saturation, value);
    const u32 first = truncated_word(psp_mul(local_0, 255.0f));
    const u32 second = truncated_word(psp_mul(local_4, 255.0f));
    const u32 third = truncated_word(psp_mul(local_8, 255.0f));
    return (first & 0xFFu) | ((second & 0xFFu) << 8) | ((third & 0xFFu) << 16) | 0xFF000000u;
}

// 0x08B4E734(out, matrix) first; then adds the transposed 3x4 matrix times the vector at vector+0x30 to the four floats at out+0x30.
GT_FUNCTION(0x08B4E780u, copy_and_translate_matrix, Void, (Game &game, Ptr<Object_08B4E780> out, Ptr<Object_08B4E780_1> matrix, Ptr<Object_08B4E780_2> vector)) {
    GT_FRAME(0x10u);
    copy_matrix4_vfpu(game, out, matrix);
    const float m0 = matrix->m0, m1 = matrix->m1, m2 = matrix->m2;
    const float m3 = matrix->m3, m4 = matrix->m4, m5 = matrix->m5;
    const float m6 = matrix->m6, m7 = matrix->m7, m8 = matrix->m8;
    const float m9 = matrix->m9, m10 = matrix->m10, m11 = matrix->m11;
    const float c0 = vector->translation_x, c1 = vector->f34, c2 = vector->translation_z;
    const float o0 = out->translation_x, o1 = out->f34;
    const float o2 = out->translation_z, o3 = out->w;
    const float x = add_first(add_first(add_first(mul_first(m0, c0), mul_first(m4, c1)), mul_first(m8, c2)), o0);
    const float y = add_first(add_first(add_first(mul_first(m1, c0), mul_first(c1, m5)), mul_first(c2, m9)), o1);
    const float z = add_first(add_first(add_first(mul_first(m2, c0), mul_first(c1, m6)), mul_first(c2, m10)), o2);
    const float w = add_first(o3, add_first(add_first(mul_first(c0, m3), mul_first(c1, m7)), mul_first(c2, m11)));
    out->translation_x = x;
    out->w = w;
    out->f34 = y;
    out->translation_z = z;
}

} // namespace gt::game
