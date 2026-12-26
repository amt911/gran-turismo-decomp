// New batch 2019: hand-written structured C from `tools.disasm`, at the addresses the batch-1930 draft
// (commit 5e393ceb, new_batch_main_1930.cpp) mismatched. Draft only — nothing here is gate-verified yet; the
// input shapes live in /home/andres/repos/gt-ops/shapes/shapes_main2019.txt.
//
// v0 on every exit path is the asm's v0, not "whatever the last callee returned": a jal into a function that
// never writes v0 leaves the caller's v0 in place (0x0895E63C is a field-clearing leaf with no v0 store), and
// `lui v0, %hi(...)` leaves the high half there until the load that follows overwrites it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2019 {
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
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 unsigned_byte(Runtime &rt, u32 a) { return rt.memory().load8(a); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B05084 (out = a0, size = a1, a = a2, b = a3): builds the 0x120-byte object o = 0x08B62344(0x120), the twin of
// 0x08B04D98 (this body is its instructions word for word; only one relocated `j` differs). Writes o[0] = o and
// o[4] = the address of a function-local static, sets the tuning floats and the count 5, and goes on in the tail call
// 0x08B039F8(o, size or 0x60, 0x10) -> 0x08B05DC4(o + 0xC8, ...). Frame 0x40.
// NOT REGISTERED: same body as 0x08B04D98, which mismatched 11 of 11 compared cases because 0x08B05DC4 grows the
// vector at o + 0xC8 with records copied from a dead stack slot of its own frame (FINDINGS: "A function whose tail
// callee reads uninitialised stack cannot be proven"); the batch-1930 gate saw the same on this address. Kept for
// when that class is solvable.

// ---------------------------------------------------------------------------------------------------------------------
// 0x0895E6A8 (self = a0, in = a1, a2's low byte gates the tuning block): clears/floats the block at self from the
// 0x08CDE6xx tables when the global flag at 0x08CF35EE is set, then, for an ordered 9-byte record at `in`
// (b0 != 0, b7 < b0, b8 < b1, b5 < b7, b6 < b8, b2 < b1), writes the scaled values and the three bytes at
// 0x08CDE612 / 0x08CDE616 / 0x08CDE617. Frame 0x10.
// v0: the clearing call 0x0895E63C writes no v0, so the entries' v0 survives it; on the flag == 0 path v0 is the
// `lui v0, %hi(0x08CF35EE)` half (the batch-1930 gate saw exactly that: 0x08CF0000 against the draft's 0), on the
// flag != 0 path the block's last `lbu v0` (0x08CDE6EC), the failed `sltu` answers 0, and the full path ends with v0 = 1.

}  // namespace
}  // namespace new_batch_main_2019
}  // namespace gt::game

#define NEW2019(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2019::name, gt::ReturnKind::kind)
// dead frame slot into the new vector records (FINDINGS 2026-10-16), so the gate cannot prove it — see the comment above.
