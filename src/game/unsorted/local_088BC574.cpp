// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x088BC574u, func_088BC574, Void, (Game &game, u32 self, u32 from, u32 out, float scale)) {
    Frame frame(game, 0x40u);
    const u32 state = word(game, self + 0x24u);
    const u32 mode = u8_at(game, state + 0x10u);
    if (mode != 6u) return;
    const u32 source = word(game, self + 0x2Cu);
    float f20 = float_at(game, source + 0x20u);
    float f22 = float_at(game, source + 0x24u);
    const bool narrow = f20 < f22;
    const float turn = func_088BB63C(game, state, narrow ? -0.5f : -1.0f, narrow ? 1.0f : 0.5f);
    const float f25 = hot::psp_mul(turn, scale);
    const float limit_low = float_at(game, state + 0x98u) - 5.0f;
    const float bounded = func_088BB63C(game, state, -30.0f, 30.0f);
    const s32 index = trunc_w_s(bounded) + 0x78;
    const float step_gain = float_at(game, word(game, self + 8u) + 0x4F4u);
    const float limit = float_at(game, state + 0x9Cu);
    const s32 first_byte = s8_at(game, state + 0xA0u);
    const bool first_path = first_byte != -1 && !(limit <= limit_low);
    bool use_lookup = first_path;
    u32 lookup_byte = static_cast<u32>(first_byte);
    if (!first_path) {
        const s32 second_byte = s8_at(game, state + 0xA1u);
        if (second_byte != -1 && index < static_cast<s32>(u8_at(game, state + 0xA2u))) {
            use_lookup = true;
            lookup_byte = static_cast<u32>(second_byte);
        }
    }
    float f2 = 0.0f;
    if (use_lookup) {
        const u32 found = func_088B29FC(game, word(game, self), lookup_byte);
        if (found == 0u) {
            f2 = float_at(game, state + 0x90u);
            f20 = float_at(game, source + 0x20u);
            f22 = float_at(game, source + 0x24u);
        } else {
            const u32 record = word(game, found + 0xCu);
            const float dy = float_at(game, record + 0x14u) - float_at(game, from + 4u);
            const float dx = float_at(game, record + 0x10u) - float_at(game, from);
            const u32 parameters = word(game, self + 8u);
            const float mx = hot::psp_mul(dx, float_at(game, parameters + 0x28u));
            const float my = hot::psp_mul(dy, float_at(game, parameters + 0x2Cu));
            const float dot = mx + my;
            float step = 0.0f;
            bool apply = false;
            if (first_path) {
                if (dot < -0.3f || 0.3f < dot) {
                    apply = true;
                    step = dot <= 0.0f ? -1.5f : 1.5f;
                }
            } else if (-1.0f <= dot && dot <= 1.0f) {
                apply = true;
                step = 0.0f <= dot ? -0.3f : 0.3f;
            }
            f2 = float_at(game, state + 0x90u);
            if (apply) {
                f2 = f2 + hot::psp_mul(step, step_gain);
                put_float(game, state + 0x90u, f2);
            }
            f22 = float_at(game, source + 0x24u);
            f20 = float_at(game, source + 0x20u);
        }
    } else {
        // The hold path: the accumulator moves toward zero by half of the hold rate times the gain.
        f2 = float_at(game, state + 0x90u);
        if (f2 != 0.0f) {
            float f3 = f2;
            const float rate = hot::psp_mul(float_at(game, word(game, self + 0x14u) + 0x78u), 0.5f);
            if (0.0f < f2) {
                const float drop = hot::psp_mul(step_gain, rate);
                f3 = f2 < drop ? 0.0f : f2 - drop;
            } else if (f2 < 0.0f) {
                const float rise = hot::psp_mul(step_gain, -rate);
                f3 = rise < f2 ? 0.0f : f2 + hot::psp_mul(step_gain, rate);
            }
            put_float(game, state + 0x90u, f3);
            f2 = f3;
            f22 = float_at(game, source + 0x24u);
            f20 = float_at(game, source + 0x20u);
        }
    }
    const u32 holder = word(game, self + 4u);
    const float span = hot::psp_mul(scale, float_at(game, holder + 8u));
    float total = f25 + f2;
    if (total < -span) {
        total = -span;
    } else if (span < total) {
        total = span;
    }
    const float excess_x = f20 - 1.0f;
    float excess_y = f22 - 1.0f;
    float step = -0.0f;
    if (!(excess_x < 0.0f)) step = -excess_x;
    if (excess_y < 0.0f) excess_y = 0.0f;
    if (!(total < step)) step = excess_y < total ? excess_y : total;
    const u32 parameters = word(game, self + 8u);
    put_float(game, out, float_at(game, out) + hot::psp_mul(step, float_at(game, parameters + 0x28u)));
    const float applied_y = hot::psp_mul(step, float_at(game, word(game, self + 8u) + 0x2Cu));
    put_float(game, out + 4u, float_at(game, out + 4u) + applied_y);
}

} // namespace gt::game
