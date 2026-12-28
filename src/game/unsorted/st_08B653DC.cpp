// Structured rewrites of functions from 08B653DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B7.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/shared.hpp"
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
    const u32 a = a0;
    const u32 b = a1;
    const u32 c = a2;
    const u32 d = a3;
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B72314_1, first, 0x10u);
    GT_LOCAL(Object_08B72314_1, second, 0x28u);
    local_0.f0 = a;
    local_0.f4 = b;
    local_8.f0 = c;
    local_8.f4 = d;
    func_08B72314(game, &local_0, &first);
    func_08B72314(game, &local_8, &second);
    if (first.f0 < 2u || second.f0 < 2u) {
        return 0xFFFFFFFFu;
    }
    return func_08B72440(game, pointer_cast<Object_08B72440>(&first), pointer_cast<Object_08B72440_1>(&second));
}

// Hands each node of the list at owner+0x18 to 0x08B64654, stopping at the first one 0x08B60804(node + 0xC, -1) reports as
// still in use; the head is then cleared.
GT_FUNCTION(0x08B653DCu, func_08B653DC, Void, (Game &game, Ptr<Object_08B6534C> owner)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B6534C_node> node = owner->f18;
    while (node != 0u) {
        if (func_08B60804(game, address_of(node->fC), 0xFFFFFFFFu) != 0u) break;
        const Ptr<Object_08B6534C_node> next = node->f0;
        func_08B64654(game, node);
        node = next;
    }
    owner->f18 = 0u;
}

