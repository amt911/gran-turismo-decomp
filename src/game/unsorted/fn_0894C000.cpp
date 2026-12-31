// Functions from 0894C000 on, in address order.
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

// compute_combined_curve_multiplier of the low halves of `x_word` and `y_word` as signed numbers, at most the float at +0xFC plus 1
GT_FUNCTION(0x0894C240u, get_capped_curve_multiplier, Float, (Game &game, Ptr<Object_0894BFA0> self, u32 x_word, u32 y_word, Ptr<float> output)) {
    const auto x = static_cast<u32>(static_cast<s32>(static_cast<s16>(x_word)));
    const auto y = static_cast<u32>(static_cast<s32>(static_cast<s16>(y_word)));
    float value;
    {
        GT_FRAME(0x10u);
        value = compute_combined_curve_multiplier(game, self, x, y, output);
    }
    const float limit = self->multiplier_limit + 1.0f;
    if (limit < value) value = limit;
    return value;
}

// 0x0894C460 (a0 = output record, a1 = input record, a2 = a count, a3 = passed on to 0x0894C294). The input's byte at +0xBF is the
// number of points n. The output gets: the halves at +0xCE / +0xCC (10x and 100x of input bytes/halves), the n floats at +0xC (input
// bytes at +0xC0 times 100 * 0.0262), the n floats at +0x6C (a curve from 0x08960BE8 or a ramp, times the +0xD8 halves and 9.8),
// then 0x08946734 / 0x0894C294 run, the +0x6C floats are scaled by the ratio of 0x0894C240 and 0x0894C178 and the +0xDC / +0xE0 floats
// come from the count. The input's half at +0xD8 + 2(n - 1) is filled from +0xD4 + 2n when it is 0.
GT_FUNCTION(0x0894C460u, build_engine_curve, Void, (Game &game, Ptr<Object_0894BFA0> out, Ptr<Object_0893C2C0> in, s32 count, u32 option)) {
    u32 answer = 0u;
    GT_FRAME(0x70u);
    const u32 scratch = frame.at(0u);
    put(game, frame.at(0x10u), option);
    s32 wide = in->wide;
    if (wide == 0) wide = static_cast<s32>(in->wide_default);
    out->fCE = static_cast<u16>(wide * 10);
    u32 tens = in->rpm_hundreds;
    if (tens == 0u) tens = u8_at(game, in + 0xBFu + in->offset);
    out->limit = static_cast<u16>(tens * 100u);
    {
        const s32 floor_value = static_cast<s32>(in->floor_value * 100u + 0xC8u);
        if (static_cast<s32>(out->limit) < floor_value) out->limit = static_cast<u16>(floor_value);
    }
    const s32 points = static_cast<s32>(in->offset);
    const Ptr<s16> last_half = address_of(in->fD8[points - 1]);
    if (*last_half == 0) *last_half = static_cast<u16>(in->fD4[points]);
    for (s32 i = 0; i < points; ++i)
        out->angles[i] = hot::psp_mul(static_cast<float>((static_cast<s32>(in->curve_values[i] * 100u))), float_of(0x3DD67750u));
    const s32 mode = static_cast<s8>(in->engine_mode);
    float scale_a;  // f21
    float scale_b;  // f22
    if (mode != 0) {
        const float k = static_cast<float>(mode) / float_of(0x42C80000u);
        const float first = static_cast<float>((static_cast<s32>(g_engine_curve_first_percent))) / float_of(0xC2C80000u);
        const float second = static_cast<float>((static_cast<s32>(g_engine_curve_second_percent))) / float_of(0x42C80000u);
        scale_a = hot::psp_mul(k, first) + float_of(0x3F800000u);
        scale_b = hot::psp_mul(k, second) + float_of(0x3F800000u);
    } else {
        scale_a = float_of(0x3F800000u);
        if (in->scale_a != 0u) scale_a = hot::psp_mul(static_cast<float>((static_cast<s32>(in->scale_a))), float_of(0x3C23D70Au));
        scale_b = float_of(0x3F800000u);
        if (in->scale_b != 0u) scale_b = hot::psp_mul(static_cast<float>((static_cast<s32>(in->scale_b))), float_of(0x3A83126Fu));
    }
    float last_point = float_at(game, out + 8u + 4u * static_cast<u32>(points));  // f23
    float factor = float_of(0x3C23D70Au);                                          // f24
    const float first_point = out->angles[0u];                          // f20
    if (in->f108 != 0u) {
        const float scaled = hot::psp_mul(static_cast<float>((static_cast<s32>(in->f108))), float_of(0x3A83126Fu));
        factor = hot::psp_mul(scaled, factor);
    }
    const u32 percent = in->engine_percent;
    if (percent != 0u && percent != 0x64u) factor = hot::psp_mul(factor, static_cast<float>((static_cast<s32>(percent))) / float_of(0x42C80000u));
    const u32 kind = in->engine_kind;
    const float floor_factor = hot::psp_mul(factor, static_cast<float>((static_cast<s32>(g_floor_factor_percent))) / float_of(0x42C80000u));  // f26
    set_one_pole_filter(game, scratch, kind < 3u ? kind : 0u, g_08CDE094);
    if (points > 0) {
        last_point = last_point - first_point;
        scale_b = scale_b - scale_a;
        for (s32 i = 0; i < points; ++i) {
            float value;
            const float point = out->angles[i];
            if (mode != 0) {
                const float curve = evaluate_mirrored_curve(game, scratch, 0u, (point - first_point) / last_point);
                value = hot::psp_mul(factor, scale_a + hot::psp_mul(curve, scale_b));
                if (value < floor_factor) value = floor_factor;
            } else {
                value = hot::psp_mul(factor, scale_a + hot::psp_mul(scale_b, point - first_point) / last_point);
            }
            s32 half = in->fD8[i];
            if (half < -1) half += 0x10000;
            out->f6C[i] = hot::psp_mul(value, hot::psp_mul(static_cast<float>(half), float_of(0x411CCCCDu)));
        }
    }
    check_three_conditions_and_clear(game, address_of(out->f0), in->offset, address_of(out->angles[0u]), address_of(out->f6C[0u]));
    {
        float rate = hot::psp_mul(static_cast<float>((static_cast<s32>(in->rate))), float_of(0x3DCCCCCDu));
        rate = hot::psp_mul(rate, float_of(0x411CCCCDu));
        const float divisor = float_at(game, out + 8u + 4u * in->offset);
        const bool direct = g_direct_curve_flag != 0u;
        out->rate = direct ? hot::psp_mul(rate, float_of(0x3F666666u)) : rate / divisor;
    }
    unpack_curve_settings(game, in, out);
    if (out->f0.key_count > 0) {
        s32 done = 0;
        do {
            const s32 entry = static_cast<s16>(in->curve_values[done] * 100u);
            float ratio = get_capped_curve_multiplier(game, out, static_cast<u32>(entry), static_cast<u32>(entry), scratch);
            const float divisor = compute_combined_curve_multiplier(game, out, static_cast<u32>(entry), static_cast<u32>(entry), scratch);
            ratio = ratio / divisor;
            ++done;
            answer = done < out->f0.key_count ? 1u : 0u;
            out->f6C[done - 1] = hot::psp_mul(ratio, out->f6C[done - 1]);
        } while (answer != 0u);
    }
    out->soft_limit_enabled = 0u;
    out->soft_limit = 0.0f;
    if (count > 0) {
        out->soft_limit_enabled = 1u;
        const u32 level = g_engine_curve_level;
        float swing = hot::psp_mul(static_cast<float>(count), float_of(0x411CCCCDu));
        swing = hot::psp_mul(swing, float_of(0x44330CCDu));
        swing = hot::psp_mul(swing, float_of(0x40C90FDBu));
        const float level_scaled = hot::psp_mul(static_cast<float>((static_cast<s32>(level))), float_of(0x3C23D70Au));
        swing = swing / float_of(0x42700000u);
        out->soft_limit_ratio = level_scaled;
        const float denominator = hot::psp_mul(level_scaled, float_of(0xBF000000u)) + float_of(0x3F800000u);
        out->soft_limit = swing / denominator;
    }
}

