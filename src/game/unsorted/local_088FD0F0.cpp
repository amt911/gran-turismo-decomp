// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 release_counted(Game &game, u32 control) {
    if (control == 0u) return 0u;
    if (!count_down(game, control + 4u)) return 1u;
    call_virtual(game, control, 8u, {control});
    if (!count_down(game, control + 8u)) return 1u;
    const GuestResult destroyed = call_virtual(game, control, 0xCu, {control});
    return destroyed.v0;
}

} // namespace

// func_088FD0F0(self, first, second): builds a 0x548-byte record and a 0x10-byte counted holder, swaps them into
// self+0x10/+0x14 (releasing the old holder), resolves the member at 0x08C8A4E0 on the new object, and either calls it
// directly or queues a 0x14-byte node on the owner; finally unlocks the owner and releases the holder twice.
GT_FUNCTION(0x088FD0F0u, func_088FD0F0, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x50u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x548u));
    func_088FCA30(game, block, first, second, 1u);
    put(game, block, 0x08CC51A8u);
    put(game, frame.at(0u), block);
    const u32 counter = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, counter + 4u, 1u);
    put(game, counter, 0x08CC51B8u);
    put(game, counter + 8u, 1u);
    put(game, counter + 0xCu, block);
    put(game, frame.at(4u), counter);
    func_08B8E380(game, frame.at(4u), block, block, 1u);

    const u32 old_object = word(game, self + 0x10u);
    const u32 new_object = word(game, frame.at(0u));
    const u32 old_block = word(game, self + 0x14u);
    const u32 new_block = word(game, frame.at(4u));
    put(game, frame.at(0u), old_object);
    put(game, self + 0x14u, new_block);
    put(game, self + 0x10u, new_object);
    put(game, frame.at(4u), old_block);
    if (old_block != 0u) release_counted(game, old_block);
    const u32 object = word(game, self + 0x10u);

    const u32 pair_high = word(game, 0x08C8A4E4u);
    const u32 pair_low = word(game, 0x08C8A4E0u);
    put(game, frame.at(0xCu), pair_high);
    put(game, frame.at(8u), pair_low);
    const u64 member = func_08BBC08C(game, frame.at(8u));
    const u32 member_low = static_cast<u32>(member);
    const u32 member_high = static_cast<u32>(member >> 32);
    const u32 shared = word(game, self + 0x14u);
    put(game, frame.at(0x10u), member_low);
    put(game, frame.at(0x14u), member_high);
    put(game, frame.at(0x20u), member_low);
    put(game, frame.at(0x24u), member_high);
    const u32 target = word(game, self + 0x10u);
    if (shared != 0u) count_up(game, shared + 4u);
    const u32 owner = word(game, object + 4u);
    const u32 adjustment = word(game, frame.at(0x14u));
    const u32 function = word(game, frame.at(0x10u));
    if (shared != 0u) count_up(game, shared + 4u);
    func_08B34888(game, owner);

    if (word(game, owner + 0x2Cu) == 0u) {
        const u32 receiver = target + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
        u32 function_address = function;
        if ((adjustment & 1u) != 0u) function_address = word(game, word(game, receiver) + function);
        call_pointer(game, function_address, {receiver});
    } else {
        const u32 slot = owner + 0x34u;
        if (shared != 0u) count_up(game, shared + 4u);
        const u32 node = static_cast<u32>(func_08B62344(game, 0x14u));
        put(game, node, 0x08CC51D0u);
        put(game, node + 4u, target);
        put(game, node + 8u, shared);
        if (shared != 0u) count_up(game, shared + 4u);
        put(game, node + 0x10u, adjustment);
        put(game, node + 0xCu, function);
        if (word(game, slot) != node) {
            const u32 previous = word(game, slot + 4u);
            if (previous == 0u) {
                put(game, slot, node);
            } else {
                call_virtual(game, previous, 0u, {previous});
                put(game, slot + 4u, 0u);
                put(game, slot, 0u);
                put(game, slot, node);
            }
            if (u8_at(game, 0x08D761B8u) == 0u) {
                if (static_cast<u32>(func_08B6441C(game, 0x08D761B8u)) != 0u) {
                    put(game, 0x08D76498u, 0x08CC51E8u);
                    func_08B64494(game, 0x08D761B8u);
                }
            }
            put(game, slot + 4u, 0x08D76498u);
        }
        if (shared != 0u) release_counted(game, shared);
    }

    const u32 unlocked = static_cast<u32>(func_08B34B24(game, owner));
    if (shared != 0u) {
        release_counted(game, shared);
        return release_counted(game, shared);
    }
    return unlocked;
}

} // namespace gt::game
