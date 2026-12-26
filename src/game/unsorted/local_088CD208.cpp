// Functions that share the helpers of this file.
#include "gt/functions/088C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Gives the object held in the temporary to target (unless they are the same holder), then destroys the temporary.
u32 hand_over_817(Game &game, u32 target, u32 temporary) {
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

} // namespace

// If func_088CB430(self, 0) holds and param, self+0xC and self+0x8 are non-zero: for four indexes, param's virtual slot
// 0x18 gives a record and the record's slot 0x5C tests it; the first four that pass go to func_088CB360 and func_088CCE44.
GT_FUNCTION(0x088CD208u, func_088CD208, Void, (Game &game, u32 self, u32 param)) {
    Frame frame(game, 0x20u);
    if (func_088CB430(game, self, 0u) == 0u || param == 0u) return;
    if (word(game, self + 0xCu) == 0u || word(game, self + 0x8u) == 0u) return;
    u32 count = 0u;
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 record = call_virtual(game, param, 0x18u, {param, i}).v0;
        if (record == 0u || call_virtual(game, record, 0x5Cu, {record}).v0 == 0u) continue;
        const u32 index = count++;
        if (signed_of(index) >= 4) continue;
        const u32 item = func_088CB360(game, index);
        func_088CCE44(game, item, param, i, 6u, word(game, self + 0xCu), word(game, self + 0x8u));
    }
}

// func_08B67720 gets holder+0x14 and the result of other's virtual slot 0x3C, both as floats; its answer, truncated,
// becomes a new integer object that goes to target.
GT_FUNCTION(0x08A86078u, func_08A86078, Word, (Game &game, u32 holder, u32 target, u32, u32 other)) {
    Frame frame(game, 0x30u);
    const float first = static_cast<float>(s32_at(game, holder + 0x14u));
    const u32 object = word(game, other);
    if (object == 0u) gt_core_null_object_check(game);
    const s32 second = signed_of(call_virtual(game, object, 0x3Cu, {object}).v0);
    const float answer = func_08B67720(game, first, static_cast<float>(second));
    adhoc_new_integer_object(game, frame.at(0u), truncated_word(answer));
    return hand_over_817(game, target, frame.at(0u));
}

// Makes a bool object telling whether other's virtual slot 0x54 (a float) is <= the float at self+0x14, and hands it to target.
GT_FUNCTION(0x08A885A8u, func_08A885A8, Word, (Game &game, u32 self, u32 target, u32, u32 other)) {
    Frame frame(game, 0x30u);
    const u32 object = word(game, other);
    const float limit = float_at(game, self + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    const float value = call_virtual(game, object, 0x54u, {object}).f0;
    adhoc_new_bool_object(game, frame.at(0u), value <= limit ? 1u : 0u);
    return hand_over_817(game, target, frame.at(0u));
}

// Stores five coefficients of a filter at self, from a gain, an angle (sine and cosine from func_08B498AC) and a width
// scaled by ln2 / 2 and passed through func_08B67C70. v0 is what that last call leaves.
GT_FUNCTION(0x08AD77F0u, func_08AD77F0, Word, (Game &game, u32 self, float gain, float angle, float width)) {
    Frame frame(game, 0x30u);
    func_08B498AC(game, frame.at(0u), frame.at(4u), angle);
    const float half_ln2 = float_of(0x3EB17218u);
    const float scaled_width = psp_mul(width, half_ln2);
    const float sine = float_at(game, frame.at(0u));
    const float scaled_angle = psp_mul(angle, scaled_width);
    const GuestResult shaped = call_address(game, 0x08B67C70u, {}, {scaled_angle / sine});
    const float alpha = psp_mul(sine, shaped.f0);
    const float cosine = float_at(game, frame.at(4u));
    const float sum = alpha + 1.0f;
    const float difference = 1.0f - alpha;
    const float doubled = psp_mul(cosine, -2.0f);
    const float negated = -alpha;
    const float inverse = 1.0f / sum;
    const float normalized = psp_mul(gain, inverse);
    const float feedback = psp_mul(difference, inverse);
    const float middle = psp_mul(doubled, inverse);
    const float first = psp_mul(alpha, normalized);
    const float third = psp_mul(negated, normalized);
    const float second = psp_mul(normalized, 0.0f);
    put_float(game, self + 0x10u, feedback);
    put_float(game, self, first);
    put_float(game, self + 4u, second);
    put_float(game, self + 8u, third);
    put_float(game, self + 0xCu, middle);
    return shaped.v0;
}

} // namespace gt::game
