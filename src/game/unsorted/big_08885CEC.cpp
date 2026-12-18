// Big function 0x08885CEC: structured C written from tools/disasm and repaired against the asm (equiv drafts, 2026-12-16).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08885CEC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved general registers: the originals save and restore them, the bodies set them because callees may read
// them (the harness compares them at return).
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[10];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[28];
        saved[9] = c.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[28] = saved[8];
        ctx.gpr[30] = saved[9];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;
};
// --- 08885CEC: a destructor: releases the two objects at +0x190 and +0x194 through their virtual at +0x2C, runs
// 0x08884B98, frees the blocks behind +0x188 and +0x184, drops the reference at +0x6C and finally destroys the
// sub-object at +0x50 (vtable 0x08CC1798, 0x08AF86DC).
void func_08885CEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[16] = self;
    u32 member = word(rt, self + 0x190u);
    if (member != 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, member) + 0x2Cu), {member});
        put(rt, self + 0x190u, 0u);
    }
    member = word(rt, self + 0x194u);
    if (member != 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, member) + 0x2Cu), {member});
        put(rt, self + 0x194u, 0u);
    }
    call(rt, ctx, 0x08884B98u, {self});
    const u32 empty = 0x08D75298u;
    u32 block = word(rt, self + 0x188u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B93554u, {block - 0xCu, frame.at(1u)});
        }
    }
    block = word(rt, self + 0x184u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B93554u, {block - 0xCu, frame.at(0u)});
        }
    }
    const u32 reference = word(rt, self + 0x6Cu);
    if (reference != 0u) {
        u32 old = word(rt, reference + 4u);
        put(rt, reference + 4u, old - 1u);
        ctx.gpr[2] = 1u;
        if (old == 1u) {
            call_indirect(rt, ctx, word(rt, word(rt, reference) + 8u), {reference});
            old = word(rt, reference + 8u);
            put(rt, reference + 8u, old - 1u);
            ctx.gpr[2] = 1u;
            if (old == 1u) call_indirect(rt, ctx, word(rt, word(rt, reference) + 0xCu), {reference});
        }
    }
    put(rt, self + 0x50u, 0x08CC1798u);
    call(rt, ctx, 0x08AF86DCu, {self + 0x50u});
}

} // namespace

} // namespace big_08885CEC
} // namespace gt::game

GT_DECOMP(0x08885CECu, gt::game::big_08885CEC::func_08885CEC, gt::ReturnKind::Word);
