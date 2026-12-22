// New batch 20: small functions (76-82 instructions each) that the extra seeds made emittable, written by hand from
// `tools.disasm`, one function per original body. Delay slots are read as "before the branch / call"; a register set in a
// `jal`'s delay slot is set before the call. The callee-saved registers the original keeps values in are set where the
// asm sets them (a callee may read them) and put back at the end; `v0` (or `f0` for the float ones) ends as the asm
// leaves it on every exit path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_20_p16 {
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
// The same, with `v1` and `f0` too (a callee that never writes `v1` leaves it, and a float callee answers in `f0`).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A call whose arguments are floats ($f12-...) and whose answer may be in $f0.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// s0-s7 and fp are callee-saved: the body sets them like the original and the caller's values come back.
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

// $f20-$f31 are callee-saved the same way.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// 0x08927D14 (a0 = this, a1 = a cursor object): 0x089273D8(this) answers a holder whose virtual +0x0C is tested with 1
// and, when that is zero, again with 0x40; a caller with a non-negative word at this + 0x1FB0 then carries on. The
// counter at cursor + 8 moves by one (down for a nonzero answer, up for zero) and is clamped into [0, cursor + 4 - 1];
// 0x08927BE4(this, cursor, 0, answer) runs and, when it answers nonzero, 0x089274C8(this, cursor) too. Three flags are
// cleared, cursor + 0xC receives cursor + 8 and v0 ends as that word (or as what the bailing path held).

// 0x089396F8 (a0 = a reader, a1 = a packed bit source, a2 = the byte destination): the top two bits of the byte at a1
// pick the path. Kind 1 ends in a jump to 0x08B79A88(destination, a1 + 1, word(reader's + 4's + 0x18)); kinds 0 and 2
// first ask 0x089396D8(reader, byte & 0x3F) for a value and pass it on the same way. Kind 2 then unpacks that many bits
// of a1 + 1, copying the bytes at a1 + 1 + ceil(count / 8) whose bit is set, and answers 0 (or (count & 7) != 0 when
// count <= 0); any other kind answers 2.

// 0x08A4F784 (a0 = a descriptor, a1 = a command block, a2 = a 16-bit selector): 0x08A4F5C0(selector, a1, selector, a3)
// answers a word plus a second register; the word goes to a3 and the low halfword of the second to sp + 4.
// 0x08C7ACB0(a1, selector, sp + 0x20, word) formats it, then the descriptor's word + 8 is mtlo'd and the halfword at
// descriptor + 0x12 madd's against the word's high half (<< 3) into the offset. 0x08B36018(offset, 0, count) clears that
// many bytes, 0x08C7ACA8(a1, selector, sp + 8, 0, 0, byte + 4, byte + 5) fills the output area, and four bytes plus two
// halfwords go to word(descriptor + 0xC) + offset. v0 = the halfword read from sp + 0x50.

// 0x08A74B34 (a0 = an object, a1 = a formatter state): builds the string at sp + 4 with 0x08AAB5DC(sp + 4, a1) and
// 0x08AABA8C(sp + 4, 0x08CB0C94). The word at a1 + 0x14 is resolved (a zero one is reported through
// 0x08A5BB7C(0x08CB0CA4) first) to its word + 0x14, which 0x08A7BDB0 turns into text; the pieces are appended with
// 0x08AABA8C, 0x08A5D454(a1) and 0x08AABA8C, and 0x08B88F44(a0, 0x08AAB540(sp + 4)) finishes. The word at sp + 4, unless
// it is the empty-string marker 0x08D74FD0, is released with 0x08B60804(word - 4, -1) and, when that answers <= 0,
// 0x08B8542C(word - 0xC, sp). Answers a0.

// 0x08ACE7A8 (a0 = this): 0x08C7ADA8(this + 0x1C0) looks a list up (zero ends the function), 0x08C7ADA0(this + 0x1C0,
// answer, answer) reports a code; a negative or zero one finishes with 0x08ACE768(this). The arrays at this + 0x328
// (records of 0xEC from this + 0x334) and at this + 0x32C (records of 0xF0 from this + 0x420) are walked with
// 0x08ACD4F0 and 0x08ACD8B4. v0 ends 0, or the word at this + 0x32C when that is <= 0.

// 0x08AD31E0 (a0 = this): 0x08AD16C0(this) and 0x08AD1098(this + 0x1D0) reset the members; the float 50.0 goes to
// this + 0x260, 1.0 to +0x250..+0x268, the byte 1 to this + 0x27A and zeros to this + 0x26C..+0x279, then
// 0x08AD0FAC(this + 0x27C). 0x08B62344(0xA0) allocates, 0x08AD6AB8(allocation, 0x80, 0x18) sets it up and it goes to
// this + 0x29C with the table 0x08D77268 at + 4 (the first use stores 0x08CD6CF0 there under 0x08B6441C/0x08B64494).
// 0x08C3DECC(this + 0x2A4), 0x08B28DCC(this + 0x40B0) and the float 1.0 at this + 0x240 finish; v0 is the last call's.

// 0x08B1A284 (a0 = this): 0x08B2E924(this) then 0x08B1A17C(this), which is the function's real work.

