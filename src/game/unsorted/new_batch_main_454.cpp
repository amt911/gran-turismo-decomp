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
void func_08A9C340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    Saved saved(ctx);
    ctx.gpr[18] = self;  // s2
    const u32 done = rt.memory().load8(self + 0x7Cu);
    ctx.gpr[2] = done;   // the epilogue returns it (`lbu v0, 0x7C(a0)` sits before the test)
    if (done != 0u) return;
    rt.memory().store8(self + 0x7Cu, 1u);
    const u32 list = call(rt, ctx, 0x08A920E0u, {0u});
    ctx.gpr[17] = list;  // s1
    if (list != 0u) {
        u32 node = list;
        for (;;) {
            ctx.gpr[16] = node;  // s0
            call_indirect(rt, ctx, word(rt, node + 4u), {0u});
            node = word(rt, node + 0x10u);
            if (node == 0u) break;
        }
        node = list;
        for (;;) {
            ctx.gpr[16] = node;
            call_indirect(rt, ctx, word(rt, node + 8u), {0u});
            node = word(rt, node + 0x10u);
            if (node == 0u) break;
        }
    }
    const u32 value_slot = frame.at(8u);   // s0 = sp + 8
    const u32 object_slot = frame.at(4u);  // s1 = sp + 4
    ctx.gpr[16] = value_slot;
    ctx.gpr[17] = self + 0x34u;
    call(rt, ctx, 0x08AA0AA4u, {value_slot});
    if (self + 0x34u != value_slot) call(rt, ctx, 0x08A5BAD8u, {self + 0x34u, word(rt, value_slot)});
    call(rt, ctx, 0x08A5B9ECu, {value_slot});

    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    ctx.gpr[17] = object_slot;
    ctx.gpr[16] = object;
    ctx.gpr[19] = self + 0x38u;  // s3
    call(rt, ctx, 0x08A7E914u, {object, 0x08CF6F0Cu});
    put(rt, frame.at(0u), object);  // the `sw s0, 0x0(sp)` of the 0x08A76AB4 call's delay slot
    call(rt, ctx, 0x08A76AB4u, {object_slot, frame.at(0u)});
    if (self + 0x38u != object_slot) call(rt, ctx, 0x08A5BAD8u, {self + 0x38u, word(rt, object_slot)});
    call(rt, ctx, 0x08A5B9ECu, {object_slot});

    const u32 first = word(rt, self + 0x38u);
    u32 second = word(rt, self + 0x34u);  // the `lw a1, 0x34(s2)` of the bnel's delay slot
    if (first == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
        second = word(rt, self + 0x34u);
    }
    call(rt, ctx, 0x08A7BE18u, {first, second});

    const u32 member = word(rt, self + 0x34u);
    if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
    call(rt, ctx, 0x08A7BFD0u, {member, self + 0x3Cu, 0x08CF6F38u});

    const u32 member_again = word(rt, self + 0x34u);
    if (member_again == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
    call(rt, ctx, 0x08A7BFD0u, {member_again, self + 0x40u, 0x08CF6FECu});
}

