// New batch, main session 927: the thirty drafts of batches 6 and 13 that got no comparable synthetic case in the gate
// (no input the generator made got past their first dereference), rewritten here as structured C read address by address
// from `tools.disasm`, with the input shapes they need in shapes_main927.txt. A delay slot runs before its branch or call,
// a callee-saved register is set where the asm sets it and put back by an RAII helper, the frame is the prologue's
// `addiu sp, sp, -N`, and v0 (with v1 / f0 where the code after a call reads them) ends as the asm leaves it on every path.
// No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_927 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

// A `jal`: afterwards v0 holds the callee's result, as the instruction after the call sees it.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same where the code after a call reads v1 or f0: those are the callee's (a callee that never writes v0 hands the
// caller's own v0 on, which `call_guest` starts it with).
GuestResult call_keeping(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                         std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, (object); lw v0, slot(v1); jalr v0`: at the jalr v1 holds the vtable and v0 the target.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v0, (object); lw a1, slot(v0); jalr a1`: at the jalr v0 holds the vtable and a1 the target.
GuestResult call_virtual_in_a1(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                               std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[2] = table;
    ctx.gpr[5] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 sign_extend8(u32 value) { return static_cast<s8>(value & 0xFFu); }

// Saves the caller's callee-saved registers selected by `mask` (bit n = s_n) and restores them on scope exit.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, u32 mask) : ctx_(ctx), mask_(mask) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i)
            if (mask_ & (1u << i)) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 mask_;
    u32 saved_[8];
};

// The same for one float register (f20 and up are callee-saved).
class SavedFloat {
public:
    SavedFloat(AllegrexContext &ctx, unsigned reg) : ctx_(ctx), reg_(reg), value_(ctx.fpr[reg]) {}
    ~SavedFloat() { ctx_.fpr[reg_] = value_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned reg_;
    float value_;
};

// 0x08A94B90 (a0 = a container, a1 = a byte offset, a2 = a pointer to an object): v0 = the object's virtual getter slot
// 0x3C (assert 0x08CB211C when it is null) written as a byte at word(a0 + 0x14) + a1.

// 0x08AC0388 (a0 = an object): two virtual calls (slots 0x0C and 0x10), 0x08B15B10(object->+8, object + 0x10, -1), then a
// tail call through the member at +8's vtable slot 8 (v0 = that vtable, as the asm has it at the jr).

// 0x08B0DA60: walks the global list at 0x08D7734C, asking each node's object at +4 for its vtable slot 0x3C; the first
// null answer gives 0, the end of the list (or an empty list) gives 1.

// 0x08B0E560 (a0 = an object, a1 = another object): 0x08B34888(object + 4), other->+0x58 = object,
// 0x08B1FBEC(object + 0xF8, other + 0x5C), object->+0xA4 = 0, then 0x08B34B24(object + 4) as a tail call.

// 0x08B173EC (a0 = an object): 0x08B28C44(object + 0x18D4) and, while the byte at +0x19DC stays non-zero,
// 0x08B17240(object) and 0x08B28C74(object + 0x1900); v0 = that byte on the way out.

// 0x08C1FF18: the object's vtable slot 0x58 (taken through a1) gives two words for +0x18 / +0x1C.
void store_pair_from_virtual_a1(Runtime &rt, AllegrexContext &ctx, u32 message, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const GuestResult result = call_virtual_in_a1(rt, ctx, object, slot, {object});
    put(rt, self + 0x18u, result.v0);
    put(rt, self + 0x1Cu, result.v1);
}

// 0x08C4B078 (a0 = destination, a1 = source, a2 = a base address): copies the 0x70-byte block at a2 to a0, a0 + 0x70, ...
// until a block would start at a1 (so a1 == a0 copies nothing). v0 is the word at a2 + 0x60 (the last `lw v0`).

// 0x08C750C0 (a0 = a pointer to a buffer pointer, a1 = an end pointer, a2 = a signed byte): 0x08C74FAC(object, end - base,
// 0, 1, the byte sign-extended in t0), then -1 before the buffer's new base and the new end in v0.

// 0x088183D4 (a0 = an object, a1..t3 = a description of a call, the caller's seventh argument a pointer to a source): the
// description is built on the frame and 0x08B7C830 copies 0x80 bytes from *source into frame + 0x14; 0x08818168(object,
// frame) reports it.

// 0x0885EC98 (a0 = a holder, a1 = an argument): 0x088DA0BC(object at *a0's +0x5AC), 0x088DE700(that, a1) and, when it
// answers an object, 0x088A40B0(it); then 0x088DA57C(object, a1) as a tail call.

// 0x088D2C30 (a0 = an object, a1 = an argument): the object's +0x14C member answers its vtable slot 0x2C; when that is
// non-null, its own slot 0x18(that, a1) answers the result (0 otherwise).

// 0x088FE308 (a0 = an object): 0x08B344E0(object + 0x10), byte +0xB = 0, 0x0896275C(object->+0x10),
// 0x08B36018(object->+0x44, 0, 0x20), then 0x08B3457C(object + 0x10) as a tail call.

// 0x089C6A58 (a0 = an object): installs the vtable 0x08CCD338, destroys the member at +0x240 through its first vtable
// word (unless it is null or object + 0x4D0), 0x08B22AF0(object + 0x208), then 0x08978B04(object) as a tail call.

// 0x08A13AD8 (a0 = an object, f12 = a value): 0x08B34888(object + 0x10) with f12 kept in f20, then, when the byte at
// +0x1F6 is non-zero, 0x08ACD1F8(object + 0x240) with the f20 scale; then 0x08B34B24(object + 0x10) as a tail call.

// 0x08A35894 (a0 = an object): installs the vtable 0x08CCE588 (in the first call's delay slot), 0x08A35114(object), closes
// the three members at +0x1C / +0x18 / +0x14, 0x08A780B0(object), then 0x08A5BC54(object, 0x28, 4) as a tail call.

// 0x08A64198 (a0 = an argument): 0x08A61C18(scope) gives an object (assert 0x08CB02D0 when null),
// 0x08A640EC(object, a0), then the scope is released (0x08A5B9EC).

// 0x08AAD860 (a0 = a base address): 0x08AAD7A0(); for 0x800 blocks from base + 0x7FF0 down, 0x08A5B9EC(block + 0xC) and
// 0x08A69D68(block + 8). A null base answers 0x8000 (the `ori v0` in the branch's delay slot).

// 0x08AC2D10 (a0 = a block): when the word at +0 is negative 0x08AC2CDC(object) runs first; 0x08C7A850(object + 0xC) is
// stored at +0, +8 is cleared, and a negative answer also stores -1 at +4, answers 0 and clears the byte at +0xC.

// 0x08AF1068 (a0 = a pair of words, a1 = an argument, a2 = a mode byte): a non-zero mode converts the pair with
// 0x08C3EACC(frame + 4, frame, a1, a1), a zero mode with 0x08C3EB78(pair's first, pair's second, a1).

// 0x08B2DF58: 0x08C7B008(frame) then 0x08C7B010(frame + 8, frame); either failure answers v0 = v1 = -1, success runs
// 0x08B2DE94(frame + 8).

// 0x08B340D0: a counter at 0x08D69274: while it is positive, the block (0x08CB54FC, 0x02415822, &local, 4, 0, 0) is
// finished by 0x08C7A820 and the counter's value is released by 0x08C7A9C0, then the counter is cleared. s0 is only the
// relocated lui half of the counter and is put back as the asm puts it back.

// 0x08C15DB8 (a0 = this): constructor - vtable word 0x08CD04B0, field +0x14 cleared, two members set up (0x08B28BE0 at
// +0xD8 and at +0xAC), 0x08A1A9A0(+0x18), 0x08A2A4B0(object), then 0x08A5BC54(object, 0x1B0, 4) as a tail call.

// 0x08C4AD04 (a0 = source, a1 = end, a2 = destination): copies records of 0x70 bytes from [a0, a1) to a2 and answers the end
// of the copy; a null destination only advances. v0 = the destination after the last record.

// An adjustor call: 0x08C5477C(self + the vtable's -0xC word, 0xA) answers a value that 0x08B5FB4C(self, a1, a2, value) gets
// as its fourth argument (a tail call).
void adjusted_tail(Runtime &rt, AllegrexContext &ctx, u32 tail_target) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    u32 adjusted;
    {
        SavedRegisters saved(ctx, 7u);  // s0, s1, s2
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[18] = third;
        ctx.gpr[17] = second;
        ctx.gpr[16] = self;
        adjusted = call(rt, ctx, 0x08C5477Cu, {self + word(rt, word(rt, self) - 0xCu), 0x0000000Au});
    }
    tail_call(ctx, tail_target, {self, second, third, adjusted});
}

// A call through a {word, byte} pair: the pair at a1 is copied into a local (word at +0, byte at +4) and the target gets
// (a0, &local, a2, a3 sign-extended to a byte). Afterwards the callee's v1 low byte lands at local + 4 and is read back as the
// word starting there (the rest of those four bytes is the frame's stale content, as in the original), s0 keeps v0, and
// v0 = s0 / v1 = that word.
void call_through_pair(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = static_cast<u32>(sign_extend8(ctx.gpr[7]));
    SavedRegisters saved(ctx, 3u);  // s0, s1
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[7] = fourth;
    const u32 local = frame.at(8u);
    rt.memory().store8(frame.at(0xCu), rt.memory().load8(pair + 4u));
    put(rt, local, word(rt, pair));
    const GuestResult result = call_keeping(rt, ctx, target, {self, local, third, fourth});
    ctx.gpr[16] = result.v0;                 // s0
    put(rt, frame.at(0x14u), result.v1);     // the callee's v1
    rt.memory().store8(frame.at(4u), rt.memory().load8(frame.at(0x14u)));
    ctx.gpr[3] = word(rt, frame.at(4u));
    ctx.gpr[2] = ctx.gpr[16];
}
void func_08C670F8(Runtime &rt, AllegrexContext &ctx) { call_through_pair(rt, ctx, 0x08C66DACu); }
void func_08C67EE0(Runtime &rt, AllegrexContext &ctx) { call_through_pair(rt, ctx, 0x08C67BD8u); }

// 0x0880BAD8 (a0 = object, a1 = a slot, a2 = a slot, f12 = a scale): 0x08B344E0 locks the object, 0x08869BB4(self + 0x30,
// the words at a1 and a2) gets the scale as f12, and 0x08B3457C unlocks it (a tail call). f20 carries the scale over the
// calls and is put back before the jump, as the asm does.

// 0x08829D98 (a0 unused beyond three, a1/a2 unused): 0x088297A8(scope) fills a local smart pointer; the object it holds is
// 0x088294D0's argument (assert 0x08C9A2F8 when null), the scope is released (0x08A5B9EC), and the answer goes through
// 0x0885EDF8 and then 0x088E0C50.
void slot_conversion(Runtime &rt, AllegrexContext &ctx, u32 convert, u32 finish) {
    SavedRegisters saved(ctx, 1u);  // s0
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088297A8u, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 found = call(rt, ctx, 0x088294D0u, {object});
    ctx.gpr[16] = found;
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    const u32 converted = call(rt, ctx, convert, {found});
    call(rt, ctx, finish, {converted});
}

} // namespace
} // namespace new_batch_main_927
} // namespace gt::game

#define NEW927(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_927::name, gt::ReturnKind::kind)
NEW927(0x08C670F8u, func_08C670F8, DoubleWord);
NEW927(0x08C67EE0u, func_08C67EE0, DoubleWord);
