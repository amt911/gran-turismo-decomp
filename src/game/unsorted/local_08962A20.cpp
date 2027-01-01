// Functions that share the helpers of this file.
#include "gt/globals/08D41.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

// Destructor of the object at `self`: destroys its members at +0x40 and +8, then releases the shared pointer whose control block is at +4
// (use count at +4, weak count at +8; virtual slot 8 disposes, the tail jump to slot 0xC destroys).
GT_FUNCTION(0x08962A20u, destroy_shared_object, Word, (Game &game, Ptr<Object_08962918> self)) {
    GT_FRAME(0x10u);
    func_08B28BE0(game);
    const u32 left = destroy_block_nodes_and_mutex(game, address_of(self->block_nodes));
    const Ptr<Object_08962A20_block> block = self->block;
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const Ptr<Object_08962A20_table> table = block->table;
    const u32 destroy = table->destroy;
    frame.close();
    low_word_before(game, table);
    high_word_before(game, block + 8u);
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// Initialiser: stores 1.0f, `count` and `kind` in the header at `self`, allocates count * 8 bytes (begin/end/limit at +0x34/+0x38/+0x3C),
// then fills six sub-records at +0x40..+0x90.
GT_FUNCTION(0x08AD71F8u, initialize_voice_pool_2, Word, (Game &game, Ptr<Object_08AD71F8> self, u32 count, u32 kind)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C3E19C_2, local_8, 8u);
    self->kind = kind;
    self->f0 = 0x3F800000u;
    self->count = count;
    create_element_pool_2(game, address_of(self->element_pool), 0x38u, count);
    self->f34 = 0u;
    self->f38 = 0u;
    self->f3C = 0u;
    if (0x1FFFFFFFu < count) throw_bad_alloc(game);
    const u32 bytes = count << 3;
    const u32 block = static_cast<u32>(operator_new(game, bytes));
    self->f3C = block + bytes;
    self->f34 = block;
    self->f38 = block;
    local_8.high = 0u;
    local_8.low = 0u;
    func_08C3E1CC(game, block, count, &local_8);
    self->f38 = bytes + self->f34;  // read again: the constructor may write the header
    construct_bitset_for_pool(game, address_of(self->bitset_1), count);
    construct_bitset_for_pool(game, address_of(self->bitset_2), count);
    construct_bitset_for_pool(game, address_of(self->bitset_3), count);
    construct_bitset_for_pool(game, address_of(self->bitset_4), count);
    construct_bitset_for_pool(game, address_of(self->bitset_5), count);
    return construct_bitset_for_pool(game, address_of(self->bitset_6), count);
}

// Pushes a request of seven words (and a zero eighth) into the ring of 32-byte entries of the global at 0x08D41AD0, under two semaphores,
// then advances the write index, counts it and signals.
GT_FUNCTION(0x08AEED10u, push_queue_request, Void, (Game &game, u32 first, u32 second, Ptr<u8> third, u32 fourth, u32 fifth, Ptr<Object_0880D054_2> sixth, u32 seventh)) {
    constexpr Ptr<Object_08AEED10_queue> queue = pointer_cast<Object_08AEED10_queue>(&g_08D41AD0);
    GT_FRAME(0x30u);
    platform::wait_semaphore(game, queue->wait_semaphore_1, 1, 0u);
    platform::wait_semaphore(game, queue->wait_semaphore_2, 1, 0u);
    const Ptr<Object_08AEED10_entry> entry = queue->entries + (queue->f508 << 5);
    entry->f0 = first;
    entry->f4 = second;
    entry->f8 = third;
    entry->fC = fourth;
    entry->f10 = fifth;
    entry->f14 = sixth;
    entry->f18 = seventh;
    entry->f1C = 0u;
    const s32 next_index = static_cast<s32>(queue->f508 + 1u);
    const s32 length = queue->length;
    if (length == 0) {
        game.rt.unsupported(0x08AEEDC0u, 0x000001CDu, "break 0, 7: divide by zero");
        return;
    }
    const u32 counter = queue->f510 + 1u;
    const u32 semaphore = queue->wait_semaphore_2;
    queue->f510 = counter;
    queue->f508 = static_cast<u32>(remainder(next_index, length));
    platform::signal_semaphore(game, semaphore, 1);
    platform::signal_semaphore(game, queue->signal_semaphore, 1);
}

} // namespace gt::game