// ---- 0x088A7F1C: one sample of a transform -----------------------------------------------------------------
// The local matrix at a0+0x104 is only reused when its +8 and +4 words differ or the float at the word it points to
// (its vtable, +0xC) is below f12; otherwise v0 = that word, v1 = its vtable and f0 = that float are returned.
// The two "matrix halves" (a2 and a1, each a +0x50 vector and a +0x38 vector) are crossed (0x08BAE2B0) and added to
// their +0x38 half (0x08BAE2FC); a1's +0x38-minus-a2's +0x38 vector (0x08BAE330) is the relative position. The
// quaternion at 0x08BAC230(a1) is negated in its xyz (w kept) and rotates a3, t1 and the relative position
// (0x08BAE278 + 0x08BAC284). Three 4-vectors -- (rotated a3, f12), (rotated position, f13), (rotated t1, f14) --
// go to 0x0896108C(a0+0x104, &records), whose answer is v0 / f0.
void func_088A7F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x110u);
    const u32 local = ctx.gpr[4] + 0x104u;  // the matrix this rebuilds
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 extra = ctx.gpr[8];
    const u32 fourth = ctx.gpr[9];
    const float f12 = ctx.fpr[12];
    const float f13 = ctx.fpr[13];
    const float f14 = ctx.fpr[14];
    if (word(rt, local + 8u) == word(rt, local + 4u)) {
        const u32 holder = word(rt, local);
        const u32 vtable = word(rt, holder);
        const float probe = float_at(rt, vtable + 0xCu);
        ctx.gpr[2] = holder;
        ctx.gpr[3] = vtable;
        ctx.fpr[0] = probe;
        if (!(probe < f12)) return;
    }
    const GuestResult outer_high = call_result(rt, ctx, 0x08BAE264u, {second + 0x50u, extra});
    const GuestResult outer_low = call_result(rt, ctx, 0x08BAE250u, {second + 0x38u, frame.at(0x2Cu)});
    put(rt, frame.at(0x2Cu), outer_high.v0);
    put(rt, frame.at(0x30u), outer_high.v1);
    put(rt, frame.at(0x34u), outer_low.v0);
    put(rt, frame.at(0x38u), outer_low.v1);
    call(rt, ctx, 0x08BAE2B0u, {frame.at(0x6Cu), outer_high.v0, outer_high.v1});
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x3Cu), outer_low.v0, frame.at(0x6Cu)});

    const GuestResult inner_high = call_result(rt, ctx, 0x08BAE264u, {first + 0x50u, third});
    const GuestResult inner_low = call_result(rt, ctx, 0x08BAE250u, {first + 0x38u, frame.at(0x1Cu)});
    put(rt, frame.at(0x1Cu), inner_high.v0);
    put(rt, frame.at(0x20u), inner_high.v1);
    put(rt, frame.at(0x24u), inner_low.v0);
    put(rt, frame.at(0x28u), inner_low.v1);
    call(rt, ctx, 0x08BAE2B0u, {frame.at(0x6Cu), inner_high.v0, inner_high.v1});
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x48u), inner_low.v0, frame.at(0x6Cu)});
    call(rt, ctx, 0x08BAE330u, {frame.at(0x3Cu), frame.at(0x48u)});

    const u32 quaternion = call(rt, ctx, 0x08BAC230u, {first});
    put_float(rt, frame.at(0x78u), -float_at(rt, quaternion + 0u));
    put_float(rt, frame.at(0x7Cu), -float_at(rt, quaternion + 4u));
    put_float(rt, frame.at(0x80u), -float_at(rt, quaternion + 8u));
    put_float(rt, frame.at(0x84u), float_at(rt, quaternion + 0xCu));

    const GuestResult rotated_third = call_result(rt, ctx, 0x08BAE278u, {frame.at(0x78u), third});
    call(rt, ctx, 0x08BAC284u, {frame.at(0x54u), rotated_third.v0, rotated_third.v1});
    const GuestResult rotated_fourth = call_result(rt, ctx, 0x08BAE278u, {frame.at(0x78u), fourth});
    call(rt, ctx, 0x08BAC284u, {frame.at(0x60u), rotated_fourth.v0, rotated_fourth.v1});
    const GuestResult rotated_position = call_result(rt, ctx, 0x08BAE278u, {frame.at(0x78u), frame.at(0x3Cu)});
    call(rt, ctx, 0x08BAC284u, {frame.at(0x3Cu), rotated_position.v0, rotated_position.v1});

    call(rt, ctx, 0x08BAE294u, {frame.at(0x88u), frame.at(0x54u)});
    call(rt, ctx, 0x08BAE294u, {frame.at(0x98u), frame.at(0x3Cu)});
    call(rt, ctx, 0x08BAE294u, {frame.at(0xA8u), frame.at(0x60u)});
    put_float(rt, frame.at(0x94u), f12);
    put_float(rt, frame.at(0xA4u), f13);
    put_float(rt, frame.at(0xB4u), f14);
    call(rt, ctx, 0x0896108Cu, {local, frame.at(0x88u)});
}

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
void func_088D2098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    rt.memory().store8(destination, rt.memory().load8(source));
    copy_bytes(rt, destination + 4u, source + 1u, 4u);
    copy_bytes(rt, destination + 8u, source + 5u, 4u);
    const u32 head = source + 9u;
    copy_bytes(rt, destination + 0x0Cu, head, 0xC0u);
    const u32 middle = head + 0xC0u;
    copy_bytes(rt, destination + 0xCCu, middle, 0x40u);
    const u32 late = middle + 0x40u;
    copy_bytes(rt, destination + 0x14Cu, late, 0xC0u);
    copy_bytes(rt, destination + 0x20Cu, late + 0xC0u, 0x0Cu);
    copy_bytes(rt, destination + 0x218u, late + 0xCCu, 4u);
    copy_bytes(rt, destination + 0x220u, late + 0xD0u, 0x0Cu);
    copy_bytes(rt, destination + 0x304u, late + 0xDCu, 0x10u);
    ctx.gpr[2] = late + 0xECu;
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
NEW454(0x08A9C340u, func_08A9C340, Word);
NEW454(0x088A7F1Cu, func_088A7F1C, Word);
NEW454(0x088D2098u, func_088D2098, Word);
