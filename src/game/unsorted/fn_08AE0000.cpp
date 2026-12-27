// Functions from 08AE0000 on, in address order.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// func_08AE0244(x; f12): steers the phase s[0x38] of the object s = func_08ADDCD4(a0, 0x08C91158) (nothing, v0 = 0, when it answers 0) towards the phase of x. With wrap(v) = v - trunc(v) for v >= 0 and C1 - (-v - trunc(-v)) otherwise (C1 = [0x08CB6084], C2 = [0x08CB6088], C3 = [0x08CB608C], the constants of the phase circle): p = wrap(x) * C2; q = wrap(s[0x38]); d1 = |q - wrap(p + C2)| and d2 = |q - wrap(p)|, each folded as C1 - d when it is above C2; when d1 is below d2 the phase p moves on to p + C2. func_08AD8CB0(s + 0x3C, 5, trunc(2 * p * C3)) and s[0x38] = p.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (s == 0u) return;`; `const float a = (0.0f <= v) ? v : -v;`.
GT_FUNCTION(0x08AE0244u, func_08AE0244, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32, float x)) {
    u32 result = 0u;
    const Frame original_frame(game, 0x20u);
    const u32 s = func_08ADDCD4(game, a0, 0x08C91158u);
    if (s == 0u) return s;
    const auto whole = [&](float v) { return static_cast<float>(static_cast<s32>(truncated_word(v))); };
    const auto wrap = [&](float v) {
        if (v < 0.0f) {
            const float a = (0.0f <= v) ? v : -v;
            const float frac = a - whole(a);
            return float_at(game, 0x08CB6084u) - frac;
        }
        return v - whole(v);
    };
    const auto fold = [&](float a, float b) {
        float d = a - b;
        d = (0.0f <= d) ? d : -d;
        if (float_at(game, 0x08CB6088u) < d) d = float_at(game, 0x08CB6084u) - d;
        return d;
    };
    float p = hot::psp_mul(wrap(x), float_at(game, 0x08CB6088u));
    const float shifted = p + float_at(game, 0x08CB6088u);
    const float phase = float_at(game, s + 0x38u);
    const float d1 = fold(wrap(phase), wrap(shifted));
    const float d2 = fold(wrap(phase), wrap(p));
    if (d1 < d2) p = p + float_at(game, 0x08CB6088u);
    const float twice = hot::psp_mul(p, float_at(game, 0x08CB608Cu));
    const float doubled = twice + twice;
    result = func_08AD8CB0(game, s + 0x3Cu, 5u, truncated_word(doubled));
    put_float(game, s + 0x38u, p);
    return result;
}

// func_08AE05B8 with other constants:
GT_FUNCTION(0x08AE04B8u, func_08AE04B8, Word, (Game &game, u32 self, s32 requested, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 n = func_08ADDCD4(game, self, 0x08C91164u);
    if (n == 0u) return 0x80u;
    s32 clamped = requested < 0x80 ? requested : 0x80;
    if (requested < -0x80) clamped = -0x80;
    const u32 answer = func_08ADFC5C(game, static_cast<u32>(clamped));
    return func_08AD8CB0(game, n + 0x3Cu, 6u, answer);
}

GT_FUNCTION(0x08AE0520u, func_08AE0520, Void, (Game &game, u32 a0, float x)) {
    float low = float_at(game, 0x08CB6094u);
    Frame frame(game, 0x20u);
    const u32 record = func_08ADDCD4(game, a0, 0x08C91164u);
    if (record == 0u) return;
    const float hi = float_at(game, 0x08CB6090u);
    float value;
    if (!(x < hi)) value = hi;
    else if (x < low) value = low;
    else value = x;
    const float scaled = hot::psp_mul(value, float_at(game, 0x08CB6098u));
    func_08AD8CB0(game, record + 0x3Cu, 6u, static_cast<u32>(gt::trunc_word(scaled)));
}

// 0x08AE05B8 (a0 = object, a1 = count): n = 0x08ADDCD4(a0, 0x08C9116C); v0 = 0x80 (set before the test); when n != 0 the count
// clamped to [-0x80, 0x80] (signed) goes to 0x08ADFC5C, then 0x08AD8CB0(n + 0x3C, 7, that answer).
GT_FUNCTION(0x08AE05B8u, func_08AE05B8, Word, (Game &game, u32 self, s32 requested, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 n = func_08ADDCD4(game, self, 0x08C9116Cu);
    if (n == 0u) return 0x80u;
    s32 clamped = requested < 0x80 ? requested : 0x80;
    if (requested < -0x80) clamped = -0x80;
    const u32 answer = func_08ADFC5C(game, static_cast<u32>(clamped));
    return func_08AD8CB0(game, n + 0x3Cu, 7u, answer);
}

// (a0 = index, f12 = x): clamps x between the floats at 0x08CB60A0 and 0x08CB609C, scales it by 0x08CB60A4 and stores it in the record
// that 0x08ADDCD4 finds. The three floats are read after that call.
GT_FUNCTION(0x08AE0620u, func_08AE0620, Void, (Game &game, u32 a0, float x)) {
    Frame frame(game, 0x20u);
    const u32 record = func_08ADDCD4(game, a0, 0x08C9116Cu);
    if (record == 0u) return;
    const float hi = float_at(game, 0x08CB609Cu);
    float value;
    if (!(x < hi)) {
        value = hi;
    } else {
        const float low = float_at(game, 0x08CB60A0u);
        value = x < low ? low : x;
    }
    const float scaled = hot::psp_mul(value, float_at(game, 0x08CB60A4u));
    func_08AD8CB0(game, record + 0x3Cu, 7u, static_cast<u32>(gt::trunc_word(scaled)));
}

// Scaled settings (func_08AD8CB0 ids 9 / 7 / 6): func_08AE06B8 (0 .. 0x08CB60A8, scale 0x08CB60AC),
// func_08AE0620 (0x08CB60A0 .. 0x08CB609C, scale 0x08CB60A4), func_08AE0520 (0x08CB6094 .. 0x08CB6090,
// scale 0x08CB6098).
GT_FUNCTION(0x08AE06B8u, func_08AE06B8, Void, (Game &game, u32 a0, float x)) {
    Frame frame(game, 0x20u);
    const u32 record = func_08ADDCD4(game, a0, 0x08C91174u);
    if (record == 0u) return;
    const float hi = float_at(game, 0x08CB60A8u);
    float value;
    if (!(x < hi)) value = hi;
    else if (x < 0.0f) value = 0.0f;
    else value = x;
    const float scaled = hot::psp_mul(value, float_at(game, 0x08CB60ACu));
    func_08AD8CB0(game, record + 0x3Cu, 9u, static_cast<u32>(gt::trunc_word(scaled)));
}

// 0x08AE07E0: lookup 0x08ADDCD4(a0, 0x08C9118C); when found, clears bit 0 of the byte at +0x11 (v0 = the new byte); null leaves v0 = 0.
GT_FUNCTION(0x08AE07E0u, func_08AE07E0, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, a0, 0x08C9118Cu);
    if (found == 0u) return found;
    const u32 cleared = u8_at(game, found + 0x11u) & ~1u;
    put8(game, found + 0x11u, static_cast<u8>(cleared));
    return cleared;
}

// Looks a method up by name and calls it by its id.
GT_FUNCTION(0x08AE08FCu, func_08AE08FC, Word, (Game &game, u32 self, u32 first, u32 second, u32 third, u32, u32, u32, u32)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, self, 0x08C911A4u); result = found;
    if (found != 0u) {
        const s32 id = s16_at(game, found + 0x22u);
        result = static_cast<u32>(id);
        if (id >= 0) return func_08ADAFAC(game, static_cast<u32>(id), first, word(game, found + 0x8u), second, third);
    }
    return result;
}

