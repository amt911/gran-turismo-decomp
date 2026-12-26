// Structured rewrites of functions from 0894C294 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Unpacks the byte settings at source+0x113..0x11B into the float, half and byte fields of destination (+0xD4..+0xFC): a level and
// up to two channels, each with kind, strength, a second value, count (byte * 100) and rate (strength / count^2).
GT_FUNCTION(0x0894C294u, func_0894C294, Void, (Game &game, u32 source, u32 destination)) {
    const u32 level_byte = u8_at(game, source + 0x113u);
    u32 last_gate = 0u;
    if (level_byte != 0u) {
        put_float(game, destination + 0xFCu, static_cast<float>(level_byte) * float_of(0x3DCCCCCDu));
        if (u8_at(game, source + 0x116u) != 0u && u8_at(game, source + 0x118u) != 0u) last_gate = u8_at(game, source + 0x11Au);
    }
    if (last_gate == 0u) put(game, destination + 0xFCu, 0u);
    if (float_at(game, destination + 0xFCu) == 0.0f) {
        put_float(game, destination + 0xF8u, 0.0f);
        put16(game, destination + 0xD6u, 0u);
        put8(game, destination + 0xD8u, 0u);
        put_float(game, destination + 0xE4u, 0.0f);
        put_float(game, destination + 0xECu, 0.0f);
        put_float(game, destination + 0xF4u, 0.0f);
        put16(game, destination + 0xD4u, 0u);
        put8(game, destination + 0xD9u, 0u);
        put_float(game, destination + 0xE8u, 0.0f);
        put_float(game, destination + 0xF0u, 0.0f);
        return;
    }

    const u32 first_kind = u8_at(game, source + 0x114u);
    put8(game, destination + 0xD8u, first_kind);
    if (first_kind >= 3u) put8(game, destination + 0xD8u, 0u);
    const float first_strength = static_cast<float>(u8_at(game, source + 0x118u)) * float_of(0x3DCCCCCDu);
    put_float(game, destination + 0xE4u, first_strength);
    put_float(game, destination + 0xECu, static_cast<float>(u8_at(game, source + 0x11Au)) * float_of(0x3DCCCCCDu));
    const u32 first_byte = u8_at(game, source + 0x116u);
    put_float(game, destination + 0xF8u, 0.0f);
    const s32 first_count = static_cast<s16>(first_byte * 100u);
    put16(game, destination + 0xD4u, static_cast<u32>(first_count));
    put8(game, destination + 0xD9u, 0u);
    const float first_square = static_cast<float>(first_count) * static_cast<float>(first_count);
    put_float(game, destination + 0xE8u, 0.0f);
    const float first_rate = first_strength / first_square;
    put_float(game, destination + 0xF0u, 0.0f);
    put16(game, destination + 0xD6u, 0u);
    put_float(game, destination + 0xF4u, first_rate);

    const u32 strength_byte = u8_at(game, source + 0x119u);
    const u32 extra_byte = u8_at(game, source + 0x11Bu);
    const u32 count_byte = u8_at(game, source + 0x117u);
    const u32 sum = strength_byte + extra_byte + count_byte;
    if (sum == 0u || strength_byte == 0u || count_byte == 0u || extra_byte == 0u) {
        return;
    }

    const u32 second_kind = u8_at(game, source + 0x115u);
    put8(game, destination + 0xD9u, second_kind);
    if (second_kind >= 3u) put8(game, destination + 0xD9u, 0u);
    const float second_strength = static_cast<float>(u8_at(game, source + 0x119u)) * float_of(0x3DCCCCCDu);
    put_float(game, destination + 0xE8u, second_strength);
    put_float(game, destination + 0xF0u, static_cast<float>(u8_at(game, source + 0x11Bu)) * float_of(0x3DCCCCCDu));
    const s32 second_count = static_cast<s16>(u8_at(game, source + 0x117u) * 100u);
    put16(game, destination + 0xD6u, static_cast<u32>(second_count));
    const float second_square = static_cast<float>(second_count) * static_cast<float>(second_count);
    put_float(game, destination + 0xF8u, second_strength / second_square);
}

// Sets up object: +0xDC = max(a2, 0), +0x20 = whether a1 is set, then runs the set-up calls with the byte a3 for the first one.
GT_FUNCTION(0x0894D094u, func_0894D094, Void, (Game &game, u32 object, u32 enabled, s32 requested, u32 a3)) {
    const u32 amount = static_cast<u32>(requested > 0 ? requested : 0);
    const u32 mode = a3 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        put(game, object + 0xDCu, amount);
        func_0894D038(game, object, mode);
        put(game, object + 0x20u, 0u);
        if (enabled != 0u) {
            put(game, object + 0x20u, 1u);
        }
        func_08958BE4(game, object);
        func_089593DC(game, object, 0xFFFFFFFFu);
        func_08959F54(game, object, 0xFFFFFFFFu);
        func_0894D114(game, object, object + 0xE0u);
    }
    func_0894CCAC(game);
}

