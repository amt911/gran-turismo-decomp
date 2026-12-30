// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Puts the request (value, block) in the object's inactive slot, then releases the request's block.
// Returns what the original leaves in v0: it depends on the last step taken.
u32 release_request(Game &game, u32 object, u32 request) {
    GT_FRAME(0x10u);
    const u32 slot = object + 0x14u + (1u - u8_at(game, object + 0x25u)) * 8u;
    const u32 block = word(game, request + 4u);
    const u32 value = word(game, request);
    retain_block(game, block);
    const u32 current = word(game, slot + 4u);
    put(game, slot, value);
    u32 left = current;
    if (block != current) {
        if (block != 0u) {
            count_up(game, block + 4u);
            left = 1u;
        }
        const u32 old = word(game, slot + 4u);
        if (old != 0u) {
            left = 1u;
            if (count_down(game, old + 4u)) {
                call_virtual(game, old, 8u, {old});
                if (count_down(game, old + 8u)) left = call_virtual(game, old, 0xCu, {old}).v0;
            }
        }
        put(game, slot + 4u, block);
    }
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const u32 table = word(game, block);
    const u32 destroy = word(game, table + 0xCu);
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

} // namespace

// Puts the request (value, block) in the object's inactive slot and releases the request's block.
GT_FUNCTION(0x08B97DE0u, store_request_in_inactive_slot, Word, (Game &game, Ptr<Object_08B97DE0> object, u32 request)) {
    return release_request(game, object, request);
}

// Puts the request (value, block) in the object's inactive slot and releases the request's block.
GT_FUNCTION(0x08B97F58u, store_request_in_inactive_slot_2, Word, (Game &game, Ptr<Object_08B97DE0> object, u32 request)) {
    return release_request(game, object, request);
}

// Puts the request (value, block) in the object's inactive slot and releases the request's block.
GT_FUNCTION(0x08B997FCu, store_request_in_inactive_slot_3, Word, (Game &game, Ptr<Object_08B97DE0> object, u32 request)) {
    return release_request(game, object, request);
}

} // namespace gt::game