// Destructor of the object in a0: sets its vtable, empties its list, releases the pointer at +0x68 (unless it is the inline
// one at +0x24), destroys the member at +0x6C and ends in 0x08B64654(object).
GT_FUNCTION(0x08B6553Cu, func_08B6553C, Void, (Game &game, Ptr<Object_08B6534C> object)) {
    {
        GT_FRAME(0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        object->f0 = 0x08CDC1B8u;
        func_08B6534C(game, object, 0u);
        func_08B653DC(game, object);
        const Ptr<Object_08B6543C_member> pointer = object->f68;
        if (pointer != object + 0x24u) {
            if (pointer != 0u) func_08B61FC0(game, pointer);
            object->f68 = 0u;
        }
        func_08B5D34C(game, address_of(object->f6C));
    }
    func_08B64654(game, object);
}

// Allocates a 0x10-byte node and links it at the head of the list at a0+0x18; a1 and a2 are stored at +4 and +8.
GT_FUNCTION(0x08B65608u, func_08B65608, Word, (Game &game, Ptr<Object_08B65608> list, u32 field_4, u32 field_8)) {
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const Ptr<Object_08B65608_result> node = static_cast<u32>(func_08B62344(game, 0x10u));
    const Ptr<Object_08B65608_result> head = list->f18;
    node->f4 = field_4;
    node->f0 = head;
    node->f8 = field_8;
    list->f18 = node;
    node->fC = 0u;
    return node;
}

// Sets the state words of the object in a0, then builds a local object, hands it to the member at +0x6C and destroys it.
GT_FUNCTION(0x08B658FCu, func_08B658FC, Void, (Game &game, Ptr<Object_08B658FC> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B5C450, local_0, 0u);
    object->f4 = 6u;
    object->fC = 0x1002u;
    object->f8 = 0u;
    func_08B5E0EC(game, &local_0);
    func_08B5D1E0(game, address_of(object->f6C), pointer_cast<Object_08B5D1E0_1>(&local_0));
    func_08B5D34C(game, &local_0);
}

// a0 = an answer, a1 = an object, a2 = a value: builds the answer from the member at object+0x6C, gives the member the value
// and flags the object. Returns the answer.
GT_FUNCTION(0x08B6594Cu, func_08B6594C, Void, (Game &game, u32 answer, Ptr<Object_08B6534C> object, u32 value)) {
    GT_FRAME(0x20u);
    func_08B5C450(game, answer, address_of(object->f6C));
    func_08B5D1E0(game, address_of(object->f6C), value);
    func_08B6534C(game, object, 1u);
}

// Range reduction by pi/2 (fdlibm's rem_pio2f): writes the remainder of x (f12) to the two floats at a0 and returns the
// number of quarter turns.
GT_FUNCTION(0x08B6BAFCu, func_08B6BAFC, Word, (Game &game, Ptr<Object_08B6BAFC> out, float x)) {
    const s32 hx = signed_of(bits_of(x));
    const s32 ix = signed_of(bits_of(x) & 0x7FFFFFFFu);
    GT_FRAME(0x20u);

    if (ix <= 0x3F490FD8) {  // |x| <= pi / 4: nothing to reduce
        out->f0 = x;
        out->f4 = 0.0f;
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
            out->f0 = head;
            out->f4 = (z - head) - tail;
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
            out->f0 = head;
            out->f4 = (z - head) + tail;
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
        out->f0 = first;
        const s32 exponent = ix >> 23;
        if (refine && exponent - signed_of(bit_field(bits_of(first), 23, 8)) >= 9) {
            // Too much cancellation: take more bits of pi / 2.
            const float part = count * float_at(game, 0x08CB6490u);
            const float part_tail = count * float_at(game, 0x08CB6494u);
            const float previous = rest;
            rest = previous - part;
            correction = part_tail - ((previous - rest) - part);
            const float second = rest - correction;
            out->f0 = second;
            if (exponent - signed_of(bit_field(bits_of(second), 23, 8)) >= 0x1A) {
                const float last = count * float_at(game, 0x08CB64A4u);
                const float last_tail = count * float_at(game, 0x08CB64A8u);
                const float before = rest;
                rest = before - last;
                correction = last_tail - ((before - rest) - last);
                out->f0 = rest - correction;
            }
        }
        const float head = out->f0;
        const float tail = (rest - head) - correction;
        out->f4 = tail;
        if (hx < 0) {
            out->f0 = -head;
            out->f4 = -tail;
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
            const float head = out->f0;
            const float tail = out->f4;
            turns = 0u - turns;
            out->f0 = -head;
            out->f4 = -tail;
        }
        return turns;
    }
    const float nan = x - x;  // infinity or NaN
    out->f0 = nan;
    out->f4 = nan;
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
    GT_FRAME(0x20u);
    const u64 converted = func_08B71CE0(game, other);
    const u32 scale_low = word(game, 0x08CB6900u);
    const u32 scale_high = word(game, 0x08CB6904u);
    const u64 scaled = func_08B71394(game, static_cast<u32>(converted), static_cast<u32>(converted >> 32), scale_low, scale_high);
    const u32 scaled_low = static_cast<u32>(scaled);
    const u32 scaled_high = static_cast<u32>(scaled >> 32);
    const u64 second = func_08B71CE0(game, value);
    const u32 second_low = static_cast<u32>(second);
    const u32 second_high = static_cast<u32>(second >> 32);
    if (signed_of(value) >= 0) {
        return func_08B71328(game, scaled_low, scaled_high, second_low, second_high);
    } else {
        const u64 joined = func_08B71328(game, second_low, second_high, scale_low, scale_high);
        return func_08B71328(game, scaled_low, scaled_high, static_cast<u32>(joined), static_cast<u32>(joined >> 32));
    }
}

// A binary operation on the doubles {a0, a1} and {a2, a3}: unpacks both, combines them (0x08B70F70) and packs the result.
GT_FUNCTION(0x08B71328u, func_08B71328, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 a = a0;
    const u32 b = a1;
    const u32 c = a2;
    const u32 d = a3;
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B70F70, local_40, 0x40u);
    GT_LOCAL(Object_08B70F70, first, 0x10u);
    GT_LOCAL(Object_08B70F70, second, 0x28u);
    local_0.f0 = a;
    local_0.f4 = b;
    local_8.f4 = d;
    local_8.f0 = c;
    func_08B72314(game, &local_0, pointer_cast<Object_08B72314_1>(&first));
    func_08B72314(game, &local_8, pointer_cast<Object_08B72314_1>(&second));
    const Ptr<Object_08B70F70> combined = func_08B70F70(game, &first, &second, &local_40);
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
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B70F70, record, 0u);
    const u32 sign = value >> 31;
    record.f0 = 3u;
    record.f4 = sign;
    if (value == 0u) {
        record.f0 = 2u;
        return func_08B72030(game, &record);
    }
    u32 exponent = 0x3Cu;
    record.f8 = exponent;
    u32 magnitude = value;
    if (sign != 0u) {
        if (value == 0x80000000u) {
            return pair(word(game, 0x08CB6948u), word(game, 0x08CB694Cu));
        }
        magnitude = 0u - value;
    }
    record.f10 = magnitude;
    record.f14 = static_cast<u32>(signed_of(magnitude) >> 31);
    u32 high = record.f14;
    u32 low = record.f10;
    while (high <= 0x0FFFFFFFu) {  // normalise the mantissa
        high = high << 1 | low >> 31;
        low <<= 1;
        --exponent;
        record.f10 = low;
        record.f14 = high;
        record.f8 = exponent;
    }
    return func_08B72030(game, &record);
}

} // namespace gt::game
