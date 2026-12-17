// New batch (main-session 549): 22 functions drafted from tools.disasm, structured C by hand.
// Three shapes repeat here: the "convert a member's value" pair (08849A7C / 08849E5C / 08849F6C), the
// "three halfwords" setter family (0884AD3C / 0884AE4C / 0884AF5C) and the "flag or factor" family
// (08981120 / 0898BF40 / 0898EF54). Shapes for the synthetic generator are in
// /tmp/claude-1000/shapes_main549.txt (the gate runs them; two routes may hang on a count/terminator read
// from an unshapeable second-level word: 0885CF00 and 08AA97D4).
// Unverified: no gate was run on this draft (draft-only session).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_549 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest direct call with the argument registers set as the original sets them before the `jal` (a0-a3, t0-t3 in
// order): what the callee does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// A guest direct call whose f0 the original reads afterwards (or that takes float arguments).
GuestResult call_set_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                           std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The callee-saved registers (s0-s7): a function that sets them leaves the caller's values back on return.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
};

// The callee-saved float registers (f20-f31).
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float fpr_[12];
};

u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// ---------------------------------------------------------------------------------------------------------------
// 0x08849A7C / 0x08849E5C / 0x08849F6C (a0 = an output object, a1 = passed on, a2 = a count, a3 = a pointer to a
// member): a temporary pair (0x08847008, converted by 0x08846E50, released by 0x08A5B9EC, on the frame at sp + 8 for
// a count above zero and sp + 4 otherwise) is built. Above zero the member's virtual +0x3C answer goes through
// `first` as (converted, answer) — for 0x08849F6C as (converted, answer != 0) — with the member still in a2; at or
// below zero the converted value goes through `second`, whose answer is offered to 0x08A85B1C(sp, answer) and then
// released (a0 itself when it is the local). v0 = the last call's answer.
void convert_member_value(Runtime &rt, AllegrexContext &ctx, u32 first_target, u32 second_target, bool as_flag) {
    const u32 output = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 member_holder = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[17] = output;        // s1, only read on the "at or below zero" path
    ctx.gpr[18] = member_holder; // s2
    if (count > 0) {
        const u32 slot = frame.at(8u);
        ctx.gpr[19] = slot;  // s3
        call_set(rt, ctx, 0x08847008u, {slot, ctx.gpr[5]});
        const u32 local = word(rt, slot);
        ctx.gpr[16] = local;  // s0
        if (local == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
        const u32 converted = call_set(rt, ctx, 0x08846E50u, {local});
        ctx.gpr[17] = converted;  // s1 takes the converted value
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
        const u32 member = word(rt, ctx.gpr[18]);
        ctx.gpr[16] = member;
        if (member == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, member) + 0x3Cu), {member});
        if (as_flag) {
            call_set(rt, ctx, first_target, {converted, value != 0u ? 1u : 0u, member});
        } else {
            call_set(rt, ctx, first_target, {converted, value, member});
        }
        return;
    }
    const u32 slot = frame.at(4u);
    ctx.gpr[18] = slot;  // s2 = sp + 4
    call_set(rt, ctx, 0x08847008u, {slot, ctx.gpr[5]});
    const u32 local = word(rt, slot);
    ctx.gpr[16] = local;
    if (local == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 converted = call_set(rt, ctx, 0x08846E50u, {local});
    ctx.gpr[16] = converted;  // s0 = the converted value
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 value = call_set(rt, ctx, second_target, {converted});
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
    if (output != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// ---------------------------------------------------------------------------------------------------------------
// 0x0884AD3C / 0x0884AE4C / 0x0884AF5C (a0 = an output object, a1 = passed on, a2 = a count, a3 = a pointer to a
// member): the same temporary pair on sp + 4 (0x08847008, 0x08846E50, 0x08A5B9EC) and the converted value split by
// 0x088D5D54 into the three halfwords at sp + 8, +0xA, +0xC. Above zero the member's (word(a3)) virtual +0x3C answer
// replaces one of them — `slot` picks which, a1 / a2 / a3 too — and all three go to 0x088D5AC8 with the converted
// value; at or below zero the halfword at `slot` goes to 0x08A85B1C(sp, halfword), the result is assigned to a0 and
// the local released. v0 = the last call's answer.
void set_three_halves(Runtime &rt, AllegrexContext &ctx, unsigned slot) {
    const u32 output = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    const u32 member_holder = ctx.gpr[7];
    u32 converted = 0u;
    u32 arguments[3]{};
    bool forward = false;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x30u);
        const u32 temporary = frame.at(4u);
        ctx.gpr[19] = temporary;     // s3
        ctx.gpr[20] = member_holder; // s4
        ctx.gpr[21] = output;        // s5
        ctx.gpr[18] = static_cast<u32>(mode);  // s2
        call_set(rt, ctx, 0x08847008u, {temporary, ctx.gpr[5]});
        const u32 local = word(rt, temporary);
        ctx.gpr[16] = local;  // s0
        if (local == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
        converted = call_set(rt, ctx, 0x08846E50u, {local});
        ctx.gpr[17] = converted;  // s1
        call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        call_set(rt, ctx, 0x088D5D54u, {converted, frame.at(8u), frame.at(0x0Au), frame.at(0x0Cu)});
        u32 halves[3] = {half_at(rt, frame.at(8u)), half_at(rt, frame.at(0x0Au)), half_at(rt, frame.at(0x0Cu))};
        if (mode > 0) {
            const u32 member = word(rt, member_holder);
            ctx.gpr[16] = member;
            if (member == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
            const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, member) + 0x3Cu), {member}) & 0xFFFFu;
            for (unsigned i = 0; i < 3u; ++i) arguments[i] = halves[i];
            put16(rt, frame.at(8u) + slot * 2u, answer);  // the store sits in the jal's delay slot
            arguments[slot] = answer;
            forward = true;
        } else {
            call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), halves[slot]});
            if (output != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        }
    }
    if (forward) tail_call(ctx, 0x088D5AC8u, {converted, arguments[0], arguments[1], arguments[2]});
}


