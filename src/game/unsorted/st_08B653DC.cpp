// Structured rewrites of functions from 08B653DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B653DC {

using namespace gt::game::structured;

namespace {

// Unpacks the 64-bit values {a, b} and {c, d} (0x08B72314) and, when both class words are at least 2, answers 0x08B72440 on
// the two records; otherwise -1.
static void compare_unpacked_426(Runtime &rt, AllegrexContext &ctx) {
    const u32 a = argument(ctx, 0), b = argument(ctx, 1), c = argument(ctx, 2), d = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0x28u);
    put(rt, frame.at(0u), a);
    put(rt, frame.at(4u), b);
    put(rt, frame.at(8u), c);
    put(rt, frame.at(0xCu), d);
    call(rt, ctx, 0x08B72314u, {frame.at(0u), first});
    call(rt, ctx, 0x08B72314u, {frame.at(8u), second});
    if (word(rt, first) < 2u || word(rt, second) < 2u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08B72440u, {first, second});
}

} // namespace

// Hands each node of the list at owner+0x18 to 0x08B64654, stopping at the first one 0x08B60804(node + 0xC, -1) reports as
// still in use; the head is then cleared.
void func_08B653DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, owner + 0x18u);
    while (node != 0u) {
        if (call(rt, ctx, 0x08B60804u, {node + 0xCu, 0xFFFFFFFFu}) != 0u) break;
        const u32 next = word(rt, node);
        call(rt, ctx, 0x08B64654u, {node});
        node = next;
    }
    put(rt, owner + 0x18u, 0u);
}

// Destructor of the object in a0: sets its vtable, empties its list, releases the pointer at +0x68 (unless it is the inline
// one at +0x24), destroys the member at +0x6C and ends in 0x08B64654(object).
void func_08B6553C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, object, 0x08CDC1B8u);
        give(ctx, 0x08CDC1B8u);
        call(rt, ctx, 0x08B6534Cu, {object, 0u});
        call(rt, ctx, 0x08B653DCu, {object});
        const u32 pointer = word(rt, object + 0x68u);
        give(ctx, object + 0x24u);
        if (pointer != object + 0x24u) {
            if (pointer != 0u) call(rt, ctx, 0x08B61FC0u, {pointer});
            put(rt, object + 0x68u, 0u);
        }
        call(rt, ctx, 0x08B5D34Cu, {object + 0x6Cu});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Allocates a 0x10-byte node and links it at the head of the list at a0+0x18; a1 and a2 are stored at +4 and +8.
void func_08B65608(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 field_4 = argument(ctx, 1);
    const u32 field_8 = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 node = call(rt, ctx, 0x08B62344u, {0x10u});
    const u32 head = word(rt, list + 0x18u);
    put(rt, node + 4u, field_4);
    put(rt, node, head);
    put(rt, node + 8u, field_8);
    put(rt, list + 0x18u, node);
    put(rt, node + 0xCu, 0u);
}

// Sets the state words of the object in a0, then builds a local object, hands it to the member at +0x6C and destroys it.
void func_08B658FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object + 4u, 6u);
    put(rt, object + 0xCu, 0x1002u);
    put(rt, object + 8u, 0u);
    give(ctx, 0x1002u);
    call(rt, ctx, 0x08B5E0ECu, {frame.at(0u)});
    call(rt, ctx, 0x08B5D1E0u, {object + 0x6Cu, frame.at(0u)});
    call(rt, ctx, 0x08B5D34Cu, {frame.at(0u)});
}

// a0 = an answer, a1 = an object, a2 = a value: builds the answer from the member at object+0x6C, gives the member the value
// and flags the object. Returns the answer.
void func_08B6594C(Runtime &rt, AllegrexContext &ctx) {
    const u32 answer = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B5C450u, {answer, object + 0x6Cu});
    call(rt, ctx, 0x08B5D1E0u, {object + 0x6Cu, value});
    call(rt, ctx, 0x08B6534Cu, {object, 1u});
    give(ctx, answer);
}

