// Structured rewrites of functions from 0894DCF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894DCF8 {

using namespace gt::game::structured;

// When `index` is inside the table (count at +8) and its entry has a non-zero word at +4: passes `first` and `second` to the
// entry's object through 0x08941D74 and `first` through 0x08942548. Returns 1 when it did, 0 otherwise.
void func_0894DCF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(index) >= s32_at(rt, table + 8u)) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x0894CF40u, {table, index});
    if (word(rt, entry + 4u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 block = call(rt, ctx, 0x0894CFF8u, {table, index});
    const u32 target = word(rt, block + 0xCu);
    call(rt, ctx, 0x08941D74u, {target, second, first, 0u});
    call(rt, ctx, 0x08942548u, {target, first, 0u});
    give(ctx, 1u);
}

// For the four indices of `object`, sets the float at +0x1C of the record from 0x089554A8: the source's +0x40 when the record's
// byte +0x21 is set, else a strength from the source's angle (+0x24) and slip (+0x3C), scaled by the byte at 0x08CDE66F.
void func_0894E738(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const float pi = float_of(0x40490FDBu);
    const float half_pi = float_of(0x3FC90FDBu);
    const float per_step = float_of(0x3E8E38E4u);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 source = call(rt, ctx, 0x08955300u, {object, index});
        const u32 record = call(rt, ctx, 0x089554A8u, {object, index});
        const u32 fixed = u8_at(rt, record + 0x21u);
        give(ctx, fixed);
        if (fixed != 0u) {
            put_float(rt, record + 0x1Cu, float_at(rt, source + 0x40u));
            continue;
        }
        float angle = float_at(rt, source + 0x24u);
        if (angle < 0.0f) angle = -angle;
        if (half_pi < angle) angle = pi - angle;
        const float turn = angle / half_pi;
        const u32 level = u8_at(rt, 0x08CDE66Fu);
        const float slip = float_at(rt, source + 0x3Cu);
        const float gain = static_cast<float>(signed_of(level)) * per_step;
        give(ctx, level);
        const float length = call_float(rt, ctx, 0x08B49D7Cu, {}, {turn * turn + slip * slip});
        put_float(rt, record + 0x1Cu, psp_mul(gain, length));
    }
}

// Clears the two flag bytes at `flags`, then sets them according to `kind` (0 to 11): byte 1 for kinds 0 and 7, both for
// kinds 2-6 and 8-11, byte 0 for kind 1.
void func_08950714(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 0);
    const u32 flags = argument(ctx, 1);
    const u32 bit = 1u << (kind & 31u);
    put8(rt, flags, 0u);
    put8(rt, flags + 1u, 0u);
    give(ctx, bit);
    if (kind >= 0xCu) return;
    if ((bit & 0x81u) != 0u) {
        put8(rt, flags + 1u, 1u);
        return;
    }
    give(ctx, bit & 2u);
    if ((bit & 0xF7Cu) != 0u) {
        put8(rt, flags + 1u, 1u);
        put8(rt, flags, 1u);
    } else if ((bit & 2u) != 0u) {
        put8(rt, flags, 1u);
    }
}

// Fills the gear table `out` from the setup `car` (gear count at +0x10, wheel radius-like floats at +0x80): for gears 0..count
// a limit (+4), a ratio (+0x18) and both converted to speeds (+0x2C, +0x54); `final_drive` +0xCC serves the first and last.
void func_089511BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 car = argument(ctx, 0);
    const u32 final_drive = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    const s32 count = signed_of(u8_at(rt, car + 0x10u));
    put(rt, out, static_cast<u32>(count));
    const float scale = float_of(0x3DD67750u);
    for (s32 gear = 0; gear <= count; ++gear) {
        const u32 step = static_cast<u32>(gear);
        float limit = 1000.0f;
        u32 limit_bits = 0x3E8u;
        if (step >= 2u) {
            limit_bits = u16_at(rt, car + step * 2u + 0x44u);
            limit = static_cast<float>(signed_of(limit_bits));
        }
        put16(rt, out + step * 2u + 4u, limit_bits);
        float scaled = limit * scale;
        if (gear == 0) scaled = -scaled;
        put_float(rt, out + step * 4u + 0x2Cu, scaled / float_at(rt, car + step * 4u + 0x80u));
        u32 ratio;
        if (gear != 0 && gear != count) {
            ratio = u16_at(rt, car + step * 2u + 0x36u);
        } else {
            ratio = u16_at(rt, final_drive + 0xCCu);
        }
        put16(rt, out + step * 2u + 0x18u, ratio);
        float converted = static_cast<float>(signed_of(ratio)) * scale;
        if (gear == 0) converted = -converted;
        put_float(rt, out + step * 4u + 0x54u, converted / float_at(rt, car + step * 4u + 0x80u));
    }
    give(ctx, 1u);
}

