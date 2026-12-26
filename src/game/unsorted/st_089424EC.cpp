// Structured rewrites of functions from 089424EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089424EC {

using namespace gt::game::structured;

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

} // namespace st_089424EC
} // namespace gt::game

namespace gt::game {

using namespace structured;

// For channel a1 (1..6) of the table object a0: when 0x089445D8 answers > 0, adds rate * a2 to the channel's signed level and
// stores the old limit if it is below that sum, else the larger of the sum and the channel's other limit.
GT_FUNCTION(0x0894499Cu, func_0894499C, Void, (Game &game, u32 table, s32 channel, u32 weight)) {
    Frame frame(game, 0x20u);
    const u32 levels = word(game, table + 8u);
    if (channel <= 0 || channel >= 7) return;
    if (signed_of(func_089445D8(game, table, static_cast<u32>(channel))) <= 0) return;
    const u32 index = static_cast<u32>(channel) - 1u;
    const u32 cell = levels + index;
    const u32 level = static_cast<u32>(s8_at(game, cell + 0x540u));
    const u32 rate = static_cast<u32>(s8_at(game, 0x08CF2AE0u + index));
    const s32 sum = signed_of(level + rate * weight);
    s32 limit, floor;
    if (index == 1u) {
        const u32 record = word(game, table + 0xCu) + 0x270u;
        limit = signed_of(u8_at(game, record + 0x17u));
        floor = signed_of(u8_at(game, record + 0x16u));
    } else {
        limit = s8_at(game, 0x08CF2AE8u + index);
        floor = s8_at(game, 0x08CF2AF0u + index);
    }
    const s32 larger = sum > floor ? sum : floor;
    put8(game, cell + 0x540u, static_cast<u32>(limit < sum ? limit : larger));
}

} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089424EC;

// Looks something up with 0x08944A70(a0..a3), configures the result and a1 by a3, then continues in 0x089426C4 with a0, a1,
// the result and a2.
GT_FUNCTION(0x08944100u, func_08944100, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 first = a0, second = a1, third = a2, kind = a3;
    u32 found;
    {
        Frame frame(game, 0x20u);
        found = func_08944A70(game);
        func_089466A0(game, found, kind, (kind + 1u) != 0u ? 1u : 0u);
        func_08957478(game, second, 0x7Fu, kind);
    }
    func_089426C4(game, first, second, 0u, 0u, 0x7Fu, found, third);
}

// For the four records of object a0: takes the length of the pair at +0x2C / +0x30, stores a 0..1 intensity at +0x70 and,
// when it is not zero, the result of 0x08B4A430(-first, second) at +0x28 (else 0).
GT_FUNCTION(0x08946C70u, func_08946C70, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const float slope = float_of(0x3ECCCCCDu);  // 0.4
    const float high = float_of(0x4031C71Du);   // 2.7778
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 record = func_08955300(game, object, index);
        const float along = float_at(game, record + 0x30u);
        const float across = float_at(game, record + 0x2Cu);
        const float length = func_08B49D7C(game, across * across + along * along);
        float intensity = 1.0f;
        if (!(high <= length)) {
            const float low = float_of(0x3E8E38E4u);  // 0.2778
            intensity = length <= low ? 0.0f : (length - low) * slope;
        }
        put_float(game, record + 0x70u, intensity);
        float angle = 0.0f;
        if (!(intensity == 0.0f)) angle = func_08B4A430(game, -across, along);
        put_float(game, record + 0x28u, angle);
    }
}

// Adds the magnitudes of the float at +0x34 of records 0 and 1 of a0, stores a level derived from their mean at a1 and
// returns a quarter of the float at +0x5F4 of the car (word at a0 + 8).
GT_FUNCTION(0x08947918u, func_08947918, Float, (Game &game, u32 object, u32 out)) {
    Frame frame(game, 0x30u);
    const u32 car = word(game, object + 8u);
    float total = 0.0f;
    for (u32 index = 0u; index != 2u; ++index) {
        const u32 record = func_08955300(game, object, index);
        float value = float_at(game, record + 0x34u);
        if (value < 0.0f) value = -value;
        total = total + value;
    }
    put_float(game, out, total * 0.5f * float_of(0x3C449BA5u) + float_of(0x3ECCCCCDu));
    return float_at(game, car + 0x5F4u) * 0.25f;
}

