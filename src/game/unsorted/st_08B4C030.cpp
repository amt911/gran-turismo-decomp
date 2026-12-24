// Structured rewrites of functions from 08B4C030 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4C030 {

using namespace gt::game::structured;

namespace {

// Copies the three words of a vector, one after the other.
static void copy_vector_643(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}
// Copies the four words of a quaternion, one after the other.
static void copy_quad_643(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

// Has 0x08B4BFE0 fill a local at the bottom of the frame and passes it to 0x08B4B6B0, with the object as source and destination.
void func_08B4C030(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B4BFE0u, {frame.at(0u)});
    call(rt, ctx, 0x08B4B6B0u, {object, object, frame.at(0u)});
}

// Has 0x08B4E734 fill the object from the second argument, then ends in 0x08B4DFF4 on the object.
void func_08B4E758(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B4E734u, {object, argument(ctx, 1)});
    }
    tail_call(ctx, 0x08B4DFF4u, {object});
}

// Blends two four-word values (a1, a2) into a0 by the weight f12: a plain copy at 0 or 1, else both are scaled
// (0x08B4A6A0, by 1 - weight and by weight) in frame copies and combined by 0x08B4A890.
void func_08B4FA78(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const float weight = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    if (weight == 0.0f) {
        copy_quad_643(rt, result, first);
        return;
    }
    if (weight == 1.0f) {
        copy_quad_643(rt, result, second);
        return;
    }
    const u32 scaled_first = frame.at(0x10u);
    const u32 scaled_second = frame.at(0u);
    const u32 sum = frame.at(0x20u);
    copy_quad_643(rt, scaled_first, first);
    call_float(rt, ctx, 0x08B4A6A0u, {scaled_first}, {1.0f - weight});
    copy_quad_643(rt, scaled_second, second);
    call_float(rt, ctx, 0x08B4A6A0u, {scaled_second}, {weight});
    copy_quad_643(rt, sum, scaled_first);
    call(rt, ctx, 0x08B4A890u, {sum, sum, scaled_second});
    const u32 x = word(rt, sum), y = word(rt, sum + 4u), z = word(rt, sum + 8u), w = word(rt, sum + 0xCu);
    put(rt, result + 4u, y);
    put(rt, result, x);
    put(rt, result + 0xCu, w);
    put(rt, result + 8u, z);
}

// Blends into the quaternion a0 (0x08B4FA78, same arguments) and normalises it; one of zero length becomes (0, 0, 0, 1).
void func_08B4FBBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    float inverse_length;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B4FA78u, {object});
        const float length_squared = call_float(rt, ctx, 0x08B4A744u, {object});
        if (length_squared == 0.0f) {
            put_float(rt, object + 0xCu, 1.0f);
            put_float(rt, object + 8u, 0.0f);
            put_float(rt, object, 0.0f);
            put_float(rt, object + 4u, 0.0f);
            return;
        }
        inverse_length = 1.0f / std::sqrt(length_squared);
    }
    call_float(rt, ctx, 0x08B4A6A0u, {object}, {inverse_length});
}

// Builds into a0 the rotation given by the vectors a1, a2, a3, t0: it aligns by the normalised crosses a1 x a2 and a3 x t0,
// then 0x08B4BCC0 turns about the second cross by the angle left to a3, times f12.
void func_08B50174(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x70u);
    const u32 normal = frame.at(0u);
    const u32 axis = frame.at(0xCu);
    const u32 other = frame.at(0x18u);
    const u32 turned = frame.at(0x24u);
    const u32 scratch = frame.at(0x30u);
    call(rt, ctx, 0x08B4A9D0u, {scratch, first, second});
    copy_vector_643(rt, normal, scratch);
    call(rt, ctx, 0x08B4A9D0u, {scratch, third, fourth});
    copy_vector_643(rt, axis, scratch);
    const float normal_length = std::sqrt(call_float(rt, ctx, 0x08B4A720u, {normal}));
    call_float(rt, ctx, 0x08B4A5E8u, {normal}, {1.0f / normal_length});
    const float axis_length = std::sqrt(call_float(rt, ctx, 0x08B4A720u, {axis}));
    call_float(rt, ctx, 0x08B4A5E8u, {axis}, {1.0f / axis_length});
    if (-0.5f < call_float(rt, ctx, 0x08B4A9A0u, {normal, axis})) {
        call(rt, ctx, 0x08B4FE74u, {result, normal, axis});
    } else {
        call_float(rt, ctx, 0x08B4BB00u, {result, first}, {float_of(0x3FC90FDBu)});  // pi / 2
        call(rt, ctx, 0x08B4BA68u, {result, other, normal});
        call(rt, ctx, 0x08B4FE74u, {scratch, other, axis});
        call(rt, ctx, 0x08B4B864u, {result, scratch});
    }
    call(rt, ctx, 0x08B4BA68u, {result, turned, first});
    float cosine = call_float(rt, ctx, 0x08B4A9A0u, {turned, third});
    if (cosine < -1.0f) cosine = -1.0f;
    else if (!(cosine < 1.0f)) cosine = 1.0f;  // NaN too
    float angle = call_float(rt, ctx, 0x08B49F3Cu, {}, {cosine});
    call(rt, ctx, 0x08B4A9D0u, {scratch, turned, third});
    copy_vector_643(rt, other, scratch);
    if (call_float(rt, ctx, 0x08B4A9A0u, {axis, other}) < 0.0f) angle = float_of(0x40C90FDBu) - angle;  // 2 pi - angle
    call_float(rt, ctx, 0x08B4BCC0u, {result, axis}, {psp_mul(angle, scale)});
}

