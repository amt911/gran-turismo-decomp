// 0x089BC7E4 (a0 = this, a1, a2 = map, a3 = list head of strings): after the same-arguments pass 0x08A7F3D0 it either
// registers `this`'s model object (this+0x3C) in the map `a2` or, when the list is not empty, checks the first string of
// the list against the literal at 0x08CA5D44. With an empty list and a model whose +4 is set, the key Ref of the global
// 0x08CF6F10 is looked up (0x08BFE7D0) in the map, inserted when missing (0x08BFEBAC), and the entry's value becomes
// a wrapper (0x08A7B544) of the key and the model. With a non-empty list whose first string equals the literal, that
// node leaves the list and the model's virtual method +0x100 (a1, map, list) runs; a fresh node holding the literal is
// then added in front of the list. The 0x08A5BB7C error stub is not used here, so every call goes through call_keep
// only for v0/v1/f0 as the callee left them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089BC7E4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kEmptyRep = 0x08D74FD0u;  // the shared empty string representation
constexpr u32 kLiteral = 0x08CA5D44u;

// Drops a reference of the string whose data pointer is `data` (representation 12 bytes before).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_keep(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

void func_089BC7E4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 context = ctx.gpr[5];
    const u32 map = ctx.gpr[6];
    const u32 list = ctx.gpr[7];
    call_keep(rt, ctx, 0x08A7F3D0u, {self, context, map, list});
    const u32 first = word(rt, list);
    const u32 model_slot = self + 0x3Cu;

    if (first == list) {
        u32 model = word(rt, model_slot);
        ctx.gpr[2] = model;  // v0 as the original leaves it on these exits
        if (model == 0u) return;
        ctx.gpr[2] = word(rt, model + 4u);
        if (ctx.gpr[2] == 0u) return;
        const u32 key = frame.at(0x20u);
        call_keep(rt, ctx, 0x08A6972Cu, {key, 0x08CF6F10u});
        const u32 found = call_keep(rt, ctx, 0x08BFE7D0u, {map, key}).v0;
        u32 entry = found;
        bool insert = found == map + 4u;
        if (!insert) insert = word(rt, key) < word(rt, found + 0x10u);
        if (insert) {
            const u32 blank = frame.at(0x0Cu);
            const u32 copy = frame.at(0x2Cu);
            const u32 pair_value = frame.at(0x30u);
            call_keep(rt, ctx, 0x08A5D438u, {blank});
            call_keep(rt, ctx, 0x08A6972Cu, {copy, key});
            call_keep(rt, ctx, 0x08A5D424u, {pair_value, blank});
            entry = call_keep(rt, ctx, 0x08BFEBACu, {map, found, copy}).v0;
            call_keep(rt, ctx, 0x08A5B9ECu, {pair_value});
            call_keep(rt, ctx, 0x08A69D68u, {copy});
            call_keep(rt, ctx, 0x08A5B9ECu, {blank});
        }
        const u32 value_slot = entry + 0x14u;
        model = word(rt, model_slot);
        u32 valid = 0u;
        if (model != 0u && word(rt, model + 4u) != 0u) valid = model;
        rt.memory().store32(frame.at(0x14u), valid);
        call_keep(rt, ctx, 0x08A7C0E0u, {frame.at(0x18u), frame.at(0x14u)});
        call_keep(rt, ctx, 0x08A7B544u, {frame.at(0x1Cu), key, frame.at(0x18u)});
        if (value_slot != frame.at(0x1Cu)) call_keep(rt, ctx, 0x08A5BAD8u, {value_slot, word(rt, frame.at(0x1Cu))});
        call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
        call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
        call_keep(rt, ctx, 0x08A69D68u, {key});
        return;
    }

    // The first string of the list against the literal.
    const u32 literal = frame.at(8u);
    call_keep(rt, ctx, 0x08B85EB8u, {literal, kLiteral, frame.at(3u)});
    const u32 ours = word(rt, literal);
    const u32 theirs = word(rt, first + 8u);
    const u32 their_length = word(rt, theirs - 0xCu);
    rt.memory().store32(frame.at(0x24u), their_length);
    const u32 our_length = word(rt, ours - 0xCu);
    rt.memory().store32(frame.at(0x28u), our_length);
    const u32 shortest = our_length < their_length ? frame.at(0x28u) : frame.at(0x24u);
    s32 order = static_cast<s32>(their_length - our_length);
    const u32 compared = call_keep(rt, ctx, 0x08B36170u, {word(rt, first + 8u), ours, word(rt, shortest)}).v0;
    if (compared != 0u) order = static_cast<s32>(compared);
    release_string(rt, ctx, ours, frame.at(2u));
    if (order != 0) return;

    u32 model = word(rt, model_slot);
    ctx.gpr[2] = model;
    if (model == 0u) return;
    ctx.gpr[2] = word(rt, model + 4u);
    if (ctx.gpr[2] == 0u) return;
    const u32 head = word(rt, list);
    call_keep(rt, ctx, 0x08B5C094u, {head});
    release_string(rt, ctx, word(rt, head + 8u), frame.at(1u));
    call_keep(rt, ctx, 0x08A5BC54u, {head, 0x0Cu, 4u});

    model = word(rt, model_slot);
    u32 target = 0u;
    if (model != 0u && word(rt, model + 4u) != 0u) target = model;
    const u32 table = word(rt, target);
    const u32 method = word(rt, table + 0x100u);
    ctx.gpr[2] = table;
    ctx.gpr[3] = method;
    call_keep(rt, ctx, method, {target, context, map, list});

    const u32 added = frame.at(0x10u);
    call_keep(rt, ctx, 0x08B85EB8u, {added, kLiteral, frame.at(4u)});
    const u32 position = word(rt, list);
    const u32 node = call_keep(rt, ctx, 0x08A5BC20u, {0x0Cu, 4u}).v0;
    if (node + 8u != 0u) call_keep(rt, ctx, 0x08B88F44u, {node + 8u, added});
    call_keep(rt, ctx, 0x08B5C078u, {node, position});
    release_string(rt, ctx, word(rt, added), frame.at(0u));
}

} // namespace
} // namespace big_089BC7E4
} // namespace gt::game

GT_DECOMP(0x089BC7E4u, gt::game::big_089BC7E4::func_089BC7E4, gt::ReturnKind::Word);
