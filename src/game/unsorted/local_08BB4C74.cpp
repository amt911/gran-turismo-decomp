// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void pool_init(Game &game, u32 once) {
    constexpr u32 kOnce = &g_pool_state_is_ready;
    constexpr u32 kPool = &g_pool_state;
    constexpr u32 kBlockLimit = 0x1001u;
    constexpr u32 kSentinel = &g_pool_list_sentinel;
    constexpr u32 kAtexit = 0x088B8234u;
    if (u8_at(game, kOnce) != 0u) return;
    if (static_cast<u32>(cxa_guard_acquire(game, once)) == 0u) return;
    put(game, kPool + 0x18u, kBlockLimit);
    put(game, kPool + 0x0Cu, kSentinel);
    put(game, kPool + 0x10u, 0u);
    put(game, kPool + 0x04u, 0u);
    put(game, kPool + 0x08u, 0u);
    put(game, kPool + 0x14u, kSentinel);
    put(game, kPool + 0x1Cu, 0u);
    put(game, kPool + 0x20u, 0u);
    put(game, kPool + 0x24u, 0u);
    put(game, kPool, 0u);
    cxa_guard_release(game, once);
    libc_atexit(game, kAtexit);
}

u32 find_record_below(Game &game, u32 block) {
    constexpr u32 kPool = &g_pool_state;
    const u32 hint = word(game, kPool + 0x14u);
    u32 node = hint;
    for (;;) {
        const u32 next = word(game, node);
        if (node >= block) {
            if (node < next) { node = next; continue; }
            if (block < next) return node;
            node = next;
            continue;
        }
        if (block < next) return node;
        if (node < next) { node = next; continue; }
        return node;
    }
}

void free_block(Game &game, u32 start) {
    constexpr u32 kPool = &g_pool_state;
    pool_init(game, &g_pool_state_is_ready);
    const u32 block = start - 8u;
    const u32 node = find_record_below(game, block);
    put(game, kPool + 0x20u, word(game, kPool + 0x20u) - word(game, block + 4u));
    const u32 count = word(game, block + 4u);
    const u32 successor = word(game, node);
    if (block + (count << 3) != successor) {
        put(game, block, successor);
    } else {
        put(game, block + 4u, count + word(game, successor + 4u));
        put(game, block, word(game, successor));
    }
    const u32 node_count = word(game, node + 4u);
    if (block != node + (node_count << 3)) {
        put(game, node, block);
    } else {
        put(game, node + 4u, node_count + word(game, block + 4u));
        put(game, node, word(game, block));
    }
    put(game, kPool + 0x14u, node);
}

u32 allocate_blocks(Game &game, u32 want, u32 spare) {
    constexpr u32 kPool = &g_pool_state;
    for (;;) {
        const u32 circle = word(game, kPool + 0x14u);
        u32 node = circle;
        u32 block = word(game, node);
        if (word(game, block + 4u) >= want) {
            // A record with room: take the blocks from its tail (or unlink it whole).
            const u32 count = word(game, block + 4u);
            if (count == want) {
                put(game, node, word(game, block));
            } else {
                put(game, block + 4u, count - want);
                block = block + ((count - want) << 3);
                put(game, block + 4u, want);
            }
            put(game, kPool + 0x14u, node);
            const u32 used = want + word(game, kPool + 0x20u);
            put(game, kPool + 0x20u, used);
            if (word(game, kPool + 0x24u) < used) put(game, kPool + 0x24u, used);
            return block + 8u;
        }
        // Walk the circle: every record reached is already known to be too small.
        u32 candidate = block;
        u32 predecessor = circle;
        for (;;) {
            if (candidate == circle) break;
            predecessor = candidate;
            candidate = word(game, candidate);
            if (word(game, candidate + 4u) >= want) {
                const u32 count = word(game, candidate + 4u);
                if (count == want) {
                    put(game, predecessor, word(game, candidate));
                } else {
                    put(game, candidate + 4u, count - want);
                    candidate = candidate + ((count - want) << 3);
                    put(game, candidate + 4u, want);
                }
                put(game, kPool + 0x14u, predecessor);
                const u32 used = want + word(game, kPool + 0x20u);
                put(game, kPool + 0x20u, used);
                if (word(game, kPool + 0x24u) < used) put(game, kPool + 0x24u, used);
                return candidate + 8u;
            }
        }
        // Nothing big enough: a new chunk of at least `limit` blocks, and the limit grows by half.
        const u32 limit = word(game, kPool + 0x18u);
        const u32 blocks = want < limit ? limit : want;  // `movz s1, s3, v0` with v0 = want < limit: the larger
        const u32 chunk = allocate_aligned_with_retry(game, 0x10u, blocks << 3);
        if (chunk == 0u) return 0u;
        put(game, spare, chunk);
        const u32 grown = word(game, kPool + 0x18u);  // read again after the allocation
        put(game, kPool + 0x18u, grown + (grown >> 1));
        const u32 end_slot = word(game, kPool + 0x04u);
        const u32 storage_end = word(game, kPool + 0x08u);
        if (end_slot == storage_end) {
            insert_word_with_malloc_growth(game, kPool, end_slot, spare);
        } else if (end_slot != 0u) {
            put(game, end_slot, chunk);
            put(game, kPool + 0x04u, word(game, kPool + 0x04u) + 4u);
        } else {
            put(game, kPool + 0x04u, 4u);
        }
        put(game, kPool + 0x1Cu, blocks + word(game, kPool + 0x1Cu));
        put(game, chunk + 4u, blocks);
        const u32 payload = chunk + 8u;
        // The chunk is counted in use and then freed: the splice below takes its blocks out again.
        put(game, kPool + 0x20u, blocks + word(game, kPool + 0x20u));
        if (payload == 0u) continue;
        // Splice the chunk into the address-ordered list (a new chunk is above every earlier one).
        u32 after = word(game, kPool + 0x14u);
        for (;;) {
            const u32 next = word(game, after);
            if (after < chunk) {
                if (chunk < next) break;
                if (after < next) { after = next; continue; }
                break;
            }
            if (after < next) { after = next; continue; }
            if (chunk < next) break;
            after = next;
        }
        put(game, kPool + 0x20u, word(game, kPool + 0x20u) - word(game, chunk + 4u));
        const u32 chunk_count = word(game, chunk + 4u);
        const u32 successor = word(game, after);
        if (chunk + (chunk_count << 3) != successor) {
            put(game, chunk, successor);
        } else {
            put(game, chunk + 4u, chunk_count + word(game, successor + 4u));
            put(game, chunk, word(game, successor));
        }
        const u32 node_count = word(game, after + 4u);
        if (chunk != after + (node_count << 3)) {
            put(game, after, chunk);
        } else {
            put(game, after + 4u, node_count + word(game, chunk + 4u));
            put(game, after, word(game, chunk));
        }
        put(game, kPool + 0x14u, after);
    }
}

