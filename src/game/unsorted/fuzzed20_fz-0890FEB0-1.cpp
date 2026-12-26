// New batch, main session 2096: functions that mismatched the gate in an earlier draft or were skipped twice as too hard,
// redrafted from the asm (tools.disasm). Structured C: named locals, G[n] only at the call boundary, delay slots read as
// "runs before the call/branch". Draft only: the differential gate decides.
// 0x08B1E618 and 0x089BC7E4 are not here: both walk C++ containers whose node/refcount ownership the asm alone does not
// settle (the same reason 0x08B1E618 was left out of batch 1930).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2096_f20 {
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
// A call whose callee leaves v1 / f0 worth keeping (or takes floats in $f12..); afterwards v0 / v1 / f0 are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 unsigned_byte(Runtime &rt, u32 a) { return rt.memory().load8(a); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// ---------------------------------------------------------------------------------------------------------------------
// 0x088EE9A4 (185 insns): constructor of a large object (self = a0): vtable, four allocated members, the two 0x90-byte records
// of the pool at +0x218, the pointer / table / flag blocks and the four-record arrays at the end. No argument is read past a0.

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B05084 (187 insns): the object constructor. Fills a block of 0x120 bytes from the allocator with its links and
// defaults, calls its seven sub-initialisers, writes the two global-table pointers and tail-calls the registration with
// `a1` (or 0x60 when the caller passed none). Frame 0x40.
// Stack slots of the original: 0 = (a3 ? a3<<2 : 0x100), 4 = (a3 ? a3 : 0x40), 8 = the caller's a1.

// ---------------------------------------------------------------------------------------------------------------------
// 0x088C9088 (207 insns): builds the 20-entry table at self+0x8E4 from the two procedural parameters (a1 selects the detail
// level through 0x088D2C30, f12 is the radius) and the four generated vectors: it writes 20 records of six floats.
// Returns 0x28 (the loop bound the original leaves in v0). Frame 0xD0.

// ---------------------------------------------------------------------------------------------------------------------
// 0x08860C80 (214 insns): one entry of the per-index block at self+0x4120+0x50*index (a1). Builds the two 0x30-byte stack
// objects, the lookup key at sp+8, drives the add/remove path through 0x088A26E0 / 0x088D7B04 and finishes with the
// 0x0885FAA4 update; returns the 0x088D7B04 answer (0 when the lookup missed). Frame 0xE0.

} // namespace
} // namespace new_batch_main_2096_f20
} // namespace gt::game

#define MAIN2096(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2096_f20::name, gt::ReturnKind::kind)