// build_power_torque_summary(obj, out, a2): fills the record out. n = the signed halfword obj[0]; for the entries i < n: v = trunc(obj[4 * i + 0xC] * 60.0f / 6.28318548f) (0x42700000, 0x40C90FDB) rounded to the hundreds, ((v + 50) / 100) * 100 (the PSP's multiply-high division); it is stored as the next halfword out[0x10 + 2 * m] when m is 0 or the previous stored halfword is below it (m = the number stored so far); out[0xE] = m.
// last = the signed halfword out[0xE + 2 * m ... ] (the last stored, out[0xE] itself when none), top = max(obj[0xCC] (halfword), last), s0 = the signed halfword out[0x10], out[0xC] = obj[0xCC]. When top < s0: out[0] = out[4] = 0.0f and out[8] = out[0xA] = 0. Otherwise for s = s0, s0 + 100, .. while s <= top: scaled_speed = (float)s * 0x3DD67750, g = evaluate_curve_at_input(obj, a2; f12 = scaled_speed), h = apply_soft_limit_curve(obj; f12 = g, f13 = scaled_speed) / 9.8f (0x411CCCCD), w = ((float)s * h) / 0x44330CCD;
// when s equals the next stored halfword (out + 0x10 + 2 * j) out[0x40 + 4 * j] = w and out[0xA0 + 4 * j] = h (j counts the matches); when out[0xC] (unsigned) is not below s: the best h is kept (h > best: out[4] = h, out[0xA] = s) and the best w (w > best: out[0] = w, out[8] = s).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (n > 0) {`; `if (kept <= 0u || signed_of(sext16(half_u(rt, out + 0xEu + 2u * kept))) < signed_of(rounded)) {`; `if (top < start) {`; `if (static_cast<s32>(half_u(rt, out + 0xCu)) < start) continue;`
GT_FUNCTION(0x0894CA04u, build_power_torque_summary, Void, (Game &game, Ptr<Object_0894BFA0> obj, Ptr<Object_08948D04_1> out, u32 arg)) {
    GT_FRAME(0x50u);
    const s32 n = signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16(obj->f0.key_count)))));
    u32 kept = 0u;
    if (n > 0) {
        const float sixty = std::bit_cast<float>(0x42700000u), two_pi = std::bit_cast<float>(0x40C90FDBu);
        for (s32 i = 0; i < n; ++i) {
            const float angle = hot::psp_mul(obj->angles[i], sixty) / two_pi;
            const u32 truncated = truncated_word(angle);
            const u32 biased = truncated + 0x32u;
            const s64 product = static_cast<s64>(signed_of(biased)) * static_cast<s64>(0x51EB851F);
            const s32 high = static_cast<s32>(product >> 32) >> 5;
            const s32 quotient = high - (signed_of(biased) >> 31);
            const u32 rounded = static_cast<u32>(quotient) * 100u;
            if (kept <= 0u || signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(out->kept_values[kept])))) < signed_of(rounded)) {
                out->kept_values[kept + 1u] = rounded;
                ++kept;
            }
        }
    }
    out->kept_values[0u] = kept;
    const u32 last = static_cast<u32>(static_cast<s32>(static_cast<s16>((out->kept_values[(kept - 1u) + 1u]))));
    const u32 limit = obj->limit;
    s32 start = signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(out->kept_values[1u]))));
    const s32 top = std::max(signed_of(limit), signed_of(last));
    out->limit = limit;
    if (top < start) {
        out->f4 = 0.0f;
        out->base_time = 0.0f;
        out->first_half = 0u;
        out->second_half = 0u;
        return;
    }
    float best_h = 0.0f, best_w = 0.0f;
    u32 best_h_at = 0u;
    u32 best_w_at = 0u;
    u32 write = out;
    Ptr<u16> match = address_of(out->kept_values[1u]);
    const float scale = std::bit_cast<float>(0x3DD67750u), gravity = std::bit_cast<float>(0x411CCCCDu), divisor = std::bit_cast<float>(0x44330CCDu);
    for (; !(top < start); start += 100) {
        const float speed = static_cast<float>(start);
        const float scaled_speed = hot::psp_mul(speed, scale);
        const float g = evaluate_curve_at_input(game, address_of(obj->f0), scaled_speed);
        const float h = apply_soft_limit_curve(game, obj, g, scaled_speed) / gravity;
        const float w = hot::psp_mul(speed, h) / divisor;
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(*match)))) == start) {
            put_float(game, write + 0x40u, w);
            ++match;
            put_float(game, write + 0xA0u, h);
            write += 4u;
        }
        if (static_cast<s32>(out->limit) < start) continue;  // slt: a signed compare of the zero-extended halfword
        if (best_h < h) {
            best_h = h;
            best_h_at = static_cast<u32>(start);
        }
        if (best_w < w) {
            best_w = w;
            best_w_at = static_cast<u32>(start);
        }
    }
    out->second_half = best_h_at;
    out->base_time = best_w;
    out->first_half = best_w_at;
    out->f4 = best_h;
}

