// New batch 17 (draft): short functions of the 65-68-instruction pool, written by hand from `tools.disasm` as
// structured C (named locals, no statement per instruction). Delay slots are read as "before the branch / call"
// (a branch-likely slot only when the branch is taken, a `jal` / `jalr` delay always); the callee-saved registers
// the original keeps values in are set where the asm sets them (a callee may read them) and put back at the end,
// the frame matches the original's `addiu sp, sp, -N`, and v0 / f0 end as the asm leaves them on every exit path.
// No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_17_p33 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the
// next instruction sees, and a callee that writes no v0 hands the previous one on to the code after it.
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A call whose callee's $a1 the code after it still reads: no calling convention gives $a1 back to the caller, but
// the callee left it in the register, and a later call that passes no $a1 hands that value on. GuestResult carries
// it (host/guest_call.cpp), so put it back into ctx as the original's register still holds it.
GuestResult call_keep_a1(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call(rt, ctx, target, arguments);
    ctx.gpr[5] = result.a1;
    return result;
}

// s0-s7, fp and f20-f22 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_gpr_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
        for (unsigned i = 0u; i < 3u; ++i) saved_fpr_[i] = ctx.fpr[20u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_gpr_[i];
        ctx_.gpr[30] = saved_fp_;
        for (unsigned i = 0u; i < 3u; ++i) ctx_.fpr[20u + i] = saved_fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_gpr_[8];
    u32 saved_fp_;
    float saved_fpr_[3];
};

// --- 0x08853BF0, 0x08853CF4, 0x08853DF8, 0x08853EFC ---


// 0x0886BFC0 (a0 = this): the member at +4 plus 0x88 is passed to 0x0887D4E4; two named pieces are looked up with
// 0x0886B9A4 (0x08C9F6C0 and 0x08C9F6BC, both with the tag 0x08C9F6B4) and released through 0x0886E088 /
// 0x0886EBD0; 0x0886BF44 is called with six more names; the member at +4 gets the state word 0x158 set to 5,
// asking 0x0886BC14 for that member when it is still zero. v0 = 5.

// 0x0888EA68 (a0 = this): when the byte at +0x1D4 is zero nothing happens. Otherwise four words at +0x1A0..+0x1AC
// (0x088A7548 then 0x08B64654, the word cleared), then the 4 x 2 words from +0x1B0 (0x088978B4 then 0x08B64654,
// each cleared), then the word at +0x184 (0x08B61FC0) and the flag byte cleared. v0 = 0 on the early exit and the
// last call's result otherwise.

// --- 0x0896E8F0 and 0x089ADF70 ---


// 0x089D9A84 (a0 = this): 0x089D83F4 answers the float stored at +0x98 (and the word +0x94 is cleared), the virtual
// +0x1C8 answers a count, the count is walked from the index at +0xA4: the virtual +0x1D4 answers an object whose
// three floats at +0xC..+0x14 are summed onto the float at +0x98 and stored there; the walk stops when the float
// at +0x90 is below the sum. v0 ends as the last virtual's object pointer, or count - 1 when the walk reached the
// count, or the count itself when it was not above zero.

// 0x089F8D94 (a0 = this, a1 = index, a2 = value): a table of 64-byte records starts at the word +0xA8 and its
// count follows from the words +0xA8 and +0xAC. The record's own callback at +0x20 gets the value (0x089FB570);
// when the record's word +8 is 0 and the predecessor's word +8 is 1, the predecessor's callback gets it too; when
// the record's word +8 is 1 and the next record's is 0, the next callback is this function's tail. v0 = the
// record's address when it is not in the second state, 0 when the count ends, else the next record's state.

// 0x089F8E98 (a0 = this, a1 = index, a2 = value): the same walk with the states inverted and the callbacks at
// +0x30: the record must be in state 1 and the predecessor in state 0; the next record must be in state 1 for the
// tail call. v0 = the record's address when it is not in the first state, 0 at the end of the table, 1 when the
// next record is not in the second state.

// --- 0x08A6DA50, 0x08A6DD60, 0x08A6DB54 ---


