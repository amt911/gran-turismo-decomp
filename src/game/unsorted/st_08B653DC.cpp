// Structured rewrites of functions from 08B653DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Unpacks the 64-bit values {a, b} and {c, d} (0x08B72314) and, when both class words are at least 2, answers 0x08B72440 on
// the two records; otherwise -1.
static u32 compare_unpacked_426(Game &game, u32 a0, u32 a1, u32 a2, u32 a3) {
    const u32 a = a0, b = a1, c = a2, d = a3;
    Frame frame(game, 0x50u);
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0x28u);
    put(game, frame.at(0u), a);
    put(game, frame.at(4u), b);
    put(game, frame.at(8u), c);
    put(game, frame.at(0xCu), d);
    func_08B72314(game, frame.at(0u), first);
    func_08B72314(game, frame.at(8u), second);
    if (word(game, first) < 2u || word(game, second) < 2u) {
        return 0xFFFFFFFFu;
    }
    return func_08B72440(game, first, second);
}

// Hands each node of the list at owner+0x18 to 0x08B64654, stopping at the first one 0x08B60804(node + 0xC, -1) reports as
// still in use; the head is then cleared.
GT_FUNCTION(0x08B653DCu, func_08B653DC, Void, (Game &game, u32 owner)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, owner + 0x18u);
    while (node != 0u) {
        if (func_08B60804(game, node + 0xCu, 0xFFFFFFFFu) != 0u) break;
        const u32 next = word(game, node);
        func_08B64654(game, node);
        node = next;
    }
    put(game, owner + 0x18u, 0u);
}

// Destructor of the object in a0: sets its vtable, empties its list, releases the pointer at +0x68 (unless it is the inline
// one at +0x24), destroys the member at +0x6C and ends in 0x08B64654(object).
GT_FUNCTION(0x08B6553Cu, func_08B6553C, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(game, object, 0x08CDC1B8u);
        func_08B6534C(game, object, 0u);
        func_08B653DC(game, object);
        const u32 pointer = word(game, object + 0x68u);
        if (pointer != object + 0x24u) {
            if (pointer != 0u) func_08B61FC0(game, pointer);
            put(game, object + 0x68u, 0u);
        }
        func_08B5D34C(game, object + 0x6Cu);
    }
    func_08B64654(game, object);
}

// Allocates a 0x10-byte node and links it at the head of the list at a0+0x18; a1 and a2 are stored at +4 and +8.
GT_FUNCTION(0x08B65608u, func_08B65608, Word, (Game &game, u32 list, u32 field_4, u32 field_8)) {
    Frame frame(game, 0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 node = static_cast<u32>(func_08B62344(game, 0x10u));
    const u32 head = word(game, list + 0x18u);
    put(game, node + 4u, field_4);
    put(game, node, head);
    put(game, node + 8u, field_8);
    put(game, list + 0x18u, node);
    put(game, node + 0xCu, 0u);
    return node;
}

// Sets the state words of the object in a0, then builds a local object, hands it to the member at +0x6C and destroys it.
GT_FUNCTION(0x08B658FCu, func_08B658FC, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object + 4u, 6u);
    put(game, object + 0xCu, 0x1002u);
    put(game, object + 8u, 0u);
    func_08B5E0EC(game, frame.at(0u));
    func_08B5D1E0(game, object + 0x6Cu, frame.at(0u));
    func_08B5D34C(game, frame.at(0u));
}

// a0 = an answer, a1 = an object, a2 = a value: builds the answer from the member at object+0x6C, gives the member the value
// and flags the object. Returns the answer.
GT_FUNCTION(0x08B6594Cu, func_08B6594C, Void, (Game &game, u32 answer, u32 object, u32 value)) {
    Frame frame(game, 0x20u);
    func_08B5C450(game, answer, object + 0x6Cu);
    func_08B5D1E0(game, object + 0x6Cu, value);
    func_08B6534C(game, object, 1u);
}

