// Structured rewrites of functions from 08BC09EC on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08BC09ECu, func_08BC09EC, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x50u);
    const u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) {
            const u32 first = word(game, end - 8u);
            const u32 shared = word(game, end - 4u);
            put(game, end, first);
            put(game, end + 4u, shared);
            retain_block(game, shared);
        }
        put(game, vector + 4u, word(game, vector + 4u) + 8u);
        const u32 block = word(game, value + 4u);
        put(game, frame.at(0x10u), word(game, value));
        retain_block(game, block);
        const u32 top = word(game, vector + 4u);
        const u32 source_start = top - 0x10u;
        const s32 pairs = signed_of(source_start - position) >> 3;
        if (pairs > 0) {
            u32 source = source_start;
            u32 destination = top - 8u;
            for (s32 index = 0; index != pairs; ++index) {
                source -= 8u;
                destination -= 8u;
                const u32 moved = word(game, source);
                const u32 old_block = word(game, destination + 4u);
                put(game, destination, moved);
                const u32 new_block = word(game, source + 4u);
                if (new_block == old_block) continue;
                retain_block(game, new_block);
                release_block(game, word(game, destination + 4u));
                put(game, destination + 4u, new_block);
            }
        }
        const u32 saved = word(game, frame.at(0x10u));
        const u32 current = word(game, position + 4u);
        put(game, position, saved);
          // the result while no count below is touched
        if (block != current) {
            retain_block(game, block);
            release_block(game, word(game, position + 4u));
            put(game, position + 4u, block);
        }
        release_block(game, block);
        return;
    }
    const u32 begin = word(game, vector);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 3);
    if (count == 0x1FFFFFFFu) func_08B5ADDC(game, 0x08CA0DDCu);
    u32 slots;
    if (count == 0u) {
        slots = 1u;
    } else {
        slots = count << 1;
        if (slots < count) slots = 0x1FFFFFFFu;
    }
    u32 block = 0u;
    u32 bytes = 0u;
    if (slots != 0u) {
        bytes = slots << 3;
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    const u32 front = func_08BC099C(game, word(game, vector), position, block);
    if (front != 0u) {
        put(game, front, word(game, value));
        const u32 copied = word(game, value + 4u);
        put(game, front + 4u, copied);
        retain_block(game, copied);
    }
    const u32 last = func_08BC099C(game, position, word(game, vector + 4u), front + 8u);
    func_08BC08E4(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, last);
    put(game, vector, block);
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
GT_FUNCTION(0x08BDD948u, func_08BDD948, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    copy_pairs_r139(game.rt, game.ctx, a0, a1, a2);
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
GT_FUNCTION(0x08BDD9ACu, func_08BDD9AC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    copy_pairs_r139(game.rt, game.ctx, a0, a1, a2);
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
GT_FUNCTION(0x08BDDB70u, func_08BDDB70, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    copy_pairs_r139(game.rt, game.ctx, a0, a1, a2);
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
GT_FUNCTION(0x08BDDC38u, func_08BDDC38, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    copy_pairs_r139(game.rt, game.ctx, a0, a1, a2);
}

} // namespace gt::game
