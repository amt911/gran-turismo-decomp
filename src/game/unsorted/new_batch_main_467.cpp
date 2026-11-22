// ---- from main-session batch 452 (draft 0074e884e2de33073c038d20779348b0d27f09d8) ----
// New batch, main session 452: two functions from the "skipped / mismatched before" list, written by hand as structured C
// from `tools.disasm` (no recompiler output copied).
//
// 0x08A01C8C: a curve/placement writer. Its previous draft differed in v0 only (original 0x00100000 for a synthetic case
// whose a2 was 0x09430300, the draft answered a2 - 1): v0 is left with the result of the 0x0896A9C4 call on the "no node
// list" exit (`lw s0, 0xF4(s1); beqz s0`) and with the last 0x08968A38 result (0) on the loop exit, so it is never
// recomputed from `s3`. Caller evidence for the argument shapes: func_08A01EE8 (hot_batch_253) calls it with a1 = 0/1, a2 =
// a small level count and f12/f13 from two members.
//
// 0x088921E0: the sink writer behind func_08892468 (hot_batch_167 tail-calls it with t2 = 1). It builds an 8-byte record on
// its frame (0x088A79AC / 0x088A7548, the pair func_0881BAC0 uses), resolves the 0x20-byte entry record->+0xDC + 0x20 * a2,
// walks the entry's pointer table twice and calls the sinks through a0->+0x90 / a0->+0x8C; the record's destructor result is
// what it returns. The entry word record->+0xDC is stored byte-reversed (`wsbw`), so no single-register synthetic shape can
// make the derived pointer valid -- see the shapes file.
//
// Not drafted from this list (left recompiled, reasons): 0x08B649D4 (the function table ends it at 0x08B64C2C, while the
// block at 0x08B64C24 falls through into 0x08B64C30, a region the table hands to no function: the reference body stops
// mid-flow); 0x08B758A4 (the exit at 0x08B75AFC stores a word of its own frame buffer into the saved `ra` slot and returns
// through it -- the context-record shape this batch must not draft, and 0x08B62198 / 0x08B6459C on its paths never
// return); 0x08C64D48 and 0x08C67154 (variable-size `subu $sp` alloca around a libstdc++ tree insert, byte-reversed
// records, and the 64-bit v0/v1 pair return).
//
// Audits: frame_audit 0 wrong; literal_check 0 missing; sp_loads lists `lw s0, 0x40(sp)` at 0x088923A4 / 0x088923CC for
// 0x088921E0, modelled as the frame slot at +0x40 (written at 0x088922BC, reloaded into `element`); arg_reads lists the
// 0x08897F60 call, whose t1 / t2 / t3 are its own lwl/lwr copy temporaries, not incoming arguments (batch 95's kind of
// false positive).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_452 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// After a call: v0 / v1 / f0 are the callee's, as the next instruction of the original sees them.
void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, {}).v0;
}
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, floats);
}
u32 swapped(u32 value) { return __builtin_bswap32(value); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }
// The Allegrex div's quotient: -1 (numerator >= 0) or 1 when dividing by zero, 0x80000000 for 0x80000000 / -1.
s32 allegrex_div(s32 numerator, s32 denominator) {
    if (denominator == 0) return numerator >= 0 ? -1 : 1;
    if (numerator == static_cast<s32>(0x80000000u) && denominator == -1) return static_cast<s32>(0x80000000u);
    return numerator / denominator;
}

// The scalar float registers the prologue saves and the epilogue reloads (f20..f25): at the return they hold the values
// they were entered with, whatever a nested callee did to them meanwhile.
struct SavedFloats {
    AllegrexContext &ctx;
    float f20, f21, f22, f23, f24, f25;
    explicit SavedFloats(AllegrexContext &c)
        : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]), f22(c.fpr[22]), f23(c.fpr[23]), f24(c.fpr[24]), f25(c.fpr[25]) {}
    ~SavedFloats() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
        ctx.fpr[22] = f22;
        ctx.fpr[23] = f23;
        ctx.fpr[24] = f24;
        ctx.fpr[25] = f25;
    }
};

// 0x08A01C8C (a0 = object, a1 = mode byte, a2 = count, f12 = first scale, f13 = second scale): the two words the shape
// generator behind 0x08A01014 left at frame +0 / +4 give the step lengths; the four corner values of the s2 x s3 grid are
// built from them at frame +8 / +0xC and handed to 0x0896A9C4(object, 0, 0, +8, +0xC). The node list at object->+0xF4 is
// then walked: a node whose +0xE0 word has no bit 0x1000 gets the two half-offset values added to the f20 / f21
// accumulators, stored at +0x10 / +0x14 and handed to 0x0896A9C4(node, +0x14, +0x10, 0, 0); then the counter against s3
// (a1 != 0) or s2 (a1 == 0) advances, adding the step to the accumulator and, at the turn, re-basing it from the other
// step. v0 is the 0x0896A9C4 result on the empty-list exit, else the last node's 0x08968A38 result (0).
void func_08A01C8C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const SavedFloats saved(ctx);
    const u32 count = ctx.gpr[6];
    const u32 self = ctx.gpr[4];
    const float scale_first = ctx.fpr[12];
    const float scale_second = ctx.fpr[13];
    const bool mode_set = (ctx.gpr[5] & 0xFFu) != 0u;
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    const u32 produced = call_set(rt, ctx, 0x08A01014u, {self, frame.at(0u), frame.at(4u)});
    const s32 numerator = signed_of((produced + count) - 1u);
    const s32 quotient = allegrex_div(numerator, signed_of(count));
    // a1 != 0: s3 = count, s2 = quotient; a1 == 0: the other way round.
    const u32 bound_s3 = mode_set ? count : static_cast<u32>(quotient);
    const u32 bound_s2 = mode_set ? static_cast<u32>(quotient) : count;
    const float first_word = float_at(rt, frame.at(0u));
    const float second_word = float_at(rt, frame.at(4u));
    const float doubled = scale_first + scale_first;
    const float along_s3 = psp_mul(static_cast<float>(signed_of(bound_s3)), first_word);
    const float along_s2 = psp_mul(static_cast<float>(signed_of(bound_s2)), second_word);
    const float tail_s3 = psp_mul(static_cast<float>(signed_of(bound_s3 - 1u)), scale_second);
    const float tail_s2 = psp_mul(scale_second, static_cast<float>(signed_of(bound_s2 - 1u)));
    const float corner_first = (along_s3 + doubled) + tail_s3;
    const float corner_second = (doubled + along_s2) + tail_s2;
    put_float(rt, frame.at(8u), corner_first);
    put_float(rt, frame.at(0xCu), corner_second);
    const u32 placed = call_set(rt, ctx, 0x0896A9C4u, {self, 0u, 0u, frame.at(8u), frame.at(0xCu)});
    // f21 follows the first word, f20 the second (both start half a step past f12).
    float from_first = scale_first + psp_mul(float_at(rt, frame.at(0u)), 0.5f);
    float from_second = scale_first + psp_mul(float_at(rt, frame.at(4u)), 0.5f);
    u32 node = word(rt, self + 0xF4u);
    if (node == 0u) {
        ctx.gpr[2] = placed;
        return;
    }
    s32 step = 0;
    for (;;) {
        if ((word(rt, node + 0xE0u) & 0x1000u) == 0u) {
            call_set(rt, ctx, 0x0896A35Cu, {node, 0u, 0u, frame.at(8u), frame.at(0xCu)});
            const float offset_second = psp_mul(float_at(rt, frame.at(0xCu)), -0.5f);
            const float offset_first = psp_mul(float_at(rt, frame.at(8u)), -0.5f);
            const float out_first = from_second + offset_second;
            const float out_second = from_first + offset_first;
            put_float(rt, frame.at(0x10u), out_first);
            put_float(rt, frame.at(0x14u), out_second);
            call_set(rt, ctx, 0x0896A9C4u, {node, frame.at(0x14u), frame.at(0x10u), 0u, 0u});
        }
        if (mode_set) {
            const float base = float_at(rt, frame.at(0u));
            const float half_step = psp_mul(base, 0.5f);
            const float increment = scale_second + base;
            step += 1;
            if (step < signed_of(bound_s3)) {
                from_first = from_first + increment;
            } else {
                from_first = scale_first + half_step;
                step = 0;
                from_second = from_second + (scale_second + float_at(rt, frame.at(4u)));
            }
        } else {
            const float base = float_at(rt, frame.at(4u));
            const float half_step = psp_mul(base, 0.5f);
            const float increment = scale_second + base;
            step += 1;
            if (step < signed_of(bound_s2)) {
                from_second = from_second + increment;
            } else {
                from_second = scale_first + half_step;
                step = 0;
                from_first = from_first + (scale_second + float_at(rt, frame.at(0u)));
            }
        }
        const u32 next = call_set(rt, ctx, 0x08968A38u, {node});
        if (next == 0u) break;
        node = next;
    }
}

