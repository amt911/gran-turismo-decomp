// Main-session batch 181: 29 functions the earlier main-session batches could not get through the gate with useful
// inputs (many were drafted in batch 10 and never verified), re-read from `tools.disasm` and written as structured C.
// Two families make up most of it:
//   * the container insert GT's parameter tables use everywhere: build a temporary key object on the frame, look the
//     object up, convert it, and assign the value into *a0 through an insert helper (three orderings, plus the float
//     and the custom 0x0881F048);
//   * destructor-shaped bodies: two vtable stores, a container block released through 0x08B60804 / 0x08B8542C, and a
//     chain of virtual calls, sometimes ending in a tail call.
// The rest are walks, an element-wise copy, two 64-bit logical operations, a container push and a vector clear.
// No names: none has evidence. Unverified drafts: the synthetic gate decides which of them register.
// Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main181.txt (one line per address).
// Left out: 0x08B5AA30 — its failing path jumps back into 0x08B62498 (an assert that does not return) and then into
// the same block again, so the CFG has no exit; batch 10 left it out for the same reason.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_181_p4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3 in order;
// what is not passed stays as the caller had it). Afterwards v0 is the callee's, as after the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same with float arguments ($f12, $f13, ...). Returns $f0; v0 / v1 afterwards are the callee's.
float call_with_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// The callee-saved registers a body keeps values in (the harness compares s0-s7 and $f20-$f30, so the caller's values
// have to come back).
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

s32 signed_byte(Runtime &rt, u32 address) {
    return static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address)));
}
void put_byte(Runtime &rt, u32 address, u32 value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}

// ---------------------------------------------------------------------------------------------------------------
// The container-insert family. Every member builds a temporary key object on the frame with `create`, looks the
// object up with `lookup`, converts it and inserts the value next to it, then destroys what it built. Three orders
// exist; the insert always ends by assigning the slot into *a0 (skipped when the destination already is the slot).
// ---------------------------------------------------------------------------------------------------------------

// create(&temporary at sp + 4, a1) → lookup(object) → destroy(temporary) → convert(object) → insert(&slot at sp, value).
struct LookupInsert {
    u32 create;
    u32 lookup;
    u32 convert;
    u32 insert;
    u32 null_text;  // the assert's text when the lookup found nothing
};

void lookup_insert(Runtime &rt, AllegrexContext &ctx, const LookupInsert &plan) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    call_set(rt, ctx, plan.create, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {plan.null_text});
    const u32 found = call_set(rt, ctx, plan.lookup, {object});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 value = call_set(rt, ctx, plan.convert, {found});
    call_set(rt, ctx, plan.insert, {frame.at(0u), value});
    if (destination != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// create(&temporary at sp, a1) → lookup(object) → convert(object) → make(&value at sp + 4, value) → assign → destroy.
struct PairInsert {
    u32 create;
    u32 lookup;
    u32 convert;
    u32 make;
    u32 null_text;
};

void pair_insert(Runtime &rt, AllegrexContext &ctx, const PairInsert &plan) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 slot = frame.at(4u);
    call_set(rt, ctx, plan.create, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {plan.null_text});
    const u32 found = call_set(rt, ctx, plan.lookup, {object});
    const u32 value = call_set(rt, ctx, plan.convert, {found});
    call_set(rt, ctx, plan.make, {slot, value});
    if (destination != slot) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
}

// The same second order with a float value: `convert` returns it in $f0, and it goes to `make` in $f12.
void pair_insert_float(Runtime &rt, AllegrexContext &ctx, u32 create, u32 lookup, u32 convert, u32 make,
                       u32 null_text) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 slot = frame.at(4u);
    call_set(rt, ctx, create, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {null_text});
    const u32 found = call_set(rt, ctx, lookup, {object});
    const float value = call_with_floats(rt, ctx, convert, {found}, {});
    call_with_floats(rt, ctx, make, {slot}, {value});
    if (destination != slot) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
}

// 0x0882F370 (a0 = the destination): 0x088297A8(sp + 4, a1), 0x088294D0(object), destroyed, 0x0885FCA4(object) and
// 0x08A97A6C(sp, value) assigning into *a0.

// 0x0882F52C: the same with the conversion 0x0885E9B8.

// 0x08843D64 (a0 = the destination): the temporary at sp, the value at sp + 4: 0x088435A8(sp, a1), 0x08843404,
// 0x088D46B8 and 0x08A85B1C(sp + 4, value).

// 0x08851390: the same with 0x088547C4 / 0x08854678 / 0x088A5A90.

// 0x08856CB0: the same call chain again; only the assert's text is this table's.