// ---------------------------------------------------------------------------------------------------------------
// 0x0885CF00 (a0 = a holder of one object): walks the records of the object at word(a0) (count at +4, records at
// word(owner), stride 0x188) and, for a record whose bytes +0x16 is set and +0x17 is clear, builds a name
// (0x08B37640(sp, 0x08C9F57C, index)) for a zero byte at +4 and hands it to 0x0885D480; when the lookup
// 0x08862150(word(a0 + 4), index) answers nothing, 0x0885D5E0 finishes the record. Then the holder is rebuilt: the
// answer of 0x088622CC is kept and the object's word +0x10 goes to 0x0885E6E0 with a zero. v0 = that answer.

// ---------------------------------------------------------------------------------------------------------------
// 0x0887B0DC (a0 = this): releases the member at +4 through its virtual +0x18 and then +4 (a member that became the
// zero is only stored as the zero), then the object at +0 through its virtual +0x6C and +4 the same way. When bit 30
// of the word +0x24 is clear v0 = 0; otherwise the `count` (word +0xC, signed) entries at this + 0x2C (stride 0x38)
// are released with 0x0887B060, then bit 30 is cleared and v0 = the words at +0x10 / +0x14 = +0xC / +0x14 = 0 case's
// cleared flag word.

// ---------------------------------------------------------------------------------------------------------------
// 0x088E57CC (a0 = this): twice, the child object at word(this + 4) - when it has its byte +0x521 set - gets word
// +0x50C cleared and, if its word +0x508 is 1, waits (0x08B2E2B8(0x1F4) while it stays 1) before its virtual +0xC
// runs; then 0x088EEEB0(word(child + 0x118)) feeds 0x088ECB14(child, answer), 0x088ED6F4(child, 0),
// 0x08B08D54(word(child + 0xA8)) with word +0x530 and byte +0x525 cleared, 0x08B08D84 and 0x08B09040 on
// word(child + 0xA8), and byte +0x521 is cleared. Ends with 0x08B09918(0x08B0979C()) as a tail call.

// ---------------------------------------------------------------------------------------------------------------
// 0x0892052C (a0 = this): on the first use the block 0x08CF2890 gets the float 0x08CF2898 = 1.0473... when
// 0x08B6441C(0x08CF2890) says so (closed by 0x08B64494). Then the object 0x089260EC(word(this + 8)) is asked twice
// through its virtual +8 (a1 = 8, then a1 = 0x10): each nonzero answer sets f22 to 0x08CF2898 (the second one
// negated). Its virtual +0x10 gives f21 = f0 (f20 = -0x08CF2898), its virtual +0x14 gives f15. Ends with 0x089202A0
// as a tail call, f12 = f21, f13 = f20, f14 = f22.

// ---------------------------------------------------------------------------------------------------------------
// 0x089377C4 (a0 = a builder, a1 = a name or 0): the name (0x08CA21A8 when a1 is zero) and 0x08CA221C are appended to
// the builder's text (this + 0xC) and the size word +4 starts at zero, then 0x0893769C(this, index) is summed over
// 0x2C indexes (each sum stored). If the byte at 0x08CDDEF0 is not ',' that byte is the first argument of a repeated
// 0x08937574(this, byte) while each following byte from 0x08CDDEF1 is not ','; then those of 0x08937460, 0x08937098
// and 0x089371B0 are added. v0 = the accumulated size.

