// Structured rewrites of functions from 08B77D5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B77D5C {

using namespace gt::game::structured;

// Exit with `status`: runs the handlers of the list at reent+0x148, last to first (with status and their word when their bit
// is set in the block's mask at +0x108), then calls 0x08B77654(status) and, should that return, 0x08B77E28.
void func_08B77D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 status = argument(ctx, 0);
    // The handlers and the closing calls can see the s-registers. The original has no epilogue (it never returns), so they
    // keep their last values: the object is built in place and deliberately never destroyed, which would restore them.
    alignas(VisibleRegisters) unsigned char storage[sizeof(VisibleRegisters)];
    VisibleRegisters &registers = *::new (storage) VisibleRegisters(ctx);
    alignas(GuestFrame) unsigned char frame_storage[sizeof(GuestFrame)];
    ::new (frame_storage) GuestFrame(ctx, 0x30u);  // left open for the same reason
    registers.set(7, status);
    const u32 reent = call(rt, ctx, 0x08B79E68u);
    u32 block = word(rt, reent + 0x148u);
    registers.set(4, block);
    if (block != 0u) registers.set(8, 1u);
    while (block != 0u) {
        const u32 count = word(rt, block + 4u);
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
                const bool takes_status = (word(rt, words + 0x80u) & bit) != 0u;
                const u32 handler = word(rt, slot);
                ++done;
                registers.set(3, done);
                if (takes_status) {
                    const u32 value = word(rt, word_slot);
                    call_pointer(rt, ctx, handler, {status, value});
                    bit = static_cast<u32>(signed_of(bit) >> 1);
                    registers.set(0, bit);
                } else {
                    bit = static_cast<u32>(signed_of(bit) >> 1);
                    registers.set(0, bit);
                    // a0 still holds the index at the first handler of a block
                    if (done == 1u) {
                        call_pointer(rt, ctx, handler, {static_cast<u32>(last)});
                    } else {
                        call_pointer(rt, ctx, handler);
                    }
                }
                slot -= 4u;
                word_slot -= 4u;
                registers.set(1, slot);
                registers.set(2, word_slot);
            }
        }
        block = word(rt, block);
        registers.set(4, block);
    }
    {
        // ra holds the address after the last jal, which is where the code goes on: loaded through a slot below the frame.
        GuestFrame scratch(ctx, 0x10u);
        SavedAndReloaded return_address(rt, ctx, scratch, {{31u, 0u}});
        put(rt, scratch.at(0u), 0x08B77E28u);
    }
    call(rt, ctx, 0x08B77654u, {status});
    call(rt, ctx, 0x08B77E28u);
}

} // namespace st_08B77D5C
} // namespace gt::game

GT_DECOMP(0x08B77D5Cu, gt::game::st_08B77D5C::func_08B77D5C, gt::ReturnKind::Void);
