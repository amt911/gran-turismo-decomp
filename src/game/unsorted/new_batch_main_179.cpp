// New batch main 179: functions the extra seeds made emittable, written by hand from `tools/disasm` as structured C. This
// is a draft batch — nothing here is verified yet; the synthetic cases (input shapes in shapes_main179.txt) and the
// differential gate come later. Families first, one-off shapes after:
//  - the *boxed operators*: the left operand is the half or byte at a0+0x14, the right one the virtual at slot 0x44..0x4C
//    of the object word(a3) points at (called with that object); an operator over both is boxed by 0x08A85B1C / 0x08A97A6C
//    into a stack holder, moved into the caller's holder unless that *is* the frame address, and the frame holder is
//    released. A null object reports the function's message first and is then read anyway, as the original does.
//  - the *insert-range helpers*: the low one or two bits of (end - start) are masked off, two segment moves run, the
//    masked size is taken off the word at this+4, and v0 = start.
//  - the *element copy loop*: 0x28-byte elements with the vtable word 0x08CCE6E0 stored at each destination.
//  - one-offs: destructors that store two vtable words, release a member or a vector's storage and chain into a base
//    destructor, a value-to-bounds table pick, and a release loop over a container.
// Left out of the batch: 0x08B6250C, because it calls 0x08B75B04 — the setjmp body that stores fp/s0-s7/ra and f0-f31
// into the record at head+0x30 — and its control flow (`j` back into the release path after a call that never returns in
// the original) cannot be written with confidence.
// No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_179 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same for a callee that takes its value in $f12; v0/v1/f0 stay as the callee left them.
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float value) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `jalr` through a register that is not $v0 (`jalr $v1`, `jalr $s3`, ...): the callee starts with the $v0 the caller
// holds, which is *not* its own address — only `lw $v0, slot(...); jalr $v0` gives it that (call_indirect above).
u32 call_through(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// --- the boxed operators ---

// Which kind of field a0+0x14 holds (`lhu` or `lbu` in the original).
enum class Operand { UnsignedHalf, UnsignedByte };
// The operator applied to the field and the virtual's answer, each as its instruction does it: `subu`, `and`, `or`, `xor`,
// `sllv` (the shift count masked to five bits by the hardware), `sltu $a1, $v0, $s2` (value below field) and
// `sltu $a1, $s2, $v0` (field below value).
enum class Operator { Subtract, And, Or, Xor, ShiftLeft, ValueBelowField, FieldBelowValue };

u32 operand_at(Runtime &rt, u32 address, Operand operand) {
    return operand == Operand::UnsignedHalf ? rt.memory().load16(address) : rt.memory().load8(address);
}

u32 apply(Operator op, u32 field, u32 value) {
    switch (op) {
    case Operator::Subtract: return field - value;
    case Operator::And: return field & value;
    case Operator::Or: return field | value;
    case Operator::Xor: return field ^ value;
    case Operator::ShiftLeft: return field << (value & 31u);
    case Operator::ValueBelowField: return value < field ? 1u : 0u;
    case Operator::FieldBelowValue: return field < value ? 1u : 0u;
    }
    return 0u;
}

// The shape every member of the family has: a 0x20-byte frame; the field at a0+0x14 and the box word(a3) read before the
// null test; a null box reports `message` (and is read anyway); the box's vtable entry `slot` answers the right operand
// (a0 = the box, and v0 = the entry before the call as after `lw v0, slot($v1); jalr $v0`); `emit(frame, value)` boxes the
// result; the frame's holder is moved into the caller's (a1) unless it already is that address; the frame holder is
// released. v0 = the release's result.
void boxed_operator(Runtime &rt, AllegrexContext &ctx, Operand operand, u32 slot, Operator op, u32 emit, u32 message) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 box = word(rt, ctx.gpr[7]);
    const u32 field = operand_at(rt, self + 0x14u, operand);
    if (box == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, box) + slot), {box});
    call(rt, ctx, emit, {frame.at(0u), apply(op, field, value)});
    if (holder != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {holder, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// --- the insert-range helpers ---

// `ins $s0, $zero, 0, N` clears the low N bits of (end - start); 0x08B79BAC(start, end, this->4 - end) moves the tail;
// `move(tail + start, this->4, sp)` moves the head; this->4 loses the masked size (the word is re-read after the first
// call, as the original reloads it); v0 = start.
void insert_range_move(Runtime &rt, AllegrexContext &ctx, u32 move, unsigned mask_bits) {
    const u32 self = ctx.gpr[4];
    const u32 start = ctx.gpr[5];
    const u32 end = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 masked = (end - start) & ~((1u << mask_bits) - 1u);
    const u32 tail = word(rt, self + 4u) - end;
    call(rt, ctx, 0x08B79BACu, {start, end, tail});
    call(rt, ctx, move, {tail + start, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - masked);
    ctx.gpr[2] = start;
}

void func_08C49DC0(Runtime &rt, AllegrexContext &ctx) { insert_range_move(rt, ctx, 0x08C46FD4u, 2u); }

// --- the element copy loop ---

// 0x08BE6CC4 (a0 = first source element, a1 = one past the last, a2 = destination): no frame of its own. Each 0x28-byte
// element is read into registers first (the two words at +4/+8, the seven floats) and then stored with the class's vtable
// word 0x08CCE6E0 at +0, so overlapping copies behave as the original's own load-then-store order. The destination is
// advanced in the branch's delay slot, i.e. only when the loop continues: a null destination therefore skips the first
// element and writes the following ones at 0x28, 0x50, ... as the original does. v0 = the destination of the element just
// handled (or the initial one when the ranges were empty).

// --- one-off shapes ---

// 0x08AC7488 (a0 = object): the object's lock released (0x08B344E0), the word at +0x2C asked through 0x08C7AB68(handle,
// &count) into a zeroed word; a non-zero answer sets the byte at +0x28 and leaves 0; otherwise a positive count below the
// signed word at +0x38 answers 1. Then 0x08B3457C(object) and v0 = the answer kept in s1.

// 0x08ACBF70 / 0x08ACBFF0 (a0 = object): gated by 0x08B319A4(0x08D69170) or 0x08B327AC(0x08D69170, 1) — the second is
// only asked when the first answered 0. 0x08ACB910(object, sp) then decides: non-zero puts the type word into sp+0x30 and
// answers what 0x08ACBC78(object, sp) answers, zero answers 0.
void describe_scene(Runtime &rt, AllegrexContext &ctx, u32 type) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    u32 result = 0u;
    if (call(rt, ctx, 0x08B319A4u, {0x08D69170u}) != 0u ||
        call(rt, ctx, 0x08B327ACu, {0x08D69170u, 1u}) != 0u) {
        if (call(rt, ctx, 0x08ACB910u, {self, frame.at(0u)}) != 0u) {
            put(rt, frame.at(0x30u), type);
            result = call(rt, ctx, 0x08ACBC78u, {self, frame.at(0u)});
        }
    }
    ctx.gpr[2] = result;
}


// 0x08B26D94 (a0 = array of 0x10-byte entries, a1 = count): for each of the first `count` entries whose first word is set,
// 0x08B26D0C(array, previous answer, index) runs and its answer becomes the next previous one (the index is already
// incremented when it is passed, the count compared unsigned). v0 = the last answer, -1 when none ran.

// 0x08B2DBF0 (a0 = a signed value): picks the (a0, a2) constant pair by the value's range — 0x14D/0xA6 above 0x14D and in
// [0x10B, 0x14D], 0x10A/0x85 in [0xDF, 0x10B), 0xDE/0x6F in [0xBF, 0xDF), 0xBE/0x5F below 0xBF — and calls
// 0x08C7AF70(first, value, second); a value at or below zero is passed as 1 instead. v0 = 1 when the answer was 0.

// 0x08B46904 (a0 = object, a1 = argument): the object's virtual at +0x14 (v0 holds the vtable before the call, as the
// original's `lw $v1, 0x14($v0); jalr $v1` leaves it), a 0x10-byte record from 0x08B2CB18(word(a0+0x28), 0xC, 0x10) filled by
// 0x08C52354(record, a1) when the allocation answered, 0x08B1FBEC(&a0->0x2C, record), then the object's virtual at +0x18
// as a tail call (v0 = the vtable again, t9 = the target).

// 0x08B89E7C (a0 = result object, a1 = argument, a2 = a slot whose word is an object): the object's vtable entry 0x4C is
// called with the object, then a1's own vtable entry 0x84 (read before the null test) with (result object, argument, the
// first answer). The second call is a `jalr $s3`, so v0 still holds the first answer when it starts. v0 = the result object.

// 0x08C79FA4 (a0 = object): a derived constructor: the two vtable words at +0 and +0xA8; the base constructor 0x08C786B4 on
// this+4; the class's base table 0x08CDC358 gives the vtable word (its +4) and the second word (its +8), stored at this and
// at this + word(first - 0xC); the interface vtable 0x08CDB088 at +0xA8, its constructor 0x08B6543C on +0xA8, then the base
// destructor 0x08B64654(object) as a tail call.

// 0x0886BC7C (a0 = object): 0x0886B2E0(object) answers the entry count (a tail call into 0x08B1FDB0(word(a0+4))); for each
// of the first `count` entries, 0x0886BC5C(object, index) answers the entry, whose 5th sub-entry (0x0886A9A0(entry, 5))
// gets 0x0886F89C(sub, 0.0f) when both are set. Then 0x0886B1A0(object) as a tail call. The count is compared unsigned and
// the index is incremented before the test, as the `bne` at the loop's end does.

// 0x088A35C8 (a0 = object): a derived destructor: the vtable word 0x08CC2800 at +0 and 0x08CC2898 at +4 (stored in the
// call's delay slot, before the base destructor runs); 0x088A322C(object); the member at +0x5C released through its own
// vtable slot 0 with +0x58 as the argument (both cleared after), then the class's base vtable words 0x08CC28F8 at +0 and
// 0x08CC28E0 at +4. v0 = 0x08CC28F8, the word the original ends with.
void func_088A35C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member_slot = self + 0x58u;  // the original takes s1 = a0 + 0x58 and addresses the pair through it
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC2800u);
    put(rt, self + 4u, 0x08CC2898u);
    call(rt, ctx, 0x088A322Cu, {self});
    const u32 member = word(rt, member_slot + 4u);
    if (member != 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, member)), {member, word(rt, member_slot)});
        put(rt, member_slot, 0u);
        put(rt, member_slot + 4u, 0u);
    }
    put(rt, self, 0x08CC28F8u);
    put(rt, self + 4u, 0x08CC28E0u);
    ctx.gpr[2] = 0x08CC28F8u;
}

