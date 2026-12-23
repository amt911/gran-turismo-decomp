// Structured rewrites of functions from 08AD11E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD11E4 {

using namespace gt::game::structured;

// Three-vector geometry helper (a0 = vector, a1 = second vector, a3 = third vector): copies the vector to the frame, normalises
// it through 0x08B4AA68 and 0x08B4A720 (f20 = sqrt of its length), dots it with a1 and a3 (0x08B4A9A0, f21 = the first dot);
// returns (343.3 * f20 - min(343.3 * f20, f21)) / (343.3 * f20 - a3 dot), or 0x7F7FFFFF when that denominator is below zero.
void func_08AD11E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 buffer = frame.at(0u);
    put_float(rt, buffer + 4u, float_at(rt, vector + 4u));
    put_float(rt, buffer + 8u, float_at(rt, vector + 8u));
    put_float(rt, buffer, float_at(rt, vector));
    call(rt, ctx, 0x08B4AA68u, {buffer, buffer});
    const float length = std::sqrt(call_float(rt, ctx, 0x08B4A720u, {buffer}));
    const float dot_second = call_float(rt, ctx, 0x08B4A9A0u, {buffer, second});
    const float dot_third = call_float(rt, ctx, 0x08B4A9A0u, {buffer, third});
    const float reach = psp_mul(length, float_of(0x43ABA666u));
    const float denominator = reach - dot_third;
    float inner = dot_second;
    if (reach < dot_second) inner = reach;
    const float numerator = reach - inner;
    float out = float_of(0x7F7FFFFFu);
    if (0.0f <= denominator) out = numerator / denominator;
    give_float(ctx, out);
}

// Initialises the object (a0): resets its members, sets the float defaults and flags, allocates the 0x80 x 0x18 table at +0x29C
// (vtable 0x08D77268, registered once through 0x08B6441C), builds the members at +0x2A4 and +0x40B0 and the float at +0x240.
void func_08AD31E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    constexpr u32 kTable = 0x08D77268u;
    constexpr u32 kFlag = 0x08D77260u;
    GuestFrame frame(ctx, 0x20u);
    const u32 member = self + 0x29Cu;
    call(rt, ctx, 0x08AD16C0u, {self});
    call(rt, ctx, 0x08AD1098u, {self + 0x1D0u});
    put_float(rt, self + 0x260u, 50.0f);
    put_float(rt, self + 0x268u, 1.0f);
    put_float(rt, self + 0x250u, 1.0f);
    put_float(rt, self + 0x254u, 1.0f);
    put_float(rt, self + 0x258u, 1.0f);
    put_float(rt, self + 0x25Cu, 1.0f);
    put_float(rt, self + 0x264u, 1.0f);
    put8(rt, self + 0x27Au, 1u);
    put(rt, self + 0x26Cu, 0u);
    put16(rt, self + 0x270u, 0u);
    put16(rt, self + 0x272u, 0u);
    put16(rt, self + 0x274u, 0u);
    put16(rt, self + 0x276u, 0u);
    put8(rt, self + 0x278u, 0u);
    put8(rt, self + 0x279u, 0u);
    call(rt, ctx, 0x08AD0FACu, {self + 0x27Cu});
    const u32 allocation = call(rt, ctx, 0x08B62344u, {0xA0u});
    call(rt, ctx, 0x08AD6AB8u, {allocation, 0x80u, 0x18u});
    put(rt, member, allocation);
    if (s8_at(rt, kFlag) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {kFlag}) != 0u) {
            put(rt, kTable, 0x08CD6CF0u);
            call(rt, ctx, 0x08B64494u, {kFlag});
        }
    }
    put(rt, member + 4u, kTable);
    call(rt, ctx, 0x08C3DECCu, {self + 0x2A4u});
    call(rt, ctx, 0x08B28DCCu, {self + 0x40B0u});
    put_float(rt, self + 0x240u, 1.0f);
}

// Forwards (a0, a1) to 0x08AD3A8C(context, a0, a1, context) with the global context at 0x08D404CC; returns 0 when it is null.
void func_08AD3CB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = word(rt, 0x08D404CCu);
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    if (context == 0u) {
        give(ctx, 0u);
        return;
    }
    tail_call(ctx, 0x08AD3A8Cu, {context, first, second, context});
}

// Calls the virtual function at slot 0x64 of the object (a0), then tail-calls the one at slot 0x1C with the same object.
void func_08AD430C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, object, 0x64u, {object});
    }
    tail_call(ctx, word(rt, word(rt, object) + 0x1Cu), {object});
}

// Calls the virtual function at slot 0x24 of the object (a0), then tail-calls the one at slot 0x6C with the same object.
void func_08AD4388(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, object, 0x24u, {object});
    }
    tail_call(ctx, word(rt, word(rt, object) + 0x6Cu), {object});
}

// Feeds the motion of the object (a0): its target at +0x10 receives +0x1C * +0x20 and +0x1C * +0x24 (0x08AE0520, 0x08AE0620),
// the virtual at 0x08CDFA84 with 0.25 * +0x14, and finally tail-calls 0x08AE06B8(target, +0x18).
void func_08AD56AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = word(rt, self + 0x10u);
    const float scale = float_at(rt, self + 0x1Cu);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08AE0520u, {target}, {scale * float_at(rt, self + 0x20u)});
        call(rt, ctx, 0x08AE0620u, {target}, {scale * float_at(rt, self + 0x24u)});
        const u32 hook = word(rt, 0x08CDFA84u);
        call(rt, ctx, hook, {target}, {float_at(rt, self + 0x14u) * float_of(0x3E800000u)});
        call(rt, ctx, 0x08AE06B8u, {target}, {float_at(rt, self + 0x18u)});
    }
    tail_call(ctx, 0x08AE06B8u, {target});
}

