// Structured rewrites of functions from 088BC31C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BC31C {

using namespace gt::game::structured;

namespace {

// Tail call with the float argument f12 set.
static void float_call_tail_r2010(AllegrexContext &ctx, float value, u32 target, std::initializer_list<u32> arguments) {
    ctx.fpr[12] = value;
    tail_call(ctx, target, arguments);
}

} // namespace

} // namespace st_088BC31C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088BC31C;

// A float from `object` (+0x12 direction, +0x18/+0x20 tilt, +0x20 bound), `record` (+0x2C blend), `holder` (table object and
// +4 inner), `scaling` (+0x1AC) and `term_argument`: blends the 0x0894268C(…, 0 or 2, direction) lookups with the record's
// blend (halved when the inner +0x578 or table +0x13E2 byte is set), tilts it with 0x08B498AC, and with a positive +0x1AC
// blends in 0x088BB4B8(direction, scaling, term_argument, f12 = sqrt).
GT_FUNCTION(0x088BD6BCu, blend_directional_curve_value, Float, (Game &game, Ptr<Object_088BB664> object, Ptr<Object_088BB664_1> record, Ptr<Object_088BC9A8> holder, Ptr<Object_088BB4B8_1> scaling, u32 term_argument)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const Ptr<Object_088BC31C_scale_object> inner = holder->scale_object;
    float weight = record->weight;
    const bool halve = inner != 0u && inner->halve_flag != 0;
    const Ptr<CarRecord> table_object = holder->car_record;
    if (table_object->halve_flag != 0 || halve) weight = psp_mul(weight + 0.5f, 0.5f);
    const u32 direction = static_cast<u32>(object->slot);
    const Ptr<float> mode0 = get_slot_by_row_and_column(game, table_object, 0u, direction);
    const float mode0_head = *mode0;
    const float mode0_element = mode0[direction + 2u];
    const Ptr<float> mode2 = get_slot_by_row_and_column(game, holder->car_record, 2u, direction);
    const float mode2_head = *mode2;
    const float mode2_element = mode2[direction + 2u];
    const float first = psp_mul(mode0_element, mode0_head);
    const float second = psp_mul(mode2_element, mode2_head);
    const float inverse = 1.0f - weight;
    const float blended = psp_mul(weight, first);
    const float other = psp_mul(inverse, second);
    const Ptr<CarRecord> table_after = holder->car_record;
    const float scale = table_after->f1350[0u];
    float result = psp_mul(blended, scale) + psp_mul(other, scale);
    if (halve) result = psp_mul(result, float_of(0x3F666666u));
    const float tilt = object->tilt;
    const float bound = object->bound;
    if (0.0f <= tilt) {
        if (bound < 0.0f) {
            compute_sine_cosine(game, address_of(local_4), &local_0, bound);
            const float low = local_0;
            const float high = local_4;
            result = psp_mul(result, low) + psp_mul(high, float_of(0xC11CCCCDu));
        }
        result = psp_mul(result, tilt);
    } else {
        if (0.0f < bound) {
            compute_sine_cosine(game, address_of(local_0), &local_4, bound);
            const float low = local_4;
            const float high = local_0;
            result = psp_mul(result, low) + psp_mul(high, float_of(0x411CCCCDu));
        }
        result = psp_mul(result, -tilt);
    }
    const float object_scale = scaling->object_scale;
    if (0.0f < object_scale) {
        const float root = sqrt_or_zero(game, result);
        const float term = get_curve_factor(game, direction, scaling, term_argument, root);
        float factor = (1.0f - object_scale) + psp_mul(object_scale, term);
        if (factor < float_of(0x3DCCCCCDu)) factor = float_of(0x3DCCCCCDu);
        result = psp_mul(result, factor);
    }
    return result;
}

