// New functions, main-session batch 3586: drafts for the formal equivalence proof (no game route reaches them).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3586_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A call keeping both result words (v0 and v1) in the context.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const auto result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// The callee-saved registers (s0-s7, fp), restored on every exit.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 s[8];
    u32 fp;
    explicit SavedRegisters(AllegrexContext &c) : ctx(c), fp(c.gpr[30]) {
        for (u32 i = 0u; i < 8u; ++i) s[i] = c.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (u32 i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = s[i];
        ctx.gpr[30] = fp;
    }
};

// 0x08AAADC8 (a0 = object, a1 = argument of the temporary built on the stack).
constexpr u32 kNullMemberMessage = 0x08CB30B0u;
constexpr u32 kEmptyStringData = 0x08D74FD0u;

// s0 = the member at +4; a null one is reported first (and stays null).
void require_member(Runtime &rt, AllegrexContext &ctx) {
    if (ctx.gpr[16] == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMemberMessage});
}

// Drops the string whose character pointer is `data`; `scratch` is the allocator temporary.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 representation = data - 12u;
    ctx.gpr[16] = representation;
    if (ctx.gpr[22] == representation) return;
    const u32 left = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(left) <= 0) call(rt, ctx, 0x08B8542Cu, {representation, scratch});
}


// 0x08C515B4 (a0 = tree, a1 = string key: first byte, +4 data, +8 length): unique insert; v0 = node, v1 = inserted flag
// in the low byte of a stack word.

} // namespace
} // namespace new_batch_main_3586_f14
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3586_f14::name, gt::ReturnKind::kind)