// func_08AE0968(key) -> the word at +0xC of the entry func_08ADDCD4(key, 0) finds, 0 when none.
GT_FUNCTION(0x08AE0968u, func_08AE0968, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 entry = func_08ADDCD4(game, a0, 0u);
    return entry != 0u ? word(game, entry + 0xCu) : 0u;
}

// The word at +0xB0 + 4 * index, for an index below 8.
GT_FUNCTION(0x08AE0A24u, func_08AE0A24, Word, (Game &game, u32 self, u32 index, u32, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x10u);
    const u32 object = func_08ADDCD4(game, self, 0x08C911D8u);
    u32 result = 0u;
    if (object != 0u) {
        if (index < 0x8u) {
            result = word(game, (index << 2) + object + 0xB0u);
        } else {
            if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
                func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0x87Eu, 0x08C911BCu, index);
            result = 0xFFFFFFFFu;
        }
    }
    return result;
}

// Changes the mode halfword at +0x20 (below 32) and applies it when it differs.
GT_FUNCTION(0x08AE0AB4u, func_08AE0AB4, Void, (Game &game, u32 self, u32 value, u32, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x10u);
    const u32 object = func_08ADDCD4(game, self, 0x08C911E0u);
    const bool valid = value < 0x20u;
    if (object == 0u) return;
    if (valid) {
        const u32 current = static_cast<u32>(s16_at(game, object + 0x20u));
        if (current == value) return;
        put16(game, object + 0x20u, static_cast<u16>(value));
        func_08ADDF88(game, object, 1u);
        return;
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) == 0u) return;
    func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0x88Fu, 0x08C911ECu, value);
}

// Signed half at +0x20 of the object found by name, or 0.
GT_FUNCTION(0x08AE0B4Cu, func_08AE0B4C, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, a0, 0x08C91208u);
    u32 result = 0u;
    if (found != 0u) result = static_cast<u32>(s16_at(game, found + 0x20u));
    return result;
}

// ---- 0x08AE0C68: r = 0x08ADDCD4(a0, 0x08C91228); a null r gives v0 = 0, otherwise v0 = r->+0xD0 and r->+0xD0 = a1. ----
GT_FUNCTION(0x08AE0C68u, func_08AE0C68, Word, (Game &game, u32 a0, u32 value, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, a0, 0x08C91228u);
    u32 result = 0u;
    if (found != 0u) {
        result = word(game, found + 0xD0u);
        put(game, found + 0xD0u, value);
    }
    return result;
}

// Looks the object up and stores the two bytes a1, a2 (both zero when either is negative).
GT_FUNCTION(0x08AE0D40u, func_08AE0D40, Word, (Game &game, u32 a0, u32 low, u32 high, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08ADDCD4(game, a0, 0x08C91250u);
    if (object != 0u) {
        if (static_cast<s32>(high | low) < 0) {
            high = 0u;
            low = 0u;
        }
        put8(game, object + 0xE5u, static_cast<u8>(high));
        put8(game, object + 0xE4u, static_cast<u8>(low));
    }
    return object;
}

// 0x08AE0DF8 (a0 = object, a1, a2): lookup 0x08ADDCD4(a0, 0x08C91298); when found, +0xE7 gets a2 and +0xE6 gets a1, both -1 when
// a1 | a2 is negative (the sign of the OR decides, the a2 store is skipped on that path). v0 = the found pointer.
GT_FUNCTION(0x08AE0DF8u, func_08AE0DF8, Word, (Game &game, u32 a0, u32 s1, u32 s0, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, a0, 0x08C91298u);
    if (found != 0u) {
        if ((s0 | s1) & 0x80000000u) {
            s0 = 0xFFFFFFFFu;
            s1 = 0xFFFFFFFFu;
            put8(game, found + 0xE7u, 0xFFu);
        } else {
            put8(game, found + 0xE7u, s0);
        }
        put8(game, found + 0xE6u, s1);
    }
    return found;
}

// 0x08AE186C: lookup 0x08ADDCD4(a0, 0x08C912FC); 0 when null, else the halfword at +0x2A shifted right (arithmetic) by 5.
GT_FUNCTION(0x08AE186Cu, func_08AE186C, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, a0, 0x08C912FCu);
    kept_v1 = found != 0u ? static_cast<u32>(s16_at(game, found + 0x2Au) >> 5) : 0u;
    return kept_v1;
}

