// Structured rewrites of functions from 0894DCF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When `index` is inside the table (count at +8) and its entry has a non-zero word at +4: passes `first` and `second` to the
// entry's object through 0x08941D74 and `first` through 0x08942548. Returns 1 when it did, 0 otherwise.
GT_FUNCTION(0x0894DCF8u, func_0894DCF8, Word, (Game &game, u32 table, u32 index, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    if (signed_of(index) >= s32_at(game, table + 8u)) {
        return 0u;
    }
    const u32 entry = func_0894CF40(game, table, index);
    if (word(game, entry + 4u) == 0u) {
        return 0u;
    }
    const u32 block = func_0894CFF8(game, table, index);
    const u32 target = word(game, block + 0xCu);
    func_08941D74(game, target, second, first);
    func_08942548(game, target, first);
    return 1u;
}

// For the four indices of `object`, sets the float at +0x1C of the record from 0x089554A8: the source's +0x40 when the record's
// byte +0x21 is set, else a strength from the source's angle (+0x24) and slip (+0x3C), scaled by the byte at 0x08CDE66F.
GT_FUNCTION(0x0894E738u, func_0894E738, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const float pi = float_of(0x40490FDBu);
    const float half_pi = float_of(0x3FC90FDBu);
    const float per_step = float_of(0x3E8E38E4u);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 source = func_08955300(game, object, index);
        const u32 record = func_089554A8(game, object, index);
        const u32 fixed = u8_at(game, record + 0x21u);
        if (fixed != 0u) {
            put_float(game, record + 0x1Cu, float_at(game, source + 0x40u));
            continue;
        }
        float angle = float_at(game, source + 0x24u);
        if (angle < 0.0f) angle = -angle;
        if (half_pi < angle) angle = pi - angle;
        const float turn = angle / half_pi;
        const u32 level = u8_at(game, 0x08CDE66Fu);
        const float slip = float_at(game, source + 0x3Cu);
        const float gain = static_cast<float>(signed_of(level)) * per_step;
        const float length = func_08B49D7C(game, turn * turn + slip * slip);
        put_float(game, record + 0x1Cu, psp_mul(gain, length));
    }
}

// Clears the two flag bytes at `flags`, then sets them according to `kind` (0 to 11): byte 1 for kinds 0 and 7, both for
// kinds 2-6 and 8-11, byte 0 for kind 1.
GT_FUNCTION(0x08950714u, func_08950714, Void, (Game &game, u32 kind, u32 flags)) {
    const u32 bit = 1u << (kind & 31u);
    put8(game, flags, 0u);
    put8(game, flags + 1u, 0u);
    if (kind >= 0xCu) return;
    if ((bit & 0x81u) != 0u) {
        put8(game, flags + 1u, 1u);
        return;
    }
    if ((bit & 0xF7Cu) != 0u) {
        put8(game, flags + 1u, 1u);
        put8(game, flags, 1u);
    } else if ((bit & 2u) != 0u) {
        put8(game, flags, 1u);
    }
}

// Fills the gear table `out` from the setup `car` (gear count at +0x10, wheel radius-like floats at +0x80): for gears 0..count
// a limit (+4), a ratio (+0x18) and both converted to speeds (+0x2C, +0x54); `final_drive` +0xCC serves the first and last.
GT_FUNCTION(0x089511BCu, func_089511BC, Void, (Game &game, u32 car, u32 final_drive, u32 out)) {
    const s32 count = signed_of(u8_at(game, car + 0x10u));
    put(game, out, static_cast<u32>(count));
    const float scale = float_of(0x3DD67750u);
    for (s32 gear = 0; gear <= count; ++gear) {
        const u32 step = static_cast<u32>(gear);
        float limit = 1000.0f;
        u32 limit_bits = 0x3E8u;
        if (step >= 2u) {
            limit_bits = u16_at(game, car + step * 2u + 0x44u);
            limit = static_cast<float>(signed_of(limit_bits));
        }
        put16(game, out + step * 2u + 4u, limit_bits);
        float scaled = limit * scale;
        if (gear == 0) scaled = -scaled;
        put_float(game, out + step * 4u + 0x2Cu, scaled / float_at(game, car + step * 4u + 0x80u));
        u32 ratio;
        if (gear != 0 && gear != count) {
            ratio = u16_at(game, car + step * 2u + 0x36u);
        } else {
            ratio = u16_at(game, final_drive + 0xCCu);
        }
        put16(game, out + step * 2u + 0x18u, ratio);
        float converted = static_cast<float>(signed_of(ratio)) * scale;
        if (gear == 0) converted = -converted;
        put_float(game, out + step * 4u + 0x54u, converted / float_at(game, car + step * 4u + 0x80u));
    }
}