// Releases entry `index` of object: if the index is in range (+8) and its record holds something at +4, clears it and refreshes.
// Returns 1 when it did, else 0.
GT_FUNCTION(0x0894D63Cu, func_0894D63C, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    if (signed_of(index) < s32_at(game, object + 8u)) {
        const u32 record = func_0894CF40(game, object, index);
        if (word(game, record + 4u) != 0u) {
            put(game, record + 8u, 0u);
            const u32 again = func_0894CF40(game, object, index);
            put(game, again + 4u, 0u);
            func_08959F1C(game, object, index);
            func_08958D50(game, object, index);
            return 1u;
        }
    }
    return 0u;
}

// Runs 0x08945664 on the part at (object+0xC)+0x1430, then hands object, part and "record float +0x53C below 0.1" to 0x0895FFBC.
GT_FUNCTION(0x0894F5D0u, func_0894F5D0, Void, (Game &game, u32 object)) {
    u32 part;
    u32 is_low;
    {
        Frame frame(game, 0x10u);
        part = word(game, object + 0xCu) + 0x1430u;
        const u32 record = word(game, object + 8u);
        func_08945664(game, object, part);
        is_low = float_at(game, record + 0x53Cu) < float_of(0x3DCCCCCDu) ? 1u : 0u;
    }
    func_0895FFBC(game, object, part, is_low);
}

// Looks up the object's current entry, runs 0x08945664 on it, then hands it to 0x0895FFBC with a flag: byte +0x5F9 of the record
// is not 2, dropped when 0x08949A08 says yes and the global byte at 0x08CDE084 is set.
GT_FUNCTION(0x0894F63Cu, func_0894F63C, Void, (Game &game, u32 object)) {
    u32 entry;
    u32 flag;
    {
        Frame frame(game, 0x10u);
        const u32 owner = word(game, object);
        const u32 key = func_089552F4(game, object);
        entry = func_0894CF78(game, owner, key);
        func_08945664(game, object, entry);
        const u32 record = word(game, object + 8u);
        const u32 part = word(game, object + 0xCu);
        flag = u8_at(game, record + 0x5F9u) != 2u ? 1u : 0u;
        if (func_08949A08(game, part) != 0u) {
            if (u8_at(game, 0x08CDE084u) != 0u) flag = 0u;
        }
    }
    func_0895FFBC(game, object, entry, flag);
}

// Index of the signed byte argument in the 8-entry table at 0x08CDE0A0, or the value itself when it is not there.
GT_FUNCTION(0x0895064Cu, func_0895064C, Word, (Game &game, u32 a0)) {
    const s32 wanted = static_cast<s8>(a0);
    for (u32 index = 0u; index < 8u; ++index) {
        if (s8_at(game, 0x08CDE0A0u + index) == wanted) {
            return index;
        }
    }
    return static_cast<u32>(wanted);
}

// The float argument times 3.8197 (0x40747645), clamped to [-1, 1].
GT_FUNCTION(0x08952550u, func_08952550, Float, (Game &, float f0)) {
    float value = f0 * float_of(0x40747645u);
    if (1.0f < value) {
        value = 1.0f;
    } else if (value < -1.0f) {
        value = -1.0f;
    }
    return value;
}

// Restarts the state at object+8 from settings (four floats and a kind word): clears its flags, copies the floats, derives the
// values at +0x518 / +0x51C and takes +0x560 from 0x0894FE10.
GT_FUNCTION(0x08952A5Cu, func_08952A5C, Void, (Game &game, u32 object, u32 settings)) {
    Frame frame(game, 0x30u);
    const u32 state = word(game, object + 8u);
    const u32 previous = u16_at(game, state + 0x500u);
    put8(game, state + 0x50Fu, 0u);
    put16(game, state + 0x502u, previous);
    put8(game, state + 0x50Eu, 0u);
    put8(game, state + 0x50Au, 0u);
    put16(game, state + 0x500u, 0u);
    func_089525EC(game, object, 0u, 0u, 0u);
    put_float(game, state + 0x520u, float_at(game, settings + 8u));
    const float start = float_at(game, settings);
    put_float(game, state + 0x530u, start);
    put_float(game, state + 0x534u, start);
    put_float(game, state + 0x538u, float_at(game, settings + 4u));
    func_089567B4(game, object, float_at(game, settings + 4u));
    const float field_53C = float_at(game, settings + 0xCu);
    put8(game, state + 0x510u, 0u);
    put_float(game, state + 0x53Cu, field_53C);
    u32 kind = word(game, settings + 0x10u);
    if (kind == 2u) {
        put8(game, state + 0x510u, 1u);
        kind = word(game, settings + 0x10u);
    }
    if (kind == 1u) put8(game, state + 0x512u, kind);
    const float range = float_at(game, state + 0x520u);
    const float clamped = func_08952550(game, range);
    const float scaled = clamped * float_of(0x3F2AACDAu);
    put_float(game, state + 0x51Cu, range);
    put_float(game, state + 0x518u, scaled);
    func_0894FE10(game, object, frame.at(4u), frame.at(0u), frame.at(8u), frame.at(0xCu), 0.0f);
    put_float(game, state + 0x560u, float_at(game, frame.at(4u)));
}

