// Main-session batch 546: functions the gate could not run with useful inputs (they follow object graphs the synthetic
// generator could not build), drafted from tools.disasm. Structured C from the asm: named locals, G[n] only at the call
// boundary, the delay slot before the call/branch, v0 as the asm leaves it on every exit path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_546 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Like `call`, but keeps v1: a callee that answers a pointer plus a tag in $v0/$v1.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}
// A `jal` to a callee that reads float arguments: the original's `mov.s $f12, ...` before the call.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    return result;
}
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// 0x0881F9E4 (a0, a1, a2 = a count, a3 = a pointer to two members): with a count above zero the member's virtual
// +0x30 answers a value; with a count of 2 or more the second member's virtual +0x30 answers another (0 otherwise); a
// local is built by 0x0881BD98 and 0x0881B068, released, and 0x0881F5CC gets the object with a0, the first value and
// the second. v0 = its result.

// 0x088341EC (a0, a2 = a count, a3 = a pointer to a member): 0x088297A8 fills a local, 0x088294D0 answers an object
// and the local is released. With a count of zero or less the object goes through 0x0885EEEC, 0x08A85B1C and the
// local at sp is released; otherwise the member's virtual +0x3C decides between 0x0885EF18 and 0x0885EF0C. v0 = the
// last call's result.

// 0x0883B950 (a0 = a pointer to a member): the member must be nonnull (0x08C9BD48 reports it). 0x08A6BF34's answer
// (left in a1) goes to 0x08A76F20 with the member; a nonzero answer takes the member's virtual +0xC (its output
// parameter at sp+4) through 0x08931014 and answers its v0/v1; a zero answer takes the virtual +0x50 and answers its
// v0/v1. The output parameter's header is released in the first case (0x08B60804 / 0x08B8542C).

// 0x08845BA8 (a0, a3 = a pointer to a member, a2 = a selector): a zero selector builds a local at sp+8, turns it
// into an object (0x08845798), releases it and passes 0x088940E4's word to 0x08A85B1C with the local at sp+4;
// otherwise a local at sp is built and released, and the member's virtual +0x3C answer goes to 0x088940F4 with the
// object. v0 = the last call's result.

// 0x0884FE7C (a0 = a tag): a local is built by 0x088547C4, turned into an object by 0x08854678 and released, and
// 0x088A5D0C's answer (not kept) leads to a 0x38-byte block from 0x08B2B5E0 that is registered in a global list with
// 0x08A52AB8(0x08CE2D08, block, -1, 0x0884F734, 0) and counted at 0x08CE2CEC. v0 = the new count.

// 0x0885046C (a0 = a tag): the same local pair and 0x088A5D0C lookup; when the object's byte at +0x300 is zero
// nothing else happens (v0 = 0). Otherwise a 0x18-byte block from 0x08B2B5E0 gets the six words from +0x300 and is
// registered in a global list with 0x08A52AB8(0x08CE2CF0, block, -1, 0x0884F734, 0); v0 = the count at 0x08CE2CEC
// plus one.

// 0x089D04F4 (a0 = this, a destructor): the vtable words 0x08CC9D60 (at +0) and 0x08CC9FB8 (at +0x38) are stored; the
// members at +0x188, +0x184, +0x180, +0x17C and +0x154 are released; the 12-byte records at +0x16C and +0x160 go
// through 0x08C02614 and their allocations (0x08A5BC54, the count from words +0 and +8); the word +0x150's header is
// released (0x08B60804 / 0x08B8542C) and 0x08995714(this) finishes. v0 = its result.
void func_089D04F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CC9D60u);
    put(rt, self + 0x38u, 0x08CC9FB8u);
    call(rt, ctx, 0x08A5B9ECu, {self + 0x188u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x184u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x180u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x17Cu});
    const u32 end = self + 0x160u;
    u32 record = self + 0x178u;
    if (end != 0u && end != record) {
        // The compiler subtracts 0xC before the first body, so the records walked are +0x16C and +0x160.
        record -= 0xCu;
        for (;;) {
            call(rt, ctx, 0x08C02614u, {word(rt, record), word(rt, record + 4u), frame.at(1u)});
            const u32 base = word(rt, record);
            const s32 bytes = ((static_cast<s32>(word(rt, record + 8u)) - static_cast<s32>(base)) >> 2) << 2;
            if (base != 0u) call(rt, ctx, 0x08A5BC54u, {base, static_cast<u32>(bytes), 4u});
            const bool last = end == record;
            record -= 0xCu;
            if (last) break;
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x154u});
    const u32 header = word(rt, self + 0x150u);
    if (header - 0xCu != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {header - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(released) <= 0) call(rt, ctx, 0x08B8542Cu, {header - 0xCu, frame.at(0u)});
    }
    call(rt, ctx, 0x08995714u, {self});
}