// 0x08BA8C48 (a0 = this): the vtable 0x08CC1918 is stored, the array ending at this + 0x28 (records of 0xC before
// this + 0x4C) is walked from the end with 0x08BA76B8(record, record + 4, &flag) and each held object released with
// 0x08B35254; then the vtable 0x08CC18E0, the reference counts at node + 4 and node + 8 of the node at this + 0x1C
// (each one released with the virtual at +8 / +0xC when it drops to zero), 0x08B8E5D8(word + 8, word + 0xC, sp),
// 0x08B35254(word(this + 8)) and the vtable 0x08CBF518 finish. v0 = 0x08CBF518.

// 0x08C2605C (a0 = an owner, a1 = a list node, a2 = a word): 0x08A5BC20(0x18, 4, a2, a3) allocates a copy; its members
// at +0x10 and +0x14 are copied from the node's (+0x10 with 0x08A6972C, +0x14 with 0x08A76ABC), the node's word and the
// given word go to +0 and +4, and the node's +0xC child (if any) is copied with a recursive call at this address. The
// node's +8 chain is walked the same way, each new copy linked through +8 and back through the previous node's +4.
// v0 = the first copy.
u32 clone_nodes(Runtime &rt, AllegrexContext &ctx, u32 address, u32 second_copy) {
    const u32 owner = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 word_value = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    u32 argument2 = word_value;  // $a2 as the asm leaves it between the calls
    ctx.gpr[20] = owner;
    ctx.gpr[16] = node;
    ctx.gpr[17] = word_value;
    const u32 created = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u, argument2, extra});
    ctx.gpr[19] = created;
    call(rt, ctx, 0x08A6972Cu, {created + 0x10u, node + 0x10u});
    call(rt, ctx, second_copy, {created + 0x14u, node + 0x14u});
    put(rt, created + 0xCu, 0u);
    put(rt, created, word(rt, node));
    put(rt, created + 4u, word_value);
    put(rt, created + 8u, 0u);
    const u32 child = word(rt, node + 0xCu);
    if (child != 0u) {
        argument2 = created;
        put(rt, created + 0xCu, call(rt, ctx, address, {owner, child, created}));
    }
    u32 next = word(rt, node + 8u);
    if (next == 0u) {
        ctx.gpr[2] = created;
        return created;
    }
    u32 previous = created;
    do {
        const u32 copy = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u, argument2, extra});
        ctx.gpr[16] = copy;
        ctx.gpr[18] = previous;
        call(rt, ctx, 0x08A6972Cu, {copy + 0x10u, next + 0x10u});
        call(rt, ctx, second_copy, {copy + 0x14u, next + 0x14u});
        put(rt, copy + 0xCu, 0u);
        const u32 grandchild = word(rt, next + 0xCu);
        put(rt, copy + 4u, previous);
        put(rt, copy + 8u, 0u);
        put(rt, copy, word(rt, next));
        put(rt, previous + 8u, copy);
        argument2 = copy;
        if (grandchild != 0u) put(rt, copy + 0xCu, call(rt, ctx, address, {owner, grandchild, copy}));
        next = word(rt, next + 8u);
        previous = copy;
    } while (next != 0u);
    ctx.gpr[2] = created;
    return created;
}

// 0x0881BAC0 (a0 = this, a1..a3 and t0 = a key plus a destination index): the 30 records of 8 bytes from this + 0x354
// are scanned: 0x088A5EE0(record) answers two words and 0x088A6164(record) a third; a record whose pair is the pair -1
// ends the search, one whose words are (a2, a3) and whose third is the saved t0 answers 0. A pair of -1 with a negative
// index reports through 0x0881ACC0(this, 1, 1) and uses index 0x1D; an exhausted scan does the same. Then
// 0x088A79AC(sp, 0), 0x088A58A4(sp, a2, a3), 0x088A599C(sp, t0), 0x088A6C18(this + 0x354 + index * 8, sp) and
// 0x088A7548(sp) run and v0 = 1.

// 0x088CFB14 (a0 = this, a1 = an object): 0x088DA788(word(this), word(this + 0x10)) answers a pointer whose float and
// this's +0x144 go to 0x088CFA9C(this, f12, f13) -> f22, then 0x088CF414(this, float(this + 0x140)) -> this + 0x114 and
// 0x088CF4AC(this, f22) writes +0x114 and +0x120. The object's virtual +0x1C -> 0x088CF4F8(this, f0) -> this + 0x118,
// 0x088CF554(this) -> this + 0x11C. The product of this's +0x114, +0x120 and +0x118, scaled by that and by 1000 and
// 1/60, is compared with zero: above it 0x088CF5F4(this, f12, f22, f14) runs, else this + 0xBC is cleared. Answers the
// scaled product (or zero) in f0.

// 0x088DE740 (a0 = this): 0x088D6FD4(this, 0, 0, -1) starts it, then the loop asks 0x088D9F80(this) for the count while
// the counter is below it: each entry at word(this + 0xC0) + index * 0x2F8 whose byte + 0x2B4 is set and that
// 0x088E85E8 accepts gets this's word + 0x90 and + 0x94 through 0x088D9C24, its +0x2C8 set to 1, the answers at +0x2D0
// and +0x2D4 and the byte cleared, then 0x088D9BBC(this, 0, 0) runs. 0x088E7690(word(this + 0x594)) when present,
// 0x088DC1B8(this, 3), the virtual +0x6C of word(this + 0x148) and the virtual +0x18 of word(this + 0x14C) when present
// finish, then bytes this + 0x21 and this + 0x1E are cleared. v0 is the last virtual call's answer.