// 0x08BB35FC / 0x08BB4C74: the insert. `copy_words` is 0x08BB1CAC / 0x08BB1B5C (the word copy that answers the
// advanced destination) and `walk` 0x08BB1C1C / 0x08BB1B4C (the no-op `for (p = first; p != last; p += 4)` the
// original runs over the old range); `once_slot` is the .rodata word holding the pool's once object.
void insert_at(Game &game, u32 self, u32 at, u32 value_at, u32 copy_words, u32 walk, u32 once_slot) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    constexpr u32 kMaxItems = 0x3FFFFFFFu;
    constexpr u32 kLengthError = text_08CA0A48;
    GT_FRAME(0x40u);
    const u32 end = word(game, self + 4u);
    const u32 storage_end = word(game, self + 8u);
    if (end != storage_end) {
        // Room left: move the last element onto `end`, then the tail up by one.
        u32 top = end;
        u32 last = end;
        if (end != 0u) {
            put(game, end, word(game, end - 4u));
            top = word(game, self + 4u);
        } else {
            top = 0u;
        }
        const u32 bytes = ((top - 4u) - at) & ~3u;
        put(game, self + 4u, last + 4u);
        const u32 value = word(game, value_at);
        gt_libc_memmove(game, top - bytes, at, bytes);
        put(game, at, value);
        return;
    }
    // Full: the new size is one element, or twice the old one.
    const u32 old_begin = word(game, self);
    const u32 size = static_cast<u32>(static_cast<s32>(end - old_begin) >> 2);  // `sra`
    if (size == kMaxItems) (void)throw_length_error(game, kLengthError);
    u32 capacity_bytes;
    if (size == 0u) {
        capacity_bytes = 4u;
    } else {
        const u32 doubled = size << 1;
        capacity_bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2;
    }
    pool_init(game, word(game, once_slot));
    const u32 blocks = ((capacity_bytes + 7u) >> 3) + 1u;
    const u32 fresh = allocate_blocks(game, blocks, frame.at(4u));
    // The head [begin, at) goes first and *value right behind it; the tail [at, end) follows.
    // The begin is read again here (`lw a0, 0(s2)` after the allocation).
    answer = call_address(game, copy_words, {word(game, self), at, fresh, frame.at(2u)}).v0;
    const u32 insert_at_pointer = answer;
    if (insert_at_pointer != 0u) put(game, insert_at_pointer, word(game, value_at));
    const u32 new_end = call_address(game, copy_words, {at, word(game, self + 4u), insert_at_pointer + 4u, frame.at(1u)}).v0;
    call_address(game, walk, {word(game, self), word(game, self + 4u), frame.at(0u), frame.at(1u)});
    // The old storage goes back to the pool when there was one.
    const u32 old_storage = word(game, self);
    if (old_storage != 0u) free_block(game, old_storage);
    answer_2 = fresh + capacity_bytes;
    put(game, self + 8u, answer_2);
    put(game, self + 4u, new_end);
    put(game, self, fresh);
}

} // namespace

// 0x08BB4C74: the same body for the other instantiation (its helpers are 0x08BB1B5C / 0x08BB1B4C, its once slot
// 0x08CB6064).
GT_FUNCTION(0x08BB4C74u, insert_pooled_element_into_key_vector, Void, (Game &game, Ptr<Object_08BB4C74> self, Ptr<Object_08BB4C74_1> at, Ptr<Object_08BB4C74_2> value_at)) {
    insert_at(game, self, at, value_at, 0x08BB1B5Cu, 0x08BB1B4Cu, table_08CB6064);
}

} // namespace gt::game
