// Structured rewrites of functions from 08941784 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08941784_r523 {

using namespace gt::game::structured;

// Maps an extent through the config gain curve: table 0x08CF2F54, the offset of the low knot, the offset of the high knot.
static float gain_curve_r523(Runtime &rt, float extent, u32 low_offset, u32 high_offset) {
    constexpr u32 table = 0x08CF2F54u;
    const float low = float_at(rt, table + low_offset);
    if (!(low < extent)) return 0.0f;
    const float high = float_at(rt, table + high_offset);
    if (high < extent) return 1.0f;
    const float t = (extent - low) / (high - low);
    if (word(rt, table + 0xCu) == 0u) {
        const float linear = t + 1.0f;
        return 2.0f < linear ? 2.0f : linear;  // NaN keeps the sum
    }
    const float curved = 1.0f - t;
    return curved < 0.0f ? 0.0f : curved;  // NaN keeps the 1 - t
}

} // namespace st_08941784_r523
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08941784_r523;

// min(1, throttle(+0x534) / (s / (c + (s + c)))) of the car's constants block (argument 0 is the car), where
// s = (+0x57C + +0x580) * (s16 at +0x58E) * 0x38DBC304 and c is the float at 0x08CF2EA4.
GT_FUNCTION(0x08947AD8u, func_08947AD8, Float, (Game &game, u32 a0)) {
    float result = 0.0f;
    const u32 constants = word(game, a0 + 8u);
    const float revs = static_cast<float>(s16_at(game, constants + 0x58Eu));
    const float sum = float_at(game, constants + 0x57Cu) + float_at(game, constants + 0x580u);
    const float c = float_at(game, 0x08CF2EA4u);
    const float scaled = psp_mul(psp_mul(sum, revs), float_of(0x38DBC304u));
    const float denominator = c + (scaled + c);
    float ratio = float_at(game, constants + 0x534u) / (scaled / denominator);
    if (1.0f < ratio) ratio = 1.0f;
    result = ratio;
      // the high half left by `lui $v0, 0x1` (relocated 0x08CF0000)
    return result;
}

// A ratio in [0, 1] for the record at object+8, from its loads (+0x57C, +0x580, +0x6AC), its signed value at +0x6C4, the table
// entry of object+0xC picked by the flag byte +0x5F8, and the float argument. 1.0 when the loads do not add up to more than zero.
GT_FUNCTION(0x0894F514u, func_0894F514, Float, (Game &game, u32 object, float f0)) {
    float result = 0.0f;
    const u32 record = word(game, object + 8u);
    const u32 table = word(game, object + 0xCu);
    const u32 side = u8_at(game, record + 0x5F8u);
    const float threshold = f0 + float_of(0x3E0E38E4u);
    const u32 entry_address = side * 4u + table;  // the addu in the bnez delay slot leaves v0 as this
    float signed_value = float_at(game, record + 0x6C4u);
    if (side == 0u) signed_value = -signed_value;
    const float rear = float_at(game, record + 0x580u);
    const float front = float_at(game, record + 0x57Cu);
    const float total = front + rear;
    const float excess = signed_value - threshold;
    if (total <= 0.0f) {
        return 1.0f;
    }
    const float entry = float_at(game, entry_address + 0x2F0u);
    const float base = float_at(game, record + 0x6ACu);
    float ratio = (base + rear * entry) / (total * entry) + excess / float_of(0xBFB1C71Du);
    if (1.0f < ratio) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    result = ratio;
    return result;
}

} // namespace gt::game