// Writes to out the blend of the object's vector for wheel/entry `index` with the 12-byte record `index` of 0x089551B0 (+0xC8);
// the weight of the record is the float argument plus what 0x089559C4 returns.
GT_FUNCTION(0x08955AD0u, func_08955AD0, Word, (Game &game, u32 object, u32 out, u32 index, float blend)) {
    Frame frame(game, 0x30u);
    const float weight = func_089559C4(game, object) + blend;
    const u32 records = func_089551B0(game, object);
    const u32 vector = func_0893C780(game, object, index);
    const u32 other = func_08955300(game, object, index);
    const u32 record = records + index * 12u;
    const float rest = 1.0f - weight;
    put_float(game, out, weight * float_at(game, record + 0xC8u) + float_at(game, vector) * rest);
    put_float(game, out + 4u, weight * float_at(game, record + 0xCCu) + rest * float_at(game, other + 0xBCu));
    put_float(game, out + 8u, weight * float_at(game, record + 0xD0u) + rest * float_at(game, vector + 8u));
    return other;
}

// Updates the flag byte at (object+8)+0x74B (bits 2 and 4) from a lean value of that state, then continues in 0x0893E0A4 when
// bit 4 is set, else runs 0x0895469C, 0x08960EF0 and 0x0893C968.
GT_FUNCTION(0x08956930u, func_08956930, Void, (Game &game, u32 object)) {
    bool engaged = false;
    {
        Frame frame(game, 0x30u);
        if (func_0894CCB8(game) != 0u) {
            const u32 state = word(game, object + 8u);
            const float weight = float_at(game, state + 0x6Cu);
            float value;
            if (weight < 0.5f) {
                value = float_at(game, state + 0x3Cu);
            } else {
                const float first = psp_mul(float_at(game, state + 0x34u), float_at(game, state + 0x64u));
                const float second = psp_mul(float_at(game, state + 0x38u), float_at(game, state + 0x68u));
                value = (first + second) + psp_mul(weight, float_at(game, state + 0x3Cu));
            }
            const u32 flags_address = state + 0x74Bu;
            u32 flags = u8_at(game, flags_address);
            if ((flags & 2u) == 0u) {
                bool start = value < float_of(0x3DCCCCCDu);
                if (!start && value < float_of(0x3E19999Au)) {
                    float sum = 0.0f;
                    for (u32 index = 0u; index != 4u; ++index) {
                        const u32 entry = func_08955300(game, object, index);
                        sum = sum + float_at(game, entry + 0x54u);
                    }
                    flags = u8_at(game, flags_address);
                    start = sum == 0.0f;
                }
                if (start) {
                    put8(game, flags_address, flags | 6u);
                    func_089557CC(game, object, 0x78u);
                    flags = u8_at(game, flags_address);
                }
            }
            if ((flags & 2u) == 0u) {
                engaged = (flags & 4u) != 0u;
            } else if ((flags & 4u) != 0u) {
                if (float_of(0x3F000000u) < value) {
                    put8(game, flags_address, flags ^ 4u);
                } else {
                    engaged = true;
                }
            } else if (value < float_of(0x3E19999Au)) {
                put8(game, flags_address, flags | 4u);
                engaged = true;
            }
        }
        if (!engaged) {
            func_0895469C(game, object);
            func_08960EF0(game, object);
        }
    }
    if (engaged) {
        func_0893E0A4(game, object);
        return;
    }
    func_0893C968(game, object);
}

// Steps the value at (object+8)+0x77C towards a target chosen from the table at 0x08CF34D0 by the state's float +0x6C4; the step
// is the table gain times what 0x0895549C returns. Only while 0x08958904 says yes and the byte at +0x780 is set.
GT_FUNCTION(0x08958974u, func_08958974, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    if (func_08958904(game, object) == 0u) return;
    const u32 state = word(game, object + 8u);
    const u32 motion = state + 0x778u;
    if (u8_at(game, motion + 8u) == 0u) {
        return;
    }
    const u32 table = 0x08CF34D0u;
    const float speed = float_at(game, state + 0x6C4u);
    float gain = float_at(game, table + 0x60u);
    float span = 0.0f;
    float low = 0.0f;
    if (float_at(game, table + 0x54u) < speed) {
        span = float_at(game, state + 0x520u) * float_at(game, table + 0x5Cu);
        gain = float_at(game, table + 0x64u);
        low = float_at(game, table + 0x6Cu);
    } else if (float_at(game, table + 0x50u) < speed) {
        span = float_at(game, state + 0x520u) * float_at(game, table + 0x58u);
        low = float_at(game, table + 0x68u);
    }
    const float step = gain * func_0895549C(game, object);
    float target = low;
    if (!(low < span)) {
        target = -low;
        if (!(span < target)) target = span;
    }
    const float value = float_at(game, motion + 4u);
    if (value < target) {
        const float next = step + value;
        put_float(game, motion + 4u, next);
        if (target < next) put_float(game, motion + 4u, target);
    } else {
        const float next = value - step;
        put_float(game, motion + 4u, next);
        if (next < target) put_float(game, motion + 4u, target);
    }
}

} // namespace gt::game