// 0x088EAC34 (a0 = this, a1 = a flag byte): 0x538's virtual +0x9C decides whether to go on. The 0x234-byte block at sp is
// cleared (0x08B36018), 0x08B08A88/0x08B089F8/0x08B08AC0/0x08B08A70 on word(this + 0xA8) fill the head of it (the word at
// sp, the byte at sp + 4, a 0x20-byte string at sp + 5 through 0x08B7C830 and 0x088D4808, a copy at sp + 0x25 through
// 0x08B79A88), sp + 0x228 gets that word, sp + 0x22C a halfword and sp + 0x230 this. Then the virtual +0x28 of the 0x538
// object's vtable runs with (0x538 object, sp, word(this + 0xA8), word(word(this + 0xA8)+0x28), word(this + 0xA8)'s copy,
// flag); when it answers nonzero the words at this + 0x560..0x574 are cleared. Answers 1 or 0.

// 0x08978248 (a0 = a scratch object, a1 = a scene, a2 = a count, a3 = a four-pointer block, f12 = a value): when a2 is
// below 4 only the destructor of the scratch object at sp runs. Otherwise the four pointers at a3.. are each checked
// (0x08A5BB7C(0x08CA2F94) for the scene, 0x08CA2F84 for a pointer) and their virtual +0x54 read: the four floats go to
// 0x089772E0(the scratch object's word, f12..f15) and then the scratch object is released with 0x08A5B9EC(sp).

// 0x089CDC0C (a0 = this, a1 = an object, a2 = a key): with a key, 0x089BB6C0(sp + 8, key) then 0x08969244(sp + 0xC, sp + 8)
// and the release of sp + 8; the object at sp + 0xC must be there (0x08A5BB7C(0x08CA6984) otherwise) and 0x0896A7B0 takes
// it with 1, 0x089CDA4C(this, object, sp + 0xC) and 0x089CD49C(sp + 4, this) run, the object at sp + 4 is released with
// 0x0896A35C(sp + 4, 0, 0, this + 0x158, this + 0x15C) after its 0x08CA6984 check, and sp + 4 and sp + 0xC are released.
// Without a key 0x08969188(sp, 0x08CF6ED8), 0x089CDA4C(this, object, sp) and the release of sp run. v0 is the last
// 0x08A5B9EC answer.

// 0x08B3E908 (a0 = this): the 0x320 bytes at this are copied to this + 0x320, then the word(this + 0x644) - 1 entries
// after it are ordered: entry i's (word, word + 4) is compared with the entries after it as `sign-extended word i` against
// their 64-bit (low, high) pair, the first one that is not below it is moved to slot i (its low word and sign), and entry
// i goes to that slot. Answers the address (this + 8 * slot) of the last move, or word(this + 0x644) - 1 when that is <= 0.

// 0x08B66D54 (f12 = a value): 0x08B6A1AC() answers f21 (the caller's registers are passed on). With the mode word at
// 0x08C96698 not -1 and 0x08B6ECB0(f12 = the value) answering 0, 0x08B663A4(f12 = the value) is compared with the float at
// 0x08CB62B4: above it the 0x28-byte request at sp is built (word flags 1, 1, 0, 0, 0, the table 0x08CB5E3C at sp + 4 and
// 0x08B70F28's answer at sp + 8 and sp + 0x10) and 0x08B6E524(sp) decides: with word(sp + 0x20) set, 0x08B77D40 answers a
// slot that gets that word and 0x08B71EC8(word(sp + 0x18), word(sp + 0x1C)) finishes; without it the slot gets 0x21 first.
// A mode of 2 goes straight to the 0x21 path. Answers f0 (f21 on the early exits).

// 0x08B73D9C (a0 = a scene, a1 = a holder): a table of 306 bytes from 0x08D72BB4 is walked against the words at a0 and
// word(a1 + 0x74), four bytes at a time; a pair of non-zero, different words goes to 0x08B79A88(left, right, byte). When
// word(a0 + 0x74) is zero the answer is (word(word(a1 + 0x74)) - word(a0 + 0x4CC)) + word(a1 + 0x4E4); when it is not,
// zero. A byte 4 at table + 0x1D instead makes a1's + 0x74 point at a1 + 0x4CC (first case) or reports through
// 0x08B77B04. v0 = a0 (zero) on the plain path.

