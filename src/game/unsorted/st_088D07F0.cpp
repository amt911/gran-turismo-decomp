// Structured rewrites of functions from 088D07F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0884.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Splits the float argument against the period 0x088FB028(source) returns: a count (index, +1 above the period, -1 below zero) goes
// to +0x10..+0x1C of the object (a0) and the wrapped value to the floats at +0 and +4. a1 = index, a2 = source, f12 = value.
GT_FUNCTION(0x088D07F0u, func_088D07F0, Void, (Game &game, Ptr<Object_0888C228_1> self, u32 index, u32 source, float value)) {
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
    self->f10 = count;
    self->f0 = wrapped;
    self->f4 = wrapped;
    self->f1C = count;
    self->f18 = count;
    self->f14 = count;
}

// Sets the byte at +0x25 of the object (a0); when the low byte of the flag (a1) is 1, also +0x27 = 1 and copies +0x78 to +0x74.
GT_FUNCTION(0x088D08B8u, func_088D08B8, Void, (Game &game, Ptr<Object_0888C228_1> object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    object->f25 = 1u;
    if (flag != 1u) {
        return;
    }
    const u32 field_78 = object->f78;
    object->f27 = flag;
    object->f74 = field_78;
}

// Sets the byte at +0x25 of the object (a0) and stores the value (a1) at +0x74; when the low byte of a2 is 1, also stores it at +0x27,
// the value at +0x194, and at +0x7C when it is below what is there (unsigned).
GT_FUNCTION(0x088D08E0u, func_088D08E0, Void, (Game &game, Ptr<Object_0888C228_1> object, u32 value, u32 a2)) {
    object->f25 = 1u;
    const u32 flag = a2 & 0xFFu;
    object->f74 = value;
    if (flag != 1u) {
        return;
    }
    const u32 lowest = object->f7C;
    object->f27 = flag;
    const bool below = value < lowest;
    object->f194 = value;
    if (below) object->f7C = value;
}

// Returns 1 when the words at +0x78 and +0x7C of the object (a0) are equal and are not 0x481907FF.
GT_FUNCTION(0x088D09E8u, func_088D09E8, Word, (Game &game, Ptr<Object_088D09E8> object)) {
    const u32 field_7C = object->f7C;
    const u32 field_78 = object->f78;
    return field_78 == field_7C && field_78 != 0x481907FFu ? 1u : 0u;
}

// Counts down the positive counter at +0x4C of the object (a0); returns 1 on the step that reaches zero.
GT_FUNCTION(0x088D0AB4u, func_088D0AB4, Word, (Game &game, Ptr<Object_0888C228_1> object)) {
    const s32 count = signed_of(object->f4C);
    u32 expired = 0u;
    if (count > 0) {
        object->f4C = static_cast<u32>(count - 1);
        if (count == 1) expired = 1u;
    }
    return expired;
}

// Returns 0x088D201C(a1) plus the float argument, in sixtieths, converted to thousandths (truncated).
GT_FUNCTION(0x088D0C80u, func_088D0C80, Word, (Game &game, Ptr<Object_0888C228_1>, u32 a1, float ticks)) {
    Frame frame(game, 0x20u);
    const u32 base = func_088D201C(game, a1);
    const float thousandths = ticks / 60.0f * 1000.0f;
    return base + static_cast<u32>(gt::trunc_word(thousandths));
}

// When the record (a0) is enabled (+0x34) and has entries (+0x2C): samples the last one of the object a2 (0x088FAE64, 0x088FB17C),
// converts it with 0x088D0C80, runs 0x088D0934 with a3 if the byte at a1 is set, and stores the result at +0x140.
GT_FUNCTION(0x088D1034u, func_088D1034, Void, (Game &game, Ptr<Object_0888C228_1> record, Ptr<u8> pointer, Ptr<Object_08898918_1> source, u32 extra)) {
    Frame frame(game, 0x20u);
    if (record->f34 == 0u) {
        return;
    }
    const u32 count = record->f2C;
    if (count == 0u) {
        return;
    }
    const float sample = func_088FAE64(game, source, count - 1u, 0u);
    const float upper = record->f4;
    const float lower = record->f0;
    const float mapped = func_088FB17C(game, source, sample, upper, lower);
    const u32 converted = func_088D0C80(game, record, pointer, mapped);
    const u32 enabled = *pointer;
    if (enabled != 0u) func_088D0934(game, record, extra, converted);
    record->f140 = converted;
}

// Per-object state machine on holder->+0x54 (a0 = holder, a1 = passed on to 0x088D0F38, a2 = context, a3 = object used by the
// angle helpers): counts the scene's active indices, turns three values of the list into angles and moves to the next state.
GT_FUNCTION(0x088D13E0u, func_088D13E0, Void, (Game &game, Ptr<Object_0888C228_1> holder, u32 param, Ptr<Object_08865F04_2> context, Ptr<Object_08898918_1> object)) {
    Frame frame(game, 0x80u);

    const Ptr<Object_088D13E0_scene> scene = func_088DCD28(game, context, param);
    const s32 count = signed_of(call_virtual(game, scene, 0x8Cu, {scene}).v0);
    const Ptr<Object_08865F04_2> inner = word(game, context + 0x14Cu);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    const u32 list = call_virtual(game, inner, 0x2Cu, {inner}).v0;
    put(game, frame.at(0x30u), context->f5E8.f28.fC);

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
    const float heading = holder->f0;
    put_float(game, frame.at(8u), angle2);
    const float first_delta = func_088FB100(game, pointer_cast<Object_088FB100>(object), 0u, start, heading);
    const float second_delta =
        func_088FB100(game, pointer_cast<Object_088FB100>(object), 0u, float_at(game, frame.at(8u)), holder->f0);

    const u32 state = holder->f54;
    // What the jump through the table at 0x08C89E94 leaves as the return value: the entry's address.

    switch (state) {
    case 1u:
        holder->f54 = 2u;
        return;
    case 2u: {
        if (func_088D0F38(game, holder, param, context) != 0u) {
            holder->f54 = 3u;
        }
        const u32 crossed = func_088FB144(game, pointer_cast<Object_088FB144>(object), float_at(game, frame.at(8u)), holder->f4, holder->f0);
        if (crossed != 0u) {
            holder->f54 = 5u;
            return;
        }
        if (inside != 0) return;
        holder->f54 = 5u;
        if (std::fabs(first_delta) < std::fabs(second_delta)) {
            holder->f54 = 6u;
        }
        return;
    }
    case 3u:
        holder->f54 = 4u;
        return;
    case 4u:
        if (func_088D0F38(game, holder, param, context) != 0u) return;
        holder->f54 = 2u;
        return;
    case 5u:
    case 6u:
        holder->f54 = 0u;
        return;
    default:
        break;
    }

    // State 0, and any state above 6.
    if (inside == 0) return;
    const s32 past_first = signed_of(func_088FB144(game, pointer_cast<Object_088FB144>(object), float_at(game, frame.at(0u)), holder->f4, holder->f0));
    if (past_first > 0) {
        holder->f54 = 1u;
        return;
    }
    const s32 past_second = signed_of(func_088FB144(game, pointer_cast<Object_088FB144>(object), float_at(game, frame.at(4u)), holder->f4, holder->f0));
    if (past_second < 0) {
        holder->f54 = 1u;
        return;
    }
    if (count == inside) {
        const float range =
            func_088FB100(game, pointer_cast<Object_088FB100>(object), 0u, float_at(game, frame.at(4u)), float_at(game, frame.at(0u)));
        const float offset =
            func_088FB100(game, pointer_cast<Object_088FB100>(object), 0u, holder->f0, float_at(game, frame.at(0u)));
        if (offset < range) {
            if (0.0f < offset) {
                holder->f54 = 1u;
                return;
            }
        }
    }

    if (inside <= 0) return;
    func_088D390C(game, word(game, frame.at(0x30u)), frame.at(0xCu), frame.at(0x18u), 6u, holder->f0, 0.0f);
    const Ptr<Object_088D13E0_vtable> vtable = scene->f0;
    const u32 method = vtable->f3C;
    low_word_before(game, method);
    const Ptr<Object_088D13E0_bounds> bounds = call_address(game, method, {scene}).v0;
    const float span = bounds->f4 - float_at(game, frame.at(0x1Cu));
    // a1 goes on to 0x088D2DE0 as the virtual call left it.
    const float movement = func_088D2DE0(game, span);
    if (!(std::fabs(first_delta) < std::fabs(second_delta))) return;
    if (float_of(0x3FB2B8C3u) < std::fabs(movement)) holder->f54 = 1u;
}

// Copies three words from the source (a1) to the destination (a0) and returns the destination.
GT_FUNCTION(0x088D1DACu, func_088D1DAC, Void, (Game &game, Ptr<Object_088D1D90> destination, Ptr<Object_088D1D90> source)) {
    const u32 first = source->f0;
    const u32 third = source->f8;
    const u32 second = source->f4;
    destination->f0 = first;
    destination->f4 = second;
    destination->f8 = third;
}

// Gathers the first word of the sixteen 12-byte entries at +0x23C of the object (a0) into the array at a1.
GT_FUNCTION(0x088D2674u, func_088D2674, Void, (Game &game, Ptr<Object_088D1858_2> a0, Ptr<u32> out)) {
    const Ptr<Object_088D2674_entries> entries = a0 + 0x23Cu;
    u32 value = 0u;
    for (u32 i = 0u; i < 16u; ++i) {
        value = entries[i].f0;
        out[i] = value;
    }
}

// Clears the four bytes at +0x58 of the block the holder (a0) points to.
GT_FUNCTION(0x088D4D24u, func_088D4D24, Word, (Game &game, Ptr<Object_08861CB0_1> holder)) {
    Ptr<Object_08847958_result> address = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        address = holder->f0 + i;
        address->f58 = 0u;
    }
    return address;
}

// Sets the byte at +0x4E of the table the holder (a0) points to and copies four halfwords from a1 to its +0x40.
GT_FUNCTION(0x088D4D48u, func_088D4D48, Void, (Game &game, Ptr<Object_08861CB0_1> holder, Ptr<u16> source)) {
    holder->f0->f4E = 1u;
    Ptr<Object_088D5AA8_result> table = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        table = holder->f0;
        const u32 value = source[i];
        table->f40[i] = value;
    }
}

} // namespace gt::game
