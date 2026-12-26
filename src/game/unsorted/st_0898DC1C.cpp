// Structured rewrites of functions from 0898DC1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0898.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Eases the float at +0x4B8 towards the integer at +0x4BC, lays out (0x0898D9C0) and walks the entries from +0x220 to
// +0x224 (0x0898D9E8), accumulating the value of each entry whose span is in range, up to the limit f12.
// v0: the entry count if there are none, the last span byte when past the limit, else self + the end index.
GT_FUNCTION(0x0898DC1Cu, func_0898DC1C, Void, (Game &game, u32 self, float limit)) {
    Frame frame(game, 0x30u);
    const float current = float_at(game, self + 0x4B8u);
    if (0.0f < current) {
        const float target = static_cast<float>(s32_at(game, self + 0x4BCu));
        put_float(game, self + 0x4B8u, current + (target - current) * 0.2f);
    }
    func_0898D9C0(game, self);
    const u32 global = word(game, 0x08CF68E8u);
    const float base = float_at(game, global + 0x68u);
    const float scale = float_at(game, global + 0x24u);
    const float unit = psp_mul(base + 14.0f, scale);
    const float offset = psp_mul(base, scale);
    float cursor = (limit - psp_mul(unit, static_cast<float>(s32_at(game, self + 0x4A8u)))) +
                   psp_mul(unit, float_at(game, self + 0x4B8u) + 1.0f) + offset;
    const u32 first = word(game, self + 0x220u);
    const u32 count = word(game, self + 0x224u);
    put(game, frame.at(0x0u), first);
    if (first == count) {
        return;
    }
    do {
        const u32 index = word(game, frame.at(0x0u));
        const s32 span = s8_at(game, self + index + 0x428u);
        const float width = psp_mul(unit, static_cast<float>(span));
        if (cursor <= -width) {
            cursor += width;
            func_0898D9E8(game, self, frame.at(0x0u), 0x80u, 1u);
        } else {
            if (limit <= cursor) {  // NaN goes on, as the unordered `c.le` does
                return;
            }
            func_08A4D738(game, word(game, 0x08CF68E8u), 0.0f, cursor);
            const u32 value = func_0898DB58(game, self, word(game, frame.at(0x0u)));
            const u32 accumulate = u8_at(game, self + 0x4C0u);
            const float total = float_at(game, self + 0x4B8u) + static_cast<float>(static_cast<s32>(value));
            const u32 entry = word(game, frame.at(0x0u));
            put_float(game, self + 0x4B8u, total);
            if (accumulate != 0u) put(game, self + 0x4BCu, value + word(game, self + 0x4BCu));
            cursor += psp_mul(unit, static_cast<float>(s8_at(game, self + entry + 0x428u)));
            func_0898D9E8(game, self, frame.at(0x0u), 0x80u, 1u);
        }
    } while (word(game, frame.at(0x0u)) != word(game, self + 0x224u));
}

} // namespace gt::game
