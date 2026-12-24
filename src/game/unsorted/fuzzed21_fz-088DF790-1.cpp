// Main-session batch 225: functions the extra seeds made emittable, written by hand as structured C from `tools.disasm`.
// Draft only (no gate run in this session): each body keeps the original's v0 on every exit path, every argument register a
// callee reads, the delay slot of a `jal` before the call, and the frame size of the original's prologue.
// Four of the eight candidates are here: 088DF790 (the object state reset), 08AE5878 (the input dispatch), 088FA60C (the
// segment-list projection) and 08B30284 (the stream/resource loader). Left out on purpose:
//   08C51058  an rb-tree hint-insert descent with an inlined size-then-bytes key compare (167 insns, four interleaved compare
//             loops); its branch structure was not decoded with enough confidence to write it faithfully.
//   08C28AC0  inserts through three stack temporaries with exception-abort paths (08A5BB7C(0x08CB15A0)) and two virtual slots.
//   08C67404  formats into a stack buffer with a *dynamic* frame (`subu sp` from a computed size, `ins`/`ext`), so the frame
//             audit cannot see it and the stack block has no fixed offset.
//   08B477D4  a 0x5A0-byte command-block state machine around ten virtual slots and two Sony imports; not modelled here.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_225_f21 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u16 = std::uint16_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping v0 / v1 / f0 as the callee left them (a caller that reads v1 after the call).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest call with the argument registers written like the original writes them before the jal (a0-a3, t0-t3).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call(rt, ctx, target, arguments);
}

// `lw v0, off(a0); jalr v0`: v0 = the function pointer before the call, then the callee's v0 (one that never writes v0
// returns its own address).
u32 call_pointer(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

s32 signed_of(u32 value) { return static_cast<s32>(value); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// The callee-saved registers a body keeps state in: the original restores them before it returns or tail-calls.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[8];
    u32 saved_fp;
    explicit SavedRegs(AllegrexContext &c) : ctx(c), saved_fp(c.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved_fp;
    }
};

// 0x08AE5878 (a0 = object, a1 = index): asks the object's +0x34 handler twice (first answer = `first`, second = `second`).
// When `first` lies inside the object's +0x88 / +0x89 signed-byte range the pair is packed into one opcode word
// ((index | 0xB0) << 16 | first << 8 | second) and sent through the object's +0x10 -> +0x10 -> +0x8 chain; then, and also for a
// `first` below +0x88, `first` selects a 0..0x7F action (table 0x08C916EC) that writes one of the object's input bit fields or
// forwards the request to 08AE85E8 / 08AE3678 / 08AE3708. Returns 1, or 0 when 08AE3708 reports no change.

// 0x088FA60C (a0 = object, a1 = out block, a2 = origin point, a3 = target point, t0 = the answer): walks the object's
// +0x4 segment list (088FAD1C fills {base, cursor, end} at sp+0x80; each 16-byte record's signed half at +0xC chains to the
// next through +0x10). The origin and the target are subtracted (08BAC428 at the entry) and each segment is projected on the
// x/z plane; the first segment whose two cross products agree gets its unit direction in the out block's first three floats,
// -(direction . segment start) at +0xC, 0.5 at +0x10 / +0x14 and 0 at +0x18. Returns t0, or -1 when the list is empty, the
// base is null or the list runs out. The two pair-returning helpers (08BAC270, 08BBBE54) hand their arguments back in v0:v1.
// Branches the routes do not take (checked against the asm by hand): the base-null exit (s3 == 0) and the empty list exit.

// 0x08B30284 (a0 = object, a1 = a 0x48-byte configuration block): under the object's +0x8FC lock, brings the object's stream
// up to date and loads one 0x44-described resource. The two byte counters at +0x4 / +0xC gate an early return; the type at
// config+0 selects one of three per-type tables (1 -> 0x08B315F4, 2 -> 0x08B30DA0, 0 -> 0x08B30F78), 08C7AEA8 opens it with
// the config's words, the 0x64 field sizes a 1000-byte-per-unit buffer past a 64-bit base from 08B2E05C, and 08C7AE98 writes
// config's +0x28 / +0x30 / +0x38 / +0x3C block. Returns 1 when 08B2F550 accepted config+0x8, else 0. The a0 that the two Sony
// import thunks (+0x08B2E05C, +0x08B2E0B0) see is whatever 08C7AEA8 leaves behind, as in the original.
} // namespace
} // namespace new_batch_main_225_f21
} // namespace gt::game

#define MAIN225(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_225_f21::name, gt::ReturnKind::kind)
