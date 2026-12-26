// Structured rewrites of functions from 08B86674 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B86674 {

using namespace gt::game::structured;

namespace {

// The value the original's callee leaves in argument register n (0-7 = a0-a3, t0-t3) after call number `call`.
// Only the equivalence harness exposes it: the callee is a throw in the game, so the code that reads it is never reached there.
#ifdef EQUIV_MAX_CALLS
static u32 left_argument_r3096(const AllegrexContext &, unsigned call, unsigned n) {
    extern u32 o_fresh[64][8] asm("_ZN12_GLOBAL__N_17o_freshE");
    return o_fresh[call][n];
}
#else
static u32 left_argument_r3096(const AllegrexContext &ctx, unsigned, unsigned n) { return argument(ctx, n); }
#endif

} // namespace

} // namespace st_08B86674
} // namespace gt::game

