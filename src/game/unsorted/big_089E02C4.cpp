// Big function 0x089E02C4: structured C written from tools/disasm and repaired against the asm (equiv drafts, 2026-12-16).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089E02C4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct call: v0, v1 and f0 are afterwards the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` with a0 = object.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + slot), {object});
}
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (int i = 0; i < 8; ++i) saved[i] = c.gpr[16 + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegisters() {
        for (int i = 0; i < 8; ++i) ctx.gpr[16 + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// FPU multiply with the asm's operand order (fs first): a NaN operand comes back quieted, fs's first.
inline bool fpu_nan_operand(float a, float b, float &out) {
    // A NaN operand comes back quieted, fs's first: what the host's addss/subss/mulss do in the recompiled original.
    // Written in C, not host assembly, so the file builds on every target.
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u); return true; }
    return false;
}
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r; return fpu_nan_operand(a, b, r) ? r : a * b;
}

// 0x089E02C4 (a0 = settings, a1 = object, a2 = source, a3 = argument of the object's virtual +0x110): sets the object up.
void func_089E02C4(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    const float saved20 = ctx.fpr[20];
    const float saved21 = ctx.fpr[21];
    const float saved22 = ctx.fpr[22];
    {
        GuestFrame frame(ctx, 0x50u);
        const u32 settings = ctx.gpr[4];
        const u32 object = ctx.gpr[5];
        const u32 source = ctx.gpr[6];
        const u32 extra = ctx.gpr[7];
        ctx.gpr[19] = extra;
        ctx.gpr[18] = source;
        ctx.gpr[17] = settings;
        ctx.gpr[16] = object;
        const float width = float_at(rt, source + 0x18u);
        const float height = float_at(rt, source + 0x1Cu);
        ctx.fpr[21] = width;
        ctx.fpr[20] = height;
        call(rt, ctx, 0x089A8B68u, {object});
        const float first = ctx.fpr[0];
        ctx.fpr[22] = first;
        call(rt, ctx, 0x089A8B80u, {object});
        const float second = ctx.fpr[0];
        const float f4 = float_at(rt, settings + 0x1ECu);
        const float f1 = float_at(rt, settings + 0x1F8u);
        const float f2 = float_at(rt, settings + 0x1E8u);
        const float f3 = float_at(rt, settings + 0x1FCu);
        const u32 table = word(rt, object);
        const float left = fmul_o(width, f2);
        const float bottom = fmul_o(height, f3);
        const float right = fmul_o(width, f1);
        const float top = fmul_o(height, f4);
        ctx.fpr[21] = right;
        ctx.fpr[20] = top;
        put_float(rt, frame.at(0x10u), left);
        put_float(rt, frame.at(0x1Cu), bottom);
        put_float(rt, frame.at(0xCu), second);
        put_float(rt, frame.at(8u), first);
        put_float(rt, frame.at(0x14u), top);
        put_float(rt, frame.at(0x18u), right);
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        ctx.gpr[3] = table;
        call_indirect(rt, ctx, word(rt, table + 0x110u), {object, extra});
        rt.memory().store8(object + 0x118u, 1u);
        rt.memory().store8(object + 0x150u, static_cast<std::uint8_t>((word(rt, settings + 0x1B0u) >> 7) & 1u));
        rt.memory().store8(object + 0x151u, static_cast<std::uint8_t>((word(rt, settings + 0x1B0u) >> 8) & 1u));
        rt.memory().store8(object + 0x152u, static_cast<std::uint8_t>((word(rt, settings + 0x1B0u) >> 9) & 1u));
        call(rt, ctx, 0x089641C4u, {object + 0x160u, settings + 0x1C0u});
        put(rt, object + 0x170u, word(rt, settings + 0x1E0u));
        const u32 last = word(rt, settings + 0x1E4u);
        put(rt, object + 0x11Cu, source);
        put(rt, object + 0x174u, last);
        call(rt, ctx, 0x089A932Cu, {object, frame.at(0u), frame.at(0x10u)});
        call(rt, ctx, 0x089A8C24u, {object});
        virtual_call(rt, ctx, object, 0x114u);
    }
    ctx.fpr[20] = saved20;
    ctx.fpr[21] = saved21;
    ctx.fpr[22] = saved22;
}

} // namespace

} // namespace big_089E02C4
} // namespace gt::game

GT_DECOMP(0x089E02C4u, gt::game::big_089E02C4::func_089E02C4, gt::ReturnKind::Word);
