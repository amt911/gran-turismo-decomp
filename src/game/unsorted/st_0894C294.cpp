// Structured rewrites of functions from 0894C294 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894C294 {

using namespace gt::game::structured;

// Unpacks the byte settings at source+0x113..0x11B into the float, half and byte fields of destination (+0xD4..+0xFC): a level and
// up to two channels, each with kind, strength, a second value, count (byte * 100) and rate (strength / count^2).
void func_0894C294(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 level_byte = u8_at(rt, source + 0x113u);
    u32 last_gate = 0u;
    if (level_byte != 0u) {
        put_float(rt, destination + 0xFCu, static_cast<float>(level_byte) * float_of(0x3DCCCCCDu));
        if (u8_at(rt, source + 0x116u) != 0u && u8_at(rt, source + 0x118u) != 0u) last_gate = u8_at(rt, source + 0x11Au);
    }
    if (last_gate == 0u) put(rt, destination + 0xFCu, 0u);
    if (float_at(rt, destination + 0xFCu) == 0.0f) {
        put_float(rt, destination + 0xF8u, 0.0f);
        put16(rt, destination + 0xD6u, 0u);
        put8(rt, destination + 0xD8u, 0u);
        put_float(rt, destination + 0xE4u, 0.0f);
        put_float(rt, destination + 0xECu, 0.0f);
        put_float(rt, destination + 0xF4u, 0.0f);
        put16(rt, destination + 0xD4u, 0u);
        put8(rt, destination + 0xD9u, 0u);
        put_float(rt, destination + 0xE8u, 0.0f);
        put_float(rt, destination + 0xF0u, 0.0f);
        give(ctx, last_gate);
        return;
    }

    const u32 first_kind = u8_at(rt, source + 0x114u);
    put8(rt, destination + 0xD8u, first_kind);
    if (first_kind >= 3u) put8(rt, destination + 0xD8u, 0u);
    const float first_strength = static_cast<float>(u8_at(rt, source + 0x118u)) * float_of(0x3DCCCCCDu);
    put_float(rt, destination + 0xE4u, first_strength);
    put_float(rt, destination + 0xECu, static_cast<float>(u8_at(rt, source + 0x11Au)) * float_of(0x3DCCCCCDu));
    const u32 first_byte = u8_at(rt, source + 0x116u);
    put_float(rt, destination + 0xF8u, 0.0f);
    const s32 first_count = static_cast<s16>(first_byte * 100u);
    put16(rt, destination + 0xD4u, static_cast<u32>(first_count));
    put8(rt, destination + 0xD9u, 0u);
    const float first_square = static_cast<float>(first_count) * static_cast<float>(first_count);
    put_float(rt, destination + 0xE8u, 0.0f);
    const float first_rate = first_strength / first_square;
    put_float(rt, destination + 0xF0u, 0.0f);
    put16(rt, destination + 0xD6u, 0u);
    put_float(rt, destination + 0xF4u, first_rate);

    const u32 strength_byte = u8_at(rt, source + 0x119u);
    const u32 extra_byte = u8_at(rt, source + 0x11Bu);
    const u32 count_byte = u8_at(rt, source + 0x117u);
    const u32 sum = strength_byte + extra_byte + count_byte;
    if (sum == 0u || strength_byte == 0u || count_byte == 0u || extra_byte == 0u) {
        give(ctx, sum);
        return;
    }

    const u32 second_kind = u8_at(rt, source + 0x115u);
    put8(rt, destination + 0xD9u, second_kind);
    if (second_kind >= 3u) put8(rt, destination + 0xD9u, 0u);
    const float second_strength = static_cast<float>(u8_at(rt, source + 0x119u)) * float_of(0x3DCCCCCDu);
    put_float(rt, destination + 0xE8u, second_strength);
    put_float(rt, destination + 0xF0u, static_cast<float>(u8_at(rt, source + 0x11Bu)) * float_of(0x3DCCCCCDu));
    const s32 second_count = static_cast<s16>(u8_at(rt, source + 0x117u) * 100u);
    put16(rt, destination + 0xD6u, static_cast<u32>(second_count));
    const float second_square = static_cast<float>(second_count) * static_cast<float>(second_count);
    put_float(rt, destination + 0xF8u, second_strength / second_square);
    give(ctx, static_cast<u32>(second_count));
}

