// Structured rewrites of functions from 089424EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089424EC {

using namespace gt::game::structured;

// Weighted sum of squares over `count` (byte at a0 + 0x149D) floats: sum of weight[i] * (x[i]^2 + y[i]^2), x = a1, y = a2,
// weight = a3. Returns (f13 - sum) * f12 + sum.
void func_089424EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = u8_at(rt, argument(ctx, 0) + 0x149Du);
    const u32 xs = argument(ctx, 1), ys = argument(ctx, 2), weights = argument(ctx, 3);
    const float scale = float_argument(ctx, 0), target = float_argument(ctx, 1);
    float sum = 0.0f;
    for (u32 index = 0u; index < count; ++index) {
        const float x = float_at(rt, xs + index * 4u);
        const float y = float_at(rt, ys + index * 4u);
        const float weight = float_at(rt, weights + index * 4u);
        sum = sum + psp_mul(weight, x * x + y * y);
    }
    give_float(ctx, psp_mul(target - sum, scale) + sum);
}

// Looks something up with 0x08944A70(a0..a3), configures the result and a1 by a3, then continues in 0x089426C4 with a0, a1,
// the result and a2.
void func_08944100(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), second = argument(ctx, 1), third = argument(ctx, 2), kind = argument(ctx, 3);
    u32 found;
    {
        GuestFrame frame(ctx, 0x20u);
        found = call(rt, ctx, 0x08944A70u, {first, second, third, kind});
        call(rt, ctx, 0x089466A0u, {found, kind, (kind + 1u) != 0u ? 1u : 0u});
        call(rt, ctx, 0x08957478u, {second, 0x7Fu, kind, 0x08CA2298u});
    }
    tail_call(ctx, 0x089426C4u, {first, second, 0u, 0u, 0x7Fu, found, third});
}

// For channel a1 (1..6) of the table object a0: when 0x089445D8 answers > 0, adds rate * a2 to the channel's signed level and
// stores the old limit if it is below that sum, else the larger of the sum and the channel's other limit.
void func_0894499C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const s32 channel = signed_of(argument(ctx, 1));
    const u32 weight = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 levels = word(rt, table + 8u);
    if (channel <= 0) {
        give(ctx, 1u);  // the `channel < 7` test
        return;
    }
    if (channel >= 7) {
        give(ctx, 0u);
        return;
    }
    const s32 answer = signed_of(call(rt, ctx, 0x089445D8u, {table, static_cast<u32>(channel), weight}));
    if (answer <= 0) return;
    const u32 index = static_cast<u32>(channel) - 1u;
    const u32 cell = levels + index;
    const u32 level = static_cast<u32>(s8_at(rt, cell + 0x540u));
    const u32 rate = static_cast<u32>(s8_at(rt, 0x08CF2AE0u + index));
    const s32 sum = signed_of(level + rate * weight);
    s32 limit, floor;
    if (index == 1u) {
        const u32 record = word(rt, table + 0xCu) + 0x270u;
        limit = signed_of(u8_at(rt, record + 0x17u));
        floor = signed_of(u8_at(rt, record + 0x16u));
    } else {
        limit = s8_at(rt, 0x08CF2AE8u + index);
        floor = s8_at(rt, 0x08CF2AF0u + index);
    }
    const s32 larger = sum > floor ? sum : floor;
    const bool below = limit < sum;
    put8(rt, cell + 0x540u, static_cast<u32>(below ? limit : larger));
    give(ctx, below ? 1u : 0u);
}

// For the four records of object a0: takes the length of the pair at +0x2C / +0x30, stores a 0..1 intensity at +0x70 and,
// when it is not zero, the result of 0x08B4A430(-first, second) at +0x28 (else 0).
void func_08946C70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const float slope = float_of(0x3ECCCCCDu);  // 0.4
    const float high = float_of(0x4031C71Du);   // 2.7778
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 record = call(rt, ctx, 0x08955300u, {object, index});
        const float along = float_at(rt, record + 0x30u);
        const float across = float_at(rt, record + 0x2Cu);
        const float length = call_float(rt, ctx, 0x08B49D7Cu, {}, {across * across + along * along});
        float intensity = 1.0f;
        if (!(high <= length)) {
            const float low = float_of(0x3E8E38E4u);  // 0.2778
            intensity = length <= low ? 0.0f : (length - low) * slope;
        }
        put_float(rt, record + 0x70u, intensity);
        float angle = 0.0f;
        if (!(intensity == 0.0f)) angle = call_float(rt, ctx, 0x08B4A430u, {}, {-across, along});
        put_float(rt, record + 0x28u, angle);
    }
}