// Per-frame decisions on the state block self->+8 (+0x5EC and +0x530 are two factors in 0..1, +0x510/+0x511 two flags) using
// the input block self->+0xC. `mode` 3 releases, `allow_flag` lets byte +0x510 be set, `force_zero` clears +0x5EC.
void func_089525EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 allow_flag = argument(ctx, 2) & 0xFFu;
    const u32 force_zero = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const float limit = float_of(0x3E8E38E4u);
    const u32 input = word(rt, self + 0xCu);
    const u32 kind = u8_at(rt, input + 0x281u);
    const u32 state = word(rt, self + 8u);
    if (kind == 4u) {
        const u32 held = u8_at(rt, state + 0xDu);
        give(ctx, held);
        if (held != 0u) put(rt, state + 0x530u, 0u);
        put_float(rt, state + 0x5ECu, 1.0f);
        return;
    }
    const u32 sensor = input + 0x270u;
    if (call(rt, ctx, 0x0893EB40u, {sensor}) != 0u) {
        const u32 held = u8_at(rt, state + 0xDu);
        give(ctx, held);
        if (held != 0u) {
            put(rt, state + 0x5ECu, 0u);
        } else {
            const u32 engaged = u8_at(rt, state + 0x5F9u);
            give(ctx, engaged);
            const float reading = float_at(rt, state + 0x538u);
            if (engaged == 0u) {
                put(rt, state + 0x5ECu, 0u);
                if (reading < 0.1f) put_float(rt, state + 0x5ECu, 1.0f);
            } else {
                put_float(rt, state + 0x5ECu, 1.0f);
                if (0.1f < reading) {
                    const float lean = float_at(rt, state + 0x6C4u);
                    if (lean < limit && -limit < lean) put(rt, state + 0x5ECu, 0u);
                }
            }
        }
        if (float_at(rt, state + 0x5ECu) == 0.0f) return;
        const u32 reversed = u8_at(rt, state + 0x5F8u);
        give(ctx, reversed);
        float lean = float_at(rt, state + 0x6C4u);
        if (reversed == 0u) lean = -lean;
        if (-limit <= lean) {
            const float amount = float_at(rt, state + 0x530u);
            put_float(rt, state + 0x530u, call_float(rt, ctx, 0x089401ACu, {state}, {amount, lean}));
        }
        if (allow_flag == 0u) return;
        give(ctx, 1u);
        if (float_at(rt, state + 0x6C4u) < -limit) put8(rt, state + 0x510u, 1u);
        return;
    }

    const u32 current = word(rt, self + 8u);
    const u32 paused = u8_at(rt, current + 0xDu);
    const u32 controls = word(rt, self + 0xCu);
    give(ctx, paused);
    if (paused != 0u) {
        put(rt, current + 0x5ECu, 0u);
    } else if (mode == 3u) {
        const float reading = float_at(rt, current + 0x538u);
        put(rt, current + 0x538u, 0u);
        const float rest = 1.0f - reading;
        put_float(rt, current + 0x5ECu, rest);
        if (!(rest == 0.0f)) {
            put8(rt, current + 0x510u, 0u);
            put8(rt, current + 0x511u, 0u);
        }
    } else if (force_zero != 0u) {
        put(rt, current + 0x5ECu, 0u);
    } else {
        const u32 wheel = controls + 0x270u;
        bool cut = false;
        if (u8_at(rt, controls + 0x272u) == 1u && call(rt, ctx, 0x0895BBC4u, {wheel}) == 0u) {
            cut = !(float_at(rt, current + 0x53Cu) <= 0.8f);
        }
        if (!cut && call(rt, ctx, 0x08950770u, {wheel}) != 0u && !(float_at(rt, current + 0x53Cu) <= 0.1f)) {
            const float along = float_at(rt, current + 0x6C4u);
            const float across = float_at(rt, current + 0x6C8u);
            const float speed = call_float(rt, ctx, 0x08B49D7Cu, {}, {along * along + across * across});
            cut = !(limit <= speed);
        }
        if (cut) {
            put(rt, current + 0x5ECu, 0u);
        } else if (u8_at(rt, current + 0x5F9u) != 0u) {
            put_float(rt, current + 0x5ECu, 1.0f);
            const s32 threshold = signed_of(u16_at(rt, controls + 0x23Eu));
            if (s16_at(rt, current + 0x58Eu) < threshold) put(rt, current + 0x5ECu, 0u);
        } else {
            put(rt, current + 0x5ECu, 0u);
            const u32 wheel_kind = u8_at(rt, controls + 0x272u);
            float pressure = float_at(rt, current + 0x538u);
            if (wheel_kind == 1u) {
                const float other = float_at(rt, current + 0x53Cu);
                if (pressure < other) pressure = other;
            }
            if (pressure < 0.25f) put_float(rt, current + 0x5ECu, 1.0f);
        }
    }

    if (call(rt, ctx, 0x08950770u, {sensor}) == 0u) return;
    if (!(float_at(rt, state + 0x53Cu) < 0.1f)) {
        const float along = float_at(rt, state + 0x6C4u);
        const float across = float_at(rt, state + 0x6C8u);
        const float speed = call_float(rt, ctx, 0x08B49D7Cu, {}, {along * along + across * across});
        if (!(limit <= speed)) return;
    }
    const float front = float_at(rt, state + 0x580u);
    const float rear = float_at(rt, state + 0x57Cu);
    const u32 threshold = u16_at(rt, input + 0x23Eu);
    const s32 revs = s16_at(rt, state + 0x58Eu);
    give(ctx, static_cast<u32>(revs));
    const float share = front / (rear + front);
    const float margin = (static_cast<float>(signed_of(threshold)) + 500.0f - static_cast<float>(revs)) * 0.0005f;
    float target = margin + share;
    if (target < 0.0f) {
        target = 0.0f;
    } else if (1.0f < target) {
        target = 1.0f;
    }
    if (float_at(rt, state + 0x530u) < target) put_float(rt, state + 0x530u, target);
    if (allow_flag == 0u) return;
    const u32 reversed = u8_at(rt, state + 0x5F8u);
    give(ctx, 1u);
    if (reversed == 0u) put8(rt, state + 0x510u, 1u);
}