// 0x08AE18A0 (a0 passed on): looks the name 0x08C912FC up (0x08ADDCD4); f0 = 0 when nothing is found, else the halfword at +0x2A of the
// object scaled by the float at 0x08CB6100.
GT_FUNCTION(0x08AE18A0u, func_08AE18A0, Float, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, a0, 0x08C912FCu);
    if (found == 0u) return 0.0f;
    const s32 value = s16_at(game, found + 0x2Au);
    return hot::psp_mul(static_cast<float>(value), float_at(game, 0x08CB6100u));
}

// 0x08AE18E0 (a0 passed on): looks the name 0x08C9130C up; f0 = 0 when nothing is found, else the float at 0x08CB6104 when the object's
// float at +0x34 is zero, otherwise the object's float at +0x30 divided by it.
GT_FUNCTION(0x08AE18E0u, func_08AE18E0, Float, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, a0, 0x08C9130Cu);
    if (found == 0u) return 0.0f;
    const float divisor = float_at(game, found + 0x34u);
    if (divisor == 0.0f) {
        return float_at(game, 0x08CB6104u);
    }
    return float_at(game, found + 0x30u) / divisor;
}

// func_08ADBC64 with other constants:
GT_FUNCTION(0x08AE19C0u, func_08AE19C0, Word, (Game &game, u32 self, u32 index, u32, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x10u);
    const u32 object = func_08ADDCD4(game, self, 0x08C91320u);
    u32 result = 0xFFFFFFFFu;
    if (object != 0u) {
        if (index < 0x4u) {
            result = static_cast<u32>(static_cast<s16>(u16_at(game, (index << 1) + object + 0xA8u)));
        } else if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0xA3Au, 0x08C911BCu, index);
        }
    }
    return result;
}

// Sets a slot's volume-like byte (0..0x80) and updates it; asserts on a slot number of 16 or more.
GT_FUNCTION(0x08AE1A50u, func_08AE1A50, Word, (Game &game, u32 owner, u32 slot, s32 level, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, owner, 0x08C91328u);
    if (found == 0) return found;
    if (slot >= 0x10u) {
        if ((word(game, 0x08CDFB3Cu) & 1u) == 0) {
            return 0x08CE0000u;
        }
        return func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0xA4Bu, 0x08C9133Cu, slot);
    }
    u32 value = 0;
    if (level >= 0) value = level < 0x80 ? static_cast<u32>(level) : 0x80u;
    put8(game, slot + found + 0xD4u, static_cast<u8>(value));
    return func_08AD8D54(game, found + 0x3Cu, 4u);
}

// The byte at +0xD4 + index of the object, for an index below 16.
GT_FUNCTION(0x08AE1B00u, func_08AE1B00, Word, (Game &game, u32 self, u32 index, u32, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x10u);
    const u32 object = func_08ADDCD4(game, self, 0x08C91358u);
    u32 result = 0u;
    if (object != 0u) {
        if (index < 0x10u) {
            result = u8_at(game, index + object + 0xD4u);
        } else if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0xA5Eu, 0x08C9133Cu, index);
        }
    }
    return result;
}

// Looks a method up by name and calls it by its id.
GT_FUNCTION(0x08AE1B8Cu, func_08AE1B8C, Word, (Game &game, u32 self, u32 first, u32 second, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, self, 0x08C9136Cu);
    u32 result = 0u;
    if (found != 0u) {
        const s32 id = s16_at(game, found + 0x22u);
        if (id >= 0) result = func_08ADABE0(game, static_cast<u32>(id), first, second);
    }
    return result;
}

// --- lookups that act on a field of the object found -------------------------------------------------------------------------------
// 0x08AE1BF0: looks the name 0x08C9137C up (0x08ADDCD4(a0, name)); an object whose halfword at +0x22 is not negative is passed on
// (0x08ADAEBC); v0 = the last value computed (the lookup's answer, the halfword, or the call's result).
GT_FUNCTION(0x08AE1BF0u, func_08AE1BF0, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, a0, 0x08C9137Cu);
    if (found == 0u) return found;
    const s32 index = s16_at(game, found + 0x22u);
    if (index < 0) return static_cast<u32>(index);
    return func_08ADAEBC(game, static_cast<u32>(index));
}

GT_FUNCTION(0x08AE1C2Cu, func_08AE1C2C, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, a0, 0x08C9138Cu);
    u32 result = 0xFFFFFFFFu;
    if (found != 0u) {
        const s32 index = s16_at(game, found + 0x22u);
        result = 0u;
        if (index >= 0) result = func_08ADAA90(game, static_cast<u32>(index));
    }
    return result;
}

GT_FUNCTION(0x08AE1C74u, func_08AE1C74, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADDCD4(game, a0, 0x08C9139Cu);
    u32 result = 0xFFFFFFFFu;
    if (found != 0u) {
        const s32 index = s16_at(game, found + 0x22u);
        result = 0u;
        if (index >= 0) result = func_08ADAB0C(game, static_cast<u32>(index));
    }
    return result;
}

GT_FUNCTION(0x08AE1D20u, func_08AE1D20, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 found = func_08ADDCD4(game, a0, 0x08C913CCu);
        u32 value = 0u;
        if (found != 0u) value = word(game, found + 0xECu);
        return value;
    }
}

// 0x08AE1D50: 0x08AE1D20 with the caller's argument registers untouched.
GT_FUNCTION(0x08AE1D50u, func_08AE1D50, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    return func_08AE1D20(game, a0);
}

// 0x08AE1EE4 (a0 / a1 = two signed limits): both are clamped to [-0x1000, 0x1000] (the Allegrex signed min for the upper bound, -0x1000 when
// below the lower one) and compared with the words at 0x08D40674 + 0x2C and + 0x30: when either differs both are stored (+0x30 first, then +0x2C)
// and 0x08AE2088(0, the second limit) is called.
GT_FUNCTION(0x08AE1EE4u, func_08AE1EE4, Word, (Game &game, s32 first, s32 second)) {
    Frame frame(game, 0x10u);
    const u32 state = 0x08D40674u;
    const u32 clamped_first = first < -0x1000 ? 0xFFFFF000u : static_cast<u32>(first < 0x1000 ? first : 0x1000);
    const u32 clamped_second = second < -0x1000 ? 0xFFFFF000u : static_cast<u32>(second < 0x1000 ? second : 0x1000);
    const u32 stored_first = word(game, state + 0x2Cu), stored_second = word(game, state + 0x30u);
    if (stored_first == clamped_first && stored_second == clamped_second) {
        // the asm leaves the stored second limit in v0 on this exit
        return stored_second;
    }
    put(game, state + 0x30u, clamped_second);
    put(game, state + 0x2Cu, clamped_first);
    return func_08AE2088(game, 0u);
}