// 0x089D9A84 (a0 = this): 0x089D83F4 answers the float stored at +0x98 (and the word +0x94 is cleared), the virtual
// +0x1C8 answers a count, the count is walked from the index at +0xA4: the virtual +0x1D4 answers an object whose
// three floats at +0xC..+0x14 are summed onto the float at +0x98 and stored there; the walk stops when the float
// at +0x90 is below the sum. v0 ends as the last virtual's object pointer, or index - 1 when the walk reached the
// count, or the count itself when it was not above zero.

// 0x089F8D94 (a0 = this, a1 = index, a2 = value): a table of 64-byte records starts at the word +0xA8 and its count
// follows from the words +0xA8 and +0xAC. The record's own callback at +0x20 gets the value (0x089FB570); when the
// record's word +8 is 0 and the predecessor's word +8 is 1, the predecessor's callback gets it too; when the record's
// word +8 is 1 and the next record's is 0, the next callback is this function's tail. v0 = the record's address when
// it is not in the first state, 0 when the count ends, else the next record's state.

// 0x089F8E98: 0x089F8D94's sibling: the same walk with the states inverted and the callbacks at +0x30. The record
// must be in state 0 and the predecessor in state 1; the next record must be in state 1 for the tail call. v0 = the
// record's address when it is not in the first state, 0 at the end of the table, else the next record's state.

// --- 0x08A6DA50, 0x08A6DB54, 0x08A6DD60 ---
// (a0 = this, a1 = pair, a3 = pointer to a member) The member is asked for two pointers through its virtual +0xC;
// the two 12-byte headers below them are compared with 0x08B36170 (whose answer, when nonzero, becomes the
// difference); the pair gets a flag from the difference (0x08A97A6C), is released, and the header's allocation is
// released through 0x08B60804 / 0x08B8542C. v0 = 0x08D74FD0 when the header is the shared one, else the last
// release's result.
enum class Difference { AboveZero, BelowOne, Zero };
void compare_members(Runtime &rt, AllegrexContext &ctx, Difference kind) {
    const u32 self = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    const u32 members = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    const u32 member = word(rt, members);
    if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});
    call_indirect(rt, ctx, word(rt, word(rt, member) + 0xCu), {frame.at(4u), member});
    const u32 left = word(rt, frame.at(4u));
    const u32 own = word(rt, self + 0x14u);
    const u32 left_head = word(rt, own - 0xCu);
    put(rt, frame.at(0xCu), left_head);
    const u32 right = word(rt, left);
    const u32 right_head = word(rt, right - 0xCu);
    put(rt, frame.at(0x10u), right_head);
    const u32 low = (right_head < left_head) ? frame.at(0xCu) : frame.at(0x10u);
    u32 difference = left_head - right_head;
    const u32 answer = call(rt, ctx, 0x08B36170u, {own, left, word(rt, low), members});
    if (answer != 0u) difference = answer;
    u32 flag = 0u;
    switch (kind) {
    case Difference::AboveZero: flag = static_cast<s32>(difference) > 0 ? 1u : 0u; break;
    case Difference::BelowOne: flag = static_cast<s32>(difference) < 1 ? 1u : 0u; break;
    case Difference::Zero: flag = difference == 0u ? 1u : 0u; break;
    }
    call(rt, ctx, 0x08A97A6Cu, {frame.at(8u), flag, word(rt, low), low});
    if (pair != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {pair, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 header = word(rt, frame.at(4u));
    ctx.gpr[2] = 0x08D74FD0u;
    if (header - 0xCu != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {header - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(released) <= 0) call(rt, ctx, 0x08B8542Cu, {header - 0xCu, frame.at(0u)});
    }
}


// 0x08A9DEE4 (a0 = this, a destructor): the vtable word 0x08CD48C0 is stored; 0x08A9DCB0(1), the members at +0x78,
// +0x74 and +0x4C, the two header pointers at +0x48 / +0x44 (0x08B60804, then 0x08B8542C when the count ran out),
// +0x40, +0x3C, +0x38, +0x34, +0x2C (0x08C2F9F0), +0x24 (0x08C2F9A4) and +0xC with the word +0x14 (0x08C301B0) are
// released, and 0x08A5BB5C(this) finishes. v0 = its result.

// 0x08AC800C (a0 = this, a1 = name, a2 = a flag byte, f12/f13/f14 = three floats): when a1 is null, v0 = 0.
// Otherwise 0x08B344E0 / 0x08B3457C guard the region, 0x08B2B7D8 takes a shared object (0x08AC71B4 readies it),
// a 0x34-byte object comes from 0x08B2B5E0 and is initialized with the name and three floats (0x08B7C830,
// 0x08AC75F8, 0x08AC69F4, the second float stored at +0x550 and the flag byte at +0x564), 0x08AC7F94 readies it
// and v0 = the object.
void func_08AC800C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    const float f12 = ctx.fpr[12];
    const float f13 = ctx.fpr[13];
    const float f14 = ctx.fpr[14];
    GuestFrame frame(ctx, 0x30u);
    if (name == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x08B344E0u, {0x08CFFD30u});
    u32 object = 0u;
    if (word(rt, 0x08CFFD58u + 0x18u) != 0u) {
        object = call(rt, ctx, 0x08B2B7D8u, {0x08CFFD58u, 0u});
        if (object != 0u) call(rt, ctx, 0x08AC71B4u, {object});
    }
    call(rt, ctx, 0x08B3457Cu, {0x08CFFD30u});
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, object, self);
    call(rt, ctx, 0x08B7C830u, {object + 0x34u, name, 0x3FFu});
    call_floats(rt, ctx, 0x08AC75F8u, {object}, {f12});
    put_float(rt, object + 0x550u, f13);
    put_byte(rt, object + 0x564u, flag);
    call_floats(rt, ctx, 0x08AC69F4u, {object}, {f14});
    call(rt, ctx, 0x08AC7F94u, {object});
    ctx.gpr[2] = object;
}

