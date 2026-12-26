// Functions that share the helpers of this file.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_shared(Game &game, u32 block) {
    if (!own_count_down(game, block + 4u)) return;
    call_virtual(game, block, 8u, {block});
    if (own_count_down(game, block + 8u)) call_virtual(game, block, 0xCu, {block});
}

} // namespace

GT_FUNCTION(0x08BA86F4u, func_08BA86F4, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x60u);
    put(game, frame.at(0x20u), count);
    if (count == 0u) return;  // v0 is untouched, as the original leaves it
    const u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    const u32 room = capacity - end;
    if (static_cast<u32>(signed_of(room) >> 3) < count) {
        u32 begin = word(game, vector);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
        put(game, frame.at(8u), size);
        if (0x1FFFFFFFu - size < count) func_08B5ADDC(game, 0x08CA0718u);
        const u32 grow = word(game, size < count ? frame.at(0x20u) : frame.at(8u));
        const u32 total = size + grow;
        u32 bytes = 0xFFFFFFF8u;
        u32 block = 0u;
        if (total < size) {
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        } else {
            bytes = total << 3;
            if (total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        if (total != 0u) begin = word(game, vector);  // read again after the allocation
        const u32 front = func_08BA7F84(game, begin, position, block);
        // The copies go on after the inserted ones: from `front`, which the fill (void) does not return.
        func_08BA7F34(game, front, word(game, frame.at(0x20u)), value);
        const u32 back = func_08BA7F84(game, position, word(game, vector + 4u), front + (word(game, frame.at(0x20u)) << 3));
        func_08BA76B8(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
        const u32 old_begin = word(game, vector);
        if (old_begin != 0u) gt_libc_free(game, old_begin);
        put(game, vector + 8u, block + bytes);
        put(game, vector + 4u, back);
        put(game, vector, block);
        return;
    }
    // With room: the value goes to the frame element first, holding one use of its control block.
    const u32 element = frame.at(0xCu);
    const u32 block = word(game, value + 4u);
    put(game, element + 4u, block);
    put(game, element, word(game, value));
    if (block != 0u) {
                         u32 address = block + 4u;
                         put(game, address, word(game, address) + 1u);
                     }
    const u32 after = static_cast<u32>(signed_of(word(game, vector + 4u) - position) >> 3);
    if (count < after) {
        const u32 old_end = word(game, vector + 4u);
        func_08BA7FD4(game, old_end - (count << 3), old_end, old_end);
        const u32 source_end = old_end - (word(game, frame.at(0x20u)) << 3);
        const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 3);
        put(game, vector + 4u, word(game, vector + 4u) + (word(game, frame.at(0x20u)) << 3));
        if (signed_of(middle) > 0) {
            u32 source = source_end;
            u32 destination = old_end;
            for (u32 index = 0u; index != middle; ++index) {
                source -= 8u;
                destination -= 8u;
                const u32 moved = word(game, source);
                const u32 old_block = word(game, destination + 4u);
                put(game, destination, moved);
                const u32 new_block = word(game, source + 4u);
                const u32 slot = destination + 4u;
                if (new_block == old_block) continue;
                if (new_block != 0u) {
                                         u32 address = new_block + 4u;
                                         put(game, address, word(game, address) + 1u);
                                     }
                const u32 previous = word(game, slot);
                if (previous != 0u) release_shared(game, previous);
                put(game, slot, new_block);
            }
        }
        func_08BA7880(game, position, position + (word(game, frame.at(0x20u)) << 3), element);
    } else {
        func_08BA7E94(game, end, count - after, element);
        const u32 new_end = word(game, vector + 4u) + ((word(game, frame.at(0x20u)) - after) << 3);
        put(game, vector + 4u, new_end);
        func_08BA7EE4(game, position, end, new_end);
        put(game, vector + 4u, word(game, vector + 4u) + (after << 3));
          // what the fill of an empty range leaves
        func_08BA7880(game, position, end, element);
    }
    const u32 element_block = word(game, frame.at(0x10u));
    if (element_block != 0u) release_shared(game, element_block);
}

} // namespace gt::game