// Sets the word at 0x08CF2F08 to 1.
GT_FUNCTION(0x0894CC9Cu, func_0894CC9C, Word, (Game &game)) {
    g_08CF2F08 = 1u;
    return 0x08CF0000u;
}

GT_FUNCTION(0x0894CCACu, func_0894CCAC, Void, (Game &game)) {
    g_08CF2F08 = 0u;
}

GT_FUNCTION(0x0894CCB8u, func_0894CCB8, Word, (Game &game)) {
    return g_08CF2F08;
}

// Class_08CC6818_construct(this): vtable 0x08CC6818, members cleared, clear_world_record_members(this + 0x64), func_08946698(this + 0xE0), byte
// +0xC = 1, +0xDC = +0x8 = +0x20 = 0.
GT_FUNCTION(0x0894CCC4u, Class_08CC6818_construct, Void, (Game &game, Ptr<World> self)) {
    self->method_table = methods_08CC6818;
    for (const u32 offset : {4u, 16u, 20u, 24u, 28u}) put(game, self + offset, 0u);
    {
        GT_FRAME(0x10u);
        (void)clear_world_record_members(game, address_of(self->wheel_record));
        (void)func_08946698(game, address_of(self->parameters_and_tables.is_loaded));
    }
    self->fC = 1u;
    self->mode = 0u;
    self->car_slot_count = 0u;
    self->remaining_count = 0u;
}

// Class_08CC6818_destroy_and_free(this): this[0] = 0x08CC6818 (also when this[1] is null); a set this[1] calls destroy_element_array_2(this); then operator delete(this) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[1] set (the routes see only null: the call destroy_element_array_2(this) is checked against the asm only; the store of this[0] sits in the delay slot of the beqz so it happens either way).
GT_FUNCTION(0x0894CEB8u, Class_08CC6818_destroy_and_free, Void, (Game &game, Ptr<World> self)) {
    const Ptr<Object_08BDFFB0> member = self->elements;
    self->method_table = methods_08CC6818;
    if (member != 0u) {
        GT_FRAME(0x10u);
        destroy_element_array_2(game, pointer_cast<Object_0894CE2C>(self));
    }
    operator_delete(game, self);
}

// func_0894CF40(this, i) -> &this->array4[i] (stride 0x2100); func_088C50C4: stride 0x40.
GT_FUNCTION(0x0894CF40u, func_0894CF40, Word, (Game &game, Ptr<World> self, u32 index)) {
    return self->elements + index * 0x2100u;
}

GT_FUNCTION(0x0894CF58u, get_entry_member_0c, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 12u;
}

GT_FUNCTION(0x0894CF78u, get_entry_member_14ac, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x14ACu;
}

GT_FUNCTION(0x0894CF98u, get_entry_member_14e0, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x14E0u;
}

// get_entry_member_14e0_2(this, i) -> &this->array4[i] + 0x14E0.
GT_FUNCTION(0x0894CFB8u, get_entry_member_14e0_2, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x14E0u;
}

// get_entry_member_1f50 / get_entry_member_14e0(...) -> func_0894CF40(...) + 0x1F50 / + 0x14E0.
GT_FUNCTION(0x0894CFD8u, get_entry_member_1f50, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x1F50u;
}

// get_entry_member_2010(this, i) -> &this->array4[i] + 0x2010 (func_0894CF40 + 0x2010).
GT_FUNCTION(0x0894CFF8u, get_entry_member_2010, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x2010u;
}

