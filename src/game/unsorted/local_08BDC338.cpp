// Functions that share the helpers of this file.
#include "gt/globals/08CA1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old;
}

u32 release_shared(Game &game, u32 block) {
    if (own_count_down(game, block + 4u) != 1u) return 1u;
    call_virtual(game, block, 8u, {block});
    if (own_count_down(game, block + 8u) != 1u) return 1u;
    return call_virtual(game, block, 0xCu, {block}).v0;
}

struct InsertCallees {
    u32 move_tail;      // moves the (count) elements at the end out of the way
    u32 fill;           // copy-constructs `count` elements at a position from the frame element
    u32 fill_short;     // constructs the (count - after) new tail elements
    u32 move_short;     // shifts the `after` following elements up
    u32 message;        // the length_error message handed to the throw helper
    u32 build_front;    // copy-constructs the range before the position into the new block
    u32 build_fill;     // fills the new range
    u32 destroy;        // destroys the old range
};

constexpr InsertCallees kInsertSecond = {0x08BDBFE0u, 0x08BDC228u, 0x08BDC030u, 0x08BDC080u,
                                         text_08CA1A44, 0x08BDC1D8u, 0x08BDC188u, 0x08B8ECACu};

// vector = {begin +0, end +4, capacity +8}, element = {value +0, control block +4}; count == 0 does nothing.
void insert_shared_values(Game &game, u32 vector, u32 position, u32 count, u32 value, const InsertCallees &callees) {
    GT_FRAME(0x60u);
    put(game, frame.at(0x20u), count);
    if (count == 0u) return;  // v0 untouched
    const u32 end = word(game, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(game, vector + 8u) - end) >> 3);
    if (room < count) {
        // No room: a fresh block of size + max(size, count) elements.
        const u32 begin = word(game, vector);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
        put(game, frame.at(8u), size);
        if (0x1FFFFFFFu - size < count) throw_length_error(game, callees.message);
        const u32 grow = size < count ? count : size;
        const u32 total = size + grow;
        u32 bytes = 0xFFFFFFF8u;  // a wrapped total asks for -8 bytes
        u32 block = 0u;
        if (total < size) {
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        } else {
            bytes = total << 3;
            if (total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        const u32 front = call_address(game, callees.build_front, {word(game, vector), position, block, frame.at(3u)}).v0;
        call_address(game, callees.build_fill, {front, count, value, frame.at(2u)});
        const u32 back = call_address(game, callees.build_front, {position, word(game, vector + 4u), front + (count << 3), frame.at(1u)}).v0;
        call_address(game, callees.destroy, {word(game, vector), word(game, vector + 4u), frame.at(0u)});
        const u32 old_begin = word(game, vector);
        if (old_begin != 0u) gt_libc_free(game, old_begin);
        put(game, vector + 8u, block + bytes);
        put(game, vector + 4u, back);
        put(game, vector, block);
        return;
    }
    // Room: the value goes to a frame element first, holding one use of its control block.
    const u32 element = frame.at(0xCu);
    const u32 block = word(game, value + 4u);
    put(game, element, word(game, value));
    put(game, element + 4u, block);
    if (block != 0u) {
                         u32 address = block + 4u;
                         put(game, address, word(game, address) + 1u);
                     }
    const u32 after = static_cast<u32>(signed_of(end - position) >> 3);
    u32 filled;
    if (count < after) {
        const u32 source_end = end - (count << 3);
        call_address(game, callees.move_tail, {source_end, end, end, frame.at(6u)});
        const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 3);
        put(game, vector + 4u, word(game, vector + 4u) + (count << 3));
          // v0 as the fill finds it when nothing moves
        if (signed_of(middle) > 0) {
            u32 source = source_end;
            u32 destination = end;
            for (u32 index = 0u; index != middle; ++index) {
                source -= 8u;
                destination -= 8u;
                const u32 moved = word(game, source);
                const u32 old_block = word(game, destination + 4u);
                put(game, destination, moved);
                const u32 new_block = word(game, source + 4u);
                if (new_block == old_block) continue;
                if (new_block != 0u) {
                                         u32 address = new_block + 4u;
                                         put(game, address, word(game, address) + 1u);
                                     }
                const u32 previous = word(game, destination + 4u);
                if (previous != 0u) release_shared(game, previous);
                put(game, destination + 4u, new_block);
            }
        }
        filled = call_address(game, callees.fill, {position, position + (count << 3), element}).v0;
    } else {
        call_address(game, callees.fill_short, {end, count - after, element, frame.at(5u)});
        put(game, vector + 4u, word(game, vector + 4u) + ((count - after) << 3));
        call_address(game, callees.move_short, {position, end, word(game, vector + 4u), frame.at(4u)});
        put(game, vector + 4u, word(game, vector + 4u) + (after << 3));
        low_word_before(game, after << 3);   // 0x08BDC544
        filled = call_address(game, callees.fill, {position, end, element}).v0;
    }
    const u32 element_block = word(game, element + 4u);
    // sp_loads flags this `lw s0, 0x10($sp)`: it reads the frame element's control block again (the word stored at element
    // + 4 above), not a callee-saved register reload.
    (void)(element_block != 0u ? release_shared(game, element_block) : filled);
}

} // namespace

// 0x08BA9DB8: the insertion through the mirror library's eight callees.
// 0x08BDC338: the insertion through the second library's eight callees.
GT_FUNCTION(0x08BDC338u, insert_shared_values_2, Void, (Game &game, Ptr<Object_08916A3C> vector, u32 position, u32 count, Ptr<Object_08BDC338_3> value)) {
    insert_shared_values(game, vector, position, count, value, kInsertSecond);
}

} // namespace gt::game
