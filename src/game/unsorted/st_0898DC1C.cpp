// Structured rewrites of functions from 0898DC1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0898.hpp"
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
GT_FUNCTION(0x0898DC1Cu, func_0898DC1C, Void, (Game &game, Ptr<Object_0898D854> self, float limit)) {
    Frame frame(game, 0x30u);
    const float current = self->f4B8;
    if (0.0f < current) {
        const float target = static_cast<float>(signed_of(self->f4BC));
        self->f4B8 = current + (target - current) * 0.2f;
    }
    func_0898D9C0(game, pointer_cast<Object_0898D9C0>(self));
    const Ptr<Object_0898DC1C_global> global = word(game, 0x08CF68E8u);
    const float base = global->f68;
    const float scale = global->f24;
    const float unit = psp_mul(base + 14.0f, scale);
    const float offset = psp_mul(base, scale);
    float cursor = (limit - psp_mul(unit, static_cast<float>(signed_of(self->f4A8)))) +
                   psp_mul(unit, self->f4B8 + 1.0f) + offset;
    const u32 first = self->f220.f0;
    const u32 count = self->f224.f0;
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
            const u32 accumulate = self->f4C0;
            const float total = self->f4B8 + static_cast<float>(static_cast<s32>(value));
            const u32 entry = word(game, frame.at(0x0u));
            self->f4B8 = total;
            if (accumulate != 0u) self->f4BC = value + self->f4BC;
            cursor += psp_mul(unit, static_cast<float>(s8_at(game, self + entry + 0x428u)));
            func_0898D9E8(game, self, frame.at(0x0u), 0x80u, 1u);
        }
    } while (word(game, frame.at(0x0u)) != self->f224.f0);
}

} // namespace gt::game