// Range reduction by pi/2 (fdlibm's rem_pio2f): writes the remainder of x (f12) to the two floats at a0 and returns the
// number of quarter turns.
void func_08B6BAFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const s32 hx = signed_of(bits_of(x));
    const s32 ix = signed_of(bits_of(x) & 0x7FFFFFFFu);
    GuestFrame frame(ctx, 0x20u);

    if (ix <= 0x3F490FD8) {  // |x| <= pi / 4: nothing to reduce
        put_float(rt, out, x);
        put(rt, out + 4u, 0u);
        give(ctx, 0u);
        return;
    }
    if (ix <= 0x4016CBE3) {  // |x| < 3 pi / 4: one quarter turn either way
        const bool near_half_pi = (static_cast<u32>(ix) & ~0xFu) == 0x3FC90FD0u;
        const float pio2_1 = float_at(rt, 0x08CB6488u);
        if (hx > 0) {
            float z = x - pio2_1;
            float tail;
            if (near_half_pi) {
                z = z - float_at(rt, 0x08CB6490u);
                tail = float_at(rt, 0x08CB6494u);
            } else {
                tail = float_at(rt, 0x08CB648Cu);
            }
            const float head = z - tail;
            put_float(rt, out, head);
            put_float(rt, out + 4u, (z - head) - tail);
            give(ctx, 1u);
        } else {
            float z = x + pio2_1;
            float tail;
            if (near_half_pi) {
                z = z + float_at(rt, 0x08CB6490u);
                tail = float_at(rt, 0x08CB6494u);
            } else {
                tail = float_at(rt, 0x08CB648Cu);
            }
            const float head = z + tail;
            put_float(rt, out, head);
            put_float(rt, out + 4u, (z - head) + tail);
            give(ctx, 0xFFFFFFFFu);
        }
        return;
    }
    if (ix <= 0x43490F80) {  // medium size
        const float magnitude = call_float(rt, ctx, 0x08B663A4u, {}, {x});
        const float inverse = float_at(rt, 0x08CB6498u);
        const float half = float_at(rt, 0x08CB649Cu);
        s32 turns = gt::trunc_word(magnitude * inverse + half);
        const float count = static_cast<float>(turns);
        float rest = magnitude + count * float_at(rt, 0x08CB64A0u);
        float correction = count * float_at(rt, 0x08CB648Cu);
        const bool refine = turns >= 0x20 ||
            (static_cast<u32>(ix) & ~0xFFu) == word(rt, 0x08C96550u + static_cast<u32>(turns) * 4u - 4u);
        const float first = rest - correction;
        put_float(rt, out, first);
        const s32 exponent = ix >> 23;
        if (refine && exponent - signed_of(bit_field(bits_of(first), 23, 8)) >= 9) {
            // Too much cancellation: take more bits of pi / 2.
            const float part = count * float_at(rt, 0x08CB6490u);
            const float part_tail = count * float_at(rt, 0x08CB6494u);
            const float previous = rest;
            rest = previous - part;
            correction = part_tail - ((previous - rest) - part);
            const float second = rest - correction;
            put_float(rt, out, second);
            if (exponent - signed_of(bit_field(bits_of(second), 23, 8)) >= 0x1A) {
                const float last = count * float_at(rt, 0x08CB64A4u);
                const float last_tail = count * float_at(rt, 0x08CB64A8u);
                const float before = rest;
                rest = before - last;
                correction = last_tail - ((before - rest) - last);
                put_float(rt, out, rest - correction);
            }
        }
        const float head = float_at(rt, out);
        const float tail = (rest - head) - correction;
        put_float(rt, out + 4u, tail);
        if (hx < 0) {
            put_float(rt, out, -head);
            put_float(rt, out + 4u, -tail);
            turns = signed_of(0u - static_cast<u32>(turns));
        }
        give(ctx, static_cast<u32>(turns));
        return;
    }
    if (ix <= 0x7F7FFFFF) {  // large: three 8-bit pieces for the kernel
        const s32 exponent = (ix >> 23) - 0x86;
        float z = float_of(static_cast<u32>(ix) - (static_cast<u32>(exponent) << 23));
        const float two8 = float_at(rt, 0x08CB64ACu);
        for (u32 i = 0u; i < 2u; ++i) {
            const float piece = static_cast<float>(gt::trunc_word(z));
            z = z - piece;
            put_float(rt, frame.at(i * 4u), piece);
            z = z * two8;
        }
        put_float(rt, frame.at(8u), z);
        u32 length = 3u;
        while (float_at(rt, frame.at((length - 1u) * 4u)) == 0.0f) --length;
        u32 turns = call(rt, ctx, 0x08B6D6B4u,
                         {frame.at(0u), out, static_cast<u32>(exponent), length, 2u, 0x08C96238u});
        if (hx < 0) {
            const float head = float_at(rt, out);
            const float tail = float_at(rt, out + 4u);
            turns = 0u - turns;
            put_float(rt, out, -head);
            put_float(rt, out + 4u, -tail);
        }
        give(ctx, turns);
        return;
    }
    const float nan = x - x;  // infinity or NaN
    put_float(rt, out, nan);
    put_float(rt, out + 4u, nan);
    give(ctx, 0u);
}

// copysign for doubles: the magnitude of {a0, a1} with the sign bit of the high word a3.
void func_08B6EE10(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 low = argument(ctx, 0);
    const u32 high = (argument(ctx, 1) & 0x7FFFFFFFu) | (argument(ctx, 3) & 0x80000000u);
    give_pair(ctx, low, high);
}

