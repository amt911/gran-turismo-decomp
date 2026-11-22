// New batch 559 (main session, draft): 14 functions of 388-440 bytes written by hand from `tools.disasm` as structured C
// (if/switch, named typed locals; `G[n]`-style register writes only where the original keeps a value in a callee-saved
// register a callee may read). Not verified yet: the differential gate runs after this draft.
// Delay slots are read as "before the branch / call". A call leaves v0, v1 and a1 as the callee did (a recompiled callee
// may read the caller-saved ones, and one here is called with the a1 the previous call left). v0 ends as the asm leaves
// it on every exit path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_559 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0/v1, a1 and f0 hold the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
         std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address, and leaves v1, a1 and f0 as it did —
// one called here must see the a1 the previous call left.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u8 value) { rt.memory().store8(address, value); }
// `sra $x, value, 31`: the high word of a 64-bit value read as the sign of its low word.
u32 sign_high(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 31); }

// s0-s7 and fp are callee-saved: the body sets them where the original does (a callee may read them) and the caller's
// values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 fp_;
    u32 saved_[8];
};

// A block of `bytes` whole words copied out of the game's rodata into a stack local.
void copy_words(Runtime &rt, u32 from, u32 to, u32 bytes) {
    for (u32 offset = 0u; offset < bytes; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// The counted block a `word + 8` record carries: the block at `pointer` (its base is pointer - 0xC) is skipped when it is
// the shared empty block 0x08D74FD0, or when 0x08B60804(pointer - 4, -1) answers a positive count; otherwise
// 0x08B8542C(base, marker) frees it.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 marker) {
    if (pointer - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {pointer - 0xCu, marker});
}
// A {begin, end, capacity} vector at `vector`: its element destructor takes begin, end and a marker, then the block goes
// with its element count (signed, shifted back up to bytes) at 4 bytes each.
void destroy_range(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 element_destructor, u32 marker) {
    call(rt, ctx, element_destructor, {word(rt, vector), word(rt, vector + 4u), marker});
    const u32 begin = word(rt, vector);
    const s32 count = static_cast<s32>(word(rt, vector + 8u) - begin) >> 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(count) << 2, 4u});
}
// A held object released through 0x08A5B930 when the slot is set.
void release_if_held(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 held = word(rt, slot);
    if (held != 0u) call(rt, ctx, 0x08A5B930u, {held});
}

// The 0x40-byte identity 0x0891B64C writes at sp + 0x80: ones at +0, +0x14, +0x28, +0x3C and zeros at the other twelve
// slots (the translation column is the caller's).
void put_identity_matrix(Runtime &rt, u32 address) {
    put_float(rt, address, 1.0f);
    put_float(rt, address + 0x14u, 1.0f);
    put_float(rt, address + 0x28u, 1.0f);
    put_float(rt, address + 0x3Cu, 1.0f);
    put(rt, address + 0x10u, 0u);
    put(rt, address + 0x20u, 0u);
    put(rt, address + 4u, 0u);
    put(rt, address + 0x24u, 0u);
    put(rt, address + 8u, 0u);
    put(rt, address + 0x18u, 0u);
    put(rt, address + 0xCu, 0u);
    put(rt, address + 0x1Cu, 0u);
    put(rt, address + 0x2Cu, 0u);
}

// 0x0891B64C (a0 = a 3-float output, a1 = an object whose word +8's +0x61C is a matrix, a2 = three floats and three
// angles): 0x088D390C(matrix, sp, sp + 0xC, 6, a2 + 4 and a zero second float) fills three floats and three angles;
// 0x08B4E648(sp + 0x40) starts a matrix that takes the three floats in its translation column and an identity with the
// three angles (0x08B4E9D4, 0x08B4F3B0, 0x08B4F2E4, 0x08B4F47C) composes; a second identity whose translation is a2's
// first float goes through 0x08B4E9D4 again and 0x08B4A774(sp + 0x28, matrix, {0, 0, 0, 1}) answers the output. v0 = a0.

