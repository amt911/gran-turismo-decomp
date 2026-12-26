// Main-session batch 10: 77 functions the extra seeds made emittable, hand-written as structured C from `tools.disasm`.
// Most of them are one family GT's parameter tables use everywhere: build a temporary key object on the frame, look the
// object up, destroy the temporary, convert the result and assign it into a container (an insert). The rest are
// destructor-shaped bodies (vtable stores, one release, a tail call), small list walks, an unaligned record copy and a
// handful of one-off getters/compare predicates.
// No names: none has evidence. Unverified drafts: the synthetic gate decides which of them register.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_10 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3 in order; what
// is not passed stays as the caller had it). Afterwards v0 is the callee's, as after the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same with float arguments ($f12, $f13, …). Returns $f0; v0 / v1 afterwards are the callee's.
float call_with_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// The callee-saved registers a body keeps values in (the harness compares s0-s7, so the caller's values come back).
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0) {
        for (const unsigned reg : registers) {
            if (count_ < 8u) {
                registers_[count_] = reg;
                values_[count_] = ctx_.gpr[reg];
                ++count_;
            }
        }
    }
    ~SavedRegisters() {
        while (count_ != 0u) {
            --count_;
            ctx_.gpr[registers_[count_]] = values_[count_];
        }
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned registers_[8];
    u32 values_[8];
    unsigned count_;
};

void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// `wsbw`: the bytes of a word reversed.
u32 swapped(u32 value) { return __builtin_bswap32(value); }

// ---------------------------------------------------------------------------------------------------------------
// The container-insert family.
//
// Two orders exist. In the first one the temporary key object sits at sp + 4 and the value slot at sp; the second one
// builds the temporary at sp and the value at sp + 4. Both end by assigning the slot into *a0 (skipped when the
// destination already is the slot) and destroying what they built.
// ---------------------------------------------------------------------------------------------------------------

// What the value inserted is: the looked-up object itself, the object `convert` returned plus an offset, or a byte of it.
enum class Value : std::uint8_t { Object, Offset, ByteAt };

// The first order: create → lookup → destroy(temporary) → convert → insert(sp, value).
struct LookupInsert {
    u32 create;    // (temporary): builds the key object
    u32 lookup;    // (object) → the object looked up
    u32 convert;   // 0: the object itself is the value
    Value kind;
    u32 offset;    // WordAt / ByteAt: from the converted object
    u32 insert;    // (&slot, value)
    u32 null_text; // the assert's text when the lookup found nothing
};

// The second order: create(sp) → lookup → convert → make the value at sp + 4 → assign → destroy(sp + 4), destroy(sp).
struct PairInsert {
    u32 create;
    u32 lookup;
    u32 convert;   // 0: none
    u32 convert2;  // 0: none (applied to the first convert's result)
    u32 make;      // (&value, value)
    u32 null_text;
};

// 0x0882F370, 0x0882F52C, 0x0882F674, 0x0882FCF4, 0x0882FD88, 0x08833AFC: the same plan for the same lookup, only the
// conversion differs (this table's values are all built by its own accessors).
// 0x088333C0: the converted object plus 0xC is the value.
// 0x088512FC: the conversion returns a float, inserted as one.

// 0x0882FB48: the only member of the family that converts before it destroys the temporary: 0x0885EDF8 returns the
// record and the value is its byte at +0x5BA.

// The second order, whose value slot is at sp + 4.
// 0x089B9794 and 0x08A024C8: the temporary at sp + 8, a word of the looked-up object at sp, the value at sp + 4.

// 0x089BA264: the temporary at sp, the value of the object's virtual at +0x114 at sp + 4, the slot at sp + 8.

// 0x0881F048 (a0 = the destination): a temporary at sp + 4 (0x0881BD98), the object it holds converted by
// 0x0881B068, 0x0881C89C(sp, converted, 0) assigning into *a0 (when it is not sp), then the temporaries destroyed.

// 0x08869BB4 (a0 = the object, a1 = the key, a2 = the value, f12 = the amount): under the object's lock (0x08B344E0)
// finds the entry at +0x1B0 with 0x0886A020, takes its member 4 with 0x0886A9A0, and 0x08B93734's object gets
// 0x0887051C(0, amount, 0); then 0x08B3457C releases the lock in a tail call.

// 0x088E59A0 (a0 = the object): the two members at +0 and +4 each get their virtual at +0x10 and have +0x530 cleared,
// the second only when it exists; then 0x08B08D54 / 0x08B08D84 on the first's word at +0xA8, its virtual at +0x38 and
// v0 = (its result != 0).

// 0x089BEE8C (a1 = the key, a2 = the count, a3 = the source): with a positive count the object at *a3's virtual at
// +0x3C decides the flag (nonzero); the record 0x089BEE4C(sp, key) then gets the flag at +0x2AC.

// 0x08A13900 (a0 = the object, a2 = argument, a3 = argument): under 0x08B34888(object + 0x10),
// 0x08ACCE9C(object + 0x240, 0, argument, argument); a non-null answer sets four bytes of the object and clears a word;
// v0 = the answer, after 0x08B34B24 releases it.

// 0x08A5ECF4 (a0 = the object, a1 = the destination, a3 = the source): v1 = the AND of the object's 64-bit word at
// +0x18 with what the object at *a3 returns from its virtual at +0x50; 0x08A5DEE8 makes the value at sp and assigns it.

// 0x08A5EE14: the same with an exclusive OR.

// 0x08A83FB8: the exclusive OR again, with 0x08A83160 making the value.

