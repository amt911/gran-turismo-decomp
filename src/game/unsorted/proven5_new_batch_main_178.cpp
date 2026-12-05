// New batch main 178 (main session): the thirty functions of the two reported-object families that the earlier batch
// (new_batch_main_7_p5 / hot_batch_197) had to leave unregistered — "no comparable synthetic case yet". They were
// unreachable by every real route, and the synthetic generator's random pointers made the original fault before any
// comparison, so neither a route nor a synthetic case could prove them. This batch is the same code rewritten with the
// input shapes the generator needs (listed at the bottom), which is what makes a case comparable at all.
//
// Both families were decoded instruction by instruction from `tools/disasm` against the landed, gate-passing members of
// the same families (new_batch_main_7_p5.cpp), so the helper below is the accepted shape and only the per-function columns
// (constructor, message, report call, field, slot, operator) come from each function's own words.
//  - the *reporters* (10): a constructor fills a 0x20-byte stack temporary, its object is read from that slot (a null
//    object first goes through 0x08A5BB7C with the function's message), one build call reports a value read from the
//    object (a word/half/byte field, the object itself, an address into it, or a float in $f12 0x08A87EEC takes), the
//    result is moved into the caller's holder (a0) when the holder is not that temporary, and both temporaries are
//    released with 0x08A5B9EC — the one built first released last.
//  - the *boxed binary functors* (20): a field at +0x14 of a0, the object word(a3) points at answered through the
//    virtual at a slot of its vtable (0x34..0x4C), an operator over field and answer (add, sub, and/or/xor, the two
//    shifts, signed/unsigned compares) and the same temporary reporting, this time always at sp.
// v0 at every exit is the last call's result (0x08A5B9EC on the second temporary), as the asm's last `jal` leaves it.
// No names: none of these has evidence. A handler pointer in an Adhoc method table (0x08B87108) is only a reference.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_178_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The shared calls of both families: 0x08A5B9EC releases a temporary, 0x08A5BAD8 moves a temporary's word into the
// caller's holder, 0x08A5BB7C reports the function's message when the built object came back null.
constexpr u32 kRelease = 0x08A5B9ECu;
constexpr u32 kMove = 0x08A5BAD8u;
constexpr u32 kNullObject = 0x08A5BB7Cu;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same for a callee that takes its value in $f12 (the float reporter's 0x08A87EEC).
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float value) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments, {value}).v0;
    return ctx.gpr[2];
}

// --- the reporters ---

enum class Reported { Word, UnsignedHalf, UnsignedByte, Object, Address, Float };

// The reporting shape every function of the family has: a 0x20-byte frame, a constructor on a temporary (`object_below`
// false: it builds at sp+4 and the report builds at sp — true: the constructor builds at sp and the report at sp+4),
// the object read back from that slot, one build call with the value, then 0x08A5BAD8 for the caller's holder a0
// (unless the holder *is* the temporary: `beq a0, sp+4`) and 0x08A5B9EC on both temporaries, the first-built one last.
void report_value(Runtime &rt, AllegrexContext &ctx, u32 constructor, u32 error_text, u32 report, Reported reported,
                  u32 offset, bool object_below) {
    const u32 holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object_slot = frame.at(object_below ? 0u : 4u);
    const u32 value_slot = frame.at(object_below ? 4u : 0u);
    call(rt, ctx, constructor, {object_slot});
    const u32 object = word(rt, object_slot);
    if (object == 0u) call(rt, ctx, kNullObject, {error_text});
    switch (reported) {
    case Reported::Word: call(rt, ctx, report, {value_slot, word(rt, object + offset)}); break;
    case Reported::UnsignedHalf: call(rt, ctx, report, {value_slot, rt.memory().load16(object + offset)}); break;
    case Reported::UnsignedByte: call(rt, ctx, report, {value_slot, rt.memory().load8(object + offset)}); break;
    case Reported::Object: call(rt, ctx, report, {value_slot, object}); break;
    case Reported::Address: call(rt, ctx, report, {value_slot, object + offset}); break;
    case Reported::Float: call_float(rt, ctx, report, {value_slot}, float_at(rt, object + offset)); break;
    }
    if (holder != value_slot) call(rt, ctx, kMove, {holder, word(rt, value_slot)});
    call(rt, ctx, kRelease, {value_slot});
    call(rt, ctx, kRelease, {object_slot});
}