// Reserves room for count (a1) entries of stride (a2) bytes (count padded to a multiple of four) in the object (a0): runs
// 0x08C3E138(object, count, stride), 0x08B2AE10(object + 0x1C, stride), 0x08B2B5E0(bytes), then tail-calls
// 0x08B2B760(object, answer, bytes, padded).
void func_08AD6854(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 stride = argument(ctx, 2);
    const u32 padded = (count + 3u) & ~3u;
    const u32 bytes = stride * padded;
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08C3E138u, {self, count, stride});
        call(rt, ctx, 0x08B2AE10u, {self + 0x1Cu, stride});
        answer = call(rt, ctx, 0x08B2B5E0u, {bytes});
        give(ctx, answer);
    }
    tail_call(ctx, 0x08B2B760u, {self, answer, bytes, padded});
}

// Builds the table at the object (a0): this[0] = 1.0f, the halfwords +4 = count (a1) and +6 = half (a2), 0x08AD6854(this + 8, 0x38,
// count), clears +0x34..+0x3C; for a count above 0x1FFFFFFF calls 0x08B5A9C8; allocates count * 8 bytes at +0x34 / +0x38 /
// +0x3C, runs 0x08C3E1CC(block, count, frame + 8, frame) and 0x08B2AE10 on the six blocks from +0x40 to +0x90.
void func_08AD6AB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 half = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    put16(rt, self + 6u, half);
    put_float(rt, self, 1.0f);
    put16(rt, self + 4u, count);
    call(rt, ctx, 0x08AD6854u, {self + 8u, 0x38u, count});
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    if (0x1FFFFFFFu < count) call(rt, ctx, 0x08B5A9C8u, {});
    const u32 bytes = count * 8u;
    const u32 block = call(rt, ctx, 0x08B62344u, {bytes});
    put(rt, self + 0x3Cu, block + bytes);
    put(rt, self + 0x34u, block);
    put(rt, self + 0x38u, block);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(8u), 0u);
    call(rt, ctx, 0x08C3E1CCu, {block, count, frame.at(8u), frame.at(0u)});
    const u32 begin = word(rt, self + 0x34u);
    put(rt, self + 0x38u, bytes + begin);
    call(rt, ctx, 0x08B2AE10u, {self + 0x40u, count});
    for (u32 offset = 0x50u; offset <= 0x90u; offset += 0x10u) call(rt, ctx, 0x08B2AE10u, {self + offset, count});
}

// Normalises the vector (f12, f13, f14) of the object (a0): 0x08B847A8(a0, f12, sqrt(f13 * f14), f12 / f13) -- the float
// arguments being f13 / f14, f13 * f14 and f12 -- then tail-calls 0x08AD77F0(a0, f12, sqrt(f13 * f14), result).
void func_08AD78C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    const float product = psp_mul(y, z);
    const float length = std::sqrt(product);
    float result = 0.0f;
    {
        GuestFrame frame(ctx, 0x20u);
        result = call_float(rt, ctx, 0x08B847A8u, {self}, {y / z, product, x});
    }
    (void)call_full(rt, ctx, 0x08AD77F0u, {self}, {x, length, result});
    tail_call(ctx, 0x08AD77F0u, {self});
}

// Calls 0x08AD7E28(a0, a1, a2, a3 & 0xFF), then tail-calls 0x08AD7EB0 with the same four arguments.
void func_08AD800C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08AD7E28u, {first, second, third, fourth});
    }
    tail_call(ctx, 0x08AD7EB0u, {first, second, third, fourth});
}

// a0 = self, a1 = table, a2 = index (8-byte entries), a3 = argument: copies entry words +0xC and +0x10 to self+0x28 and
// self+0x24, runs 0x08AD7CA0(self + 4, entry) and 0x08AD7CA0(self + 0x14, entry), then tail-calls 0x08AD8308(self, a3).
void func_08AD8334(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 entry = table + argument(ctx, 2) * 8u;
    const u32 argument_value = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self + 0x28u, word(rt, entry + 0xCu));
        put(rt, self + 0x24u, word(rt, entry + 0x10u));
        for (u32 i = 0u; i < 2u; ++i) call(rt, ctx, 0x08AD7CA0u, {self + 4u + i * 0x10u, entry});
    }
    tail_call(ctx, 0x08AD8308u, {self, argument_value});
}

} // namespace st_08AD11E4
} // namespace gt::game

GT_DECOMP(0x08AD11E4u, gt::game::st_08AD11E4::func_08AD11E4, gt::ReturnKind::Float);
GT_DECOMP(0x08AD31E0u, gt::game::st_08AD11E4::func_08AD31E0, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3CB0u, gt::game::st_08AD11E4::func_08AD3CB0, gt::ReturnKind::Word);
GT_DECOMP(0x08AD430Cu, gt::game::st_08AD11E4::func_08AD430C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD4388u, gt::game::st_08AD11E4::func_08AD4388, gt::ReturnKind::Word);
GT_DECOMP(0x08AD56ACu, gt::game::st_08AD11E4::func_08AD56AC, gt::ReturnKind::Word);
GT_DECOMP(0x08AD6854u, gt::game::st_08AD11E4::func_08AD6854, gt::ReturnKind::Word);
GT_DECOMP(0x08AD6AB8u, gt::game::st_08AD11E4::func_08AD6AB8, gt::ReturnKind::Word);
GT_DECOMP(0x08AD78C8u, gt::game::st_08AD11E4::func_08AD78C8, gt::ReturnKind::Word);
GT_DECOMP(0x08AD800Cu, gt::game::st_08AD11E4::func_08AD800C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD8334u, gt::game::st_08AD11E4::func_08AD8334, gt::ReturnKind::Word);
