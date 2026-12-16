// Main-session draft batch 2448: functions whose earlier drafts mismatched in the gate, rewritten from tools.disasm.
// Unverified: the differential gate and the boot check are Claude's pass, not this file's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2448_s2 {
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

// 0x08AF77DC (a0 = the state block, f12 = the per-frame delta): a bouncing segment runner over the 8-byte entries of
// the table at +0x08. +0x10 holds the distance left in the current segment, +0x0C / +0x0E the two indices, +0x14 a
// settle counter, +0x16 the step direction, +0x17 the finished byte and +0x01 the mode that decides which index moves.

// 0x08AFDA58 (a0, a1, a2, a3, t0 = the entry list, t1 = the entry count, t2, t3 = two objects, and four stack arguments):
// builds t1 16-byte entries at t0 from the tables at a0+0xD8 / t3+0xD8; returns the stack word the builder leaves at
// the caller's +0x08. The stack block at sp+0x00..0x0C is the builder's outgoing argument area.
void func_08AFDA58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 slice = ctx.gpr[7];
    u32 list = ctx.gpr[8];
    const s32 count = static_cast<s32>(ctx.gpr[9]);
    const u32 kind = ctx.gpr[10];
    const u32 other = ctx.gpr[11];
    GuestFrame frame(ctx, 0xE0u);
    const u32 sp = frame.at(0u);
    // The prologue's saves and spills (callees see them; the epilogue and the loop re-read them).
    static constexpr unsigned saved_slots[8] = {0xA0u, 0xA4u, 0xA8u, 0xACu, 0xB0u, 0xB4u, 0xB8u, 0xBCu};
    for (unsigned i = 0; i < 8u; ++i) put(rt, sp + saved_slots[i], ctx.gpr[16u + i]);
    put(rt, sp + 0xC0u, ctx.gpr[30]);
    put(rt, sp + 0xC4u, ctx.gpr[31]);
    put_float(rt, sp + 0xD0u, ctx.fpr[20]);
    put(rt, sp + 0x98u, slice);
    put(rt, sp + 0x90u, arg1);
    put(rt, sp + 0x94u, arg2);
    put(rt, sp + 0x9Cu, kind);
    struct ReloadFromFrame {
        Runtime &rt_;
        AllegrexContext &ctx_;
        u32 base_;
        ~ReloadFromFrame() {
            for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = word(rt_, base_ + saved_slots[i]);
            ctx_.gpr[30] = word(rt_, base_ + 0xC0u);
            ctx_.gpr[31] = word(rt_, base_ + 0xC4u);
            ctx_.fpr[20] = float_at(rt_, base_ + 0xD0u);
        }
    } reload_from_frame{rt, ctx, sp};
    const u32 base = word(rt, self + 0xD8u) + (slice << 9) + 0x80u;
    if (count > 0) {
        for (u32 i = 0u;; ++i) {
            const GuestResult found = call_set(rt, ctx, 0x08B03170u, {base, word(rt, sp + 0x9Cu), list, sp + 0x18u}, {});
            if (static_cast<s32>(found.v0) >= 0) {
                const u32 slot = found.v0;
                put(rt, sp + 0x14u, list);
                const GuestResult object = call_set(rt, ctx, 0x08C46034u, {self, sp + 0x14u}, {});
                put(rt, sp + 0x84u, object.v1);
                put(rt, sp + 0x38u, object.v1);
                put(rt, sp + 0x80u, object.v0);
                put(rt, sp + 0x34u, object.v0);
                const u32 vector = word(rt, object.v1);
                put_float(rt, sp + 0x6Cu, float_at(rt, vector));
                put_float(rt, sp + 0x70u, float_at(rt, vector + 4u));
                put_float(rt, sp + 0x74u, float_at(rt, vector + 8u));
                (void)call_set(rt, ctx, 0x08BAC284u, {sp + 0x48u, object.v0, sp + 0x6Cu}, {});
                const GuestResult placed = call_set(rt, ctx, 0x08BDCCB8u, {sp + 0x48u, self + 0x20u}, {});
                put(rt, sp + 0x84u, placed.v1);
                put(rt, sp + 0x30u, placed.v1);
                put(rt, sp + 0x80u, placed.v0);
                put(rt, sp + 0x2Cu, placed.v0);
                (void)call_set(rt, ctx, 0x08BAE2FCu, {sp + 0x54u, placed.v0, placed.v1}, {});
                const u32 item = call_set(rt, ctx, 0x08C45D8Cu, {base + (slot << 4) + 0xE0u}, {}).v0;
                const GuestResult located = call_set(rt, ctx, 0x08BAE278u, {self, item}, {});
                put(rt, sp + 0x28u, located.v1);
                put(rt, sp + 0x84u, located.v1);
                put(rt, sp + 0x24u, located.v0);
                put(rt, sp + 0x80u, located.v0);
                const GuestResult source = call_set(rt, ctx, 0x08BAE28Cu, {sp + 0x24u}, {});
                put(rt, sp + 0x10u, source.v0);
                (void)call_set(rt, ctx, 0x08BAC284u, {sp + 0x6Cu, word(rt, source.v0), word(rt, source.v0 + 4u)}, {});
                (void)call_set(rt, ctx, 0x08BAE364u, {sp + 0x60u, sp + 0x6Cu}, {});
                const GuestResult oriented = call_set(rt, ctx, 0x08BAC270u, {sp + 0x54u, other + 0x20u}, {});
                put(rt, sp + 0x80u, oriented.v0);
                put(rt, sp + 0x84u, oriented.v1);
                put(rt, sp + 0x1Cu, oriented.v0);
                put(rt, sp + 0x20u, oriented.v1);
                (void)call_set(rt, ctx, 0x08BAC428u, {sp + 0x3Cu, oriented.v0, oriented.v1}, {});
                put(rt, sp + 0x00u, word(rt, sp + 0xE4u));
                put(rt, sp + 0x04u, i);
                put(rt, sp + 0x08u, sp + 0x3Cu);
                put(rt, sp + 0x0Cu, sp + 0x60u);
                const GuestResult made =
                    call_set(rt, ctx, 0x08B01F0Cu,
                             {word(rt, sp + 0x90u), sp + 0xE8u, 1u, word(rt, sp + 0x94u), word(rt, sp + 0x98u), slot,
                              sp + 0x48u, word(rt, sp + 0xE0u)},
                             {});
                if (made.v0 == 0u) break;  // beqz v0 -> the epilogue, not the loop's next step
                const u32 entry = made.v0;
                put_float(rt, entry + 0x30u, float_at(rt, sp + 0x18u));
                const u32 first = word(rt, self + 0xD8u);
                const u32 second = word(rt, other + 0xD8u);
                const float y = float_at(rt, first + 0x68u) + float_at(rt, second + 0x68u);
                const float x = float_at(rt, first + 0x64u) + float_at(rt, second + 0x64u);
                put_float(rt, entry + 0x24u, y * 0.5f);
                put_float(rt, entry + 0x28u, x * 0.5f);
                const u32 first2 = word(rt, self + 0xD8u);
                const u32 second2 = word(rt, other + 0xD8u);
                put_float(rt, entry + 0x2Cu, float_at(rt, first2 + 0x6Cu) * float_at(rt, second2 + 0x6Cu));
                const u32 flags = word(rt, sp + 0xECu);
                put(rt, flags, word(rt, flags) | (1u << (i & 31u)));
            }
            list = list + 0x10u;
            if (static_cast<u32>(count) == i + 1u) break;
        }
    }
    ctx.gpr[2] = word(rt, sp + 0xE8u);
}

} // namespace
} // namespace new_batch_main_2448_s2
} // namespace gt::game

#define NEW2448(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2448_s2::name, gt::ReturnKind::kind)
NEW2448(0x08AFDA58u, func_08AFDA58, Word);