// For the four wheels of `object`, writes a float pair into the block from 0x08955300: the size pair (+0x28/+0x2C of the data at
// +8) scaled by the axle's factor, mirrored for even wheels, then moved by the offset pair (+0x1C/+0x20), added in front.
void func_0895469C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    for (u32 wheel = 0u; wheel != 4u; ++wheel) {
        const u32 point = call(rt, ctx, 0x08955300u, {object, wheel});
        const u32 axle = table + (wheel >> 1) * 4u;
        const float width = float_at(rt, axle + 0x28u);
        float x = float_at(rt, data + 0x28u) * width;
        float y = width * float_at(rt, data + 0x2Cu);
        if ((wheel & 1u) == 0u) {
            x = -x;
            y = -y;
        }
        put_float(rt, point, x);
        put_float(rt, point + 4u, y);
        const float reach = float_at(rt, axle + 0x10u);
        const float shift_x = float_at(rt, data + 0x1Cu) * reach;
        const float shift_y = reach * float_at(rt, data + 0x20u);
        const float old_x = float_at(rt, point);
        const float old_y = float_at(rt, point + 4u);
        if (wheel < 2u) {
            put_float(rt, point, shift_x + old_x);
            put_float(rt, point + 4u, shift_y + old_y);
        } else {
            put_float(rt, point, old_x - shift_x);
            put_float(rt, point + 4u, old_y - shift_y);
        }
    }
    give(ctx, table + 4u);
}