// 0x088579E8: the float variant of that chain (0x088A5AE4 returns $f0, 0x08A87EEC takes it in $f12).

// 0x0881F048 (a0 = the destination): a temporary at sp + 4 (0x0881BD98), the object it holds converted by
// 0x0881B068, 0x0881C89C(sp, converted, 0) assigning into *a0 (when it is not sp), then the temporaries destroyed.

// ---------------------------------------------------------------------------------------------------------------
// Destructor-shaped bodies: two vtable stores, the container block at `block_offset` released, then the body's own
// calls (or a tail call). 0x08B60804 answers a reference count; only a non-positive answer frees the block.
// ---------------------------------------------------------------------------------------------------------------
void release_block(Runtime &rt, AllegrexContext &ctx, u32 self, u32 block_offset) {
    const u32 block = word(rt, self + block_offset);
    const u32 inner = block - 0xCu;
    if (inner != 0x08D74FD0u) {
        const u32 reference = call_set(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(reference) <= 0) call_set(rt, ctx, 0x08B8542Cu, {inner, ctx.gpr[29]});
    }
}

// 0x089B4008 (a0 = the object): the vtables 0x08CBB320 at *this and 0x08CBB578 at +0x38, 0x08B48804(this + 0x120),
// 0x08A5B9EC(this + 0x11C), the block at +0x118 released, then 0x08A0298C(this).

// 0x089D8C20 (a0 = the object): the vtables 0x08CBCDE0 at *this and 0x08CBCFCC at +0x38, the block at +0x78
// released, then 0x08A101F8(this) and 0x08A5BC54(this, 0xA8, 4).
void func_089D8C20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, {16, 17});
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CBCDE0u);
    put(rt, self + 0x38u, 0x08CBCFCCu);
    release_block(rt, ctx, self, 0x78u);
    call_set(rt, ctx, 0x08A101F8u, {self});
    call_set(rt, ctx, 0x08A5BC54u, {self, 0xA8u, 4u});
}

// 0x08869148 (a0 = the object): the members at +0x1BC and +0x1C0 each get their virtual at +0x30 (a1 = 0) and at +0x10;
// the first also its virtual at +0; the last call is the +0x1C0 member's virtual at +0, as a tail call.
void func_08869148(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 tail_target = 0u;
    u32 tail_argument = 0u;
    {
        SavedRegisters saved(ctx, {16});
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 0x1BCu);
        call_indirect(rt, ctx, word(rt, word(rt, first) + 0x30u), {first, 0u}, {});
        const u32 second = word(rt, self + 0x1C0u);
        call_indirect(rt, ctx, word(rt, word(rt, second) + 0x30u), {second, 0u}, {});
        call_indirect(rt, ctx, word(rt, word(rt, word(rt, self + 0x1BCu)) + 0x10u), {word(rt, self + 0x1BCu)}, {});
        call_indirect(rt, ctx, word(rt, word(rt, word(rt, self + 0x1C0u)) + 0x10u), {word(rt, self + 0x1C0u)}, {});
        call_indirect(rt, ctx, word(rt, word(rt, word(rt, self + 0x1BCu))), {word(rt, self + 0x1BCu)}, {});
        tail_argument = word(rt, self + 0x1C0u);
        const u32 table = word(rt, tail_argument);
        tail_target = word(rt, table);
        ctx.gpr[2] = table;
        ctx.gpr[25] = tail_target;
    }
    tail_call(ctx, tail_target, {tail_argument});
}

// 0x08AA9744 (a0 = the object): the vtable 0x08CD5358 at *this, 0x08C2FBF8 over the three words at +0x38 / +0x3C /
// +0x40 (sp is its scratch), then the vector at +0x38 freed with 0x08A5BC54 (its size from the word distance, rounded
// down to a multiple of four), the containers at +0x20 and +8 destroyed with their words at +8, and +4 with 0x08A5B9EC.

// 0x08B5156C (a0 = the object, a1 / a2 = two arguments): the vtable 0x08CDAC58 at *this, 0x08B51508(this) stored at
// +0x14, a 0x28-byte node from 0x08B62344 filled by 0x08B52238(node, a1, a2, table) and stored at +0xC20, then the
// words at +0xC, +4 and +8 cleared.

// ---------------------------------------------------------------------------------------------------------------
// The one-off bodies.
// ---------------------------------------------------------------------------------------------------------------

// 0x08C2C4E0 (a0 = first, a1 = last, a2 = source): every 0xC-byte element from first on (stopping at last) gets
// 0x08A6A23C(element, source), the source's word at +4 at +4 and — unless the element's +8 already is the source's —
// the source's word at +8 through 0x08A5BAD8(element + 8, that word). v0 is the last call's answer, or element + 8 when
// the assign was skipped (the `addiu v0` before the branch).