// 0x08AE1F58 (a0 and a1 = two signed values): both are clamped to [-128, 128], each one goes through 0x08ADFC5C and the two
// answers are combined by 0x08AE1EE4(first answer, second answer).
GT_FUNCTION(0x08AE1F58u, func_08AE1F58, Void, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    const u32 clamped_first =
        static_cast<s32>(first) < -0x80 ? 0xFFFFFF80u : (static_cast<s32>(first) < 0x80 ? first : 0x80u);
    const u32 clamped_second =
        static_cast<s32>(second) < -0x80 ? 0xFFFFFF80u : (static_cast<s32>(second) < 0x80 ? second : 0x80u);
    const u32 first_answer = func_08ADFC5C(game, clamped_first);
    const u32 second_answer = func_08ADFC5C(game, clamped_second);
    func_08AE1EE4(game, first_answer, second_answer);
}

// 0x08AE2088
GT_FUNCTION(0x08AE2088u, func_08AE2088, Word, (Game &game, u32 flag)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    func_08AEB808(game);
    Frame list(game, (((word(game, 0x08D4069Cu) << 2) + 0xFu) & ~0xFu));
    const u32 count = func_08ADE268(game, list.at(0x0u));
    result = func_08AEB82C(game);
    if (static_cast<s32>(count) <= 0) return result;
    u32 cursor = list.at(0x0u);
    for (u32 left = count; left != 0u; --left, cursor += 4u) {
        const u32 entry = word(game, cursor);
        if (flag != 0u && s16_at(game, entry + 0x12u) >= 0) {
            const u32 name = word(game, entry + 0x94u);
            if (name != 0u && static_cast<s8>(u8_at(game, name)) != 0)
                put16(game, entry + 0x28u,
                         func_08ADD800(game, static_cast<u32>(s16_at(game, entry + 0x12u)), name));
        }
        result = func_08ADDF88(game, entry, 1u);
    }
    return result;
}

// func_08AE2160(): func_08AEB808(), then a list of D_08D4069C words on the stack (the frame grows by (4 * n + 15) & ~15 bytes) is filled by func_08ADE268(list), which answers the count c of entries (kept in s0 by the delay slot of the next jal); func_08AEB82C() is called, and each of the first c entries gets func_08AD8D54(entry + 0x3C, 4). v0 is the last call's answer.
// Branches the routes do not take (checked against the asm by hand): the loop (func_08ADE268 answers a count of 0 or less in every compared case, so no entry gets func_08AD8D54).
GT_FUNCTION(0x08AE2160u, func_08AE2160, Void, (Game &game)) {
    Frame frame(game, 0x20u);
    func_08AEB808(game);
    const u32 capacity = word(game, 0x08D4069Cu);
    Frame list(game, ((capacity << 2) + 0xFu) & ~0xFu);
    const u32 count = func_08ADE268(game, list.at(0u));  // s0 = v0 sits in the delay slot of the next jal
    func_08AEB82C(game);
    if (signed_of(count) <= 0) return;
    u32 cursor = list.at(0u);
    u32 remaining = count;
    do {
        const u32 entry = word(game, cursor);
        --remaining;
        func_08AD8D54(game, entry + 0x3Cu, 4u);
        cursor += 4u;
    } while (remaining != 0u);
}

// 0x08AE21E8 (a0 = an index below 0x20, a1 / a2 = two signed values): the pair is stored at 0x08D40674 + 8 * index (the first at +0x134, the second at
// +0x138) when 0 <= a2 <= a1 <= word(0x08D40674 + 0x28) - 1; otherwise, with bit 0 of 0x08CDFB3C set, 0x08AD83B8(word(0x08CDFB40), 0x08C90FE4,
// 0xC8D, 0x08C913E0) logs it (t0-t3 hold a0, a1, a2 and a1 there, as the asm copies them).
GT_FUNCTION(0x08AE21E8u, func_08AE21E8, Void, (Game &game, u32 index, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    bool bad = true;
    if (index < 0x20u) {
        const u32 state = 0x08D40674u;
        const u32 last = word(game, state + 0x28u) - 0x1u;
        if (static_cast<s32>(first) >= 0 && !(static_cast<s32>(last) < static_cast<s32>(first))
            && static_cast<s32>(second) >= 0 && !(static_cast<s32>(last) < static_cast<s32>(second))
            && !(static_cast<s32>(second) < static_cast<s32>(first))) {
            const u32 entry = state + (index << 3);
            put(game, entry + 0x138u, second);
            put(game, entry + 0x134u, first);
            // the asm leaves the entry in v0 on this exit
            bad = false;
        }
    }
    if (bad && (word(game, 0x08CDFB3Cu) & 0x1u) != 0u) {
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0xC8Du, 0x08C913E0u, index, first, second, first);
    } else if (bad) {
        // the asm's `lui v0` half still holds 0x08CDFB3C's high half
    }
}

// A word of a 32-entry table, -1 outside it.
GT_FUNCTION(0x08AE2298u, func_08AE2298, Word, (Game &game, u32 index)) {
    u32 value = 0xFFFFFFFFu;
    if (index < 0x20u) value = word(game, 0x08D40674u + (index << 3) + 0x134u);
    return value;
}

// func_08AE2298 with other constants:
GT_FUNCTION(0x08AE22C0u, func_08AE22C0, Word, (Game &game, u32 index)) {
    u32 value = 0xFFFFFFFFu;
    if (index < 0x20u) value = word(game, 0x08D40674u + (index << 3) + 0x138u);
    return value;
}

GT_FUNCTION(0x08AE2574u, func_08AE2574, Word, (Game &game)) {
    return word(game, 0x08D4069Cu);
}

GT_FUNCTION(0x08AE2580u, func_08AE2580, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AEB808(game);
    const u32 result = func_08AD8C5C(game, 0x08D40688u, 0u);
    func_08AEB82C(game);
    return result;
}

