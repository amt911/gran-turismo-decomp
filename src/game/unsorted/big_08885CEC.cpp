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
} // namespace

} // namespace big_08885CEC
} // namespace gt::game