// 0x088921E0 (a0 = sink owner, a1 = record, a2 = entry index (0x20 bytes each), a3 = argument, t0 = second argument,
// t1 = list owner, t2 = mode byte): the entry is record->+0xDC (byte-reversed) + 0x20 * a2. An 8-byte value record is
// built at frame +0 (0x088A79AC), filled by 0x088A6DE4 with the entry's +4 word (byte-reversed), and 0x088DCD28(t0, a3)
// resolves the object it belongs to: mode 0 calls 0x088A4068 on it, any other mode copies it into a member (0x088A6C18,
// hand-over through +8) and passes it to 0x088A1A3C through owner->+0x90. Then each of the entry's table entries (count
// entry->+0x10, first at entry->+0x14, 0x10 bytes apart) is read through the record: 0x088984C4(list owner, a3, index)
// gives the handle, 0x088A5EE0(record) the 64-bit code, 0x08897F60(frame +8, code, key) stores it and 0x08897470
// (handle + 0x20) or 0x088981E0 (handle) consumes it, 0x088978B4 releasing the temporary. Mode 1 also feeds the sinks at
// owner->+0x90 / +0x8C with the entry's +8 / +0xC words, the last one when record->+0xE4 is set (with a3 =
// record->+0x68 != 0). Finally each table entry goes through owner->+0x70 of its own vtable, and the value record is
// destroyed (0x088A7548); v0 is that destructor's result.

} // namespace
} // namespace new_batch_main_452
} // namespace gt::game

#define NEW_MAIN452(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_452::name, gt::ReturnKind::kind)
NEW_MAIN452(0x08A01C8Cu, func_08A01C8C, Word);

// ---- from main-session batch 454 (draft 45ed9cbda045aa1c0b50af6a9800216e2ae4d0dd) ----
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

// ---- from main-session batch 455 (draft c8c9a6be398871832efb7397fe4b3a87c3e7e8f9) ----
// Main-session batch 455: functions earlier drafters skipped twice. Structured C written by hand from
// `tools.disasm`; draft only, not through the differential gate yet. No names: none has evidence.
//
// Not drafted here (seen, left alone): 0x08C67404, the vararg formatter — it alloca's (length * 2 + 0x20) bytes, keeps the
// output in `sp - written` and has seven exits whose register state I could not pin down from the listing alone.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_455 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// `lw v0, slot(vtable); jalr v0`: the virtual at `slot` of the object's vtable.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                 std::initializer_list<u32> arguments = {}) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}

// 0x08C51058 (a0 = tree header, a1 = key): walks the tree comparing the key and answers the node the new entry
// hangs from — the header's own link (a0 + 4) or the last node the walk went left from. A node holds left at +8,
// right at +0xC, a mode byte at +0x10 and its key at +0x14 (data word) / +0x18 (size); the key argument holds its
// mode byte at +0, data at +4 and size at +8. The mode byte orders first (0 before 1), then the signed size, then
// the unsigned bytes of `size` — a key equal to a node still descends left. Leaf: no calls, no writes.

// The two same-shaped cases of 0x08882030: flag the owner and store both floats of `from` scaled by one degree in
// radians at +0x1018 / +0x1020, with a zero word between them.
void angle_pair(Runtime &rt, u32 owner, u32 base, u32 from) {
    const float scale = std::bit_cast<float>(0x3C8EFA35u);  // one degree in radians
    put(rt, owner + 0x16E0u, word(rt, owner + 0x16E0u) | 8u);
    put_float(rt, base + 0x1018u, psp_mul(float_at(rt, from + 0u), scale));
    put(rt, base + 0x101Cu, 0u);
    put_float(rt, base + 0x1020u, psp_mul(float_at(rt, from + 4u), scale));
}

// The halfword collector of 0x08882030: walks the 18 words from the frame's start (the 7 table words, then the saved
// registers and the caller's frame), and for each non-null, non-empty one asks the object's virtual `slot` for a
// halfword, storing it at `destination + 2` and advancing 2 bytes.
void collect_halfwords(Runtime &rt, AllegrexContext &ctx, u32 object, const GuestFrame &frame, u32 destination,
                       u32 slot) {
    u32 source = frame.at(0u);
    const u32 end = frame.at(0x48u);
    for (;;) {
        const u32 text = word(rt, source);
        if (text == 0u) break;
        if (rt.memory().load8(text) == 0u) break;
        const u32 value = call_virtual(rt, ctx, object, slot, {object, text});
        rt.memory().store16(destination + 2u, static_cast<std::uint16_t>(value));
        source += 4u;
        destination += 2u;
        if (source == end) break;
    }
}

// 0x08882030 (a0 owner, a1 other, a2 an argument): builds one record of eight halfwords per element of a table and
// applies a per-index action. a2 == 0 returns at once, leaving v0 as it came in; 0x0886F8D4 is a `return 0` stub, so
// the walk past it cannot run today, but the original code is kept whole. The 7 table words at 0x08C8994C go to the
// frame's outgoing-argument area (sp + 0), and the loop above walks 18 words from sp, so it also reads the saved
// registers at sp + 0x20..0x3C and the caller's own frame at sp + 0x40 — modelled here word for word.
void func_08882030(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const u32 saved_registers[8] = {ctx.gpr[16], ctx.gpr[17], ctx.gpr[18], ctx.gpr[19],
                                    ctx.gpr[20], ctx.gpr[21], ctx.gpr[22], ctx.gpr[31]};
    for (u32 index = 0; index < 8u; ++index) put(rt, frame.at(0x20u + 4u * index), saved_registers[index]);
    if (argument == 0u) return;
    const u32 object = call(rt, ctx, 0x0886F8D4u, {argument});
    if (object == 0u) return;
    const u32 table = 0x08C8994Cu;
    for (u32 index = 0; index < 7u; ++index) put(rt, frame.at(4u * index), word(rt, table + 4u * index));
    // The calls below see the table words in a1..t2, as the original leaves them.
    ctx.gpr[5] = word(rt, table);
    ctx.gpr[6] = word(rt, table + 4u);
    ctx.gpr[7] = word(rt, table + 8u);
    ctx.gpr[8] = word(rt, table + 12u);
    ctx.gpr[9] = word(rt, table + 16u);
    ctx.gpr[10] = word(rt, table + 24u);
    const u32 first_index = call(rt, ctx, 0x0886F8DCu, {argument});
    const u32 first_slot = owner + first_index * 38u + 0x1710u + 0x0Cu;
    if (rt.memory().load8(first_slot) == 0u) {
        const u32 second_index = call(rt, ctx, 0x0886F8DCu, {argument});
        const u32 second_slot = owner + second_index * 38u + 0x1710u + 0x0Cu;
        if (rt.memory().load8(second_slot) == 0u) {
            rt.memory().store8(second_slot, 1u);  // taken
            if (static_cast<s32>(call_virtual(rt, ctx, object, 0x40u)) > 0) {
                collect_halfwords(rt, ctx, object, frame, second_slot, 0x54u);
            } else if (static_cast<s32>(call_virtual(rt, ctx, object, 0x44u)) > 0) {
                collect_halfwords(rt, ctx, object, frame, second_slot, 0x60u);
            }
        }
    }
    // One entry per table word: a negative first field skips it, and so does an index past the jump table's six.
    u32 base = owner;
    for (u32 index = 0u; index != 7u; ++index) {
        const s32 field = static_cast<std::int16_t>(rt.memory().load16(first_slot + 2u + 2u * index));
        if (field >= 0) {
            const u32 value_94 = call_virtual(rt, ctx, object, 0x94u);
            const u32 value_c4 = call_virtual(rt, ctx, object, 0xC4u, {object, 0u, static_cast<u32>(field)});
            if (index < 6u) {
                switch (index) {
                case 0: call(rt, ctx, 0x08B4E9D4u, {other, value_94}); break;
                case 1: put_float(rt, owner + 0x16E4u, float_at(rt, other + 0x30u)); break;
                case 2:
                    put_float(rt, owner + 0x16E4u, float_at(rt, value_c4 + 4u));
                    angle_pair(rt, owner, base, value_c4);
                    break;
                default:
                    angle_pair(rt, owner, base, value_c4);
                    break;
                }
            }
        }
        base += 0x24u;
    }
    ctx.gpr[2] = 7u;
}

