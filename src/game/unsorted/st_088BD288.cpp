// Structured rewrites of functions from 088BD288 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BD288 {

using namespace gt::game::structured;

namespace {

// Copies `count` bytes (a multiple of 16) in blocks of four words; byte-wise words when either pointer is unaligned.
static void copy_blocks_r479(Runtime &rt, u32 destination, u32 source, u32 count) {
    const u32 end = source + count;
    const bool aligned = ((source | destination) & 3u) == 0u;
    while (source != end) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) block[i] = aligned ? word(rt, source + 4u * i) : unaligned_word(rt, source + 4u * i);
        for (u32 i = 0u; i < 4u; ++i) {
            if (aligned) put(rt, destination + 4u * i, block[i]);
            else put_unaligned(rt, destination + 4u * i, block[i]);
        }
        source += 16u;
        destination += 16u;
    }
}
// add.s with the asm's operand order: a NaN operand comes back quieted, the first one's first.
static float add_single_r479(float a, float b) {
    if (std::isnan(a)) return float_of(bits_of(a) | 0x00400000u);
    if (std::isnan(b)) return float_of(bits_of(b) | 0x00400000u);
    return a + b;
}

} // namespace

} // namespace st_088BD288
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088BD288;

// Speed factor from f12 = a and f13 = b (a <= b leaves f0 untouched): `holder` (+0x12 direction, +0x1C, +0x28), `params`
// (table object, +4 entries, +8/+0xC pair), `geometry` (+0x44/+0x48) and `density_record` (+4/+0x1A8) feed the 0x0894268C
// lookups, 0x089468C0 scaling, 0x088DF13C, 0x088BB4B8 blend, 0x08B49CC8 wrap and the geometry term. `extra` goes to 0x088BB4B8.
GT_FUNCTION(0x088BD288u, compute_braking_distance, Float,
            (Game &game, Ptr<Object_088BD288> holder, Ptr<Object_088BC9A8> params, Ptr<Object_088BB664_1> geometry, Ptr<Object_088BB4B8_1> density_record, u32 extra, float a, float b)) {
    GT_FRAME(0x40u);
    if (a <= b) {
        return 0.0f;
    }
    const s32 index = holder->f12;
    const Ptr<Object_088BD288_table> table = get_slot_by_row_and_column(game, params->car_record, 0u, static_cast<u32>(index));
    const Ptr<CarRecord> object = params->car_record;
    const float scaled = psp_mul(object->weight, 0.5f) / object->vehicle_state.fB8[0u];
    float total = table->f8[index];
    const Ptr<Object_088BD288_owner> owner = get_slot_by_row_and_column(game, object, 0u, static_cast<u32>(index));
    const float factor0 = evaluate_curve_by_bisection(game, address_of(owner->f224), scaled);
    total = psp_mul(total, factor0);
    const Ptr<Object_088BD288_entry> entry = get_slot_by_row_and_column(game, params->car_record, 0u, static_cast<u32>(index));
    total = psp_mul(total, entry->f16C);
    const Ptr<CarRecord> table_owner = params->car_record;
    total = psp_mul(total, table_owner->grip[0u]);
    total = psp_mul(total, table_owner->f1350[0u]);
    const Ptr<Object_088BD288_object2> object2 = get_entry_data(game, params->data_table, params->index);
    float factor = total;
    if (object2->f54 == 0u) {
        const Ptr<Object_088BC31C_scale_object> elements = params->scale_object;
        float sum = 0.0f;
        u32 counted = 0u;
        for (u32 attempt = 0u; attempt < 4u; ++attempt) {
            if (attempt < 2u) {
                sum = sum + elements->f70[attempt].f5C;
                ++counted;
            }
        }
        if (counted != 0u) factor = psp_mul(total, sum) / static_cast<float>(counted);
    }
    const Ptr<CarRecord> spec = params->car_record;  // read again after 0x088DF13C
    const float density = density_record->f4;
    const float over = density_record->f1A8;
    if (!(density <= 0.0f)) {
        const float threshold = spec->target_speed;
        if (!(threshold < float_of(0x425E38E4u)) && spec->limit_value < 0x1F4) {
            factor = psp_mul(factor, density);
        }
    }
    if (0.0f < over) {
        const float rest = 1.0f - over;
        const float push = get_curve_factor(game, static_cast<u32>(index), density_record, extra, a);
        float combined = rest + psp_mul(over, push);
        if (combined < float_of(0x3DCCCCCDu)) combined = float_of(0x3DCCCCCDu);
        factor = psp_mul(factor, combined);
    }
    float geometry_offset = geometry->sqrt_offset;
    const float g1 = geometry->quadratic_coefficient;
    const float g0 = psp_mul(b, g1);
    const float g2 = psp_mul(a, g1);
    const float h0 = psp_mul(b, g0);
    const float h1 = psp_mul(a, g2);
    const float i0 = h0 + 1.0f;
    const float i1 = h1 + 1.0f;
    if (holder->f28 == 1u) geometry_offset = 0.0f;
    const float sum1 = geometry_offset + i0;
    const float sum2 = geometry_offset + i1;
    float speed = psp_mul(factor, float_of(0x411CCCCDu));
    float ceiling = spec->control_gain;
    speed = psp_mul(speed, sum2 + sum1);
    speed = psp_mul(speed, 0.5f);
    speed = speed + speed;
    const float divisor = 1.0f / speed;
    if (ceiling < divisor) ceiling = divisor;
    const float wrap = compute_cosine(game, holder->f1C);
    return psp_mul(psp_mul(ceiling, 1.0f - wrap), psp_mul(a + b, a - b)) + 0.0f;
}

