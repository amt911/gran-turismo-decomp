// Main-session draft batch 2448: functions whose earlier drafts mismatched in the gate, rewritten from tools.disasm.
// Unverified: the differential gate and the boot check are Claude's pass, not this file's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2448 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers the original sets before the jal (a0-a3, t0-t3 in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same with float argument registers (f12-f15) and the callee's v0 / v1 / f0 kept.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                     std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The callee-saved registers these bodies use (s0-s7, fp and f20).
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 gpr[9];
    float fpr[1];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) gpr[i] = c.gpr[16u + i];
        gpr[8] = c.gpr[30];
        fpr[0] = c.fpr[20];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = gpr[i];
        ctx.gpr[30] = gpr[8];
        ctx.fpr[20] = fpr[0];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;
};

// 0x088F587C: fills the 0x3C-byte record at a0 from the source object a1 (a2 is a small id, stored at +0x02).
// The source's holder word at +0x08 gates the body; the holder's byte at +0x02 answers directly when set.
void func_088F587C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 id = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(ctx);
    const u32 holder = word(rt, source + 0x08u);
    const u32 gate = rt.memory().load8(holder + 0x02u);
    if (gate != 0u) {
        ctx.gpr[2] = gate;
        return;
    }
    const u32 first = call_set(rt, ctx, 0x08949A08u, {word(rt, source + 0x0Cu)});
    const u32 state = call_set(rt, ctx, 0x08955300u, {source, id});
    const u32 pose = call_set(rt, ctx, 0x0893C780u, {source, id});
    const u32 gear = rt.memory().load8(state + 0xE9u);
    float weight = 0.0f;
    if (rt.memory().load8(state + 0x10Cu) != 0u) {
        u32 group = 0u;
        if (gear < 0x17u) {
            const u32 bit = 1u << gear;
            group = 1u;
            if ((bit & 0x703Cu) == 0u) {
                group = 2u;
                if ((bit & ((0x70u << 16) | 0x40u)) == 0u) group = 0u;
            }
        }
        float scale = float_at(rt, state + 0x104u);
        if (first != 0u) scale = scale * 0.8f;
        group = group * 132u;
        // func_089467AC reads a3 / t0-t2 as scratch it fills in itself (0x089468B0); the original hands it the caller's
        // stale values, so the context's go in.
        weight = call_set(rt, ctx, 0x089467ACu,
                          {0x08CE9C88u + group + 0x20u, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9],
                           ctx.gpr[10]},
                          {scale})
                     .f0;
        const float along = call_set(rt, ctx, 0x089467ACu,
                                     {0x08CE9C88u + group + 0x6Cu, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8],
                                      ctx.gpr[9], ctx.gpr[10]},
                                     {float_at(rt, state + 0x100u)})
                                .f0;
        const u32 base = 0x08CE9C88u + group;
        weight = call_set(rt, ctx, 0x08B49D7Cu, {}, {along * along + weight * weight}).f0;
        const float over = float_at(rt, state + 0x4Cu) - float_at(rt, base + 0x7Cu);
        if (0.0f < over) weight = weight + over * float_at(rt, base + 0x80u);
        if (gear == 8u) {
            weight = 0.0f;
        } else {
            if (!(weight == 0.0f)) weight = weight + float_at(rt, base + 0x78u);
            if (1.0f < weight) weight = 1.0f;
        }
    }
    const u32 tag = call_set(rt, ctx, 0x089552F4u, {source});
    rt.memory().store16(out, tag);
    rt.memory().store16(out + 0x02u, id);
    put(rt, out + 0x04u, gear);
    put_float(rt, out + 0x2Cu, weight);
    put_float(rt, out + 0x18u, float_at(rt, pose + 0x10u));
    put_float(rt, out + 0x14u, float_at(rt, holder + 0x704u) + float_at(rt, state + 0x10u));
    put_float(rt, out + 0x08u, float_at(rt, holder + 0x10u) + float_at(rt, state));
    put_float(rt, out + 0x0Cu, float_at(rt, state + 0xBCu));
    put_float(rt, out + 0x10u, -(float_at(rt, holder + 0x14u) + float_at(rt, state + 0x04u)));
    for (u32 i = 0u; i < 4u; ++i) put_float(rt, out + 0x1Cu + 4u * i, float_at(rt, pose + 0x18u + 4u * i));
    put_float(rt, out + 0x28u, float_at(rt, out + 0x28u) + float_at(rt, out + 0x20u) * -0.05f);
    put_float(rt, out + 0x30u, float_at(rt, state + 0x3Cu));
    put_float(rt, out + 0x34u, float_at(rt, state + 0x30u));
    put_float(rt, out + 0x38u, float_at(rt, state + 0x34u));
    ctx.gpr[2] = gear;
}

// 0x08AFDA58 (a0, a1, a2, a3, t0 = the entry list, t1 = the entry count, t2, t3 = two objects, and four stack arguments):
// builds t1 16-byte entries at t0 from the tables at a0+0xD8 / t3+0xD8; returns the stack word the builder leaves at
// the caller's +0x08. The stack block at sp+0x00..0x0C is the builder's outgoing argument area.

} // namespace
} // namespace new_batch_main_2448
} // namespace gt::game

#define NEW2448(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2448::name, gt::ReturnKind::kind)
NEW2448(0x088F587Cu, func_088F587C, Word);
