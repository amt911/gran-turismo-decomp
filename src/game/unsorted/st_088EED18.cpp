// Structured rewrites of functions from 088EED18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies 0x40 bytes between self + 8 and self + 0x48 (byte +0x88 non-zero: +8 -> +0x48, else +0x48 -> +8).
// v0 = word(self) early (with v1 = self + 8) when word(self) is zero; otherwise v0 is the first word of the last 16-byte group.
GT_FUNCTION(0x088EED18u, copy_between_internal_buffers, Void, (Game &game, Ptr<Object_088EEC88> self)) {
    const Ptr<Object_088EEC88_1> flag = self->source;
    if (flag == 0u) {
        return;
    }
    const bool flagged = self->f88 != 0u;
    const Ptr<Object_088EEC88_1> source = flagged ? address_of(self->buffer) : address_of(self->inline_block);
    const Ptr<Object_088EEC88_1> dest = flagged ? address_of(self->inline_block) : address_of(self->buffer);
    const u32 end = source + 0x40u;
    if (((source | dest) & 3u) != 0u) {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = unaligned_word(game, from);
            const u32 w1 = unaligned_word(game, from + 4u);
            const u32 w2 = unaligned_word(game, from + 8u);
            const u32 w3 = unaligned_word(game, from + 0xCu);
            put_unaligned(game, to, w0);
            put_unaligned(game, to + 4u, w1);
            put_unaligned(game, to + 8u, w2);
            put_unaligned(game, to + 0xCu, w3);
        }
    } else {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            put(game, to, w0);
            put(game, to + 4u, w1);
            put(game, to + 8u, w2);
            put(game, to + 0xCu, w3);
        }
    }
}

// Copies 0x40 bytes between the block at word(self) and self + 8 (byte +0x88 non-zero: pointer -> +8, else +8 -> pointer).
// When word(self) is zero, returns early leaving v0 untouched (v1 = 0); otherwise v0 is the first word of the last 16-byte group.
GT_FUNCTION(0x088EEDD8u, copy_between_source_and_buffer, Void, (Game &game, Ptr<Object_088EEC88> self)) {
    const Ptr<Object_088EEC88_1> pointer = self->source;
    if (pointer == 0u) return;
    const bool flagged = self->f88 != 0u;
    const Ptr<Object_088EEC88_1> source = flagged ? pointer : address_of(self->buffer);
    const Ptr<Object_088EEC88_1> dest = flagged ? address_of(self->buffer) : pointer;
    const u32 end = source + 0x40u;
    if (((source | dest) & 3u) != 0u) {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = unaligned_word(game, from);
            const u32 w1 = unaligned_word(game, from + 4u);
            const u32 w2 = unaligned_word(game, from + 8u);
            const u32 w3 = unaligned_word(game, from + 0xCu);
            put_unaligned(game, to, w0);
            put_unaligned(game, to + 4u, w1);
            put_unaligned(game, to + 8u, w2);
            put_unaligned(game, to + 0xCu, w3);
        }
    } else {
        for (u32 from = source, to = dest; from != end; from += 0x10u, to += 0x10u) {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            put(game, to, w0);
            put(game, to + 4u, w1);
            put(game, to + 8u, w2);
            put(game, to + 0xCu, w3);
        }
    }
}

// Returns 1 when the record's halfword at +0 and byte at +2 are zero and byte +3 has bit 3 set; 0 otherwise.
GT_FUNCTION(0x088F0F68u, is_record_marked_2, Word, (Game &game, Ptr<Object_088F0EF4> record)) {
    u32 marked = 0u;
    if (record->f0 == 0u && record->f2 == 0u && (record->flags & 8u) != 0u) marked = 1u;
    return marked;
}

// Sets bit index in the bitmap word at this + 0x2C + (index >> 5) * 4, only for 0 <= index < 4.
// v0 is left as the word offset when the index is 4 or more, and as the new word after the store.
GT_FUNCTION(0x088F8A20u, mask_slot, Void, (Game &game, Ptr<Object_08865F04_2> this_object, s32 index)) {
    if (index < 0) return;
    const Ptr<Object_088F8A20_slot> slot = address_of(this_object->slot_mask[index >> 5]);
    if (index >= 4) {
        return;
    }
    const u32 updated = slot->bitmask[0u] | (1u << (static_cast<u32>(index) & 31u));
    slot->bitmask[0u] = updated;
}

// Wraps f12 into the range of the block at word(self + 0x1F8): value = index * block[+0x14] + f12, the index being a1
// (at least 0, wrapped by the count from 0x08907AA0 when past it). Above block[+0x18] it drops by that many steps; then
// below table[+4] (or if it was below it and not above the bound) it grows one step. Result in f0, table in v0.
GT_FUNCTION(0x08918FB0u, get_wrapped_step_position, Float, (Game &game, Ptr<Object_08918B40> self, u32 limit, float input)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}});
    u32 index = static_cast<s32>(limit) > 0 ? limit : 0u;
    const u32 count = count_inner_steps(game, self->first_table);
    if (signed_of(count + 1u) < signed_of(index)) {
        index = count + static_cast<u32>(remainder(static_cast<s32>(index - count + 1u), static_cast<s32>(count))) - 1u;
    }
    Ptr<Object_08907AA0> block = self->first_table;
    float value = psp_mul(static_cast<float>(static_cast<s32>(index)), block->row_size) + input;
    const float low = block->end;
    Ptr<Object_08918D88_2> table = block->entries;
    if (low < value) {
        // above the low bound: shift it down one row
        const u32 steps = count_inner_steps(game, block);
        block = self->first_table;
        value -= psp_mul(static_cast<float>(static_cast<s32>(steps)), block->row_size);
        table = block->entries;
        if (value < table->start_time) value += block->row_size;
    } else if (value < table->start_time) {
        value += block->row_size;
    }
    return value;
}

} // namespace gt::game