// 0x08AC800C (a0 = this, a1 = name, a2 = a flag byte, f12/f13/f14 = three floats): when a1 is null, v0 = 0.
// Otherwise 0x08B344E0 / 0x08B3457C guard the region, 0x08B2B7D8 takes a shared object (0x08AC71B4 readies it),
// a 0x34-byte object comes from 0x08B2B5E0 and is initialized with the name and three floats (0x08B7C830,
// 0x08AC75F8, 0x08AC69F4, the third float stored at +0x550 and the flag byte at +0x564), 0x08AC7F94 readies it
// and v0 = the object.

// 0x08AF8AB0 (a0 = this): 0x08AF7FEC decides (v0 = 0 returns 0). The members at +0x48 and +0x4C are released
// (0x08AF75A0 / 0x08AFCA04); the records at +0x38 (0x30 bytes, the count from the halfword +0x14) go through
// 0x08AF8A50 and the table at +0xA8 (0x20 bytes, same count) through 0x08B537BC; the halfword +0xE loses its
// top bit. v0 = the masked halfword.

// --- 0x08BF7448 and 0x08C016FC ---


// 0x08C5477C (a0 = this, a1 = a byte): the object at +0x7C holds a 256-byte table at +0x1D built once (the
// 0x1C flag: 0 empty, 1 built, 2 mismatch). Empty builds the table through the virtual +0x1C, compares it with
// 0x08B36170 and calls the virtual +0x18 with the byte; built reads the table entry. v0 = the sign-extended
// answer, or what 0x08B5A9FC leaves when there is no object (it does not return to this frame).

// 0x08C79B94 (a0 = this, a1 = a 4-word record, a2 = a value, a3 = flags): the record's four words are copied into
// this (its third word through the vtable-adjust at -0xC of its first), 0x08C771D4 readies this + 4,
// 0x08C54A7C moves the record into it and 0x08C7835C inserts this + 4 with a2 | 0x10. Whether the insert worked
// selects 0x08C54CFC with either 0 or the flags in this + 0x14 | 4. v0 = the last call's result.

// 0x08BDD558 (a0 = this): the vtable word 0x08CC5FC0 is stored, the three objects at +0x2BC, +0x290, +0x264 are
// released through their vtable's first entry, and so are the three at +0x238, +0x20C, +0x1E0 (each guarded by its
// own null and end checks); the vtable word 0x08CC6130 is stored at ten offsets, 0x08925F98(this) runs and
// 0x08B64654(this) is the tail.

// 0x08BE5CB8 (a0 = this, a1 = destination records, a2 = source records): (a2 - a0[1]) / -0x40 records of 0x40
// bytes are copied field by field after the two 0x10-byte blocks at +0x20 / +0x30 (0x089FB570); 0x08BE5988 then
// finishes the run with the end pointer a0[1], the source array is shifted back by the copied byte count & ~0x3F
// and v0 = the destination pointer.

// 0x08BD32F8 (a0 = destination state, a1 = first halfword, a2 = end halfword, a3 = a 5-word record): for every
// halfword of a1..a2 (2 bytes each), 0x089063A8 tests the code against the record's third word and flags; when it
// matches, 0x08BD32A8 looks the code up, the float at the record's third word + 0x30 + 48 * code + 4 is read
// (0x08906304) and 0x08AF2978 gets it with the record's fifth word and the lookup; the five words are then copied
// into the destination state. v0 = the destination.

// 0x08B33790 (a0 = an object or zero): a one-shot guarded retry loop over 0x08C7B108 / 0x08C7B128(2) /
// 0x08C7B140 / 0x08C7B100 / 0x08C7A848, with the flag at 0x08D69210 and the counter at 0x08D6920C (a nonzero
// counter returns it). v0 = 1 (the counter) on that early exit, 0x10 when the a0 pointer was needed and missing,
// 0 otherwise.

// 0x08B5DF40 (a0 = this, a1 = a pointer): 0x08B5DE48(this, a1) runs, 0x08C7A888 answers a word stored at
// 0x08D6E134, the word at 0x08D6E120 is taken and set from a1's word (0x08B6085C), 0x08B5C4B0 builds a local that
// 0x08C73E84 compares with 0x08CB57CC (a difference runs 0x08B79794(0)), the local's 12-byte header is released
// (0x08B60804 / 0x08C74884) and 0x08C7A8A8 plus 0x08B5C14C close. v0 = this.

