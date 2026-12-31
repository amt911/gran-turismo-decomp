// Functions that share the helpers of this file.
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// a0 = object: stores the two vtables (at +0 and +0x38), destroys the eight temporaries at +0x24C..+0x268 through
// 0x08A5B9EC, then releases the eight holders at +0x22C..+0x248 (each skipped when it is the empty holder
// 0x08D74FD0, and freed through 0x08B8542C only when 0x08B60804 does not take it), and finally runs 0x089E2430.
// v0 = 0x089E2430's result.
u32 destroy_object_with_members(Game &game, u32 self) {
    GT_FRAME(0x20u);
    put(game, self, methods_of_mFrameImageFace);
    put(game, self + 0x38u, methods_08CC84C4);
    for (u32 offset = 0x268u; offset >= 0x24Cu; offset -= 4u) gt_core_holder_destroy(game, self + offset);
    const u32 offsets[8] = {0x248u, 0x244u, 0x240u, 0x23Cu, 0x238u, 0x234u, 0x230u, 0x22Cu};
    for (unsigned i = 0; i < 8u; ++i) {
        const u32 value = word(game, self + offsets[i]);
        const u32 object = value - 0xCu;
        if (object == &g_empty_string_sentinel) continue;
        if (static_cast<s32>(exchange_and_add(game, value - 0x4u, 0xFFFFFFFFu)) > 0) continue;
        String_free_block(game, object);
    }
    return mImageFace_destroy_2(game, self);
}

float own_call_float(Game &game, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats = {}) {
    const float answer = call_address(game, target, arguments, floats).f0;
    return answer;
}

} // namespace

// --- 0x0894AC4C ---
// a0 = an object (a target pointer at +8 and a table pointer at +0xC): advances one frame of a four-wheel model.
// Three loops over the four wheels (0x08955300 and 0x089554A8 answer each wheel's two records) accumulate a weighted
// slip, a per-wheel weight and a drive slip, and the trackers at +0x6A4, +0x6B4 and +0x6C4 of the target are moved.
// v0 = the last call's result (the asm never writes it).
GT_FUNCTION(0x0894AC4Cu, integrate_drive_speed, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x30u);
    const Ptr<CarState> target = self->state;
    const Ptr<CarRecord> table = self->record;
    const float step = own_call_float(game, 0x0895549Cu, {self});

    // Weighted slip over the four wheels.
    float slip = 0.0f;
    for (u32 wheel = 0u; wheel != 4u; ++wheel) {
        const Ptr<Object_0894AC4C_first> first = get_indexed_state_member(game, self, wheel);
        const Ptr<Object_0894AC4C_second> second = get_indexed_member(game, self, wheel);
        const float product = hot::psp_mul(second->f4, first->f88);
        const float sum = slip + product;
        slip = sum - first->f48;
    }
    float tracker = target->f6A4 + slip;
    tracker = tracker + target->f6A0;
    target->f6A4 = tracker;

    // Per-wheel weight of the four wheels.
    float weight = 0.0f;
    for (u32 wheel = 0u; wheel != 4u; ++wheel) {
        const Ptr<Object_0894AC4C_record> record = get_indexed_state_member(game, self, wheel);
        if (record->f53 == 0u) {
            weight = weight + table->vehicle_state.fE8[wheel >> 1];
        }
    }

    const float ratio = 1.0f / (weight + target->effective_weight);
    const float resistance = target->f6B4 +
                             hot::psp_mul(ratio, target->f6A4 + target->slope_force);
    target->f6B4 = resistance;
    float drive = target->speed + hot::psp_mul(step, resistance);
    target->speed = drive;
    if (drive == 0.0f) return;  // v0 stays the last call's result

    // Drive slip over the four wheels.
    float drive_slip = 0.0f;
    for (u32 wheel = 0u; wheel != 4u; ++wheel) {
        const Ptr<Object_0894AC4C_first_v2> first = get_indexed_state_member(game, self, wheel);
        const Ptr<Object_0894AC4C_second_v2> second = get_indexed_member(game, self, wheel);
        const float with_grip = hot::psp_mul(second->f4, first->f8C);
        const float against_grip = hot::psp_mul(second->f0, first->f74);
        const float sum = drive_slip + with_grip;
        drive_slip = sum - against_grip;
    }

    const float scaled = hot::psp_mul(drive_slip, ratio);
    const float current = target->speed;
    float next = current + hot::psp_mul(step, scaled);
    if (0.0f < hot::psp_mul(current, next)) {
        target->f6A4 = drive_slip + target->f6A4;
        target->f6B4 = scaled + target->f6B4;
    } else {
        // The step would reverse the drive: take the loss off the resistance instead and stop the drive.
        target->f6B4 -= hot::psp_mul(current, target->suspension_factor);
        next = 0.0f;
    }
    target->speed = next;
}

GT_FUNCTION(0x089F3F30u, mFrameImageFace_destroy, Word, (Game &game, Ptr<Object_089E1C90> self)) {
    return destroy_object_with_members(game, self);
}

