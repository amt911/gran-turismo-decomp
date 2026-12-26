// Structured rewrites of functions from 088676F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, unused, list, counter, voices, skip): per-item voice weights of a sound mixer update; moves each voice float toward
// the item's clamped weight, bumps *voices and starts new voices (0x088DA588/0x08892F74/0x08892FE4/0x088A3BD0) while they last.
GT_FUNCTION(0x088676F0u, func_088676F0, Void, (Game &game, u32 self, u32, u32 list, u32 counter, u32 voices, u32 skip)) {
    Frame frame(game, 0xD0u);
    put(game, frame.at(0x84u), voices);
    put(game, frame.at(0x88u), skip);
    const u32 base = func_08893788(game, self + 0x600u);
    u32 begin = word(game, list);
    const u32 end = word(game, list + 4u);
    put(game, frame.at(0x80u), end);
    if (end == begin) return;
    s32 processed = 0;
    for (u32 item = begin; item != end; item += 8u) {
        const s32 remaining = (signed_of(end - begin) >> 3) - processed;
        const float value = float_at(game, item);
        const u32 payload = word(game, item + 4u);
        float weight = (std::fabs(value) - 100.0f) * -0.01f + 1.0f;
        if (weight < 0.0f) {
            weight = 0.0f;
        } else if (weight > 1.0f) {
            weight = 1.0f;
        }
        if (remaining >= 2) weight *= 0.4f;
        if (remaining >= 4) weight = 0.0f;
        const u32 voice = self + payload * 4u;
        const float current = float_at(game, voice + 0x4260u);
        put_float(game, voice + 0x4260u, current + (weight - current) * 0.08f);
        put(game, voices, word(game, voices) + 1u);
        const float level = float_at(game, voice + 0x4260u);
        ++processed;
        if (level <= 0.0f) continue;
        if (s32_at(game, counter) >= 6) continue;
        if (remaining >= 5) continue;
        const u32 object = func_088DA588(game, word(game, self + 0x5ACu), payload);
        if (object == 0u) continue;
        const u32 slot = word(game, counter);
        put_float(game, base + slot * 4u + 0x22C4u, float_at(game, voice + 0x4260u));
        put(game, base + slot * 4u + 0x22F4u, payload);
        const u32 opening = call_virtual(game, object, 0x50u, {object}).v0;
        func_08892F74(game, base, word(game, counter), opening);
        const u32 closing = call_virtual(game, object, 0x54u, {object}).v0;
        func_08892FE4(game, base, word(game, counter), closing);
        const u32 record = func_088DCD28(game, word(game, self + 0x5ACu), payload);
        if (record != 0u && payload != skip) {
            func_088A3BD0(game, record, frame.at(0u), frame.at(0x40u));
            const u32 index = word(game, counter);
            put_float(game, base + index * 4u + 0x2644u, float_at(game, frame.at(0x18u)));
            put_float(game, base + index * 4u + 0x265Cu, float_at(game, frame.at(0x1Cu)));
            put_float(game, base + index * 4u + 0x2674u, float_at(game, frame.at(0x14u)));
            put(game, counter, index + 1u);
        } else {
            const u32 index = word(game, counter);
            put(game, base + index * 4u + 0x2644u, 0u);
            put(game, base + index * 4u + 0x265Cu, 0u);
            put(game, base + index * 4u + 0x2674u, 0u);
        }
    }
}

// Resets `self` (a0): sets the vtable 0x08CBFA98, calls 0x088740A8(self[0xC]), calls virtual slot 0 with
// (object, self[0xC]) for the object at self[0x10] and clears both fields, then sets the vtable 0x08CBF428.
GT_FUNCTION(0x088742C8u, func_088742C8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    put(game, self, 0x08CBFA98u);
    func_088740A8(game, word(game, self + 0xCu));
    const u32 object = word(game, self + 0x10u);
    if (object != 0u) {
        call_virtual(game, object, 0u, {object, word(game, self + 0xCu)});
        put(game, self + 0xCu, 0u);
        put(game, self + 0x10u, 0u);
    }
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

} // namespace gt::game
