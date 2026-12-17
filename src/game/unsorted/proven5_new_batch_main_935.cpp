// New batch main 935: functions drafted in batch 7 (src/game/unsorted/new_batch_main_7_p5.cpp, never gated) plus one from batch 8,
// rewritten as structured C from `tools.disasm` and re-checked instruction by instruction against the original. Two families:
//  - the *reporters* (4): a constructor fills a stack temporary, its object is read, one build call reports the object itself,
//    the result is moved into the caller's holder when it is not the temporary, and both temporaries are released with
//    0x08A5B9EC; a null object goes through 0x08A5BB7C with the function's message first.
//  - the *boxed binary functors* (18): a field at +0x14 of a0 (word, signed half or signed/unsigned byte), the virtual at slot
//    0x34..0x4C of the object word(a3) points at, an operator over both and the same temporary reporting.
// The rest are one-offs. No names: none of these has evidence. Static audits run in this session: frame_audit (0 wrong).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_935_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kRelease = 0x08A5B9ECu;
constexpr u32 kMove = 0x08A5BAD8u;
constexpr u32 kNullObject = 0x08A5BB7Cu;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// --- the reporters ---

enum class Reported { Word, Object };

// A constructor on a temporary (at sp+4, the report then building at sp — or the other way round), the object it leaves there
// read once, the report call with that object, 0x08A5BAD8 into the caller's holder (unless the holder *is* the temporary)
// and 0x08A5B9EC on both, the temporary that was built first released last.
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
    case Reported::Object: call(rt, ctx, report, {value_slot, object}); break;
    }
    if (holder != value_slot) call(rt, ctx, kMove, {holder, word(rt, value_slot)});
    call(rt, ctx, kRelease, {value_slot});
    call(rt, ctx, kRelease, {object_slot});
}


// --- the boxed binary functors ---

enum class Operand { Word, SignedHalf, SignedByte, UnsignedHalf, UnsignedByte };
enum class Binary {
    Add,
    Subtract,
    Xor,
    And,
    ShiftLeft,
    ShiftRightArithmetic,
    ValueBelowField,
    FieldBelowValue,
    FieldSignedBelowValue,
};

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

// `field` is the loaded field, `value` what the virtual answered. The shift counts are masked to five bits as the jalr's `sllv`
// / `srav` do, and the compares are the instruction's own (sltu / slt).
u32 apply_binary(Binary binary, u32 field, u32 value) {
    switch (binary) {
    case Binary::Add: return field + value;
    case Binary::Subtract: return field - value;
    case Binary::Xor: return field ^ value;
    case Binary::And: return field & value;
    case Binary::ShiftLeft: return field << (value & 31u);
    case Binary::ShiftRightArithmetic: return static_cast<u32>(static_cast<s32>(field) >> (value & 31u));
    case Binary::ValueBelowField: return value < field ? 1u : 0u;
    case Binary::FieldBelowValue: return field < value ? 1u : 0u;
    case Binary::FieldSignedBelowValue:
        return static_cast<s32>(field) < static_cast<s32>(value) ? 1u : 0u;
    }
    return 0u;
}

// The functor shape: the 0x20-byte frame, the field at +0x14 of a0 read first, the object word(a3) null-checked through
// 0x08A5BB7C with the function's message, the virtual at `slot` of that object's vtable called with the object, and the
// operator's result reported through the usual temporary handling.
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

void func_08AB0EE4(Runtime &rt, AllegrexContext &ctx) {
    boxed_binary(rt, ctx, Operand::UnsignedHalf, 0x4Cu, Binary::ShiftLeft, 0x08A85B1Cu, 0x08CB3A78u);
}
void func_08AB21DC(Runtime &rt, AllegrexContext &ctx) {
    boxed_binary(rt, ctx, Operand::UnsignedByte, 0x44u, Binary::FieldBelowValue, 0x08A97A6Cu, 0x08CB3AF0u);
}
void func_08AB2610(Runtime &rt, AllegrexContext &ctx) {
    boxed_binary(rt, ctx, Operand::UnsignedByte, 0x4Cu, Binary::Xor, 0x08A85B1Cu, 0x08CB3AF0u);
}

// --- one-off shapes ---