// 0x08875CD0 (a0 = the owner): 0x08B796C4(owner)'s word at +4 is formatted into a 0x400-byte buffer with 0x08B78180,
// its length comes from 0x08B35F60 and, while the cursor stays inside the buffer, the trailing bytes below 0x21 are
// zeroed walking back from the end; 0x08875AD8(owner, buffer) then gets it (v0 = its answer).

// 0x088D3D10 (a0 = the object, a1 = the record): 0x088D2F9C(a0, a1), then the record's word at +0 through 0x088DA4B0;
// a null answer returns the object. Otherwise 0x088FDD68(answer) gives the float stored at +0x18 and handed to
// 0x088D390C(answer's object at +0x61C, object, object + 0xC, 6, f12 = it, f13 = 0); 0x088FD9D0(answer) stores its
// answer at +0x1C and the byte 1 at +0x20. v0 = the object.

// 0x089ABA7C (a1 = the key, a2 = the count, a3 = the source): with a positive count 0x089A354C(sp + 4, source, count)
// makes a value and its word is read in the destroy call's delay slot; 0x089AB370(sp, key) then makes the record at
// sp (asserted at 0x08CA50C4) and 0x089AAB80(record, value) gets it, then sp is destroyed.

// 0x08A13900 (a0 = the object, a2 / a3 = arguments): under 0x08B34888(object + 0x10), 0x08ACCE9C(object + 0x240, 0,
// a2, a3); a non-null answer sets the bytes at +0x1F7 / +0x1F8 and clears the four bytes at +0x1FA; v0 = the answer,
// read after 0x08B34B24 releases the guard.

// 0x08A5ECF4 (a0 = the object, a1 = the destination, a3 = the source): the 64-bit word at +0x18 of the object ANDed
// with what the object at *a3 returns from its virtual at +0x50 (v0 / v1); 0x08A5DEE8(sp, a1, low, high) builds the
// value, then it is assigned into *a1 and destroyed.

// 0x08A5EE14: the same with an exclusive OR.
void func_08A5EE14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[7];
    SavedRegisters saved(ctx, {16, 17, 18, 19});
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, source);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0080u});
    ctx.gpr[3] = word(rt, object);  // the vtable: the high word of a method that returns none
    const GuestResult limits = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x50u), {object}, {});
    call_set(rt, ctx, 0x08A5DEE8u, {frame.at(0u), limits.a1, low ^ limits.v0, high ^ limits.v1});
    if (destination != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08A83FB8: the exclusive OR again, with 0x08A83160 making the value and this module's assert text.

// 0x08A886C8 (a0 = the object, a1 = the destination, a3 = the source): the flag is "the object's float at +0x14 is
// <= what the object at *a3 returns from its virtual at +0x54" ($f20 is saved and restored); 0x08A97A6C(sp, flag)
// makes the value, which is then assigned into *a1 and destroyed.

// 0x08A9D8AC (a0 = the key, a1 = the object, a2 = the value): under the object's +0x4C lock, 0x08A76AB4(key,
// 0x08CF6ED8) and 0x08A7BFD0(object's word at +0x38, key, value) (asserted at 0x08CB2570); v0 = the key after the lock
// releases.
void func_08A9D8AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    SavedRegisters saved(ctx, {16, 17, 18, 19});
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = object + 0x4Cu;
    call_set(rt, ctx, 0x08B344E0u, {lock});
    call_set(rt, ctx, 0x08A76AB4u, {key, 0x08CF6ED8u});
    const u32 member = word(rt, object + 0x38u);
    if (member == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2570u});
    call_set(rt, ctx, 0x08A7BFD0u, {member, key, value});
    call_set(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[2] = key;
}

// 0x08AD156C (a0 = the object): the object holds at most four records of 80 bytes from +0x80. When the count at
// +0x1C0 is below four it is incremented (the store sits in the call's delay slot), 0x08B4E734(new, previous) runs on
// the two records and the three floats at +0x40 / +0x44 / +0x48 are copied to the new one; v0 = the new record + 0x40.
// A full object changes nothing and answers the new record's offset instead (the `addiu` the test leaves in v0).

// 0x08B018A4 (a0 = the table's owner, a1 = an index): the record is the word at +0 of a0 plus 240 bytes per index.
// When bit 7 of its u16 at +0xE2 is set, the halfword index is pushed into the container at a0 + 0x2C — the cursor at
// +0x30 is compared with +0x34, a full container goes to 0x08C47EA4(container, cursor, &half), otherwise the half is
// stored and the cursor reloaded and advanced by two (a null cursor becomes 2, as the branch-likely pair leaves it) —
// and the bits 0x2084 are cleared, that being v0. A clear bit changes nothing and answers 0.

