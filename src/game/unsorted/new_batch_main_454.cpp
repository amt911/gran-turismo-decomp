// New batch 454 (main session, draft only — the differential gate runs after this): four functions written by hand
// from `tools/disasm`, structured C (named typed locals, `G[n]` only at the call boundary, a call's delay slot read
// as "before the call", every argument register the callee reads, signed vs unsigned as the instruction shows).
// Comments carry the asm evidence; none of the names has evidence, so they stay `func_XXXXXXXX`.
//
// Not drafted here (stated, not guessed):
//   0x08C71544, 0x08C717C8, 0x08C71A7C — the abort/cleanup half of the C++ exception machinery. The 416-byte
//     disassembly view ends at `jal func_08B5A9FC` (a throw helper; it never returns in the real game), and the
//     recompiled reference continues past the returned call into the cross-jumped landing pads at
//     0x08C716E4..0x08C717C4 shared by the three entries. Writing those cross-jumped paths without the gate would
//     be a guess (the same conclusion as main-session batch 446).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_454 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose v0 / v1 / f0 / a1 the code after it can read, as after the original's `jal` / `jalr`.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    return call_result(rt, ctx, target, arguments, floats).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v1 holds the vtable and v0 the slot while the callee starts.
u32 call_method(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call(rt, ctx, ctx.gpr[2], arguments);
}
// s0-s7 and fp are callee-saved: the body sets them where the asm sets them (a callee can read them) and the
// caller's values come back on every exit.
class Saved {
public:
    explicit Saved(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~Saved() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 fp_;
    u32 saved_[8];
};

// ---- 0x08A9C340: one-time initialisation of the object at a0 ----------------------------------------------
// The byte at +0x7C says "already done" and is returned as v0 on that early exit (the `lbu v0, 0x7C(a0)` the
// epilogue leaves in v0); otherwise it is set and 0x08A920E0(0) answers the global list whose nodes, through their
// +0x10 next word, get their +4 virtuals and then their +8 virtuals called (with a0 = 0, what the list call left).
// 0x08AA0AA4(sp+8) builds a value; the member at +0x34 (a1 = the local) is replaced when it is not already that
// address, released (0x08A5B9EC), then 0x08A5BC20(0x38, 4) builds the object 0x08A7E914 stamps with 0x08CF6F0C and
// +0x38 takes (0x08A76AB4(&local, object) before 0x08A5BAD8), released too. With +0x38 (or +0x34) still null
// 0x08A5BB7C reports 0x08CB2570; then 0x08A7BE18(+0x38, +0x34) and 0x08A7BFD0(+0x34, +0x3C / +0x40, the two
// 0x08CF6Fxx tables) run. v0 ends as the last of those calls' answers.

// ---- 0x088A7F1C: one sample of a transform -----------------------------------------------------------------
// The local matrix at a0+0x104 is only reused when its +8 and +4 words differ or the float at the word it points to
// (its vtable, +0xC) is below f12; otherwise v0 = that word, v1 = its vtable and f0 = that float are returned.
// The two "matrix halves" (a2 and a1, each a +0x50 vector and a +0x38 vector) are crossed (0x08BAE2B0) and added to
// their +0x38 half (0x08BAE2FC); a1's +0x38-minus-a2's +0x38 vector (0x08BAE330) is the relative position. The
// quaternion at 0x08BAC230(a1) is negated in its xyz (w kept) and rotates a3, t1 and the relative position
// (0x08BAE278 + 0x08BAC284). Three 4-vectors -- (rotated a3, f12), (rotated position, f13), (rotated t1, f14) --
// go to 0x0896108C(a0+0x104, &records), whose answer is v0 / f0.

// ---- 0x088D2098: copy 0x1F5 bytes (dst = a0, src = a1) byte for byte ----------------------------------------
// The original moves the 1-byte + two 4-byte header words with sb/lwl/lwr, then 0x10-byte chunks (loads before the
// stores) for 0xC0 / 0x40 / 0xC0 bytes, then the 12 + 4 + 12 + 16-byte tail. The 0x40 bytes at a0+0x10C are not
// copied. v0 ends as `t3 + 0xEC` = src + 0x1F5 (the disassembly's last `addiu v0, $t3, 0xEC`).
void copy_bytes(Runtime &rt, u32 destination, u32 source, u32 bytes) {
    std::uint8_t buffer[16];
    for (u32 done = 0u; done < bytes;) {
        const u32 chunk = bytes - done < 16u ? bytes - done : 16u;
        for (u32 i = 0u; i < chunk; ++i) buffer[i] = rt.memory().load8(source + done + i);
        for (u32 i = 0u; i < chunk; ++i) rt.memory().store8(destination + done + i, buffer[i]);
        done += chunk;
    }
}

// ---- 0x088CA2BC: sample a direction and a pair from the object at a0 ---------------------------------------
// a0 = object, a1 = mode, a2/a3 = the first 64-bit pair, t0 = a three-float output vector, t1 = a direction
// output, f12/f13 = two floats. The record at sp (0x089545BC) carries the output; the record at sp+0x38 (fp) is
// the query: +0 is 3, +4 is 2 when the mode is 4 else 0, +0xC is 0, +0x10 is f13 and +0x14 is 0. The object at
// +0xC answers a flag through its slot 0x18 (a0 = object, a1 = mode); a zero flag leaves 6 in the query's +8,
// else its slot 0x24(object, mode) fills it. Slot 0x1C(object) answers the object whose slot 0x8(object, fp)
// fills the query; its +0x18/+0x1C words and the floats +0x28 (f21), +0x2C (negated, f20) and +0x30 (f23) are
// lifted out, t0/+0 and t0/+8 get f21 and -f20, and the record gets +0 = f21, +4 = f12, +8 = -f20, +0xC = 1.
// The record's +0x30/+0x34 pair is then tried up to three times: (a2, a3), then the query's +0x20/+0x24 words,
// then the words saved at sp+0x90/+0x94; after each try the object at +0x14's slot 0x18(record) may clear the
// record's +0x2C byte. Cleared: t0/+4 = record+0xC and, when t1 is given, the record's +0x18/+0x1C/+0x20 are
// normalised into t1 (0x08B4A744 length, 0x08B4A6A0 scale). Not cleared after the third try: t0/+4 = f23 and t1
// gets (0, 1, 0) with f0 = 1. v0/v1 end as the record's +0x30/+0x34 pair, or as a2/a3 on that last path.

} // namespace
} // namespace new_batch_main_454
} // namespace gt::game

#define NEW454(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_454::name, gt::ReturnKind::kind)
