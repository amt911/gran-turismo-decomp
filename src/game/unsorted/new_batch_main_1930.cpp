// New batch, main session 1930: six functions that mismatched or were skipped twice in earlier drafts, redrafted from the asm
// (tools.disasm). Structured C: named locals, G[n] only at the call boundary. Draft only: the differential gate decides.
// 0x08B1E618 is not here (list walk over a global object: its node semantics are not settled from the asm alone).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1930 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A `jal` whose callee takes float arguments in $f12.. (the caller's f12 is passed as the floats).
u32 call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 unsigned_byte(Runtime &rt, u32 a) { return rt.memory().load8(a); }
float f32(u32 bits) { return std::bit_cast<float>(bits); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// An `assert`-style helper in the original: the caller passes the message and it does not return in practice.
void assert_call(Runtime &rt, AllegrexContext &ctx, u32 target, u32 message) { call(rt, ctx, target, {message}); }

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B05084 (187 insns): the object constructor. Fills a block of 0x120 bytes from the allocator with its links and
// defaults, calls its eight sub-initialisers, writes the two global-table pointers and tail-calls the registration with
// `a1` (or 0x60 when the caller passed none). Frame 0x40.
// Stack slots of the original: 0 = (a3 ? a3<<2 : 0x100), 4 = (a3 ? a3 : 0x40), 8 = the caller's a1.

// ---------------------------------------------------------------------------------------------------------------------
// 0x0890FEB0 (208 insns): per-frame update of a camera-like object (self = a0, out = a1, obj = a2 with a vtable).
// The float argument (f12) is kept across the calls. Frame 0x80.

// ---------------------------------------------------------------------------------------------------------------------
// 0x08929104 (184 insns): the big constructor of a renderer-like object (fp = a0). Calls the sub-initialisers, writes
// their vtable-like pointers, then zeroes the flag and array blocks and returns 2 in v0.

// ---------------------------------------------------------------------------------------------------------------------
// 0x0895E6A8 (228 insns): fills a block of float tuning values from the table at 0x08CDE6xx (when the flag at 0x08CF35EE is
// set), then, for a non-zero input record, the per-field scaled values. Frame 0x10.

}  // namespace
}  // namespace new_batch_main_1930
}  // namespace gt::game

#define MAIN1930(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1930::name, gt::ReturnKind::kind)