// 0x089A1298 / 0x089F86F8 (a0 = object): a destructor of an object with an embedded vector at +0xA8 (begin, finish, end
// of storage). The two vtable words at +0 and +0x38; the element range destroyed by 0x08BE5C0C(begin, finish, sp); the
// storage freed with 0x08A5BC54(begin, (end - begin) rounded down to the element size, 4) when begin is set; then
// 0x089D8D30(object), whose answer is the result. The size comes from `sra` then `sll`, i.e. the difference truncated to a
// multiple of the element size (8 or 0x40 bytes).
void destroy_with_vector(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 secondary, u32 destroy_range, unsigned element_shift) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, vtable);
    put(rt, self + 0x38u, secondary);
    call(rt, ctx, destroy_range, {word(rt, self + 0xA8u), word(rt, self + 0xACu), frame.at(0u)});
    const u32 begin = word(rt, self + 0xA8u);
    const u32 bytes = ((word(rt, self + 0xB0u) - begin) >> element_shift) << element_shift;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    call(rt, ctx, 0x089D8D30u, {self});
}


} // namespace
} // namespace new_batch_main_179
} // namespace gt::game

#define NEWMAIN179(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_179::name, gt::ReturnKind::kind)
// The boxed operators.
// The insert-range helpers.
NEWMAIN179(0x08C49DC0u, func_08C49DC0, Word);
// The element copy loop.
// The one-offs.
NEWMAIN179(0x088A35C8u, func_088A35C8, Word);