// 0x08BC97C8, 0x08BD2378 and 0x08BD5108 (a0 = this, the vtable word differs): this's word + 0x10 is released with
// 0x08B34888; while its word + 0x2C is zero, 0x08B34B24 runs, the object at word(holder + 0x38) is released through its
// first virtual with word(holder + 0x34) and both words cleared, then 0x08B28BE0 and 0x08B64654; otherwise the count at
// +0x2C drops, and at zero the pair at +0x34/+0x38 moves out (the second released through its virtual +8 with the first,
// the first through its virtual +0) and 0x08B34C1C runs when the byte at +0x30 is set. The vtable 0x08CBF488 finishes and
// is v0.
void release_holder(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    const u32 holder = word(rt, self + 0x10u);
    ctx.gpr[16] = holder;
    put(rt, self, vtable);
    call(rt, ctx, 0x08B34888u, {holder});
    if (word(rt, holder + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {holder});
        ctx.gpr[18] = holder + 0x34u;
        const u32 held = word(rt, holder + 0x38u);
        if (held != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, held)), {held, word(rt, holder + 0x34u)});
            put(rt, holder + 0x38u, 0u);
            put(rt, holder + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {holder});
        call(rt, ctx, 0x08B64654u, {holder});
    } else {
        u32 first = 0u;
        u32 second = 0u;
        put(rt, holder + 0x2Cu, word(rt, holder + 0x2Cu) - 1u);
        if (word(rt, holder + 0x2Cu) == 0u) {
            const u32 held = word(rt, holder + 0x34u);
            if (held != 0u) {
                second = word(rt, holder + 0x38u);
                first = held;
                put(rt, holder + 0x34u, 0u);
                put(rt, holder + 0x38u, 0u);
            }
            if (rt.memory().load8(holder + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {holder});
        }
        call(rt, ctx, 0x08B34B24u, {holder});
        if (first != 0u) call_indirect(rt, ctx, word(rt, word(rt, first) + 8u), {first});
        if (second != 0u) call_indirect(rt, ctx, word(rt, word(rt, second)), {second, first});
    }
    put(rt, self, 0x08CBF488u);
    ctx.gpr[2] = 0x08CBF488u;
}

// 0x08BE427C (a0 = a list head): each node of the circular list from word(a0) is released. Its child chain at node + 0x18
// (next through +4) is walked: 0x08BBD1B8(node + 0x18, &child) answers a pair kept in the stack block, then the child's
// virtual +4 runs. The pointer at node + 0x10 has its count at +8 dropped and, at zero, is released through its virtual
// +0xC; the word at node + 8, unless it is the empty-string marker 0x08D75298, is released with 0x08B60804(word - 4, -1)
// and, when that answers <= 0, 0x08B93554(word - 0xC, sp); then 0x08B35254(node).

// 0x088331F4 (a0 = an object, a1 = a name, a2 = a count, a3 = a pointer to it): with a positive count the target's virtual
// +0x54 is read (f20) and 0x088297A8(sp + 8, name) -> the string at sp + 8 (0x08A5BB7C(0x08C9A2F8) when missing) ->
// 0x088294D0 -> 0x0885EDF8, and 1000 * f20 truncated goes to its +0x648 as a float. Without one 0x088297A8(sp + 4, name),
// 0x088294D0, 0x0885EDEC -> (word + 0x648 as an integer) / 1000, 0x08A87EEC(sp, f12) and, when a0 is not sp, 0x08A5BAD8(a0,
// word(sp)). The string at sp + 4 or sp + 8 is released with 0x08A5B9EC either way.

// 0x088D4014 (a0 = an output record, a1 = a holder, a2 = an index): 0x088D2F9C(sp) and 0x088DB5C4(word(a1)) run, then
// 0x088D9F80(word(a1)) answers a count. With 0x088DB5C4's answer zero, 0x088D3E98(a0) runs and a0 comes back. Otherwise
// the count (1 when it is <= 0) and the index clamped below it scale 0x088FB028's answer, divided by the count, and
// 0x088D390C(word(word(a1) + 0x61C), sp, sp + 0xC, 6) fills the block that the record copies; its byte +0x20 is 1.

// 0x08905BE0 (a0 = this): word(this) is replaced by this and the byte distance self - old word(this) is the argument of
// 21 member initialisers (0x08BD2BD8 for +4, +8, +0xC, +0x10, +0x14 and +0x78, 0x08BD2C68 for +0x18, 0x08BD2BF0 for +0x4C,
// 0x08BD2C94 for +0x64 and +0x68, 0x08BD2CB8 for +0x58, 0x08BD2C08 for +0x40, 0x08BD2CDC for +0x28..+0x3C,
// 0x08BD2D00 for +0x74, 0x08BD2C20 for +0x7C, 0x08BD2D24 for +0x80), then 0x08BD2C38(this + 0x84, distance) finishes.

// 0x0892A454 (a0 = a vector, a1 = a record, a2 = unused): 0x0892A424(sp + 4, a1) prepares, the record's index word(a1) is
// kept and compared (unsigned) with (word(a0 + 4) - word(a0)) / 28: below it 0x08BDEE7C(a0, word(a0) + index * 28,
// word(a0 + 4)) runs, otherwise 0x08BDF434(a0, index - count, sp + 4). Then 0x08BDD7C8(word(sp + 0x14), word(sp + 0x18),
// sp + 1), the release of word(sp + 0x14), 0x08BDD7B8(word(sp + 8), word(sp + 0xC), sp) and the release of word(sp + 8);
// the record's own table (word(a1)) is walked with 0x0892A37C(word(a0) + i * 0x1C, word(word(a1 + 4) + i * 4)).

// 0x0898B0E0 (a0 = an output name, a1 = a holder): 0x089896CC(sp + 0xC, a1) answers the record at sp + 0xC (0x08CA39F0 is
// reported when it is missing), whose floats +0x1EC and +0x1F0 are kept. 0x08A98C1C(sp + 8, 2) formats one, the output name
// is released (0x08A5BAD8 when it is not sp + 8) and 0x08A5B9EC(sp + 8) runs. word(a0) begins a second string: 0x08A87EEC
// (sp + 4, f20) then the virtual at word(word(a0)+0x88) with (a0, 0, sp + 4), released; the same with f21 into sp and the
// virtual with (a0, 1, sp), then sp, sp + 8 and sp + 0xC are released.

