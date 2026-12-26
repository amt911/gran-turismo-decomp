// Functions that share the helpers of this file.
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// A square that keeps the sign of a NaN: the host would otherwise fold (-q) * (-q) into q * q.
inline float nan_keeping_square(float a) { return std::isnan(a) ? a + a : psp_mul(a, a); }
// The FPU's add with a fixed NaN: when both are NaN the first one stays, whichever order the host adds them in.
inline float first_nan_add(float a, float b) { return std::isnan(a) ? a + a : a + b; }

} // namespace

// Camera-style follower: looks `key` up in *(holder) and updates the `result` block (state byte, heading pair, direction, counters)
// from the found object and from the watcher at holder + 4. With no object it hands `result` to 0x088F0FBC.
GT_FUNCTION(0x088F1588u, func_088F1588, Void, (Game &game, u32 result, u32 holder, u32 key)) {
    Frame frame(game, 0x40u);
    const u32 object = func_088DCD90(game, word(game, holder), key);
    if (object == 0u) {
        func_088F0FBC(game, result);
        return;
    }
    const u32 value = func_088DF13C(game, word(game, holder), key);
    put_float(game, result, float_at(game, value));
    const s32 elements = static_cast<s32>(call_virtual(game, object, 0x8Cu, {object}).v0);
    u32 answered = 0u;
    if (elements > 0) {
        s32 index = 0;
        do {
            const u32 answer = call_virtual(game, object, 0x90u, {object, static_cast<u32>(index)}).v0;
            ++index;
            answered += answer != 0u ? 1u : 0u;
        } while (static_cast<u32>(elements) != static_cast<u32>(index));
    }
    bool alive = false;
    if (elements > 0 && static_cast<s32>(answered) == elements) alive = func_088EF924(game, word(game, holder + 0x18u)) == 0u;
    const s32 state = s8_at(game, result + 0x3Au);
    if (state == 1) {
        put8(game, result + 0x3Au, alive ? 2u : 0xFFFFFFFFu);
    } else if (state == 2) {
        if (!alive) put8(game, result + 0x3Au, 0xFFFFFFFFu);
    } else if (state == -1) {
        put8(game, result + 0x3Au, alive ? 1u : 0u);
    } else if (alive) {
        put8(game, result + 0x3Au, 1u);
    }
    const u32 first = call_virtual(game, object, 0x3Cu, {object}).v0;
    const float heading = float_at(game, first);
    const u32 second = call_virtual(game, object, 0x3Cu, {object}).v0;
    put_float(game, result + 4u, float_at(game, second + 4u));
    const float turn = func_08B499B8(game, heading);
    const float side = -turn;
    // 0x08B498AC writes the pair at +8 / +0xC, read back after the call.
    func_08B498AC(game, result + 8u, result + 0xCu, float_at(game, result + 4u));
    const float cosine = float_at(game, result + 0xCu);
    const float sine = float_at(game, result + 8u);
    const float scaled_cos = psp_mul(turn, cosine);
    const float scaled_sin = psp_mul(sine, side);
    put_float(game, result + 0xCu, scaled_cos);
    put_float(game, result + 8u, scaled_sin);
    func_088A444C(game, frame.at(0u), object);
    const float up = -float_at(game, frame.at(8u));
    const float x = float_at(game, frame.at(0u));
    const float z = float_at(game, frame.at(4u));
    const float length = first_nan_add(first_nan_add(psp_mul(x, x), nan_keeping_square(up)), psp_mul(z, z));
    put_float(game, result + 0x10u, x);
    put_float(game, result + 0x14u, up);
    put_float(game, result + 0x18u, func_08B49D7C(game, length));
    func_088A4630(game, object);
    const u32 watcher = word(game, holder + 4u);
    const float asked = call_virtual(game, watcher, 0x14u, {watcher}).f0;
    const float position = float_at(game, result);  // read before the 0x18 query runs
    if (call_virtual(game, watcher, 0x18u, {watcher, 6u}).v0 != 0u) {
        func_088C50B8(game, frame.at(0u), watcher, 6u);
        const u32 start = static_cast<u32>(s16_at(game, result + 0x1Cu));
        const u32 slot = func_088C50D4(game, frame.at(0u), start, position, asked);
        const u32 narrowed = static_cast<u32>(static_cast<s32>(static_cast<s16>(slot)));
        put16(game, result + 0x1Cu, narrowed);
        u32 index = narrowed - 1u;
        if (static_cast<s32>(index) < 0) index = word(game, frame.at(0u)) - 1u;
        put_float(game, result + 0x20u, func_088F1000(game, index, watcher, 6u, position));
    }
    const u32 fade = u8_at(game, result + 0x36u);
    if (fade != 0u) {
        const u32 next = (fade - 1u) & 0xFFu;
        put8(game, result + 0x36u, next);
        if (next == 0u) {
            put16(game, result + 0x34u, 0xFFFFFFFFu);
            put16(game, result + 0x32u, 0u);
            put16(game, result + 0x30u, 0u);
        }
    }
    const u32 blink = u8_at(game, result + 0x37u);
    if (blink != 0u) {
        const u32 next = (blink - 1u) & 0xFFu;
        put8(game, result + 0x37u, next);
        if (next == 0u) {
            put16(game, result + 0x38u, 0u);
        } else {
            put16(game, result + 0x38u, u16_at(game, result + 0x38u) + 1u);
        }
    }
    const u32 countdown = u8_at(game, result + 0x3Cu);
    if (countdown != 0u) put8(game, result + 0x3Cu, countdown - 1u);
}

} // namespace gt::game