// get_entry_member_2000(this, i) -> &this->array4[i] + 0x2000.
GT_FUNCTION(0x0894D018u, get_entry_member_2000, Word, (Game &game, Ptr<World> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0894CF40(game, self, index) + 0x2000u;
}

GT_FUNCTION(0x0894D038u, func_0894D038, Void, (Game &game, Ptr<World> self, u32 value)) {
    self->fC = value;
}

// Readers: func_0894D040 (the byte at +0xC), func_0892B968 (the object at +0x260, plus 0x90),
// func_08AF2B64 (the float at +0x50 of *this), func_08ACF14C (the constant 0x3FE1E1E2, 1.7647...).
GT_FUNCTION(0x0894D040u, func_0894D040, Word, (Game &game, Ptr<World> group)) {
    return group->fC;
}

GT_FUNCTION(0x0894D048u, func_0894D048, Word, (Game &game, Ptr<World> self)) {
    return self->mode;
}

// get_mode_code(this) -> 1 for mode 2, 2 for mode 3, 0 otherwise (the mode at +0xDC).
GT_FUNCTION(0x0894D050u, get_mode_code, Word, (Game &game, Ptr<World> world)) {
    const u32 mode = world->mode;
    return mode == 2u ? 1u : mode == 3u ? 2u : 0u;
}

GT_FUNCTION(0x0894D074u, func_0894D074, Word, (Game &game, Ptr<World> world)) {
    return world->mode == 1u ? 1u : 0u;
}

// func_08915D8C with other constants:
GT_FUNCTION(0x0894D084u, func_0894D084, Word, (Game &game, Ptr<Object_0894D084> self)) {
    return self->fDC == 3u ? 1u : 0u;
}

// enable_car_slot(world, i) -> whether i is a valid car slot: then its +0x8 = 0 and +0x4 = 1.
GT_FUNCTION(0x0894D1ECu, enable_car_slot, Void, (Game &game, Ptr<World> world, u32 i)) {
    if (!(static_cast<s32>(i) < static_cast<s32>(world->car_slot_count))) return;
    GT_FRAME(0x10u);
    Ptr<Object_08BDFFB0>(func_0894CF40(game, world, i))->present = 0u;
    Ptr<Object_08BDFFB0>(func_0894CF40(game, world, i))->f4 = 1u;
}

// set_live_car_state_one(world, i) -> whether car i exists and is live (func_0894CF40's +0x4): then it is marked
// (+0x8 = 0) and func_08958D48 / set_entry_state_one(world, i) run.
GT_FUNCTION(0x0894D24Cu, set_live_car_state_one, Void, (Game &game, Ptr<World> world, u32 i)) {
    if (!(static_cast<s32>(i) < static_cast<s32>(world->car_slot_count))) return;
    GT_FRAME(0x10u);
    const Ptr<Object_08BDFFB0> slot = func_0894CF40(game, world, i);
    if (slot->f4 == 0u) return;
    slot->present = 0u;
    (void)func_08958D48(game, world, i);
    (void)set_entry_state_one(game, world, i);
}

// mark_car_slot(world, i) -> whether car i exists and is live (func_0894CF40's +0x4); then marks it (+0x8 = 1).
GT_FUNCTION(0x0894D5A0u, mark_car_slot, Void, (Game &game, Ptr<World> world, u32 index)) {
    const auto i = static_cast<s32>(index);
    if (!(i < static_cast<s32>(world->car_slot_count))) return;
    GT_FRAME(0x10u);
    const Ptr<Object_08BDFFB0> slot = func_0894CF40(game, world, index);
    if (slot->f4 == 0u) return;
    slot->present = 1u;
}

// 0x0894D5F0: with index not below a0's word at +8 the function returns 0; otherwise 0x0894CF40(a0, index) picks an entry
// and the function returns 1 after clearing the entry's word at +8 — or 0 without clearing it when that entry's word
// at +4 is 0.
GT_FUNCTION(0x0894D5F0u, unmark_car_slot, Void, (Game &game, Ptr<World> object, u32 index)) {
    GT_FRAME(0x10u);
    if (!(static_cast<s32>(index) < static_cast<s32>(object->car_slot_count))) {
        return;
    }
    const Ptr<Object_08BDFFB0> entry = func_0894CF40(game, object, index);
    if (entry->f4 == 0u) {
        return;
    }
    entry->present = 0u;
}

GT_FUNCTION(0x0894D6C0u, func_0894D6C0, Void, (Game &game)) {
    func_089596A8(game);
}

// Constants and plain readers: func_0894D6C8 (2448), func_088F8A9C (8), func_088FE2A4 (the byte at
// +0x8), hModuleVariable_the_class (the word at kGlobalF428), race_parameter::delay_start_second(this, i) (the signed byte at +0x58 + i
// of *this), func_08ACCC60 (whether the int at +0x32C is positive).
GT_FUNCTION(0x0894D6C8u, func_0894D6C8, Word, (Game &)) {
    return 2448u;
}

// snapshot_car_state(a0, a1, dest = a2): four turns i = 0..3: s = func_0894CF40(a0, a1) + 0x1E70 + 0x38 * i, d = get_entry_member_14e0(a0, a1) + 0x7C0 + 0x30 * i; the three words at s go to d, the 0x20 bytes at s + 0xC to d + 0xC (two turns of four words) and the word at s + 0x2C to d + 0x2C.
// Then 0x990 bytes from get_entry_member_14e0(a0, a1) go to dest in 16-byte turns (four loads, then four stores; swl/swr stores, i.e. byte-exact unaligned ones, when source or dest is not word aligned). v0 = the first word of the last 16-byte block read.
// Branches the routes do not take (checked against the asm by hand): the unaligned arm of the final copy (swl/swr stores).
GT_FUNCTION(0x0894DB6Cu, snapshot_car_state, Void, (Game &game, Ptr<World> owner, u32 key, Ptr<Object_088A220C_2> dest)) {
    GT_FRAME(0x30u);
    u32 step_a = 0x7C0u;
    u32 step_b = 0x1E70u;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0894DB6C_source> source = func_0894CF40(game, owner, key) + step_b;
        const Ptr<Object_0894DB6C_target> target = get_entry_member_14e0(game, owner, key) + step_a;
        target->f0 = source->f0;
        target->f4 = source->f4;
        target->f8 = source->f8;
        for (u32 offset = 0xCu; offset < 0x2Cu; offset += 0x10u) {
            const u32 w0 = word(game, source + offset);
            const u32 w1 = word(game, source + offset + 4u);
            const u32 w2 = word(game, source + offset + 8u);
            const u32 w3 = word(game, source + offset + 0xCu);
            put(game, target + offset, w0);
            put(game, target + offset + 4u, w1);
            put(game, target + offset + 8u, w2);
            put(game, target + offset + 0xCu, w3);
        }
        target->f2C = source->f2C;
        step_b += 0x38u;
        step_a += 0x30u;
    }
    const u32 source = get_entry_member_14e0(game, owner, key);
    const bool unaligned = ((source | dest) & 3u) != 0u;
    for (u32 offset = 0u; offset < 0x990u; offset += 0x10u) {
        const u32 w0 = word(game, source + offset);
        const u32 w1 = word(game, source + offset + 4u);
        const u32 w2 = word(game, source + offset + 8u);
        const u32 w3 = word(game, source + offset + 0xCu);
        const u32 words[4] = {w0, w1, w2, w3};
        for (unsigned k = 0u; k < 4u; ++k) {
            if (unaligned) {
                for (unsigned b = 0u; b < 4u; ++b) put8(game, dest + offset + 4u * k + b, static_cast<u8>(words[k] >> (8u * b)));
            } else {
                put(game, dest + offset + 4u * k, words[k]);
            }
        }
    }
}