// 0x0899000C (a0 = this): bit 14 of word(this + 0xE0) is taken out and kept, the words at +0x220 and +0x224 cleared, the
// block at +0x4A8..+0x4C0 zeroed (the word +0x4B4 is 1), the bytes at +0x1F4 and +0x166 set to 1, +0x168 and
// +0x16C cleared, this + 0x120 gets 1 and 0x40000 is ORed into +0xE0. Then the 0x80 slots from this + 0x228 are each
// formatted with 0x08B855E0 and their string released (0x08B60804(word - 4, -1) and 0x08B8542C(word - 0xC, sp) when it
// answers <= 0, the empty-string marker 0x08D74FD0 skipped). Bit 14 comes back at the end. v0 = the word it stores there.

// 0x08996CBC (a0 = this): word(this + 0x20) is cleared and 0x08996A18(sp + 0x18, this, f12 = 0) runs. Then 8 times
// (f = 0.125, 0.25, ..., 1.0) 0x08996A18(sp + 0x20, this, f) gives a 3-float vector that 0x08B4AC30(sp + 0x10,
// sp + 0x10, sp + 0x18) and 0x08B4A708(sp + 0x10) reduce to a length; it accumulates into this + 0x20 as f20 + sqrt. A last
// 0x08996A18(sp, this, 1.0) vector goes the same way and is added. f0 = the total.

// 0x08A3676C (a0 = a cursor object, a1 = a name, a2 = a count, a3 = a pointer): 0x08A354EC(sp + 0xC, a1). With a positive
// count the pointer's virtual +0xC(sp + 0x10, pointer) runs, 0x08A354EC(sp + 8, name), 0x08A35160(word(sp + 8),
// word(sp + 0x10)), the release of sp + 8 and the release of word(sp + 0x10) unless it is 0x08D74FD0 (0x08B60804 + maybe
// 0x08B8542C). With a count of zero 0x08A354EC(sp + 4, name), 0x08A35160(word(sp + 4), 0x08CAD024) and the release of
// sp + 4. The cursor object is released with 0x08A5B9EC either way.

// 0x08A8A034 (a0 = a cursor object, a1 = a name, a2 = a selector, a3 = a pointer): with selector 1 the pointer's virtual
// +0xC(sp + 4, pointer) runs, 0x08B855E0(sp + 8, sp + 4), the release of word(sp + 4) unless it is 0x08D74FD0 (0x08B60804
// + maybe 0x08B8542C(sp + 1)), then 0x08A89AA0(sp + 0xC, name) (0x08CB1B60 when it is missing), 0x08A89F54(word(sp + 0xC),
// sp + 8), and the release of sp + 0xC and of word(sp + 8) (0x08B60804 + maybe 0x08B8542C); without the selector
// 0x08A89AA0(sp + 0xC, name) and 0x08A89F54 go straight through. The cursor is not released here.

// 0x08ACECFC (a0 = this): the vtable 0x08CD6B28 is stored; 0x08B2EE10(this + 4, 2, 0x300) and 0x08B2EE10(this + 0x18, 2,
// 0x303) build two tables, 0x08B2EDD4(this + 0x2C, 0x08CB49D4) a third, 0x08B0CC04(this + 0x40) runs, the bytes at
// this + 0x160 and +0x162 are cleared, 0x08B28DCC(this + 0x164), word(this + 0x244) = this + 0x240, the words at +0x300,
// +0x30C, +0x314, +0x31C, +0x328, +0x32C and +0x330 are cleared, 0x08B28D34 on +0x334, +0x360, +0x38C, +0x448 and +0x474,
// 0x08B28DCC on +0x3B8, +0x420 and +0x4A0, word(this + 0x510) = 4, +0x514 = -1, +0x518 = 0, 0x08B2EEB8 on +4, +0x18 and
// +0x2C, 0x08C7AD70() and word(this + 0x240) = 0.

