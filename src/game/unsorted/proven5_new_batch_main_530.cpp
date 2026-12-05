// New batch (main session, 530): structured C drafts from `tools.disasm`. Nothing here is verified yet: the synthetic
// cases and the differential gate come later. The 21 functions that had an earlier draft (batch 8, commit
// 42090b6d) were re-read against the asm and kept; the nine new ones are the Adhoc "build a value" helpers and the
// small list/global teardown helpers.
//
// Two families:
//  - 21 Adhoc comparison helpers sharing one body: the field at this + 0x14 is loaded with the width and signedness
//    the asm's lb/lbu/lh/lhu/lw gives it, a3's word 0 is an object whose vtable slot is called, the two are compared
//    (xor ==/!= 0, `>=` in the field's own signedness, or a signed product), an Adhoc bool/int/day object is built
//    into a stack holder and the caller's holder (a1) is reset from it;
//  - nine helpers that build a value at sp from a temporary object (08A12150 / 08A61C18 / 08A810F4 / 08A924F0) and a
//    word of the object it yields, plus one list destructor, one pair of global list teardowns and one slot-table
//    release.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_530_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's jal.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The field kinds of the comparison helpers' left operand, as the asm's load sign-extends it.
enum class FieldKind { SignedByte, UnsignedByte, SignedHalf, UnsignedHalf, Word };
// What the helper does with the virtual call's result.
enum class CompareOp { Equal, NotEqual, FieldAtLeast, ResultAtLeast, FieldAtLeastUnsigned, ResultAtLeastUnsigned, Product };

u32 load_field(Runtime &rt, u32 address, FieldKind kind) {
    switch (kind) {
    case FieldKind::SignedByte: return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
    case FieldKind::UnsignedByte: return rt.memory().load8(address);
    case FieldKind::SignedHalf: return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
    case FieldKind::UnsignedHalf: return rt.memory().load16(address);
    case FieldKind::Word: return word(rt, address);
    }
    return 0u;
}

// The Adhoc comparison family. `self + 0x14` holds the left operand; a3 is a holder whose word 0 is the right
// operand's object, called through vtable `slot`. `emit` is new_bool_object (0x08A97A6C), new_integer_object
// (0x08A85B1C) or new_day_object (0x08A5FA8C); the caller's holder (a1) is reset from the stack holder, which is
// then destroyed. v0 ends as the destroy's result.
void compare_field(Runtime &rt, AllegrexContext &ctx, u32 slot, FieldKind kind, CompareOp op, u32 message, u32 emit) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[7]);
    const u32 field = load_field(rt, ctx.gpr[4] + 0x14u, kind);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 table = word(rt, object);
    const u32 result = call_indirect(rt, ctx, word(rt, table + slot), {object});
    u32 argument = 0u;
    switch (op) {
    case CompareOp::Equal: argument = (field ^ result) == 0u ? 1u : 0u; break;
    case CompareOp::NotEqual: argument = (field ^ result) != 0u ? 1u : 0u; break;
    case CompareOp::FieldAtLeast: argument = static_cast<s32>(field) >= static_cast<s32>(result) ? 1u : 0u; break;
    case CompareOp::ResultAtLeast: argument = static_cast<s32>(result) >= static_cast<s32>(field) ? 1u : 0u; break;
    case CompareOp::FieldAtLeastUnsigned: argument = field >= result ? 1u : 0u; break;
    case CompareOp::ResultAtLeastUnsigned: argument = result >= field ? 1u : 0u; break;
    case CompareOp::Product: argument = static_cast<u32>(static_cast<s32>(field) * static_cast<s32>(result)); break;
    }
    call(rt, ctx, emit, {frame.at(0u), argument});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x089FD8B0 (a0 = object): stores the vtable word, then walks the list at +0x10 down to the sentinel a0 + 8, calling
// the virtual at +4 of each node's word +0x14 and advancing with 0x08B5F100(node); then tail-calls 0x08BF913C with
// (a0 + 4, word(a0 + 0xC)) — note the advance's result is what sits in v0 when the loop ends.

// 0x08A122E0 (a0 = the caller's holder): builds a temporary at sp + 4, and when the object its word 0 points to has a
// non-zero byte at +0x1E, emits a true bool into sp; then resets a0 from it and destroys both holders.

// 0x08A12364: the same body as 0x08A122E0 with the byte at +0x1D instead of +0x1E.
void func_08A12364(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u) + 4u;
    call(rt, ctx, 0x08A12150u, {temp});
    const u32 object = word(rt, temp);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9930u});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), rt.memory().load8(object + 0x1Du) != 0u ? 1u : 0u});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {temp});
}

// 0x08A61E58 (a0 = the caller's holder): builds a temporary at sp, and when the object its word 0 points to has a
// non-zero word at +0x50, emits a true bool into sp + 4; then resets a0 and destroys both holders.
void func_08A61E58(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u) + 4u;
    call(rt, ctx, 0x08A61C18u, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB02D0u});
    call(rt, ctx, 0x08A97A6Cu, {temp, word(rt, object + 0x50u) != 0u ? 1u : 0u});
    if (out != temp) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, temp)});
    call(rt, ctx, 0x08A5B9ECu, {temp});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08A78BE8 (a0 = the caller's holder, a1 = a holder whose word 0 is an object): calls the object's vtable slot 0x24,
// stores the answer at sp, builds 0x08A924F0(sp + 4, sp), then resets a0 from it and destroys it.
void func_08A78BE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u) + 4u;
    const u32 object = word(rt, ctx.gpr[5]);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    const u32 table = word(rt, object);
    const u32 value = call_indirect(rt, ctx, word(rt, table + 0x24u), {object});
    put(rt, frame.at(0u), value);
    call(rt, ctx, 0x08A924F0u, {temp, frame.at(0u)});
    if (out != temp) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, temp)});
    call(rt, ctx, 0x08A5B9ECu, {temp});
}

