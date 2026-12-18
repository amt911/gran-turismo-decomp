// Big function 0x08A5E294 (a0 = the compared object, a1 = the destination, a3 = a holder of the source object): the
// source's vtable method at +0x50 answers a 64-bit value in v0/v1, and the product of that with a0's +0x18/+0x1C pair
// goes to the builder 0x08A5DEE8 at sp (its a1 is the $a1 the virtual callee left, never loaded here); the temporary is
// then copied over a1 unless it is sp, and released. v0 = that release's answer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A5E294 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

// A guest call that hands on v0/v1/f0 and the $a1 the callee left: the original's next call reads $a1 when it does not
// load it itself (GuestResult::a1).
GuestResult call_keep_a1(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}

} // namespace

void func_08A5E294(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[7]);  // $s2: loaded once, before anything else
    const u32 low = word(rt, self + 0x18u);   // $s0: the multu's first factor
    const u32 high = word(rt, self + 0x1Cu);  // $s1: the second madd's
    if (object == 0u) {
        ctx.gpr[2] = call_guest(rt, ctx, 0x08A5BB7Cu, {0x08CB0080u});
    }
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x50u);
    ctx.gpr[3] = table;   // $v1 at the `jalr`: the vtable (the first madd's second factor)
    ctx.gpr[2] = method;  // $v0 at the `jalr`: the method itself, not the vtable
    const GuestResult answer = call_keep_a1(rt, ctx, method, {object});
    // multu + two madd: the low 64 bits of (high:low) * (v1:v0).
    const u64 product = (static_cast<u64>(high) << 32 | low) * (static_cast<u64>(answer.v1) << 32 | answer.v0);
    call_keep_a1(rt, ctx, 0x08A5DEE8u,
                 {frame.at(0), ctx.gpr[5], static_cast<u32>(product), static_cast<u32>(product >> 32)});
    if (destination != frame.at(0)) call_keep_a1(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0))});
    ctx.gpr[2] = call_keep_a1(rt, ctx, 0x08A5B9ECu, {frame.at(0), ctx.gpr[5]}).v0;
}

} // namespace big_08A5E294
} // namespace gt::game

GT_DECOMP(0x08A5E294u, gt::game::big_08A5E294::func_08A5E294, gt::ReturnKind::Word);