void func_08A3F9D8(Runtime &rt, AllegrexContext &ctx) {
    report_value(rt, ctx, 0x08A3F544u, 0x08CADA5Cu, 0x08A85B1Cu, Reported::UnsignedHalf, 0x16u, false);
}
void func_08A3FA58(Runtime &rt, AllegrexContext &ctx) {
    report_value(rt, ctx, 0x08A3F5E4u, 0x08CADA70u, 0x08A85B1Cu, Reported::UnsignedByte, 0x18u, false);
}
void func_08A992AC(Runtime &rt, AllegrexContext &ctx) {
    report_value(rt, ctx, 0x08A98674u, 0x08CB23CCu, 0x08A983F0u, Reported::Object, 0u, false);
}

// --- the boxed binary functors ---

enum class Operand { Word, SignedHalf, SignedByte, UnsignedHalf, UnsignedByte };
enum class Binary {
    Add,
    Subtract,
    Xor,
    And,
    Or,
    ShiftLeft,
    ShiftRight,
    ShiftRightArithmetic,
    ValueBelowField,
    FieldBelowValue,
    ValueSignedBelowField,
    FieldSignedBelowValue,
};

// The field at +0x14 of a0, loaded with the width and signedness the function's own instruction uses (lw / lh / lb /
// lhu / lbu): a sign-extending load is read back as the signed value it is, as the register holds it.
u32 operand_at(Runtime &rt, u32 address, Operand operand) {
    switch (operand) {
    case Operand::Word: return word(rt, address);
    case Operand::SignedHalf:
        return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
    case Operand::SignedByte:
        return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
    case Operand::UnsignedHalf: return rt.memory().load16(address);
    case Operand::UnsignedByte: return rt.memory().load8(address);
    }
    return 0u;
}

// `field` is the loaded +0x14 word, `value` what the virtual answered. The shifts are the v-instructions': the count is
// the answer's low five bits, and srav shifts the field arithmetically. The compares are sltu / slt exactly as the asm
// orders them (`sltu a1, v0, s2` is value < field, `slt a1, s2, v0` is field < value).
u32 apply_binary(Binary binary, u32 field, u32 value) {
    switch (binary) {
    case Binary::Add: return field + value;
    case Binary::Subtract: return field - value;
    case Binary::Xor: return field ^ value;
    case Binary::And: return field & value;
    case Binary::Or: return field | value;
    case Binary::ShiftLeft: return field << (value & 31u);
    case Binary::ShiftRight: return field >> (value & 31u);
    case Binary::ShiftRightArithmetic: return static_cast<u32>(static_cast<s32>(field) >> (value & 31u));
    case Binary::ValueBelowField: return value < field ? 1u : 0u;
    case Binary::FieldBelowValue: return field < value ? 1u : 0u;
    case Binary::ValueSignedBelowField:
        return static_cast<s32>(value) < static_cast<s32>(field) ? 1u : 0u;
    case Binary::FieldSignedBelowValue:
        return static_cast<s32>(field) < static_cast<s32>(value) ? 1u : 0u;
    }
    return 0u;
}

// The functor shape: the 0x20-byte frame, the object word(a3) read first (it lands in s0), the field at +0x14 of a0 in
// s2, the message address left in a0 for the null-object report, then the virtual at `slot` of the object's vtable
// called with that object (0x...8: `lw v1, 0(s0); lw v0, slot(v1); jalr v0`), the operator's result reported through
// the temporary at sp, the caller's holder a1 moved from it and the temporary released.
void boxed_binary(Runtime &rt, AllegrexContext &ctx, Operand operand, u32 slot, Binary binary, u32 report, u32 error_text) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 box = word(rt, ctx.gpr[7]);
    const u32 field = operand_at(rt, self + 0x14u, operand);
    if (box == 0u) call(rt, ctx, kNullObject, {error_text});
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, box) + slot), {box});
    call(rt, ctx, report, {frame.at(0), apply_binary(binary, field, value)});
    if (holder != frame.at(0)) call(rt, ctx, kMove, {holder, word(rt, frame.at(0))});
    call(rt, ctx, kRelease, {frame.at(0)});
}

