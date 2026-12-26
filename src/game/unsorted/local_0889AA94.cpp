// Functions that share the helpers of this file.
#include "gt/functions/0889.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x0889AA94u, func_0889AA94, Void, (Game &game, u32 self, u32 mode, float seconds)) {
    // Adds the duration (f12 seconds, in milliseconds) to the clock and tells the attached listeners.
    const float millis = hot::psp_mul(seconds, 1000.0f);
    const u32 clock = word(game, self + 0xB00u);
    const u32 owner = word(game, self + 0x20u);
    put(game, self + 0xB04u, mode);
    put_float(game, self + 0xAFCu, seconds);
    const u32 total = clock + static_cast<u32>(trunc_w_s(millis));
    put(game, self + 0xB00u, total);
    {
        Frame frame(game, 0x10u);
        if (owner != 0u) {
            const u32 listener = word(game, owner + 8u);
            if (listener != 0u) {
                const u32 target = word(game, listener + 0x68u);
                func_08AF8214(game, word(game, target), target, self);
            }
        }
    }
    const u32 extra = word(game, self + 0x68u);
    if (extra == 0u) return;
    const u32 target = word(game, extra + 0x68u);
    func_08AF8214(game, word(game, target), target, self);
}

GT_FUNCTION(0x08AC16E0u, func_08AC16E0, Word, (Game &game, u32 self, float f0)) {
    // Adds f12 (as 16-bit fixed point) to the accumulator and passes the step to every entry.
    const float scaled = hot::psp_mul(f0, 65535.0f);
    Frame frame(game, 0x20u);
    const u32 step = static_cast<u32>(trunc_w_s(scaled));
    const u32 sum = step + word(game, self + 0x40u);
    const u32 count = u16_at(game, self + 0x3Cu);
    put(game, self + 0x40u, sum);
    if (count == 0u) return sum;
    u32 index = 0u;
    u32 offset = 0u;
    do {
        const u32 entries = word(game, self + 0x38u);
        ++index;
        func_08AC2324(game, offset + entries, step);
        offset += 0x2Cu;
    } while (index < u16_at(game, self + 0x3Cu));
    return 0u;
}

GT_FUNCTION(0x08B595C8u, func_08B595C8, Word, (Game &game, u32 self)) {
    // Writes the two scissor/offset commands for the clamped, scaled view origin to the display list.
    const float e = float_at(game, self + 0x160u);
    const float d = float_at(game, self + 0x150u);
    const float c = float_at(game, self + 0x14Cu);
    const float f = float_at(game, self + 0x15Cu);
    const float x_delta = hot::psp_mul(d, e);
    float x = float_at(game, self + 0x158u);
    const float y_delta = hot::psp_mul(c, f);
    float y = float_at(game, self + 0x154u);
    x = x + x_delta;
    y = y + y_delta;
    const float scale = float_at(game, 0x08CB6208u);
    const u32 base_y = u16_at(game, self + 0xAEu);
    x = hot::psp_mul(x, scale);
    y = hot::psp_mul(y, scale);
    const u32 base_x = u16_at(game, self + 0xACu);
    const u32 list = word(game, self + 0x5Cu);
    const s32 ix = trunc_w_s(x);
    const s32 iy = trunc_w_s(y);
    const u32 second = static_cast<u32>(ix < 15 ? ix : 15) - 8u + base_y;
    const u32 first = static_cast<u32>(iy < 15 ? iy : 15) - 8u + base_x;
    put(game, list, 0x4C000000u | (first & 0xFFFFu));
    put(game, list + 4u, 0x4D000000u | (second & 0xFFFFu));
    put(game, self + 0x5Cu, list + 8u);
    return list + 8u;
}

} // namespace gt::game
