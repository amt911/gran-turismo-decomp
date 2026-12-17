// New batch main 965: functions drafted before in new_batch_18_p17 (commit 5a71d804) whose gate run never recorded a first
// difference ("skipped twice"), rewritten from `tools/disasm`. Every step is the original's, in the original's order: a
// delay slot runs before its branch / call (a branch-likely delay slot only when the branch is taken), callee-saved
// registers are set where the asm sets them and put back at the end, and v0 ends as the asm leaves it on every exit
// path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_965_p17 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// `lui rd, %hi(symbol)`: the value a register holds when nothing feeds it a low half again (the asm returns it).
constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// A guest call with the argument registers written as the original writes them before its `jal`; afterwards v0 / v1 are
// the callee's and so is a1 (the original's next call reads whatever the previous callee left in it).
GuestResult invoke(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return invoke(rt, ctx, target, arguments).v0;
}
// The same for a callee with float arguments ($f12-$f19) and a float result ($f0).
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result;
}

u8 byte_at(Runtime &rt, u32 address) { return static_cast<u8>(rt.memory().load8(address)); }
s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }

// MIPS `ins rd, rs, pos, size`: `size` bits of `value` replace the field at `pos` of `target`.
u32 insert_bits(u32 target, u32 value, unsigned pos, unsigned size) {
    const u32 mask = ((size >= 32u) ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((value << pos) & mask);
}
// MIPS `ext rd, rs, pos, size`.
u32 extract_bits(u32 value, unsigned pos, unsigned size) {
    return (value >> pos) & ((size >= 32u) ? 0xFFFFFFFFu : ((1u << size) - 1u));
}

// s0-s7 and fp are callee-saved: the body sets them where the original sets them (a callee may read them) and the
// caller's values come back at the end.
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

// f20-f22 are callee-saved too.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx), f20_(ctx.fpr[20]), f21_(ctx.fpr[21]), f22_(ctx.fpr[22]) {}
    ~SavedFloats() {
        ctx_.fpr[20] = f20_;
        ctx_.fpr[21] = f21_;
        ctx_.fpr[22] = f22_;
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float f20_;
    float f21_;
    float f22_;
};

// --- the convert-and-assign family (0x0884B8C0, 0x0884BBBC, 0x08850574, 0x088565D8) ------------------------------
// a0 = the output object, a2 > 0 selects "set": the value is converted and handed to `set` together with the object's
// virtual +0x3C answer (its truth when the member takes a flag); a2 <= 0 selects "get": the converted value is turned
// into a string at sp+0, the caller's object is assigned from it and the temporary released. (ctor, convert, message,
// second message, set, get, flag).
void convert_and_assign(Runtime &rt, AllegrexContext &ctx, u32 ctor, u32 convert, u32 message, u32 second_message,
                        u32 set, u32 get, bool flag) {
    const u32 output = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    const u32 other = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[17] = output;  // s1
    ctx.gpr[18] = other;   // s2
    if (mode > 0) {
        const u32 temporary = frame.at(8u);  // s3 = sp + 8
        ctx.gpr[19] = temporary;
        call_set(rt, ctx, ctor, {temporary, ctx.gpr[5]});  // a1 is still the caller's
        const u32 object = word(rt, temporary);
        ctx.gpr[16] = object;  // s0
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
        const u32 converted = call_set(rt, ctx, convert, {object});
        ctx.gpr[17] = converted;  // addu s1, v0 (the destructor's delay slot)
        call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        const u32 target = word(rt, other);  // lw s0, 0(s2)
        ctx.gpr[16] = target;
        if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {second_message});
        const u32 vtable = word(rt, target);  // the later `lw v1, 0(s0)` reads the same word
        const u32 answer = call_indirect(rt, ctx, word(rt, vtable + 0x3Cu), {target});
        const u32 passed = flag ? (answer != 0u ? 1u : 0u) : answer;
        ctx.gpr[2] = call_set(rt, ctx, set, {converted, passed});  // j to the epilogue with this v0
        return;
    }
    const u32 temporary = frame.at(4u);  // s2 = sp + 4
    ctx.gpr[18] = temporary;
    call_set(rt, ctx, ctor, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 converted = call_set(rt, ctx, convert, {object});
    ctx.gpr[16] = converted;  // addu s0, v0
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 text = call_set(rt, ctx, get, {converted});
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), text});
    if (output != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x0885CF00 (a0 = a holder of one object): walks the records of the object at word(a0) (count at +4, records at
// word(owner), stride 0x188) and, for a record whose bytes +0x16/+0x17 say "pending" and whose byte +4 is zero, builds a
// name (0x08B37640(sp, 0x08C9F57C, index)) and hands it to 0x0885D480; when the lookup 0x08862150(word(a0 + 4), index)
// answers nothing, 0x0885D5E0 finishes the record. Then the holder is rebuilt: the answer of 0x088622CC is kept and the
// object's word +0x10 goes to 0x0885E6E0 with a zero. v0 = the answer of 0x088622CC.

// 0x0887B0DC (a0 = this): releases the helper at +4 through its virtual +0x18 and then +4 (an empty slot only stores the
// zero), then the object at +0 through its virtual +0x6C and +4 the same way. When bit 30 of the word +0x24 is clear
// v0 = 0; otherwise the `count` (word +0xC, signed) entries at this + 0x2C (stride 0x38) are released with 0x0887B060,
// the count and the words at +0x10 / +0x14 are cleared, bit 30 is cleared and v0 = that cleared word.

// 0x088E57CC (a0 = this): twice, the child object at word(this + 4) - when it has its byte +0x521 set - gets word +0x50C
// cleared and, if its word +0x508 is 1, waits (0x08B2E2B8(0x1F4) while it stays 1) before its virtual +0xC runs; then
// 0x088EEEB0(word(child + 0x118)) feeds 0x088ECB14(child, answer), 0x088ED6F4(child, 0), 0x08B08D54(word(child + 0xA8))
// with word +0x530 and byte +0x525 cleared, 0x08B08D84 and 0x08B09040 on word(child + 0xA8), and byte +0x521 is
// cleared. Ends with a tail call of 0x08B09918(0x08B0979C()).

// 0x0892052C (a0 = this): on the first use the block 0x08CF2890 gets the float 0x08CF2898 = 1.0473... when
// 0x08B6441C(0x08CF2890) says so (closed by 0x08B64494). Then the object 0x089260EC(word(this + 8)) is asked twice for
// its virtual +8 (a1 = 8, then a1 = 0x10): each nonzero answer sets f22 to 0x08CF2898 (the second one negated). Its
// virtual +0x10 gives f21 = f0 (f20 = -0x08CF2898), its virtual +0x14 gives f15. Ends with a tail call of 0x089202A0
// and f12 = f21, f13 = f20, f14 = f22, f15 = that answer.

// 0x089377C4 (a0 = a builder, a1 = a name or 0): the name (0x08CA21A8 when a1 is zero) and 0x08CA221C are appended to
// the builder's text (this + 0xC) and the size word +4 starts at zero, then 0x0893769C(this, index) is summed over 0x2C
// indexes. If the byte at 0x08CDDEF0 is not ',' the answer of 0x08937574(this) is added once per byte up to and including
// the first ',' (from 0x08CDDEF1); then those of 0x08937460, 0x08937098 and 0x089371B0 are added. v0 = the accumulated
// size.

// 0x08969770 (a0 = a stack object, a1 = passed on, a2 = a kind, a3 = a source): 0x08969244(sp, a1, a2, a3) fills the
// stack word at sp. Kind 2: the objects at sp+4 and sp+8 are built (0x089AB370, 0x08A0FD80) and the object at sp gets
// both as the virtual +0x1C4's two arguments; kind 1: only sp+8 is built (from the source as well) and the virtual gets
// (object, 0, word(sp+8)); any other kind does nothing. Every temporary is released; a zero object panics with
// 0x08CA2880.

// --- the "flag or factor" family (0x08981120, 0x0898BF40, 0x0898EF54) ------------------------------------------
// a0 = the output object, a2 > 0 selects "set": the object at word(a3) answers its virtual +0x3C, and the object found
// at sp gets 1.0f in its float `field` when that answer is zero (0.0f otherwise); a2 <= 0 selects "get": the found
// object's `field` becomes the flag (field <= 0.0f) assigned to a0. (finder, message, second message, field).
void flag_or_factor(Runtime &rt, AllegrexContext &ctx, u32 finder, u32 message, u32 second_message, u32 field) {
    const u32 output = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    const u32 source = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = output;  // s1
    ctx.gpr[16] = source;  // s0
    if (mode <= 0) {
        ctx.gpr[18] = frame.at(4u);  // s2 = sp + 4 (only this path uses it)
        call_set(rt, ctx, finder, {frame.at(4u)});
        const u32 found = word(rt, frame.at(4u));
        ctx.gpr[16] = found;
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
    ctx.gpr[17] = found;  // s1 = the found object (the output is not used again)
    if (found == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 target = word(rt, source);
    ctx.gpr[16] = target;
    if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {second_message});
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, target) + 0x3Cu), {target});
    put_float(rt, found + field, answer == 0u ? 1.0f : 0.0f);
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// The counted-pointer release behind 0x08A43288: `slot` holds a shared block whose header sits 0xC bytes before the
// payload; the special header 0x08D74FD0 is never freed, and 0x08B60804(payload - 4, -1) answering positive means the
// block is still referenced.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 sink) {
    const u32 data = word(rt, slot);
    const u32 holder = data - 0xCu;
    if (holder == 0x08D74FD0u) return;
    const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {holder, sink});
}

