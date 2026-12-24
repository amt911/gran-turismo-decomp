// Fuzz-found draft, fixed against the asm and verified by synthetic cases (hand-built layout, config/synth_corpus/0894FE10.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <cstdint>
#include <initializer_list>
#include <bit>

namespace gt::game {
namespace big_0894FE10 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call with float arguments ($f12, $f13) and a float result ($f0).
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> arguments) {
    return call_guest(rt, ctx, target, {}, arguments).f0;
}
// Absolute value the way the asm does it (`c.lt.s f, 0; neg.s`): a NaN keeps its sign bit, which
// `fabsf` would clear.
float magnitude_of(float value) { return value < 0.0f ? -value : value; }

} // namespace
} // namespace big_0894FE10
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_0894FE10::name, gt::ReturnKind::kind)
