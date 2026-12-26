// Functions that share the helpers of this file.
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
// gives it. A smaller destination buffer is replaced by a fresh one of source's size (func_08B35DA0 allocates it, the
// elements are copied with func_08B8FFA8, the old ones destroyed with func_08B8FE44 and the block freed with
// func_08B35254); otherwise the elements are assigned in place and either the destination's tail is destroyed
// (func_08B8F680) or the source's remainder is copied into the buffer (func_08B8FFA8). Every path leaves the end at
// begin + count * 0x10 and v0 = self. The flags at sp+0..3 are the callees' outputs.
GT_FUNCTION(0x08B90024u, func_08B90024, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x50u);
    if (source == self) {
        return;
    }
    const u32 source_begin = word(game, source);
    const u32 source_end = word(game, source + 4u);
    const s32 count = static_cast<s32>(source_end - source_begin) >> 4;
    const s32 capacity = static_cast<s32>(word(game, self + 8u) - word(game, self)) >> 4;
    if (static_cast<u32>(capacity) < static_cast<u32>(count)) {
        u32 bytes = 0u;
        u32 fresh = 0u;
        if (count != 0) {
            bytes = static_cast<u32>(count) << 4;
            fresh = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        func_08B8FFA8(game, source_begin, source_end, fresh);
        func_08B8FE44(game, word(game, self), word(game, self + 4u), frame.at(3u));
        if (word(game, self) != 0u) (void)gt_libc_free(game, word(game, self));
        put(game, self + 8u, fresh + bytes);
        put(game, self, fresh);
        put(game, self + 4u, fresh + bytes);
        return;
    }
    const s32 size = static_cast<s32>(word(game, self + 4u) - word(game, self)) >> 4;
    u32 position = word(game, self);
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
        func_08B8F680(game, position, word(game, self + 4u), frame.at(2u));
        put(game, self + 4u, word(game, self) + (static_cast<u32>(count) << 4));
        return;
    }
    // The destination is shorter than the source: the delay slot of the branch keeps `size` at sp+0x10, and the loop
    // reads it back each time round.
    put(game, frame.at(0x10u), static_cast<u32>(size));
    u32 remainder_begin = source_begin;
    u32 remainder_end = source_end;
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
        remainder_begin = word(game, source);
        remainder_end = word(game, source + 4u);
    }
    // The source's remainder starts at the byte offset the destination's end sits at (the low four bits of that
    // difference are cleared by the original's `ins`).
    const u32 end_now = word(game, self + 4u);
    const u32 offset = (end_now - word(game, self)) & ~0xFu;
    func_08B8FFA8(game, remainder_begin + offset, remainder_end, end_now);
    put(game, self + 4u, word(game, self) + (static_cast<u32>(count) << 4));
}

} // namespace gt::game