// Adds f12, scaled by the global factor at 0x08CF2EC0, to the signed byte at +0x77D of the object at a0 + 8, clamped to
// -100..100.
GT_FUNCTION(0x08947B50u, func_08947B50, Void, (Game &game, u32 a0, float f0)) {
    const float factor = float_at(game, 0x08CF2EC0u);
    const u32 block = word(game, a0 + 8u) + 0x778u;
    const u32 current = static_cast<u32>(s8_at(game, block + 5u));
    const u32 delta = static_cast<u32>(gt::trunc_word(psp_mul(factor, f0)));
    const s32 sum = signed_of(current + delta);
    s32 clamped = 100;
    if (sum < 101) clamped = sum < -100 ? -100 : static_cast<s8>(sum);
    put8(game, block + 5u, static_cast<u32>(clamped));
}

// Unless 0x0895E3F4(a0) answers -1, updates the state bytes +0x5F9 / +0x74F of the car at a0 + 8 from that answer and
// continues in 0x0895DCAC(a0, answer).
GT_FUNCTION(0x08949F44u, func_08949F44, Void, (Game &game, u32 object)) {
    u32 wanted;
    {
        Frame frame(game, 0x20u);
        const u32 car = word(game, object + 8u);
        wanted = func_0895E3F4(game, object);
        if (wanted == 0xFFFFFFFFu) return;
        const u32 state = u8_at(game, car + 0x5F9u);
        if (state != 0u) {
            if (wanted == 0u || u8_at(game, car + 0x5F8u) == 0u) {
                put8(game, car + 0x5F9u, 2u);
            } else {
                const u32 answer = func_0895BBB4(game, word(game, object + 0xCu) + 0x270u);
                if (answer == 0u) put8(game, car + 0x5F9u, 3u);
                const s32 current = signed_of(u8_at(game, car + 0x5F8u));
                if (current < signed_of(wanted)) {
                    put8(game, car + 0x74Fu, 1u);
                } else {
                    const bool lower = signed_of(wanted) < current;
                    if (lower) put8(game, car + 0x74Fu, 0xFFu);
                }
            }
        }
    }
    func_0895DCAC(game, object, wanted);
}

// Builds the array of a1 elements (0x2100 bytes each, count stored before the first) for the container a0: constructs each
// element, stores the array at +4 and the count at +8, then clears words +4 and +8 of every element.
GT_FUNCTION(0x0894CD28u, func_0894CD28, Void, (Game &game, u32 container, u32 count)) {
    Frame frame(game, 0x30u);
    const u32 block = static_cast<u32>(func_08B6461C(game, count * 0x2100u + 8u));
    const u32 elements = block + 8u;
    put(game, block + 4u, count);
    if (count != 0u) {
        for (u32 index = 0u; index != count; ++index) {
            const u32 element = elements + index * 0x2100u;
            put(game, element, 0x08CC6828u);
            put(game, element + 8u, 0u);
            func_08958324(game, element + 0x19B0u);
            for (u32 part = 0u; part != 4u; ++part) func_089545BC(game, element + 0x1E70u + part * 0x38u);
            func_08949AEC(game, element + 0x2000u);
        }
    }
    put(game, container + 4u, elements);
    put(game, container + 8u, count);
    if (signed_of(count) <= 0) return;
    for (u32 index = 0u; index != count; ++index) {
        const u32 offset = index * 0x2100u;
        put(game, word(game, container + 4u) + offset + 4u, 0u);
        const u32 element = word(game, container + 4u) + offset;
        put(game, element + 8u, 0u);
    }
}

// Updates the type byte (+3 of the record) of entry a1 of the list a0 to what 0x0894D2C0(a2) says, notifying the list when
// type 4 is left or entered; with a3 != 0 also calls 0x089405AC(entry, a3, t0). Returns 1, or 0 when it cannot.
GT_FUNCTION(0x0894D9D0u, func_0894D9D0, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 list = a0, index = a1, source = a2;
    const u32 extra = a3, extra_option = a4;
    Frame frame(game, 0x20u);
    if (signed_of(index) >= s32_at(game, list + 8u)) {
        return 0u;
    }
    const u32 system = func_0894CF40(game, a0, a1);
    if (word(game, system + 4u) == 0u) {
        return 0u;
    }
    const u32 entry = func_0894CFF8(game, list, index);
    const u32 record = word(game, entry + 8u);
    const u32 type = func_0894D2C0(game, source);
    const s32 old_type = s8_at(game, record + 3u);
    if (type != static_cast<u32>(old_type)) {
        if (old_type == 4) {
            func_08958DF8(game, list, index);
        } else if (type == 4u) {
            func_08958E98(game, list, index);
        }
        put8(game, record + 3u, type);
    }
    if (extra != 0u) {
        func_089405AC(game, entry, extra, extra_option);
        return 1u;
    }
    return 1u;
}

} // namespace gt::game

GT_DECOMP(0x0894D484u, gt::game::st_089424EC::func_0894D484, gt::ReturnKind::Word);
