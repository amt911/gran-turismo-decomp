// New batch main 526: thirty small functions (104-108 bytes) written by hand from `tools.disasm` as structured C.
// Delay slots run before the branch or call they belong to (a `bnel`'s only when taken). `v0` (or `f0` for the float
// one) ends as the asm leaves it on every exit path, including early returns; the callee-saved registers the original
// keeps values in are set where the asm sets them (a callee may read them) and put back at the end. Guest memory goes
// through word()/put()/rt.memory(), guest calls through call()/call_indirect()/tail_call(). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_526 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A byte passed as an argument sign-extended into its 32-bit register (`seb`).
u32 sign_extended_byte(u32 value) { return static_cast<u32>(static_cast<std::int8_t>(value)); }

// wsbw: the bytes of a word reversed (these records are big-endian).
u32 swapped(u32 value) { return __builtin_bswap32(value); }

// s0-s3 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 4u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 4u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[4];
};

// 0x089DA558 (a0 = this, a1 = index): the byte at +0x8C set lets the virtual at vtable +0x1C8 correct the index
// (answer - index - 1); the virtual at vtable +0x1D0(this, index) names an object whose float at +0x14 is the answer,
// in f0. The second slot is loaded in the `beqz`'s delay slot, so it is always read.

// 0x08A2703C (a0 = this): the callback at +0x30, when present, runs with a0 = this; the member at +0x30 is locked
// (0x08B344E0), the answer's low byte goes to +0x2D (in the `beqz` delay slot, so always), a nonzero answer arms the
// timer 0x000F4240 at +0x34, the byte +0x2C becomes 1 and 0x08B3457C(this) finishes as a tail call.

// 0x08A3DB74 (a0 = this): the vtable 0x08CD13B0 is stored and the word at +0x14 goes through 0x08A3D718; the member at
// +0x18 (this + 0x14's owned pointer), when present, is released through the first virtual of its vtable with a1 = the
// word at +0x14, both words cleared, and 0x08A780B0(this) finishes as a tail call.

// 0x08A562F0 (a0 = an answer object, a1 = holder): the holder's object at +0x14, or 0x08CAF798 when there is none, gets
// the virtual at vtable +0x128 with (answer, object, holder). v0 = a0.

// 0x08A60FB0 (a0 = this, a1 = a holder): a smart pointer is filled from 0x08A60D90(sp, holder) (null is an error,
// 0x08CB01D8), the object is looked up (0x08A60BF4) and, unless it is `self`, released (0x08A5BAD8(self, its word)); the
// temporary is released (0x08A5B9EC(sp)). v0 = that last release's result.

// 0x08AEEE50 (a0 = this, a1 = a count, a2 = a value): 0x08AEEEF4(this, count, value) sets the scene, then the
// seven-argument 0x08AEED10(this, 1, count, value, 0, 0, 0) and 0x08AEEFD4(this, 1) finish. v0 = the last call's result.

// 0x08AF0910 (a0 = a value): every entry of the table at 0x08D41AD0 (count at +0x544) takes the value
// (0x08AF07C8(index, value)). v0 = the table address when there is nothing to do, else the last count test (0).

// 0x08AF4294 (a0 = an object, a1 = holder): the holder's object (word at +4, else the word at +8) runs its virtual at
// vtable + 8 with (self, object); without one, a record is built (0x08B4E648(sp, 0)) and applied (0x08B4E734(self,
// record)). v0 = self.
void func_08AF4294(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    ctx.gpr[16] = self;
    u32 object = word(rt, holder + 4u);
    if (object == 0u) object = word(rt, holder + 8u);
    if (object != 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {self, object});
    } else {
        call(rt, ctx, 0x08B4E648u, {frame.at(0u), 0u});
        call(rt, ctx, 0x08B4E734u, {self, frame.at(0u)});
    }
    ctx.gpr[2] = self;
}

// 0x08B174D4: the table 0x08D6112C is prepared (0x08B1728C) and the two globals 0x08D62B40 and 0x08D62B3C are released
// (0x08B1B99C) and cleared when present. v0 ends as the last value loaded (0) or as the second release's result.

