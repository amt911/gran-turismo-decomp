// Hot batch 341: the graphics library's matrix-stack helpers (a state block with a table of matrix pointers at +0xD00, the
// stack index at +0xD10, dirty-flag words at +0xD18 / +0xD1C and the words they are merged from at +0xD20 / +0xD24), written
// as structured C from `tools.disasm` and verified by synthetic cases. The VFPU is touched only through include/gt/vfpu.hpp,
// operation by operation, because the harness compares the register file.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_341 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
namespace v = gt::vfpu;

// A guest call; afterwards v0 / v1 hold its results, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace
} // namespace hot_batch_341
} // namespace gt::game

#define HOT341(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_341::name, gt::ReturnKind::kind)