// 0x08B30660 (a0 object, a1 implicit, a2..t2 arguments, t3 a lock flag, and two stack words at the caller's sp: a
// byte flag and a pointer): writes one record through the object's handle at +0xC — header, length, data — and, on
// success, keeps the record's two words in the first free slot of the 16-entry table at +0x95B8. Returns 1 when
// written, 0 otherwise. `a1` reaches the two helpers as the original leaves it (0, or -1 when a2's low bit is set).

// One comparison of 0x08C28AC0, inlined twice in the original: two refcounted temporaries (the value's first word
// and the node's key at `node_key`), the tree's comparator answer from its virtual +0xCC with the temporaries as
// arguments, then the answer object's own virtual +0x30, which gives the byte the walk branches on. Every temporary
// is destroyed afterwards: +0x10, +0xC, then the one the comparator filled at +0.
// (The original reloads that output with `lw $s0, 0($sp)`, which tools.sp_loads lists as a callee-saved reload from an
// offset it was never saved to: it is the temporary's word, read back here with `word(rt, temp_0)`.)
u32 compare_step(Runtime &rt, AllegrexContext &ctx, u32 tree, u32 value, u32 node_key, const GuestFrame &frame) {
    const u32 temp_0 = frame.at(0u);
    const u32 temp_c = frame.at(0xCu);
    const u32 temp_10 = frame.at(0x10u);
    const u32 header = word(rt, tree);
    call(rt, ctx, 0x08A76AA0u, {temp_0});
    call(rt, ctx, 0x08A76AA0u, {temp_c});
    call(rt, ctx, 0x08A76AA0u, {temp_10});
    if (temp_c != value) call(rt, ctx, 0x08A5BAD8u, {temp_c, word(rt, value)});
    if (temp_10 != node_key) call(rt, ctx, 0x08A5BAD8u, {temp_10, word(rt, node_key)});
    const u32 comparator = word(rt, header + 0x2Cu);
    if (comparator == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});  // the original's "throw": a no-op stub
    call_indirect(rt, ctx, word(rt, word(rt, comparator) + 0xCCu), {comparator, temp_0, 2u, temp_c});
    const u32 answer = word(rt, temp_0);
    if (answer == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});
    const u32 flag = call_indirect(rt, ctx, word(rt, word(rt, answer) + 0x30u), {answer}) & 0xFFu;
    call(rt, ctx, 0x08A5B9ECu, {temp_10});
    call(rt, ctx, 0x08A5B9ECu, {temp_c});
    call(rt, ctx, 0x08A5B9ECu, {temp_0});
    return flag;
}

// 0x08C28AC0 (a0 = tree, a1 = the key/value pointer): inserts `value` into the tree the header at a0 describes.
// The walk compares at each node (see compare_step) and goes right (+0xC) on a zero answer, left (+8) otherwise;
// when the child is missing the node is resolved again (0x08B5F174) and inserted through 0x08C28918, unless the
// header's own end link (a0 + 0xC) matches, in which case that is the parent. Returns {node, inserted} in v0/v1;
// v1 is the word at sp + 8, whose upper three bytes are what the frame held there.

} // namespace
} // namespace new_batch_main_455
} // namespace gt::game

#define NEW455(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_455::name, gt::ReturnKind::kind)
NEW455(0x08882030u, func_08882030, Word);

// ---- from main-session batch 456 (draft 29f9d33aacf46f019fe9a86869b4b4620fd7f04e) ----
// Main-session batch 456: functions an earlier pass drafted and the gate rejected (or skipped), written by hand as
// structured C from `tools.disasm`. Draft only: no gate run here. Each body keeps the original's v0 on every exit path,
// every argument register a callee reads, the delay slot of a `jal` before the call, and the frame size of the
// original's prologue. No names: none has evidence.
//
// Here: 0x088B82DC (the earlier gate run's v0 was 0x08D80000, the wrong half of the address its `lui` holds: 0x08D70000),
// 0x08ACD920 (the earlier run called sceKernelDelayThread where the original did not: the mode/state branches and the
// likely-branch delay slots are followed one by one in the comment above the body) and 0x08B7E564 (its v0 was 0xCE502B55;
// the accumulator is now the original's own 32-bit multu/madd pair instead of a 64-bit product, and the limit test keeps
// the asm's signed remainder comparison).
//
// Skipped, still too unclear to draft honestly: 0x089B14F0 (C++ container traffic: a std::list copied at sp+0x10 and a
// std::map built at sp+0x1C with 08BFBB38 / 08BF9104 / 08BF99BC / 08B62344 node allocation and jalr slots 0x160 / 0x164) and
// 0x08C67BD8 (a printf-shaped formatter that allocates below sp with `subu` and writes its format bytes down from the
// moved sp, with t0-t3 arguments and an `ins`-masked size: the guest stack addresses the gate compares would have to be
// reproduced exactly).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_456 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's results, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// A guest call with the argument registers written like the original writes them before the jal (a0-a3, t0-t3).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The allocator's first-use set-up behind the guard byte 0x08D75F50 (the same body as func_08BB6964's): acquire, fill the
// state block 0x08D75F5C, clear its first word and release, then hand 0x088B8234 to the at-exit registration.
inline void pool_setup(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D75F5Cu;
    constexpr u32 guard = 0x08D75F50u;
    if (signed_byte(rt, guard) != 0) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, state + 0x18u, 0x1001u);
    put(rt, state + 0x0Cu, 0x08D75F68u);
    put(rt, state + 0x10u, 0u);
    put(rt, state + 0x04u, 0u);
    put(rt, state + 0x08u, 0u);
    put(rt, state + 0x14u, 0x08D75F68u);
    put(rt, state + 0x1Cu, 0u);
    put(rt, state + 0x20u, 0u);
    put(rt, state + 0x24u, 0u);
    put(rt, state, 0u);  // the store the original puts in the release call's delay slot
    call_set(rt, ctx, 0x08B64494u, {guard});
    call_set(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
}

// The block list's release step (the one of func_08BB6964's allocator, state 0x08D75F5C): block `bp` (its size in 8-byte
// units at +4) goes into the address-ordered ring from the head (+0x14), merged with the successor / predecessor when they
// touch, the in-use counter (+0x20) goes down by the block's size and the head becomes the block it was inserted after.
inline void pool_release(Runtime &rt, u32 bp) {
    constexpr u32 state = 0x08D75F5Cu;
    u32 at = word(rt, state + 0x14u);
    for (;;) {
        const bool below = at < bp;
        const u32 next = word(rt, at);
        if (below && bp < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || bp < next) break;
        at = next;
    }
    put(rt, state + 0x20u, word(rt, state + 0x20u) - word(rt, bp + 4u));
    const u32 size = word(rt, bp + 4u);
    const u32 after = word(rt, at);
    if (bp + (size << 3) != after) {
        put(rt, bp, after);
    } else {
        const u32 after_size = word(rt, after + 4u);
        const u32 after_next = word(rt, after);
        put(rt, bp + 4u, size + after_size);
        put(rt, bp, after_next);
    }
    const u32 at_size = word(rt, at + 4u);
    if (bp != at + (at_size << 3)) {
        put(rt, at, bp);
    } else {
        const u32 merged = word(rt, bp + 4u);
        put(rt, at + 4u, at_size + merged);
        put(rt, at, word(rt, bp));
    }
    put(rt, state + 0x14u, at);
}

