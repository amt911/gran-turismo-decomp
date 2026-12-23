// New batch main 321 (main session): one hand-written function from `tools/disasm` alone. Draft batch, not verified by
// the differential gate yet — the synthetic gate has to compare it (and its sabotage be pinned on it) before it counts.
//
// 0x08C437F8: the interpreter of one byte-coded record of a display list. The caller (0x08C44434) walks a list of
// records; each call reads the record's opcode byte through the cursor word *t0 and runs it:
//   a0 = self, the object whose +0x38 is an array of 0x30-byte entries (opcodes 3, 4, 59 and 60 call 0x08AF8624
//        with one entry of it),
//   a1 = an object whose first word those array opcodes pass on as the call's second argument,
//   a2 = an index (the asm moves it to a1 at entry; no opcode of this function reads it afterwards),
//   a3 = the context record: +4 is the output object (its vtable slots 0x10/0x14/0x18 take a byte, an object and the
//        spacing), +0xC a table of 4-byte entries the table opcodes index, +0x28 a flag that skips the block check,
//   t0 = the word holding the cursor into the byte stream, t1 = the mode the 10000/10001/10002 rows compare.
// The opcode dispatch is the jump table at 0x08CD75C8 (0x49 entries). Every opcode stores the advanced cursor and
// answers 1 to continue; opcode 0 answers 0, which ends the caller's loop. The output opcodes hand the graphics
// library's emitters (0x08B55FB0..0x08B56A00, each a GE command block) three conventions of float arguments: three
// big-endian stream words as $f12-$f14, four as $f12-$f15, or the floats of the table entry
// `word(a3+0xC) + 4*be16(+1)`. Opcode 8 scales the float at +0x0D by 0x08B5420C's answer and by 1000 and passes it as
// the spacing. The case labels are decimal so `tools.literal_check` sees no opcode value as a constant (no instruction
// of the function holds one: only the jump table's index does).
//
// Register note: the four opcodes that call through the context object's vtable (5, 6, 7, 8) leave a2 at the entry
// value word(a3+0xC) and t0 at self, as the asm does; everything else they see is the callee's leftovers in the
// original and this draft's own context, as in every batch file (the harness compares v0, the saved registers and RAM,
// never the caller-saved temporaries).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_321 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose only arguments are floats in $f12-$f15 (the GE command emitters).
void call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, {}, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
}
// A call that takes one value in $f12 (0x08AF826C, the spacing's size class).
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, float value) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// The stream's 16-bit and 32-bit values are built byte by byte big-endian (`lbu` + shifts + adds), and their float
// form goes through `mtc1`.
u32 big_endian16(Runtime &rt, u32 address) {
    return (static_cast<u32>(rt.memory().load8(address)) << 8) | static_cast<u32>(rt.memory().load8(address + 1u));
}
u32 big_endian32(Runtime &rt, u32 address) {
    return (static_cast<u32>(rt.memory().load8(address)) << 24) |
           (static_cast<u32>(rt.memory().load8(address + 1u)) << 16) |
           (static_cast<u32>(rt.memory().load8(address + 2u)) << 8) |
           static_cast<u32>(rt.memory().load8(address + 3u));
}
float stream_float(Runtime &rt, u32 address) { return std::bit_cast<float>(big_endian32(rt, address)); }
s32 signed_half(u32 value) { return static_cast<std::int16_t>(value); }

} // namespace
} // namespace new_batch_main_321
} // namespace gt::game

#define NEWMAIN321(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_321::name, gt::ReturnKind::kind)