// 0x08B10D34 (a0 = the object): the word at +0x5C's first word through 0x08B0DD88 decides; when it answers zero
// nothing else runs and v0 = 0. Otherwise the object's virtual at +0x6C(self, inner), 0x08B10CC4(self, inner),
// 0x08B10A40(inner), 0x08B0E31C(inner) and a tail call of inner's virtual at +0x24.

// 0x08B11EA0 (a0 = the object, a2 = the destination, a3 = the limit): the object's virtual at +0x9C(self),
// 0x08B17A98 and 0x08B35F60 turn into an amount; below the limit 0x08B7BB6C(destination, member) runs and s4 = 1, else
// 0; 0x08B17AA8 releases the first result and v0 = s4.
void func_08B11EA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[6];
    const u32 limit = ctx.gpr[7];
    SavedRegisters saved(ctx, {16, 17, 18, 19, 20});
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[20] = 0u;
    const u32 first = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x9Cu), {self}, {}).v0;
    const u32 member = call_set(rt, ctx, 0x08B17A98u, {first});
    const u32 amount = call_set(rt, ctx, 0x08B35F60u, {member});
    if (amount < limit) {
        call_set(rt, ctx, 0x08B7BB6Cu, {destination, member});
        ctx.gpr[20] = 1u;
    }
    call_set(rt, ctx, 0x08B17AA8u, {first});
    ctx.gpr[2] = ctx.gpr[20];
}

// 0x08B32138 (a1 = the output): 0x08C7AF10(sp) answers a status; a negative one leaves v0 = 0. Otherwise the word at
// sp goes to the output, the words at sp + 4 and sp + 8 to +4 and +8, the word at sp + 0x8C to +0xC and the two bytes
// at sp + 0x90 to +0x10 and +0x11 (the `lwl`/`lwr` and `swl`/`swr` pairs are aligned copies), and v0 = 1.
void func_08B32138(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    SavedRegisters saved(ctx, {16, 31});
    GuestFrame frame(ctx, 0xB0u);
    const u32 status = call_set(rt, ctx, 0x08C7AF10u, {frame.at(0u)});
    if (static_cast<s32>(status) < 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 first = frame.at(0u);
    const u32 second = first + 0x4u;
    const u32 out_second = out + 0x4u;
    const u32 out_tail = out + 0xCu;
    put(rt, out, word(rt, first));
    put(rt, out_second, word(rt, second));
    put(rt, out_second + 0x4u, word(rt, second + 0x4u));
    put(rt, out_tail, word(rt, frame.at(0x8Cu)));
    put_byte(rt, out_tail + 0x4u, rt.memory().load8(frame.at(0x90u)));
    put_byte(rt, out_tail + 0x5u, rt.memory().load8(frame.at(0x91u)));
    ctx.gpr[2] = 1u;
}

// 0x08B42618 (a0 = the object, a1 = the first argument, a2 = the output, a3 = a flag byte): the member at +0xB0's
// virtual at +0x3C(member, a1) answers v0 / v1, stored at the output's +8 and +0xC; 0x08B3FF90(sp, a1 + 0x12) and
// 0x08B3FA3C(sp, 0x4E9D) build the argument at sp, and the member's virtual at +0x64(member, output, sp, flag) ends it.

// 0x08B641D0: 0x08C7AAD0(0x08CB5B6C, 0x200, 0, 0) makes the node stored at 0x08D721B8; the list head at 0x08CE1F30
// becomes the node (its word at +4 the old head), the head being empty first built by 0x08B77B1C(0x08B64188).
// v0 = 0x08D721B8.
} // namespace
} // namespace new_batch_main_181_p4
} // namespace gt::game

// 0x08B5AA30 was left out: its failing path jumps back into 0x08B62498 (an assert that does not return) and then
// into the same block again, so the body has no exit the C can mirror.
#define MAIN181(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_181_p4::name, gt::ReturnKind::kind)
MAIN181(0x08869148u, func_08869148, Word);
MAIN181(0x089D8C20u, func_089D8C20, Word);
MAIN181(0x08A5EE14u, func_08A5EE14, Word);
MAIN181(0x08A9D8ACu, func_08A9D8AC, Word);
MAIN181(0x08B11EA0u, func_08B11EA0, Word);
MAIN181(0x08B32138u, func_08B32138, Word);
