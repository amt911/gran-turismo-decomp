// Main-session batch 2087: eleven bodies that earlier drafts mismatched or skipped. Hand-written structured C from
// `tools.disasm`; no names (none has evidence), no byte-for-byte claim. Unverified drafts: the gate decides.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2087 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

float f_bits(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call: the listed arguments go to a0-a3/t0-t3 (unlisted registers keep their current value), floats to
// f12..., and afterwards v0/v1/f0 are the callee's, as after the `jal`.
GuestResult call_g(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                   std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call (the target is v0 at entry, its own address).
u32 call_v(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_indirect(rt, ctx, target, arguments);
}
s32 sbyte(Runtime &rt, u32 address) { return static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))); }

// ---------------------------------------------------------------------------------------------------------------------
// 0x08AA6A4C: runs a small sentinel-list walk (0x08AA5E90) then rebuilds the container at +0x1C when the count at
// +0x18 is non-zero: two list passes (0x08B855E0/0x08B5F100, then 0x08AA6178).

// ---------------------------------------------------------------------------------------------------------------------
// 0x08ACEBC4: constructs the object in a0 by initialising its three sub-blocks and every contained helper.

} // namespace
} // namespace new_batch_main_2087
} // namespace gt::game

#define NEWMAIN2087(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2087::name, gt::ReturnKind::kind)