// Sets up a probe record at frame + 0x18 from (x, y, z) (f12-f14) and the id words from the caller's stack (sp + 0xC0/+0xC4),
// calls method +8 of `object` (a0) with it; when the probe hits (byte +0x44) writes zeros to the outputs and answers 0, else
// writes height, flag, kind and type to a1, t2, t0, t1, the two slopes to a2 and t3, and answers 1.
GT_FUNCTION(0x088C58F0u, probe_surface_height_and_slopes, Word,
            (Game &game, Ptr<Object_088C5834> object, Ptr<float> height_out, Ptr<float> slope_out, u32 third_out, Ptr<Object_088C58F0_4> kind_out, Ptr<Object_088C58F0_5> type_out, Ptr<Object_088C58F0_6> flag_out, float x, float y, float z, float angle)) {
    Frame frame(game, 0xC0u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{31u, 0x84u}, {30u, 0x80u}, {23u, 0x7Cu}, {22u, 0x78u}, {21u, 0x74u}, {20u, 0x70u},
                       {19u, 0x6Cu}, {18u, 0x68u}, {17u, 0x64u}, {16u, 0x60u}});
    const u32 id_low = word(game, frame.at(0xC0u));  // the caller's stack words
    const u32 id_high = word(game, frame.at(0xC4u));
    const u32 record = frame.at(0x18u);
    const u32 pair = frame.at(0x10u);
    put(game, frame.at(0x50u), third_out);
    reset_surface_query_record(game, record);
    put(game, frame.at(0x48u), id_low);
    put(game, frame.at(0x4Cu), id_high);
    put_float(game, frame.at(0x20u), -y);
    put(game, pair, id_low);
    put(game, frame.at(0x14u), id_high);
    put_float(game, frame.at(0x18u), x);
    put_float(game, frame.at(0x1Cu), z);
    call_virtual(game, object, 8u, {object, record});
    const u32 probe_low = word(game, frame.at(0x48u));
    const u32 probe_high = word(game, frame.at(0x4Cu));
    const u32 hit_flag = u8_at(game, frame.at(0x44u));
    put(game, word(game, frame.at(0x50u)), 0u);
    put(game, pair, probe_low);
    put(game, frame.at(0x14u), probe_high);
    *slope_out = 0.0f;
    if (hit_flag != 0u) {
        *height_out = 0.0f;
        flag_out->f0 = 0u;
        kind_out->f0 = 0u;
        type_out->f0 = 0u;
        return 0u;
    }
    const u32 low_bit = u8_at(game, frame.at(0x47u)) & 1u;
    const float centre = float_at(game, frame.at(0x24u));
    *height_out = centre;
    constexpr float kHalf = 0.5f;
    flag_out->f0 = low_bit;
    const u32 kind = get_effective_kind(game, record);
    const u32 type_byte = u8_at(game, frame.at(0x46u));
    kind_out->f0 = kind;
    type_out->f0 = type_byte;
    const float sine = compute_cosine(game, angle);
    const float cosine = compute_sine(game, angle);
    const float sin_half = psp_mul(sine, kHalf);
    const float cos_half = psp_mul(cosine, kHalf);
    const float corner1 = query_surface_height(game, object, pair, frame.at(0u), x - sin_half, y + cos_half, z);
    const float corner2 = query_surface_height(game, object, pair, frame.at(4u), x + sin_half, y - cos_half, z);
    const float corner3 = query_surface_height(game, object, pair, frame.at(8u), x - cos_half, y - sin_half, z);
    const float corner4 = query_surface_height(game, object, pair, frame.at(0xCu), x + cos_half, y + sin_half, z);
    const u32 flag1 = word(game, frame.at(0u));
    const u32 flag2 = word(game, frame.at(4u));
    const u32 flag3 = word(game, frame.at(8u));
    const u32 flag4 = word(game, frame.at(0xCu));
    if (flag1 != 0u && flag2 != 0u) {
        return 0u;
    }
    if (flag3 != 0u && flag4 != 0u) {
        return 0u;
    }
    float first;
    if (flag1 != 0u) first = compute_arctangent2(game, centre - corner2, kHalf);
    else if (flag2 != 0u) first = compute_arctangent2(game, corner1 - centre, kHalf);
    else first = compute_arctangent2(game, corner1 - corner2, 1.0f);
    *slope_out = first;
    float second;
    if (word(game, frame.at(8u)) != 0u) second = compute_arctangent2(game, centre - corner4, kHalf);
    else if (word(game, frame.at(0xCu)) != 0u) second = compute_arctangent2(game, corner3 - centre, kHalf);
    else second = compute_arctangent2(game, corner3 - corner4, 1.0f);
    put_float(game, word(game, frame.at(0x50u)), second);
    return 1u;
}

} // namespace gt::game