// 0x088B82DC (a0-a3 unused): the allocator's first-use set-up plus two releases: the block 8 bytes below the pointer at
// 0x08D75FC0 and the one below the pointer at 0x08D75F9C, each preceded by the empty stride walk 08BB1B20 / 08BB1B30 over
// that pointer's pair of words (0x08D75FC0..0x08D75FC4, 0x08D75F9C..0x08D75FA0) that the second call's delay slot clears
// word 0x08D75FB0 for. v0 ends as 0x08D70000 when the second pointer is null (the `lui` in the branch's delay slot) and as
// 0x08D75F5C otherwise.
void func_088B82DC(Runtime &rt, AllegrexContext &ctx) {
    // The `lui s1, 0x08D7` the original keeps in s1 and reaches the words below through: 0x24 / 0x28 of it are the pair
    // 0x08D75FC0 / 0x08D75FC4, 0x14 of 0x08D75F9C is 0x08D75FB0. s1 itself ends up in v0 on one exit as 0x08D70000.
    constexpr u32 kState = 0x08D75F9Cu;
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[2] = kState;
    ctx.gpr[6] = frame.at(0u) + 1u;
    call_set(rt, ctx, 0x08BB1B20u, {word(rt, kState + 0x24u), word(rt, kState + 0x28u)});
    if (word(rt, kState + 0x24u) != 0u) {
        pool_setup(rt, ctx);
        pool_release(rt, word(rt, kState + 0x24u) - 8u);
    }
    ctx.gpr[2] = kState;
    ctx.gpr[6] = frame.at(0u);
    const u32 begin = word(rt, kState);
    const u32 end = word(rt, kState + 4u);
    put(rt, kState + 0x14u, 0u);
    call_set(rt, ctx, 0x08BB1B30u, {begin, end});
    if (word(rt, kState) == 0u) {
        ctx.gpr[2] = 0x08D70000u;  // the `lui v0, 0x08D7` in the `beqz`'s delay slot (the high half of kState)
        return;
    }
    pool_setup(rt, ctx);
    pool_release(rt, word(rt, kState) - 8u);
    ctx.gpr[2] = 0x08D75F5Cu;
}

// 0x08B7E564 (a0 = where a bad input is flagged, a1 = text, a2 = end-pointer out, a3 = base): a strtol-shaped 64-bit
// parser. It walks the whitespace class (bit 8 of the table at 0x08C96BD9), takes one sign, resolves base 0 / 0x
// ('0' then 'x'/'X' gives 16, a plain leading '0' octal, else ten), asks 08B702B4 for the 2^64-1 / base quotient and
// 08B708C4 for its remainder, then accumulates while the digit fits that limit. The result comes back in v1:v0 (negated
// for '-'); a text with no digit stores '"' at *a0 and returns -1. Rejected digits leave the accumulator as it was.
// The accumulator is the original's 32-bit cross-product (multu + two madds), not a plain 64-bit multiply: with a base
// whose bit 31 is set (`a3` is unvalidated) the two differ.
void func_08B7E564(Runtime &rt, AllegrexContext &ctx) {
    const u32 bad_input = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 end_out = ctx.gpr[6];
    u32 base = ctx.gpr[7];
    constexpr u32 kClasses = 0x08C96BD9u;
    GuestFrame frame(ctx, 0x40u);

    u32 at = text;  // a0: the character being looked at
    u32 scan = text + 1u;  // s1: the one after it
    s32 ch = 0;
    for (;;) {
        ch = signed_byte(rt, at);
        scan = at + 1u;
        if ((rt.memory().load8(static_cast<u32>(ch) + kClasses) & 8u) == 0u) break;
        at = scan;
    }

    bool negative = false;
    if (ch == 0x2D) {  // '-'
        ch = signed_byte(rt, scan);
        scan += 1u;
        negative = true;
    } else if (ch == 0x2B) {  // '+'
        ch = signed_byte(rt, scan);
        scan += 1u;
    }

    if (base == 0u || base == 16u) {
        if (ch == 0x30) {  // '0'
            const s32 next = signed_byte(rt, scan);
            if (next == 0x78 || next == 0x58) {  // 'x' / 'X'
                ch = signed_byte(rt, scan + 1u);
                scan += 2u;
                base = 16u;
            } else if (base == 0u) {
                base = 8u;
            }
        } else if (base == 0u) {
            base = 10u;
        }
    }

    const u32 base_hi = static_cast<u32>(static_cast<s32>(base) >> 31);
    const GuestResult quotient = call_keep(rt, ctx, 0x08B702B4u, {0xFFFFFFFFu, 0xFFFFFFFFu, base, base_hi});
    const u32 limit_lo = quotient.v0;
    const u32 limit_hi = quotient.v1;
    const u32 allowed_last = call_set(rt, ctx, 0x08B708C4u, {0xFFFFFFFFu, 0xFFFFFFFFu, base, base_hi});

    u32 accumulated_lo = 0u;  // t2
    u32 accumulated_hi = 0u;  // t3
    s32 state = 0;            // t1: 0 = nothing yet, 1 = accumulating, -1 = out of range
    for (;;) {
        const u32 classes = rt.memory().load8(static_cast<u32>(ch) + kClasses);
        s32 digit = ch - 0x30;
        if ((classes & 4u) == 0u) {
            if ((classes & 3u) == 0u) break;
            const s32 offset = ((classes & 1u) != 0u) ? 0x37 : 0x57;
            digit = ch - offset;
        }
        if (!(digit < static_cast<s32>(base))) break;
        if (state >= 0) {
            const bool overflow =
                limit_hi < accumulated_hi ||
                (limit_hi == accumulated_hi &&
                 (limit_lo < accumulated_lo ||
                  (limit_lo == accumulated_lo && digit > static_cast<s32>(allowed_last))));
            if (overflow) {
                state = -1;
            } else {
                // multu $t2, $s4; mtlo $hi; madd $t2, $s5; madd $s4, $t3: the high word of acc * base.
                const u64 product = static_cast<u64>(accumulated_lo) * static_cast<u64>(base);
                const u32 product_lo = static_cast<u32>(product);
                const u32 product_hi = static_cast<u32>(product >> 32);
                u64 cross = (static_cast<u64>(product_hi) << 32) | product_hi;
                cross += static_cast<u64>(static_cast<s64>(static_cast<s32>(accumulated_lo)) * static_cast<s64>(static_cast<s32>(base_hi)));
                cross += static_cast<u64>(static_cast<s64>(static_cast<s32>(base)) * static_cast<s64>(static_cast<s32>(accumulated_hi)));
                const u32 sum = product_lo + static_cast<u32>(digit);
                const u32 carry = (sum < product_lo) ? 1u : 0u;
                accumulated_lo = sum;
                accumulated_hi = static_cast<u32>(cross) + static_cast<u32>(digit >> 31) + carry;
                state = 1;
            }
        }
        ch = signed_byte(rt, scan);
        scan += 1u;
    }

    if (state >= 0) {
        u32 lo = accumulated_lo;
        u32 hi = accumulated_hi;
        if (negative) {
            const u32 negated = 0u - lo;
            const u32 borrow = (negated != 0u) ? 1u : 0u;
            hi = (0u - hi) - borrow;
            lo = negated;
        }
        if (end_out != 0u) put(rt, end_out, (state != 0) ? scan - 1u : text);
        ctx.gpr[2] = lo;
        ctx.gpr[3] = hi;
        return;
    }
    put(rt, bad_input, 0x22u);
    if (end_out != 0u) put(rt, end_out, scan - 1u);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = 0xFFFFFFFFu;
}

inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x08ACD920 (a0 = device, a1 = the transfer's state block): a read/retry state machine. The lock at +0x80 (08B344E0 /
// 08B3457C) guards the state byte +0xD4 and the mode +0xCC: a zero state returns at once, a zero mode takes the 08ACCD54
// path (0x2000-byte request through 08B24580, then 08B2440C or the state cleared), any other mode but 1 only waits
// 20000 us. Mode 1 works through up to sixteen 0x1400-byte slots at sp+0xC + attempt * 0x140: the slot's lock (+0x164 of
// the block at +0xAC), 08C7AD88 with the transfer's pointers, then (state byte still set) either a 0x80618001 answer
// (10000 us and 0xC9 set when +0x304 of a0 is set, 08ACD86C otherwise, the same slot retried) or no answer at all (the
// data copied by 08B79A88 from the block +0x10 / +0x14 and 5000 us). After the sixteenth slot a 0x1400-byte request goes
// out; every ending waits 20000 us and starts over.
void func_08ACD920(Runtime &rt, AllegrexContext &ctx) {
    const u32 device = ctx.gpr[4];
    const u32 transfer = ctx.gpr[5];
    const u32 lock = transfer + 0x80u;
    constexpr u32 kNobody = 0xFFFFFFFFu;
    GuestFrame frame(ctx, 0x2050u);
    put(rt, frame.at(0u), 1u);  // the word the mode-0 request clears in its delay slot
    u32 attempt = 0u;           // s7
    for (;;) {                  // 08ACD960
        call_set(rt, ctx, 0x08B344E0u, {lock});
        if (byte_u(rt, transfer + 0xD4u) == 0u) {
            call_set(rt, ctx, 0x08B3457Cu, {lock});
            return;
        }
        call_set(rt, ctx, 0x08B3457Cu, {lock});
        const u32 mode = word(rt, transfer + 0xCCu);
        if (mode == 0u) {
            // 08ACDA90: the 0x2000-byte request path.
            const u32 sub = word(rt, transfer + 0xACu) + 0x164u;
            call_set(rt, ctx, 0x08B344E0u, {sub});
            const u32 pending = byte_u(rt, device + 0x304u);
            const u32 status = call_set(rt, ctx, 0x08C7ADD8u,
                                        {word(rt, transfer + 0xB0u), word(rt, transfer + 0xBCu), word(rt, transfer + 0xB8u), frame.at(8u)});
            call_set(rt, ctx, 0x08B3457Cu, {sub});
            if (status != 0u) {
                if (status != 0x80618001u) {
                    put8(rt, transfer + 0xD4u, 0u);
                    return;
                }
                if ((pending & 0xFFu) != 0u) {
                    call_set(rt, ctx, 0x08B2E2B8u, {0x2710u});
                    put8(rt, transfer + 0xC9u, 1u);
                } else {
                    call_set(rt, ctx, 0x08ACD86Cu, {device, transfer});
                }
                continue;
            }
            u32 next = word(rt, word(rt, transfer + 0xB8u) + 4u);
            if (next == kNobody) next = word(rt, transfer + 0xC4u) + 0x1053u;
            put(rt, transfer + 0xC4u, next);
            if (call_set(rt, ctx, 0x08ACCD54u, {device, transfer, frame.at(0xCu), frame.at(0u)}) != 0u) {
                put8(rt, transfer + 0xD4u, 0u);
            } else {
                put(rt, frame.at(0x200Cu), 0x2000u);
                put(rt, frame.at(0x2010u), word(rt, transfer + 0xC4u));
                put(rt, frame.at(0u), 0u);  // the delay slot of the 08B24580 call
                if (call_set(rt, ctx, 0x08B24580u, {word(rt, transfer + 0xA8u)}) != kNobody) {
                    call_set(rt, ctx, 0x08B2440Cu, {word(rt, transfer + 0xA8u), frame.at(0xCu), 1u});
                } else {
                    put8(rt, transfer + 0xD4u, 0u);
                }
            }
            call_set(rt, ctx, 0x08B2E2B8u, {0x4E20u});
            continue;
        }
        if (mode != 1u) {
            attempt = 0u;  // the `bne`'s delay slot
            call_set(rt, ctx, 0x08B2E2B8u, {0x4E20u});
            continue;
        }
        attempt = 0u;
        u32 buffer = frame.at(0xCu);  // s4, 08ACDBB0-08ACDBC0: sp + 0xC + attempt * 0x140
        for (;;) {                    // 08ACD9AC
            const u32 sub = word(rt, transfer + 0xACu) + 0x164u;
            call_set(rt, ctx, 0x08B344E0u, {sub});
            const u32 ready = byte_u(rt, device + 0x304u) & 0xFFu;  // s5
            const u32 state_byte = byte_u(rt, transfer + 0xD4u) & 0xFFu;
            const u32 status = call_set(rt, ctx, 0x08C7AD88u,
                                        {word(rt, transfer + 0xB0u), word(rt, transfer + 0xBCu), word(rt, transfer + 0xB8u), frame.at(4u)});
            call_set(rt, ctx, 0x08B3457Cu, {sub});
            if (state_byte == 0u) return;
            const u32 slot = buffer;  // a0 of the copy below: the slot this attempt reads into
            buffer += 0x140u;         // the `beqz`'s delay slot
            if (status == 0u) {
                const u32 block = word(rt, transfer + 0xB8u);
                u32 next = word(rt, block + 4u);
                attempt += 1u;  // the `bne`'s delay slot
                if (next == kNobody) next = word(rt, transfer + 0xC4u) + 0xA3u;
                put(rt, transfer + 0xC4u, next);
                call_set(rt, ctx, 0x08B79A88u, {slot, word(rt, block + 0x10u), word(rt, block + 0x14u)});
                call_set(rt, ctx, 0x08B2E2B8u, {0x1388u});
                if (attempt < 0x10u) continue;
                put(rt, frame.at(0x200Cu), 0x1400u);
                put(rt, frame.at(0x2010u), word(rt, transfer + 0xC4u));
                if (call_set(rt, ctx, 0x08B24580u, {word(rt, transfer + 0xA8u)}) != kNobody) {
                    call_set(rt, ctx, 0x08B2440Cu, {word(rt, transfer + 0xA8u), frame.at(0xCu), 1u});
                } else {
                    put8(rt, transfer + 0xD4u, 0u);
                }
            } else if (status != 0x80618001u) {
                put8(rt, transfer + 0xD4u, 0u);
                return;
            } else if (ready != 0u) {
                call_set(rt, ctx, 0x08B2E2B8u, {0x2710u});
                put8(rt, transfer + 0xC9u, 1u);
                buffer = slot;  // 08ACDBB0 recomputes the slot from the same attempt
                continue;
            } else {
                call_set(rt, ctx, 0x08ACD86Cu, {device, transfer});
                buffer = slot;
                continue;
            }
            call_set(rt, ctx, 0x08B2E2B8u, {0x4E20u});
            break;
        }
    }
}

} // namespace
} // namespace new_batch_main_456
} // namespace gt::game

#define MAIN456(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_456::name, gt::ReturnKind::kind)
MAIN456(0x088B82DCu, func_088B82DC, Word);
MAIN456(0x08ACD920u, func_08ACD920, Word);
MAIN456(0x08B7E564u, func_08B7E564, DoubleWord);

