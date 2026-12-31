// Functions that share the helpers of this file.
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_shared(Game &game, u32 object) {
    if (object == 0u) return;
    if (!own_count_down(game, object + 4u)) return;
    call_virtual(game, object, 8u, {object});
    if (own_count_down(game, object + 8u)) (void)call_virtual(game, object, 0xCu, {object});
}

void assign_block(Game &game, u32 slot, u32 block) {
    const u32 previous = word(game, slot + 4u);
    if (block == previous) return;
    if (block != 0u) {
                         u32 address = block + 4u;
                         put(game, address, word(game, address) + 1u);
                     }
    release_shared(game, previous);
    put(game, slot + 4u, block);
}

} // namespace

// 0x08B90024 (self = a0, source = a1): the vector<{pointer, control block}> assignment, in the three shapes libstdc++
// gives it. A smaller destination buffer is replaced by a fresh one of source's size (gt_libc_malloc allocates it, the
// elements are copied with uninitialized_copy_shared_entries_2, the old ones destroyed with destroy_shared_entry_range_2 and the block freed with
// gt_libc_free); otherwise the elements are assigned in place and either the destination's tail is destroyed
// (destroy_shared_entry_range) or the source's remainder is copied into the buffer (uninitialized_copy_shared_entries_2). Every path leaves the end at
// begin + count * 0x10 and v0 = self. The flags at sp+0..3 are the callees' outputs.
GT_FUNCTION(0x08B90024u, assign_shared_entry_vector, Void, (Game &game, Ptr<Object_088D8F8C_1> self, Ptr<Object_088D8F8C_1> source)) {
    GT_FRAME(0x50u);
    if (source == self) {
        return;
    }
    const Ptr<Object_088E884C_1> source_begin = source->begin;
    const Ptr<Object_08B8F680> source_end = source->end;
    const s32 count = static_cast<s32>(source_end - source_begin) >> 4;
    const s32 capacity = static_cast<s32>(self->capacity_end - self->begin) >> 4;
    if (static_cast<u32>(capacity) < static_cast<u32>(count)) {
        u32 bytes = 0u;
        Ptr<Object_088E884C_1> fresh = 0u;
        if (count != 0) {
            bytes = static_cast<u32>(count) << 4;
            fresh = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        uninitialized_copy_shared_entries_2(game, source_begin, source_end, fresh);
        destroy_shared_entry_range_2(game, self->begin, self->end, frame.at(3u));
        if (self->begin != 0u) (void)gt_libc_free(game, self->begin);
        self->capacity_end = fresh + bytes;
        self->begin = fresh;
        self->end = fresh + bytes;
        return;
    }
    const s32 size = static_cast<s32>(self->end - self->begin) >> 4;
    u32 position = self->begin;
    u32 from = source_begin;
    if (static_cast<u32>(size) >= static_cast<u32>(count)) {
        // Everything is assigned in place; the destination's tail past the new size is destroyed.
        for (s32 i = 0; i < count; ++i) {
            {
                put(game, position, word(game, from));
                assign_block(game, position, word(game, from + 4u));
                put(game, position + 8u, word(game, from + 8u));
                assign_block(game, position + 8u, word(game, from + 0xCu));
            }
            position += 0x10u;
            from += 0x10u;
        }
        destroy_shared_entry_range(game, position, self->end, frame.at(2u));
        self->end = self->begin + (static_cast<u32>(count) << 4);
        return;
    }
    // The destination is shorter than the source: the delay slot of the branch keeps `size` at sp+0x10, and the loop
    // reads it back each time round.
    put(game, frame.at(0x10u), static_cast<u32>(size));
    Ptr<Object_088E884C_1> remainder_begin = source_begin;
    Ptr<Object_08B8F680> remainder_end = source_end;
    if (size > 0) {
        s32 done = 0;
        do {
            {
                put(game, position, word(game, from));
                assign_block(game, position, word(game, from + 4u));
                put(game, position + 8u, word(game, from + 8u));
                assign_block(game, position + 8u, word(game, from + 0xCu));
            }
            ++done;
            from += 0x10u;
            position += 0x10u;
        } while (static_cast<u32>(done) != word(game, frame.at(0x10u)));
        remainder_begin = source->begin;
        remainder_end = source->end;
    }
    // The source's remainder starts at the byte offset the destination's end sits at (the low four bits of that
    // difference are cleared by the original's `ins`).
    const Ptr<Object_08B8F680> end_now = self->end;
    const u32 offset = (end_now - self->begin) & ~0xFu;
    uninitialized_copy_shared_entries_2(game, remainder_begin + offset, remainder_end, end_now);
    self->end = self->begin + (static_cast<u32>(count) << 4);
}

} // namespace gt::game
