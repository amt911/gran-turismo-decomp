// New batch main-3445 (draft for formal proof, tools.equiv). Structured C from tools.disasm; no names (no evidence).
// Skipped: 0x08BB1534 (its only instruction jumps to itself), 0x08B35530 (break), 0x08ACCD54 (the 28 bytes include two
// instructions after the tail jump that no path reaches).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3445 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08B84938 (t2 = a flag): f0 = 0xFF800000 when t2 is zero, 0xFF80FFFF otherwise; a0 and a2 hold the same values as the asm.

// 0x08BAA4E0 (a0 = first, a1 = end): when a0 != a1, the word at +0xA4 of every 0xAC-byte record from a0 up to a1 becomes 0x08CC1AA8;
// v0 is that value then; a0 ends at a1.

} // namespace
} // namespace new_batch_main_3445
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3445::name, gt::ReturnKind::kind)