// Returns 0 when word(a0 + 0xC0) < word(a0 + 0x64) (signed); else the integer at a0 + 0xB8 converted to float times the result of
// 0x088CF8B0(a0), truncated toward zero.
GT_FUNCTION(0x088CF978u, compute_amount_above_threshold, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    GT_FRAME(0x20u);
    if (signed_of(self->current_index) < signed_of(self->index_threshold)) {
        return 0u;
    }
    const float scale = static_cast<float>(signed_of(self->scale_value));
    const float value = interpolate_value_by_index(game, self);
    return static_cast<u32>(gt::trunc_word(scale * value));
}

// (holder, source): copies 0x60 bytes, then (after re-reading *holder) 0x20 bytes and two bytes from source to *holder,
// then (after re-reading *holder) 0x90 bytes and four bytes; v0 = source + 0x088D47EC().
GT_FUNCTION(0x088D5588u, unpack_from_buffer, Void, (Game &game, Ptr<Object_088D5588> holder, Ptr<Object_088D5588_1> source)) {
    GT_FRAME(0x10u);
    copy_blocks_r479(game, holder->f0, source, 0x60u);
    Ptr<Object_088D5588_destination> destination = holder->f0;
    copy_blocks_r479(game, destination + 0x60u, source + 0x60u, 0x20u);
    destination->f80 = source->f80;
    destination->f81 = source->f81;
    destination = holder->f0;
    copy_blocks_r479(game, destination + 0x82u, source + 0x82u, 0x90u);
    if ((((source + 0x82u) | (destination + 0x82u)) & 3u) == 0u) {
        put(game, destination + 0x112u, word(game, source + 0x112u));
    } else {
        put_unaligned(game, destination + 0x112u, unaligned_word(game, source + 0x112u));
    }
    func_088D47EC(game);
}

// (object, a1, a2, a3): 0x089624FC(object + 0x6A4, a1, a2, a3); when it answers non-zero: 0x088D5ED0(object + 4, 0, a2, a3),
// stores a2 at +0x6C0 and a3 at +0x6C4, 0x088FE2B4(word(object + 0x14)), 0x08B28C74(object + 0x6CC); v0 = 1 then, else 0.
GT_FUNCTION(0x088D80D4u, set_course_and_signal, Void, (Game &game, Ptr<Object_088D80D4> object, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    const u32 answer = has_first_or_third_word(game, address_of(object->f6A4));
    if (answer != 0u) {
        set_course_code(game, address_of(object->course_code), 0u, second, third, 0u);
        const u32 field_14 = object->f14;
        object->f6C0 = second;
        object->f6C4 = third;
        refresh_value_and_clear_flag(game, field_14);
        signal_waiter_locked(game, address_of(object->f6CC));
    }
}

} // namespace gt::game