// 0x08A43288 (a0 = this, a1 = passed on, a2 = passed on): 0x08A431F8(sp + 4) answers an object whose word +0x44 takes
// 0x08B855E0(object + 0x44, a2); 0x08B88F44(sp + 0x10, a1) and 0x08A40C24(sp + 0x14, sp + 4) build two temporaries, and
// the object 0x08C1C1A8(this + 0x2C, sp + 0x10) answers a word (sp + 8 and sp + 0x20) and a byte (sp + 0xC). Every
// temporary is released (sp + 0x14 through 0x08A5B9EC, sp + 0x10 as a shared block, sp + 4 through 0x08A5B9EC).

// 0x08AA97D4 (a0 = this): every node of the intrusive list at this + 0x14 (the end sentinel is this + 0xC, the next node
// comes from 0x08B5F100) has its object at node + 0x14 dispatched through the vtable's second function, and the node
// released. Then both lists (this + 8 ... 0x18 and this + 0x20 ... 0x34) are reset to empty, and the block at
// this + 0x38 is handed to 0x08C2FBF8(sp) with its buffer (sp + 4, sp + 0xC) freed through 0x08A5BC54 at element size 4.

// 0x08AC3A98 (a0 = this, a1 = an output string, a2 = a length limit): when word(this + 0xC98) is negative and
// 0x08AC391C() answers nothing, nothing happens. Otherwise, under the lock at this + 0xB68, 0x08AC39B0(this + 0x9DC,
// word(this + 0xC98), sp, 0x100) reads a name into the stack (an empty answer ends it too); a name of 5 bytes or more
// whose last 4 bytes are 0x08CB46FC and whose length plus the length of the text at this + 0xC12 stays below a2 is
// appended to a1 (0x08B7BB6C, then the stack text). Unlocks and returns 1 when it appended, 0 otherwise.