// Range reduction by pi/2 (fdlibm's rem_pio2f): writes the remainder of x (f12) to the two floats at a0 and returns the
// number of quarter turns.
GT_FUNCTION(0x08B6BAFCu, func_08B6BAFC, Word, (Game &game, u32 out, float x)) {
    const s32 hx = signed_of(bits_of(x));
    const s32 ix = signed_of(bits_of(x) & 0x7FFFFFFFu);
    Frame frame(game, 0x20u);

    if (ix <= 0x3F490FD8) {  // |x| <= pi / 4: nothing to reduce
        put_float(game, out, x);
        put(game, out + 4u, 0u);
        return 0u;
    }
    if (ix <= 0x4016CBE3) {  // |x| < 3 pi / 4: one quarter turn either way
        const bool near_half_pi = (static_cast<u32>(ix) & ~0xFu) == 0x3FC90FD0u;
        const float pio2_1 = float_at(game, 0x08CB6488u);
        if (hx > 0) {
            float z = x - pio2_1;
            float tail;
            if (near_half_pi) {
                z = z - float_at(game, 0x08CB6490u);
                tail = float_at(game, 0x08CB6494u);
            } else {
                tail = float_at(game, 0x08CB648Cu);
            }
            const float head = z - tail;
            put_float(game, out, head);
            put_float(game, out + 4u, (z - head) - tail);
            return 1u;
        } else {
            float z = x + pio2_1;
            float tail;
            if (near_half_pi) {
                z = z + float_at(game, 0x08CB6490u);
                tail = float_at(game, 0x08CB6494u);
            } else {
                tail = float_at(game, 0x08CB648Cu);
            }
            const float head = z + tail;
            put_float(game, out, head);
            put_float(game, out + 4u, (z - head) + tail);
            return 0xFFFFFFFFu;
        }
    }
    if (ix <= 0x43490F80) {  // medium size
        const float magnitude = func_08B663A4(game, x);
        const float inverse = float_at(game, 0x08CB6498u);
        const float half = float_at(game, 0x08CB649Cu);
        s32 turns = gt::trunc_word(magnitude * inverse + half);
        const float count = static_cast<float>(turns);
        float rest = magnitude + count * float_at(game, 0x08CB64A0u);
        float correction = count * float_at(game, 0x08CB648Cu);
        const bool refine = turns >= 0x20 ||
            (static_cast<u32>(ix) & ~0xFFu) == word(game, 0x08C96550u + static_cast<u32>(turns) * 4u - 4u);
        const float first = rest - correction;
        put_float(game, out, first);
        const s32 exponent = ix >> 23;
        if (refine && exponent - signed_of(bit_field(bits_of(first), 23, 8)) >= 9) {
            // Too much cancellation: take more bits of pi / 2.
            const float part = count * float_at(game, 0x08CB6490u);
            const float part_tail = count * float_at(game, 0x08CB6494u);
            const float previous = rest;
            rest = previous - part;
            correction = part_tail - ((previous - rest) - part);
            const float second = rest - correction;
            put_float(game, out, second);
            if (exponent - signed_of(bit_field(bits_of(second), 23, 8)) >= 0x1A) {
                const float last = count * float_at(game, 0x08CB64A4u);
                const float last_tail = count * float_at(game, 0x08CB64A8u);
                const float before = rest;
                rest = before - last;
                correction = last_tail - ((before - rest) - last);
                put_float(game, out, rest - correction);
            }
        }
        const float head = float_at(game, out);
        const float tail = (rest - head) - correction;
        put_float(game, out + 4u, tail);
        if (hx < 0) {
            put_float(game, out, -head);
            put_float(game, out + 4u, -tail);
            turns = signed_of(0u - static_cast<u32>(turns));
        }
        return static_cast<u32>(turns);
    }
    if (ix <= 0x7F7FFFFF) {  // large: three 8-bit pieces for the kernel
        const s32 exponent = (ix >> 23) - 0x86;
        float z = float_of(static_cast<u32>(ix) - (static_cast<u32>(exponent) << 23));
        const float two8 = float_at(game, 0x08CB64ACu);
        for (u32 i = 0u; i < 2u; ++i) {
            const float piece = static_cast<float>(gt::trunc_word(z));
            z = z - piece;
            put_float(game, frame.at(i * 4u), piece);
            z = z * two8;
        }
        put_float(game, frame.at(8u), z);
        u32 length = 3u;
        while (float_at(game, frame.at((length - 1u) * 4u)) == 0.0f) --length;
        u32 turns = func_08B6D6B4(game, frame.at(0u), out, static_cast<u32>(exponent), length, 2u, 0x08C96238u);
        if (hx < 0) {
            const float head = float_at(game, out);
            const float tail = float_at(game, out + 4u);
            turns = 0u - turns;
            put_float(game, out, -head);
            put_float(game, out + 4u, -tail);
        }
        return turns;
    }
    const float nan = x - x;  // infinity or NaN
    put_float(game, out, nan);
    put_float(game, out + 4u, nan);
    return 0u;
}