// Per-frame decisions on the state block self->+8 (+0x5EC and +0x530 are two factors in 0..1, +0x510/+0x511 two flags) using
// the input block self->+0xC. `mode` 3 releases, `allow_flag` lets byte +0x510 be set, `force_zero` clears +0x5EC.
GT_FUNCTION(0x089525ECu, func_089525EC, Void, (Game &game, u32 self, u32 mode, u32 a2, u32 a3)) {
    const u32 allow_flag = a2 & 0xFFu;
    const u32 force_zero = a3 & 0xFFu;
    Frame frame(game, 0x40u);
    const float limit = float_of(0x3E8E38E4u);
    const u32 input = word(game, self + 0xCu);
    const u32 kind = u8_at(game, input + 0x281u);
    const u32 state = word(game, self + 8u);
    if (kind == 4u) {
        const u32 held = u8_at(game, state + 0xDu);
        if (held != 0u) put(game, state + 0x530u, 0u);
        put_float(game, state + 0x5ECu, 1.0f);
        return;
    }
    const u32 sensor = input + 0x270u;
    if (func_0893EB40(game, sensor) != 0u) {
        const u32 held = u8_at(game, state + 0xDu);
        if (held != 0u) {
            put(game, state + 0x5ECu, 0u);
        } else {
            const u32 engaged = u8_at(game, state + 0x5F9u);
            const float reading = float_at(game, state + 0x538u);
            if (engaged == 0u) {
                put(game, state + 0x5ECu, 0u);
                if (reading < 0.1f) put_float(game, state + 0x5ECu, 1.0f);
            } else {
                put_float(game, state + 0x5ECu, 1.0f);
                if (0.1f < reading) {
                    const float lean = float_at(game, state + 0x6C4u);
                    if (lean < limit && -limit < lean) put(game, state + 0x5ECu, 0u);
                }
            }
        }
        if (float_at(game, state + 0x5ECu) == 0.0f) return;
        const u32 reversed = u8_at(game, state + 0x5F8u);
        float lean = float_at(game, state + 0x6C4u);
        if (reversed == 0u) lean = -lean;
        if (-limit <= lean) {
            const float amount = float_at(game, state + 0x530u);
            put_float(game, state + 0x530u, func_089401AC(game, amount, lean));
        }
        if (allow_flag == 0u) return;
        if (float_at(game, state + 0x6C4u) < -limit) put8(game, state + 0x510u, 1u);
        return;
    }

    const u32 current = word(game, self + 8u);
    const u32 paused = u8_at(game, current + 0xDu);
    const u32 controls = word(game, self + 0xCu);
    if (paused != 0u) {
        put(game, current + 0x5ECu, 0u);
    } else if (mode == 3u) {
        const float reading = float_at(game, current + 0x538u);
        put(game, current + 0x538u, 0u);
        const float rest = 1.0f - reading;
        put_float(game, current + 0x5ECu, rest);
        if (!(rest == 0.0f)) {
            put8(game, current + 0x510u, 0u);
            put8(game, current + 0x511u, 0u);
        }
    } else if (force_zero != 0u) {
        put(game, current + 0x5ECu, 0u);
    } else {
        const u32 wheel = controls + 0x270u;
        bool cut = false;
        if (u8_at(game, controls + 0x272u) == 1u && func_0895BBC4(game, wheel) == 0u) {
            cut = !(float_at(game, current + 0x53Cu) <= 0.8f);
        }
        if (!cut && func_08950770(game, wheel) != 0u && !(float_at(game, current + 0x53Cu) <= 0.1f)) {
            const float along = float_at(game, current + 0x6C4u);
            const float across = float_at(game, current + 0x6C8u);
            const float speed = func_08B49D7C(game, along * along + across * across);
            cut = !(limit <= speed);
        }
        if (cut) {
            put(game, current + 0x5ECu, 0u);
        } else if (u8_at(game, current + 0x5F9u) != 0u) {
            put_float(game, current + 0x5ECu, 1.0f);
            const s32 threshold = signed_of(u16_at(game, controls + 0x23Eu));
            if (s16_at(game, current + 0x58Eu) < threshold) put(game, current + 0x5ECu, 0u);
        } else {
            put(game, current + 0x5ECu, 0u);
            const u32 wheel_kind = u8_at(game, controls + 0x272u);
            float pressure = float_at(game, current + 0x538u);
            if (wheel_kind == 1u) {
                const float other = float_at(game, current + 0x53Cu);
                if (pressure < other) pressure = other;
            }
            if (pressure < 0.25f) put_float(game, current + 0x5ECu, 1.0f);
        }
    }

    if (func_08950770(game, sensor) == 0u) return;
    if (!(float_at(game, state + 0x53Cu) < 0.1f)) {
        const float along = float_at(game, state + 0x6C4u);
        const float across = float_at(game, state + 0x6C8u);
        const float speed = func_08B49D7C(game, along * along + across * across);
        if (!(limit <= speed)) return;
    }
    const float front = float_at(game, state + 0x580u);
    const float rear = float_at(game, state + 0x57Cu);
    const u32 threshold = u16_at(game, input + 0x23Eu);
    const s32 revs = s16_at(game, state + 0x58Eu);
    const float share = front / (rear + front);
    const float margin = (static_cast<float>(signed_of(threshold)) + 500.0f - static_cast<float>(revs)) * 0.0005f;
    float target = margin + share;
    if (target < 0.0f) {
        target = 0.0f;
    } else if (1.0f < target) {
        target = 1.0f;
    }
    if (float_at(game, state + 0x530u) < target) put_float(game, state + 0x530u, target);
    if (allow_flag == 0u) return;
    const u32 reversed = u8_at(game, state + 0x5F8u);
    if (reversed == 0u) put8(game, state + 0x510u, 1u);
}

