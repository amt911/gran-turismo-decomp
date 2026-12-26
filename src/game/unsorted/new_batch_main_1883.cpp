// Main-session batch 1619 (drafted, unverified). Structured C from tools.disasm; each body follows its asm order:
// delay slots run before the call they sit in, v0 is the last callee's result unless the asm sets it, and the
// s-registers are never written (the locals carry the values the asm keeps there).
// Skipped as unsure: 0x08B17104 and 0x08B7B34C (they load a saved register record, longjmp-like), 0x08ADFFF4 (alloca),
// 0x089C5000 (lui/lw address arithmetic), 0x08B245FC (64-bit madd), 0x08B6250C (record loop), 0x08AF4580 (vcalls with floats).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1883 {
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
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x08860484 (a0 = this, a1, a2): the engine at *this gets its busy byte (+0x3FDB) set around 0x088D7DFC.

// 0x08869900 (a0 = this): the calls that set up the sub-objects, then the vtable word at +0x1A0 and the zeroed block at +0x1A4.
// v0 = 1 on exit (the byte store comes after the last call).

// 0x089F14D0 (a0 = object, a1..a3): a 0x2C-byte record from 0x08A5BC20, filled by 0x089F12C4, then 0x089FDAB0 with the
// record in the stack word.

// 0x08A75C80 (a0 = dst, a1 = src range {begin, end}): the dst block is zeroed, a block of (end - begin) & ~3 bytes is allocated,
// 0x08C250A0 copies into it, and dst holds the begin / end / result pointers.

// 0x08A989B4 (a0 = this): the vtable, then 0x089B856B0 on the first sub-object range; a non-empty range is freed (0x08A5BC54 with
// its size rounded down to 4) and 0x08A780B0 runs on this.

// 0x08B28ACC (a0 = this, a1..a3, t0): 0x08B27250 on this, the vtable at +0, +0xA4 zeroed, then a tail call to 0x08B28AA4.

// 0x08B28B44: the same body as 0x08B28ACC.

// 0x08BB1B9C (a0 = buffer {.., end at +4}, a1 = from, a2 = to): 0x08B79BAC moves the tail, 0x08BB1B8C copies the span
// [a1, a2) into the tail, and the end pointer moves back by the rounded span. v0 = a1.

// 0x08BB1C2C: the same shape as 0x08BB1B9C, the copy goes through 0x08BB1C1C. v0 = a1.

// 0x08C7A730 (a0 = this): the vtables at +0, +8 and +0xB0, two sub-calls (0x08C786B4 on this+0xC, 0x08C553B0 on this with
// 0x08CDC424), then a tail call to 0x08B6543C on this+0xB0.

}  // namespace
}  // namespace new_batch_main_1883
}  // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1883::name, gt::ReturnKind::kind)

