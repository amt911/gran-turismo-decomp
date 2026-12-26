// New functions, main session batch 1086.
//
// 0x08B685B0 is the C library's pow: two doubles in, one out, and the statically linked runtime's own double
// operations in between (FINDINGS: the 0x08B6xxxx "soft-float / 64-bit code"). Every arithmetic step of the original
// is one call there, so the source is written as the arithmetic it is: a double goes in a0/a1 or a2/a3 as
// (low word, high word) and comes back in v0/v1.
//
// What each helper is was read off its call sites (none is named in the binary): 0x08B71328 adds, 0x08B712B0
// subtracts, 0x08B71394 multiplies, 0x08B71720 divides, 0x08B6E268 is fabs, 0x08B71CE0 converts a signed int,
// 0x08B71A90 and 0x08B71C58 compare (an answer above zero means "a greater than b"), 0x08B6E74C scales by a power of
// two, and the y == 0.5 answer tail-calls the square root at 0x08B69EBC. The constants are read at their own
// addresses (0x08CB66C8.. and the dp_h / dp_l / bp tables at 0x08C96048..), so no bit pattern is retyped here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1086 {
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

// A guest double as the runtime carries it: (v0, v1) = (low word, high word).
struct Dbl {
    u32 lo;
    u32 hi;
};

} // namespace

#define NEW1(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1086::name, gt::ReturnKind::kind)

} // namespace new_batch_main_1086
} // namespace gt::game
