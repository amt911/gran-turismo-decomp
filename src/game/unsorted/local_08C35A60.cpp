// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 object_of(Game &game, u32 slot) {
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

} // namespace

GT_FUNCTION(0x08C35A60u, func_08C35A60, Void, (Game &game, u32 first, u32 end)) {
    Frame frame(game, 0x60u);
    const u32 temporary = frame.at(0x0u);
    const u32 temporary_slot = frame.at(0x4u);
    const u32 key_slot = frame.at(0xCu);
    const u32 copy = frame.at(0x10u);
    const u32 copy_byte = frame.at(0x14u);
    if (first == end) return;
    u32 element = first + 0xCu;
    if (element == end) return;
    for (;;) {
        const u32 key = word(game, element);
        put(game, key_slot, key);
        func_08AAE214(game, copy, element + 4u);
        put8(game, copy_byte, u8_at(game, element + 8u));
        u32 rank = static_cast<u32>(word(game, object_of(game, copy) + 0x14u));
        u32 head = object_of(game, first + 4u);
        bool to_front = static_cast<s32>(rank) < static_cast<s32>(word(game, head + 0x14u));
        if (!to_front) {
            rank = word(game, object_of(game, copy) + 0x14u);
            head = object_of(game, first + 4u);
            if (!(static_cast<s32>(word(game, head + 0x14u)) < static_cast<s32>(rank))) {
                to_front = static_cast<s32>(gt_libc_strcmp(game, key, word(game, first))) < 0;
            }
        }
        if (to_front) {
            const s32 before = static_cast<s32>(static_cast<u32>(static_cast<s32>(element - first) >> 2) * 0xAAAAAAABu);
            u32 destination = element;
            u32 source = element - 12u;
            for (s32 done = 0; done < before; ++done) {
                put(game, destination, word(game, source));
                gt_core_holder_reset(game, destination + 4u, word(game, source + 4u));
                put8(game, destination + 8u, u8_at(game, source + 8u));
                source -= 12u;
                destination -= 12u;
            }
            put(game, first, word(game, key_slot));
            gt_core_holder_reset(game, first + 4u, word(game, copy));
            put8(game, first + 8u, u8_at(game, copy_byte));
        } else {
            put(game, temporary, key);
            func_08AAE214(game, temporary_slot, copy);
            put8(game, temporary + 8u, u8_at(game, copy_byte));
            func_08C35920(game, element, temporary, head);
            gt_core_holder_destroy(game, temporary_slot);
        }
        element += 12u;
        gt_core_holder_destroy(game, copy);
        if (element == end) return;
    }
}

} // namespace gt::game