// 0x08B03CE4 and 0x08B047D0 (a0 = this, a1/a2 and a3 = a record, t0 = a vtable holder): the signed halfword at a3 + 4 is
// the row count; a row is 84 bytes from word(this + 0x60) and the slot is word(this) + t2 * 240 (t2 being one of a1/a2).
// The walk starts at the row and follows the signed halfword at row + 0x52 as the next row index: a row whose byte +0x50
// is below 3 calls the virtual +8 of word(t0) with (t0, slot, call_second, float +0x34, float +0x24, float +0x2C) first.
// The 16 words at sp (0x0..0x3C) are filled with (word(sp + 0x10), this + 0x60, word(this + 0x60) + index * 84, 0).
void traverse_rows(Runtime &rt, AllegrexContext &ctx, u32 call_second, u32 stride, u32 first_offset, u32 second_offset,
                   u32 frame_base) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[8];
    ctx.gpr[9] = self;
    ctx.gpr[10] = stride;
    ctx.gpr[20] = call_second;
    ctx.gpr[19] = holder;
    const s32 rows = signed_half_at(rt, ctx.gpr[7] + 4u);
    if (rows < 0) return;
    const u32 slot = word(rt, self) + ctx.gpr[10] * 240u;
    const u32 base = word(rt, self + 0x60u);
    const u32 table = base + static_cast<u32>(rows) * 84u;
    ctx.gpr[17] = self + 0x60u;
    ctx.gpr[18] = slot;
    const u32 spare = word(rt, frame_base + 0x10u);
    put(rt, frame_base + 0x34u, ctx.gpr[17]);
    put(rt, frame_base + 0x38u, base);
    put(rt, frame_base + 0x3Cu, 0u);
    put(rt, frame_base + 0x24u, ctx.gpr[17]);
    put(rt, frame_base + 0x28u, base);
    put(rt, frame_base + 0x2Cu, 0u);
    put(rt, frame_base + 0x14u, ctx.gpr[17]);
    put(rt, frame_base + 0x18u, base);
    put(rt, frame_base + 0x1Cu, 0u);
    put(rt, frame_base + 0x4u, ctx.gpr[17]);
    put(rt, frame_base + 0x8u, base);
    put(rt, frame_base + 0xCu, 0u);
    put(rt, frame_base + 0x30u, spare);
    put(rt, frame_base + 0x20u, spare);
    put(rt, frame_base + 0u, spare);
    u32 row = table;
    for (;;) {
        if (row == 0u) return;
        if (rt.memory().load8(row + 0x50u) < 3u) {
            call_indirect(rt, ctx, word(rt, word(rt, holder) + 8u),
                          {holder, slot, call_second, row + first_offset, row + second_offset},
                          {float_at(rt, row + 0x34u), float_at(rt, row + 0x24u), float_at(rt, row + 0x2Cu)});
        }
        const s32 next = signed_half_at(rt, row + 0x52u);
        if (next < 0) return;
        row = word(rt, self + 0x60u) + static_cast<u32>(next) * 84u;
    }
}

// 0x08B136A8 (a0 = a 0x40-byte output record, a1 = a name, a2 and a3 kept in the record): a 0x10-byte request at sp + 0x58
// (buffer sp + 0x64, size 0x80, count 0) goes through 0x08B1262C and 0x08B23A70(0x08CB4BD4) and 0x08C7A848(sp) reads it;
// a negative answer answers 0. Otherwise the record is cleared (0x08B36018) and filled with word(sp + 8), word(sp + 0x10),
// +0x14, +0x18, +0x1C, +0x24 = word(sp + 0xC) and +0x30..+0x3C, then a2 and a3. A 60-byte hash loop over the table
// 0x08CD7EC8 (word(table + 4 * (byte ^ (hash >> 24))), hash = that ^ (hash << 8)) ends with the byte-swapped hash at
// the record's +0x3C. Answers 1, or 0 when the read failed.

// 0x08BA7990 (a0 = this): the vtable 0x08CC1918 is stored, the records of 0xC below this + 0x4C are walked from the end
// with 0x08BA76B8(record, record + 4, &flag) and each held object released with 0x08B35254; then the vtable 0x08CC18E0,
// the counts at node + 4 and node + 8 of word(this + 0x1C) (each virtual +8 / +0xC run when one drops to zero),
// 0x08B8E5D8(word + 8, word + 0xC, sp), 0x08B35254(word(this + 8)), the vtable 0x08CBF518 and 0x08B64654(this).

// 0x08BC207C (a0 = this): the 0xC word is the holder. When it has word +0x110, 0x08905A94(holder, 0) runs; then
// 0x08BC0750(word + 0x118, word + 0x11C, sp) and the release of word + 0x118; the counts at word + 0x114's +4 and +8 drop
// (the virtuals +8 and +0xC run at zero). Then this's word + 0x10, +0x6C is locked and 0x08B34888 runs, 0x08B2CE7C(record + 8,
// holder), 0x08B2D1A8(record + 8), and when its answer differs from word(record + 0x68) 0x08B34CA0(record + 0x6C);
// 0x08B34B24(record + 0x6C) and 0x08BBEA18(word(this + 0x10) + 0x98, record) finish.