// --- 0x08AF8CAC ---
// a0 = an object (a byte count at +0x12, a float at +0 and a pointer at +4): quantises the count into a band. The
// count is clamped down to the global limit at 0x08CE0A04 when that is not negative, the object's float is scaled by
// 08B5420C's answer, the global float at 0x08CE0A1C and the ratio at 0x08D4726C (a ratio above 0.99 short-circuits
// the band to 1), the band is clamped to [0, 1], and the answer is floor(band * (count - 1)) plus a half-step carried
// through the global at 0x08CE0A18 and clamped to [0, 1]. Answers in $f0; v0 is never written.
GT_FUNCTION(0x08AF8CACu, compute_band_position, Float, (Game &game, Ptr<Object_08AF8CAC> self)) {
    GT_FRAME(0x50u);
    s32 count = static_cast<s32>(self->count);
    const s32 limit = static_cast<s32>(g_band_position_limit);
    if (limit >= 0) {
        // `slt` then `movz`: the local byte unless the limit is below it, so the smaller of the two.
        put(game, frame.at(0x1Cu), static_cast<u32>(count));
        count = static_cast<s32>(word(game, limit < count ? (&g_band_position_limit).address : frame.at(0x1Cu)));
    }
    if (count <= 0) {
        return 0.0f;
    }
    const float scaled = own_call_float(game, 0x08B5420Cu, {self + 4u, g_size_on_screen_scale});
    const float value = hot::psp_mul(hot::psp_mul(scaled, self->scale), g_band_scale_factor);
    float band = 0.0f < value ? value : 0.0f;
    if (!(band < 1.0f)) band = 1.0f;
    const float ratio = g_band_ratio;
    float fraction;
    if (0.99f < ratio) {
        fraction = 1.0f;
    } else {
        // pow(2, global) then pow(band, that), mapped through the ratio
        const float exponent = own_call_float(game, 0x08B67720u, {}, {2.0f, g_band_exponent});
        const float powered = own_call_float(game, 0x08B67720u, {}, {band, exponent});
        fraction = (powered - ratio) / (1.0f - ratio);
    }
    float clamped = 0.0f < fraction ? fraction : 0.0f;
    if (!(clamped < 1.0f)) clamped = 1.0f;
    const float position = hot::psp_mul(1.0f - clamped, static_cast<float>(count - 1));
    const float floored = own_call_float(game, 0x08B663B4u, {}, {position});
    float step = position - floored;
    step = step - 0.5f;
    step = step / g_band_step_divisor;
    step = step + 0.5f;
    float tail = 0.0f < step ? step : 0.0f;
    if (!(tail < 1.0f)) tail = 1.0f;
    return floored + tail;
}

// --- 0x08B05B1C ---
// a0 = an object (elements at +0, count at +0x3C, a table of 0x18-byte entries at +0xC): for each 0x70-byte element
// it reads the element's two coverage spans through 08BBBEC4 (an entry index packed in bits 12..21 of the word at
// +0x6C and a second one in the top ten bits), clamps what is left of the span to the element's limit at +0x68 (or
// to the symmetric limit of the neighbour the low twelve bits name), stores it at +0x60 and hands the remaining span
// to 08B057F0 for the element and, unless the top index is 0x3FF, its +0x18 sub-object. v0 is never written.
GT_FUNCTION(0x08B05B1Cu, solve_constraint_impulses, Void, (Game &game, Ptr<Object_089AFA10_2> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08B00E90_base> base = pointer_cast<Object_08B00E90_base>(self->begin);
    const u32 count = self->constraint_count;
    const u32 end = base + ((count << 7) - (count << 4));  // 0x70 bytes each
    for (Ptr<Object_08B00E90_base> element = base; element != end; ++element) {
        const u32 flags = element->neighbours[0u].f6C;
        const Ptr<Object_08AFEC54_1> table = self->records;
        const u32 index = ((flags >> 12) & ((1u << 10) - 1u));  // `ext`: bits 12..21
        const Ptr<Object_08AFEC54_1> entry = table + ((index << 5) - (index << 3));
        const u32 flags_address = element + 0x6Cu;  // the asm reads the element's fields off this word
        const float first = float_at(game, flags_address - 0xCu);
        float span = first - float_at(game, flags_address - 8u);
        const float low = own_call_float(game, 0x08BBBEC4u, {element + 0x30u, entry});
        const float high = own_call_float(game, 0x08BBBEC4u, {element + 0x3Cu, entry + 0x0Cu});
        span = span - (low + high);
        const bool has_second = (flags & 0xFFC00000u) != 0xFFC00000u;
        if (has_second) {
            const u32 second = flags >> 22;
            const u32 other = table + ((second << 5) - (second << 3));
            const float other_low = own_call_float(game, 0x08BBBEC4u, {element + 0x48u, other});
            const float other_high = own_call_float(game, 0x08BBBEC4u, {element + 0x54u, other + 0x0Cu});
            span = span - (other_low + other_high);
        }
        float value;
        if ((flags & 0xFFFu) == 0xFFFu) {
            const float limit = float_at(game, flags_address - 4u);
            value = span < limit ? limit : span;
        } else {
            const Ptr<Object_08B05B1C_neighbour> neighbour = address_of(base->neighbours[flags & 0xFFFu]);
            const float limit = hot::psp_mul(neighbour->f60, float_at(game, flags_address - 4u));
            value = span < -limit ? -limit : span;
            if (!(value < limit)) value = limit;
        }
        element->neighbours[0u].f60 = value;
        const float remaining = value - first;
        add_scaled_vector_pair(game, entry, pointer_cast<Object_08B057F0_1>(element), remaining);
        if (has_second) {
            const u32 second = flags >> 22;
            add_scaled_vector_pair(game, table + ((second << 5) - (second << 3)), element + 0x18u, remaining);
        }
    }
}

} // namespace gt::game
