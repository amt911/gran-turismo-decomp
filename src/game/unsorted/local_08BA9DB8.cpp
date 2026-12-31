// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 before = word(game, address);
    put(game, address, before - 1u);
    return before == 1u;
}

void release(Game &game, u32 block) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    if (!own_count_down(game, block + 4u)) return;
    {
        const u32 table = word(game, block);
        answer = word(game, table + 8u);
        call_pointer(game, answer, {block});
    }
    if (!own_count_down(game, block + 8u)) return;
    {
        const u32 table = word(game, block);
        answer_2 = word(game, table + 0xCu);
        call_pointer(game, answer_2, {block});
    }
}

} // namespace

GT_FUNCTION(0x08BA9DB8u, insert_n_shared_pairs_2, Void, (Game &game, Ptr<Object_08BA9710> vector, Ptr<Object_08BA8D90_1> position, u32 count, Ptr<Object_08BA9108_2> value)) {
    GT_FRAME(0x60u);
    put(game, frame.at(0x20u), count);
    if (count == 0u) return;

    const Ptr<Object_08BA8D90_1> end = vector->end;
    const u32 room = static_cast<u32>(static_cast<s32>(vector->capacity - end) >> 3);
    if (room < count) {
        // No room: size + max(size, count) elements in a fresh block.
        const Ptr<Object_08BA8D90> begin = vector->begin;
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
        put(game, frame.at(8u), size);
        if (0x1FFFFFFFu - size < count) {
            throw_length_error(game, text_08CA0740);  // the length_error throw: does not return
            return;
        }
        const u32 grow = size < count ? word(game, frame.at(0x20u)) : word(game, frame.at(8u));
        const u32 total = size + grow;
        u32 bytes;
        Ptr<Object_08BA8D90> block = 0u;
        if (total < size) {  // wrapped: the original asks for -8 bytes
            bytes = 0xFFFFFFF8u;
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        } else {
            bytes = total << 3;
            if (total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        const Ptr<Object_08BA8D90> front = func_08BA9158(game, vector->begin, position, block);
        // The fill's own result is not used (it leaves v0 alone): the copy behind it starts after `count` elements
        // from `front`, which the original keeps in s0 across the call.
        func_08BA9108(game, front, word(game, frame.at(0x20u)), value);
        const Ptr<Object_08BA8D90_1> new_end = func_08BA9158(game, position, vector->end, front + (word(game, frame.at(0x20u)) << 3));
        release_shared_handle_range_2(game, vector->begin, vector->end, frame.at(0u));
        const Ptr<Object_08BA8D90> old_begin = vector->begin;
        if (old_begin != 0u) (void)gt_libc_free(game, old_begin);
        vector->capacity = block + bytes;
        vector->end = new_end;
        vector->begin = block;
        return;
    }

    // Room: the value is copied to a frame element first (one more use of its block).
    const u32 element = frame.at(0xCu);
    const Ptr<Object_08BA9DB8_block> block = value->block;
    put(game, frame.at(0x10u), block);
    put(game, element, value->f0);
    if (block != 0u) {
        Ptr<Object_08BA9DB8_address> address = address_of(block->f4);
        address->f0 += 1u;
    }
    const u32 after = static_cast<u32>(static_cast<s32>(end - position) >> 3);
    if (count < after) {
        // Fewer new elements than follow the position: the last `count` go up past the end, the rest are assigned
        // backwards (shared-pointer assignment), the new value fills the gap.
        copy_shared_pairs_for_vector(game, end - (count << 3), end, end);
        const u32 moved = word(game, frame.at(0x20u));
        vector->end = vector->end + (moved << 3);
        u32 source = end - (moved << 3);
        u32 target = end;
        // what the fill below finds in v0 when nothing is assigned
        const s32 middle = static_cast<s32>(source - position) >> 3;
        for (s32 step = 0; step < middle; ++step) {
            source -= 8u;
            target -= 8u;
            const u32 old_block = Ptr<Object_08BA8D90_1>(target)->f4.old_value;
            const u32 answer = Ptr<Object_08BA9DB8_source>(source)->f0;
            Ptr<Object_08BA8D90_1>(target)->f0 = answer;
            const Ptr<Object_08BA9DB8_new_block> new_block = Ptr<Object_08BA9DB8_source>(source)->f4;
            if (new_block == old_block) continue;
            if (new_block != 0u) {
                Ptr<Object_08BA9DB8_address_v2> address = address_of(new_block->f4);
                address->f0 += 1u;
            }
            const Ptr<Object_08BA9DB8_held> previous = Ptr<Object_08BA8D90_1>(target)->f4.old_value;
            if (previous != 0u) release(game, previous);
            Ptr<Object_08BA8D90_1>(target)->f4.old_value = new_block;
        }
        const u32 filled = word(game, frame.at(0x20u));
        copy_shared_pair_list(game, position, position + (filled << 3), element);
    } else {
        // At least as many new elements as follow: the surplus is constructed at the end, the followers move up behind
        // it, the value overwrites the old range.
        func_08BA9068(game, end, count - after, element);
        const Ptr<Object_08BA8D90_1> grown = vector->end + ((word(game, frame.at(0x20u)) - after) << 3);
        vector->end = grown;
        copy_shared_pointers_uninitialized(game, position, end, grown);
        vector->end = vector->end + (after << 3);
        // the fill leaves v0 alone for an empty range
        copy_shared_pair_list(game, position, end, element);
    }

    // Release the frame element's block (`lw s0, 0x10($sp)`: the word stored above).
    const Ptr<Object_08BA9DB8_held> held = word(game, frame.at(0x10u));
    if (held != 0u) release(game, held);
}

} // namespace gt::game