// 0x08A75738 (a0 = this, a1 = a holder whose word 0's word +4 is an object, a2 = a name, a3 = an argument):
// 0x08A98220(this, holder, name, argument) runs and this's vtable word becomes 0x08CD3AE8; 0x08A7F8E8(&local, name, 0,
// 0x08CB0D94), 0x08B88F44(&second, &local) and 0x08BEED1C(&second, 0x08CB0D94, 2) run, the object goes the same way (0x08B35F60
// gives its size) into a third local that 0x08A69654(this + 0x14, &third) takes, the three locals' blocks are released
// (markers sp + 2, sp + 1, sp) and 0x08A76ABC(this + 0x18, argument) finishes.
void func_08A75738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 name = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    SavedRegisters saved(ctx);
    ctx.gpr[21] = argument;      // s5
    ctx.gpr[20] = self;          // s4
    ctx.gpr[19] = holder;        // s3
    ctx.gpr[17] = frame.at(4u);  // s1
    ctx.gpr[16] = name;          // s0
    call(rt, ctx, 0x08A98220u, {self, holder, name, argument});
    put(rt, self, 0x08CD3AE8u);
    call(rt, ctx, 0x08A7F8E8u, {frame.at(4u), name, 0u, 0x08CB0D94u});
    call(rt, ctx, 0x08B88F44u, {frame.at(8u), frame.at(4u)});
    call(rt, ctx, 0x08BEED1Cu, {frame.at(8u), 0x08CB0D94u, 2u});
    const u32 object = word(rt, word(rt, holder) + 4u);
    ctx.gpr[18] = object;  // s2
    call(rt, ctx, 0x08B88F44u, {frame.at(0xCu), frame.at(8u)});
    const u32 size = call(rt, ctx, 0x08B35F60u, {object});
    call(rt, ctx, 0x08BEED1Cu, {frame.at(0xCu), object, size});
    call(rt, ctx, 0x08A69654u, {self + 0x14u, frame.at(0xCu)});
    release_counted(rt, ctx, word(rt, frame.at(0xCu)), frame.at(2u));
    release_counted(rt, ctx, word(rt, frame.at(8u)), frame.at(1u));
    release_counted(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    call(rt, ctx, 0x08A76ABCu, {self + 0x18u, argument});
}

// 0x08872940 (a0 = a 3-float output, a1 = this): 0x0886B920(this's word +8, 0x08C9F8A0, 0) answers an object and this's
// word +0x5C a record whose word +0x10 selects the output: 2 takes this + 0x2C's three floats, 3 the same after
// 0x08B4AA68(output, output, this + 0x20) and a normalize (0x08B4A720 then 0x08B4A5E8 with the record's word +0x14 over
// the length), the others (and a missing object for a selector below 2) leave it zero, and a selector below 2 with an
// object takes its +0x28 virtual(object, sp, 0x08C9F8A4) answer's three floats at sp + 0x30. 0x08B4AA34(output, output,
// record + 0x18) applies the record's matrix last, on every path. v0 = the output.

// 0x088CB668 (a0 = this, a1 = a pointer to an object, a2 = an object that may be null, a3 = a 3-float output, f12 = a
// scale): the object's virtual +0x1C(this + 0x2C) answers another whose +0x10 virtual fills sp; this's word +0x30 and
// +0x63C word make a record at sp + 0x48 (3, the 2 when the word is 4, the word, 0, the scale, 0) that
// word(this + 0x63C)'s +0x1C then the new object's +8 virtual(object, the +0x63C word, &record) take; 0x089545BC(sp + 0x10)
// runs with the record's floats (its +0x70, +0x74, +0x78), the output gets the first, the third negated and, when present,
// the second after 0x089545BC moved it (else the +0x1C float); a2's virtual +0x18(sp + 0x10) runs (with the record 0x40/0x44
// = this's +0x5F0/+0x5F4 and the byte 0x3C = 1).

// 0x088E6E14 (a0 = this, a1 = a value): 0x088E6D90(this, -1) answers a 64-bit pair that 0x088EF438(this's word 0's word
// +0xAC, 0x50, pair) takes; then 0x088EF430(command, 3, 0x08B09974(0x08B0979C())), 0x088EF438(command, 0x18,
// 0x08B08A88, 0), 0x088EF438(command, 5, 0x08B08A70, high), 0x088EF438(command, 6, this's +0x550, high),
// 0x088EF438(command, 4, (this's +0x548 == -1 or == +0x54C) ? 1 : 0, 0), 0x088EF438(command, 1, this's +0x548, high),
// 0x088EF430(command, 0x2E, 0x08B08AA0), 0x088EF438(command, 2, this's +0x54C, high) and 0x088EF438(command, 0x17, a1,
// high) run, and 0x088EF440(command) finishes (a tail call), where `high` is each value's sign word (`sra value, 31`).