// 0x08A886C8 (a0 = the object, a1 = the destination, a3 = the source): the flag is "the object's float at +0x14 <=
// what the object at *a3 returns from its virtual at +0x54"; 0x08A97A6C(sp, flag) makes the value and assigns it.

// 0x08A9D8AC (a0 = the key, a1 = the object, a2 = the value): under the object's +0x4C lock,
// 0x08A76AB4(key, 0x08CF6ED8) and 0x08A7BFD0(object's word at +0x38, key, value); v0 = the key after the lock releases.

// 0x08B10D34 (a0 = the object): the word at +0x5C's first word through 0x08B0DD88 decides; when it answers zero
// nothing else runs and v0 = 0. Otherwise the object's virtual at +0x6C, 0x08B10CC4(object, inner), 0x08B10A40(inner),
// 0x08B0E31C(inner), and a tail call of inner's virtual at +0x24.

// 0x08B11EA0 (a0 = the object, a2 = the destination, a3 = the limit): the object's virtual at +0x9C, 0x08B17A98 and
// 0x08B35F60 turn into an amount; below the limit 0x08B7BB6C(destination, member) runs and v0 = 1, else 0;
// 0x08B17AA8 releases the first result.

// 0x08B87CAC (a0 = the object, a destructor): the vtable 0x08CB88A8 is stored at *this, the block at +0x44 (its -0xC
// not being 0x08D74FD0) released through 0x08B60804(block - 4, -1) and, unless that answered positive,
// 0x08B8542C(block - 0xC, sp); then 0x08B87B60(this + 0x2C, word +0x34), 0x08B87AB0(this + 0x14, word +0x1C) and
// 0x08A780B0(this).

// 0x08BDA64C (a0 = first, a1 = last): a range shorter than 0x88 elements is only handed to 0x08BDA574 in a tail call;
// otherwise 0x08BDA574(first, first + 0x80) runs and every 8-byte element from first + 0x80 on goes through
// 0x08BDA4F0(element, sp, element + 8) with the pair copied to sp first. v0 = the last call's result.

// 0x08BEE82C (a0 = the list head, a1 = the key): walks the list from word(a0) while 0x089FD6E0(key, node's word at +8)
// answers nonzero: 0x08B5C094(node), 0x08A5B9EC(node + 8) and 0x08A5BC54(node, 0xC, 4) free it. A head that is the
// list itself returns it; otherwise v0 = the node that closed the walk.

// 0x08C2C4E0 (a0 = first, a1 = last, a2 = source): every 0xC-byte element from first on (stopping at last) gets
// 0x08A6A23C(element, source), the source's word at +4 at +4, and — unless the element is the source — the source's
// word at +8 through 0x08A5BAD8(element + 8, that word).

// 0x08869148 (a0 = the object): the members at +0x1BC and +0x1C0 each get their virtual at +0x30 (a1 = 0) and at +0x10;
// the first also its virtual at +0; the last is a tail call of the +0x1C0 member's virtual at +0.

// 0x08875CD0 (a0 = the owner): 0x08B796C4(owner)'s word at +4 formats into a 0x400-byte buffer with 0x08B78180, its
// length comes from 0x08B35F60 and the trailing bytes below 0x21 are zeroed walking back from the end (while still
// inside the buffer); 0x08875AD8(owner, buffer) then gets it. v0 = its result.

// 0x088D3D10 (a0 = the object, a1 = the record): 0x088D2F9C(a0, a1), then the record's word at +0 through
// 0x088DA4B0; a null answer returns the object. Otherwise 0x088FDD68(answer) fills the float at +0x18 and, with
// 0x088D390C(answer's word at +0x61C, object, object + 0xC, 6, f12 = it, f13 = 0), 0x088FD9D0(answer) stores the word
// at +0x1C and the byte 1 at +0x20. v0 = the object.

// 0x089ABA7C (a1 = the key, a2 = the count, a3 = the source): with a positive count, 0x089A354C(sp + 4, source, count)
// gives a value; 0x089AB370(sp, a1) then makes the record at sp, and with one, 0x089AAB80(record, value) runs.

// 0x089D8C20 (a0 = the object, a destructor): the vtable 0x08CBCDE0 at *this and 0x08CBCFCC at +0x38, the block at
// +0x78 released like 0x08B87CAC does, then 0x08A101F8(this) and 0x08A5BC54(this, 0xA8, 4).

// 0x08B32138 (a1 = the output): 0x08C7AF10(sp) returns a negative status into v0 = 0; otherwise word(sp) at the
// output, the two words from sp + 4 at +4 and +8, the word from sp + 0x8C at +0xC and the two bytes from sp + 0x90 at
// +0x10 and +0x11 (the `lwl`/`lwr` and `swl`/`swr` pairs are aligned copies here), v0 = 1.

// 0x08B42618 (a0 = the object, a1 = the first argument, a2 = the output, a3 = a flag byte): the member at +0xB0's
// virtual at +0x3C(member, a1) gives v0 / v1, stored at the output's +8 and +0xC; 0x08B3FF90(sp, a1 + 0x12) and
// 0x08B3FA3C(sp, 0x4E9D) build the argument at sp, and the member's virtual at +0x64(member, output, sp, flag) ends it.

// 0x08B641D0: 0x08C7AAD0(0x08CB5B6C, 0x200, 0, 0) makes the node stored at 0x08D721B8; the list head at 0x08CE1F30
// becomes the node (its word at +4 the old head), the head being empty first built by 0x08B77B1C(0x08B64188).
// v0 = 0x08D721B8.

} // namespace
} // namespace new_batch_main_10
} // namespace gt::game

#define MAIN10(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_10::name, gt::ReturnKind::kind)