// 0x08AE25BC: counts the live entries of the list headed at word(0x08D4067C) that 0x08ADDCD4 accepts; when a0 is set
// the accepted entries are written to it. v0 = the count.
GT_FUNCTION(0x08AE25BCu, func_08AE25BC, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    u32 count = 0u;
    func_08AEB808(game);
    const u32 head = word(game, 0x08D4067Cu);
    u32 node = static_cast<s32>(word(game, head + 8u)) < 0 ? 0u : head;
    u32 cursor = out;
    while (node != 0u) {
        if (func_08ADDCD4(game, word(game, node + 8u), 0u) != 0u) {
            ++count;
            if (out != 0u) put(game, cursor, word(game, node + 8u));
            cursor += 4u;
        }
        node = word(game, node + 4u);
        if (static_cast<s32>(word(game, node + 8u)) < 0) node = 0u;
    }
    func_08AEB82C(game);
    return count;
}

GT_FUNCTION(0x08AE2668u, func_08AE2668, Void, (Game &)) {
}

// func_08AE2670(this) -> whether a voice could be opened: +0x98 = the handle func_08AE69F4(0, this) gives
// (-1 when none), prepared by func_08AE2668 and started with func_08AE85E8(handle, {1, 0, pitch +0x12,
// +0x14, 4096, -1, 0, 0, 0}).
GT_FUNCTION(0x08AE2670u, func_08AE2670, Word, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    put(game, self + 0x98u, 0xFFFFFFFFu);
    Frame frame(game, 0x50u);
    const u32 handle = func_08AE69F4(game, 0u, self);
    if (static_cast<s32>(handle) < 0) {
        return 0u;
    }
    (void)func_08AE2668(game);
    const u32 params = frame.at(0u);
    const u32 values[9] = {
        1u, 0u, static_cast<u32>(s16_at(game, self + 0x12u)),
        word(game, self + 0x14u), 4096u, 0xFFFFFFFFu, 0u, 0u, 0u};
    for (u32 i = 0; i < 9u; ++i) put(game, params + 4u * i, values[i]);
    (void)func_08AE85E8(game, handle, params);
    put(game, self + 0x98u, handle);
    return 1u;
}

GT_FUNCTION(0x08AE2820u, func_08AE2820, Word, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    // Allocates a voice and starts it with the object's parameters; returns whether it started.
    Frame frame(game, 0x50);
    put(game, self + 0x98, 0xFFFFFFFFu);
    const u32 voice = func_08AE69F4(game, 0, self);
    u32 started = 0;
    if (static_cast<s32>(voice) >= 0) {
        const u32 pan = static_cast<u32>(s16_at(game, self + 0x12));
        const u32 second = word(game, self + 0x14);
        const u32 third = word(game, self + 0x18);
        put(game, frame.at(0x14), 0x1000);
        put(game, frame.at(0x0), 0);
        put(game, frame.at(0x4), 0);
        put(game, frame.at(0x8), pan);
        put(game, frame.at(0xC), second);
        put(game, frame.at(0x10), third);
        func_08AE85E8(game, voice, frame.at(0));
        started = 1;
        put(game, self + 0x98, voice);
    }
    return started;
}

GT_FUNCTION(0x08AE28A4u, func_08AE28A4, Word, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    const u32 handle = word(game, self + 0x98u);
    if (static_cast<s32>(handle) < 0) return handle;
    {
        Frame frame(game, 0x10u);
        (void)func_08AE6B34(game, handle);
    }
    put(game, self + 0x98u, 0xFFFFFFFFu);
    return 0xFFFFFFFFu;
}

// func_08AE29B0(this, x) -> func_08AE85E8(the handle at +0x98, &{6, 0, x}).
GT_FUNCTION(0x08AE29B0u, func_08AE29B0, Word, (Game &game, u32 a0, u32 x, u32, u32, u32, u32, u32, u32)) {
    const u32 handle = word(game, a0 + 0x98u);
    Frame frame(game, 0x50u);
    put(game, frame.at(0x0u), 6u);
    put(game, frame.at(0x8u), x);
    put(game, frame.at(0x4u), 0u);
    return func_08AE85E8(game, handle, frame.at(0u));
}

// Allocates a voice id and, when one is free, starts it with the object's four parameters.
GT_FUNCTION(0x08AE2A6Cu, func_08AE2A6C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    put(game, self + 0x98u, 0xFFFFFFFFu);
    Frame frame(game, 0x30u);
    const u32 id = func_08AE2F08(game, self, a1, a2, a3, a4, a5, a6, a7);
    if (static_cast<s32>(id) < 0) return 0u;
    const u32 last = word(game, self + 0x18u);
    put(game, self + 0x98u, id);
    const u32 second = word(game, self + 0x14u);
    const u32 pan = static_cast<u32>(s16_at(game, self + 0x12u));
    put(game, frame.at(0x10u), last);
    put(game, frame.at(0x0u), 0u);
    put(game, frame.at(0x8u), pan);
    put(game, frame.at(0xCu), second);
    put(game, frame.at(0x4u), 0u);
    func_08AE3BE8(game, id, frame.at(0x0u));
    return 1u;
}

// Allocates a voice id and, when one is free, starts it with the object's two parameters.
GT_FUNCTION(0x08AE2AD8u, func_08AE2AD8, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    put(game, self + 0x98u, 0xFFFFFFFFu);
    Frame frame(game, 0x30u);
    const u32 id = func_08AE2F08(game, self, a1, a2, a3, a4, a5, a6, a7);
    u32 started = 0u;
    if (static_cast<s32>(id) >= 0) {
        put(game, self + 0x98u, id);
        const u32 first = word(game, self + 0x14u);
        const u32 second = word(game, self + 0x18u);
        put(game, frame.at(0x0u), 1u);
        put(game, frame.at(0x8u), first);
        put(game, frame.at(0x4u), 0u);
        put(game, frame.at(0xCu), second);
        func_08AE3BE8(game, id, frame.at(0x0u));
        started = 1u;
    }
    return started;
}

