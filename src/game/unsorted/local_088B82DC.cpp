// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Returns a block (its data pointer, 8 past the header) to the pool's circular free list, merging it with its neighbours.
// Sets the pool up on first use.
static void free_block(Game &game, u32 pointer) {
    constexpr u32 kPool = &g_pool_state;
    constexpr u32 kGuard = &g_pool_state_is_ready;
    constexpr u32 kListHead = &g_pool_list_sentinel;
    if (s8_at(game, kGuard) == 0 && static_cast<u32>(cxa_guard_acquire(game, kGuard)) != 0u) {
        put(game, kPool + 0x18u, 0x1001u);
        put(game, kPool + 0xCu, kListHead);
        put(game, kPool + 0x10u, 0u);
        put(game, kPool + 4u, 0u);
        put(game, kPool + 8u, 0u);
        put(game, kPool + 0x14u, kListHead);
        put(game, kPool + 0x1Cu, 0u);
        put(game, kPool + 0x20u, 0u);
        put(game, kPool + 0x24u, 0u);
        put(game, kPool, 0u);
        cxa_guard_release(game, kGuard);
        libc_atexit(game, 0x088B8234u);
    }

    const u32 block = pointer - 8u;
    u32 previous = word(game, kPool + 0x14u);
    u32 next = 0u;
    for (;;) {
        next = word(game, previous);
        if (previous < block && block < next) break;
        if (!(previous < next) && (previous < block || block < next)) break;
        previous = next;
    }
    put(game, kPool + 0x20u, word(game, kPool + 0x20u) - word(game, block + 4u));
    const u32 size = word(game, block + 4u);
    next = word(game, previous);
    if (block + size * 8u == next) {
        put(game, block + 4u, size + word(game, next + 4u));
        put(game, block, word(game, next));
    } else {
        put(game, block, next);
    }
    const u32 previous_size = word(game, previous + 4u);
    if (block == previous + previous_size * 8u) {
        put(game, previous + 4u, previous_size + word(game, block + 4u));
        put(game, previous, word(game, block));
    } else {
        put(game, previous, block);
    }
    put(game, kPool + 0x14u, previous);
}

} // namespace

// Per-frame housekeeping of the allocator state (0x08D75F9C): walks the pair at +0x24/+0x28 with 08BB1B20 and frees the
// buffer at +0x24 when set, then walks the pair at +0/+4 with 08BB1B30 (clearing +0x14) and frees the buffer at +0.
GT_FUNCTION(0x088B82DCu, release_global_buffers, Word, (Game &game)) {
    constexpr u32 kState = &g_size_class_pools;
    constexpr u32 kPool = &g_pool_state;
    GT_FRAME(0x30u);
    func_08BB1B20(game, word(game, kState + 0x24u), word(game, kState + 0x28u));
    u32 pointer = word(game, kState + 0x24u);
    if (pointer != 0u) free_block(game, pointer);

    const u32 begin = word(game, kState), end = word(game, kState + 4u);
    put(game, kState + 0x14u, 0u);
    func_08BB1B30(game, begin, end);
    pointer = word(game, kState);
    if (pointer == 0u) return 0x08D70000u;
    free_block(game, pointer);
    return kPool;
}

} // namespace gt::game