// 0x08B319FC: an import status (0x08C7AEF0(sp)) maps to 0 (anything but 0x80410B08 on failure), 3 (0x80410B08) or from
// the word it filled: 1, 2, 4 for other nonzero values, 0 for zero.

// 0x08B6594C (a0 = an answer, a1 = an object, a2 = a value): the member at object + 0x6C is set up
// (0x08B5C450(answer, member)), takes the value (0x08B5D1E0(member, value)), the object is flagged
// (0x08B6534C(object, 1)). v0 = a0.

// 0x08B89238 (a0 = first, a1 = end, a2 = destination): the same walk as the 36-byte record copies over 32-byte elements,
// where each copied element also takes the word at +0x10 verbatim. v0 ends as the advanced destination.

// 0x08C66D44 and 0x08C6843C (a0 = this, a1 = a five-byte record, a2 = third, a3 = a signed byte, t0 and t1 swapped into
// t2/t3): the record {word at a1, byte at a1 + 4} is copied to the stack and handed to the callee as (this, copy, a2,
// sext(a3), fifth, t1, t0, t1), fifth being 0x4C for 0x08C66D44 and 0 otherwise. Afterwards the callee's v1 goes to
// sp + 0x14, its low byte to sp + 4, and v0/v1 are the result and the word at sp + 4 (the low byte written over the
// three bytes already there).
void struct_copy_call(Runtime &rt, AllegrexContext &ctx, u32 callee, u32 fifth) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = sign_extended_byte(ctx.gpr[7]);
    const u32 sixth = ctx.gpr[9];
    ctx.gpr[16] = self;
    put(rt, frame.at(8u), word(rt, record));
    rt.memory().store8(frame.at(0xCu), rt.memory().load8(record + 4u));
    const GuestResult result = call_guest(rt, ctx, callee,
                                          {self, frame.at(8u), third, fourth, fifth, sixth, ctx.gpr[8], ctx.gpr[9]}, {});
    ctx.gpr[2] = result.v0;
    put(rt, frame.at(0x14u), result.v1);
    rt.memory().store8(frame.at(4u), rt.memory().load8(frame.at(0x14u)));
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = word(rt, frame.at(4u));
}

// 0x08C7978C (a0 = destination, a1 = source object): the source's primary vtable is stored at the destination with the
// word at source +0xC at the displacement the vtable names, the sub-object at destination + 8 is initialised
// (0x08C786B4 with that same word), then the second vtable takes the destination, destination + 4 is cleared and the
// word at source + 8 goes to its displacement. v0 = the source's second vtable.

// 0x0880AEC4 (a0 = this): the vtable 0x08CBA3A0 is stored with the second at +0x38 (0x08CBA5D8), and the member at
// +0xE8 ({pointer, owned}) is released through the first virtual of its vtable when present, both words cleared, then
// 0x0896BC0C(this) finishes as a tail call.

// 0x0885BDA8 (a0 = this): the member at +8 is locked (0x08B344E0); with the byte at word(this) + 0x19 set the fifth
// argument is the word at +0x88 of it, otherwise 0; 0x088619A8(word(this + 4), its words at +0x7C/+0x80/+0x84, fifth)
// runs, the member is released (0x08B3457C) and its result is v0.

// 0x08890C5C (a0 = this, a1 = a value): 0x08890AC0(this, a1) and 0x0888F548(this) run; the word at answer +4
// (byte-reversed) selects: when it is zero the word at answer +8 (reversed) plus word(this) is the value, otherwise the
// word at answer +8 as it stands; the result comes back byte-reversed in v0.

// 0x088E0B78 (a0 = this, a1 = a value): when the words at +0x5D0 and +0x5D4 are not both set, the member at +0x5E8 is
// locked and released (0x08B344E0, 0x08B3457C) and the target re-read; the word at +0x5D4 takes the value through
// 0x088F9E38(target, value) as a tail call.
void func_088E0B78(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 member = self + 0x5E8u;
    ctx.gpr[18] = value;
    ctx.gpr[17] = member;
    ctx.gpr[16] = self;
    u32 target = word(rt, self + 0x5D4u);
    if (word(rt, self + 0x5D0u) == 0u || target == 0u) {
        call(rt, ctx, 0x08B344E0u, {member});
        call(rt, ctx, 0x08B3457Cu, {member});
        target = word(rt, self + 0x5D4u);
    }
    tail_call(ctx, 0x088F9E38u, {target, value});
}