// 0x089AFC78 (a0 = this, a1 = an object): 0x08B344E0(0x08CF4A04) locks, 0x08A5BA28(object) runs, object's word +0x138
// gets bit 9 set, 0x089AFA10(this, this + 0x30, this + 0x18) runs and a node record at sp + 0xC (0x08CCFD88, the local at
// sp + 0x14 twice) answers 0x089B9E60's key (it reads no argument) that 0x08BF9104(&tree, &key) looks up: the end node
// (sp + 0x14) or a node with a bigger key (its +0x10) gets a new node through 0x08BF99BC(&tree, the node, {key, 0}). A
// 0xC-byte block (0x08CCEA88, 0x08BF8A7C, 0) goes to the node's word +0x14, 0x089A931C(this, 0x08CCEA78) and object's
// virtual +0x164(this) run, then 0x089A9314(this, 0x08CCEA78), 0x08A5B970(object), 0x08A5BC6C() and
// 0x089FD82C(0x08CCEA78) and 0x08B3457C(0x08CF4A04) finish.

// 0x08A52D3C (a0 = a destination object, a1 = a word kept in a local, a2 = a size that may be negative, a3 = an argument,
// t0 = another argument): 0x08A52AA8(&first, &word) runs; with a non-negative size, 0x08A5BC20(0x44, 4) answers a block that
// 0x08A5B70C(block, &first, size) fills and 0x08A52AB0(&second, block) adopts (the first is assigned the second then
// released). The record at &first gets its +0x15C virtual(0) and its +0x120 virtual, whose answer and a 0x18-byte block
// (0x08A5BC20(0x18, 4)) 0x08A56018(block, 0, answer, a3, t0) takes into a block that 0x08A5BAB8(&third, block) adopts,
// 0x08A57B54(destination, &first, &third, 0) runs and both locals are released. v0 = the destination.
void func_08A52D3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x50u);
    const u32 destination = ctx.gpr[4];
    const s32 size = static_cast<s32>(ctx.gpr[6]);
    const u32 third = ctx.gpr[7];
    const u32 fourth = ctx.gpr[8];
    SavedRegisters saved(ctx);
    ctx.gpr[19] = frame.at(0x14u);        // s3
    ctx.gpr[21] = destination;            // s5
    ctx.gpr[17] = static_cast<u32>(size);  // s1
    ctx.gpr[23] = third;                  // s7
    ctx.gpr[22] = fourth;                 // s6
    ctx.gpr[20] = frame.at(8u);           // s4
    ctx.gpr[18] = frame.at(0xCu);         // s2
    put(rt, frame.at(0x10u), ctx.gpr[5]);
    call(rt, ctx, 0x08A52AA8u, {frame.at(0x14u), frame.at(0x10u)});
    if (size >= 0) {
        const u32 block = call(rt, ctx, 0x08A5BC20u, {0x44u, 4u});
        ctx.gpr[16] = block;  // s0
        call(rt, ctx, 0x08A5B70Cu, {block, frame.at(0x14u), static_cast<u32>(size)});
        put(rt, frame.at(4u), block);
        call(rt, ctx, 0x08A52AB0u, {frame.at(0xCu), frame.at(4u)});
        if (frame.at(0x14u) != frame.at(0xCu)) {
            call(rt, ctx, 0x08A5BAD8u, {frame.at(0x14u), word(rt, frame.at(0xCu))});
        }
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    }
    const u32 record = word(rt, frame.at(0x14u));
    if (record == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF4A8u});
    call_virtual(rt, ctx, word(rt, word(rt, record) + 0x15Cu), {record, 0u});
    const u32 other = word(rt, frame.at(0x14u));
    if (other == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF4A8u});
    const u32 answer = call_virtual(rt, ctx, word(rt, word(rt, other) + 0x120u), {other});
    ctx.gpr[17] = answer;  // s1 holds the virtual's answer, not the block below
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    ctx.gpr[16] = block;  // s0
    call(rt, ctx, 0x08A56018u, {block, 0u, answer, third, fourth});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A5BAB8u, {frame.at(8u), frame.at(0u)});
    call(rt, ctx, 0x08A57B54u, {destination, frame.at(0x14u), frame.at(8u), 0u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
    ctx.gpr[2] = destination;
}

// 0x08AAAB6C (a0 = this, a1 = a key): this's word +4 (0x08A5BB7C reporting 0x08CB30B0 when missing) is the holder;
// 0x08B85EB8(&local, key, &marker) then 0x08C31D6C(this + 8, &local) answer a node: when it differs from this + 0xC, its
// block (word +0x10) and the key's are compared through 0x08B36170 (the counts' difference, the call's non-zero answer
// replacing it) and a negative difference makes a new node: 0x08B88F44(&other, &local), then
// 0x08C335FC(this + 8, node, &other) (its +0x14 word cleared first) and the other's block released. Finally
// 0x08A71B00(holder, word(word(node + 0x14) + 4)) runs and the local's block is released.

// 0x0884EFAC (a0 = a destination object, a1 = passed on, a2 = a count, a3 = an object): 0x0884D660(&local, a1) answers an
// object (0x08A5BB7C reports 0x08C9D198 when missing) that 0x0884D3D8 answers a record for, the local being released; with
// a positive count the object's +0xC virtual(sp + 0x10, object) fills a local whose 8 bytes are copied (0x08B7C830) to
// 0x08896FB0(record) + 0x80 and released; otherwise 0x08B85EB8(&second, 0x08896FB0(record) + 0x80, &marker) and
// 0x08A6D2D4(&third, &second) build a value the destination takes (0x08A5BAD8), and both locals are released.

// 0x08A50400 (a0 = this): two 0x2C-byte blocks copied out of 0x08CDF72C and 0x08CDF700 into sp + 4 and sp + 0x30 get this
// as their first word, and the import at 0x08C7AC98(&first, &status) answers *this (a non-zero status ends it) and
// 0x08C7AC98(&second, &status) this's word +4; then 0x08A4F4D8() runs, 0x08B62344(0x14) answers an object that 0x08A4FD08
// initializes with 0x08CAF384 into this's word +8 (when 0x08A4FB80(object, this's word 0, 0) answers non-zero,
// 0x08A4FA18(object, this's word 0, 0) runs too) and 0x08B62344(0x60) one that 0x08A50EC0 initializes into this's word
// +0xC (0x08A511E0(object, this's word +4) when it is set).

// 0x08A8EC08 (a0 = this): the vtable word 0x08CCD480, two empty-string temporaries (0x08AAE204 with 0x08CF6ED8) released
// into +0x20 and +0x24 (0x08A5BAD8 when the temporary is not the member), the block at +0x74 released, then the members
// released in order: 0x08C2AB00(+0x6C), 0x08C2AB4C(+0x64), 0x08C2AB4C(+0x5C), 0x08C2AB98(+0x54), the vector at +0x44
// (0x08C2AA30 over {begin, end} then its block), 0x08C2B458(+0x3C), 0x08C2B458(+0x34), 0x08A5B9EC(+0x30), 0x08C2AF5C(+0x28),
// 0x08A5B9EC(+0x24), 0x08A5B9EC(+0x20), the vector at +0x14 (0x08C2AD44 then its block) and the base 0x08A780B0(this).

// 0x08A8ED98: byte-identical body to 0x08A8EC08 up to the base release, then the object's own 0x7C-byte block goes
// (0x08A5BC54(this, 0x7C, 4)), and v0 is that call's answer.

// 0x08A5E4E0 (a0 = a record holding a 64-bit value at +0x18/+0x1C, a1 = an output string, a2 = a first value (zeroed
// here), a3 = a pointer to a slot holding the object whose virtual +0x50 answers a second 64-bit value): each 64-bit value
// goes through 0x08B6EE4C(lo, hi, 0, 0) and, when its answer is non-positive, through 0x08B6EE80 of the value the asm
// halves by hand ((lo & 1) | (hi << 31) | (lo >> 1) : hi >> 1 — bit 0 of the low word stays, as the original builds it) and
// 0x08B71328 of that pair twice; the two results go through 0x08B6683C, 0x08B6F1B8 and 0x08A5DEE8(sp, ..., text) into a
// text that the output adopts (0x08A5BAD8 unless it is the local) and the local is released.

// 0x089AE3C4 (a0 = this): the vtable word 0x08CBB598, two members released (0x08B35254 at +0xB0 and +0x58), the container
// at +0x178 destroyed (0x08BF8B64) and the vector at +0x12C disposed of (0x08BF919C with its {begin, end} words, then
// 0x08A5BC54). Two more containers are released (0x08A5B9EC at +0xB8 and +0x68), six held objects at +0x54..+0x40 are
// released in turn (0x08A5B930), the vectors at +0x30, +0x24 and +0x18 are disposed of (0x08BF8B48 + 0x08A5BC54) and the
// base (0x08A780B0) plus the object's own 0x180-byte block finally go.

} // namespace
} // namespace new_batch_main_559
} // namespace gt::game

#define NEW559(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_559::name, gt::ReturnKind::kind)
NEW559(0x08A52D3Cu, func_08A52D3C, Word);
NEW559(0x08A75738u, func_08A75738, Word);
