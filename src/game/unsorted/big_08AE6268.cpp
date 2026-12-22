// Big function 0x08AE6268: structured C written from tools/disasm and repaired against the asm (equiv drafts, 2026-12-16).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AE6268 {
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

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// 0x08AE6268 (a0 = this, a1 = an argument): the node at this + 0x18 (when its word +8 is not negative) walks its chain through
// word +4: for each node, this + 0x10's float +0xFC scaled by 0x08CB6130 is truncated and taken off the node's word +0x4C,
// the node's bytes +0x84..+0x89 take the state's bytes +0xE4..+0xE7 split into their high and low nibbles, 0x08D40974 is
// set to 1 while the node's function at +0x28 (this, node, argument) runs, then 0x08AE8658(node's halfword +0x1A)'s bit 6 sets
// this's word +0xC bit 6, and when the node's byte +0x55 is set with bit 1 clear 0x08AE34A8(node) runs. v0 = the byte / that
// call's answer, or 1 when the first node's word +8 is negative.
void func_08AE6268(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 first = word(rt, self + 0x18u);
    const u32 state = word(rt, self + 0x10u);  // s2: loaded once, the first pass reads it, later passes reload this + 0x10
    const bool negative = static_cast<s32>(word(rt, first + 8u)) < 0;
    // movz: the node is kept only when its +8 word is not negative.
    u32 node = negative ? 0u : first;
    if (node == 0u) {
        ctx.gpr[2] = negative ? 1u : 0u;
        return;
    }
    u32 live = state;  // a2: the state the next float is loaded from
    while (node != 0u) {
        const float scaled = psp_mul(float_at(rt, live + 0xFCu), float_at(rt, 0x08CB6130u));
        const u32 old_count = word(rt, node + 0x4Cu);
        const u32 candidate = word(rt, node + 4u);
        const u32 next = static_cast<s32>(word(rt, candidate + 8u)) < 0 ? 0u : candidate;  // s4
        put(rt, node + 0x4Cu, old_count - ctx.fpu_float_to_word_ct<1u>(scaled));
        put_byte(rt, node + 0x84u, byte_at(rt, state + 0xE4u) & 0xF0u);
        put_byte(rt, node + 0x85u, byte_at(rt, state + 0xE5u) & 0xF0u);
        put_byte(rt, node + 0x86u, byte_at(rt, state + 0xE4u) & 0x0Fu);
        put_byte(rt, node + 0x87u, byte_at(rt, state + 0xE5u) & 0x0Fu);
        put_byte(rt, node + 0x88u, byte_at(rt, state + 0xE6u));
        put_byte(rt, node + 0x89u, byte_at(rt, state + 0xE7u));
        put(rt, 0x08D40974u, 1u);
        (void)call_indirect(rt, ctx, word(rt, node + 0x28u), {self, node, argument});
        put(rt, 0x08D40974u, 0u);
        const u32 flags = call(rt, ctx, 0x08AE8658u, {static_cast<u32>(signed_half_at(rt, node + 0x1Au))});
        if ((flags & 0x40u) != 0u) put(rt, self + 0xCu, word(rt, self + 0xCu) | 0x40u);
        const s32 busy = static_cast<s32>(static_cast<std::int8_t>(byte_at(rt, node + 0x55u)));  // lb
        ctx.gpr[2] = static_cast<u32>(busy);
        if (busy != 0 && (flags & 2u) == 0u) ctx.gpr[2] = call(rt, ctx, 0x08AE34A8u, {node});
        node = next;
        if (node == 0u) break;
        live = word(rt, self + 0x10u);  // the delay slot of the jump back
    }
}

} // namespace
} // namespace big_08AE6268
} // namespace gt::game

GT_DECOMP(0x08AE6268u, gt::game::big_08AE6268::func_08AE6268, gt::ReturnKind::Word);
