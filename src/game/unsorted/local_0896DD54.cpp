// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

u32 trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(t));
}

u32 convert_vector(Game &game, u32 destination, u32 source, u32 mode, u32 extra, u32 mode_0_call, u32 mode_1_call) {
    Frame frame(game, 0x40u);
    if (mode == 0u) {
        const u32 holder = frame.at(8u);
        put(game, frame.at(0x20u), 0u);
        put(game, frame.at(0x24u), 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x2Cu), 0u);
        func_08969244(game, holder, source);
        const u32 handle = word(game, holder);
        if (handle == 0u) gt_core_null_object_check(game);
        call_address(game, mode_0_call, {handle, frame.at(0x20u), frame.at(0x24u), frame.at(0x28u), frame.at(0x2Cu)});
        gt_core_holder_destroy(game, holder);
        const u32 temporary = frame.at(4u);
        put(game, frame.at(0x10u), word(game, frame.at(0x20u)));
        put(game, frame.at(0x14u), word(game, frame.at(0x24u)));
        put(game, frame.at(0x18u), word(game, frame.at(0x28u)));
        put(game, frame.at(0x1Cu), word(game, frame.at(0x2Cu)));
        func_08BE9708(game, temporary, frame.at(0x10u));
        const u32 next_a1 = word(game, temporary);
        if (destination != temporary) gt_core_holder_reset(game, destination, next_a1);
        return gt_core_holder_destroy(game, temporary);
    } else if (mode == 1u) {
        const u32 vector = frame.at(0x20u);
        func_08BE9114(game, vector, extra);
        func_08969244(game, frame.at(0u), source);
        const u32 handle = word(game, frame.at(0u));
        if (handle == 0u) gt_core_null_object_check(game);
        call_address(game, mode_1_call, {handle, vector, frame.at(0x24u), frame.at(0x28u), frame.at(0x2Cu)});
        return gt_core_holder_destroy(game, frame.at(0u));
    } else {
        return 1u;
    }
}

} // namespace

GT_FUNCTION(0x0896DD54u, func_0896DD54, Word, (Game &game, u32 destination, u32 source, u32 mode, u32 extra)) {
    return convert_vector(game, destination, source, mode, extra, 0x0896A35Cu, 0x0896A9C4u);
}

// Same shape as 0x0896DD54 (convert_vector), with the callees 0x08969B98 (mode 0) and 0x08969D2C (mode 1).
GT_FUNCTION(0x0896DE90u, func_0896DE90, Word, (Game &game, u32 destination, u32 source, u32 mode, u32 extra)) {
    return convert_vector(game, destination, source, mode, extra, 0x08969B98u, 0x08969D2Cu);
}

// 0x08B58B5C (a0 = the object; v0 = the flag word after the update): mixes the floats +0xC8, +0xCC, +0x138 and +0x13C: with a = [+0xC8] * [+0x138], b = [+0xC8] * [+0x13C] and
// c = [+0xC8] * [+0xCC], the words +0x178 = b - a, +0x118 = (b - a) * k (k = the constant 0x08CB61F0), +0x128 = c + (a + b) * k and +0x188 = a + c. The limits [+0x138] and
// [+0x13C], clamped to [0, the constant 0x08CB61F4] and scaled by [+0xC8], are turned into fixed-point words (the constant 0x08CB61F8 or more is cut by it and sets bit 31
// of the word); the smaller goes to the halfword +0xD6 and the larger to +0xD8. The flag word +0x6C gets bit 0x20.
GT_FUNCTION(0x08B58B5Cu, func_08B58B5C, Void, (Game &game, u32 self)) {
    const float scale = float_at(game, self + 0xC8u);
    const float lower = float_at(game, self + 0x138u);
    const float upper = float_at(game, self + 0x13Cu);
    const float k = float_at(game, 0x08CB61F0u);
    const float a = hot::psp_mul(scale, lower);
    const float b = hot::psp_mul(scale, upper);
    const float c = hot::psp_mul(scale, float_at(game, self + 0xCCu));
    const float difference = b - a;
    put_float(game, self + 0x178u, difference);
    put_float(game, self + 0x118u, hot::psp_mul(difference, k));
    put_float(game, self + 0x128u, c + hot::psp_mul(a + b, k));
    put_float(game, self + 0x188u, a + c);
    const float limit = float_at(game, 0x08CB61F4u);
    const float wrap = float_at(game, 0x08CB61F8u);
    const auto fixed_point = [&](float value) {
        float scaled = hot::psp_mul(value, scale);
        if (wrap <= scaled) return trunc_to_word(scaled - wrap) | 0x80000000u;
        return trunc_to_word(scaled);
    };
    float low = lower;
    if (lower < 0.0f) low = 0.0f;
    else if (limit < lower) low = limit;
    const u32 first = fixed_point(low);
    float high = 0.0f;
    if (!(upper < 0.0f)) high = (limit < upper) ? limit : upper;
    const u32 second = fixed_point(high);
    if (first < second) {
        put16(game, self + 0xD6u, static_cast<u16>(first));
        put16(game, self + 0xD8u, static_cast<u16>(second));
    } else {
        put16(game, self + 0xD6u, static_cast<u16>(second));
        put16(game, self + 0xD8u, static_cast<u16>(first));
    }
    const u32 flags = word(game, self + 0x6Cu) | 0x20u;
    put(game, self + 0x6Cu, flags);
}

} // namespace gt::game