void func_08A601EC(Runtime &rt, AllegrexContext &ctx) {
    boxed_binary(rt, ctx, Operand::Word, 0x4Cu, Binary::ValueBelowField, 0x08A97A6Cu, 0x08CB00F8u);
}
void func_08A86848(Runtime &rt, AllegrexContext &ctx) {
    boxed_binary(rt, ctx, Operand::Word, 0x4Cu, Binary::ShiftRightArithmetic, 0x08A85B1Cu, 0x08CB181Cu);
}
void func_08A9639C(Runtime &rt, AllegrexContext &ctx) {
    boxed_binary(rt, ctx, Operand::SignedByte, 0x34u, Binary::Subtract, 0x08A85B1Cu, 0x08CB21E8u);
}
void func_08AB0488(Runtime &rt, AllegrexContext &ctx) {
    boxed_binary(rt, ctx, Operand::UnsignedHalf, 0x48u, Binary::Add, 0x08A85B1Cu, 0x08CB3A78u);
}
void func_08AB0508(Runtime &rt, AllegrexContext &ctx) {
    boxed_binary(rt, ctx, Operand::UnsignedHalf, 0x48u, Binary::Subtract, 0x08A85B1Cu, 0x08CB3A78u);
}

// Input shapes for the synthetic generator (config/synth_shapes.txt, one line per address; the generator takes one
// `reg:` per function, so the register whose dereference decides whether the original returns at all is the one laid
// out). Every function of this file stores through a0 — the reporters always (0x08A5BAD8 when the holder is not the
// temporary), the functors when a1 is not the temporary at sp — and the functors also read word(a0 + 0x14); but the
// register that has to be an object is a3 of the functors, whose word(a3) is read on every path:
//   0x08A39C4C reg:a0=struct:16   # a0 is the caller's holder; only written (0x08A5BAD8), then compared with sp+4
//   0x08A3B160 reg:a0=struct:16   # same (float reporter, 0x08A87EEC takes the value in $f12)
//   0x08A3F9D8 reg:a0=struct:16   # same, temporary at sp+4
//   0x08A3FA58 reg:a0=struct:16   # same, temporary at sp+4
//   0x08A3FC30 reg:a0=struct:16   # same; reports object + 0x108
//   0x08A4163C reg:a0=struct:16   # same, temporary at sp
//   0x08A417A4 reg:a0=struct:16   # same, temporary at sp
//   0x08A611C0 reg:a0=struct:16   # same, temporary at sp+4
//   0x08A9922C reg:a0=struct:16   # same, temporary at sp+4
//   0x08A992AC reg:a0=struct:16   # same, temporary at sp+4
//   0x08A5FCE8 reg:a3=struct:16 field:+0x0=ptr   # lw s0,0(a3) is the object whose vtable slot 0x4C answers
//   0x08A601EC reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08A6071C reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08A6079C reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08A6081C reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08A735A8 reg:a3=struct:16 field:+0x0=ptr   # slot 0x38
//   0x08A73628 reg:a3=struct:16 field:+0x0=ptr   # slot 0x38
//   0x08A73A4C reg:a3=struct:16 field:+0x0=ptr   # slot 0x38
//   0x08A73B50 reg:a3=struct:16 field:+0x0=ptr   # slot 0x38
//   0x08A74004 reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08A74084 reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08A86748 reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08A86848 reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08A9639C reg:a3=struct:16 field:+0x0=ptr   # slot 0x34
//   0x08A967C0 reg:a3=struct:16 field:+0x0=ptr   # slot 0x34
//   0x08A96CF8 reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08A96D78 reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08A96DF8 reg:a3=struct:16 field:+0x0=ptr   # slot 0x4C
//   0x08AB0488 reg:a3=struct:16 field:+0x0=ptr   # slot 0x48
//   0x08AB0508 reg:a3=struct:16 field:+0x0=ptr   # slot 0x48
} // namespace
} // namespace new_batch_main_178_p5
} // namespace gt::game

#define NEWMAIN178(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_178_p5::name, gt::ReturnKind::kind)
NEWMAIN178(0x08A3F9D8u, func_08A3F9D8, Word);
NEWMAIN178(0x08A3FA58u, func_08A3FA58, Word);
NEWMAIN178(0x08A992ACu, func_08A992AC, Word);
NEWMAIN178(0x08A601ECu, func_08A601EC, Word);
NEWMAIN178(0x08A86848u, func_08A86848, Word);
NEWMAIN178(0x08A9639Cu, func_08A9639C, Word);
NEWMAIN178(0x08AB0488u, func_08AB0488, Word);
NEWMAIN178(0x08AB0508u, func_08AB0508, Word);