// 0x08AC7488 (a0 = object): 0x08B344E0 on the object, then 0x08C7AB68(word(a0+0x2C), &count): a non-zero answer sets the
// byte at +0x28 and leaves v0 = 0; a signed count above zero and below the signed word at +0x38 answers 1; then 0x08B3457C.
void func_08AC7488(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B344E0u, {self});
    const u32 handle = word(rt, self + 0x2Cu);
    put(rt, frame.at(0), 0u);
    const u32 answered = call(rt, ctx, 0x08C7AB68u, {handle, frame.at(0)});
    const u32 count = word(rt, frame.at(0));
    u32 result = 0u;
    if (answered != 0u) {
        rt.memory().store8(self + 0x28u, 1u);
    } else if (static_cast<s32>(count) > 0 && static_cast<s32>(count) < static_cast<s32>(word(rt, self + 0x38u))) {
        result = 1u;
    }
    call(rt, ctx, 0x08B3457Cu, {self});
    ctx.gpr[2] = result;
}

// 0x08ACBF70 / 0x08ACBFF0 (a0 = object): gated by 0x08B319A4(0x08D69170) or 0x08B327AC(0x08D69170, 1); then
// 0x08ACB910(object, sp) — when it answers non-zero the given type word goes to sp+0x30 and 0x08ACBC78(object, sp) is the
// result, 0 otherwise.
void gated_record_call(Runtime &rt, AllegrexContext &ctx, u32 type_word) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    u32 result = 0u;
    if (call(rt, ctx, 0x08B319A4u, {0x08D69170u}) != 0u || call(rt, ctx, 0x08B327ACu, {0x08D69170u, 1u}) != 0u) {
        if (call(rt, ctx, 0x08ACB910u, {self, frame.at(0)}) != 0u) {
            put(rt, frame.at(0x30), type_word);
            result = call(rt, ctx, 0x08ACBC78u, {self, frame.at(0)});
        }
    }
    ctx.gpr[2] = result;
}

// 0x08B26D94 (a0 = array of 0x10-byte entries, a1 = count): for each entry of the first `count` whose first word is set,
// 0x08B26D0C(object, previous result, index) runs and its answer becomes the next previous; v0 = the last answer, -1 when
// none ran. The loop's `bnel` compares the count with the index it just stepped.

// 0x08B2DBF0 (a0 = a value): picks an (a0, a2) constant pair by the value's signed range — 0x14D/0xA6 from 0x14E up,
// 0x10A/0x85 in [0xDF, 0x10B), 0xDE/0x6F in [0xBF, 0xDF), 0xBE/0x5F below (with a1 = 1 when it is not positive) — calls
// 0x08C7AF70(first, value, second) and answers 1 when its result was 0 (`sltiu v0, v0, 1`).

// 0x08B46904 (a0 = object, a1 = argument): the object's virtual at +0x14, then a 0x10-byte record from
// 0x08B2CB18(word(a0+0x28), 0xC, 0x10) filled by 0x08C52354(record, a1) when the allocation answered, 0x08B1FBEC on
// object+0x2C with the record, and the object's virtual at +0x18 (a tail call, v0 = the vtable word and t9 = the target).

// 0x08B89E7C (a0 = result object, a1 = argument whose word 0 holds the callee table, a2 = holder whose word 0 is the object):
// the object's virtual at 0x4C with (object), then entry 0x84 of the a1 word's table with (result, argument, first result);
// v0 = the result object.
void func_08B89E7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 callee = word(rt, ctx.gpr[5]);
    const u32 object = word(rt, ctx.gpr[6]);
    GuestFrame frame(ctx, 0x20u);
    const u32 entry = word(rt, callee + 0x84u);
    if (object == 0u) call(rt, ctx, kNullObject, {0x08C98D34u});
    const u32 table = word(rt, object);
    const u32 first = call_indirect(rt, ctx, word(rt, table + 0x4Cu), {object});
    call_indirect(rt, ctx, entry, {out, argument, first});
    ctx.gpr[2] = out;
}
} // namespace
} // namespace new_batch_main_935_p5
} // namespace gt::game

#define NEWMAIN935(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_935_p5::name, gt::ReturnKind::kind)
// The reporters.
// The boxed binary functors.
NEWMAIN935(0x08AB0EE4u, func_08AB0EE4, Word);
NEWMAIN935(0x08AB21DCu, func_08AB21DC, Word);
NEWMAIN935(0x08AB2610u, func_08AB2610, Word);
// One-off shapes.
NEWMAIN935(0x08AC7488u, func_08AC7488, Word);
NEWMAIN935(0x08B89E7Cu, func_08B89E7C, Word);