// step_car_physics(world): one physics step for the world's cars (count world+8; func_0894CF40(world, i)->8 says the
// slot is live, get_entry_member_2010(world, i) gives the car; constants = car+8). Per car: clear_feedback_level_if_allowed, the controller
// world+0x10 fills a stack input record that drives the car, then the drive chain and aids run, the recorder or
// integration updates positions, and the outputs are sent. Returns 0 after the last car, else update_slipstream_weights's result.
GT_FUNCTION(0x0894DD9Cu, step_car_physics, Word, (Game &game, Ptr<World> world)) {
    GT_FRAME(0x70u);
    const auto count = [&] { return static_cast<s32>(world->car_slot_count); };
    const auto live = [&](u32 index) {
        return Ptr<Object_08BDFFB0>(func_0894CF40(game, world, index))->present != 0u;
    };
    const auto car_of = [&](u32 index) { return get_entry_member_2010(game, world, index); };
    const auto vcall = [&](u32 object, u32 slot, std::initializer_list<u32> arguments) {
        return call_virtual(game, object, slot, arguments);
    };
    GT_LOCAL(Object_08948AE4, input, 0x20u);
    s32 total = count();
    for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
        if (!live(index)) continue;
        const Ptr<Car> car = car_of(index);
        const Ptr<CarState> constants = car->state;
        clear_feedback_level_if_allowed(game, car);
        constants->engine_stopped = 0u;
        const Ptr<Object_08898FF8> active = world->manager;
        if (active != 0u && vcall(active, 0x1Cu, {active, index}).v0 != 0u) {
            constants->engine_stopped = 1u;
        }
        update_feedback_scale(game, car, constants->speed);
        clear_flags_and_counters(game, &input);
        for (u32 offset = 4u; offset < 0x20u; offset += 4u) put(game, frame.at(offset), 0u);
        put_float(game, frame.at(0x18u), 1.0f);
        const Ptr<Object_0894CFD8_result> drive = car->telemetry;
        drive->f8 = 1.0f;
        constants->override_flag = 0u;
        const Ptr<Object_08898FF8> controller = world->manager;
        const auto gear_request = [&] {
            vcall(world->manager, 0x24u, {world->manager, index, constants + 0x764u});
            put(game, frame.at(0u), 0u);
            const float limit = vcall(world->manager, 0x28u, {world->manager, index, frame.at(0u)}).f0;
            u32 gear = 0xFFFFFFFFu;
            if (limit < constants->speed) {
                const u32 selected = get_gear_for_engine_speed(game, car, 1u, limit);
                gear = static_cast<u32>(static_cast<s32>(static_cast<s8>(selected)));
            }
            constants->f732 = gear;
            constants->f733 = word(game, frame.at(0u));
        };
        if (controller == 0u) {
            apply_input_record(game, car, &input.input_record[0]);
        } else {
            const u32 mode = vcall(controller, 8u, {controller, index}).v0;
            if (mode == 0u) {
                if (constants->balance_mode == 4) {
                    save_and_clear_state(game, car);
                } else {
                    vcall(world->manager, 0xCu, {world->manager, index, address_of(input)});
                    clamp_input_values(game, address_of(input));
                    vcall(world->manager, 0x10u, {world->manager, index, frame.at(4u)});
                    gear_request();
                    apply_input_record(game, car, &input.input_record[0]);
                }
            } else if (mode == 1u) {
                vcall(world->manager, 0x10u, {world->manager, index, frame.at(4u)});
                const float grip = float_at(game, frame.at(0x18u));
                if (constants->balance_mode == 0u) {
                    constants->override_flag = 1u;
                } else {
                    drive->f8 = grip;
                    if (grip == 0.0f) drive->f8 = 1.0f;
                }
                gear_request();
                reset_state_from_settings(game, car, frame.at(4u));
            } else if (mode == 2u) {
                save_and_clear_state(game, car);
            }
        }
        if (car->state->balance_mode != 4) {
            update_wheel_angles(game, car);
            compute_wheel_drive_forces(game, car);
            update_wheel_slip_ratios(game, car);
            update_wheel_slip_strengths(game, car);
            update_driving_assists(game, car);
            update_tire_forces_and_clutch(game, car);
        }
        update_wheel_temperatures(game, car);
        clear_value_unless_state_two(game, car);
        total = count();
    }
    if (world->remaining_count != 0u) {
        send_all_state_records(game, world);
        if (world->remaining_count != 0u) update_recorded_pose_entries(game, world);
    }
    total = count();
    u32 walked = 0u;
    for (; static_cast<s32>(walked) < total; ++walked) {
        if (!live(walked)) continue;
        tick_entry_countdown(game, world, walked);
        total = count();
    }
    Ptr<Object_088AF0F8> recorder = world->recorder;
    if (recorder != 0u) {
        for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
            if (!live(index)) continue;
            const Ptr<Car> car = car_of(index);
            const Ptr<Object_0894DD9C_constants> constants = pointer_cast<Object_0894DD9C_constants>(car->state);
            const Ptr<Object_0894DD9C_record> record = vcall(recorder, 0x18u, {recorder, index}).v0;
            for (u32 k = 0u; k < 12u; k += 4u) {
                put_float(game, record + k, float_at(game, constants + 0x10u + k));
                put_float(game, record + 0xCu + k, float_at(game, constants + 0x6CCu + k));
            }
            record->f20 = constants->f704;
            record->f1C = constants->f700;
            record->f18 = constants->f6FC;
            record->f2C = constants->f6F8;
            record->f28 = constants->f6F4;
            record->f24 = constants->f6F0;
            record->f30 = constants->f690;
            record->f34 = constants->f694;
            record->f38 = func_0895549C(game, car);
            total = count();
            recorder = world->recorder;
        }
        if (walked != 0u) {
            vcall(recorder, 0x1Cu, {recorder, walked});
        } else {
            vcall(recorder, 0x1Cu, {recorder});
        }
        total = count();
        if (total > 0) {
            constexpr float kFullTurn = std::bit_cast<float>(0x41490FDBu);
            for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
                if (!live(index)) continue;
                const Ptr<Object_0894DD9C_car> car = car_of(index);
                const Ptr<Object_0894DD9C_constants_v2> constants = car->f8;
                const Ptr<Object_088AF0F8> current = world->recorder;
                const Ptr<Object_0894DD9C_record_v2> record = vcall(current, 0x18u, {current, index}).v0;
                for (u32 k = 0u; k < 12u; k += 4u) {
                    put_float(game, constants + 0x10u + k, float_at(game, record + k));
                    put_float(game, constants + 0x6CCu + k, float_at(game, record + 0xCu + k));
                }
                constants->f704 = record->f20;
                constants->f6F8 = record->f2C;
                if (func_0894CCB8(game) != 0u && func_089557AC(game, pointer_cast<Object_089557AC>(car)) != 0u &&
                    constants->f18 < constants->f48) {
                    constants->f6D4 = 0u;
                    constants->f18 = constants->f48 + std::bit_cast<float>(0x38D1B718u);
                }
                for (u32 field : {0x6F8u, 0x6F4u, 0x6F0u}) {
                    const float angle = float_at(game, constants + field);
                    if (kFullTurn < angle) {
                        put_float(game, constants + field, kFullTurn);
                    } else if (angle < -kFullTurn) {
                        put_float(game, constants + field, -kFullTurn);
                    }
                }
                total = count();
            }
        }
    } else if (total > 0) {
        for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
            if (!live(index)) continue;
            const Ptr<Car> car = car_of(index);
            const Ptr<Object_0894DD9C_constants_v3> constants = pointer_cast<Object_0894DD9C_constants_v3>(car->state);
            const float dt = func_0895549C(game, car);
            for (u32 k = 0u; k < 12u; k += 4u) {
                put_float(game, constants + 0x10u + k, float_at(game, constants + 0x10u + k) + psp_mul(dt, float_at(game, constants + 0x6CCu + k)));
            }
            constants->f704 += psp_mul(dt, constants->f6F8);
            total = count();
        }
    }
    if (total > 0) {
        for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
            if (!live(index)) continue;
            const Ptr<Car> car = car_of(index);
            if (car->record->layout == 8u) update_speed_state(game, car);
            update_speed_controlled_aid(game, car);
            update_lean_flag_byte(game, car);
            total = count();
        }
        if (total > 0) {
            for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
                if (!live(index)) continue;
                report_wheel_contacts(game, car_of(index));
                total = count();
            }
            if (total > 0) {
                for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
                    if (!live(index)) continue;
                    const Ptr<Car> car = car_of(index);
                    update_wheel_surface_state(game, car);
                    update_motion_step(game, car);
                    record_position_history(game, car);
                    total = count();
                }
            }
        }
    }
    const u32 left = update_slipstream_weights(game, world);
    total = count();
    if (total <= 0) return left;
    for (u32 index = 0u; static_cast<s32>(index) < total; ++index) {
        if (!live(index)) continue;
        const Ptr<Car> car = car_of(index);
        update_wheel_wear(game, car);
        update_random_damped_springs(game, car);
        const Ptr<Object_08898FF8> controller = world->manager;
        if (controller != 0u) {
            const u32 output = controller->method_table->f30;
            const Ptr<Object_08949AC4> state = func_08949AF4(game, car);
            call_pointer(game, output, {controller, index, state});
        }
        update_shift_light_flag(game, car);
        total = count();
    }
    return 0u;
}

