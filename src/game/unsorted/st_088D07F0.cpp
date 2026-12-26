// Structured rewrites of functions from 088D07F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Splits the float argument against the period 0x088FB028(source) returns: a count (index, +1 above the period, -1 below zero) goes
// to +0x10..+0x1C of the object (a0) and the wrapped value to the floats at +0 and +4. a1 = index, a2 = source, f12 = value.
GT_FUNCTION(0x088D07F0u, func_088D07F0, Void, (Game &game, u32 self, u32 index, u32 source, float value)) {
    Frame frame(game, 0x30u);
    u32 count = index;
    float wrapped = value;
    if (func_088FB028(game, source) < value) {
        count = index + 1u;
        wrapped = value - func_088FB028(game, source);
    }
    if (value < 0.0f) {
        count -= 1u;
        wrapped = value + func_088FB028(game, source);
    }
    put(game, self + 0x10u, count);
    put_float(game, self, wrapped);
    put_float(game, self + 4u, wrapped);
    put(game, self + 0x1Cu, count);
    put(game, self + 0x18u, count);
    put(game, self + 0x14u, count);
}

// Sets the byte at +0x25 of the object (a0); when the low byte of the flag (a1) is 1, also +0x27 = 1 and copies +0x78 to +0x74.
GT_FUNCTION(0x088D08B8u, func_088D08B8, Void, (Game &game, u32 object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    put8(game, object + 0x25u, 1u);
    if (flag != 1u) {
        return;
    }
    const u32 field_78 = word(game, object + 0x78u);
    put8(game, object + 0x27u, flag);
    put(game, object + 0x74u, field_78);
}

// Sets the byte at +0x25 of the object (a0) and stores the value (a1) at +0x74; when the low byte of a2 is 1, also stores it at +0x27,
// the value at +0x194, and at +0x7C when it is below what is there (unsigned).
GT_FUNCTION(0x088D08E0u, func_088D08E0, Void, (Game &game, u32 object, u32 value, u32 a2)) {
    put8(game, object + 0x25u, 1u);
    const u32 flag = a2 & 0xFFu;
    put(game, object + 0x74u, value);
    if (flag != 1u) {
        return;
    }
    const u32 lowest = word(game, object + 0x7Cu);
    put8(game, object + 0x27u, flag);
    const bool below = value < lowest;
    put(game, object + 0x194u, value);
    if (below) put(game, object + 0x7Cu, value);
}

// Returns 1 when the words at +0x78 and +0x7C of the object (a0) are equal and are not 0x481907FF.
GT_FUNCTION(0x088D09E8u, func_088D09E8, Word, (Game &game, u32 object)) {
    const u32 field_7C = word(game, object + 0x7Cu);
    const u32 field_78 = word(game, object + 0x78u);
    return field_78 == field_7C && field_78 != 0x481907FFu ? 1u : 0u;
}

// Counts down the positive counter at +0x4C of the object (a0); returns 1 on the step that reaches zero.
GT_FUNCTION(0x088D0AB4u, func_088D0AB4, Word, (Game &game, u32 object)) {
    const s32 count = s32_at(game, object + 0x4Cu);
    u32 expired = 0u;
    if (count > 0) {
        put(game, object + 0x4Cu, static_cast<u32>(count - 1));
        if (count == 1) expired = 1u;
    }
    return expired;
}

// Returns 0x088D201C(a1) plus the float argument, in sixtieths, converted to thousandths (truncated).
GT_FUNCTION(0x088D0C80u, func_088D0C80, Word, (Game &game, u32, u32 a1, float ticks)) {
    Frame frame(game, 0x20u);
    const u32 base = func_088D201C(game, a1);
    const float thousandths = ticks / 60.0f * 1000.0f;
    return base + static_cast<u32>(gt::trunc_word(thousandths));
}

// When the record (a0) is enabled (+0x34) and has entries (+0x2C): samples the last one of the object a2 (0x088FAE64, 0x088FB17C),
// converts it with 0x088D0C80, runs 0x088D0934 with a3 if the byte at a1 is set, and stores the result at +0x140.
GT_FUNCTION(0x088D1034u, func_088D1034, Void, (Game &game, u32 record, u32 pointer, u32 source, u32 extra)) {
    Frame frame(game, 0x20u);
    if (u8_at(game, record + 0x34u) == 0u) {
        return;
    }
    const u32 count = word(game, record + 0x2Cu);
    if (count == 0u) {
        return;
    }
    const float sample = func_088FAE64(game, source, count - 1u, 0u);
    const float upper = float_at(game, record + 4u);
    const float lower = float_at(game, record);
    const float mapped = func_088FB17C(game, source, sample, upper, lower);
    const u32 converted = func_088D0C80(game, record, pointer, mapped);
    const u32 enabled = u8_at(game, pointer);
    if (enabled != 0u) func_088D0934(game, record, extra, converted);
    put(game, record + 0x140u, converted);
}

// Per-object state machine on holder->+0x54 (a0 = holder, a1 = passed on to 0x088D0F38, a2 = context, a3 = object used by the
// angle helpers): counts the scene's active indices, turns three values of the list into angles and moves to the next state.
GT_FUNCTION(0x088D13E0u, func_088D13E0, Void, (Game &game, u32 holder, u32 param, u32 context, u32 object)) {
    Frame frame(game, 0x80u);

    const u32 scene = func_088DCD28(game, context, param);
    const s32 count = signed_of(call_virtual(game, scene, 0x8Cu, {scene}).v0);
    const u32 inner = word(game, context + 0x14Cu);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    const u32 list = call_virtual(game, inner, 0x2Cu, {inner}).v0;
    put(game, frame.at(0x30u), word(game, context + 0x61Cu));

    s32 inside = 0;
    for (s32 index = 0; index < count; ++index) {
        if (call_virtual(game, scene, 0x94u, {scene, static_cast<u32>(index)}).v0 != 0u) ++inside;
    }

    call_virtual(game, list, 0x34u, {list, frame.at(0u)});
    call_virtual(game, list, 0x3Cu, {list, frame.at(4u)});
    call_virtual(game, list, 0x40u, {list, frame.at(8u)});

    const float raw0 = float_at(game, frame.at(0u));
    const float angle0 = func_088FB0C8(game, object, raw0);
    const float raw1 = float_at(game, frame.at(4u));
    put_float(game, frame.at(0u), angle0);
    const float angle1 = func_088FB0C8(game, object, raw1);
    const float raw2 = float_at(game, frame.at(8u));
    put_float(game, frame.at(4u), angle1);
    const float angle2 = func_088FB0C8(game, object, raw2);
    const float start = float_at(game, frame.at(0u));
    const float heading = float_at(game, holder);
    put_float(game, frame.at(8u), angle2);
    const float first_delta = func_088FB100(game, object, 0u, start, heading);
    const float second_delta =
        func_088FB100(game, object, 0u, float_at(game, frame.at(8u)), float_at(game, holder));

    const u32 state = word(game, holder + 0x54u);
    // What the jump through the table at 0x08C89E94 leaves as the return value: the entry's address.

    switch (state) {
    case 1u:
        put(game, holder + 0x54u, 2u);
        return;
    case 2u: {
        if (func_088D0F38(game, holder, param, context) != 0u) {
            put(game, holder + 0x54u, 3u);
        }
        const u32 crossed = func_088FB144(game, object, float_at(game, frame.at(8u)), float_at(game, holder + 4u), float_at(game, holder));
        if (crossed != 0u) {
            put(game, holder + 0x54u, 5u);
            return;
        }
        if (inside != 0) return;
        put(game, holder + 0x54u, 5u);
        if (std::fabs(first_delta) < std::fabs(second_delta)) {
            put(game, holder + 0x54u, 6u);
        }
        return;
    }
    case 3u:
        put(game, holder + 0x54u, 4u);
        return;
    case 4u:
        if (func_088D0F38(game, holder, param, context) != 0u) return;
        put(game, holder + 0x54u, 2u);
        return;
    case 5u:
    case 6u:
        put(game, holder + 0x54u, 0u);
        return;
    default:
        break;
    }

    // State 0, and any state above 6.
    if (inside == 0) return;
    const s32 past_first = signed_of(func_088FB144(game, object, float_at(game, frame.at(0u)), float_at(game, holder + 4u), float_at(game, holder)));
    if (past_first > 0) {
        put(game, holder + 0x54u, 1u);
        return;
    }
    const s32 past_second = signed_of(func_088FB144(game, object, float_at(game, frame.at(4u)), float_at(game, holder + 4u), float_at(game, holder)));
    if (past_second < 0) {
        put(game, holder + 0x54u, 1u);
        return;
    }
    if (count == inside) {
        const float range =
            func_088FB100(game, object, 0u, float_at(game, frame.at(4u)), float_at(game, frame.at(0u)));
        const float offset =
            func_088FB100(game, object, 0u, float_at(game, holder), float_at(game, frame.at(0u)));
        if (offset < range) {
            if (0.0f < offset) {
                put(game, holder + 0x54u, 1u);
                return;
            }
        }
    }

    if (inside <= 0) return;
    func_088D390C(game, word(game, frame.at(0x30u)), frame.at(0xCu), frame.at(0x18u), 6u, float_at(game, holder), 0.0f);
    const u32 vtable = word(game, scene);
    const u32 method = word(game, vtable + 0x3Cu);
    low_word_before(game, method);
    const u32 bounds = call_address(game, method, {scene}).v0;
    const float span = float_at(game, bounds + 4u) - float_at(game, frame.at(0x1Cu));
    // a1 goes on to 0x088D2DE0 as the virtual call left it.
    const float movement = func_088D2DE0(game, span);
    if (!(std::fabs(first_delta) < std::fabs(second_delta))) return;
    if (float_of(0x3FB2B8C3u) < std::fabs(movement)) put(game, holder + 0x54u, 1u);
}

// Copies three words from the source (a1) to the destination (a0) and returns the destination.
GT_FUNCTION(0x088D1DACu, func_088D1DAC, Void, (Game &game, u32 destination, u32 source)) {
    const u32 first = word(game, source);
    const u32 third = word(game, source + 8u);
    const u32 second = word(game, source + 4u);
    put(game, destination, first);
    put(game, destination + 4u, second);
    put(game, destination + 8u, third);
}

// Gathers the first word of the sixteen 12-byte entries at +0x23C of the object (a0) into the array at a1.
GT_FUNCTION(0x088D2674u, func_088D2674, Void, (Game &game, u32 a0, u32 out)) {
    const u32 entries = a0 + 0x23Cu;
    u32 value = 0u;
    for (u32 i = 0u; i < 16u; ++i) {
        value = word(game, entries + i * 0xCu);
        put(game, out + i * 4u, value);
    }
}

// Clears the four bytes at +0x58 of the block the holder (a0) points to.
GT_FUNCTION(0x088D4D24u, func_088D4D24, Word, (Game &game, u32 holder)) {
    u32 address = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        address = word(game, holder) + i;
        put8(game, address + 0x58u, 0u);
    }
    return address;
}

// Sets the byte at +0x4E of the table the holder (a0) points to and copies four halfwords from a1 to its +0x40.
GT_FUNCTION(0x088D4D48u, func_088D4D48, Void, (Game &game, u32 holder, u32 source)) {
    put8(game, word(game, holder) + 0x4Eu, 1u);
    u32 table = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        table = word(game, holder);
        const u32 value = u16_at(game, source + i * 2u);
        put16(game, table + 0x40u + i * 2u, value);
    }
}

} // namespace gt::game