// copysign for doubles: the magnitude of {a0, a1} with the sign bit of the high word a3.
GT_FUNCTION(0x08B6EE10u, func_08B6EE10, DoubleWord, (Game &, u32 low, u32 a1, u32, u32 a3)) {
    const u32 high = (a1 & 0x7FFFFFFFu) | (a3 & 0x80000000u);
    return pair(low, high);
}

// a0 and a1 are integers, turned into doubles by 0x08B71CE0; a1's is scaled by the constant at 0x08CB6900 (0x08B71394) and
// joined with a0's by 0x08B71328, which for a negative a0 first joins a0's with the constant.
GT_FUNCTION(0x08B6EE80u, func_08B6EE80, DoubleWord, (Game &game, u32 value, u32 other)) {
    Frame frame(game, 0x20u);
    const u64 converted = func_08B71CE0(game, other);
    const u32 scale_low = word(game, 0x08CB6900u);
    const u32 scale_high = word(game, 0x08CB6904u);
    const u64 scaled = func_08B71394(game, static_cast<u32>(converted), static_cast<u32>(converted >> 32), scale_low, scale_high);
    const u32 scaled_low = static_cast<u32>(scaled), scaled_high = static_cast<u32>(scaled >> 32);
    const u64 second = func_08B71CE0(game, value);
    const u32 second_low = static_cast<u32>(second), second_high = static_cast<u32>(second >> 32);
    if (signed_of(value) >= 0) {
        return func_08B71328(game, scaled_low, scaled_high, second_low, second_high);
    } else {
        const u64 joined = func_08B71328(game, second_low, second_high, scale_low, scale_high);
        return func_08B71328(game, scaled_low, scaled_high, static_cast<u32>(joined), static_cast<u32>(joined >> 32));
    }
}

// A binary operation on the doubles {a0, a1} and {a2, a3}: unpacks both, combines them (0x08B70F70) and packs the result.
GT_FUNCTION(0x08B71328u, func_08B71328, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 a = a0, b = a1, c = a2, d = a3;
    Frame frame(game, 0x70u);
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0x28u);
    put(game, frame.at(0u), a);
    put(game, frame.at(4u), b);
    put(game, frame.at(0xCu), d);
    put(game, frame.at(8u), c);
    func_08B72314(game, frame.at(0u), first);
    func_08B72314(game, frame.at(8u), second);
    const u32 combined = func_08B70F70(game, first, second, frame.at(0x40u));
    return func_08B72030(game, combined);
}

// Compares the doubles {a0, a1} and {a2, a3} through 0x08B72440; -1 when either unpacked class is below 2.
GT_FUNCTION(0x08B71A90u, func_08B71A90, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return compare_unpacked_426(game, a0, a1, a2, a3);
}

// Compares the doubles {a0, a1} and {a2, a3} through 0x08B72440; -1 when either unpacked class is below 2.
GT_FUNCTION(0x08B71B30u, func_08B71B30, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return compare_unpacked_426(game, a0, a1, a2, a3);
}

// Signed 32-bit integer (a0) to soft-float double: fills a {class, sign, exponent, mantissa} record and packs it with
// 0x08B72030. INT_MIN answers the constant at 0x08CB6948.
GT_FUNCTION(0x08B71CE0u, func_08B71CE0, DoubleWord, (Game &game, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 record = frame.at(0u);
    const u32 sign = value >> 31;
    put(game, record, 3u);
    put(game, record + 4u, sign);
    if (value == 0u) {
        put(game, record, 2u);
        return func_08B72030(game, record);
    }
    u32 exponent = 0x3Cu;
    put(game, record + 8u, exponent);
    u32 magnitude = value;
    if (sign != 0u) {
        if (value == 0x80000000u) {
            return pair(word(game, 0x08CB6948u), word(game, 0x08CB694Cu));
        }
        magnitude = 0u - value;
    }
    put(game, record + 0x10u, magnitude);
    put(game, record + 0x14u, static_cast<u32>(signed_of(magnitude) >> 31));
    u32 high = word(game, record + 0x14u);
    u32 low = word(game, record + 0x10u);
    while (high <= 0x0FFFFFFFu) {  // normalise the mantissa
        high = high << 1 | low >> 31;
        low <<= 1;
        --exponent;
        put(game, record + 0x10u, low);
        put(game, record + 0x14u, high);
        put(game, record + 8u, exponent);
    }
    return func_08B72030(game, record);
}

} // namespace gt::game