// Adds the magnitudes of the float at +0x34 of records 0 and 1 of a0, stores a level derived from their mean at a1 and
// returns a quarter of the float at +0x5F4 of the car (word at a0 + 8).
void func_08947918(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 car = word(rt, object + 8u);
    float total = 0.0f;
    for (u32 index = 0u; index != 2u; ++index) {
        const u32 record = call(rt, ctx, 0x08955300u, {object, index});
        float value = float_at(rt, record + 0x34u);
        if (value < 0.0f) value = -value;
        total = total + value;
    }
    put_float(rt, out, total * 0.5f * float_of(0x3C449BA5u) + float_of(0x3ECCCCCDu));
    give_float(ctx, float_at(rt, car + 0x5F4u) * 0.25f);
}

// Adds f12, scaled by the global factor at 0x08CF2EC0, to the signed byte at +0x77D of the object at a0 + 8, clamped to
// -100..100.
void func_08947B50(Runtime &rt, AllegrexContext &ctx) {
    const float factor = float_at(rt, 0x08CF2EC0u);
    const u32 block = word(rt, argument(ctx, 0) + 8u) + 0x778u;
    const u32 current = static_cast<u32>(s8_at(rt, block + 5u));
    const u32 delta = static_cast<u32>(gt::trunc_word(psp_mul(factor, float_argument(ctx, 0))));
    const s32 sum = signed_of(current + delta);
    s32 clamped = 100;
    if (sum < 101) clamped = sum < -100 ? -100 : static_cast<s8>(sum);
    put8(rt, block + 5u, static_cast<u32>(clamped));
    give(ctx, sum < -100 ? 1u : 0u);
}

// Moves a damped spring (position +0x594, speed +0x598 of the car at a0 + 8) towards the s16 at +0x58E; a1 (a byte) selects
// the soft constants, zero the stiff ones. The time step comes from 0x0895549C.
void func_08949DE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 soft = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 car = word(rt, object + 8u);
    const float target = static_cast<float>(s16_at(rt, car + 0x58Eu));
    const u32 position = car + 0x594u;
    const u32 speed = car + 0x598u;
    float stiffness = 100.0f, damping = 20.0f;
    if (soft == 0u) {
        stiffness = 1000.0f;
        damping = 50.0f;
    }
    const float offset = target - float_at(rt, position);
    const float drag = damping * float_at(rt, speed);
    const float acceleration = stiffness * offset - drag;
    give(ctx, car);
    const float step = call_float(rt, ctx, 0x0895549Cu, {object, soft});
    const float new_speed = float_at(rt, speed) + psp_mul(acceleration, step);
    put_float(rt, speed, new_speed);
    const float moved = psp_mul(step, new_speed);
    put_float(rt, position, float_at(rt, position) + moved);
}

// Unless 0x0895E3F4(a0) answers -1, updates the state bytes +0x5F9 / +0x74F of the car at a0 + 8 from that answer and
// continues in 0x0895DCAC(a0, answer).
void func_08949F44(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 wanted;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 car = word(rt, object + 8u);
        wanted = call(rt, ctx, 0x0895E3F4u, {object});
        if (wanted == 0xFFFFFFFFu) return;
        const u32 state = u8_at(rt, car + 0x5F9u);
        give(ctx, state);
        if (state != 0u) {
            give(ctx, 2u);
            if (wanted == 0u || u8_at(rt, car + 0x5F8u) == 0u) {
                put8(rt, car + 0x5F9u, 2u);
            } else {
                const u32 answer = call(rt, ctx, 0x0895BBB4u, {word(rt, object + 0xCu) + 0x270u});
                if (answer == 0u) put8(rt, car + 0x5F9u, 3u);
                const s32 current = signed_of(u8_at(rt, car + 0x5F8u));
                if (current < signed_of(wanted)) {
                    put8(rt, car + 0x74Fu, 1u);
                    give(ctx, 1u);
                } else {
                    const bool lower = signed_of(wanted) < current;
                    give(ctx, lower ? 1u : 0u);
                    if (lower) put8(rt, car + 0x74Fu, 0xFFu);
                }
            }
        }
    }
    tail_call(ctx, 0x0895DCACu, {object, wanted});
}

// Builds the array of a1 elements (0x2100 bytes each, count stored before the first) for the container a0: constructs each
// element, stores the array at +4 and the count at +8, then clears words +4 and +8 of every element.
void func_0894CD28(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 block = call(rt, ctx, 0x08B6461Cu, {count * 0x2100u + 8u});
    const u32 elements = block + 8u;
    put(rt, block + 4u, count);
    if (count != 0u) {
        for (u32 index = 0u; index != count; ++index) {
            const u32 element = elements + index * 0x2100u;
            put(rt, element, 0x08CC6828u);
            put(rt, element + 8u, 0u);
            call(rt, ctx, 0x08958324u, {element + 0x19B0u});
            for (u32 part = 0u; part != 4u; ++part) call(rt, ctx, 0x089545BCu, {element + 0x1E70u + part * 0x38u});
            call(rt, ctx, 0x08949AECu, {element + 0x2000u});
        }
    }
    put(rt, container + 4u, elements);
    put(rt, container + 8u, count);
    if (signed_of(count) <= 0) return;
    for (u32 index = 0u; index != count; ++index) {
        const u32 offset = index * 0x2100u;
        put(rt, word(rt, container + 4u) + offset + 4u, 0u);
        const u32 element = word(rt, container + 4u) + offset;
        put(rt, element + 8u, 0u);
        give(ctx, element);
    }
}

