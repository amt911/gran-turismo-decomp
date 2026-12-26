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

} // namespace big_08A5E294
} // namespace gt::game