// 0x088E66C0 (a0 = this): the object word(this) has its member at +0xEC locked (0x08B344E0), its virtual at vtable +0x50
// runs with -1 and a found entry gets the byte +7 set to 1, the member is released (0x08B3457C) and 0x088E511C(this)
// answers with its low bit flipped (`xori 1`, then `andi 0xFF`).

// 0x088EABC8 (a0 = this, a1 = a byte): the member at +0x538 answers its virtual at vtable +0xA0 with (member, a1, byte);
// when that is nonzero, or its virtual at +0x38 with (member, word(this + 0xA8), byte) is, the word at +0x560 is cleared
// and v0 = 2, otherwise v0 = 0.

// 0x088EC13C (a0 = this, a1 = a value): the virtual at vtable +0xA4 runs with (this, a1); the member at +0x538 then
// answers its virtual at +0x44 with (member, a1) and, when that is nonzero, the word at +0x56C is cleared and v0 = 5,
// otherwise the virtual at vtable +0x10 runs with (this, a1) and v0 = 0.

// 0x089176EC (a0 = a three-float destination, a1 = holder): the holder's object at +4 fills three floats on the stack
// through its virtual at vtable +0x58 (with (object, sp, a2)), copied to the destination in the order +4, +0, +8 (or the
// destination is zeroed). v0 = the destination.

// 0x0897E8DC, 0x08989764 and 0x08989824 (a1 = a holder, a2 = first, a3 = second): `construct(holder)` writes a new object
// to the stack (null is an error: the string `text`); the object's sub-object at +0xF0 then takes (first, second) through
// `use`, and the record is released (0x08A5B9EC(sp)). v0 = that last release's result.
void construct_through_holder(Runtime &rt, AllegrexContext &ctx, u32 construct, u32 text, u32 use) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(ctx);
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    ctx.gpr[18] = second;
    ctx.gpr[17] = first;
    call(rt, ctx, construct, {frame.at(0u), ctx.gpr[5]});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {text});
    call(rt, ctx, use, {object + 0xF0u, first, second});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x089C66F4 (a0 = this, a1 = first, a2 = second): 0x089C6610(first, second, sp, sp + 4) fills two stack words; when it
// answers 0, 0x08A44960(this, 0x08CF6ED8) runs, otherwise 0x08A44D9C(this, answer, word(sp + 4), byte(sp)). v0 = this.

// 0x089C6AB4 (a0 = this): the vtable 0x08CCD338 is stored and the member at +0x240 released through its first virtual
// (with a1 = this + 0x4D0, which the guard compared it against); 0x08B22AF0(this + 0x208) and 0x08978B04(this) run, then
// 0x08A5BC54(this, 0x4D0, 4) finishes as a tail call.

// 0x08A9C70C (a0 = this, a1 = a key): the member at +0x4C is locked (0x08B344E0), the lookup 0x08C2FA50(this + 0xC, key)
// answers; unless it is this + 0x10, its word at +0x14 is the answer (0 otherwise), and the member is released
// (0x08B3457C). v0 = that answer.

// 0x08ACB548 (a0 = this, a1 = a value): the member at +0x60 is reset (0x08B34888(member)), 0x08ACB484(this) runs, the
// value goes to +0x94, the counter at +0x90 is cleared, the virtual at vtable +0x1C runs with this, the byte at +0x8C
// becomes 1, and 0x08B34B24(member) finishes as a tail call.

} // namespace
} // namespace new_batch_main_526
} // namespace gt::game

#define NEW526(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_526::name, gt::ReturnKind::kind)
NEW526(0x08AF4294u, func_08AF4294, Word);
NEW526(0x088E0B78u, func_088E0B78, Word);