// 0x08A815B8 (a0 = the caller's holder): builds a temporary at sp, and when the object its word 0 points to has a zero
// word at +0x28, emits a true bool into sp + 4 (sltiu $a1, $a1, 1); then resets a0 and destroys both holders.
void func_08A815B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u) + 4u;
    call(rt, ctx, 0x08A810F4u, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB15FCu});
    call(rt, ctx, 0x08A97A6Cu, {temp, word(rt, object + 0x28u) == 0u ? 1u : 0u});
    if (out != temp) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, temp)});
    call(rt, ctx, 0x08A5B9ECu, {temp});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08ABB2E4: calls vtable slot 0x68 on each word +4 of the list at 0x08D77184, calls 0x08ABA3AC, then calls slot 0x6C
// on the (re-read) list's members.

// 0x08ACEB40 (a0 = the table base, a1 = an element index, a2 = the caller's pointer): the element is 0xF0 bytes
// ((index << 8) - (index << 4), as the asm builds it); when its flag byte at +0x4F5 is zero, sets it, stores a2 at
// +0x4C8, calls 0x08B24238(a2), then 0x08ACEA1C and tail-calls 0x08ACEA8C with (a0, element + 0x420). The already-set
// path returns the flag byte in v0.

// 0x08AEFF5C: 0x08AF0910(0), then releases the two ids at 0x08D41AD0 + 0x538 / +0x53C when either is non-negative
// (storing -1 back), and the pointer at +0x540 when set (clearing +0x540 and +0x544). v0 ends as the last word read
// from +0x540 when that pointer is null, as the original leaves it.

// The field at this + 0x14 is a word multiplied by the virtual's answer (mult / mflo: signed), emitted as a day.
void func_08A60370(Runtime &rt, AllegrexContext &ctx) { compare_field(rt, ctx, 0x4Cu, FieldKind::Word, CompareOp::ResultAtLeastUnsigned, 0x08CB00F8u, 0x08A97A6Cu); }

void func_08A73944(Runtime &rt, AllegrexContext &ctx) { compare_field(rt, ctx, 0x38u, FieldKind::SignedHalf, CompareOp::Equal, 0x08CB0BA8u, 0x08A97A6Cu); }
void func_08A73ACC(Runtime &rt, AllegrexContext &ctx) { compare_field(rt, ctx, 0x38u, FieldKind::SignedHalf, CompareOp::FieldAtLeast, 0x08CB0BA8u, 0x08A97A6Cu); }

void func_08A9641C(Runtime &rt, AllegrexContext &ctx) { compare_field(rt, ctx, 0x34u, FieldKind::SignedByte, CompareOp::Product, 0x08CB21E8u, 0x08A85B1Cu); }

void func_08A97ED0(Runtime &rt, AllegrexContext &ctx) { compare_field(rt, ctx, 0x30u, FieldKind::UnsignedByte, CompareOp::NotEqual, 0x08CB2298u, 0x08A97A6Cu); }

void func_08AB09AC(Runtime &rt, AllegrexContext &ctx) { compare_field(rt, ctx, 0x48u, FieldKind::UnsignedHalf, CompareOp::FieldAtLeastUnsigned, 0x08CB3A78u, 0x08A97A6Cu); }
void func_08AB0AB0(Runtime &rt, AllegrexContext &ctx) { compare_field(rt, ctx, 0x48u, FieldKind::UnsignedHalf, CompareOp::ResultAtLeastUnsigned, 0x08CB3A78u, 0x08A97A6Cu); }

void func_08AB2054(Runtime &rt, AllegrexContext &ctx) { compare_field(rt, ctx, 0x44u, FieldKind::UnsignedByte, CompareOp::NotEqual, 0x08CB3AF0u, 0x08A97A6Cu); }

} // namespace
} // namespace new_batch_main_530_p5
} // namespace gt::game

#define NEW530(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_530_p5::name, gt::ReturnKind::kind)
NEW530(0x08A12364u, func_08A12364, Word);
NEW530(0x08A60370u, func_08A60370, Word);
NEW530(0x08A61E58u, func_08A61E58, Word);
NEW530(0x08A73944u, func_08A73944, Word);
NEW530(0x08A73ACCu, func_08A73ACC, Word);
NEW530(0x08A78BE8u, func_08A78BE8, Word);
NEW530(0x08A815B8u, func_08A815B8, Word);
NEW530(0x08A9641Cu, func_08A9641C, Word);
NEW530(0x08A97ED0u, func_08A97ED0, Word);
NEW530(0x08AB09ACu, func_08AB09AC, Word);
NEW530(0x08AB0AB0u, func_08AB0AB0, Word);
NEW530(0x08AB2054u, func_08AB2054, Word);