// ---- from main-session batch 457 (draft a92c46e626736c1a89ae0557f325a959e987e35d) ----
// New batch, main session 457: four functions whose earlier drafts mismatched the gate (or that were written but never
// verified). Rewritten by hand as structured C from `tools.disasm`; 0x08A3013C (MPDINetwork::getAdHocMatchingMemberList,
// a 0xA00-byte frame with a dynamic alloca and a dozen std::string temporaries) is left out on purpose: its call graph
// was misdirected once already (the decompiled run reached an sceNetAdhocMatching import the original did not), and a
// wrong call order there is not worth a gate cycle. No names: none has evidence.
//
// 0x088CD2FC starts from commit 669432b (new_batch_main_25) and fixes the three element floats it read at +0x14/+0x18:
// the original's `lwc1 f6, 4(v1); lwc1 f5, 8(v1)` with `v1 = element + 8` are element + 0xC and element + 0x10 (the
// +0x14/+0x18 pair belongs to the *next* element, which is what the mismatch at the frame stores 0x48..0x50 showed).
// 0x08B38E74 and 0x08B5C4B0 start from commit c228d1b (new_batch_main_223):
//  - 0x08B38E74 wrote only the first word of the (previous, previous) pair into the frame at sp + 0; the `sw $s1, 4($sp)`
//    at 0x08B39034 is the pair's second word, so every pair the vector insert copied from sp + 0 had a zero second word.
//  - 0x08B5C4B0 appended `*(0x08C95ED8)` instead of `*(*(0x08C95ED8))` (the global holds the string pointer), and its loop
//    left out the `=` and the name array's own element (`0x08C75AF8(names + offset)`) of every iteration.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_457 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// A call with the argument registers written the way the original writes them (a0-a3, t0-t3 in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// A call whose only arguments are three addresses in a0-a2.
u32 call3(Runtime &rt, AllegrexContext &ctx, u32 target, u32 a0, u32 a1, u32 a2) {
    return call_set(rt, ctx, target, {a0, a1, a2});
}
// `a0` = the vector, `f12` = the factor (0x08B4A5E8 scales a guest vector in place); the result is f0.
void call_scale(Runtime &rt, AllegrexContext &ctx, u32 target, u32 address, float factor) {
    ctx.gpr[4] = address;
    ctx.fpr[12] = factor;
    (void)call_keep(rt, ctx, target, {address}, {factor});
}
float call_vector_length(Runtime &rt, AllegrexContext &ctx, u32 target, u32 address) {
    ctx.gpr[4] = address;
    return call_keep(rt, ctx, target, {address}, {}).f0;
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 sext16(u32 value) { return static_cast<s32>(static_cast<std::int16_t>(value)); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// s0-s7 and fp are callee-saved: the body sets them like the original where a callee may look at them, and the caller's
// values come back on the way out.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// A virtual call as the original issues it: `lw v1, 0(a0); lw v0, slot(v1); jalr v0` — v1 holds the vtable and v0 the
// target while the callee runs.
void call_virtual_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    (void)call_keep(rt, ctx, ctx.gpr[2], {object});
}

// 0x088CD2FC (object = a0, index = a1): builds the normal / binormal frame of element `index` from the element's own
// vector (at +0x30 + index * 40, floats +8, +0xC, +0x10) and the next element's (index + 1, or index - 0x23 when that
// reaches 0x24: its +8..+0x1C): 0x08B4AA68 crosses the two triples, each triple is normalised by 1/sqrt(0x08B4A720),
// 0x08B4A9D0 crosses the normalised next triple with the normal, and the results go to +0x640 (normal), +0x64C
// (binormal) and +0x658 (the element's +0x58 scaled by the frame's +0x604) of the 36-byte slot. Index 0x46 crosses the
// triples the other way round. v0 = the element's address.
void func_088CD2FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0xD0u);
    SavedRegisters saved(ctx);

    const u32 element = object + ((index << 3) + (index << 5)) + 0x30u;
    const u32 follow = (signed_of(index) + 1 < 0x24) ? index + 1u : index - 0x23u;
    const u32 next = object + follow * 40u + 0x30u;

    // The element's triple and the next element's two triples, as the original spills them.
    put_float(rt, frame.at(0x48u), float_at(rt, element + 8u));
    put_float(rt, frame.at(0x4Cu), float_at(rt, element + 0x0Cu));
    put_float(rt, frame.at(0x50u), float_at(rt, element + 0x10u));
    put_float(rt, frame.at(0x54u), float_at(rt, next + 8u));
    put_float(rt, frame.at(0x58u), float_at(rt, next + 0x0Cu));
    put_float(rt, frame.at(0x5Cu), float_at(rt, next + 0x10u));
    put_float(rt, frame.at(0x60u), float_at(rt, next + 0x14u));
    put_float(rt, frame.at(0x64u), float_at(rt, next + 0x18u));
    put_float(rt, frame.at(0x68u), float_at(rt, next + 0x1Cu));

    if (index == 0x46u) {
        put_float(rt, frame.at(0x3Cu), float_at(rt, frame.at(0x54u)));
        put_float(rt, frame.at(0x40u), float_at(rt, frame.at(0x58u)));
        put_float(rt, frame.at(0x44u), float_at(rt, frame.at(0x5Cu)));
        call3(rt, ctx, 0x08B4AA68u, frame.at(0x3Cu), frame.at(0x3Cu), frame.at(0x48u));
        put_float(rt, frame.at(0x78u), float_at(rt, frame.at(0x3Cu)));
        put_float(rt, frame.at(0x7Cu), float_at(rt, frame.at(0x40u)));
        put_float(rt, frame.at(0x80u), float_at(rt, frame.at(0x44u)));
    } else {
        put_float(rt, frame.at(0x30u), float_at(rt, frame.at(0x48u)));
        put_float(rt, frame.at(0x34u), float_at(rt, frame.at(0x4Cu)));
        put_float(rt, frame.at(0x38u), float_at(rt, frame.at(0x50u)));
        call3(rt, ctx, 0x08B4AA68u, frame.at(0x30u), frame.at(0x30u), frame.at(0x54u));
        put_float(rt, frame.at(0x78u), float_at(rt, frame.at(0x30u)));
        put_float(rt, frame.at(0x7Cu), float_at(rt, frame.at(0x34u)));
        put_float(rt, frame.at(0x80u), float_at(rt, frame.at(0x38u)));
    }

    // sqrt.s of 0x08B4A720's answer, then div.s f12, 1.0, that: both kill the vector's length.
    const float normal_length = std::sqrt(call_vector_length(rt, ctx, 0x08B4A720u, frame.at(0x78u)));
    call_scale(rt, ctx, 0x08B4A5E8u, frame.at(0x78u), 1.0f / normal_length);
    const float second_length = std::sqrt(call_vector_length(rt, ctx, 0x08B4A720u, frame.at(0x60u)));
    call_scale(rt, ctx, 0x08B4A5E8u, frame.at(0x60u), 1.0f / second_length);
    call3(rt, ctx, 0x08B4A9D0u, frame.at(0x84u), frame.at(0x60u), frame.at(0x78u));

    put_float(rt, frame.at(0x6Cu), float_at(rt, frame.at(0x84u)));
    put_float(rt, frame.at(0x70u), float_at(rt, frame.at(0x88u)));
    put_float(rt, frame.at(0x74u), float_at(rt, frame.at(0x8Cu)));
    const u32 slot = object + (index << 2) + (index << 5);   // index * 36
    const u32 out0 = slot + 0x640u;
    const u32 out1 = slot + 0x64Cu;

    const float third_length = std::sqrt(call_vector_length(rt, ctx, 0x08B4A720u, frame.at(0x6Cu)));
    call_scale(rt, ctx, 0x08B4A5E8u, frame.at(0x6Cu), 1.0f / third_length);
    put_float(rt, frame.at(0x18u), float_at(rt, frame.at(0x6Cu)));
    put_float(rt, frame.at(0x1Cu), float_at(rt, frame.at(0x70u)));
    put_float(rt, frame.at(0x20u), float_at(rt, frame.at(0x74u)));
    call_scale(rt, ctx, 0x08B4A5E8u, frame.at(0x18u), float_at(rt, object + 0x604u));

    put_float(rt, frame.at(0x24u), float_at(rt, frame.at(0x48u)));
    put_float(rt, frame.at(0x28u), float_at(rt, frame.at(0x4Cu)));
    put_float(rt, frame.at(0x2Cu), float_at(rt, frame.at(0x50u)));
    call3(rt, ctx, 0x08B4AA68u, frame.at(0x24u), frame.at(0x24u), frame.at(0x18u));
    put_float(rt, out0 + 4u, float_at(rt, frame.at(0x28u)));
    put_float(rt, out0, float_at(rt, frame.at(0x24u)));
    put_float(rt, out0 + 8u, float_at(rt, frame.at(0x2Cu)));

    put_float(rt, frame.at(0x00u), float_at(rt, frame.at(0x6Cu)));
    put_float(rt, frame.at(0x04u), float_at(rt, frame.at(0x70u)));
    put_float(rt, frame.at(0x08u), float_at(rt, frame.at(0x74u)));
    call_scale(rt, ctx, 0x08B4A5E8u, frame.at(0x00u), float_at(rt, object + 0x604u));

    put_float(rt, frame.at(0x0Cu), float_at(rt, frame.at(0x48u)));
    put_float(rt, frame.at(0x10u), float_at(rt, frame.at(0x4Cu)));
    put_float(rt, frame.at(0x14u), float_at(rt, frame.at(0x50u)));
    call3(rt, ctx, 0x08B4AA34u, frame.at(0x0Cu), frame.at(0x0Cu), frame.at(0x00u));
    put_float(rt, out1 + 4u, float_at(rt, frame.at(0x10u)));
    put_float(rt, out1, float_at(rt, frame.at(0x0Cu)));
    put_float(rt, out1 + 8u, float_at(rt, frame.at(0x14u)));
    put_float(rt, slot + 0x658u, float_at(rt, object + index * 40u + 0x58u));
    ctx.gpr[2] = object + index * 40u;
}

