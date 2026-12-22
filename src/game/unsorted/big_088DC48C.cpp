// 0x088DC48C (a0 = the scene object `self`): the end-of-update refresh of a race scene (the layout: +0x14 the
// entity owner, +0x148 / +0x14C / +0x5CC the three listener objects, +0x154 an effect, +0x594 a recorder, +0x5C8 a
// holder, +0x618 two small tables, +0x640 the record writer, +0x130 the state block). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088DC48C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_of(u32 value) { return static_cast<s32>(value); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// A guest call with its argument registers (a0-a3, t0-t3) set as the original sets them before the jal, and
// v0 / v1 / f0 left in the context as the callee leaves them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (an empty virtual
// returns its target, not the caller's previous v0).
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}
// The word at `offset` of the object's vtable (the word at object[0]).
u32 slot_of(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// 0x088DC48C (a0 = a scene/race object): refreshes the object and its two entities, then notifies the
// members at +0x148 (slot 0x68 with the entity, a0[0x18] and the second entity), +0x14C (slot 0x14) and
// +0x5CC (slot 0xC), the effect at +0x154 (func_088F4A84), runs func_088DC1B8(self), func_088D1E14 /
// func_088D1E80 on a0[0x618], and lets +0x5C8 (slot 0x34) and +0x594 (func_088E7688) see the entities.
// With a0[0x640] set, func_088E5C88 opens it and every func_088D9F80(self) record i (func_088E4C08(writer, i))
// is filled: index at +0, 0xFFFF at +2, zero at +4, the block value 0x481907FF (or 0) at +8, +0x10..+0x4C
// and 0x00 at +0x50..+0x6E (16 halfwords), and a0[0x80] / a0[0x84] at +0x78 / +0x7C; without it, the
// halfword at +4 of a0[0x130] is copied to its +0xA. Then the object's flags are cleared (+0x1E = 1,
// +0xB0 = 0, +0x38..+0x44 of a0[0x130] = 0, +0xF of it = 0) and func_088D78D8(self, 1) runs, followed by
// a0[0x5BE] = 0. v0 is that last call's result.
void func_088DC48C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 entity = call(rt, ctx, 0x088FE518u, {word(rt, self + 0x14u)});
    const u32 second = call(rt, ctx, 0x088D5EACu, {self + 4u});
    if (word(rt, self + 0x5D4u) != 0u) {
        if (word(rt, self + 0x5D0u) != 0u) {
            (void)call(rt, ctx, 0x088F9F00u, {word(rt, self + 0x5D4u)});
            (void)call(rt, ctx, 0x08B043D8u, {word(rt, self + 0x5D0u)});
            put(rt, self + 0x5DCu, entity);  // both stores sit before the first 0x08B03A1C call (one in its delay slot)
            put(rt, self + 0x5E4u, entity);
            (void)call(rt, ctx, 0x08B03A1Cu, {word(rt, self + 0x5D0u), self + 0x5D8u});
            (void)call(rt, ctx, 0x08B03A1Cu, {word(rt, self + 0x5D0u), self + 0x5E0u});
            (void)call(rt, ctx, 0x08B03A2Cu, {word(rt, self + 0x5D0u), 1u});
        }
    }
    {
        const u32 member = word(rt, self + 0x148u);
        (void)call_slot(rt, ctx, slot_of(rt, member, 0x68u), {member, entity, second});
    }
    if (word(rt, self + 0x14Cu) != 0u) {
        const u32 member = word(rt, self + 0x14Cu);
        (void)call_slot(rt, ctx, slot_of(rt, member, 0x14u), {member, entity, word(rt, self + 0x18u), second});
    }
    if (word(rt, self + 0x5CCu) != 0u) {
        const u32 member = word(rt, self + 0x5CCu);
        (void)call_slot(rt, ctx, slot_of(rt, member, 0xCu), {member, entity, word(rt, self + 0x18u), second});
    }
    if (word(rt, self + 0x154u) != 0u) {
        (void)call(rt, ctx, 0x088F4A84u, {word(rt, self + 0x154u), second});
    }
    // a1 = 3 on both paths of the +0x154 test (the delay slot sets it), and stays until the 0x5C8 block.
    (void)call(rt, ctx, 0x088DC1B8u, {self, 3u});
    (void)call(rt, ctx, 0x088D1E14u, {word(rt, self + 0x618u), 3u});
    (void)call(rt, ctx, 0x088D1E80u, {word(rt, self + 0x618u), 3u});
    u32 left_a1 = 3u;
    if (word(rt, self + 0x5C8u) != 0u) {
        const u32 holder = word(rt, self + 0x5C8u);
        const u32 target = word(rt, word(rt, holder) + 0x34u);
        const u32 first_answer = call(rt, ctx, 0x088FE6A0u, {word(rt, self + 0x14u), 3u});
        const u32 argument = call(rt, ctx, 0x088FE3A4u, {word(rt, self + 0x14u), 3u});
        // jalr s1 with a0 = s3 (holder), a1 = s0 (the 0x088FE6A0 answer) and a2 = the 0x088FE3A4 answer.
        (void)call_slot(rt, ctx, target, {holder, first_answer, argument});
        left_a1 = first_answer;
    }
    if (word(rt, self + 0x594u) != 0u) {
        const u32 holder = word(rt, self + 0x594u);
        const u32 argument = call(rt, ctx, 0x088FE6A0u, {word(rt, self + 0x14u), left_a1});
        (void)call(rt, ctx, 0x088E7688u, {holder, argument, word(rt, self + 0x590u)});
    }
    if (word(rt, self + 0x640u) != 0u) {
        (void)call(rt, ctx, 0x088E5C88u, {word(rt, self + 0x640u), rt.memory().load8(self + 0x5BEu)});
        for (u32 i = 0u; signed_of(i) < signed_of(call(rt, ctx, 0x088D9F80u, {self})); ++i) {
            const u32 record = call(rt, ctx, 0x088E4C08u, {word(rt, self + 0x640u), i});
            const u32 value = rt.memory().load8(self + 0x27u) != 0u ? 0u : 0x48190000u | 0x7FFu;  // a2
            put(rt, record + 8u, 0u);
            put16(rt, record, i);
            put16(rt, record + 2u, 0xFFFFFFFFu);
            put8(rt, record + 4u, 0u);
            put16(rt, record + 0xCu, 0u);
            put16(rt, record + 0xEu, 0u);
            put(rt, record + 8u, value);
            put(rt, record + 0x78u, word(rt, self + 0x80u));
            put(rt, record + 0x7Cu, word(rt, self + 0x84u));
            for (u32 k = 0u; k < 16u; ++k) {
                // the byte at +0x27 is read again for every word
                put(rt, record + 0x10u + 4u * k, rt.memory().load8(self + 0x27u) != 0u ? 0u : 0x48190000u | 0x7FFu);
                put16(rt, record + 0x50u + 2u * k, 0u);
            }
        }
    } else {
        const u32 target = word(rt, self + 0x130u);
        put16(rt, target + 0xAu, rt.memory().load16(target + 4u));
    }
    const u32 target = word(rt, self + 0x130u);
    put8(rt, target + 0xFu, 0u);
    put(rt, target + 0x38u, 0u);
    put(rt, target + 0x3Cu, 0u);
    put(rt, target + 0x40u, 0u);
    put(rt, target + 0x44u, 0u);
    put8(rt, self + 0x1Eu, 1u);
    put(rt, self + 0xB0u, 0u);
    (void)call(rt, ctx, 0x088D78D8u, {self, 1u, 0u, 0u});
    put8(rt, self + 0x5BEu, 0u);
}

// ---------------------------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------------------------------------------------

} // namespace
} // namespace big_088DC48C
} // namespace gt::game

#define BIG088DC48C(address, name, kind) GT_DECOMP(address, gt::game::big_088DC48C::name, gt::ReturnKind::kind)
BIG088DC48C(0x088DC48Cu, func_088DC48C, Word);
