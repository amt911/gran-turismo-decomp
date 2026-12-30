// Functions that share the helpers of this file.
#include "gt/types/08AB.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 trunc_w_s(float value) {
    constexpr float kTwoPow31 = 2147483648.0f;
    if (!(value == value) || value >= kTwoPow31) return 0x7FFFFFFFu;
    if (value <= -kTwoPow31) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(value));
}

} // namespace

GT_FUNCTION(0x08AB1F0Cu, raise_integer_to_power_2, Word, (Game &game, Ptr<Object_08AB1F0C> self, u32 out, u32, Ptr<Object_08AB1F0C_3> argv)) {
    constexpr u32 kAnswerSlot = 0x44u;
    constexpr float kTwoPow31 = 2147483648.0f;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 0u);
    const float base = static_cast<float>(static_cast<s32>(self->f14));
    const Ptr<Object_08AB1F0C_value> value = argv->f0;
    if (value == 0u) (void)gt_core_null_object_check(game);
    const u32 answer = call_pointer(game, value->f0->f44, {value}).v0;
    const float combined =
        raise_to_power_checked(game, base, static_cast<float>(static_cast<s32>(answer)));
    u32 converted = trunc_w_s(combined);
    if (kTwoPow31 <= combined) converted = trunc_w_s(combined - kTwoPow31) | 0x80000000u;
    (void)adhoc_new_integer_object(game, address_of(text), converted);
    if (out != address_of(text)) (void)gt_core_holder_reset(game, out, text);
    return gt_core_holder_destroy(game, &text);
}

} // namespace gt::game
