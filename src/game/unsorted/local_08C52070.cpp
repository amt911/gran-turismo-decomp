// Functions that share the helpers of this file.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_buffer(Runtime &rt, u32 buffer_slot, u32 length_slot, u32 source_buffer_slot) {
    for (s32 i = 0; i < static_cast<s32>(word(rt, length_slot)); ++i) {
        const u32 at = static_cast<u32>(i);
        put8(rt, word(rt, buffer_slot) + at, u8_at(rt, word(rt, source_buffer_slot) + at));
    }
}

} // namespace

GT_FUNCTION(0x08C52070u, func_08C52070, Void, (Game &game, u32 self, u32 other)) {
    const Frame original_frame(game, 0x20u);
    if (self == other) {
        return;
    }

    u32 destination = word(game, self);
    u32 source = word(game, other);

    // Both lists have nodes: the values are assigned in place (0x08C520B4).
    while (destination != self && source != other) {
        if (destination + 8u != source + 8u) {
            put8(game, destination + 8u, u8_at(game, source + 8u));
            put(game, destination + 0xCu, word(game, source + 0xCu));
            put(game, destination + 0x10u, word(game, source + 0x10u));
            if (destination + 0x14u != source + 0x14u) {
                const u32 old_buffer = word(game, destination + 0x14u);
                if (old_buffer != 0u) func_08B61FC0(game, old_buffer);
                const s32 length = static_cast<s32>(word(game, source + 0x18u));
                put(game, destination + 0x14u, 0u);
                put(game, destination + 0x18u, static_cast<u32>(length));
                if (length > 0) {
                    put(game, destination + 0x14u, static_cast<u32>(func_08B6461C(game, static_cast<u32>(length))));
                    copy_buffer(game, destination + 0x14u, destination + 0x18u, source + 0x14u);
                }
            }
        }
        destination = word(game, destination);
        source = word(game, source);
    }

    if (source == other) {
        // The source ended first: erase what is left of the destination.
        if (destination != self) {
            u32 next = destination;
            do {
                next = func_08C5201C(game, self, next);
            } while (next != self);
        }
        return;
    }

    // The destination ended first: every remaining source value gets a new node at the end.
    do {
        const u32 node = static_cast<u32>(gt_libc_malloc(game, 0x1Cu));
        if (node + 8u != 0u) {
            put(game, node + 0x10u, word(game, source + 0x10u));
            put(game, node + 0xCu, word(game, source + 0xCu));
            put8(game, node + 8u, u8_at(game, source + 8u));
            put(game, node + 0x18u, 0u);
            put(game, node + 0x14u, 0u);
            const s32 length = static_cast<s32>(word(game, source + 0x18u));
            if (length > 0) {
                put(game, node + 0x18u, static_cast<u32>(length));
                put(game, node + 0x14u, static_cast<u32>(func_08B6461C(game, static_cast<u32>(length))));
                copy_buffer(game, node + 0x14u, node + 0x18u, source + 0x14u);
            } else {
                put(game, node + 0x18u, static_cast<u32>(length));
            }
        }
        func_08B5C078(game, node, self);
        source = word(game, source);
    } while (source != other);
}

} // namespace gt::game