// 0x0894E614 (a0 = this): the constructor: vtable 0x08CC6818, words +4 / +0x10 / +0x14 / +0x18 / +0x1C zero, the member at
// +0x64 built (0x0895E63C) and the one at +0xE0 (0x08946698), then byte +0xC = 1 and words +0xDC / +8 / +0x20 zero.
// v0 = 1.
GT_FUNCTION(0x0894E614u, Class_08CC6818_construct_2, Word, (Game &game, Ptr<World> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC6818;
    self->elements = 0u;
    self->manager = 0u;
    self->listener = 0u;
    self->recorder = 0u;
    self->handler = 0u;
    clear_world_record_members(game, address_of(self->wheel_record));
    func_08946698(game, address_of(self->parameters_and_tables.is_loaded));
    self->fC = 1u;
    self->mode = 0u;
    self->car_slot_count = 0u;
    self->remaining_count = 0u;
    return 1u;
}

// 0x0894E678: copies the bytes at 0x08CDE641 and 0x08CDE642 into 0x08CF2F0C and 0x08CF2F10, then, over the two 3-byte
// entries at 0x08CDE643, writes three floats per 4 bytes at 0x08CF2F14 (r * 0.0017453292, g * 10.0, b) and clears the first
// word when a zero byte is met; that word goes back to 0x08CF2F0C and v0 keeps the last byte read.
GT_FUNCTION(0x0894E678u, load_float_triples, Void, (Game &game)) {
    const Ptr<Object_0894E678_base> base = pointer_cast<Object_0894E678_base>(&g_settings_table);
    const Ptr<Object_0894E678_state> state = &g_wheel_angle_state;
    u32 selected = base->selected;
    state->selected = selected;
    state->f4 = base->f13A;
    Ptr<float> out = table_triple_values;
    for (u32 entry = pointer_cast<Object_08BDFFB0>(data_float_triples_start); entry != data_float_triples_end; ++entry) {
        const u32 last = *Ptr<u8>{entry};
        const u32 green = Ptr<u8>{entry}[2u];
        const u32 blue = Ptr<u8>{entry}[4u];
        if (last == 0u) selected = 0u;
        *out = static_cast<float>(static_cast<s32>(last)) * std::bit_cast<float>(0x3AE4C388u);
        out[4u] = static_cast<float>(static_cast<s32>(blue));
        out[2u] = static_cast<float>(static_cast<s32>(green)) * 10.0f;
        ++out;
    }
    state->selected = selected;
}

GT_FUNCTION(0x0894E714u, func_0894E714, Word, (Game &game)) {
    return g_wheel_angle_state->selected;
}

// Float of a table entry.
GT_FUNCTION(0x0894E720u, func_0894E720, Float, (Game &game, u32 index)) {
    return float_at(game, &g_wheel_angle_state + (index << 2) + 0x8u);
}

// 0x0894F0AC (a0 = this, f12 = value): the value is scaled, clamped to [-top, top] (top = *(body+0x78)), 0x089567C0 runs on
// this, the clamped value is stored at list+0x520 (list = *(this+8)), and the tail call 0x0894E9C0 takes this.
GT_FUNCTION(0x0894F0ACu, set_steering_angle, Void, (Game &game, Ptr<Car> self, float angle_degrees)) {
    const float scale = std::bit_cast<float>(0x3C8EFA35u);
    float value = hot::psp_mul(angle_degrees, scale);
    {
        GT_FRAME(0x20u);
        const Ptr<CarRecord> body = self->record;
        const float top = body->max_steering_angle;
        const float low = -top;
        const Ptr<CarState> list = self->state;
        if (value < low) {
            value = low;
        } else if (top < value) {
            value = top;
        }
        save_interpolation_snapshot(game, self);
        list->steering_angle = value;
    }
    update_wheel_angles(game, self);
}

// build_inverse_divisor_table(): the 10 floats from 0x08CF2F2C = invert_scaled_divisor(50), (45), ..., (5) (the float results).
GT_FUNCTION(0x0894F158u, build_inverse_divisor_table, Void, (Game &game)) {
    GT_FRAME(0x10u);
    Ptr<u32> slot = pointer_cast<u32>(table_inverse_divisors);
    for (u32 n = 50u; n != 0u; n -= 5u, ++slot) {
        const float result = invert_scaled_divisor(game, n);
        *slot = std::bit_cast<u32>(result);
    }
}

// load_scaled_settings(): the settings table (0x08CDE508) bytes 0x1B8-0x1C3 into 0x08CF2F54: +0, +0xC, +0x18, +0x24 = bytes 0x1B8, 0x1BB, 0x1BE, 0x1C1 as words; +4, +8, +0x10, +0x14, +0x1C, +0x20, +0x28, +0x2C =
// bytes 0x1B9, 0x1BA, 0x1BC, 0x1BD, 0x1BF, 0x1C0, 0x1C2, 0x1C3 divided by 100.0f. v0 = 0x08CF2F54.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x0894F438u, load_scaled_settings, Void, (Game &game)) {
    constexpr Ptr<Object_0894F438_table> table = pointer_cast<Object_0894F438_table>(&g_settings_table);
    constexpr Ptr<Object_0894F438_target> target = &g_yaw_ratio_target;
    const float hundred = float_of(0x42C80000u);
    const u32 whole[4] = {u32(table->f1B8), table->f1BB, table->f1BE, table->f1C1};
    const u32 fraction_offsets[8] = {0x1B9u, 0x1BAu, 0x1BCu, 0x1BDu, 0x1BFu, 0x1C0u, 0x1C2u, 0x1C3u};
    const u32 fraction_targets[8] = {4u, 8u, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x28u, 0x2Cu};
    float values[8];
    for (int i = 0; i < 8; ++i) values[i] = static_cast<float>(static_cast<s32>(u8_at(game, table + fraction_offsets[i]))) / hundred;
    target->f0 = whole[0];
    target->fC = whole[1];
    target->f18 = whole[2];
    target->f24 = whole[3];
    for (int i = 0; i < 8; ++i) put_float(game, target + fraction_targets[i], values[i]);
}

