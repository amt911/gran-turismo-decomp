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