// 0x08AF8AB0 (a0 = this): 0x08AF7FEC decides (v0 = 0 returns 0). The members at +0x48 and +0x4C are released
// (0x08AF75A0 / 0x08AFCA04); the records at +0x38 (0x30 bytes, the count from the halfword +0x14) go through
// 0x08AF8A50 and the table at +0xA8 (0x20 bytes, same count) through 0x08B537BC; the halfword +0xE loses its top
// bit. v0 = the masked halfword.
void func_08AF8AB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x08AF7FECu, {self}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 first = word(rt, self + 0x48u);
    if (first != 0u) call(rt, ctx, 0x08AF75A0u, {first});
    const u32 second = word(rt, self + 0x4Cu);
    if (second != 0u) call(rt, ctx, 0x08AFCA04u, {second});
    if (word(rt, self + 0x38u) != 0u) {
        const u32 count = half_u(rt, self + 0x14u);
        if (count != 0u) {
            u32 index = 0u;
            u32 offset = 0u;
            for (;;) {
                call(rt, ctx, 0x08AF8A50u, {word(rt, self + 0x38u) + offset});
                const u32 length = half_u(rt, self + 0x14u);
                index += 1u;
                offset += 0x30u;
                if (!(index < length)) break;
            }
        }
    }
    if (word(rt, self + 0xA8u) != 0u) {
        const u32 count = half_u(rt, self + 0x14u);
        if (count != 0u) {
            u32 index = 0u;
            for (;;) {
                call(rt, ctx, 0x08B537BCu, {word(rt, self + 0xA8u) + (index << 5)});
                const u32 length = half_u(rt, self + 0x14u);
                index += 1u;
                if (!(index < length)) break;
            }
        }
    }
    const u32 value = half_u(rt, self + 0xEu) & 0x7FFFu;
    put_half(rt, self + 0xEu, value);
    ctx.gpr[2] = value;
}

// 0x08B33790 (a0 = an object or zero): a one-shot guarded retry loop over 0x08C7B108 / 0x08C7B128(2) / 0x08C7B140 /
// 0x08C7B100 / 0x08C7A848 / 0x08C7B120, with the flag byte at 0x08D69210 and the counter at 0x08D6920C. v0 = the
// `lui` base the counter was read through (0x00090000) when the counter was already nonzero, 0x10 when the object
// pointer was needed and missing, 0 otherwise.

