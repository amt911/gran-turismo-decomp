// Structured rewrites of functions from 08BC09EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC09EC {

using namespace gt::game::structured;

namespace {

// Copies count 2-byte elements, stepping both by 2 (nothing stored while destination is null); v0 is the last first byte read.
static void copy_pairs_r139(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 count, u32 source) {
    for (u32 index = 0u; index != count; ++index) {
        if (destination != 0u) {
            const u32 first = u8_at(rt, source);
            put8(rt, destination, first);
            put8(rt, destination + 1u, u8_at(rt, source + 1u));
            give(ctx, first);
        }
        destination += 2u;
    }
}

} // namespace

} // namespace st_08BC09EC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BC09EC;

// Inserts an 8-byte value {word +0, shared-pointer block +4} into the vector at `position` (the libstdc++ _M_insert_aux).
// With room: the last element is copied one past the end (its block retained), end moves up, the value is copied to a frame
// element (block retained), [position, end-1) is shifted up one by one (word, then block: retain new, release old) and the
// value is stored at position the same way; the frame element's block is released last. Full: capacity doubles (at least 1,
// at most 0x1FFFFFFF; 0x08B5ADDC(0x08CA0DDC) throws past that), 0x08B35DA0 allocates, 0x08BC099C copies the prefix and the
// suffix around the retained value, 0x08BC08E4 destroys and guest::free frees the old range, begin/end/capacity update.
GT_FUNCTION(0x08BC09ECu, insert_shared_pair, Void, (Game &game, Ptr<Object_08BC09EC> vector, Ptr<Object_08BC08E4_1> position, Ptr<Object_08BC09EC_2> value)) {
    GT_FRAME(0x50u);
    const Ptr<Object_08BC08E4_1> end = vector->f4;
    if (end != vector->end_of_storage) {
        if (end != 0u) {
            const u32 first = word(game, end - 8u);
            const u32 shared = word(game, end - 4u);
            end->f0 = first;
            end->shared = shared;
            retain_block(game, shared);
        }
        vector->f4 = vector->f4 + 8u;
        const u32 block = value->f4;
        put(game, frame.at(0x10u), value->f0);
        retain_block(game, block);
        const Ptr<Object_08BC08E4_1> top = vector->f4;
        const Ptr<Object_08BC09EC_source> source_start = top - 0x10u;
        const s32 pairs = signed_of(source_start - position) >> 3;
        if (pairs > 0) {
            u32 source = source_start;
            u32 destination = top - 8u;
            for (s32 index = 0; index != pairs; ++index) {
                source -= 8u;
                destination -= 8u;
                const u32 moved = Ptr<Object_08BC09EC_source>(source)->f0;
                const u32 old_block = Ptr<Object_08BC09EC_destination>(destination)->f4;
                Ptr<Object_08BC09EC_destination>(destination)->f0 = moved;
                const u32 new_block = Ptr<Object_08BC09EC_source>(source)->f4;
                if (new_block == old_block) continue;
                retain_block(game, new_block);
                release_block(game, Ptr<Object_08BC09EC_destination>(destination)->f4);
                Ptr<Object_08BC09EC_destination>(destination)->f4 = new_block;
            }
        }
        const u32 saved = word(game, frame.at(0x10u));
        const u32 current = position->shared;
        position->f0 = saved;
          // the result while no count below is touched
        if (block != current) {
            retain_block(game, block);
            release_block(game, position->shared);
            position->shared = block;
        }
        release_block(game, block);
        return;
    }
    const Ptr<Object_08BC08E4> begin = vector->begin;
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 3);
    if (count == 0x1FFFFFFFu) throw_length_error(game, text_08CA0DDC);
    u32 slots;
    if (count == 0u) {
        slots = 1u;
    } else {
        slots = count << 1;
        if (slots < count) slots = 0x1FFFFFFFu;
    }
    Ptr<Object_08BC08E4> block = 0u;
    u32 bytes = 0u;
    if (slots != 0u) {
        bytes = slots << 3;
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    const Ptr<Object_08BC09EC_front> front = copy_counted_pairs_2(game, pointer_cast<Object_08BC099C>(vector->begin), position, block);
    if (front != 0u) {
        front->f0 = value->f0;
        const u32 copied = value->f4;
        front->f4 = copied;
        retain_block(game, copied);
    }
    const Ptr<Object_08BC08E4_1> last = copy_counted_pairs_2(game, pointer_cast<Object_08BC099C>(position), vector->f4, address_of(front->f8));
    release_handle_range_2(game, vector->begin, vector->f4, frame.at(0u));
    const Ptr<Object_08BC08E4> old_begin = vector->begin;
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    vector->end_of_storage = block + bytes;
    vector->f4 = last;
    vector->begin = block;
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
GT_FUNCTION(0x08BDD948u, func_08BDD948, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    copy_pairs_r139(game.rt, game.ctx, destination, count, source);
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
GT_FUNCTION(0x08BDD9ACu, func_08BDD9AC, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    copy_pairs_r139(game.rt, game.ctx, destination, count, source);
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
GT_FUNCTION(0x08BDDB70u, func_08BDDB70, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    copy_pairs_r139(game.rt, game.ctx, destination, count, source);
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
GT_FUNCTION(0x08BDDC38u, func_08BDDC38, Void, (Game &game, u32 destination, u32 count, u32 source)) {
    copy_pairs_r139(game.rt, game.ctx, destination, count, source);
}

} // namespace gt::game
