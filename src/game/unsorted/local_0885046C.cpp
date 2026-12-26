// Functions that share the helpers of this file.
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Resolves the smart pointer at `holder` from `source`, checks its object, converts it and destroys the holder.
u32 resolve_016(Game &game, u32 holder, u32 source) {
    func_088547C4(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08854678(game, object);
    gt_core_holder_destroy(game, holder);
    return converted;
}

// Registers `block` under the global list, copies its handle to `output` when different, destroys it and returns the new count.
u32 register_block_016(Game &game, u32 output, u32 handle, u32 list_address, u32 block) {
    func_08A52AB8(game, handle, word(game, list_address), block, 0xFFFFFFFFu, 0x0884F734u, 0u);
    if (output != handle) gt_core_holder_reset(game, output, word(game, handle));
    gt_core_holder_destroy(game, handle);
    const u32 count = word(game, 0x08CE2CECu) + 1u;
    put(game, 0x08CE2CECu, count);
    return count;
}

} // namespace

// If the byte at +0x300 of the looked-up data is set, registers a copy of the six words there and gives its handle to *a0.
// Returns the new count, or 0 when nothing is registered.
GT_FUNCTION(0x0885046Cu, adhoc_init_04B808_getSettingInfoWing, Word, (Game &game, u32 output, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 converted = resolve_016(game, frame.at(4u), source);
    const u32 data = func_088A5D0C(game, converted);
    if (u8_at(game, data + 0x300u) == 0u) return 0u;
    const u32 block = func_08B2B5E0(game, 0x18u);
    const u32 address = data + 0x300u;
    // All six words are read before the first store.
    const u32 word_0 = word(game, address);
    const u32 word_8 = word(game, address + 8u);
    const u32 word_c = word(game, address + 0xCu);
    const u32 word_14 = word(game, address + 0x14u);
    const u32 word_4 = word(game, address + 4u);
    const u32 word_10 = word(game, address + 0x10u);
    put(game, block, word_0);
    put(game, block + 0xCu, word_c);
    put(game, block + 4u, word_4);
    put(game, block + 8u, word_8);
    put(game, block + 0x10u, word_10);
    put(game, block + 0x14u, word_14);
    return register_block_016(game, output, frame.at(0u), 0x08CE2CF0u, block);
}

// func_0896D850(this, x): inherits the low flag bits from its owner (func_08965CE0) when bit 12 of +0xE0
// says so, clears bit 15 of +0xE0 and bits 6-7 of +0xE4; with x, a visible (func_08968C38) or flagged
// (bit 19) node updates its children (+0x84 list, func_08A0F514 under func_089B8980 / func_089B87B8) and
// its attachment +0xD0 (func_0896D72C); a visible or flagged node then gets its virtual +0x224(x).
GT_FUNCTION(0x0896D850u, func_0896D850, Word, (Game &game, u32 self, u32 value)) {
    u32 visible;
    {
        Frame frame(game, 0x20u);
        u32 flags = word(game, self + 224u);
        if ((flags & 0x1000u) != 0u) {
            const u32 owner = func_08965CE0(game, self);
            flags = (flags & ~0xFu) | (word(game, owner + 224u) & 0xFu);
            put(game, self + 224u, flags);
        }
        const u32 more = word(game, self + 228u);
        flags &= ~0x8000u;
        put(game, self + 224u, flags);
        put(game, self + 228u, more & ~0xC0u);
        visible = func_08968C38(game, self);
        if (value != 0u) {
            const u32 children = self + 132u;
            if ((visible != 0u || (flags & 0x80000u) != 0u) && word(game, children + 8u) != 0u) {
                func_089B8980(game);
                for (u32 child = word(game, children + 12u); child != 0u; child = word(game, child + 84u)) {
                    func_08A0F514(game, child, value);
                }
                func_089B87B8(game);
            }
            const u32 attachment = word(game, self + 208u);
            if (attachment != 0u) func_0896D72C(game, attachment, value, self);
        }
        if (visible == 0u && (word(game, self + 224u) & 0x80000u) == 0u) return 0u;
    }
    return call_virtual(game, self, 548u, {self, value}).v0;
}

// Writes a 12-byte output record through a0 (filled by 0x08AA27A4) and returns the result of an indirect call
// (a1[0x18] selects a slot in the object at *a2, a1[0x14] is the adjustment), then resets the smart pointer at a1.
// a2 is the object; a3/t0 are passed on to 0x08AA27A4.
GT_FUNCTION(0x08C2CC88u, func_08C2CC88, Void, (Game &game, u32 holder, u32 output, u32 object, u32, u32 extra)) {
    auto &[runtime, context] = game;
    VisibleRegisters registers(context);
    Frame frame(game, 0x30u);
    const Saved callers(runtime, context, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    const u32 output_pointer = frame.at(0xCu);
    registers.set(3u, output_pointer);
    registers.set(2u, output);
    registers.set(1u, holder);
    registers.set(0u, object);
    func_08AA27A4(game, output_pointer, extra);
    const u32 block = word(game, object);
    const u32 first_step = word(game, holder + 0x18u);
    const u32 first_adjust = word(game, holder + 0x14u);
    const u32 first_index = block + static_cast<u32>(static_cast<s32>(first_step) >> 1);
    u32 first_target;
    if ((first_step & 1u) != 0u) {
        first_target = word(game, word(game, first_index) + first_adjust);
    } else {
        first_target = first_adjust;
    }
    const u32 answer = call_pointer(game, first_target, {first_index, first_adjust}).v0;
    const u32 second_step = word(game, holder + 0x20u);
    const u32 second_adjust = word(game, holder + 0x1Cu);
    const u32 second_index = answer + static_cast<u32>(static_cast<s32>(second_step) >> 1);
    u32 second_target;
    if ((second_step & 1u) != 0u) {
        second_target = word(game, word(game, second_index) + second_adjust);
    } else {
        second_target = second_adjust;
    }
    const u32 second_result = frame.at(4u);
    const u32 third_result = frame.at(8u);
    registers.set(1u, second_result);
    registers.set(0u, third_result);
    call_pointer(game, second_target, {second_result, second_index, output_pointer});
    func_08C2C9C0(game, third_result, second_result);
    if (output != third_result) gt_core_holder_reset(game, output, word(game, third_result));
    gt_core_holder_destroy(game, third_result);
    gt_core_holder_destroy(game, second_result);
    const u32 text = word(game, output_pointer);
    registers.set(0u, text - 0xCu);
    if (text - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, text - 0xCu);
        }
    }
}

} // namespace gt::game