// 0x08C2E3D8 (a0 = a member-pointer holder, a1 = an output string, a2 = an argument block, a3 and t0 = more): the
// pointer-to-member at holder + 0x18 is resolved (a virtual when bit 0 is set, else a plain offset into word(a2)) and
// called with 0x08AA27A4(sp + 0xC, t0) as its argument; the one at holder + 0x20 is resolved the same way and called with
// the answer. Then 0x08C2DC0C(sp + 8, sp + 4) converts, the output string is replaced (0x08A5BAD8), sp + 8 and sp + 4 are
// released and the string at sp + 0xC is released (0x08B60804 + maybe 0x08B8542C).
void func_08C2E3D8(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    ctx.gpr[19] = frame.at(0xCu);
    ctx.gpr[18] = output;
    ctx.gpr[17] = holder;
    ctx.gpr[16] = argument;
    call(rt, ctx, 0x08AA27A4u, {frame.at(0xCu), ctx.gpr[8], ctx.gpr[6], ctx.gpr[7]});
    const u32 block = word(rt, argument);
    // `sra` in the asm is arithmetic: the offsets are the signed halves of the stored words.
    const u32 first_step = word(rt, holder + 0x18u);
    const u32 first_offset = static_cast<u32>(static_cast<s32>(first_step) >> 1);
    const u32 first_adjust = word(rt, holder + 0x14u);
    u32 first_target;
    if ((first_step & 1u) != 0u) {
        first_target = word(rt, word(rt, block + first_offset) + first_adjust);
    } else {
        // asm: `j` delay slot `addu $v0, $a1, $zero`, so the call goes through the adjustment word itself.
        first_target = first_adjust;
    }
    const u32 answer = call_indirect(rt, ctx, first_target, {block + first_offset, first_adjust});
    const u32 second_step = word(rt, holder + 0x20u);
    const u32 second_offset = static_cast<u32>(static_cast<s32>(second_step) >> 1);
    u32 second_target;
    if ((second_step & 1u) != 0u) {
        second_target = word(rt, word(rt, answer + second_offset) + word(rt, holder + 0x1Cu));
    } else {
        second_target = word(rt, holder + 0x1Cu);
    }
    ctx.gpr[17] = frame.at(4u);
    ctx.gpr[16] = frame.at(8u);
    call_indirect(rt, ctx, second_target, {frame.at(4u), answer + second_offset, frame.at(0xCu)});
    call(rt, ctx, 0x08C2DC0Cu, {frame.at(8u), frame.at(4u)});
    // The `beq` delay slot loads a1 on both paths: the next call sees it when the replace is skipped.
    ctx.gpr[5] = word(rt, frame.at(8u));
    if (output != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {output, ctx.gpr[5]});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    call_result(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const u32 text = word(rt, frame.at(0xCu));
    ctx.gpr[16] = text - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (text - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(call_result(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) <= 0)
            call_result(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0u)});
    }
}
// func_08C2E3D8 with other constants:
void func_08C2CC88(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    ctx.gpr[19] = frame.at(0xCu);
    ctx.gpr[18] = output;
    ctx.gpr[17] = holder;
    ctx.gpr[16] = argument;
    call(rt, ctx, 0x08AA27A4u, {frame.at(0xCu), ctx.gpr[8], ctx.gpr[6], ctx.gpr[7]});
    const u32 block = word(rt, argument);
    // `sra` in the asm is arithmetic: the offsets are the signed halves of the stored words.
    const u32 first_step = word(rt, holder + 0x18u);
    const u32 first_offset = static_cast<u32>(static_cast<s32>(first_step) >> 1);
    const u32 first_adjust = word(rt, holder + 0x14u);
    u32 first_target;
    if ((first_step & 1u) != 0u) {
        first_target = word(rt, word(rt, block + first_offset) + first_adjust);
    } else {
        // asm: `j` delay slot `addu $v0, $a1, $zero`, so the call goes through the adjustment word itself.
        first_target = first_adjust;
    }
    const u32 answer = call_indirect(rt, ctx, first_target, {block + first_offset, first_adjust});
    const u32 second_step = word(rt, holder + 0x20u);
    const u32 second_offset = static_cast<u32>(static_cast<s32>(second_step) >> 1);
    u32 second_target;
    if ((second_step & 1u) != 0u) {
        second_target = word(rt, word(rt, answer + second_offset) + word(rt, holder + 0x1Cu));
    } else {
        second_target = word(rt, holder + 0x1Cu);
    }
    ctx.gpr[17] = frame.at(4u);
    ctx.gpr[16] = frame.at(8u);
    call_indirect(rt, ctx, second_target, {frame.at(4u), answer + second_offset, frame.at(0xCu)});
    call(rt, ctx, 0x08C2C9C0u, {frame.at(8u), frame.at(4u)});
    // The `beq` delay slot loads a1 on both paths: the next call sees it when the replace is skipped.
    ctx.gpr[5] = word(rt, frame.at(8u));
    if (output != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {output, ctx.gpr[5]});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    call_result(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const u32 text = word(rt, frame.at(0xCu));
    ctx.gpr[16] = text - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (text - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(call_result(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) <= 0)
            call_result(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0u)});
    }
}

// 0x08836FD4 (a0 = an output string, a1 = a name, a2 = a count, a3 = a pointer, t0 = a second output): with a positive
// count the pointer's virtual +0xC(sp + 0xC, pointer) runs (0x08C9B798 when it is missing), 0x08B20A54(word(sp + 0xC),
// 0x08CE2BCC, -1) writes to t0 and word(sp + 0xC) is released (the 0x08D74FD0 marker skipped, 0x08B60804, maybe
// 0x08B8542C(sp + 1)). Without a count 0x08B20968(0x08CE2BCC, word(t0)) and 0x08B85EB8(sp + 4, answer, sp + 2) and
// 0x08A6D2D4(sp + 8, sp + 4) produce the string at sp + 8, which replaces a0 (0x08A5BAD8), and sp + 8 and word(sp + 4) are
// released.

// 0x088EC42C (a0 = this, a1 = a parameter): a 0x40-byte block at sp + 0x28 is cleared and this's virtual +0x18(this, 0)
// answers a pair kept at sp + 0x48 / +0x4C with the byte at sp + 0x32 set to 0xFF. 0x08B0979C(), 0x08B09974() ->
// 0x08B7C830(sp + 0x33, answer, 0x11), 0x08B09F98(sp) and 0x08B09530(sp) prepare the scene, then the virtual +0x68 of
// word(this + 0x538) runs with (that object, the halfword at this + 0x584, 0x08CA0AC0, 0, sp + 0x28, 0). Its answer is
// s3, the virtual +0x90 answers the index, and the virtual +0x70(s3) the value stored at this + 0x598 + index * 4 and
// s3 at + 0x5A8 under the lock at this + 0xEC. 0x08B09290(sp) releases the block.

