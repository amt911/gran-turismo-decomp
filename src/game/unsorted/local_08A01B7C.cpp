// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// If `object` passes 0x08965CE8 and `child` passes 0x08966168, only 0x08968CCC(child, value) and 0x0896A8F8(child) run;
// otherwise a qualifying child first gets its position (0x0896B7AC) applied through 0x0896A9C4.
GT_FUNCTION(0x08A01B7Cu, func_08A01B7C, Void, (Game &game, u32 object, u32 value, u32 child)) {
    Frame frame(game, 0x20u);
    const Saved saved(game, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    VisibleRegisters visible(game);
    visible.set(0u, child);
    visible.set(1u, value);
    if (func_08965CE8(game, object) == 0u || func_08966168(game, child) == 0u) {
        if (func_08965CE8(game, child) != 0u && func_08968C38(game, child) != 0u) {
            func_0896B7AC(game, child, frame.at(0u), frame.at(4u));
            const float x = float_at(game, frame.at(0u));
            const float y = float_at(game, frame.at(4u));
            put_float(game, frame.at(0xCu), x);
            put_float(game, frame.at(8u), y);
            func_0896A9C4(game, child, 0u, 0u, frame.at(0xCu), frame.at(8u));
        }
    }
    func_08968CCC(game, child, value);
    func_0896A8F8(game, child);
}

// Looks `name` up among the entries listed by 0x08ADB39C (into a stack array): returns word +8 of the first entry whose name
// (+0x18) is equal, or 0.
GT_FUNCTION(0x08ADBD84u, func_08ADBD84, Word, (Game &game, u32 name)) {
    // The s-registers, fp and ra go above the alloca block: stored through a fixed frame at the same place as the variable one.
    Frame slots(game, 0x30u);
    const SavedAndReloaded saved(game, slots,
                                 {{30u, 0x24u}, {31u, 0x28u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    slots.close();
    VariableFrame frame(game, 0x30u);
    func_08AEB808(game);
    const u32 entries = frame.alloca_bytes(word(game, 0x08D40630u) * 4u, 0xFu, 4);
    const s32 total = signed_of(func_08ADB39C(game, entries));
    func_08AEB82C(game);
    for (s32 index = 0; index < total; ++index) {
        const u32 entry = word(game, entries + static_cast<u32>(index) * 4u);
        const u32 entry_name = word(game, entry + 0x18u);
        if (entry_name != 0u && gt_libc_strcmp(game, entry_name, name) == 0u) return word(game, entry + 8u);
    }
    return 0u;
}

// Exit with `status`: runs the handlers of the list at reent+0x148, last to first (with status and their word when their bit
// is set in the block's mask at +0x108), then calls 0x08B77654(status) and, should that return, 0x08B77E28.
GT_FUNCTION(0x08B77D5Cu, func_08B77D5C, Word, (Game &game, u32 status)) {
    // The handlers and the closing calls can see the s-registers. The original has no epilogue (it never returns), so they
    // keep their last values: the object is built in place and deliberately never destroyed, which would restore them.
    alignas(VisibleRegisters) unsigned char storage[sizeof(VisibleRegisters)];
    VisibleRegisters &registers = *::new (storage) VisibleRegisters(game);
    alignas(Frame) unsigned char frame_storage[sizeof(Frame)];
    ::new (frame_storage) Frame(game, 0x30u);  // left open for the same reason
    registers.set(7, status);
    const u32 reent = func_08B79E68(game);
    u32 block = word(game, reent + 0x148u);
    registers.set(4, block);
    if (block != 0u) registers.set(8, 1u);
    while (block != 0u) {
        const u32 count = word(game, block + 4u);
        registers.set(6, count);
        const s32 last = signed_of(count) - 1;
        const u32 words = block + 0x88u;
        registers.set(5, words);
        if (last >= 0) {
            u32 slot = block + 8u + static_cast<u32>(last) * 4u;
            u32 word_slot = words + static_cast<u32>(last) * 4u;
            u32 bit = 1u << (static_cast<u32>(last) & 31u);
            registers.set(1, slot);
            registers.set(2, word_slot);
            registers.set(0, bit);
            registers.set(3, 0u);
            for (u32 done = 0u; done != count;) {
                const bool takes_status = (word(game, words + 0x80u) & bit) != 0u;
                const u32 handler = word(game, slot);
                ++done;
                registers.set(3, done);
                if (takes_status) {
                    const u32 value = word(game, word_slot);
                    call_pointer(game, handler, {status, value});
                    bit = static_cast<u32>(signed_of(bit) >> 1);
                    registers.set(0, bit);
                } else {
                    bit = static_cast<u32>(signed_of(bit) >> 1);
                    registers.set(0, bit);
                    // a0 still holds the index at the first handler of a block
                    if (done == 1u) {
                        call_pointer(game, handler, {static_cast<u32>(last)});
                    } else {
                        call_pointer(game, handler, {});
                    }
                }
                slot -= 4u;
                word_slot -= 4u;
                registers.set(1, slot);
                registers.set(2, word_slot);
            }
        }
        block = word(game, block);
        registers.set(4, block);
    }
    {
        // ra holds the address after the last jal, which is where the code goes on: loaded through a slot below the frame.
        Frame scratch(game, 0x10u);
        const SavedAndReloaded return_address(game, scratch, {{31u, 0u}});
        put(game, scratch.at(0u), 0x08B77E28u);
    }
    func_08B77654(game, status);
    // The original falls into 0x08B77E28 with whatever the call left in a0.
    const u32 stream = later_argument(game, 0u);
    return func_08B77E28(game, stream);
}

} // namespace gt::game
