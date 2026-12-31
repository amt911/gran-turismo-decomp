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

GT_FUNCTION(0x08BA86F4u, insert_n_shared_pairs, Void, (Game &game, Ptr<Object_08BA7D2C> vector, Ptr<Object_08BA76B8_1> position, u32 count, Ptr<Object_08BA7F34_2> value)) {
    GT_FRAME(0x60u);
    put(game, frame.at(0x20u), count);
    if (count == 0u) return;  // v0 is untouched, as the original leaves it
    const Ptr<Object_08BA76B8_1> end = vector->end;
    const u32 capacity = vector->capacity;
    const u32 room = capacity - end;
    if (static_cast<u32>(signed_of(room) >> 3) < count) {
        Ptr<Object_08BA76B8> begin = vector->begin;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
        put(game, frame.at(8u), size);
        if (0x1FFFFFFFu - size < count) throw_length_error(game, text_08CA0718);
        const u32 grow = word(game, size < count ? frame.at(0x20u) : frame.at(8u));
        const u32 total = size + grow;
        u32 bytes = 0xFFFFFFF8u;
        Ptr<Object_08BA76B8> block = 0u;
        if (total < size) {
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        } else {
            bytes = total << 3;
            if (total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        if (total != 0u) begin = vector->begin;  // read again after the allocation
        const Ptr<Object_08BA76B8> front = copy_construct_shared_pair_range(game, begin, position, block);
        // The copies go on after the inserted ones: from `front`, which the fill (void) does not return.
        func_08BA7F34(game, front, word(game, frame.at(0x20u)), value);
        const Ptr<Object_08BA76B8_1> back = copy_construct_shared_pair_range(game, position, vector->end, front + (word(game, frame.at(0x20u)) << 3));
        release_shared_handle_range(game, vector->begin, vector->end, frame.at(0u));
        const Ptr<Object_08BA76B8> old_begin = vector->begin;
        if (old_begin != 0u) gt_libc_free(game, old_begin);
        vector->capacity = block + bytes;
        vector->end = back;
        vector->begin = block;
        return;
    }
    // With room: the value goes to the frame element first, holding one use of its control block.
    const u32 element = frame.at(0xCu);
    const Ptr<Object_08BA86F4_block> block = value->block;
    put(game, element + 4u, block);
    put(game, element, value->f0);
    if (block != 0u) {
                         Ptr<Object_08BA86F4_address> address = address_of(block->f4);
                         address->f0 += 1u;
                     }
    const u32 after = static_cast<u32>(signed_of(vector->end - position) >> 3);
    if (count < after) {
        const Ptr<Object_08BA76B8_1> old_end = vector->end;
        copy_shared_pointers_for_reserve(game, old_end - (count << 3), old_end, old_end);
        const Ptr<Object_08BA86F4_source> source_end = old_end - (word(game, frame.at(0x20u)) << 3);
        const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 3);
        vector->end = vector->end + (word(game, frame.at(0x20u)) << 3);
        if (signed_of(middle) > 0) {
            u32 source = source_end;
            u32 destination = old_end;
            for (u32 index = 0u; index != middle; ++index) {
                source -= 8u;
                destination -= 8u;
                const u32 moved = Ptr<Object_08BA86F4_source>(source)->f0;
                const u32 old_block = Ptr<Object_08BA76B8_1>(destination)->f4.previous;
                Ptr<Object_08BA76B8_1>(destination)->f0 = moved;
                const Ptr<Object_08BA86F4_new_block> new_block = Ptr<Object_08BA86F4_source>(source)->f4;
                const Ptr<Object_08BA86F4_slot> slot = address_of(Ptr<Object_08BA76B8_1>(destination)->f4);
                if (new_block == old_block) continue;
                if (new_block != 0u) {
                                         Ptr<Object_08BA86F4_address_v2> address = address_of(new_block->address);
                                         address->f0 += 1u;
                                     }
                const Ptr<Object_08BA86F4_new_block> previous = slot->previous;
                if (previous != 0u) release_shared(game, previous);
                slot->previous = new_block;
            }
        }
        fill_inserted_shared_pairs(game, position, position + (word(game, frame.at(0x20u)) << 3), element);
    } else {
        func_08BA7E94(game, end, count - after, element);
        const Ptr<Object_08BA76B8_1> new_end = vector->end + ((word(game, frame.at(0x20u)) - after) << 3);
        vector->end = new_end;
        copy_shared_pairs(game, position, end, pointer_cast<Object_08BA7EE4_2>(new_end));
        vector->end = vector->end + (after << 3);
          // what the fill of an empty range leaves
        fill_inserted_shared_pairs(game, position, end, element);
    }
    const u32 element_block = word(game, frame.at(0x10u));
    if (element_block != 0u) release_shared(game, element_block);
}

} // namespace gt::game
