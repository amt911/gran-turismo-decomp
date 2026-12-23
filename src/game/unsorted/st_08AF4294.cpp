// Structured rewrites of functions from 08AF4294 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF4294 {

using namespace gt::game::structured;

// Applies the holder's object (word at +4, else the word at +8) to self: runs the object's virtual at vtable + 8 with
// (self, object), or builds a record on the stack (0x08B4E648) and applies it (0x08B4E734). Returns self in v0.
void func_08AF4294(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    u32 object = word(rt, holder + 4u);
    if (object == 0u) object = word(rt, holder + 8u);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 8u, {self, object});
    } else {
        call(rt, ctx, 0x08B4E648u, {frame.at(0u)});
        call(rt, ctx, 0x08B4E734u, {self, frame.at(0u)});
    }
    give(ctx, self);
}

// Fills the result record (a0) from the source (a1): +4 = 0x08B65F0C(1 / source[+0x14]) * 0x42E52EE0, +0x10 =
// source[+0x14] / source[0], +8 = 0x08AF49B4(source), +0xC = 0x08AF49D0(source).
void func_08AF4504(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const float inverse = call_float(rt, ctx, 0x08B65F0Cu, {}, {1.0f / float_at(rt, source + 0x14u)});
    put_float(rt, result + 4u, inverse * float_of(0x42E52EE0u));
    put_float(rt, result + 0x10u, float_at(rt, source + 0x14u) / float_at(rt, source));
    const float value_b = call_float(rt, ctx, 0x08AF49B4u, {source});
    put_float(rt, result + 8u, value_b);
    const float value_c = call_float(rt, ctx, 0x08AF49D0u, {source});
    put_float(rt, result + 0xCu, value_c);
}

// Builds a record (self = a0) from the source (a1) and amount (f12): asks the source's virtual +0xC for a vector in
// the stack slot, 0x08AF4478(self, vector, amount), the source's virtual +8 into the frame, then 0x08AF4504.
void func_08AF4580(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const float amount = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0xA0u);
    const u32 vector = frame.at(0x40u);
    call_virtual(rt, ctx, source, 0xCu, {vector, source}, {amount});
    call(rt, ctx, 0x08AF4478u, {self, vector}, {amount});
    call_virtual(rt, ctx, source, 8u, {frame.at(0u), source});
    call(rt, ctx, 0x08AF4504u, {self, frame.at(0u)});
}

// index = 0x08AF5668(self); returns 0 when index is negative, else self[+0x9C] + index * 128.
void func_08AF569C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 index = call(rt, ctx, 0x08AF5668u, {self});
    if (signed_of(index) < 0) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, self + 0x9Cu) + index * 128u);
}

// Builds the out matrix (a0): translation from the position a1 (0x08B4E9D4) and the matrix of the vector a2
// (0x08B4B114) sent to out. With axis a3 non-zero and order t0 under 6, runs the three axis setters
// 0x08B4F2E4/0x08B4F3B0/0x08B4F47C in the order's permutation. v0 = last call, or order < 6 when axis is 0.
void func_08AF5830(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    const u32 axis = argument(ctx, 3);
    const u32 order = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const u32 sp = frame.at(0u);
    put(rt, sp + 0x80u, word(rt, position));
    put(rt, sp + 0x84u, word(rt, position + 4u));
    put(rt, sp + 0x88u, word(rt, position + 8u));
    put_float(rt, sp + 0x8Cu, 1.0f);
    put_float(rt, sp + 0x50u, 1.0f);
    put_float(rt, sp + 0x64u, 1.0f);
    put_float(rt, sp + 0x78u, 1.0f);
    for (const u32 offset : {0x60u, 0x70u, 0x54u, 0x74u, 0x58u, 0x68u, 0x5Cu, 0x6Cu, 0x7Cu}) put(rt, sp + offset, 0u);
    call(rt, ctx, 0x08B4E9D4u, {out, sp + 0x50u});
    put(rt, sp, word(rt, vector));
    put(rt, sp + 4u, word(rt, vector + 4u));
    put(rt, sp + 8u, word(rt, vector + 8u));
    put(rt, sp + 0xCu, word(rt, vector + 0xCu));
    call(rt, ctx, 0x08B4B114u, {sp, sp + 0x10u}, {0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08B4E9D4u, {out, sp + 0x10u});
    if (axis == 0u) {
        give(ctx, order < 6u ? 1u : 0u);
        return;
    }
    if (order >= 6u) {
        give(ctx, 0u);
        return;
    }
    static constexpr u32 kSetters[3] = {0x08B4F2E4u, 0x08B4F3B0u, 0x08B4F47Cu};
    static constexpr u32 kOffsets[3] = {0u, 4u, 8u};
    static constexpr unsigned kOrders[6][3] = {{2u, 1u, 0u}, {0u, 2u, 1u}, {1u, 0u, 2u},
                                              {1u, 2u, 0u}, {2u, 0u, 1u}, {0u, 1u, 2u}};
    for (unsigned step = 0; step < 3u; ++step) {
        const unsigned slot = kOrders[order][step];
        call(rt, ctx, kSetters[slot], {out}, {float_at(rt, axis + kOffsets[slot])});
    }
}

// Fills the result (a0): 0x08AF56D8(sp, source + 0x40, offsets + 0xC, source[+0xC]) gives four floats copied to
// +0..+0xC; the three floats at offsets go to +0x10..+0x18 and the byte at +0x1C is cleared.
void func_08AF5CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 offsets = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AF56D8u, {frame.at(0u), source + 0x40u, offsets + 0xCu, u8_at(rt, source + 0xCu)});
    const float w = float_at(rt, frame.at(0u));
    const float x = float_at(rt, frame.at(4u));
    const float y = float_at(rt, frame.at(8u));
    const float z = float_at(rt, frame.at(0xCu));
    put_float(rt, result, w);
    put_float(rt, result + 4u, x);
    put_float(rt, result + 8u, y);
    put_float(rt, result + 0xCu, z);
    const float second = float_at(rt, offsets + 4u);
    const float third = float_at(rt, offsets + 8u);
    const float first = float_at(rt, offsets);
    put_float(rt, result + 0x10u, first);
    put_float(rt, result + 0x14u, second);
    put_float(rt, result + 0x18u, third);
    put8(rt, result + 0x1Cu, 0u);
}

