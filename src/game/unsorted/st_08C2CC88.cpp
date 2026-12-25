// Structured rewrites of functions from 08C2CC88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C2CC88 {

using namespace gt::game::structured;

// Writes a 12-byte output record through a0 (filled by 0x08AA27A4) and returns the result of an indirect call
// (a1[0x18] selects a slot in the object at *a2, a1[0x14] is the adjustment), then resets the smart pointer at a1.
// a2 is the object; a3/t0 are passed on to 0x08AA27A4.
void func_08C2CC88(Runtime &rt, AllegrexContext &ctx) {
    VisibleRegisters registers(ctx);
    const u32 holder = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    const u32 output_pointer = frame.at(0xCu);
    registers.set(3, output_pointer);
    registers.set(2, output);
    registers.set(1, holder);
    registers.set(0, object);
    call(rt, ctx, 0x08AA27A4u, {output_pointer, argument(ctx, 4), argument(ctx, 2), argument(ctx, 3)});
    const u32 block = word(rt, object);
    const u32 first_step = word(rt, holder + 0x18u);
    const u32 first_adjust = word(rt, holder + 0x14u);
    const u32 first_index = block + static_cast<u32>(static_cast<s32>(first_step) >> 1);
    u32 first_target;
    if ((first_step & 1u) != 0u) {
        first_target = word(rt, word(rt, first_index) + first_adjust);
    } else {
        first_target = first_adjust;
    }
    const u32 answer = hot::call_indirect(rt, ctx, first_target, {first_index, first_adjust});
    const u32 second_step = word(rt, holder + 0x20u);
    const u32 second_adjust = word(rt, holder + 0x1Cu);
    const u32 second_index = answer + static_cast<u32>(static_cast<s32>(second_step) >> 1);
    u32 second_target;
    if ((second_step & 1u) != 0u) {
        second_target = word(rt, word(rt, second_index) + second_adjust);
    } else {
        second_target = second_adjust;
    }
    const u32 second_result = frame.at(4u);
    const u32 third_result = frame.at(8u);
    registers.set(1, second_result);
    registers.set(0, third_result);
    hot::call_indirect(rt, ctx, second_target, {second_result, second_index, output_pointer});
    call(rt, ctx, 0x08C2C9C0u, {third_result, second_result});
    if (output != third_result) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, third_result)});
    call(rt, ctx, 0x08A5B9ECu, {third_result});
    call(rt, ctx, 0x08A5B9ECu, {second_result});
    const u32 text = word(rt, output_pointer);
    registers.set(0, text - 0xCu);
    give(ctx, 0x08D74FD0u);
    if (text - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0u)});
        }
    }
}

} // namespace st_08C2CC88
} // namespace gt::game

GT_DECOMP(0x08C2CC88u, gt::game::st_08C2CC88::func_08C2CC88, gt::ReturnKind::Word);