// 0x08B38E74 (context = a0): the parser behind the bracket syntax. 0x08B38938(context) reads one character (-1 at the
// end; tokens above 0xFF are code points, escapes map to 0..0xD): a leading '^' (0x5E) clears the flag stored at the new
// object's +0x14, a ']' (0x5D) as the first token reports 0x08CB55CC, and -1 reports 0x08CB55B0. Otherwise a 0x18-byte
// object is allocated (0x08B62344(0x18)): vtable 0x08CD93D8, +4 count 0, the 12-byte vector at +8 empty, +0x14 the flag.
// Each pass reads a token: '-' reads a second one ('[' (0x5D) pushes (previous, previous) and ('-', '-'), then finishes;
// -1 is an error; anything else pushes (previous, second) and continues), 0x5D finishes, -1 is an error and anything else
// pushes (previous, previous). A pair goes through 0x08C4F48C (insert at the vector's end) when the vector is full,
// otherwise in place at its +4 end pointer (a zero pointer becomes 8 without a store). The object replaces the one at
// context + 0x10 through its count (releasing the old one through virtual slot 4), its own count is raised and the
// function answers 0 (the epilogue returns v1). Both errors destroy the new object through slot 4 and answer
// 0x08B388D4's result (0xE).
void func_08B38E74(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[21] = context;   // s5

    const auto next_token = [&]() { return call_set(rt, ctx, 0x08B38938u, {context}); };
    const auto report = [&](u32 message) {
        const u32 answer = call_set(rt, ctx, 0x08B388D4u, {message});
        ctx.gpr[3] = answer;
        ctx.gpr[2] = answer;
    };
    // The 8-byte pair push of the vector at `vector`: the callee 0x08C4F48C inserts `pair` at the end pointer `end`
    // (growing the vector), otherwise the pair goes in at `end` and the end pointer advances.
    const auto push_pair = [&](u32 vector, u32 first, u32 second, u32 pair) {
        const u32 end = word(rt, vector + 4u);
        if (end == word(rt, vector + 8u)) {
            call_set(rt, ctx, 0x08C4F48Cu, {vector, end, pair});
            return;
        }
        if (end == 0u) {
            put(rt, vector + 4u, 8u);
            return;
        }
        put(rt, end + 4u, second);
        put(rt, end, first);
        put(rt, vector + 4u, word(rt, vector + 4u) + 8u);
    };
    const auto destroy_and_report = [&](u32 object) {
        call_virtual_slot(rt, ctx, object, 4u);
        report(0x08CB55B0u);
    };

    u32 current = next_token();
    if (current == 0xFFFFFFFFu) { report(0x08CB55B0u); return; }
    u32 flag = 1u;
    if (current == 0x5Eu) {
        current = next_token();
        flag = 0u;
        if (current == 0xFFFFFFFFu) { report(0x08CB55B0u); return; }
    }
    ctx.gpr[19] = flag;   // s3
    if (current == 0x5Du) { report(0x08CB55CCu); return; }

    const u32 object = call_set(rt, ctx, 0x08B62344u, {0x18u});
    const u32 vector = object + 8u;
    ctx.gpr[20] = object;   // s4
    ctx.gpr[18] = vector;   // s2
    put(rt, object, 0x08CD93D8u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    put8(rt, object + 0x14u, flag);
    if (current == 0xFFFFFFFFu) { destroy_and_report(object); return; }

    for (;;) {
        u32 character = next_token();
        ctx.gpr[16] = character;   // s0
        if (character == 0xFFFFFFFFu) { destroy_and_report(object); return; }
        if (character != 0x2Du) {
            put(rt, frame.at(0u), current);
            put(rt, frame.at(4u), current);
            push_pair(vector, current, current, frame.at(0u));
        } else {
            const u32 second = next_token();
            if (second == 0xFFFFFFFFu) { destroy_and_report(object); return; }
            if (second != 0x5Du) {
                put(rt, frame.at(8u), current);
                put(rt, frame.at(0x0Cu), second);
                push_pair(vector, current, second, frame.at(8u));
                character = next_token();
                ctx.gpr[16] = character;
            } else {
                put(rt, frame.at(0x18u), current);
                put(rt, frame.at(0x1Cu), current);
                push_pair(vector, current, current, frame.at(0x18u));
                put(rt, frame.at(0x10u), 0x2Du);
                put(rt, frame.at(0x14u), 0x2Du);
                push_pair(vector, 0x2Du, 0x2Du, frame.at(0x10u));
                break;
            }
        }
        if (character == 0x5Du) break;
        if (character == 0xFFFFFFFFu) { destroy_and_report(object); return; }
        current = character;
        ctx.gpr[17] = current;   // s1
    }

    // The context's +0xC pointer is replaced: the old object loses one count (its slot-4 destructor on the last one).
    const u32 holder = context + 0x0Cu;
    const u32 previous = word(rt, holder + 4u);
    if (previous == 0u) {
        put(rt, holder + 4u, object);
    } else {
        const u32 count = word(rt, previous + 4u) - 1u;
        put(rt, previous + 4u, count);
        if (count == 0u) call_virtual_slot(rt, ctx, previous, 4u);
        put(rt, holder + 4u, object);
    }
    ctx.gpr[3] = 0u;
    put(rt, object + 4u, word(rt, object + 4u) + 1u);
    ctx.gpr[2] = 0u;
}

// 0x08B5C4B0 (destination = a0, source = a1): fills the std::string at `destination` (word +0 = the empty rep's data at
// 0x08D774A4) from the names of `source`'s word(+0) object's +0x10 array. A null first name runs
// 0x08C74FAC(destination, 0, *(0x08D77498), 1, 0x2A) (one '*') instead. Otherwise, when the word at +4 exists, the five
// consecutive pairs of the array are compared with 0x08B35FD8(word i, word i+4) and, when none differs, the first name
// alone is assigned with 0x08C74DD8(destination, name, 0x08B35F60(name)). One difference reserves 0x80 bytes
// (0x08C75840), assigns the string *(*(0x08C95ED8)), appends '=' and the first name, then for i = 4, 8, 0xC, 0x10, 0x14
// appends ';', *(*(0x08C95ED8) + i), '=' and the array's i-th name (0x08C75AF8 with 0x08B35F60's length). A character is
// appended in place: the data's header holds the length at -0xC, the capacity at -8 and a flag at -4; 0x08C75840 grows
// it when the new length does not fit or the flag is positive, then the character goes at data + length, the length is
// raised, the flag cleared and the fill byte of 0x08CDBE28 written after it. v0 = destination.

// 0x08B26EB8 (nodes = a0, count = a1, limit = a2): builds the 16-byte nodes' link structure, merges the two smallest
// weights into a new node until only the last one is left (when the tree is deeper than `limit`, the sums are halved and
// the list rebuilt first), then stamps a code at +0xC of every node of the count-ordered list and answers the largest
// value on it (-1 when there is none). A node: +0 u32 key (a weight sum), +4 s16 value, +6 s16 link / left child,
// +8 s16, +0xA s16, +0xC u16 code, +0xE u16 count. 0x08B26D94(nodes, count) links the first `count` nonzero-key nodes
// and answers the one 0x08B26D0C inserted last; 0x08B26C84(node, value) initialises a node; 0x08B26E14(nodes, index,
// depth) answers the deepest depth below `index`.

} // namespace
} // namespace new_batch_main_457
} // namespace gt::game

