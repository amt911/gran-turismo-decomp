// Main-session batch 3597 (for proof). Structured C from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3597_p50 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A double in a register pair (soft-float ABI).
struct Pair {
    u32 lo;
    u32 hi;
};

Pair call2(Runtime &rt, AllegrexContext &ctx, u32 target, Pair a) {
    const GuestResult result = call_guest(rt, ctx, target, {a.lo, a.hi}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return {result.v0, result.v1};
}
Pair call4(Runtime &rt, AllegrexContext &ctx, u32 target, Pair a, Pair b) {
    const GuestResult result = call_guest(rt, ctx, target, {a.lo, a.hi, b.lo, b.hi}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return {result.v0, result.v1};
}
Pair load_pair(Runtime &rt, u32 address) {
    const u32 lo = word(rt, address);
    const u32 hi = word(rt, address + 4u);
    return {lo, hi};
}

constexpr u32 kAdd = 0x08B71328u;
constexpr u32 kSubtract = 0x08B712B0u;
constexpr u32 kMultiply = 0x08B71394u;
constexpr u32 kDivide = 0x08B71720u;
constexpr u32 kCompare = 0x08B71A90u;
constexpr u32 kAbsolute = 0x08B6E268u;
constexpr u32 kSquareRoot = 0x08B69EBCu;
constexpr u32 kConstants = 0x08CB6640u;

} // namespace
} // namespace new_batch_main_3597_p50
} // namespace gt::game

#define NEW3597(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3597_p50::name, gt::ReturnKind::kind)