// func_08AE2B40 / func_08AE28A4(this): release the handle at +0x98 through func_08AE2FE8 / func_08AE6B34.
GT_FUNCTION(0x08AE2B40u, func_08AE2B40, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const u32 handle = word(game, self + 0x98u);
    if (static_cast<s32>(handle) < 0) return handle;
    {
        Frame frame(game, 0x10u);
        (void)func_08AE2FE8(game, handle, a1, a2, a3, a4, a5, a6, a7);
    }
    put(game, self + 0x98u, 0xFFFFFFFFu);
    return 0xFFFFFFFFu;
}

// func_08AE2B7C(this): refreshes the status bits at +0xC from func_08AE3C58(the handle at +0x98), inside
// func_08AEB808 / func_08AEB82C; nothing for a negative handle.
GT_FUNCTION(0x08AE2B7Cu, func_08AE2B7C, Void, (Game &game, u32 self)) {
    const u32 handle = word(game, self + 0x98u);
    if (static_cast<s32>(handle) < 0) return;
    Frame frame(game, 0x10u);
    (void)func_08AEB808(game);
    u32 status = word(game, self + 0xCu);
    const u32 bits = func_08AE3C58(game, handle);
    status = (status & ~0x142u) | (bits & 0x142u);
    status |= 32u;
    if ((bits & 4u) != 0u) status &= ~0x42u;
    if ((bits & 2u) == 0u) status = (status & ~2u) | 16u;
    put(game, self + 0xCu, status);
    func_08AEB82C(game);
}

GT_FUNCTION(0x08AE2C08u, func_08AE2C08, Word, (Game &game, u32 a0, u32 a1, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x30u);
    {
        u32 slot = frame.at(0x0u);
        const u32 value = a1;
        put(game, slot, 6u);
        put(game, slot + 4u, value);
        return func_08AE3BE8(game, word(game, a0 + 0x98u), slot);
    }
}

GT_FUNCTION(0x08AE2C38u, func_08AE2C38, Word, (Game &game, u32 a0, u32 a1, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x30u);
    {
        u32 slot = frame.at(0x0u);
        const u32 value = a1;
        put(game, slot, 7u);
        put(game, slot + 4u, value);
        return func_08AE3BE8(game, word(game, a0 + 0x98u), slot);
    }
}

// func_08AE2C68(this, x) -> func_08AE3BE8(the handle at +0x98, &{3, x}).
GT_FUNCTION(0x08AE2C68u, func_08AE2C68, Word, (Game &game, u32 a0, u32 x, u32, u32, u32, u32, u32, u32)) {
    const u32 handle = word(game, a0 + 0x98u);
    Frame frame(game, 0x30u);
    put(game, frame.at(0x0u), 3u);
    put(game, frame.at(0x4u), x);
    return func_08AE3BE8(game, handle, frame.at(0u));
}

// 0x08AE2F08 (a0 = a value): the node after the head at 0x08D40944 is taken if its word +8 is not negative (else the node
// is 0). A node is moved out of its list, its record at node+0x14 gets word +8 = -1, +0xC = 0, its +0x10 = a0, and the record
// is linked at the head 0x08D40934; the result is the node's word +8. With no node, 0x08AD83B8 is called when 0x08CDFB3C has bit 1
// set (a debug trace), and the result is -1.
GT_FUNCTION(0x08AE2F08u, func_08AE2F08, Word, (Game &game, u32 value, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    constexpr u32 source_head = 0x08D40944u;
    constexpr u32 target_head = 0x08D40934u;
    const u32 first = word(game, source_head + 4u);
    const u32 node = static_cast<s32>(word(game, first + 8u)) < 0 ? 0u : first;
    u32 result = 0xFFFFFFFFu;
    if (node != 0u) {
        const u32 record = node + 0x14u;
        const u32 next = word(game, node);
        put(game, record + 8u, 0xFFFFFFFFu);
        put(game, record + 0xCu, 0u);
        put(game, record + 4u, record);
        put(game, node + 0x14u, record);
        put(game, node + 0x10u, value);
        put(game, node + 0xCu, 1u);
        if (next != node) {
            put(game, next + 4u, word(game, node + 4u));
            const u32 previous = word(game, node + 4u);
            put(game, node + 4u, node);
            put(game, previous, next);
            put(game, node, node);
        }
        const u32 old_first = word(game, target_head);
        put(game, node + 4u, target_head);
        put(game, old_first + 4u, node);
        const u32 back = word(game, node + 4u);
        put(game, node, old_first);
        result = word(game, node + 8u);
        put(game, back, node);
    } else {
        const u32 trace = word(game, 0x08CDFB3Cu) & 2u;
        if (trace != 0u) func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C9145Cu, 0x10Cu, 0x08C914A4u);
    }
    return result;
}

GT_FUNCTION(0x08AE3078u, func_08AE3078, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 72u);
    return u8_at(game, inner);
}

// Byte of the array at +0x48.
GT_FUNCTION(0x08AE3084u, func_08AE3084, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 entry = word(game, a0 + 0x48u) + a1;
    return u8_at(game, entry);
}

// Reads the next byte of the cursor at +0x48 and advances it.
GT_FUNCTION(0x08AE3094u, func_08AE3094, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    const u32 cursor = word(game, self + 0x48u);
    result = u8_at(game, cursor);
    put(game, self + 0x48u, cursor + 0x1u);
    return result;
}

// 0x08A1C0FC: 0x08B2D584(), then v0 = 0.
// 0x08AE30C0 (a0 = object, a1 = second argument): 0x08ADA9A0(signed half at a0+0x1C, a1), then
// v0 = the unsigned byte at the record it answers.
GT_FUNCTION(0x08AE30C0u, func_08AE30C0, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const s16 index = s16_at(game, a0 + 0x1Cu);
    const u32 record = func_08ADA9A0(game, static_cast<u32>(static_cast<s32>(index)));
    return u8_at(game, record);
}