// Sets up object: +0xDC = max(a2, 0), +0x20 = whether a1 is set, then runs the set-up calls with the byte a3 for the first one.
void func_0894D094(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 enabled = argument(ctx, 1);
    const s32 requested = signed_of(argument(ctx, 2));
    const u32 amount = static_cast<u32>(requested > 0 ? requested : 0);
    const u32 mode = argument(ctx, 3) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0u);
        put(rt, object + 0xDCu, amount);
        call(rt, ctx, 0x0894D038u, {object, mode, amount});
        put(rt, object + 0x20u, 0u);
        if (enabled != 0u) {
            give(ctx, 1u);
            put(rt, object + 0x20u, 1u);
        }
        call(rt, ctx, 0x08958BE4u, {object});
        call(rt, ctx, 0x089593DCu, {object, 0xFFFFFFFFu});
        call(rt, ctx, 0x08959F54u, {object, 0xFFFFFFFFu});
        call(rt, ctx, 0x0894D114u, {object, object + 0xE0u});
    }
    tail_call(ctx, 0x0894CCACu, {});
}

// Releases entry `index` of object: if the index is in range (+8) and its record holds something at +4, clears it and refreshes.
// Returns 1 when it did, else 0.
void func_0894D63C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (signed_of(index) < s32_at(rt, object + 8u)) {
        const u32 record = call(rt, ctx, 0x0894CF40u, {object, index});
        if (word(rt, record + 4u) != 0u) {
            put(rt, record + 8u, 0u);
            const u32 again = call(rt, ctx, 0x0894CF40u, {object, index});
            put(rt, again + 4u, 0u);
            call(rt, ctx, 0x08959F1Cu, {object, index});
            call(rt, ctx, 0x08958D50u, {object, index});
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

// A ratio in [0, 1] for the record at object+8, from its loads (+0x57C, +0x580, +0x6AC), its signed value at +0x6C4, the table
// entry of object+0xC picked by the flag byte +0x5F8, and the float argument. 1.0 when the loads do not add up to more than zero.
void func_0894F514(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    const u32 side = u8_at(rt, record + 0x5F8u);
    const float threshold = float_argument(ctx, 0) + float_of(0x3E0E38E4u);
    float signed_value = float_at(rt, record + 0x6C4u);
    if (side == 0u) signed_value = -signed_value;
    const float rear = float_at(rt, record + 0x580u);
    const float front = float_at(rt, record + 0x57Cu);
    const float total = front + rear;
    const float excess = signed_value - threshold;
    if (total <= 0.0f) {
        give_float(ctx, 1.0f);
        return;
    }
    const float entry = float_at(rt, table + side * 4u + 0x2F0u);
    const float base = float_at(rt, record + 0x6ACu);
    float ratio = (base + psp_mul(rear, entry)) / psp_mul(total, entry) + excess / float_of(0xBFB1C71Du);
    if (1.0f < ratio) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    give_float(ctx, ratio);
}

// Runs 0x08945664 on the part at (object+0xC)+0x1430, then hands object, part and "record float +0x53C below 0.1" to 0x0895FFBC.
void func_0894F5D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 part;
    u32 is_low;
    {
        GuestFrame frame(ctx, 0x10u);
        part = word(rt, object + 0xCu) + 0x1430u;
        const u32 record = word(rt, object + 8u);
        call(rt, ctx, 0x08945664u, {object, part});
        is_low = float_at(rt, record + 0x53Cu) < float_of(0x3DCCCCCDu) ? 1u : 0u;
    }
    tail_call(ctx, 0x0895FFBCu, {object, part, is_low});
}

// Looks up the object's current entry, runs 0x08945664 on it, then hands it to 0x0895FFBC with a flag: byte +0x5F9 of the record
// is not 2, dropped when 0x08949A08 says yes and the global byte at 0x08CDE084 is set.
void func_0894F63C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 entry;
    u32 flag;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, object);
        const u32 key = call(rt, ctx, 0x089552F4u, {object});
        entry = call(rt, ctx, 0x0894CF78u, {owner, key});
        call(rt, ctx, 0x08945664u, {object, entry});
        const u32 record = word(rt, object + 8u);
        const u32 part = word(rt, object + 0xCu);
        flag = u8_at(rt, record + 0x5F9u) != 2u ? 1u : 0u;
        if (call(rt, ctx, 0x08949A08u, {part}) != 0u) {
            give(ctx, 0x08CE0000u);
            if (u8_at(rt, 0x08CDE084u) != 0u) flag = 0u;
        }
    }
    tail_call(ctx, 0x0895FFBCu, {object, entry, flag});
}

// Index of the signed byte argument in the 8-entry table at 0x08CDE0A0, or the value itself when it is not there.
void func_0895064C(Runtime &rt, AllegrexContext &ctx) {
    const s32 wanted = static_cast<s8>(argument(ctx, 0));
    for (u32 index = 0u; index < 8u; ++index) {
        if (s8_at(rt, 0x08CDE0A0u + index) == wanted) {
            give(ctx, index);
            return;
        }
    }
    give(ctx, static_cast<u32>(wanted));
}

