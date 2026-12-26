// New batch main-120 (draft, unverified). Structured C from tools.disasm: small constructors / destructors, list helpers and float helpers.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_120 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A `jal`: v0 is the callee's result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A `jal` with float arguments (f12, f13, ...); v0 / v1 / f0 back as the callee left them; returns f0.
float callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
float bitf(u32 bits) { return std::bit_cast<float>(bits); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// 0x0887336C (a0 = this): destructor. The owned object at +0x60 (when set) has its virtual at +0 of its vtable called with
// (it, word +0x5C); both fields are cleared; then 0x08AF484C(this + 0xC). v0 = that call's result.

// 0x08AD7D5C (a0 = this): constructor of two 16-byte entries at +4 and +0x14, each built by 0x08AD7CA0(entry) and then its first
// word cleared; the header fields +0x24..+0x44 are set first (1.0f at +0x34 / +0x38, 200 at +0x2C). v0 = the last call's result.
void func_08AD7D5C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CD6FC8u);
    put(rt, self + 0x2Cu, 0xC8u);
    put_float(rt, self + 0x38u, 1.0f);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x30u, 0u);
    put_float(rt, self + 0x34u, 1.0f);
    put(rt, self + 0x3Cu, 0u);
    put(rt, self + 0x40u, 0u);
    rt.memory().store8(self + 0x44u, 0u);
    for (u32 index = 0; index < 2u; ++index) {
        call(rt, ctx, 0x08AD7CA0u, {self + 4u + 0x10u * index});
        put(rt, self + 0x10u * index + 4u, 0u);
    }
}

// 0x08AE1044 (a0 = object, f12 = level, f13 = argument): looks up 0x08ADDCD4(a0, 0x08C912F0); when found, scales the level
// (clamped by the floats at 0x08CB60B8 / 0x08CB60BC) by the float at 0x08CB60C0, truncates it and calls 0x08AE0EB0(found, n, 0, f12 = f13).
void func_08AE1044(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const float level = ctx.fpr[12];
    const float argument = ctx.fpr[13];
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {ctx.gpr[4], 0x08C912F0u});
    if (found == 0u) return;
    const float low = float_at(rt, 0x08CB60B8u);
    const float high = float_at(rt, 0x08CB60BCu);
    float clamped;
    if (!(level < low)) clamped = low;
    else if (level < high) clamped = high;
    else clamped = level;
    const float scaled = psp_mul(clamped, float_at(rt, 0x08CB60C0u));
    callf(rt, ctx, 0x08AE0EB0u, {found, static_cast<u32>(trunc_w_s(scaled)), 0u}, {argument});
}

// 0x0886A704 (a0 = this): constructor. A 0x4244-byte object from 0x08B62344, set up by 0x0886A5C8, stored at +4; a function-local
// static (guard byte 0x08D752D0, slot 0x08D752D8) is created on first use and its address stored at +8. v0: 0x000A0000 when the
// guard was set, else the acquire's answer (0) or the release call's result.

// 0x08922DF4 (a0 = this, a1 = position floats): builds an identity matrix with the position in its last row on the stack,
// 0x08B4E9D4(this + 0x10, matrix), then 0x08B4F3B0 / 0x08B4F2E4 / 0x08B4F47C(this + 0x10, f12 = position[4] / [3] / [5]).
void func_08922DF4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 camera = ctx.gpr[4] + 0x10u;
    const u32 source = ctx.gpr[5];
    const u32 matrix = frame.at(0);
    put_float(rt, matrix + 0x30u, float_at(rt, source));
    put_float(rt, matrix + 0x34u, float_at(rt, source + 4u));
    put_float(rt, matrix + 0x38u, float_at(rt, source + 8u));
    put_float(rt, matrix + 0x3Cu, 1.0f);
    put_float(rt, matrix, 1.0f);
    put_float(rt, matrix + 0x14u, 1.0f);
    put_float(rt, matrix + 0x28u, 1.0f);
    put(rt, matrix + 0x10u, 0u);
    put(rt, matrix + 0x20u, 0u);
    put(rt, matrix + 4u, 0u);
    put(rt, matrix + 0x24u, 0u);
    put(rt, matrix + 8u, 0u);
    put(rt, matrix + 0x18u, 0u);
    put(rt, matrix + 0xCu, 0u);
    put(rt, matrix + 0x1Cu, 0u);
    put(rt, matrix + 0x2Cu, 0u);
    call(rt, ctx, 0x08B4E9D4u, {camera, matrix});
    callf(rt, ctx, 0x08B4F3B0u, {camera}, {float_at(rt, source + 0x10u)});
    callf(rt, ctx, 0x08B4F2E4u, {camera}, {float_at(rt, source + 0xCu)});
    callf(rt, ctx, 0x08B4F47Cu, {camera}, {float_at(rt, source + 0x14u)});
}

} // namespace
} // namespace new_batch_main_120
} // namespace gt::game

#define NEWMAIN120(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_120::name, gt::ReturnKind::kind)
NEWMAIN120(0x08922DF4u, func_08922DF4, Word);
NEWMAIN120(0x08AD7D5Cu, func_08AD7D5C, Word);
NEWMAIN120(0x08AE1044u, func_08AE1044, Word);