// 0x08ADEACC: an index below 0x20 returns the word at 0x08D40674 + index*4 + 0x234; a larger one runs the assert
// 0x08AD83B8(0x08CDFB40's word, 0x08C90FE4, 0x2D4, 0x08C9101C) when 0x08CDFB3C's low bit is set and returns 0 either way.
// 0x08AE3604: walks the list from a0's root word (+0x18); a node is kept only while its +8 word is non-negative, its next link is at +4.
// Each node whose key (+8) equals a1 is passed to 0x08AE34A8 with (node, key). v0 is the last link read, or 1 when the root is negative.
GT_FUNCTION(0x08AE3604u, func_08AE3604, Word, (Game &game, u32 a0, u32 key)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    const u32 root = word(game, a0 + 0x18u);
    answer = static_cast<s32>(word(game, root + 8u)) < 0 ? 1u : 0u; result = answer;
    u32 node = answer == 0u ? root : 0u;
    while (node != 0u) {
        const u32 link = word(game, node + 4u);
        result = link;
        const u32 node_key = word(game, node + 8u);
        const u32 next = static_cast<s32>(word(game, link + 8u)) < 0 ? 0u : link;
        if (node_key == key) result = static_cast<u32>(func_08AE34A8(game, node));
        node = next;
    }
    return result;
}

GT_FUNCTION(0x08AE3678u, func_08AE3678, Void, (Game &game, u32 self, s32 value)) {
    Frame frame(game, 0x10u);
    const u32 count = word(game, self + 0x6Cu);
    if (static_cast<s32>(count) < 3) {
        const u32 entry = count + 1u;
        const u32 handle = word(game, self + 0x48u);
        put(game, self + 0x6Cu, entry);
        put(game, self + entry * 4u + 0x74u, handle);
        put8(game, self + entry + 0x70u, value <= 0 ? 0xFFFFFFFFu : static_cast<u32>(value));
    } else {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C9145Cu, 0x265u, 0x08C914F8u);
    }
}

// func_08AE3828(this, const request *r): func_08AE3604(this, r's +0x4), then for a valid handle (func_08ADC1CC on
// +0x8) the sound func_08ADBFE0(handle, +0xC, +0x10) finds is voiced (func_08AE3158) and the voice filled in;
// the handle is released (func_08ADC230) when that fails.
GT_FUNCTION(0x08AE3828u, func_08AE3828, Void, (Game &game, u32 self, u32 request)) {
    u32 answer = 0u;
    const u32 owner = word(game, request + 4u), handle = word(game, request + 8u);
    const u32 b = word(game, request + 16u), a = word(game, request + 12u);
    Frame frame(game, 0x20u);
    (void)func_08AE3604(game, self, owner);
    answer = func_08ADC1CC(game, handle);
    if (answer == 0u) return;
    if (const u32 sound = func_08ADBFE0(game, handle, a, b); sound != 0u) {
        const auto half_at = [&](u32 at) { return static_cast<u32>(s16_at(game, at)); };
        if (const u32 voice = func_08AE3158(game, self, owner, 0u, half_at(sound + 8u), half_at(sound + 10u)); voice != 0u) {
            put16(game, voice + 24u, static_cast<u16>(handle));
            put16(game, voice + 30u, static_cast<u16>(a));
            put16(game, voice + 32u, static_cast<u16>(b));
            put(game, voice + 20u, sound);
            put(game, voice + 64u, sound + 20u);
            put(game, voice + 72u, sound + 20u);
            put(game, voice + 68u, word(game, sound + 16u));
            return;
        }
    }
    if (static_cast<s32>(handle) >= 0) func_08ADC230(game, handle);
}

GT_FUNCTION(0x08AE3A64u, func_08AE3A64, Word, (Game &game, u32 a0, u32 a1, u32, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    // Visits the chain of nodes from self+0x18, handing each an {8, value} record and marking it.
    const u32 head = word(game, a0 + 0x18u);
    u32 flag = static_cast<u32>(static_cast<s32>(word(game, head + 8u)) < 0);
    u32 node = flag == 0u ? head : 0u;
    const u32 value = word(game, a1 + 4u);
    result = flag;
    if (node == 0u) return result;
    Frame frame(game, 0x60u);
    while (node != 0u) {
        put(game, frame.at(0u), 8u);
        put(game, frame.at(4u), value);
        func_08AE85E8(game, static_cast<u32>(s16_at(game, node + 0x1Au)), frame.at(0u));
        u32 next = word(game, node + 4u);
        put8(game, node + 0x55u, 1u);
        flag = static_cast<u32>(static_cast<s32>(word(game, next + 8u)) < 0);
        if (flag != 0u) next = 0u;
        result = flag;
        node = next;
    }
    return result;
}

GT_FUNCTION(0x08AE3B08u, func_08AE3B08, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x10u);
    return func_08AE3568(game, a0, a1, a2, a3, a4, a5, a6, a7);
}

// Sets or clears bit 9 of the flags at +0xC, as the word at a1+4 says.
GT_FUNCTION(0x08AE3BBCu, func_08AE3BBC, Word, (Game &game, u32 self, u32 a1)) {
    const u32 enable = word(game, a1 + 0x4u);
    const u32 flags = word(game, self + 0xCu);
    const u32 updated = enable != 0u ? (flags | 0x200u) : (flags & ~0x200u);
    if (flags != updated) put(game, self + 0xCu, updated);
    return updated;
}

// Calls 0x08AE2C98(a0, 0x08C91518) for the code at *a1; for a code below 0x16 calls the handler at table 0x08CDFCA0 +
// 4 * code with (result, a1).
GT_FUNCTION(0x08AE3BE8u, func_08AE3BE8, Word, (Game &game, u32 a0, u32 code_pointer)) {
    Frame frame(game, 0x10u);
    const u32 code = word(game, code_pointer);
    const u32 found = func_08AE2C98(game, a0, 0x08C91518u);
    const bool in_range = code < 0x16u;
    if (found == 0u) return found;
    const u32 entry = 0x08CDFCA0u + (code << 2);
    if (in_range) return call_pointer(game, word(game, entry), {found, code_pointer, code << 2}).v0;
    return entry;
}

GT_FUNCTION(0x08AE3C58u, func_08AE3C58, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08AE2C98(game, a0, 0u);
    u32 value = 0u;
    if (found != 0u) value = word(game, found + 0xCu);
    return value;
}