// 0x089B4614 (a0 = an output string, a1 = an object, a2 = a container): 0x08A7BDB0(object) answers a name that
// 0x08B85EB8(sp + 8, name, sp + 3) converts and 0x08B88F44(sp + 0xC, sp + 8) copies; 0x08BEED1C(sp + 0xC, 0x08CA573C, 2)
// appends the separator. 0x089BD5D4(container) + 0x130 is copied to sp + 4 and 0x08B89124(a0, sp + 0xC, sp + 4) joins
// them. sp + 4, sp + 0xC and sp + 8 are released (0x08B60804 + maybe 0x08B8542C per block). Answers a0.

// 0x089CB2B4 (a0 = this): the vtables 0x08CC9FD8 and 0x08CCA230 (at +0x38) are stored and the four containers at
// +0x150, +0x144, +0x138 and +0x12C are released: 0x08C01F00 (the first two) or 0x08BEEA84 (the last two) on the block's
// begin and end, then 0x08A5BC54 on the block when its begin is set (the byte distance for the first two, the word count
// times four for the last two). 0x08A0DD40(this) finishes.

// 0x08A39E64 (a0 = this, a1 = a buffer): 0x08B35F60(a1) answers the length. Up to 10 times: the remaining room is
// 0x100 - word(this + 0x20); when the whole buffer fits it is copied into this + 0x14 under the lock at this + 0x124
// (0x08C1B60C) and 0x08B2E2B8(0x4E20) finishes; otherwise 0x08B35DA0(room) takes that much, 0x08B7C830(copy, buffer,
// room) fills it, this + 0x14 gets it under the lock, 0x08B35254(copy) releases it, the buffer advances and the loop asks
// again after 0x08B2E2B8(0x4E20).

// 0x08A44E1C, 0x08A44F5C and 0x08A95378 (a0 = a record, a1 = an output string, a2 unused, a3 = a pointer): the virtual at
// +0xD8 of a0 and of word(a3) are compared (0x08CADDF4 / 0x08CB211C reported for the second when missing); equal ones run
// the virtual +0xDC(a0, 0) and the virtual +0xDC(pointer, 0), 0x08B36170 copies word(a3)'s text, 0x08A97A6C(sp + 4,
// answer < 1 or answer != 0) writes it to the output and sp + 4 is released; different ones write 0 or 1 through
// 0x08A97A6C(sp, ...). The block is released with 0x08A5B9EC either way.
void compare_records(Runtime &rt, AllegrexContext &ctx, u32 message, bool flag_when_not_less, u32 mismatch_value) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 pointer_slot = ctx.gpr[7];
    ctx.gpr[20] = output;
    ctx.gpr[19] = pointer_slot;
    ctx.gpr[18] = record;
    const u32 first = call_indirect(rt, ctx, word(rt, word(rt, record) + 0xD8u), {record, output});
    ctx.gpr[17] = first;
    const u32 pointer = word(rt, pointer_slot);
    if (pointer == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 second = call_indirect(rt, ctx, word(rt, word(rt, pointer) + 0xD8u), {pointer, output});
    if (first != second) {
        call(rt, ctx, 0x08A97A6Cu, {frame.at(0u), mismatch_value});
        if (output != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        return;
    }
    const u32 left = call_indirect(rt, ctx, word(rt, word(rt, record) + 0xDCu), {record, 0u});
    ctx.gpr[21] = left;
    const u32 pointer2 = word(rt, pointer_slot);
    if (pointer2 == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 right = call_indirect(rt, ctx, word(rt, word(rt, pointer2) + 0xDCu), {pointer2, 0u});
    const u32 compared = call(rt, ctx, 0x08B36170u,
                              {left, right, call_indirect(rt, ctx, word(rt, word(rt, record) + 0xD8u), {record, 0u})});
    if (flag_when_not_less) {
        call(rt, ctx, 0x08A97A6Cu, {frame.at(4u), compared != 0u ? 1u : 0u});
    } else {
        call(rt, ctx, 0x08A97A6Cu, {frame.at(4u), compared < 1u ? 1u : 0u});
    }
    if (output != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

// 0x08A72364 (a0 = this): 0x08B85EB8(sp + 4, 0x08CB0AC8, sp + 1) formats the class name and the virtual +0x108(this, sp + 4)
// runs; the string at sp + 4 is released (0x08B60804 + maybe 0x08B8542C(sp)). 0x08A76A94() answers the new object (released
// with 0x08A5BA08 when nonzero) that replaces word(this + 0x38) (0x08A5B930 on the old one). Then the native registrations
// through 0x08B87108 (0x08CB0AD0 -> 0x08A71F70, 0x08CB0AD8 -> 0x08A7210C, 0x08CB0AE0 -> 0x08A71EC8, 0x08CB0AE8 ->
// 0x08A71F1C) and 0x08B8D51C(0x08CB0AF0, 0x08A724B4, 0).

} // namespace
} // namespace new_batch_20_p16
} // namespace gt::game

#define NEW20(address, name, kind) GT_DECOMP(address, gt::game::new_batch_20_p16::name, gt::ReturnKind::kind)
NEW20(0x08C2E3D8, func_08C2E3D8, Word);
NEW20(0x08C2CC88u, func_08C2CC88, Word);
