// New batch main-3482 (draft for the formal proof, tools.equiv). Structured C from tools.disasm.
// Drafted: func_08B2CF88 (544 bytes). Skipped (not drafted): 08AA553C (byte-string loops), 08C728CC (dynamic sp adjust,
// virtual calls through the object), 08AA15C0 (many stack-local records), 08936A00 (format parser with table walks),
// 08B07FB4 and 089C3E4C (float returns from calls, which the call helper does not carry).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3482_p23 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

}  // namespace

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3482_p23::name, gt::ReturnKind::kind)

}  // namespace new_batch_main_3482_p23
}  // namespace gt::game
