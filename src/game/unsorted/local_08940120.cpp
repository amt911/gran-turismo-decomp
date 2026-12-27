// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

// Converts the turn fraction at word(a0+8)+0x590 (in 1/60 units) into whole turns, truncating toward
// zero; stores the count at object+0x58E and leaves v0 and f0 holding it.
GT_FUNCTION(0x08940120u, func_08940120, Void, (Game &game, Ptr<Car> a0)) {
    const Ptr<CarState> object = a0->state;
    const float scaled = hot::psp_mul(object->f590, 60.0f);
    const float turns = scaled / std::bit_cast<float>(0x40C90FDBu);
    const s32 whole = trunc_w_s(turns);
    object->f58E = static_cast<u32>(whole);
}

GT_FUNCTION(0x08B28E04u, func_08B28E04, Float, (Game &, u32 a0, float f0, float f1)) {
    float result = 0.0f;
    float answer_3 = 0.0f;
    float answer_2 = 0.0f;
    float answer = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f2 = f0 / f1;
    const u32 next_a0 = a0 & (0xFFu);
    const bool negative = f0 < (0.0f);
    kept_f1 = std::bit_cast<float>(trunc_w_s(kept_f2));
    answer = static_cast<float>(static_cast<s32>(bits_of(kept_f1)));
    answer_2 = hot::psp_mul(f1, answer);
    answer_3 = f0 - answer_2; result = answer_3;
    if (next_a0 == 0u) return result;
    if (negative) return answer_3 + f1;
    return result;
}

// Stores a non-negative 16-bit value into a per-index halfword table at base+0x948 when index < 0x20; v0 = 1 when stored, else 0.
GT_FUNCTION(0x08B40B48u, func_08B40B48, Void, (Game &game, Ptr<Object_08B08450> a0, u32 a1, u32 a2)) {
    const u32 index = sext(a1, 16u);
    const u32 value = sext(a2, 16u);
    if (static_cast<s32>(index) < 0x20) {
        if (static_cast<s32>(value) >= 0) {
            a0->f948[index] = value;
        }
    }
}

} // namespace gt::game