// Places entry a1 of the list a0: at position a2 (z negated) with heading a3[1], advanced by t0 steps when t0 > 0.
// Returns 1, or 0 when the index is out of range or the system (0x0894CF40) is not ready.
void func_0894D484(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0), index = argument(ctx, 1);
    const u32 position = argument(ctx, 2), rotation = argument(ctx, 3);
    const s32 steps = signed_of(argument(ctx, 4));
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(index) >= s32_at(rt, list + 8u)) {
        give(ctx, 0u);
        return;
    }
    const u32 system = call(rt, ctx, 0x0894CF40u);
    if (word(rt, system + 4u) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, system + 8u, 0u);
    const u32 object = call(rt, ctx, 0x0894CFF8u, {list, index});
    const float z = -float_at(rt, position + 8u);
    const float y = float_at(rt, position + 4u);
    const float heading = float_at(rt, rotation + 4u);
    const float x = float_at(rt, position);
    // The original does not set a1 here: it is passed on as the last call left it.
    call(rt, ctx, 0x08941510u, {object, argument(ctx, 1), 0xFFFFFFFFu, 0xFFFFFFFFu, 0u}, {x, z, y, heading});
    call(rt, ctx, 0x089559B8u, {object}, {0.0f});
    if (steps > 0) call(rt, ctx, 0x08940610u, {object}, {static_cast<float>(steps) * float_of(0x3E8E38E4u)});
    call(rt, ctx, 0x08945EE8u, {object});
    call(rt, ctx, 0x08956540u, {object});
    call(rt, ctx, 0x089567C0u, {object});
    call(rt, ctx, 0x08956B20u, {object});
    call(rt, ctx, 0x0895900Cu, {list, index});
    give(ctx, 1u);
}

// Updates the type byte (+3 of the record) of entry a1 of the list a0 to what 0x0894D2C0(a2) says, notifying the list when
// type 4 is left or entered; with a3 != 0 also calls 0x089405AC(entry, a3, t0). Returns 1, or 0 when it cannot.
void func_0894D9D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0), index = argument(ctx, 1), source = argument(ctx, 2);
    const u32 extra = argument(ctx, 3), extra_option = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(index) >= s32_at(rt, list + 8u)) {
        give(ctx, 0u);
        return;
    }
    const u32 system = call(rt, ctx, 0x0894CF40u);
    if (word(rt, system + 4u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x0894CFF8u, {list, index});
    const u32 record = word(rt, entry + 8u);
    const u32 type = call(rt, ctx, 0x0894D2C0u, {source});
    const s32 old_type = s8_at(rt, record + 3u);
    if (type != static_cast<u32>(old_type)) {
        if (old_type == 4) {
            call(rt, ctx, 0x08958DF8u, {list, index});
        } else if (type == 4u) {
            call(rt, ctx, 0x08958E98u, {list, index});
        }
        put8(rt, record + 3u, type);
    }
    give(ctx, 1u);
    if (extra != 0u) {
        call(rt, ctx, 0x089405ACu, {entry, extra, extra_option});
        give(ctx, 1u);
    }
}

} // namespace st_089424EC
} // namespace gt::game

GT_DECOMP(0x089424ECu, gt::game::st_089424EC::func_089424EC, gt::ReturnKind::Float);
GT_DECOMP(0x08944100u, gt::game::st_089424EC::func_08944100, gt::ReturnKind::Word);
GT_DECOMP(0x0894499Cu, gt::game::st_089424EC::func_0894499C, gt::ReturnKind::Word);
GT_DECOMP(0x08946C70u, gt::game::st_089424EC::func_08946C70, gt::ReturnKind::Word);
GT_DECOMP(0x08947918u, gt::game::st_089424EC::func_08947918, gt::ReturnKind::Float);
GT_DECOMP(0x08947B50u, gt::game::st_089424EC::func_08947B50, gt::ReturnKind::Word);
GT_DECOMP(0x08949DE0u, gt::game::st_089424EC::func_08949DE0, gt::ReturnKind::Word);
GT_DECOMP(0x08949F44u, gt::game::st_089424EC::func_08949F44, gt::ReturnKind::Word);
GT_DECOMP(0x0894CD28u, gt::game::st_089424EC::func_0894CD28, gt::ReturnKind::Word);
GT_DECOMP(0x0894D484u, gt::game::st_089424EC::func_0894D484, gt::ReturnKind::Word);
GT_DECOMP(0x0894D9D0u, gt::game::st_089424EC::func_0894D9D0, gt::ReturnKind::Word);
