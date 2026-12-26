// Structured rewrites of functions from 089010EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = object, f12/f13/f14 = three floats; gets three angles from 0x089010A0(object, 0) (third/second, second/first, third/first)
// and returns in f0 -second/first when 0 < first, second < 0, third >= 0, else second/first when first < 0, second > 0, third <= 0, else 0.
GT_FUNCTION(0x089010ECu, func_089010EC, Float, (Game &game, u32 object, float first, float second, float third)) {
    Frame frame(game, 0x20u);
    const float ratio_first = func_089010A0(game, object, 0u, third, second);
    const float ratio_second = func_089010A0(game, object, 0u, second, first);
    const float ratio_third = func_089010A0(game, object, 0u, third, first);
    float ratio = 0.0f;
    if (0.0f < ratio_first && ratio_second < 0.0f && 0.0f <= ratio_third) ratio = -ratio_second / ratio_first;
    else if (ratio_first < 0.0f && 0.0f < ratio_second && ratio_third <= 0.0f) ratio = ratio_second / ratio_first;
    return ratio;
}

// a0 = object, a1 = delta: adds delta to the nonzero fields +0x14, +0x1C, +0x24 and +0xC, then calls 0x088FB578(field +0x14, delta)
// word(+0x10) times when that count is positive. v0 is the last field value checked or the call's last result.
GT_FUNCTION(0x08901498u, func_08901498, Void, (Game &game, u32 object, u32 delta)) {
    Frame frame(game, 0x10u);
    u32 value = word(game, object + 0x14u);
    if (value != 0u) put(game, object + 0x14u, value + delta);
    value = word(game, object + 0x1Cu);
    if (value != 0u) put(game, object + 0x1Cu, value + delta);
    value = word(game, object + 0x24u);
    if (value != 0u) put(game, object + 0x24u, value + delta);
    value = word(game, object + 0x0Cu);
    if (value != 0u) put(game, object + 0x0Cu, value + delta);
    const s32 count = s32_at(game, object + 0x10u);
    if (count <= 0) {
        return;
    }
    s32 done = 0;
    do {
        func_088FB578(game, word(game, object + 0x14u), delta);
        ++done;
        // the loop test's slt result stays in v0 after the last call
    } while (done < s32_at(game, object + 0x10u));
}

} // namespace gt::game