// 0x0894F6C8 (a0 = object): reads the state object (+8) and the other object (+0xC), asks 0x0895B744 for two
// outputs (sp+0, sp+4), derives them from the state's floats (a steering-like pair clamped to 0..1, smoothed
// below), then integrates both through the 0x550/0x554 and 0x558/0x55C pairs and calls the finishers.
GT_FUNCTION(0x0894F6C8u, update_driving_assists, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(float[2], sp, 0u);
    const Ptr<CarState> state = self->state;
    const Ptr<CarRecord> record = self->record;
    constexpr u32 kTable = &g_settings_table;
    bits(sp[0]) = 0u;
    bits(sp[1]) = 0u;
    const s32 mode = state->balance_mode;
    const bool alternate = mode == 2 || state->override_flag != 0u;
    do {
        if (state->speed <= 0.0f) break;
        float sum = 0.0f;
        for (u32 i = 0; i < 4u; ++i) {
            const Ptr<Object_0894F6C8_entry> entry = get_indexed_state_member(game, self, i);
            const u32 kind = entry->fE9;
            const Ptr<float> value = get_slot_by_row_and_column(game, record, i, kind);
            sum = sum + *value;
        }
        if (compute_slip_feedback(game, self, &sp[0], &sp[1]) != 0u) break;
        bool split_single_value;
        if (!alternate) split_single_value = u8_at(game, kTable + 0x1ACu) != 0u || record->vehicle_state.drivetrain_type == 0xBu;
        else split_single_value = u8_at(game, kTable + 0x1ADu) != 0u;
        if (split_single_value) {
            const float combined = state->f564;
            if (1.0f < combined) {
                const float above_one = combined - 1.0f;
                sp[1] = above_one;
                if (1.0f < above_one) sp[1] = 1.0f;
            } else {
                sp[0] = 1.0f - combined;
            }
            break;
        }
        float input = state->steering_angle;
        float measured = state->body_yaw_rate;
        float correction = state->yaw_torque;
        if (0.0f <= hot::psp_mul(input, measured)) {
            if (input < 0.0f) {
                input = -input;
                measured = -measured;
                correction = -correction;
            }
            const float speed = state->speed;
            const float scale = compute_cosine(game, input);
            const float expected = hot::psp_mul(speed, scale) / record->wheel_base;
            if (0.0f < expected) {
                float magnitude_6B8 = state->lateral_acceleration;
                if (magnitude_6B8 < 0.0f) magnitude_6B8 = -magnitude_6B8;
                const float ratio_to_sum = magnitude_6B8 / sum;
                if (float_of(0x3E4CCCCDu) < ratio_to_sum) {
                    if (0.0f < hot::psp_mul(measured, correction)) measured = measured + hot::psp_mul(correction, 0.5f);
                    if (measured < expected) sp[0] = 1.0f - measured / expected;
                }
            }
            if (!alternate) {
                if (func_0895541C(game, self) != 0u && u8_at(game, kTable + 0x180u) != 0u) {
                    const float scaled = hot::psp_mul(sp[0], g_08CF2F8C);
                    sp[0] = scaled;
                    if (1.0f < scaled) sp[0] = 1.0f;
                }
            }
        }
        const float forward = state->speed;
        const float side = state->lateral_speed;
        const float side_squared = hot::psp_mul(side, side);
        const float magnitude = sqrt_or_zero(game, hot::psp_mul(forward, forward) + side_squared);
        if (magnitude < float_of(0x40DE38E4u)) break;
        if (alternate) {
            const float value_6F8 = state->body_yaw_rate;
            float load = state->lateral_acceleration;
            float turn = hot::psp_mul(magnitude, value_6F8);
            const float product = hot::psp_mul(turn, load);
            if (0.0f <= product) break;
            if (turn < 0.0f) turn = -turn;
            if (load < 0.0f) load = -load;
            const float difference = turn - load;
            float doubled = 0.0f;
            if (!(difference < 0.0f)) doubled = difference + difference;
            sp[1] = doubled / sum;
            break;
        }
        for (u32 i = 2; i < 4u; ++i) {
            const Ptr<Object_0894F6C8_entry_v2> entry = get_indexed_state_member(game, self, i);
            float absolute = entry->f24;
            if (absolute < 0.0f) absolute = -absolute;
            if (sp[1] < absolute) sp[1] = absolute;
        }
        float blend = hot::psp_mul(magnitude, float_of(0x3C9374BCu));
        if (1.0f < blend) blend = 1.0f;
        const float radians_per_degree = float_of(0x3C8EFA35u);
        const float peak = sp[1];
        // the threshold and the gain are linear interpolations by `blend` between two table bytes
        const float threshold_start = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x129u)))), radians_per_degree);
        const float threshold_end = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x12Au)))), radians_per_degree);
        const float threshold = threshold_start + hot::psp_mul(blend, threshold_end - threshold_start);
        if (!(threshold <= peak)) break;
        const float excess = peak - threshold;
        const float tenth = float_of(0x3DCCCCCDu);
        const float gain_start = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x12Bu)))), tenth);
        const float gain_end = hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (kTable + 0x12Cu)))), tenth);
        const float range = float_of(0x3FC90FDBu) - threshold;  // from the threshold to half pi
        const float gain = gain_start + hot::psp_mul(blend, gain_end - gain_start);
        sp[1] = hot::psp_mul(gain, excess) / range;
        const u32 busy = func_0895541C(game, self);
        float second = sp[1];
        if (busy != 0u && u8_at(game, kTable + 0x181u) != 0u) {
            second = hot::psp_mul(second, g_08CF2F88);
            sp[1] = second;
        }
        if (1.0f < second) sp[1] = 1.0f;
    } while (false);
    // The end section: smooth the outputs into the 0x550 / 0x558 pairs.
    const float step = func_0895549C(game, self);
    if (u8_at(game, kTable + 0x182u) != 0u) {
        const float position = state->brake_slip_position;
        float velocity = state->brake_slip_velocity;
        const float pull = hot::psp_mul(sp[0] - position, float_of(0x43FA0000u)) + hot::psp_mul(velocity, float_of(0xC1A00000u));
        velocity = velocity + hot::psp_mul(step, pull);
        state->brake_slip_velocity = velocity;
        sp[0] = position + hot::psp_mul(step, velocity);
    }
    if (u8_at(game, kTable + 0x183u) != 0u) {
        const float position = state->drive_slip_position;
        float velocity = state->drive_slip_velocity;
        const float pull = hot::psp_mul(sp[1] - position, float_of(0x43FA0000u)) + hot::psp_mul(velocity, float_of(0xC1A00000u));
        velocity = velocity + hot::psp_mul(step, pull);
        state->drive_slip_velocity = velocity;
        sp[1] = position + hot::psp_mul(step, velocity);
    }
    bits(state->brake_slip_position) = bits(sp[0]);
    state->traction_active = 0u;
    bits(state->drive_slip_position) = bits(sp[1]);
    state->assist_mode = 0u;
    apply_throttle_limits(game, self);
    const s32 end_mode = state->balance_mode;
    bool finish_with_0894F63C = false; // true: 0x0894F63C, false: 0x0894F5D0
    if (end_mode == 0) {
        finish_with_0894F63C = state->override_flag != 0u && state->engine_stopped == 0u;
    } else if (end_mode == 2) {
        finish_with_0894F63C = true;
    } else {
        return;
    }
    if (finish_with_0894F63C) {
        update_current_entry_wheel_factors(game, self);
        state->assist_mode = 0u;
        state->traction_active = 0u;
    } else {
        update_traction_and_wheel_factors(game, self);
    }
}

} // namespace gt::game
