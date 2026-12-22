// Big function 0x08AE3158 (a0 = owner, a1 = user, a2 = column, a3 = mode, t0 = count): takes a node of the static list and links it as a slot record.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AE3158 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of a callee stay in the context, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A call with no argument register set by hand (the callee only takes what the caller already has).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A call with the argument registers set as the original sets them before the `jal` (a0-a3, t0-t3 in order): what the
// callee does not take keeps the caller's value.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x08AE31DC: unlinks the node from where it is and links it in front of the list's head sentinel (the end of the list).
void move_to_list_end(Runtime &rt, u32 node) {
    const u32 previous = word(rt, node);
    if (previous != node) {
        const u32 next = word(rt, node + 4u);
        put(rt, previous + 4u, next);
        put(rt, next, previous);
        put(rt, node + 4u, node);
        put(rt, node, node);
    }
    const u32 last = word(rt, 0x08D4095Cu);
    put(rt, node + 4u, 0x08D4095Cu);
    put(rt, last + 4u, node);
    put(rt, node, last);
    put(rt, 0x08D4095Cu, node);
}

// 0x08AE3158(self = a0, user = a1, column = a2, mode = a3, count = t0): takes the first node of the static list at
// 0x08D4095C whose +8 is not negative, unlinks it, allocates a slot (mode 0: func_08AE69F4(0, self->+0x10) with the
// scale at 0x08CB6120 (lui 0x4B in the delay slot at 0x08AE31BC, lwc1 0x2120 at 0x08AE346C) / count; mode 1: the same with 500000.0 / count; other modes only relink the node at the end of
// the list), fills the record up to +0x6C from self and the 0x08CDFC70.. tables, and links it in front of self +0x14
// (bit 1 of self->+0xC set). A missing node or a failed allocation returns 0 (the debug log at word(0x08CDFB3C)
// gates the assert calls). v0 = the node, or 0.
// Compared cases need a0 = a struct of at least 0x18 bytes whose +0x10 is a live pointer (shapes: a0 struct 32,
// +0x10 ptr); a2 is a table index (a small number), a3 selects the path (0 or 1 allocates) and t0 divides.
void func_08AE3158(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 user = ctx.gpr[5];
    const u32 column = ctx.gpr[6];
    const u32 mode = ctx.gpr[7];
    const u32 count = ctx.gpr[8];
    GuestFrame frame(ctx, 0x40u);
    const u32 first = word(rt, 0x08D4095Cu + 4u);  // the head sentinel's `next`
    const u32 node = static_cast<s32>(word(rt, first + 8u)) >= 0 ? first : 0u;
    if (node == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u)
            (void)call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C9145Cu, 0x1B2u, 0x08C914E8u, count});
        ctx.gpr[2] = 0u;
        return;
    }
    if (mode != 0u && mode != 1u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            (void)call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x1C3u, 0x08C914BCu, mode});
        move_to_list_end(rt, node);
        ctx.gpr[2] = 0u;
        return;
    }
    const float scale = mode == 0u ? float_at(rt, 0x08CB6120u) / static_cast<float>(static_cast<s32>(count))
                                   : 500000.0f / static_cast<float>(static_cast<s32>(count));
    const u32 slot = call_set(rt, ctx, 0x08AE69F4u, {mode, word(rt, self + 0x10u)});
    if (static_cast<s32>(slot) < 0) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u)
            (void)call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C9145Cu, 0x1C9u, 0x08C914D8u, count});
        move_to_list_end(rt, node);  // the failed allocation falls into the same relink at 0x08AE31DC
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 record0 = 0x08CDFC70u + (column * 2u + mode) * 4u;
    put16(rt, node + 0x1Au, slot);
    put(rt, node + 8u, user);
    put(rt, node + 0x10u, self);
    put(rt, node + 0x14u, 0u);
    put16(rt, node + 0x3Eu, count);
    put16(rt, node + 0x18u, 0xFFFFFFFFu);
    put16(rt, node + 0x1Cu, 0xFFFFFFFFu);
    put16(rt, node + 0x1Eu, 0xFFFFFFFFu);
    put16(rt, node + 0x20u, 0xFFFFFFFFu);
    put8(rt, node + 0x3Du, mode);
    put8(rt, node + 0x3Cu, column);
    put(rt, node + 0x24u, word(rt, self + 0x10u) + 0xA8u);
    put(rt, node + 0x28u, word(rt, record0));
    put(rt, node + 0x2Cu, word(rt, 0x08CDFC80u + column * 4u));
    put(rt, node + 0x30u, word(rt, 0x08CDFC88u + column * 4u));
    put(rt, node + 0x34u, word(rt, 0x08CDFC90u + column * 4u));
    put_float(rt, node + 0x50u, scale);
    put(rt, node + 0x38u, word(rt, 0x08CDFC98u + column * 4u));
    put(rt, node + 0x40u, 0u);
    put(rt, node + 0x44u, 0u);
    put(rt, node + 0x48u, 0u);
    put(rt, node + 0x4Cu, 0u);
    put8(rt, node + 0x54u, 0u);
    put8(rt, node + 0x55u, 0u);
    put16(rt, node + 0x56u, 0u);
    put16(rt, node + 0x58u, 0u);
    put8(rt, node + 0x5Au, 0u);
    put(rt, node + 0x5Cu, 0u);
    const u32 previous = word(rt, node);
    put(rt, node + 0x6Cu, 0xFFFFFFFFu);
    put8(rt, node + 0x89u, 0xFFFFFFFFu);
    put8(rt, node + 0x88u, 0xFFFFFFFFu);
    put(rt, node + 0x60u, 0u);
    put(rt, node + 0x64u, 0u);
    put(rt, node + 0x68u, 0u);
    put8(rt, node + 0x84u, 0u);
    put8(rt, node + 0x85u, 0u);
    put8(rt, node + 0x86u, 0u);
    put8(rt, node + 0x87u, 0u);
    if (previous != node) {
        const u32 next = word(rt, node + 4u);
        put(rt, previous + 4u, next);
        put(rt, next, previous);
        put(rt, node + 4u, node);
        put(rt, node, node);
    }
    const u32 sentinel = self + 0x14u;
    const u32 first_node = word(rt, sentinel);
    put(rt, node + 4u, sentinel);
    put(rt, first_node + 4u, node);
    put(rt, node, first_node);
    put(rt, self + 0xCu, word(rt, self + 0xCu) | 2u);
    put(rt, sentinel, node);
    ctx.gpr[2] = node;
}

} // namespace
} // namespace big_08AE3158
} // namespace gt::game

GT_DECOMP(0x08AE3158u, gt::game::big_08AE3158::func_08AE3158, gt::ReturnKind::Word);
