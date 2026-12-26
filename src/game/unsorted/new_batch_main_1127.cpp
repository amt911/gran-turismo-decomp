// Main-session batch 1127 (draft only, unverified: Claude runs the gate). Structured C from tools.disasm.
// Families: the 16-insn "select 0x08CF6ED8 then tail" wrappers, four float wrappers that collect into a stack buffer,
// clamp a value and hand it to 0x08AE0F64, two 3x4 matrix appliers, a packer, and the big constructors.
// Input shapes: /home/andres/repos/gt-ops/shapes/shapes_main1127.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1127 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

enum class Load { Word, Half, Byte, UnsignedByte };

void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// A guest call whose float result is what the next instruction reads ($f0 of the callee).
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    return result;
}
// cvt.s.w: a guest word as the signed integer the FPU converts.
float signed_to_float(u32 value) { return static_cast<float>(static_cast<s32>(value)); }

// 0x08AE1794 (f12 = value, f13 = second float): 0x08AEB808(f12), then a stack buffer of 4 x word(0x08D4069C) bytes is
// collected by 0x08ADE2B4(buffer, 0) and sized by 0x08AEB82C(buffer, 0). The value is clamped to [0x08CB60F8, 0x08CB60F4],
// scaled by 0x08CB60FC and truncated, and 0x08AE0F64(buffer, collected, integer, f12 = f13) is the answer.

// The other three float wrappers share the body above: 0x08ADE328 / 0x08ADE3A8 / 0x08ADE4AC collect into the stack
// buffer with (a0, a0 of the caller, 0) and 0x08AEB82C gets (buffer, caller's a0); the clamp constants are their own.

// 0x08B1BD50 (a0 = object): 0x08B344E0(a0), then f20 = f0 of 0x08B1B0F4(a0+0x98) and 0x08B1BBEC(a0+0x28). +0x8C gets
// f20 + word(+0x90) - word(+0x84) as a float, cleared to 0 when 1.0f > word(+0x90) and word(+0x84) < f20; +0x88 gets
// trunc(f20 x 64) / 64 clamped to [0, 1] (below 1 but not below 0 becomes 1.0f, as the asm); +0x84 = f20, +0x90 = 0,
// 0x08B1BC8C(a0+0x78) and the tail 0x08B3457C(a0).

// 0x08B4E780 (out = a0, matrix = a1, vector = a2): 0x08B4E734(out, matrix, vector) first; then out's +0x30..+0x3C gets
// the columns of the 3x4 matrix (the transpose: out += matrix^T x vector) added. v0 = 0x08B4E734's.
void func_08B4E780(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 out = ctx.gpr[4], matrix = ctx.gpr[5], vector = ctx.gpr[6];
    (void)call(rt, ctx, 0x08B4E734u, {out, matrix, vector});
    const float m0 = float_at(rt, matrix), m1 = float_at(rt, matrix + 4u), m2 = float_at(rt, matrix + 8u),
                m3 = float_at(rt, matrix + 0xCu), m4 = float_at(rt, matrix + 0x10u), m5 = float_at(rt, matrix + 0x14u),
                m6 = float_at(rt, matrix + 0x18u), m7 = float_at(rt, matrix + 0x1Cu), m8 = float_at(rt, matrix + 0x20u),
                m9 = float_at(rt, matrix + 0x24u), m10 = float_at(rt, matrix + 0x28u), m11 = float_at(rt, matrix + 0x2Cu);
    const float c0 = float_at(rt, vector + 0x30u), c1 = float_at(rt, vector + 0x34u), c2 = float_at(rt, vector + 0x38u);
    const float o0 = float_at(rt, out + 0x30u), o1 = float_at(rt, out + 0x34u), o2 = float_at(rt, out + 0x38u),
                o3 = float_at(rt, out + 0x3Cu);
    const float x = ((psp_mul(m0, c0) + psp_mul(m4, c1)) + psp_mul(m8, c2)) + o0;
    const float y = ((psp_mul(m1, c0) + psp_mul(m5, c1)) + psp_mul(m9, c2)) + o1;
    const float z = ((psp_mul(m2, c0) + psp_mul(m6, c1)) + psp_mul(m10, c2)) + o2;
    const float w = ((psp_mul(m3, c0) + psp_mul(m7, c1)) + psp_mul(m11, c2)) + o3;
    put_float(rt, out + 0x30u, x);
    put_float(rt, out + 0x3Cu, w);
    put_float(rt, out + 0x34u, y);
    put_float(rt, out + 0x38u, z);
}

// 0x08B2A230: 0x08B2A0EC(sp + 0, sp + 4, sp + 8) fills three floats; each x 255.0f is truncated and the bytes pack as
// (c0 & 0xFF) | ((c1 & 0xFF) << 8) | ((c2 & 0xFF) << 16) | 0xFF000000.
void func_08B2A230(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    (void)call(rt, ctx, 0x08B2A0ECu, {frame.at(0u), frame.at(4u), frame.at(8u)});
    const u32 c0 = ctx.fpu_float_to_word(psp_mul(float_at(rt, frame.at(0u)), 255.0f), 1u);
    const u32 c1 = ctx.fpu_float_to_word(psp_mul(float_at(rt, frame.at(4u)), 255.0f), 1u);
    const u32 c2 = ctx.fpu_float_to_word(psp_mul(float_at(rt, frame.at(8u)), 255.0f), 1u);
    ctx.gpr[2] = (c0 & 0xFFu) | ((c1 & 0xFFu) << 8) | ((c2 & 0xFFu) << 16) | 0xFF000000u;
}

// 0x08B193CC (a0 = object): 0x08B1935C(a0) answers the second argument of the tail 0x08B18C78(a0, answer).

// 0x08B4E878 (matrix = a0, vector = a1, out = a2): 0x08B4E734(a0, a1, a2) first; then each row of the matrix dotted with
// the vector (rows at +0, +0xC, +0x18, +0x24 against the vector's +0x30..+0x38) is added to out's +0x30..+0x3C.

// 0x08ACEBC4 (constructor): vtable 0x08CD6B28 at a0+0; 0x08B2EE10(a0+4, 2, 0x300), 0x08B2EE10(a0+0x18, 2, 0x303),
// 0x08B2EDD4(a0+0x2C, 0x08CB49D4), 0x08B0CC04(a0+0x40), +0x160 / +0x162 = 0, 0x08B28DCC(a0+0x164), +0x244 = a0+0x240,
// the 0x300..0x330 words cleared, the 0x334..0x4A0 objects built (0x08B28D34 / 0x08B28DCC), +0x510 = 4, +0x514 = -1,
// +0x518 = 0, 0x08B2EEB8(a0+4 / a0+0x18 / a0+0x2C), 0x08C7AD70() and +0x240 = 0; v0 = the last callee's.

} // namespace
} // namespace new_batch_main_1127
} // namespace gt::game

#define NEW1127(address, name) GT_DECOMP(address, gt::game::new_batch_main_1127::name, gt::ReturnKind::Word)
NEW1127(0x08B4E780u, func_08B4E780);
NEW1127(0x08B2A230u, func_08B2A230);