// 0x08AEB3BC: the game-state block 0x08D41AD0, when its first word is set: 0x08AE94DC(), its word +0x8C (signed) entries
// at +0x3C (stride 0x28) released with 0x08AEBCB8 and word +0x90 cleared; then, depending on the words +0x468 and +0x498,
// the matching teardown (0x08AECD60 / 0x08AEC1A4) runs before 0x08AEFF5C, 0x08AEE490 and 0x08B82FFC, the id at +0x10 is
// closed (0x08C7AA38) and the handle at +0xC is closed (0x08C7A9E0) before the whole block is zeroed with
// 0x08B36018(base, 0, 0x568).

// 0x08AEE490: with the block 0x08D41AD0's word +0x4DC set, its handle +0x4EC (through 0x08C7AA08 / 0x08C7A9D8 /
// 0x08C7AAA0, with word +0x4E8 cleared), then +0x4FC, +0x4F8, +0x4F4 and +0x4F0 (0x08C7A9C8 / 0x08C7A9E0) are closed
// when they are not negative. The last one, +0x500, is handed to 0x08AD85C8 when nonzero. Finally the 8 words at +0x514
// are cleared and v0 = that address; the early exit returns the `lui` value the asm still holds (0x08D40000).

// 0x08BA9388 (a0 = first slot, a1 = end, a2 = source): assigns the source's 8-byte shared slot (a raw word, then the
// counted pointer at +4, whose count at +4 rises) to every slot of [a0, a1); each old pointer's count at +4 falls, and
// when it reaches zero the object's virtual +8 runs and its count at +8 falls the same way (virtual +0xC at zero). The
// counts are the PSP's ll/sc pair, a plain add in a single-threaded run; v0 ends as the last `ll`/`sc` pair left it.

// 0x08BAD7F0 (a0 = this): the two vtable words 0x08CC2460 (at +0) and 0x08CC2590 / 0x08CC26B4 (at +0x3698), then the 4
// objects at this + 0x375C (stride -0x14) and the 4 at this + 0x3698 + 0x6C (stride -0x1C) are destroyed through their
// first virtual. The block's own words become 0x08CBF428 / 0x08CC16A0, 0x0889E9F4(this + 4) finishes and the vtable at
// +0 becomes 0x08CC24F0, which is v0.

