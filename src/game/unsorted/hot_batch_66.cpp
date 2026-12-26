// Hot batch 66: more small functions that the five pad routes reach (call probe over every function of up to 70 instructions
// not yet decompiled, run on the five routes with --decomp off, as in batches 57-65). As in batches 60-65, each function's comment
// lists the branches the compared cases of the fast gate do not take (found with `tools.decomp_gate coverage`); those were
// compared against the asm by hand, reading the branch TARGET (a value set in a delay slot is the result only if the target does not
// overwrite it). Their classes aren't known yet, so they keep their addresses as names. Written from the asm; the generated code was
// only a reading aid (it gives the relocated constants).
//
// Families (same instruction shape, immediates, static addresses and call targets differ per member, each decoded from its own words):
//  - "pair call A" (18 instructions): copies the 8 bytes at a static address and the 8 bytes a2 points to onto the stack and calls
//    a worker with pointers to both copies (and the loaded words in t0-t2);
//  - "pair call B" (23 instructions): the same with a third pair (a3's) and one more pointer argument;
//  - "init handle" (16 instructions): clears an object's first 9 bytes and calls an initialiser with a1 = a2 + *(a1 + 12);
//  - "call with a constant" (11 instructions): calls a shared worker with a2 = a constant and returns this;
//  - the "debug-draw gate" thunks (08B83DE8 ...): call a worker with a fixed block only when a flag is set;
//  - the "checked holder" tail calls (08AA9100 ...), record copy loops, a tree descent.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace hot_batch_66 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kAssertNull = 0x08A5BB7Cu; // (message): reports a null holder (called with the holder's message, then the code goes on)
constexpr std::uint32_t kHolderMessage = 0x08CB30B0u;

std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }

// Pair call A: copies the pair at `pairs` (static) to frame+0 and the pair a2 points to to frame+8, then calls `callee`
// (a0, a1, &frame[0], &frame[8], t0 = a2[0], t1 = a2[1], t2 = pairs[1], t3 as it was); v0 = its result.
void pair_call_a(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t pairs, std::uint32_t callee) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t source = ctx.gpr[6];
    const std::uint32_t arg_hi = word(rt, source + 4u), arg_lo = word(rt, source);
    const std::uint32_t static_hi = word(rt, pairs + 4u), static_lo = word(rt, pairs);
    put(rt, frame.at(12u), arg_hi);
    put(rt, frame.at(8u), arg_lo);
    put(rt, frame.at(0u), static_lo);
    put(rt, frame.at(4u), static_hi);
    ctx.gpr[2] = call_guest(rt, ctx, callee, {ctx.gpr[4], ctx.gpr[5], frame.at(0u), frame.at(8u), arg_lo, arg_hi, static_hi, ctx.gpr[11]});
}

// Pair call B: frame+0 = the static pair, frame+8 = a3's pair, frame+16 = a2's pair; calls `callee`
// (a0, a1, &frame[0], &frame[16], t0 = &frame[8], t1 = a2[0], t2 = a2[1], t3 = pairs[0]); v0 = its result.
void pair_call_b(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t pairs, std::uint32_t callee) {
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t second = ctx.gpr[6], third = ctx.gpr[7];
    const std::uint32_t third_lo = word(rt, third);
    const std::uint32_t second_hi = word(rt, second + 4u);
    const std::uint32_t second_lo = word(rt, second);
    const std::uint32_t static_hi = word(rt, pairs + 4u);
    const std::uint32_t static_lo = word(rt, pairs);
    const std::uint32_t third_hi = word(rt, third + 4u);
    put(rt, frame.at(0x14u), second_hi);
    put(rt, frame.at(0x10u), second_lo);
    put(rt, frame.at(0x0Cu), third_hi);
    put(rt, frame.at(8u), third_lo);
    put(rt, frame.at(0u), static_lo);
    put(rt, frame.at(4u), static_hi);
    ctx.gpr[2] = call_guest(rt, ctx, callee, {ctx.gpr[4], ctx.gpr[5], frame.at(0u), frame.at(0x10u), frame.at(8u), second_lo, second_hi, static_lo});
}

// Init handle: this[0] = this[1] = 0, byte this[8] = 0 (that one before the call), then initialiser(this, a2 + a1[3], 0);
// a3 and t0-t3 reach the initialiser as they came. v0 = this.
void init_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t initialiser) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t offset = word(rt, ctx.gpr[5] + 12u);
    put(rt, self, 0u);
    const std::uint32_t where = ctx.gpr[6] + offset;
    put(rt, self + 4u, 0u);
    rt.memory().store8(self + 8u, 0u);
    (void)call_guest(rt, ctx, initialiser, {self, where, 0u});
    ctx.gpr[2] = self;
}

