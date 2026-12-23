// Main-session batch 1778 (one function, drafted from tools.disasm).
// 0x08869900: the previous draft (batch 1619) failed the gate on RAM 1.1 MB below the entry sp
// (0x09EBDF60 / 0x09EBDFD0 held `this` originally, the global record 0x08D691D8 in the draft) --
// those stores are not in this function's asm: every store here is at +0x1A0..+0x1C4 of a0, and
// every callee receives exactly the register the asm sets, so the body below keeps that order and
// the argument shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1778 {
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

struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~Saved() { ctx.gpr[16] = s0; }
};

} // namespace
} // namespace new_batch_main_1778
} // namespace gt::game

#define NEW1778(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1778::name, gt::ReturnKind::kind)