// Destructor: puts back the class's table and ends in virtual +4 of the object held at +0xC20, if there is one.
void func_08B5168C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 held = word(rt, object + 0xC20u);
    put(rt, object, 0x08CDAC58u);
    if (held == 0u) {
        give(ctx, 0x08CDAC58u);
        return;
    }
    const u32 table = word(rt, held);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 4u), {held, held});
}

// Sets four fields of the object a0: +0xC from the fifth argument, +0x10, +4 and +8 from a1, a2 and a3.
void func_08B51740(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object + 0xCu, argument(ctx, 4));
    put(rt, object + 0x10u, argument(ctx, 1));
    put(rt, object + 4u, argument(ctx, 2));
    put(rt, object + 8u, argument(ctx, 3));
}

// Calls 0x08B520F8 with the signed byte a1 until it succeeds (returns 1); gives up with 0 when 0x08B51F74 answers nonzero.
void func_08B52148(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x10u);
    while (call(rt, ctx, 0x08B520F8u, {object, value}) == 0u) {
        if (call(rt, ctx, 0x08B51F74u, {object}) != 0u) {
            give(ctx, 0u);
            return;
        }
    }
    give(ctx, 1u);
}

// Steps through the entries of 0x08B51F38, storing at a1 each one's signed byte +4 (0 when its byte +0xC is clear);
// returns 1 at the first nonzero one, 0 when there are no more entries.
void func_08B521A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    s32 value;
    do {
        const u32 entry = call(rt, ctx, 0x08B51F38u, {object});
        if (entry == 0u) {
            give(ctx, 0u);
            return;
        }
        value = u8_at(rt, entry + 0xCu) != 0u ? s8_at(rt, entry + 4u) : 0;
        put8(rt, output, static_cast<u32>(value));
    } while (value == 0);
    give(ctx, 1u);
}

// Advances the counter at a0 by a1 or a3, chosen by the unsigned bounds a2 and t0; a zero counter stays zero. Returns it.
void func_08B522BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 counter = argument(ctx, 0);
    const u32 step = argument(ctx, 1);
    const u32 bound = argument(ctx, 2);
    const u32 other_step = argument(ctx, 3);
    const u32 other_bound = argument(ctx, 4);
    const u32 value = word(rt, counter);
    u32 next = 0u;
    if (value != 0u) {
        if (other_bound != 0u && bound < other_bound) {
            next = value + (value < other_bound ? step : other_step);
        } else if (other_bound == 0u && other_step == 0u) {
            next = value + step;
        } else {
            next = value + (value < bound ? other_step : step);
        }
    }
    put(rt, counter, next);
    give(ctx, next);
}

// Sets entry a1 of the 8-byte entries at a0+0x48 (word a2, halfword t0) and the object's byte +0x24 (a3).
void func_08B52308(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 entry = object + argument(ctx, 1) * 8u;
    put16(rt, entry + 0x4Cu, argument(ctx, 4));
    put(rt, entry + 0x48u, argument(ctx, 2));
    put8(rt, object + 0x24u, argument(ctx, 3));
}

// Gets a block of a1 bytes from 0x08B59AC8 and, when there is one and a2 is not null, copies a2 into it. Returns the block.
void func_08B527B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B59AC8u, {size});
    if (block != 0u && source != 0u) call(rt, ctx, guest::memcpy, {block, source, size});
    give(ctx, block);
}

} // namespace st_08B4C030
} // namespace gt::game

GT_DECOMP(0x08B4C030u, gt::game::st_08B4C030::func_08B4C030, gt::ReturnKind::Word);
GT_DECOMP(0x08B4E758u, gt::game::st_08B4C030::func_08B4E758, gt::ReturnKind::Word);
GT_DECOMP(0x08B4FA78u, gt::game::st_08B4C030::func_08B4FA78, gt::ReturnKind::Word);
GT_DECOMP(0x08B4FBBCu, gt::game::st_08B4C030::func_08B4FBBC, gt::ReturnKind::Word);
GT_DECOMP(0x08B50174u, gt::game::st_08B4C030::func_08B50174, gt::ReturnKind::Word);
GT_DECOMP(0x08B5168Cu, gt::game::st_08B4C030::func_08B5168C, gt::ReturnKind::Word);
GT_DECOMP(0x08B51740u, gt::game::st_08B4C030::func_08B51740, gt::ReturnKind::Void);
GT_DECOMP(0x08B52148u, gt::game::st_08B4C030::func_08B52148, gt::ReturnKind::Word);
GT_DECOMP(0x08B521A8u, gt::game::st_08B4C030::func_08B521A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B522BCu, gt::game::st_08B4C030::func_08B522BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B52308u, gt::game::st_08B4C030::func_08B52308, gt::ReturnKind::Word);
GT_DECOMP(0x08B527B4u, gt::game::st_08B4C030::func_08B527B4, gt::ReturnKind::Word);
