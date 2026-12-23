// Main-session batch 3579: functions no game route reaches, drafted from tools.disasm to be verified by formal proof.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3579_f1 {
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

// The empty string representation: a string whose header (data - 12) is this one is never released.
constexpr u32 kEmptyRep = 0x08D74FD0u;


// Reads up to nine values from a stream and stores them, transposed, into the 3x3 matrix at *(self + 0xC).

// Selects one of nine named entries (by `name`) and, when it changes, relabels the widgets of the current page.

} // namespace
} // namespace new_batch_main_3579_f1
} // namespace gt::game

#define NEWMAIN3579(address, name) GT_DECOMP(address, gt::game::new_batch_main_3579_f1::name, gt::ReturnKind::Word)
