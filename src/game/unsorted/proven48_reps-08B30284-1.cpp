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
namespace new_batch_main_225_p48 {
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

// 0x088DF790 (a0 = object): resets the object's state — clears the byte and word flags, calls 088D5DF8(self+4) and stores its
// result at +0x59C, fills the 4-entry table at +0x77C (+0x20 each) and +0x780 (+0 each) with -1, calls 088DC1B8(self, 3), then
// per entry of 088D9F80(self): 088E8184 and 088E8CC0 on *(self+0xC0)+0x2F8*i, clears +0x2D0/+0x2D4 and stamps the index. Finally
// 088F89AC(*(self+0x14C)) when set, 088D9BBC(self, 0, 0), and a memset of *(self+0x644) with 0x340 zeros as a tail call.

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
void func_08B30284(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 config = ctx.gpr[5];
    const u32 lock = self + 0x8FCu;
    GuestFrame frame(ctx, 0x50u);
    SavedRegs saved(ctx);
    ctx.gpr[22] = lock;
    ctx.gpr[19] = config;
    ctx.gpr[18] = self;

    call_set(rt, ctx, 0x08B344E0u, {lock});
    bool done = false;
    if (signed_of(word(rt, self + 0xCu)) >= 0) {
        call_set(rt, ctx, 0x08B301C4u, {self});
        if (signed_of(word(rt, self + 0xCu)) >= 0) done = true;
    }
    if (!done && rt.memory().load8(self + 0x4u) == 0u) {
        const u32 grown = word(rt, config + 0x24u) + word(rt, config + 0x10u);
        if (call_set(rt, ctx, 0x08B30000u, {self, grown}) == 0u) done = true;
    }
    u32 result = 0u;
    if (!done) {
        call_set(rt, ctx, 0x08B2F44Cu, {self});
        const u32 kind = word(rt, config);
        u32 argument = 0u;
        u32 table = 0u;
        if (kind == 1u) {
            argument = 1u;
            put8(rt, self + 0x5u, 1u);
            table = 0x08B315F4u;
        } else if (kind == 2u) {
            put8(rt, self + 0x5u, 1u);
            argument = 3u;
            table = 0x08B30DA0u;
        } else if (kind == 0u) {
            put8(rt, self + 0x5u, 0u);
            argument = 2u;
            table = 0x08B30F78u;
        } else {
            done = true;
        }
        if (!done) {
            put(rt, frame.at(0x0u), table);  // 08C7AEA8's ninth argument, on the stack
            const u32 handle = call_set(rt, ctx, 0x08C7AEA8u,
                                        {argument, word(rt, config + 0x4u), rt.memory().load16(config + 0xCu),
                                         word(rt, config + 0x10u), word(rt, config + 0x14u), word(rt, config + 0x18u),
                                         word(rt, config + 0x1Cu), word(rt, config + 0x20u)});
            if (signed_of(handle) < 0) {
                done = true;
            } else {
                s32 first = signed_of(word(rt, config + 0x2Cu));
                s32 second = signed_of(word(rt, config + 0x34u));
                if (first < 0xC00) first = static_cast<s32>(static_cast<u32>(first) + 0xC00u);
                if (second == 0) second = 0xC00;
                const u32 below = first < 0xC00 ? 1u : 0u;  // the slti left in a0
                put(rt, self + 0xCu, handle);
                const GuestResult base = call_keep(rt, ctx, 0x08B2E05Cu, {below});
                const u32 units = word(rt, config + 0x44u);
                const u32 offset = ((units << 7) - (units << 2) + units) << 3;  // units * 1000
                const u32 low = base.v0 + offset;
                const u32 carry = low < base.v0 ? 1u : 0u;
                const u32 high = base.v1 + static_cast<u32>(static_cast<s32>(offset) >> 31) + carry;
                put(rt, self + 0x12B0u, low);
                put(rt, self + 0x12B4u, high);
                const u32 previous = call_set(rt, ctx, 0x08B2E0B0u,
                                                    {offset, static_cast<u32>(static_cast<s32>(offset) >> 31), low, high, carry});
                const u32 allocated = call_set(rt, ctx, 0x08B35214u, {});
                call_set(rt, ctx, 0x08B344E0u, {allocated});
                const u32 slot = self + 0x10000u - 0x69B4u;  // &object->0x964C
                put(rt, frame.at(0x10u), 0u);
                call_set(rt, ctx, 0x08C7A950u, {word(rt, slot), frame.at(0x10u)});
                call_set(rt, ctx, 0x08B2F1B4u, {self + 0x964Cu});
                const u32 written = call_set(rt, ctx, 0x08C7AE98u,
                                             {word(rt, self + 0xCu), word(rt, config + 0x28u), static_cast<u32>(first),
                                              word(rt, config + 0x30u), static_cast<u32>(second), word(rt, config + 0x38u),
                                              word(rt, config + 0x3Cu)});
                if (signed_of(written) < 0) {
                    put(rt, slot, call_set(rt, ctx, 0x08B2F17Cu, {0x4C00u, 0u}));
                } else {
                    call_set(rt, ctx, 0x08B35220u, {word(rt, frame.at(0x10u)), 0x4C00u});
                }
                call_set(rt, ctx, 0x08B3457Cu, {allocated});
                call_set(rt, ctx, 0x08B2E0A4u, {previous});
                if (signed_of(written) >= 0) {
                    if (word(rt, config) == 1u) {
                        put(rt, self + 0x12A8u, 0u);
                        put(rt, self + 0x928u, word(rt, self + 0xA0u));
                        put(rt, self + 0x92Cu, word(rt, self + 0xA4u));
                        put(rt, self + 0x930u, 0u);
                    } else {
                        put(rt, self + 0x12A8u, 0xFFFFFFFFu);
                    }
                    if (call_set(rt, ctx, 0x08B2F550u, {self, word(rt, config + 0x8u)}) != 0u) {
                        put8(rt, self + 0x7u, rt.memory().load8(config + 0x40u));
                        put(rt, self + 0x10u, word(rt, config + 0x4u));
                        result = 1u;
                        if (word(rt, config) == 1u) call_set(rt, ctx, 0x08B2F690u, {self});
                    } else {
                        call_set(rt, ctx, 0x08B30110u, {self});
                    }
                } else {
                    call_set(rt, ctx, 0x08B30110u, {self});
                }
            }
        }
    }
    call_set(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[2] = result;
}
} // namespace
} // namespace new_batch_main_225_p48
} // namespace gt::game

#define MAIN225(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_225_p48::name, gt::ReturnKind::kind)
MAIN225(0x08B30284u, func_08B30284, Word);