// When object[+0x9C] is set: builds the optional whole vector (a3, default 0/0/0/1) at sp + 0xC and the optional part
// vector (t0, default 0/0/0) at sp, then calls 0x08AF5D60(object, u16[+0x8C], whole, part, a1, a2). v0 = flag if clear.
void func_08AF61A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 forwarded_1 = argument(ctx, 1);
    const u32 forwarded_2 = argument(ctx, 2);
    const u32 whole_source = argument(ctx, 3);
    const u32 part_source = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 flag = word(rt, object + 0x9Cu);
    if (flag == 0u) {
        give(ctx, flag);
        return;
    }
    float whole_x = 0.0f, whole_y = 0.0f, whole_z = 0.0f, whole_w = 1.0f;
    if (whole_source != 0u) {
        whole_x = float_at(rt, whole_source);
        whole_y = float_at(rt, whole_source + 4u);
        whole_z = float_at(rt, whole_source + 8u);
        whole_w = float_at(rt, whole_source + 0xCu);
    }
    float part_x = 0.0f, part_y = 0.0f, part_z = 0.0f;
    if (part_source != 0u) {
        part_x = float_at(rt, part_source);
        part_y = float_at(rt, part_source + 4u);
        part_z = float_at(rt, part_source + 8u);
    }
    put_float(rt, frame.at(0xCu), whole_x);
    put_float(rt, frame.at(0x10u), whole_y);
    put_float(rt, frame.at(0x14u), whole_z);
    put_float(rt, frame.at(0x18u), whole_w);
    put_float(rt, frame.at(0u), part_x);
    put_float(rt, frame.at(4u), part_y);
    put_float(rt, frame.at(8u), part_z);
    call(rt, ctx, 0x08AF5D60u,
         {object, u16_at(rt, object + 0x8Cu), frame.at(0xCu), frame.at(0u), forwarded_1, forwarded_2});
}

// Copies the 3-float vector at a2 to the stack, 0x08AF56D8(answer, a3, t0, t1), then 0x08B4BAA8(self, sp),
// 0x08B4AA34(a1, a1, sp) and 0x08B4B858(self, answer).
void func_08AF639C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 offsets = argument(ctx, 4);
    const u32 mode = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    const u32 sp = frame.at(0u);
    const u32 answer = frame.at(0xCu);
    call(rt, ctx, 0x08AF56D8u, {answer, source, offsets, mode});
    put(rt, sp, word(rt, vector));
    put(rt, sp + 4u, word(rt, vector + 4u));
    put(rt, sp + 8u, word(rt, vector + 8u));
    call(rt, ctx, 0x08B4BAA8u, {self, sp});
    call(rt, ctx, 0x08B4AA34u, {other, other, sp});
    call(rt, ctx, 0x08B4B858u, {self, answer});
}

} // namespace st_08AF4294
} // namespace gt::game

GT_DECOMP(0x08AF4294u, gt::game::st_08AF4294::func_08AF4294, gt::ReturnKind::Word);
GT_DECOMP(0x08AF4504u, gt::game::st_08AF4294::func_08AF4504, gt::ReturnKind::Word);
GT_DECOMP(0x08AF4580u, gt::game::st_08AF4294::func_08AF4580, gt::ReturnKind::Word);
GT_DECOMP(0x08AF569Cu, gt::game::st_08AF4294::func_08AF569C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF5830u, gt::game::st_08AF4294::func_08AF5830, gt::ReturnKind::Word);
GT_DECOMP(0x08AF5CE4u, gt::game::st_08AF4294::func_08AF5CE4, gt::ReturnKind::Word);
GT_DECOMP(0x08AF61A4u, gt::game::st_08AF4294::func_08AF61A4, gt::ReturnKind::Word);
GT_DECOMP(0x08AF639Cu, gt::game::st_08AF4294::func_08AF639C, gt::ReturnKind::Word);