// a0 and a1 are integers, turned into doubles by 0x08B71CE0; a1's is scaled by the constant at 0x08CB6900 (0x08B71394) and
// joined with a0's by 0x08B71328, which for a negative a0 first joins a0's with the constant.
void func_08B6EE80(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u64 converted = call_wide(rt, ctx, 0x08B71CE0u, {other});
    const u32 scale_low = word(rt, 0x08CB6900u);
    const u32 scale_high = word(rt, 0x08CB6904u);
    const u64 scaled = call_wide(rt, ctx, 0x08B71394u,
                                 {static_cast<u32>(converted), static_cast<u32>(converted >> 32), scale_low, scale_high});
    const u32 scaled_low = static_cast<u32>(scaled), scaled_high = static_cast<u32>(scaled >> 32);
    const u64 second = call_wide(rt, ctx, 0x08B71CE0u, {value});
    const u32 second_low = static_cast<u32>(second), second_high = static_cast<u32>(second >> 32);
    if (signed_of(value) >= 0) {
        call(rt, ctx, 0x08B71328u, {scaled_low, scaled_high, second_low, second_high});
    } else {
        const u64 joined = call_wide(rt, ctx, 0x08B71328u, {second_low, second_high, scale_low, scale_high});
        call(rt, ctx, 0x08B71328u,
             {scaled_low, scaled_high, static_cast<u32>(joined), static_cast<u32>(joined >> 32)});
    }
}

// A binary operation on the doubles {a0, a1} and {a2, a3}: unpacks both, combines them (0x08B70F70) and packs the result.
void func_08B71328(Runtime &rt, AllegrexContext &ctx) {
    const u32 a = argument(ctx, 0), b = argument(ctx, 1), c = argument(ctx, 2), d = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0x28u);
    put(rt, frame.at(0u), a);
    put(rt, frame.at(4u), b);
    put(rt, frame.at(0xCu), d);
    put(rt, frame.at(8u), c);
    call(rt, ctx, 0x08B72314u, {frame.at(0u), first});
    call(rt, ctx, 0x08B72314u, {frame.at(8u), second});
    const u32 combined = call(rt, ctx, 0x08B70F70u, {first, second, frame.at(0x40u)});
    call(rt, ctx, 0x08B72030u, {combined});
}

// Compares the doubles {a0, a1} and {a2, a3} through 0x08B72440; -1 when either unpacked class is below 2.
void func_08B71A90(Runtime &rt, AllegrexContext &ctx) {
    compare_unpacked_426(rt, ctx);
}

// Compares the doubles {a0, a1} and {a2, a3} through 0x08B72440; -1 when either unpacked class is below 2.
void func_08B71B30(Runtime &rt, AllegrexContext &ctx) {
    compare_unpacked_426(rt, ctx);
}

// Signed 32-bit integer (a0) to soft-float double: fills a {class, sign, exponent, mantissa} record and packs it with
// 0x08B72030. INT_MIN answers the constant at 0x08CB6948.
void func_08B71CE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = frame.at(0u);
    const u32 sign = value >> 31;
    put(rt, record, 3u);
    put(rt, record + 4u, sign);
    if (value == 0u) {
        put(rt, record, 2u);
        call(rt, ctx, 0x08B72030u, {record});
        return;
    }
    u32 exponent = 0x3Cu;
    put(rt, record + 8u, exponent);
    u32 magnitude = value;
    if (sign != 0u) {
        if (value == 0x80000000u) {
            give_pair(ctx, word(rt, 0x08CB6948u), word(rt, 0x08CB694Cu));
            return;
        }
        magnitude = 0u - value;
    }
    put(rt, record + 0x10u, magnitude);
    put(rt, record + 0x14u, static_cast<u32>(signed_of(magnitude) >> 31));
    u32 high = word(rt, record + 0x14u);
    u32 low = word(rt, record + 0x10u);
    while (high <= 0x0FFFFFFFu) {  // normalise the mantissa
        high = high << 1 | low >> 31;
        low <<= 1;
        --exponent;
        put(rt, record + 0x10u, low);
        put(rt, record + 0x14u, high);
        put(rt, record + 8u, exponent);
    }
    call(rt, ctx, 0x08B72030u, {record, exponent, low, high});
}

} // namespace st_08B653DC
} // namespace gt::game

GT_DECOMP(0x08B653DCu, gt::game::st_08B653DC::func_08B653DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B6553Cu, gt::game::st_08B653DC::func_08B6553C, gt::ReturnKind::Word);
GT_DECOMP(0x08B65608u, gt::game::st_08B653DC::func_08B65608, gt::ReturnKind::Word);
GT_DECOMP(0x08B658FCu, gt::game::st_08B653DC::func_08B658FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B6594Cu, gt::game::st_08B653DC::func_08B6594C, gt::ReturnKind::Word);
GT_DECOMP(0x08B6BAFCu, gt::game::st_08B653DC::func_08B6BAFC, gt::ReturnKind::Word);
GT_DECOMP(0x08B6EE10u, gt::game::st_08B653DC::func_08B6EE10, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B6EE80u, gt::game::st_08B653DC::func_08B6EE80, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B71328u, gt::game::st_08B653DC::func_08B71328, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B71A90u, gt::game::st_08B653DC::func_08B71A90, gt::ReturnKind::Word);
GT_DECOMP(0x08B71B30u, gt::game::st_08B653DC::func_08B71B30, gt::ReturnKind::Word);
GT_DECOMP(0x08B71CE0u, gt::game::st_08B653DC::func_08B71CE0, gt::ReturnKind::DoubleWord);