// --- 0x08BF7448 and 0x08C016FC ---
// (a0 = this, a1 = a flag, a2 = an end pointer, a3 = a pointer to a member) When the flag is clear and the end is
// not `this + 4`, the two 12-byte headers of the member and of the word at `end + 0x10` are compared with
// 0x08B36170. A 0x18-byte block comes from 0x08A5BC20, is initialized from the member (0x08B88F44 and the second
// target) and handed to 0x08B5F2B8 with the flag, the end and `this + 4`; the word +0x14 counts up. v0 = the block.
void insert_pair(Runtime &rt, AllegrexContext &ctx, u32 second_target) {
    const u32 self = ctx.gpr[4];
    const u32 end = ctx.gpr[6];
    const u32 members = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    u32 flag = 1u;
    if (ctx.gpr[5] == 0u && end != self + 4u) {
        const u32 left = word(rt, members);
        const u32 right = word(rt, end + 0x10u);
        const u32 left_head = word(rt, left - 0xCu);
        put(rt, frame.at(0u), left_head);
        const u32 right_head = word(rt, right - 0xCu);
        put(rt, frame.at(4u), right_head);
        const u32 low = (right_head < left_head) ? frame.at(0u) : frame.at(4u);
        u32 difference = left_head - right_head;
        const u32 answer = call(rt, ctx, 0x08B36170u, {left, right, word(rt, low), members});
        if (answer != 0u) difference = answer;
        flag = static_cast<s32>(difference) < 0 ? 1u : 0u;
    }
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    if (block + 0x10u != 0u) {
        call(rt, ctx, 0x08B88F44u, {block + 0x10u, members});
        call(rt, ctx, second_target, {block + 0x14u, members + 4u});
    }
    call(rt, ctx, 0x08B5F2B8u, {flag, block, end, self + 4u});
    put(rt, self + 0x14u, word(rt, self + 0x14u) + 1u);
    ctx.gpr[2] = block;
}

void func_08BF7448(Runtime &rt, AllegrexContext &ctx) { insert_pair(rt, ctx, 0x089FE2F0u); }

// A pointer-to-member call (the Itanium ABI's two representations): this = object + (member >> 1); the target is the
// function pointer the member's word holds plus the adjustment, or the adjustment itself for the plain form.
u32 member_target(Runtime &rt, u32 object, u32 member, u32 adjust, u32 &this_pointer) {
    this_pointer = object + static_cast<u32>(static_cast<s32>(member) >> 1);
    if ((member & 1u) != 0u) return word(rt, word(rt, this_pointer) + adjust);
    return adjust;
}

// 0x08C0C414 (a0 = this, a1 = a tag, a2 = a pointer to an object holder, t0 = an argument): 0x08AA2A30(t0) answers a
// value; two pointer-to-member calls run on the holder's object (the members at this + 0x18 / + 0x14 and
// this + 0x20 / + 0x1C), the second one with the first answer as its second argument and the 0x08AA2A30 value as its
// third. 0x089FA280 builds a local from the second answer, 0x08C0C384 and the releases follow. v0 = the last
// release's result.

// 0x08C5477C (a0 = this, a1 = a byte): the object at +0x7C holds a 256-byte table at +0x1D built once (the
// 0x1C flag: 0 empty, 1 built, 2 mismatch). Empty builds the table through the virtual +0x1C, compares it with
// 0x08B36170 and calls the virtual +0x18 with the byte; built reads the table entry. v0 = the sign-extended answer,
// or what 0x08B5A9FC answers when there is no object (it does not return to this frame).

// 0x08C79B94 (a0 = this, a1 = a 4-word record, a2 = a value, a3 = flags): the record's four words are copied into
// this (its second and third word through the vtable-adjust at -0xC of the record's first and second), 0x08C771D4
// readies this + 4, 0x08C54A7C moves the record into it and 0x08C7835C inserts this + 4 with a2 | 0x10. Whether the
// insert worked selects 0x08C54CFC with either 0 or the flags in this + 0x14 | 4. v0 = the last call's result.

} // namespace
} // namespace new_batch_main_546
} // namespace gt::game

#define NEW546(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_546::name, gt::ReturnKind::kind)
NEW546(0x089D04F4u, func_089D04F4, Word);
NEW546(0x08AC800Cu, func_08AC800C, Word);
NEW546(0x08AF8AB0u, func_08AF8AB0, Word);
NEW546(0x08BF7448u, func_08BF7448, Word);
