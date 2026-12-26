// New batch main-115 (draft by a delegate, unverified: the gate runs after). Structured C from `tools.disasm`.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_115 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// Words at base + from, base + from + 4 ... base + to (inclusive) are set to zero.
void zero_words(Runtime &rt, u32 base, u32 from, u32 to) {
    for (u32 offset = from; offset <= to; offset += 4u) put(rt, base + offset, 0u);
}

} // namespace
} // namespace new_batch_main_115
} // namespace gt::game

#define NEWM115(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_115::name, gt::ReturnKind::kind)