// --- 0x08C0C0E4, 0x08C0C8F4, 0x08C15B68, 0x08C27344 ---
// 0x08A9DEE4 (a0 = this): the vtable word 0x08CD48C0 is stored; 0x08A9DCB0(1), the members at +0x78, +0x74 and
// +0x4C (+0x40, +0x3C, +0x38, +0x34), the two header pointers at +0x48 / +0x44 (0x08B60804, then 0x08B8542C when
// the count ran out), +0x2C (0x08C2F9F0), +0x24 (0x08C2F9A4) and +0xC with the word +0x14 (0x08C301B0) are
// released, and 0x08A5BB5C(this) finishes. v0 = its result. Only the two header blocks write $a1 (the -1 its setup
// leaves, and sp+1 / sp+0 in their bgtz delay slots); every other call gets the $a1 the previous callee left there,
// so it is carried in ctx (call_keep_a1) rather than passed as an argument.
void func_08A9DEE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[16] = self;
    put(rt, self, 0x08CD48C0u);
    ctx.gpr[2] = 0x08CD48C0u;
    call_keep_a1(rt, ctx, 0x08A9DCB0u, {1u});
    call_keep_a1(rt, ctx, 0x08A5B9ECu, {self + 0x78u});
    call_keep_a1(rt, ctx, 0x08A5B9ECu, {self + 0x74u});
    call_keep_a1(rt, ctx, 0x08B28DC4u, {self + 0x4Cu});
    ctx.gpr[18] = 0x08D74FD0u;
    for (unsigned i = 0u; i != 2u; ++i) {
        const u32 header = word(rt, self + (i == 0u ? 0x48u : 0x44u));
        ctx.gpr[17] = header - 0xCu;
        ctx.gpr[5] = 0xFFFFFFFFu;  // set before the comparison, as the original does
        if (header - 0xCu != ctx.gpr[18]) {
            const u32 released = call_keep_a1(rt, ctx, 0x08B60804u, {header - 4u}).v0;
            ctx.gpr[5] = frame.at(i == 0u ? 1u : 0u);  // delay slot of the bgtz
            if (static_cast<s32>(released) <= 0)
                call_keep_a1(rt, ctx, 0x08B8542Cu, {header - 0xCu});
        }
    }
    // $a1 here is the block's -1 (comparison taken), the last block's sp+0 (its bgtz taken) or the release
    // call's own $a1: whatever the register holds is what these calls pass.
    call_keep_a1(rt, ctx, 0x08A5B9ECu, {self + 0x40u});
    call_keep_a1(rt, ctx, 0x08A5B9ECu, {self + 0x3Cu});
    call_keep_a1(rt, ctx, 0x08A5B9ECu, {self + 0x38u});
    call_keep_a1(rt, ctx, 0x08A5B9ECu, {self + 0x34u});
    call_keep_a1(rt, ctx, 0x08C2F9F0u, {self + 0x2Cu});
    call_keep_a1(rt, ctx, 0x08C2F9A4u, {self + 0x24u});
    ctx.gpr[5] = word(rt, self + 0x14u);  // delay slot of the 08C301B0 jal: lw a1, 8(a0)
    call_keep_a1(rt, ctx, 0x08C301B0u, {self + 0xCu});
    call_keep_a1(rt, ctx, 0x08A5BB5Cu, {self});
}


// --- 0x08C0C414 and 0x08C10A58 ---
// (a0 = this, a1 = a tag, a2 = a pointer to an object holder, t0 = an argument) 0x08AA2A30(t0) answers a value;
// two Itanium-ABI pointer-to-member calls run on the holder's object (the members at this + 0x18 / + 0x14 and
// this + 0x20 / + 0x1C), the second one with the first answer as its second argument. The answer then goes through
// a pair-building call and a second call, releasing the locals. v0 = the last release's result.

// 0x08C10A58: the same two pointer-to-member calls; the answer's word +0x10 goes into a 0x20-byte local, 0x08BEFE64
// builds a value from it and the pair local, and the two locals are released.

// 0x08C268C0 (a0 = this, a1 = a tag, a2 = pointer to the object holder, t0 = argument): 0x08A76ABC builds a local
// from the tag and t0; two pointer-to-member calls run, the second one taking the local as its first argument and
// the first answer + its adjustment as its second; then 0x08BF7C60 builds a value from the local and the three
// locals are released. v0 = the last release's result.