// 0x08BEAE1C (a0 = this, a1 = the output string, a2 = pointer to the object, t0 = a source object): two scales come from
// 0x08AA2898(t0) and 0x08AA2898(t0 + 4) (f21 and f20). The object (word(a2)) goes to the member described by the pair at
// this + 0x14 / +0x18 (bit 0 of the second word = a virtual whose vtable is at word(object + (pair >> 1))), whose answer
// feeds the pair at this + 0x1C / +0x20 the same way, called with f12 = the first scale and f13 = the second. Its answer
// becomes a string (0x08B8C564(sp, answer)) assigned to a1, and the temporary released.
void func_08BEAE1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    const u32 source = ctx.gpr[8];
    GuestFrame frame(ctx, 0x40u);
    // The prologue's saves are memory writes the callees can see (and could overwrite): s0-s3, ra, f20 and f21.
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x20u), ctx.gpr[31]);
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x34u), std::bit_cast<u32>(ctx.fpr[21]));
    put(rt, frame.at(0x30u), std::bit_cast<u32>(ctx.fpr[20]));
    ctx.gpr[18] = self;    // s2
    ctx.gpr[19] = output;  // s3
    ctx.gpr[16] = source;  // s0
    ctx.gpr[17] = holder;  // s1
    const float first = call_setf(rt, ctx, 0x08AA2898u, {source}).f0;
    ctx.fpr[21] = first;  // mov.s f21, f0 (the second call's delay slot)
    const float second = call_setf(rt, ctx, 0x08AA2898u, {source + 4u}).f0;
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 base = word(rt, holder);  // `lw s1, 0(s1)`
    const u32 object = base + static_cast<u32>(static_cast<s32>(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, object) + adjust) : adjust;
    // The callee sees the registers the asm left: a1 = member (`lw a1, 0x18`), a2 = adjust (`lw a2, 0x14`),
    // a3 = function (both branches end with it there).
    ctx.fpr[20] = second;  // mov.s f20, f0
    if ((member & 1u) != 0u) ctx.gpr[2] = word(rt, object) + adjust;  // addu v0, v0, a2
    ctx.gpr[5] = member;
    ctx.gpr[6] = adjust;
    ctx.gpr[7] = function;
    ctx.gpr[17] = base;  // `lw s1, 0(s1)` overwrote s1
    ctx.gpr[3] = member & 1u;  // andi v1, a1, 1
    const u32 answer = call_set(rt, ctx, function, {object});
    ctx.gpr[5] = answer;  // addu a1, v0, zero: the second callee's a1 is the answer
    const u32 second_member = word(rt, self + 0x20u);
    const u32 trick = word(rt, self + 0x1Cu);
    const u32 second_object = answer + static_cast<u32>(static_cast<s32>(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(rt, word(rt, second_object) + trick) : trick;
    ctx.gpr[2] = second_function;
    // v1 = the vtable offset on the virtual path (`lw v1, 0x1C`), the this-adjustment otherwise.
    ctx.gpr[3] = (second_member & 1u) != 0u ? trick : static_cast<u32>(static_cast<s32>(second_member) >> 1);
    const u32 result = call_setf(rt, ctx, second_function, {second_object}, {first, second}).v0;
    call_set(rt, ctx, 0x08B8C564u, {frame.at(0u), result});
    if (output != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    // The epilogue reloads them from the frame.
    ctx.gpr[31] = word(rt, frame.at(0x20u));
    ctx.gpr[19] = word(rt, frame.at(0x1Cu));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
    ctx.fpr[21] = std::bit_cast<float>(word(rt, frame.at(0x34u)));
    ctx.fpr[20] = std::bit_cast<float>(word(rt, frame.at(0x30u)));
}

// 0x08BF9DBC (first1 = a0, last1 = a1, first2 = a2, last2 = a3, out = t0): the merge of two sorted ranges of 8-byte
// elements (a pointer and a word) into `out`: the element with the smaller key at +0x134 of the pointed-to object goes
// first (signed), equal keys compare their second word, and the rest of each range is copied. v0 = the end of the
// output.

} // namespace
} // namespace new_batch_main_965_p17
} // namespace gt::game

#define NEW965(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_965_p17::name, gt::ReturnKind::kind)
NEW965(0x08BEAE1Cu, func_08BEAE1C, Word);
