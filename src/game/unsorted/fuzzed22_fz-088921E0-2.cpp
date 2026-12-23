// Main-session batch 3581: drafts for the formal-equivalence proof (tools.equiv); no game route reaches them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3581_f22 {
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
// A call whose v0, v1 and f0 are all kept, with optional float arguments ($f12, $f13).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
// A big-endian word of the loaded data (`lw` + `wsbw`).
u32 swapped_word(Runtime &rt, u32 a) { return __builtin_bswap32(word(rt, a)); }

// a0 = object, a1 = index. Returns a value in f0, limited to the range [global 0x08CE30AC, data + 0x1360].

} // namespace
} // namespace new_batch_main_3581_f22
} // namespace gt::game

#define NEW3581(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3581_f22::name, gt::ReturnKind::kind)