// 0x0881F9E4 (a0, a1, a2 = a count, a3 = a pointer to a member): with a count above zero the member's virtual +0x30
// answers a value; with a count of 2 or more the second member's virtual +0x30 answers another (0 otherwise); a
// local is built by 0x0881BD98 and 0x0881B068, released, and 0x0881F5CC gets the result with a0, the first value and
// the second. v0 = its result.

// 0x088341EC (a0, a1, a2 = a count, a3 = a pointer to a member): 0x088297A8 fills a local, 0x088294D0 answers an
// object and the local is released. With a count of zero or less the object goes through 0x0885EEEC, 0x08A85B1C
// and the local at sp is released; otherwise the member's virtual +0x3C decides between 0x0885EF18 and
// 0x0885EF0C. v0 = the last call's result.

// 0x0883B950 (a0 = a pointer to a member): the member must be nonnull (0x08C9BD48 reports it). 0x08A6BF34's answer
// goes to 0x08A76F20 with the member; a nonzero answer takes the member's virtual +0xC (its out parameter at sp+4)
// through 0x08931014 and returns its result with v1 = the member's vtable; a zero answer takes the virtual +0x50 and
// returns its v0/v1. The out parameter's header is released in the first case (0x08B60804 / 0x08B8542C).

// 0x08845BA8 (a0, a1, a2 = a selector, a3 = a pointer to a member): a zero selector builds a local at sp+8, turns it
// into an object (0x08845798), releases it and passes 0x088940E4's word to 0x08A85B1C with the local at sp+4;
// otherwise a local at sp is built and released, and the member's virtual +0x3C answer goes to 0x088940F4 with the
// object. v0 = the last call's result.

// 0x0884FE7C (a0 = a tag): a local is built by 0x088547C4, turned into an object by 0x08854678 and released, and
// 0x088A5D0C's answer (not kept) leads to a 0x38-byte block from 0x08B2B5E0 that the original copies onto itself
// field by field, then registers in a global list with 0x08A52AB8(0x08CE2D08, block, -1, 0x0884F734, 0) and counts
// at 0x08CE2CEC. v0 = the new count.

// 0x0885046C (a0 = a tag): the same local pair and 0x088A5D0C lookup; when the object's byte at +0x300 is zero
// nothing else happens (v0 = 0). Otherwise a 0x18-byte block from 0x08B2B5E0 gets the six words from +0x300 and is
// registered in a global list with 0x08A52AB8(0x08CE2CF0, block, -1, 0x0884F734, 0); v0 = the count at 0x08CE2CEC
// plus one.

// 0x089D04F4 (a0 = this): the vtable words 0x08CC9D60 (at +0) and 0x08CC9FB8 (at +0x38) are stored; the members at
// +0x188, +0x184, +0x180, +0x17C and +0x154 are released; the three 12-byte records from +0x178 down to +0x160 go
// through 0x08C02614 and their allocations (0x08A5BC54, the count from words +0 and +8); the word +0x150's header is
// released (0x08B60804 / 0x08B8542C) and 0x08995714(this) finishes. v0 = its result.


// --- 0x08C27B50, 0x08C2D27C, 0x08C2F6A4, 0x08C38B2C, 0x08C39000, 0x08C39670, 0x08C3AC60, 0x08C3B134 ---
// The same paired-object builder as 0x08C0C8F4 / 0x08C27344 (see make_paired_object), one vtable word each.

// 0x08C794CC (a0 = this, a1 = a 4-word record, a2 = a value, a3 = flags): 0x08C79B94's sibling: the record's four
// words are copied into this (the third through the vtable adjust of its first, the fourth through the second's, the
// word +4 cleared), 0x08C771D4 readies this + 8 with the record, 0x08C54A7C moves it in and 0x08C7835C inserts this
// + 8 with a2 | 8; the insert's answer selects 0x08C54CFC with 0 or this + 0x14 | 4. v0 = the last call's result.

// 0x0881E9C4 (a0, a1, a2, a3 = two out words): a local is built by 0x0881BD98 and 0x0881B068 and released;
// 0x0881BF5C fills two out words at sp+0x10 and sp+0xC. When both equal -1 the local at sp+4 goes to 0x08A97A6C
// with 0 and is released; otherwise 0x0881AD9C's answer goes to 0x08A85B1C with the local at sp. v0 = the last
// call's result.