// Adds `sample` to the ring of 12 words at +0x2C of `object` (position +0x5C, negative while still filling) and stores at +0x24
// three times the sum divided by the number of samples, plus 25 per sample, minus 25.
void func_08958C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 sample = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    s32 position = s32_at(rt, object + 0x5Cu);
    u32 sum = 0u;
    s32 samples;
    u32 base;
    if (position < 0) {
        samples = position + 12;
        put(rt, object + static_cast<u32>(samples) * 4u + 0x2Cu, sample);
        for (s32 i = 0; i < samples; ++i) sum += word(rt, object + static_cast<u32>(i) * 4u + 0x30u);
        base = static_cast<u32>(samples) * 25u;
        ++position;
        put(rt, object + 0x5Cu, static_cast<u32>(position));
    } else {
        put(rt, object + static_cast<u32>(position) * 4u + 0x2Cu, sample);
        for (u32 i = 0u; i != 12u; ++i) sum += word(rt, object + i * 4u + 0x2Cu);
        ++position;
        put(rt, object + 0x5Cu, static_cast<u32>(position));
        if (position >= 12) put(rt, object + 0x5Cu, 0u);
        samples = 12;
        base = 300u;
    }
    const u64 tripled = static_cast<u64>(sum) * 3u;
    const u32 average = call(rt, ctx, 0x08B702B4u,
                             {static_cast<u32>(tripled), static_cast<u32>(tripled >> 32), static_cast<u32>(samples),
                              static_cast<u32>(samples >> 31)});
    const u32 result = base + average - 25u;
    put(rt, object + 0x24u, result);
    give(ctx, result);
}

// Resets the record that 0x08959180 gives for (`self`, `index`), then tail-calls 0x0895A0D8 with the block of 0x0894CFF8, the
// record's +4 and the value of 0x08958D40(self).
void func_08958E98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 block, record, setting;
    {
        GuestFrame frame(ctx, 0x20u);
        record = call(rt, ctx, 0x08959180u, {self, index});
        block = call(rt, ctx, 0x0894CFF8u, {self, index});
        put8(rt, record + 0x74u, 1u);
        put(rt, record + 0x3Cu, 0xFFFFFFFFu);
        put(rt, record, 0xFFFFFFFFu);
        put(rt, record + 0x9Cu, 0xFFFFFFFFu);
        put8(rt, record + 0x78u, 0u);
        give(ctx, 1u);
        setting = call(rt, ctx, 0x08958D40u, {self});
    }
    tail_call(ctx, 0x0895A0D8u, {block, record + 4u, setting});
}

// For (`self`, `index`): when the kind byte of the 0x0894CFF8 block is 4, runs 0x0895A004 unless the record has byte +0x76 set
// and word +0 equal to -1. Then tail-calls 0x089593B8 with the record from 0x08959180.
void func_0895A050(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 record;
    bool skipped = false;
    {
        GuestFrame frame(ctx, 0x10u);
        record = call(rt, ctx, 0x08959180u, {self, index});
        const u32 block = call(rt, ctx, 0x0894CFF8u, {self, index});
        const s32 kind = s8_at(rt, word(rt, block + 8u) + 3u);
        give(ctx, 4u);
        if (kind == 4) {
            const u32 marked = u8_at(rt, record + 0x76u);
            give(ctx, marked);
            if (marked != 0u) {
                skipped = word(rt, record) == 0xFFFFFFFFu;
                give(ctx, 0xFFFFFFFFu);
            }
            if (!skipped) call(rt, ctx, 0x0895A004u, {self, index});
        }
    }
    if (skipped) {
        tail_call(ctx, 0x089593B8u, {record, index});
    } else {
        tail_call(ctx, 0x089593B8u, {record});
    }
}

} // namespace st_0894DCF8
} // namespace gt::game

GT_DECOMP(0x0894DCF8u, gt::game::st_0894DCF8::func_0894DCF8, gt::ReturnKind::Word);
GT_DECOMP(0x0894E738u, gt::game::st_0894DCF8::func_0894E738, gt::ReturnKind::Word);
GT_DECOMP(0x08950714u, gt::game::st_0894DCF8::func_08950714, gt::ReturnKind::Word);
GT_DECOMP(0x089511BCu, gt::game::st_0894DCF8::func_089511BC, gt::ReturnKind::Word);
GT_DECOMP(0x089525ECu, gt::game::st_0894DCF8::func_089525EC, gt::ReturnKind::Word);
GT_DECOMP(0x0895469Cu, gt::game::st_0894DCF8::func_0895469C, gt::ReturnKind::Word);
GT_DECOMP(0x08958C18u, gt::game::st_0894DCF8::func_08958C18, gt::ReturnKind::Word);
GT_DECOMP(0x08958E98u, gt::game::st_0894DCF8::func_08958E98, gt::ReturnKind::Word);
GT_DECOMP(0x0895A050u, gt::game::st_0894DCF8::func_0895A050, gt::ReturnKind::Word);