// ---------------------------------------------------------------------------------------------------------------
// 0x08969770 (a0 = a stack object, a1 = passed on, a2 = a kind, a3 = a source): 0x08969244(sp, a1, a2, a3) fills the
// stack word at sp. Kind 2: the objects at sp+4 and sp+8 are built (0x089AB370(sp+4, a3), 0x08A0FD80(sp+8, a3+4)) and
// the object at sp gets both as the virtual +0x1C4's two arguments; kind 1: only sp+8 is built (0x08A0FD80(sp+8, a3))
// and the virtual gets (object, 0, word(sp+8)); any other kind does nothing else. Every temporary is released
// (sp+8, sp+4, then sp); a zero object panics with 0x08CA2880. v0 = the last release's answer.

// ---------------------------------------------------------------------------------------------------------------
// The "flag or factor" family (0x08981120, 0x0898BF40, 0x0898EF54): a0 = the output object, a2 > 0 selects "set":
// the finder fills sp and the object at word(a3) answers its virtual +0x3C; the object found at sp gets 1.0f in its
// float `field` when that answer is zero (0.0f otherwise). a2 <= 0 selects "get": the found object's `field` becomes
// the flag (field <= 0.0f) assigned to a0 (the local at sp+8 is released, then the finder's object). (finder,
// message, second message, field offset).
void flag_or_factor(Runtime &rt, AllegrexContext &ctx, u32 finder, u32 message, u32 second_message, u32 field) {
    const u32 output = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    const u32 source = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = output;        // s1
    ctx.gpr[16] = source;        // s0
    ctx.gpr[18] = frame.at(4u);  // s2
    if (mode <= 0) {
        call_set(rt, ctx, finder, {frame.at(4u)});
        const u32 found = word(rt, frame.at(4u));
        ctx.gpr[16] = found;  // s0
        if (found == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
        const float value = float_at(rt, found + field);
        const u32 temporary = frame.at(8u);
        ctx.gpr[16] = temporary;  // s0 = sp + 8
        call_set(rt, ctx, 0x08A85B1Cu, {temporary, value <= 0.0f ? 1u : 0u});
        if (output != temporary) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, temporary)});
        call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        return;
    }
    call_set(rt, ctx, finder, {frame.at(0u)});
    const u32 found = word(rt, frame.at(0u));
    ctx.gpr[17] = found;  // s1 takes the found object (the original overwrites the output)
    if (found == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 target = word(rt, source);
    ctx.gpr[16] = target;  // s0
    if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {second_message});
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, target) + 0x3Cu), {target});
    put_float(rt, found + field, answer == 0u ? 1.0f : 0.0f);
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08A43288 (a0 = this, a1 = passed on, a2 = passed on): 0x08A431F8(sp + 4) answers an object whose word +0x44 takes
// 0x08B855E0(object + 0x44, a2); 0x08B88F44(sp + 0x10, a1) and 0x08A40C24(sp + 0x14, sp + 4) build two temporaries, and
// 0x08C1C1A8(this + 0x2C, sp + 0x10) answers v0 / v1: v1 goes to sp + 0x24 and its low byte to sp + 0xC, v0 to sp + 8
// and to sp + 0x20 (the store in the jal's delay slot). sp + 0x14 is released (0x08A5B9EC), sp + 0x10 as a shared block
// (0x08B60804 count, 0x08B8542C at zero) and sp + 4 through 0x08A5B9EC. v0 = that last release's answer.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 sink) {
    const u32 data = word(rt, slot);
    const u32 holder = data - 0xCu;
    if (holder == 0x08D74FD0u) return;
    const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = holder;
    ctx.gpr[5] = sink;
    if (static_cast<s32>(references) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {holder, sink});
}


// ---------------------------------------------------------------------------------------------------------------
// 0x08AA97D4 (a0 = this): every node of the intrusive list at this + 0x14 (the end sentinel is this + 0xC, the next
// node comes from 0x08B5F100) has its object at node + 0x14 dispatched through the vtable's second function, and the
// node released. Then both lists (this + 8 ... 0x18 and this + 0x20 ... 0x34) are reset to empty, and the block at
// this + 0x38 is handed to 0x08C2FBF8(sp, begin, middle) with its buffer (sp + 4 ... sp + 0xC, element size 4) freed
// through 0x08A5BC54 - inside that call v0 = the element count, otherwise v0 = 0.