// The float argument times 3.8197 (0x40747645), clamped to [-1, 1].
void func_08952550(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    float value = float_argument(ctx, 0) * float_of(0x40747645u);
    if (1.0f < value) {
        value = 1.0f;
    } else if (value < -1.0f) {
        value = -1.0f;
    }
    give_float(ctx, value);
}

// Restarts the state at object+8 from settings (four floats and a kind word): clears its flags, copies the floats, derives the
// values at +0x518 / +0x51C and takes +0x560 from 0x0894FE10.
void func_08952A5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 settings = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 state = word(rt, object + 8u);
    const u32 previous = u16_at(rt, state + 0x500u);
    put8(rt, state + 0x50Fu, 0u);
    put16(rt, state + 0x502u, previous);
    put8(rt, state + 0x50Eu, 0u);
    put8(rt, state + 0x50Au, 0u);
    put16(rt, state + 0x500u, 0u);
    call(rt, ctx, 0x089525ECu, {object, 0u, 0u, 0u});
    put_float(rt, state + 0x520u, float_at(rt, settings + 8u));
    const float start = float_at(rt, settings);
    put_float(rt, state + 0x530u, start);
    put_float(rt, state + 0x534u, start);
    put_float(rt, state + 0x538u, float_at(rt, settings + 4u));
    call(rt, ctx, 0x089567B4u, {object}, {float_at(rt, settings + 4u)});
    const float field_53C = float_at(rt, settings + 0xCu);
    put8(rt, state + 0x510u, 0u);
    put_float(rt, state + 0x53Cu, field_53C);
    u32 kind = word(rt, settings + 0x10u);
    if (kind == 2u) {
        put8(rt, state + 0x510u, 1u);
        kind = word(rt, settings + 0x10u);
    }
    if (kind == 1u) put8(rt, state + 0x512u, kind);
    give(ctx, 1u);
    const float range = float_at(rt, state + 0x520u);
    const float clamped = call_float(rt, ctx, 0x08952550u, {}, {range});
    const float scaled = clamped * float_of(0x3F2AACDAu);
    put_float(rt, state + 0x51Cu, range);
    put_float(rt, state + 0x518u, scaled);
    call(rt, ctx, 0x0894FE10u, {object, frame.at(4u), frame.at(0u), frame.at(8u), frame.at(0xCu)}, {0.0f});
    put_float(rt, state + 0x560u, float_at(rt, frame.at(4u)));
}

// Writes to out the blend of the object's vector for wheel/entry `index` with the 12-byte record `index` of 0x089551B0 (+0xC8);
// the weight of the record is the float argument plus what 0x089559C4 returns.
void func_08955AD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const float blend = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const float weight = call_float(rt, ctx, 0x089559C4u, {object}, {blend}) + blend;
    const u32 records = call(rt, ctx, 0x089551B0u, {object});
    const u32 vector = call(rt, ctx, 0x0893C780u, {object, index});
    const u32 other = call(rt, ctx, 0x08955300u, {object, index});
    const u32 record = records + index * 12u;
    const float rest = 1.0f - weight;
    put_float(rt, out, weight * float_at(rt, record + 0xC8u) + float_at(rt, vector) * rest);
    put_float(rt, out + 4u, weight * float_at(rt, record + 0xCCu) + rest * float_at(rt, other + 0xBCu));
    put_float(rt, out + 8u, weight * float_at(rt, record + 0xD0u) + rest * float_at(rt, vector + 8u));
}

