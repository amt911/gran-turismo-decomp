// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}

float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}

} // namespace

// a0 = object, a1 = index. Returns a value in f0, limited to the range [global 0x08CE30AC, data + 0x1360].
GT_FUNCTION(0x088BDEE0u, func_088BDEE0, Float, (Game &game, u32 self, u32 index)) {
    constexpr u32 kLimitState = 0x08CE3090u;
    constexpr u32 kLowerLimit = 0x08CE30ACu;
    Frame frame(game, 0x50u);
    const u32 holder = frame.at(0u);
    const u32 link = self + 4u;
    const u32 car = word(game, self + 0x24u);
    const u32 source = word(game, self + 0x1Cu);
    const u32 kind_byte = u8_at(game, car + 0x10u);
    const u32 point = word(game, self + 0x18u);
    func_088C50B8(game, holder, source, kind_byte);
    const u32 record = func_088C50C4(game, holder, index);
    const u32 first = word(game, self);
    const u32 settings = word(game, self + 0x14u);
    const u32 state = func_088B1A0C(game, first);
    u32 selector = 1u;
    if (state != 2u) selector = (state ^ 3u) != 0u ? 0u : 2u;
    const float base = func_088BD6BC(game, record, point, link, settings, selector);
    const float scale = func_088BB664(game, record, point, base);

    const u32 data = word(game, link + 4u);
    float grip = float_at(game, point + 0xCu);
    const s32 category = s8_at(game, data + 3u);
    const float factor = float_at(game, point + 8u);
    const float offset = float_at(game, point + 0x10u);
    if (category == 0) grip = 1.0f;

    u32 tune = word(game, self + 0x14u);
    if (u8_at(game, tune + 0xEu) != 0u && category == 2 && u8_at(game, car + 0xA5u) == 0u) {
        const float low = func_089468C0(game, tune + 0xB4u, grip);
        const float high = func_089468C0(game, word(game, self + 0x14u) + 0xC0u, grip);
        grip = psp_add(grip, func_088BB5C4(game, car, low, high));
        tune = word(game, self + 0x14u);
    }
    const u32 enabled = u8_at(game, tune + 0xDu);
    float result = hot::psp_mul(grip, factor);
    if (enabled != 0u && (u16_at(game, car + 0x48u) & 0x3Eu) != 0u) {
        const u32 current = word(game, link + 4u);
        float amount = float_at(game, car + 0x78u);
        const s32 current_category = s8_at(game, current + 3u);
        const float weight = float_at(game, tune + 0x98u);
        if (current_category == 0) amount = 1.0f;
        amount = hot::psp_mul(amount, weight);
        result = hot::psp_mul(result, psp_sub(1.0f, amount));
    }

    const s32 angle = s8_at(game, record + 2u);
    float bias = 0.0f;
    if (angle >= -0x7E) bias = hot::psp_mul(static_cast<float>(angle), std::bit_cast<float>(0x3E8E38E4u));
    const u32 slot = static_cast<u32>(s8_at(game, record + 0x12u));
    const u32 shared = word(game, link);
    const u32 locked = u8_at(game, slot + shared + 0x1318u);
    const float shift = psp_add(offset, bias);
    if (locked == 0u) {
        result = hot::psp_mul(result, func_089468C0(game, tune + 0x160u, float_at(game, shared + 0x4B0u)));
    }

    const float scaled = hot::psp_mul(result, scale);
    const s32 ready = s8_at(game, kLimitState);
    result = psp_add(scaled, shift);
    if (ready != 0) {
    } else if (static_cast<u32>(func_08B6441C(game, kLimitState)) != 0u) {
        put(game, kLowerLimit, 0x40B1C71Du);
        func_08B64494(game, kLimitState);
    }

    const float upper = float_at(game, word(game, link) + 0x1360u);
    if (upper < result) {
        result = upper;
    } else {
        const float lower = float_at(game, kLowerLimit);
        if (result < lower) result = lower;
    }
    return result;
}

} // namespace gt::game
