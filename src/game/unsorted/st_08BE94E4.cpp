// Structured rewrites of functions from 08BE94E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE94E4 {

using namespace gt::game::structured;

// Scales the float the first callee (0x0896A35C) writes at the scratch slot: f12 is kept at frame+0x10 and the callee gets
// (self, 0, scratch, 0); then frame+0x10 = scratch * -0.5 + f12 goes to 0x0896A9C4 as (self, &frame+0x10, 0, 0, 0).
void func_08BE9618(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float input = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 scratch = frame.at(0u);
    const u32 value = frame.at(0x10u);
    put_float(rt, value, input);
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, scratch, 0u});
    const float scaled = float_at(rt, scratch) * -0.5f + float_at(rt, value);
    put_float(rt, value, scaled);
    call(rt, ctx, 0x0896A9C4u, {self, value, 0u, 0u, 0u});
}

// Calls 0x08B88F44(self, 0) and returns self.
void func_08BE96DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B88F44u, {self, 0u});
    give(ctx, self);
}

// Fills the word at sp+4 through 0x08B88F44 and 0x08AA2D50, then, unless the object read back is 0x08D74FD0 + 0xC, calls
// 0x08B60804 with (object - 4, -1) and, when its result is <= 0, 0x08B8542C with (object - 0xC, sp). Returns the entry a0.
void func_08BE9EEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 local = frame.at(4u);
    call(rt, ctx, 0x08B88F44u, {local});
    call(rt, ctx, 0x08AA2D50u, {entry, local});
    const u32 object = word(rt, local);
    const u32 node = object - 0xCu;
    if (node != 0x08D74FD0u) {
        const u32 result = call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(result) <= 0) call(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
    }
    give(ctx, entry);
}

// Prepares through 0x08AA2A30(t0), makes two virtual calls from the self tables at +0x14/+0x18 and +0x1C/+0x20, copies the
// float pair the second returns into a stack holder, calls 0x08BE90D8(sp, sp+4), resets out from sp unless out == sp and
// destroys the stack holder.
void func_08BEC948(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 pointer = argument(ctx, 2);
    const u32 prepared = call(rt, ctx, 0x08AA2A30u, {argument(ctx, 4)});
    GuestFrame frame(ctx, 0x30u);
    const u32 member = word(rt, self + 0x18u);
    const u32 object = word(rt, pointer);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 target = object + static_cast<u32>(static_cast<s32>(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    const u32 answer = call(rt, ctx, function, {target, member, adjust, function});
    const u32 second_member = word(rt, self + 0x20u);
    const u32 second_offset = word(rt, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(static_cast<s32>(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(rt, word(rt, second_target) + second_offset) : second_offset;
    const u32 pair = call(rt, ctx, second_function, {second_target, prepared});
    const float low = float_at(rt, pair);
    put_float(rt, frame.at(4u), low);
    put_float(rt, frame.at(8u), float_at(rt, pair + 4u));
    call(rt, ctx, 0x08BE90D8u, {frame.at(0u), frame.at(4u)});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Prepares through 0x08AA2A30(t0) and 0x089761DC(sp, t0+4), makes two virtual calls from the self tables at +0x14/+0x18 and
// +0x1C/+0x20, the last with (target, prepared, sp) and returns its result.
void func_08BECB24(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 pointer = argument(ctx, 2);
    const u32 argument_word = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 prepared = call(rt, ctx, 0x08AA2A30u, {argument_word});
    call(rt, ctx, 0x089761DCu, {frame.at(0u), argument_word + 4u});
    const u32 member = word(rt, self + 0x18u);
    const u32 object = word(rt, pointer);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 target = object + static_cast<u32>(static_cast<s32>(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    const u32 answer = call(rt, ctx, function, {target, member, adjust, function});
    const u32 second_member = word(rt, self + 0x20u);
    const u32 second_offset = word(rt, self + 0x1Cu);
    const u32 second_target = answer + static_cast<u32>(static_cast<s32>(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(rt, word(rt, second_target) + second_offset) : second_offset;
    call(rt, ctx, second_function, {second_target, prepared, frame.at(0u)});
}

} // namespace st_08BE94E4
} // namespace gt::game

GT_DECOMP(0x08BE9618u, gt::game::st_08BE94E4::func_08BE9618, gt::ReturnKind::Word);
GT_DECOMP(0x08BE96DCu, gt::game::st_08BE94E4::func_08BE96DC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9EECu, gt::game::st_08BE94E4::func_08BE9EEC, gt::ReturnKind::Word);
GT_DECOMP(0x08BEC948u, gt::game::st_08BE94E4::func_08BEC948, gt::ReturnKind::Word);
GT_DECOMP(0x08BECB24u, gt::game::st_08BE94E4::func_08BECB24, gt::ReturnKind::Word);
