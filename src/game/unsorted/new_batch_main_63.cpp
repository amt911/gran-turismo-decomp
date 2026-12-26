// New batch, main session 63 (DRAFT, unverified): long functions (640..720 bytes) the recompiler emitted, written by hand as
// structured C from `tools.disasm`. v0 is left as the original leaves it on every path (call helpers set it the way the
// original's `jal`/`jalr` has it). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_63 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}

// `lw v0, (object); lw v1, slot(v0); jalr v1`: at the jalr v0 holds the vtable and v1 the target.
GuestResult call_virtual_v1(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[2] = table;
    ctx.gpr[3] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// 0x088CD9C8 (a0 = out block, a1 = source object, a2 = count): reads the object through its virtual getters into the block:
// flag bits of the word at +0 (slots 0x0C..0x14, 0x3C..0x4C), bytes/half/words at +1..+0x18 (slots 0x08, 0x18..0x30), a float at +0x9C
// (slot 0x50), flag bits of the word at +0xA0 (0x54, 0x5C, 0x60) and a byte at +0xA1 (0x58); then `count` pairs of words at +0x1C / +0x5C.

} // namespace
} // namespace new_batch_main_63
} // namespace gt::game

#define NEW63(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_63::name, gt::ReturnKind::kind)