// --- 0x088285AC and 0x088286B8 ---
// (a0, a1, a2 = a selector, a3 = an argument) A local at sp+0xC (or sp+4) is built by 0x088248E4 and its object at
// +0x14 goes through a first pair of calls, its result into another local that is released; the other path builds a
// local at sp+4, takes the object's word +0x14 and builds a local at sp with `builder(sp, a3)` for `object_maker` and
// `final_target`.
struct member_pair {
    u32 empty_first;
    u32 empty_second;
    u32 builder;
    u32 name;
    u32 object_maker;
    u32 final_target;
};



// 0x08850264 (a0 = a tag): 0x0884FE7C's sibling: a local pair (0x088547C4 / 0x08854678, released) leads through
// 0x088A5D0C to a 0x38-byte block from 0x08B2B5E0 whose 0x38 bytes from +0x258 are copied to its start, then it is
// registered in a global list with 0x08A52AB8(0x08CE2CF8, block, -1, 0x0884F734, 0) and counted at 0x08CE2CEC.
// v0 = the new count.

// --- 0x088566E8 and 0x088569CC ---


// 0x08861B20 (a0 = a pointer to a holder, a1, a2, a3, t0): the holder's words are handed to 0x08894098 (at +0x3F88),
// 0x08893C40 (at +0x3F90, with a3) and 0x088618E8 (with `a1`'s 0x088D6310 lookup); then
// 0x088DFB68(holder[0x5AC], a1, t0, 0, 1) answers a state word, and a nonzero answer sets the byte +0x5A9, the
// word +0x30 of holder[0x5B8] and its four callbacks (+0x2C, +0x24, +0x20, +0x28) before 0x0885E7DC(holder). v0 = the
// state word.


// 0x08873260 (a0 = this, a1 = a flag byte, a2 = a name): the bit 3 of the word +0x100 of the command block at +0x5C
// is set from the flag's low bit and four words at +0x120 are cleared. An empty name goes through a local pair
// (0x08B958A8, released by 0x08B60804 / 0x08B93554); a name goes through 0x08B35F60 and 0x08B945C4 with the block's
// +0x10C. With the flag set, 0x08AF43D0(this + 0xC, block + 0x120) finishes.

// 0x0887A600 (a0 = this): a local at sp+8 is built by 0x08AB85F0 and 0x08AB856C answers two name pointers;
// 0x088756F0(this, 0x08CA0088, the second pointer unless it is empty) answers an object that 0x0886C798 reads a
// value from (the value's header released by 0x08B60804 / 0x08B93554) and 0x0887EE68 sets; a failed lookup leaves
// 0x08D75298 in v0. The local's header is released the same way.

// 0x08890D80 (a0 = this, a1 = a word, a2, a3, t0 = a byte): the word a1 and the byte t0 are stored byte-reversed
// (wsbw) into the structure 0x0888F548 answers, at +0xE0 and +0x64 (the record is big-endian); 0x08890CC8 and
// 0x08B2DEE4 run first (its v1 and v0 go byte-reversed to +0x18 / +0x1C), then 0x08890068 and 0x0889095C(this, 0).
// 0x088DF13C(a2, a3) answers a record: its byte-reversed pointer at +0xC45 puts its word +0x7C at +0x7C, its 16 words
// +0x80 are copied, and the word +0x7C is written byte-reversed to +0x78, +0x88 and as 0xFFFF to +0x70.

// 0x0897AEE4 (a0, a1, a2 = a count, a3 = a pointer to a member): with a count above zero, the member's virtual +0xC
// fills a local at sp+0x10; 0x089C9C34 builds a local at sp+8 and 0x089C4C20 looks the count word up in it, its
// answer put through 0x08A44D9C(sp+4, answer, word at sp+0xC, 1) and released. The sp+0x10 header is released
// (0x08B60804 / 0x08B8542C).


// --- 0x08849408, 0x08849628, 0x08849738, 0x08849A7C, 0x08849E5C, 0x08849F6C ---


} // namespace
} // namespace new_batch_17_p33
} // namespace gt::game

#define NEW17(address, name, kind) GT_DECOMP(address, gt::game::new_batch_17_p33::name, gt::ReturnKind::kind)
NEW17(0x08A9DEE4u, func_08A9DEE4, Word);