// Updates the flag byte at (object+8)+0x74B (bits 2 and 4) from a lean value of that state, then continues in 0x0893E0A4 when
// bit 4 is set, else runs 0x0895469C, 0x08960EF0 and 0x0893C968.
void func_08956930(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    bool engaged = false;
    {
        GuestFrame frame(ctx, 0x30u);
        if (call(rt, ctx, 0x0894CCB8u, {object}) != 0u) {
            const u32 state = word(rt, object + 8u);
            const float weight = float_at(rt, state + 0x6Cu);
            float value;
            if (weight < 0.5f) {
                value = float_at(rt, state + 0x3Cu);
            } else {
                const float first = psp_mul(float_at(rt, state + 0x34u), float_at(rt, state + 0x64u));
                const float second = psp_mul(float_at(rt, state + 0x38u), float_at(rt, state + 0x68u));
                value = (first + second) + psp_mul(weight, float_at(rt, state + 0x3Cu));
            }
            const u32 flags_address = state + 0x74Bu;
            u32 flags = u8_at(rt, flags_address);
            if ((flags & 2u) == 0u) {
                bool start = value < float_of(0x3DCCCCCDu);
                if (!start && value < float_of(0x3E19999Au)) {
                    float sum = 0.0f;
                    for (u32 index = 0u; index != 4u; ++index) {
                        const u32 entry = call(rt, ctx, 0x08955300u, {object, index});
                        sum = sum + float_at(rt, entry + 0x54u);
                    }
                    flags = u8_at(rt, flags_address);
                    start = sum == 0.0f;
                }
                if (start) {
                    put8(rt, flags_address, flags | 6u);
                    call(rt, ctx, 0x089557CCu, {object, 0x78u});
                    flags = u8_at(rt, flags_address);
                }
            }
            if ((flags & 2u) == 0u) {
                engaged = (flags & 4u) != 0u;
            } else if ((flags & 4u) != 0u) {
                if (float_of(0x3F000000u) < value) {
                    put8(rt, flags_address, flags ^ 4u);
                } else {
                    engaged = true;
                }
            } else if (value < float_of(0x3E19999Au)) {
                put8(rt, flags_address, flags | 4u);
                engaged = true;
            }
        }
        if (!engaged) {
            give(ctx, 0u);
            call(rt, ctx, 0x0895469Cu, {object});
            call(rt, ctx, 0x08960EF0u, {object});
        }
    }
    if (engaged) {
        give(ctx, 4u);
        tail_call(ctx, 0x0893E0A4u, {object});
        return;
    }
    tail_call(ctx, 0x0893C968u, {object});
}

// Steps the value at (object+8)+0x77C towards a target chosen from the table at 0x08CF34D0 by the state's float +0x6C4; the step
// is the table gain times what 0x0895549C returns. Only while 0x08958904 says yes and the byte at +0x780 is set.
void func_08958974(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08958904u, {object}) == 0u) return;
    const u32 state = word(rt, object + 8u);
    const u32 motion = state + 0x778u;
    if (u8_at(rt, motion + 8u) == 0u) {
        give(ctx, 0x08CF0000u);
        return;
    }
    const u32 table = 0x08CF34D0u;
    const float speed = float_at(rt, state + 0x6C4u);
    float gain = float_at(rt, table + 0x60u);
    float span = 0.0f;
    float low = 0.0f;
    if (float_at(rt, table + 0x54u) < speed) {
        span = float_at(rt, state + 0x520u) * float_at(rt, table + 0x5Cu);
        gain = float_at(rt, table + 0x64u);
        low = float_at(rt, table + 0x6Cu);
    } else if (float_at(rt, table + 0x50u) < speed) {
        span = float_at(rt, state + 0x520u) * float_at(rt, table + 0x58u);
        low = float_at(rt, table + 0x68u);
    }
    give(ctx, table);
    const float step = gain * call_float(rt, ctx, 0x0895549Cu, {object});
    float target = low;
    if (!(low < span)) {
        target = -low;
        if (!(span < target)) target = span;
    }
    const float value = float_at(rt, motion + 4u);
    if (value < target) {
        const float next = step + value;
        put_float(rt, motion + 4u, next);
        if (target < next) put_float(rt, motion + 4u, target);
    } else {
        const float next = value - step;
        put_float(rt, motion + 4u, next);
        if (next < target) put_float(rt, motion + 4u, target);
    }
}

} // namespace st_0894C294
} // namespace gt::game

GT_DECOMP(0x0894C294u, gt::game::st_0894C294::func_0894C294, gt::ReturnKind::Word);
GT_DECOMP(0x0894D094u, gt::game::st_0894C294::func_0894D094, gt::ReturnKind::Word);
GT_DECOMP(0x0894D63Cu, gt::game::st_0894C294::func_0894D63C, gt::ReturnKind::Word);
GT_DECOMP(0x0894F514u, gt::game::st_0894C294::func_0894F514, gt::ReturnKind::Float);
GT_DECOMP(0x0894F5D0u, gt::game::st_0894C294::func_0894F5D0, gt::ReturnKind::Word);
GT_DECOMP(0x0894F63Cu, gt::game::st_0894C294::func_0894F63C, gt::ReturnKind::Word);
GT_DECOMP(0x0895064Cu, gt::game::st_0894C294::func_0895064C, gt::ReturnKind::Word);
GT_DECOMP(0x08952550u, gt::game::st_0894C294::func_08952550, gt::ReturnKind::Float);
GT_DECOMP(0x08952A5Cu, gt::game::st_0894C294::func_08952A5C, gt::ReturnKind::Word);
GT_DECOMP(0x08955AD0u, gt::game::st_0894C294::func_08955AD0, gt::ReturnKind::Word);
GT_DECOMP(0x08956930u, gt::game::st_0894C294::func_08956930, gt::ReturnKind::Word);
GT_DECOMP(0x08958974u, gt::game::st_0894C294::func_08958974, gt::ReturnKind::Word);
