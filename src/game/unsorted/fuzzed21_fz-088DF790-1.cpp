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
// 0x08B30284 (a0 = object, a1 = a 0x48-byte configuration block): under the object's +0x8FC lock, brings the object's stream
// up to date and loads one 0x44-described resource. The two byte counters at +0x4 / +0xC gate an early return; the type at
// config+0 selects one of three per-type tables (1 -> 0x08B315F4, 2 -> 0x08B30DA0, 0 -> 0x08B30F78), 08C7AEA8 opens it with
// the config's words, the 0x64 field sizes a 1000-byte-per-unit buffer past a 64-bit base from 08B2E05C, and 08C7AE98 writes
// config's +0x28 / +0x30 / +0x38 / +0x3C block. Returns 1 when 08B2F550 accepted config+0x8, else 0. The a0 that the two Sony
// import thunks (+0x08B2E05C, +0x08B2E0B0) see is whatever 08C7AEA8 leaves behind, as in the original.
// 0x088DF790 (a0 = object): resets the object's state — clears the byte and word flags, calls 088D5DF8(self+4) and stores its
// result at +0x59C, fills the 4-entry table at +0x77C (+0x20 each) and +0x780 (+0 each) with -1, calls 088DC1B8(self, 3), then
// per entry of 088D9F80(self): 088E8184 and 088E8CC0 on *(self+0xC0)+0x2F8*i, clears +0x2D0/+0x2D4 and stamps the index. Finally
// 088F89AC(*(self+0x14C)) when set, 088D9BBC(self, 0, 0), and a memset of *(self+0x644) with 0x340 zeros as a tail call.
void func_088DF790(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 sub = self + 4u;
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = sub;
    ctx.gpr[17] = self;

    put8(rt, self + 0x5BDu, 0u);
    put(rt, self + 0xC4u, 0u);
    put8(rt, self + 0x5BEu, 0u);
    put8(rt, self + 0x5BFu, 0u);
    put(rt, self + 0x5C4u, 0u);  // the call's delay slot: stored before 088D5DF8 runs
    const u32 created = call(rt, ctx, 0x088D5DF8u, {sub});
    put(rt, self + 0x59Cu, created);
    put(rt, self + 0xA8u, 0u);
    put(rt, self + 0xACu, 0u);
    put(rt, self + 0xA4u, 0u);
    put(rt, self + 0xA0u, 0x1Eu);
    put8(rt, self + 0x27u, 1u);
    put(rt, self + 0x5A0u, 0u);
    put8(rt, self + 0x5C0u, 0u);
    put(rt, self + 0x5A4u, 0u);
    put(rt, self + 0x5A8u, 0u);
    put(rt, self + 0x5ACu, 0u);
    put8(rt, self + 0x1Cu, 0u);
    put8(rt, self + 0x1Du, 0u);
    put8(rt, self + 0x22u, 0u);
    put8(rt, self + 0x23u, 0u);
    put(rt, self + 0x98u, 0u);
    put8(rt, self + 0x5C1u, 0u);
    put8(rt, self + 0x5BAu, 0u);
    put(rt, self + 0x144u, 0u);
    put8(rt, self + 0x1Fu, 0u);
    put8(rt, self + 0x5B9u, 0u);
    put8(rt, self + 0x5B6u, 0u);
    put8(rt, self + 0x5BBu, 0u);
    put(rt, self + 0x5B0u, 0u);
    put8(rt, self + 0x24u, 1u);
    put8(rt, self + 0x25u, 1u);
    put8(rt, self + 0x28u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        put(rt, word(rt, self + 0x77Cu) + index * 0x38u + 0x20u, 0xFFFFFFFFu);
        put(rt, word(rt, self + 0x780u) + index * 8u, 0xFFFFFFFFu);
    }
    call_set(rt, ctx, 0x088DC1B8u, {self, 3u});

    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    put8(rt, self + 0x44u, 0u);
    put8(rt, self + 0x45u, 0u);
    put8(rt, self + 0x50u, 0u);
    call(rt, ctx, 0x088D1F30u, {word(rt, self + 0x618u)});

    u32 table = word(rt, self + 0x130u);
    put(rt, table + 0x2Cu, 0u);
    put(rt, table + 0x28u, 0u);
    table = word(rt, self + 0x130u);
    put(rt, table + 0x3Cu, 0u);
    put(rt, table + 0x38u, 0u);
    table = word(rt, self + 0x130u);
    put(rt, table + 0x44u, 0u);
    put(rt, table + 0x40u, 0u);
    put16(rt, word(rt, self + 0x130u) + 0x8u, 1u);
    put16(rt, word(rt, self + 0x130u) + 0xAu, 5u);
    table = word(rt, self + 0x130u);
    put(rt, table + 0x48u, 0u);
    put(rt, table + 0x4Cu, 0u);
    put(rt, word(rt, self + 0x130u) + 0x14u, 0u);
    put8(rt, word(rt, self + 0x130u) + 0xFu, 0u);
    put8(rt, word(rt, self + 0x130u) + 0x18u, 0u);
    put8(rt, word(rt, self + 0x130u) + 0x19u, 0u);

    const u32 holder = word(rt, self + 0x130u);  // loaded in the call's delay slot: before 088D5E80 runs
    const GuestResult made = call_keep(rt, ctx, 0x088D5E80u, {sub});
    put(rt, holder + 0x20u, made.v0);
    put(rt, holder + 0x24u, made.v1);
    put8(rt, self + 0x624u, 0u);
    call_set(rt, ctx, 0x088DE24Cu, {self, 1u, 0u});

    u32 index = 0u;
    u32 slot = self + 8u;  // s3: the first count test's bnez delay slot already advanced it by 8
    u32 offset = 0u;
    for (;;) {
        const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
        if (!(signed_of(index) < count)) break;
        const u32 entry = word(rt, self + 0xC0u) + offset;
        call(rt, ctx, 0x088E8184u, {entry});
        put(rt, entry + 0x2D0u, 0u);
        put(rt, entry + 0x2D4u, 0u);
        put8(rt, entry + 0x2B4u, 1u);
        call(rt, ctx, 0x088E8CC0u, {entry});
        put(rt, slot + 0x50u, 0u);
        put(rt, slot + 0x54u, 0u);
        put8(rt, word(rt, self + 0x130u) + index + 0x50u, 0xFFFFFFFFu);
        put8(rt, word(rt, self + 0x130u) + index + 0x54u, index);
        put8(rt, word(rt, self + 0x130u) + index + 0x58u, 0u);
        put(rt, word(rt, self + 0x12Cu) + index * 4u, 0xFFFFFFFFu);
        offset += 0x2F8u;
        index += 1u;
        slot += 8u;
    }

    if (word(rt, self + 0x14Cu) != 0u) call(rt, ctx, 0x088F89ACu, {word(rt, self + 0x14Cu)});
    call_set(rt, ctx, 0x088D9BBCu, {self, 0u, 0u});
    const u32 buffer = word(rt, self + 0x644u);
    put(rt, self + 0x638u, 0u);
    tail_call(ctx, 0x08B36018u, {buffer, 0u, 0x340u});
}

} // namespace
} // namespace new_batch_main_225_f21
} // namespace gt::game

#define MAIN225(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_225_f21::name, gt::ReturnKind::kind)
MAIN225(0x088DF790u, func_088DF790, Word);