#define MAIN457(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_457::name, gt::ReturnKind::kind)
MAIN457(0x088CD2FCu, func_088CD2FC, Word);
MAIN457(0x08B38E74u, func_08B38E74, Word);

// ---- from main-session batch 458 (draft 34ae26d03716e6a25a15f1eab4db32d2a5ff7cd6) ----
// Main-session batch 458: draft-only decompilations, written by hand as structured C from `tools.disasm` (and the
// recompiled reading aid for the two control-flow questions below). No gate run in this session: every body keeps the
// original's v0 on every exit path, every argument register a callee reads, the delay slot of a `jal` before the call,
// the frame size of the original's prologue and the float op order of the asm (div.s as a division, mul.s through
// `psp_mul`, `neg.s` as a sign flip before the division).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_458 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping v0 / v1 / f0 as the callee left them (a caller that reads v1 or passes f12 to the callee).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The callee-saved registers a body keeps its state in: the original restores them before it returns.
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

// 0x08B7E014 (a0 = the address of an errno word, a1 = the text, a2 = where the end pointer goes or null, a3 = the base):
// strtol's 64-bit core. It skips the characters the class-8 bit of the table at 0x08C96BD9 marks, takes one sign,
// resolves a base of 0 (a "0x" prefix, a leading '0', else 10) or 16, then accumulates digits while the 64-bit value
// stays under the limit: 0x7FFFFFFFFFFFFFFF, or 0x8000000000000000 after a '-'. The limit's cutoff comes from the 64/64
// divide helper 0x08B702B4 (v1:v0, kept in t4:t5) and the remainder from 0x08B708C4 (v0, kept at frame +0). v0:v1 is
// the value (negated for '-'); a text with a digit that does not fit stores 0x22 at *a0 and returns the limit pair.
// The base's high word is the sign extension of a3, except on the base-10 path of a zero base, which passes the
// caller's s5 through (the original has no instruction there to set it; kept as it is).
void func_08B7E014(Runtime &rt, AllegrexContext &ctx) {
    const u32 errno_out = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 end_out = ctx.gpr[6];
    const u32 base_arg = ctx.gpr[7];
    const u32 caller_s5 = ctx.gpr[21];
    constexpr u32 kClasses = 0x08C96BD9u;
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x40u);

    u32 cursor = text;
    s32 c = signed_byte(rt, cursor);
    while ((rt.memory().load8(static_cast<u32>(c) + kClasses) & 8u) != 0u) {
        cursor += 1u;
        c = signed_byte(rt, cursor);
    }
    u32 next = cursor + 1u;
    bool negative = false;
    if (c == 0x2D) {  // '-'
        c = signed_byte(rt, next);
        negative = true;
        next = cursor + 2u;
    } else if (c == 0x2B) {  // '+'
        c = signed_byte(rt, next);
        next = cursor + 2u;
    }

    u32 base = base_arg;
    u32 base_high = static_cast<u32>(static_cast<s32>(base_arg) >> 31);
    if (base_arg < 1u || base_arg == 16u) {
        bool prefixed = false;
        if (c == 0x30) {  // '0'
            const s32 after_zero = signed_byte(rt, next);
            if (after_zero == 0x78 || after_zero == 0x58) {  // 'x' / 'X'
                c = signed_byte(rt, next + 1u);
                base = 16u;
                base_high = 0u;
                next += 2u;
                prefixed = true;
            }
        }
        if (!prefixed) {
            if (base_arg != 0u) {
                base = base_arg;
                base_high = 0u;
            } else if (c == 0x30) {
                base = 8u;
                base_high = 0u;
            } else {
                base = 10u;
                base_high = caller_s5;
            }
        }
    }

    const u32 limit_low = negative ? 0u : 0xFFFFFFFFu;
    const u32 limit_high = negative ? 0x80000000u : 0x7FFFFFFFu;
    const GuestResult remainder = call_keep(rt, ctx, 0x08B708C4u, {limit_low, limit_high, base, base_high});
    const u32 cut_lim = remainder.v0;
    const GuestResult quotient = call_keep(rt, ctx, 0x08B702B4u, {limit_low, limit_high, base, base_high});
    const u32 cutoff_low = quotient.v0;
    const u32 cutoff_high = quotient.v1;

    const u64 base64 = (static_cast<u64>(base_high) << 32) | base;
    s32 state = 0;  // t1: 0 no digit yet, 1 a digit was taken, -1 overflowed
    u64 accumulator = 0u;
    for (;;) {
        const u32 classes = rt.memory().load8(static_cast<u32>(c) + kClasses);
        s32 digit;
        if ((classes & 4u) != 0u) {
            digit = c - 0x30;
        } else if ((classes & 3u) == 0u) {
            break;
        } else {
            digit = c - (((classes & 1u) != 0u) ? 0x37 : 0x57);
        }
        if (!(digit < static_cast<s32>(base))) break;

        bool too_big = false;
        if (state < 0) {
            too_big = true;
        } else if (cutoff_high < static_cast<u32>(accumulator >> 32)) {
            too_big = true;
        } else if (cutoff_high == static_cast<u32>(accumulator >> 32)) {
            too_big = cutoff_low < static_cast<u32>(accumulator) ||
                      (cutoff_low == static_cast<u32>(accumulator) &&
                       static_cast<s32>(cut_lim) < digit);
        }
        if (too_big) {
            state = -1;
        } else {
            accumulator = accumulator * base64 + static_cast<u64>(static_cast<s64>(digit));
            state = 1;
        }
        c = signed_byte(rt, next);
        next += 1u;
    }

    if (state < 0) {
        put(rt, errno_out, 0x22u);
        ctx.gpr[2] = negative ? 0u : 0xFFFFFFFFu;
        ctx.gpr[3] = negative ? 0x80000000u : 0x7FFFFFFFu;
    } else if (negative) {
        const u32 low = 0u - static_cast<u32>(accumulator);
        const u32 borrow = (0u < low) ? 1u : 0u;
        ctx.gpr[2] = low;
        ctx.gpr[3] = (0u - static_cast<u32>(accumulator >> 32)) - borrow;
    } else {
        ctx.gpr[2] = static_cast<u32>(accumulator);
        ctx.gpr[3] = static_cast<u32>(accumulator >> 32);
    }
    if (end_out != 0u) put(rt, end_out, state != 0 ? next - 1u : text);
}

// 0x08C53264 (a0 = a 3x3 matrix of floats at +0..+0x20, a1 = where the 3-float answer goes, a2 = 3 right-hand-side
// floats): solves the linear system, reading the matrix as column-major (element (row, col) at (col * 3 + row) * 4).
// For the first two columns it looks down the column for a value whose magnitude beats the diagonal's, swaps the rows
// when one does, and returns 0 when the column's best magnitude is zero (singular). For every row below the pivot,
// factor = -M[row][col] / M[col][col]: the row is advanced by factor times the pivot row over the three columns
// (0x08B4D650) and the right-hand side follows (b[row] += factor * b[col]). The answer is then back-substituted from the
// last row up into a1; v0 = 1.
} // namespace
} // namespace new_batch_main_458
} // namespace gt::game

#define MAIN458(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_458::name, gt::ReturnKind::kind)
MAIN458(0x08B7E014u, func_08B7E014, DoubleWord);

