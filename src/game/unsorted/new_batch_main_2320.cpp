// Main batch 2320 (draft-only, unverified): structured C read from tools.disasm.
// 0x0882D758 is the byte-identical twin of 0x0882D838 (0x0882D838 - 0x0882D758 = 0xE0, same 56 instructions and the same
// relocations), which batch 266 decompiled and verified as construct_with_member (src/game/unsorted/hot_batch_266.cpp).
// This draft follows that verified body: the callees see this function's saved registers as the asm sets them (s2 = a0,
// s1 = 0x08CF0000, then s0 = the member and, at the guard, s0 = a0 + 0x18, s1 = the guard and s3 = the record), and one of
// them reads s2 as the object, which the earlier drafts left at the caller's value (the gate's heap writes of `self`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2320 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

} // namespace
} // namespace new_batch_main_2320
} // namespace gt::game

#define NEW2320(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2320::name, gt::ReturnKind::kind)