// Resets the record that 0x08959180 gives for (`self`, `index`), then tail-calls 0x0895A0D8 with the block of 0x0894CFF8, the
// record's +4 and the value of 0x08958D40(self).
GT_FUNCTION(0x08958E98u, func_08958E98, Void, (Game &game, u32 self, u32 index)) {
    u32 block, record, setting;
    {
        Frame frame(game, 0x20u);
        record = func_08959180(game, self, index);
        block = func_0894CFF8(game, self, index);
        put8(game, record + 0x74u, 1u);
        put(game, record + 0x3Cu, 0xFFFFFFFFu);
        put(game, record, 0xFFFFFFFFu);
        put(game, record + 0x9Cu, 0xFFFFFFFFu);
        put8(game, record + 0x78u, 0u);
        setting = func_08958D40(game, self);
    }
    func_0895A0D8(game, block, record + 4u, setting);
}

// For (`self`, `index`): when the kind byte of the 0x0894CFF8 block is 4, runs 0x0895A004 unless the record has byte +0x76 set
// and word +0 equal to -1. Then tail-calls 0x089593B8 with the record from 0x08959180.
GT_FUNCTION(0x0895A050u, func_0895A050, Void, (Game &game, u32 self, u32 index)) {
    u32 record;
    bool skipped = false;
    {
        Frame frame(game, 0x10u);
        record = func_08959180(game, self, index);
        const u32 block = func_0894CFF8(game, self, index);
        const s32 kind = s8_at(game, word(game, block + 8u) + 3u);
        if (kind == 4) {
            const u32 marked = u8_at(game, record + 0x76u);
            if (marked != 0u) {
                skipped = word(game, record) == 0xFFFFFFFFu;
            }
            if (!skipped) func_0895A004(game, self, index);
        }
    }
    if (skipped) {
        func_089593B8(game, record);
    } else {
        func_089593B8(game, record);
    }
}

} // namespace gt::game