// worker(this, a1, constant); v0 = this.
void call_with_constant(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t constant) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t self = ctx.gpr[4];
    (void)call_guest(rt, ctx, 0x088BA424u, {self, ctx.gpr[5], constant});
    ctx.gpr[2] = self;
}

// The holder this[1] must be set: a null one calls func_08A5BB7C(message) and the code goes on regardless.
std::uint32_t checked_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder) {
    if (holder == 0u) {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, kAssertNull, {kHolderMessage});
    }
    return holder;
}

// Calls `callee(kBlock, a0 [, a1, a2, a3])` only when the flag word 0x08D740F8 is set; v0 = 0x80420100 when it is not.
constexpr std::uint32_t kFlag = 0x08D740F8u;
constexpr std::uint32_t kBlock = 0x08D74100u;
void flagged_call_1(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee) {
    const std::uint32_t flag = word(rt, kFlag);
    ctx.gpr[2] = 0x80420100u;
    if (flag == 0u) return;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, callee, {kBlock, ctx.gpr[4], flag});
}

} // namespace

// --- hand-written ---

// func_08BE6D44(dest, count, source): count times: unless dest is null, copies the 40-byte record at source to dest (source stays; the loads
// of +0x20/+0x24 come after the first seven stores, and dest may overlap source) and stamps dest[0] = 0x08CCE6E0 (the record's class
// pointer); dest += 40. v0 = 0x08CD0000, or the word source[1] of the last copied record; v1 = source[2] likewise.
void func_08BE6D44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kRecordClass = 0x08CCE6E0u;
    std::uint32_t dest = ctx.gpr[4];
    const std::uint32_t count = ctx.gpr[5], source = ctx.gpr[6];
    ctx.gpr[2] = 0x08CD0000u;
    if (count == 0u) return;
    std::uint32_t done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            const std::uint32_t w3 = word(rt, source + 0x0Cu), w4 = word(rt, source + 0x10u);
            const std::uint32_t w1 = word(rt, source + 4u), w2 = word(rt, source + 8u);
            const std::uint32_t w5 = word(rt, source + 0x14u), w6 = word(rt, source + 0x18u), w7 = word(rt, source + 0x1Cu);
            put(rt, dest + 4u, w1);
            put(rt, dest + 8u, w2);
            put(rt, dest + 0x0Cu, w3);
            put(rt, dest + 0x10u, w4);
            put(rt, dest + 0x14u, w5);
            put(rt, dest + 0x18u, w6);
            put(rt, dest + 0x1Cu, w7);
            const std::uint32_t w8 = word(rt, source + 0x20u), w9 = word(rt, source + 0x24u);
            put(rt, dest, kRecordClass);
            put(rt, dest + 0x20u, w8);
            put(rt, dest + 0x24u, w9);
            ctx.gpr[2] = w1;
            ctx.gpr[3] = w2;
        }
        dest += 0x28u;
    } while (count != done);
}

// func_08C4B3C0(first, last, dest) -> dest after: copies each 0x70-byte record of [first, last) to dest (in 16-byte chunks: four loads,
// then four stores), a null dest only advancing.
void func_08C4B3C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t source = ctx.gpr[4], dest = ctx.gpr[6];
    const std::uint32_t last = ctx.gpr[5];
    if (source != last) {
        do {
            if (dest != 0u) {
                for (std::uint32_t chunk = 0u; chunk < 0x70u; chunk += 16u) {
                    const std::uint32_t w0 = word(rt, source + chunk), w1 = word(rt, source + chunk + 4u);
                    const std::uint32_t w2 = word(rt, source + chunk + 8u), w3 = word(rt, source + chunk + 12u);
                    put(rt, dest + chunk, w0);
                    put(rt, dest + chunk + 4u, w1);
                    put(rt, dest + chunk + 8u, w2);
                    put(rt, dest + chunk + 12u, w3);
                    ctx.gpr[3] = w1;
                }
            }
            source += 0x70u;
            dest += 0x70u;
        } while (source != last);
    }
    ctx.gpr[2] = dest;
}

} // namespace hot_batch_66
} // namespace gt::game

#define HOT66(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_66::name, gt::ReturnKind::kind)
// Written but not registered: the worker is an import stub (sceSasCore) the harness cannot run inside a case (14 not comparable per route, compared 0).
// Written but not registered: they write memory and no compared case changed any (compared 63 / 18, 0 cases that changed memory).
// HOT66(0x08BE6D44u, func_08BE6D44, Word);
// HOT66(0x08C4B3C0u, func_08C4B3C0, Word);