// Calls 0x08ADFCEC once per word from a0 on, with that word as a0 and a2 as a1, a1 times (nothing when a1 <= 0).
// Once the word at 0x08D40930 is set: calls 0x08AD85C8 on the words at +0x24 and +0x3C of that object, then 0x08B36018 on the
// object (a1 = 0, a2 = 0x48). When it is zero, nothing is called and v0 is the high half of the object's address.
// Walks the list whose head is the word at a0+0x18 (no walk when the head's +8 word is negative) and calls 0x08AE34A8 on each
// node. A node whose successor's +8 word is negative is the last one called. v0 is the head test, then the last call's result.
// 0x08AE3C84: an index setter — an index of 0x28 or more does nothing (v0 = 0); below 0x20 the pair goes to
// 0x08ADEA5C(index, value); in between the value is stored at +0x30 of the entry `index` words into the table reached
// through a0's +0x10 (twice), and v0 keeps that entry's address.
GT_FUNCTION(0x08AE3C84u, func_08AE3C84, Void, (Game &game, u32 a0, u32 index, u32 value)) {
    Frame frame(game, 0x10u);
    if (index >= 0x28u) {
        return;
    }
    if (static_cast<s32>(index) < 0x20) {
        func_08ADEA5C(game, index, value);
        return;
    }
    const u32 entry = word(game, word(game, a0 + 0x10u) + 0x10u) + (index << 2);
    put(game, entry + 0x30u, value);
}

GT_FUNCTION(0x08AE3CD8u, func_08AE3CD8, Word, (Game &game, u32 table, u32 index)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (index < 0x28u) {
        result = index;
        if (static_cast<s32>(index) < 0x20) result = func_08ADEACC(game, index);
        else result = word(game, word(game, word(game, table + 0x10u) + 0x10u) + (index << 2) + 0x30u);
    }
    return result;
}

// a0 = self, a1 = a count. The count times, the virtual +0x34 of self answers a byte v and the total becomes
// total * 100 + 10 * (v >> 4) + (v & 15) (arithmetic shift). Answers the total (0 for a count <= 0).
GT_FUNCTION(0x08AE3D30u, func_08AE3D30, Word, (Game &game, u32 self, s32 count)) {
    Frame frame(game, 0x20u);
    u32 total = 0u;
    for (s32 remaining = count; remaining > 0; --remaining) {
        const u32 value = call_pointer(game, word(game, self + 0x34u), {self}).v0;
        total = total * 100u + 10u * static_cast<u32>(static_cast<s32>(value) >> 4u) + (value & 0xFu);
    }
    return total;
}

// Evaluates a value node: self->fn_2C gives the tag (kind = tag & 0xF0, argument = tag & 0xF). Kinds from 0xA0 on give `fallback`.
// 0x00 / 0x10: an operand and its negation; 0x20: a random pick in [low, high] by step; 0x30 / 0x40: lookups of the operand;
// 0x50: a random pick among `count` values by the absolute weights that follow them; any other kind: 0, reported when debugging.
GT_FUNCTION(0x08AE3DB4u, func_08AE3DB4, Word, (Game &game, u32 self, u32 fallback)) {
    gt::GuestVarFrame frame(game.ctx, 0x40u);
    const u32 tag = call_pointer(game, word(game, self + 0x2Cu), {self}).v0;
    const u32 kind = tag & 0xF0u;
    const s32 operand = static_cast<s32>(tag & 0xFu);
    if (kind >= 0xA0u) return fallback;
    call_pointer(game, word(game, self + 0x34u), {self});
    u32 result = 0u;
    switch (kind) {
    case 0x00u:
    case 0x10u:
        result = func_08AE3D30(game, self, operand);
        if (kind == 0x10u) result = 0u - result;
        break;
    case 0x30u: {
        const u32 index = func_08AE3D30(game, self, operand);
        result = func_08ADEACC(game, index);
        break;
    }
    case 0x40u: {
        const u32 index = func_08AE3D30(game, self, operand);
        result = func_08AE3CD8(game, self, index);
        break;
    }
    case 0x50u: {
        const u32 count = func_08AE3D30(game, self, operand);
        if (signed_of(count) <= 0) return fallback;
        const u32 values = frame.alloca_bytes(count * 4u, 0xFu, 4u);  // two lists of `count` words on the stack
        const u32 weights = frame.alloca_bytes(count * 4u, 0xFu, 4u);
        u32 total = 0u;
        for (u32 index = 0u; index < count; ++index) {
            put(game, values + index * 4u, func_08AE3DB4(game, self, 0u));
            const u32 weight = func_08AE3DB4(game, self, 0u);
            const u32 negated = 0u - weight;
            const u32 magnitude = signed_of(weight) > signed_of(negated) ? weight : negated;
            put(game, weights + index * 4u, magnitude);
            total += magnitude;
        }
        if (signed_of(total) <= 0) {
            for (u32 index = 0u; index < count; ++index) put(game, weights + index * 4u, 1u);
            total = count;
        }
        const u32 random = func_08AD9E2C(game);
        const s32 pick = remainder(signed_of(random), signed_of(total));
        u32 base = 0u;
        for (u32 index = 0u; index < count; ++index) {
            const u32 weight = word(game, weights + index * 4u);
            if (signed_of(weight) <= 0) continue;
            if (pick >= signed_of(base) && pick < signed_of(base + weight)) return word(game, values + index * 4u);
            base += weight;
        }
        break;
    }
    case 0x20u: {
        u32 low = func_08AE3DB4(game, self, 0u);
        u32 high = func_08AE3DB4(game, self, 0u);
        const u32 step = func_08AE3DB4(game, self, 0u);
        if (signed_of(high) < signed_of(low)) std::swap(low, high);
        result = low;
        if (low == high) break;
        const u32 random = func_08AD9E2C(game);
        if (signed_of(step) < 2) {
            result = low + static_cast<u32>(remainder(signed_of(random), signed_of(high - low + 1u)));
        } else {
            const u32 slots = static_cast<u32>(quotient(signed_of(high - low), signed_of(step))) + 1u;
            result = low + static_cast<u32>(remainder(signed_of(random), signed_of(slots))) * step;
        }
        break;
    }
    default:
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C9145Cu, 0x45Du, 0x08C91520u, tag);
        }
        break;
    }
    return result;
}

} // namespace gt::game