// ---------------------------------------------------------------------------------------------------------------
// 0x08AC3A98 (a0 = this, a1 = an output string, a2 = a length limit): when word(this + 0xC98) is negative and
// 0x08AC391C(self) answers nothing, v0 = 0. Otherwise, under the lock at this + 0xB68, 0x08AC39B0(this + 0x9DC, the
// index, sp, 0x100) reads a name into the stack (zero answer: unlock and v0 = 0); a name of 5 bytes or more whose last
// 4 bytes are 0x08CB46FC and whose length plus the length of the text at this + 0xC12 stays below a2 is appended to a1
// (0x08B7BB6C(output, text), then the stack text). Unlocks and answers 1 when it appended, 0 otherwise.
void func_08AC3A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const s32 limit = static_cast<s32>(ctx.gpr[6]);
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x120u);
    ctx.gpr[20] = output;                   // s4
    ctx.gpr[19] = static_cast<u32>(limit);  // s3
    ctx.gpr[18] = self + 0xB68u;            // s2
    ctx.gpr[17] = self + 0x9DCu;            // s1
    ctx.gpr[16] = self;                     // s0
    u32 result = 0u;
    if (static_cast<s32>(word(rt, self + 0xC98u)) < 0) {
        if (call_set(rt, ctx, 0x08AC391Cu, {self}) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
    call_set(rt, ctx, 0x08B344E0u, {self + 0xB68u});
    if (call_set(rt, ctx, 0x08AC39B0u, {self + 0x9DCu, word(rt, self + 0xC98u), frame.at(0u), 0x100u}) == 0u) {
        call_set(rt, ctx, 0x08B3457Cu, {self + 0xB68u});
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 length = call_set(rt, ctx, 0x08B35F60u, {frame.at(0u)});
    ctx.gpr[17] = length;  // s1 = the name's length
    if (static_cast<s32>(length) >= 5) {
        if (call_set(rt, ctx, 0x08B7B8C4u, {frame.at(0u) + length - 4u, 0x08CB46FCu}) == 0u) {
            const u32 text = self + 0xC12u;
            const u32 whole = length + call_set(rt, ctx, 0x08B35F60u, {text});
            if (static_cast<s32>(whole) < limit) {
                call_set(rt, ctx, 0x08B7BB6Cu, {output, text});  // a2 is not set by the original here
                call_set(rt, ctx, 0x08B7B9ACu, {output, frame.at(0u)});
                result = 1u;
            }
        }
    }
    call_set(rt, ctx, 0x08B3457Cu, {self + 0xB68u});
    ctx.gpr[2] = result;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08AEB3BC: the game-state block 0x08D41AD0, when its first word is set: 0x08AE94DC(), its word +0x8C (signed)
// entries at +0x3C (stride 0x28) released with 0x08AEBCB8 and word +0x90 cleared; then, when the word +0x468 is set
// 0x08AECD60 runs first, when +0x498 is set 0x08AEC1A4, before 0x08AEFF5C, 0x08AEE490 and 0x08B82FFC, the block's
// +0x10 (0x08C7AA38), the handle at +0xC closed (0x08C7A9E0) and the whole block zeroed with 0x08B36018(base, 0, 0x568).
// v0 = 0 on the early exit, else 0x08B36018's answer.

// ---------------------------------------------------------------------------------------------------------------
// 0x08AEE490: with the block 0x08D41AD0's word +0x4DC set, its handle +0x4EC (through 0x08C7AA08 / 0x08C7A9D8 /
// 0x08C7AAA0, with word +0x4E8 cleared), then +0x4FC, +0x4F8, +0x4F4 and +0x4F0 (0x08C7A9C8 / 0x08C7A9E0) are closed
// when they are not negative. The last one, +0x500, is handed to 0x08AD85C8 when nonzero. Finally the 8 words at +0x514
// are cleared and v0 = the block + 0x514; the early exit answers the untouched `lui` half 0x08D40000.

// ---------------------------------------------------------------------------------------------------------------
// 0x08BAD7F0 (a0 = this): the two vtable words 0x08CC2460 (at +0) and 0x08CC2590 / 0x08CC26B4 (at +0x3698), then the 4
// objects at this + 0x375C (stride -0x14) and the 4 at this + 0x3698 + 0x6C (stride -0x1C) are destroyed through their
// first virtual (the range guards never fire, so both loops always run 4 times). The block's own words become
// 0x08CBF428 / 0x08CC16A0, 0x0889E9F4(this + 4) runs and the vtable at +0 becomes 0x08CC24F0, which v0 answers.

// ---------------------------------------------------------------------------------------------------------------
// 0x08BEAE1C (a0 = this, a1 = the output string, a2 = a pointer to the object, t0 = a source object): two scales come
// from 0x08AA2898(t0) (f21) and 0x08AA2898(t0 + 4) (f20). The object at word(a2) goes to the member described by the
// pair at this + 0x14 / +0x18 (bit 0 of the second word selects a virtual whose slot is at word(object + (pair >> 1))
// + the first word), and its answer feeds the pair at this + 0x1C / +0x20 the same way, called with f12 = f21 and
// f13 = f20. Its answer becomes a string (0x08B8C564(sp, answer)) assigned to a1, and the temporary released.
// v0 = that release's answer.

} // namespace
} // namespace new_batch_main_549
} // namespace gt::game

#define NEW549(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_549::name, gt::ReturnKind::kind)
NEW549(0x08AC3A98u, func_08AC3A98, Word);
