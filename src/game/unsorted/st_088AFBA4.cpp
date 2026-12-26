// Structured rewrites of functions from 088AFBA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = the thread object: 2 when its state says no more work (+0xA8), 3 when a 0x08AC03E0 check fails, 4 when a frame
// slot comes back empty, else 1. Drives the handler at +0x38 and builds the two frame slots of the record at +0x48.
GT_FUNCTION(0x088AFBA4u, func_088AFBA4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u},
                                       {21u, 0x44u}, {22u, 0x48u}, {31u, 0x4Cu}});
    const u32 state = word(game, self + 8u);
    if (word(game, state + 0xA8u) != 0u) {
        return 2u;
    }
    const u32 handler = word(game, self + 0x38u);
    call_virtual(game, handler, 0x14u, {handler, word(game, state + 0xB8u)});
    const u32 pending_interface = word(game, self + 0x38u);
    if (call_virtual(game, pending_interface, 0x18u, {pending_interface}).v0 != 0u) {
        const u32 first_interface = word(game, self + 0x38u);
        const u32 first = call_virtual(game, first_interface, 0x1Cu, {first_interface}).v0;
        const u32 count_interface = word(game, self + 0x38u);
        const u32 count = call_virtual(game, count_interface, 0x18u, {count_interface}).v0;
        if (func_08AC03E0(game, self, first, count, 0u) == 0u) {
            return 3u;
        }
    }
    const u32 program_interface = word(game, self + 0x38u);
    const u32 program = call_virtual(game, program_interface, 0x24u, {program_interface}).v0;
    put(game, self + 0x40u, program);
    const u32 stack_interface = word(game, self + 0x38u);
    const u32 stack = call_virtual(game, stack_interface, 0x28u, {stack_interface}).v0;
    put(game, self + 0x44u, stack);
    const u32 current_interface = word(game, self + 0x38u);
    const u32 current = call_virtual(game, current_interface, 0x2Cu, {current_interface}).v0;
    put(game, self + 0x5Cu, current);
    if (current == 0u) {
        const u32 program_base = word(game, self + 0x40u);
        const u32 stack_base = word(game, self + 0x44u);
        put(game, frame.at(0x10u), program_base == 0u ? 0u : program_base + 0x100u);
        put(game, frame.at(0x14u), stack_base == 0u ? 0u : stack_base + 0x80u);
        func_08963418(game, frame.at(0x18u), frame.at(0x10u));
        const u32 holder = word(game, self + 0x48u);
        const u32 slot_value = word(game, frame.at(0x18u));
        put(game, holder + 0x1Cu, slot_value);
        func_08BAEF98(game, holder + 0x20u, frame.at(0x1Cu));
        put(game, holder + 0x24u, word(game, frame.at(0x20u)));
        func_08BAEF98(game, holder + 0x28u, frame.at(0x24u));
        func_08B8ED98(game, frame.at(0x18u));
        put(game, self + 0x5Cu, word(game, self + 0x48u) + 0x1Cu);
    }
    {
        const u32 record = word(game, self + 0x48u);
        const u32 slot = record + 8u;
        const u32 resolved = func_089624EC(game, word(game, self + 0x5Cu));
        const u32 payload = word(game, resolved);
        if (payload == 0u) {
            put(game, frame.at(0x08u), 0u);
            put(game, frame.at(0x0Cu), 0u);
            put(game, slot, 0u);
            func_08BAEF98(game, slot + 4u, frame.at(0x0Cu));
        } else {
            const u32 program = word(game, self + 0x40u);  // read before the lock call, which may change it
            const u32 payload_lock = payload + 0x6Cu;
            func_08B34888(game, payload_lock);
            const u32 copied = func_08B2CB18(game, payload + 8u, program, 0x80u);
            func_08B34B24(game, payload_lock);
            const u32 owner = word(game, resolved + 4u);
            const u32 parent = word(game, resolved);
            retain_block(game, owner);
            put(game, frame.at(0x08u), copied);
            retain_block(game, owner);
            retain_block(game, owner);  // two refs for the node (+0xC and +0x14)
            const u32 node = static_cast<u32>(func_08B62344(game, 0x18u));
            put(game, node + 0x00u, 0x08CC2F90u);
            put(game, node + 0x04u, 1u);
            put(game, node + 0x08u, 1u);
            put(game, node + 0x0Cu, copied);
            put(game, node + 0x10u, parent);
            put(game, node + 0x14u, owner);
            retain_block(game, owner);
            put(game, frame.at(0x0Cu), node);
            release_block(game, owner);
            if (node == 0u) {
                const u32 parent_lock = parent + 0x6Cu;
                func_08B34888(game, parent_lock);
                func_08B2CE7C(game, parent + 8u, copied);
                const u32 cache = func_08B2D1A8(game, parent + 8u);
                if (cache == word(game, parent + 0x68u)) func_08B34CA0(game, parent_lock);
                func_08B34B24(game, parent_lock);
            }
            release_block(game, owner);
            func_08B8E380(game, frame.at(0x0Cu), copied, copied);
            release_block(game, owner);
            put(game, slot, word(game, frame.at(0x08u)));
            func_08BAEF98(game, slot + 4u, frame.at(0x0Cu));
        }
    }
    release_block(game, word(game, frame.at(0x0Cu)));
    const u32 frame_object = word(game, word(game, self + 0x48u) + 8u);
    if (frame_object == 0u) {
        return 4u;
    }
    const u32 position_interface = word(game, self + 0x38u);
    const u32 position = call_virtual(game, position_interface, 0x1Cu, {position_interface}).v0;
    const u32 length_interface = word(game, self + 0x38u);
    const u32 length = call_virtual(game, length_interface, 0x18u, {length_interface}).v0;
    gt_libc_memcpy(game, frame_object, position, length);
    const u32 base_position_interface = word(game, self + 0x38u);
    const u32 base = word(game, word(game, self + 0x48u) + 8u);
    const u32 base_position = call_virtual(game, base_position_interface, 0x18u, {base_position_interface}).v0;
    const u32 limit_interface = word(game, self + 0x38u);
    const u32 limit = call_virtual(game, limit_interface, 0x24u, {limit_interface}).v0;
    const u32 end_position_interface = word(game, self + 0x38u);
    const u32 end_position = call_virtual(game, end_position_interface, 0x18u, {end_position_interface}).v0;
    if (func_08AC03E0(game, self, base + base_position, limit - end_position, 0u) == 0u) {
        return 3u;
    }
    if (word(game, self + 0x44u) == 0u) {
        return 1u;
    }
    {
        const u32 slot2 = word(game, self + 0x48u) + 0x10u;
        const u32 resolved2 = func_089624F4(game, word(game, self + 0x5Cu));
        const u32 payload2 = word(game, resolved2);
        if (payload2 == 0u) {
            put(game, frame.at(0x00u), 0u);
            put(game, frame.at(0x04u), 0u);
            put(game, slot2, 0u);
            func_08BAEF98(game, slot2 + 4u, frame.at(0x04u));
        } else {
            const u32 stack = word(game, self + 0x44u);
            const u32 copied = func_089625E0(game, payload2, stack, 0x80u);
            const u32 owner = word(game, resolved2 + 4u);
            const u32 parent = word(game, resolved2);
            put(game, frame.at(0x00u), copied);
            retain_block(game, owner);
            retain_block(game, owner);
            retain_block(game, owner);
            const u32 node = static_cast<u32>(func_08B62344(game, 0x18u));
            put(game, node + 0x00u, 0x08CC2FA8u);
            put(game, node + 0x04u, 1u);
            put(game, node + 0x08u, 1u);
            put(game, node + 0x0Cu, copied);
            put(game, node + 0x10u, parent);
            put(game, node + 0x14u, owner);
            retain_block(game, owner);
            put(game, frame.at(0x04u), node);
            release_block(game, owner);
            if (node == 0u) func_0896264C(game, parent, copied);
            release_block(game, owner);
            func_08B8E380(game, frame.at(0x04u), copied, copied);
            release_block(game, owner);
            put(game, slot2, word(game, frame.at(0x00u)));
            func_08BAEF98(game, slot2 + 4u, frame.at(0x04u));
        }
    }
    release_block(game, word(game, frame.at(0x04u)));
    const u32 second_object = word(game, word(game, self + 0x48u) + 0x10u);
    if (second_object == 0u) {
        return 4u;
    }
    const u32 span_interface = word(game, self + 0x38u);
    const u32 span = call_virtual(game, span_interface, 0x28u, {span_interface}).v0;
    if (func_08AC03E0(game, self, second_object, span, 1u) == 0u) {
        return 3u;
    }
    return 1u;
}

} // namespace gt::game
