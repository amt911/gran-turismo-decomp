// Structured rewrites of functions from 08BC3CE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC3CE8_r549 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the vector of 2-byte elements {begin, end, capacity end} at `vector` from the one at `source`; `copy`
// (0x08BDD8D8 or 0x08BDD910) moves the elements and returns the new end, `scratch` is the callee's 1-byte scratch.
static void copy_vector_r549(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 copy, u32 scratch) {
    const u32 source_end = word(rt, source + 4u);
    const u32 source_begin = word(rt, source);
    put(rt, vector + 4u, 0u);
    const s32 count = signed_of(source_end - source_begin) >> 1;
    put(rt, vector, 0u);
    put(rt, vector + 8u, 0u);
    u32 bytes = 0u;
    u32 buffer = 0u;
    if (count != 0) {
        bytes = static_cast<u32>(count) * 2u;
        buffer = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, vector + 4u, buffer);
    put(rt, vector, buffer);
    const u32 from = word(rt, source);
    const u32 to = word(rt, source + 4u);
    put(rt, vector + 8u, buffer + bytes);
    const u32 end = call(rt, ctx, copy, {from, to, buffer, scratch});
    put(rt, vector + 4u, end);
}

} // namespace

} // namespace st_08BC3CE8_r549
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BC3CE8_r549;

// Allocates a 0x14-byte holder (vtable 0x08CC4D00) copying the three words and byte at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
GT_FUNCTION(0x08BC3CE8u, Class_08CC4CD0_replace_held_words_and_byte, Word, (Game &game, u32, Ptr<Object_08BC3CE8_1> slot, Ptr<Object_08BC3CE8_2> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBE560> object = static_cast<u32>(operator_new(game, 0x14u));
    object->method_table = pointer_cast<Object_08BC3CE8_vtable>(methods_08CC4D00);
    const u32 first = source->f0;
    const u32 second = source->f4;
    const u32 third = source->f8;
    object->f4 = first;
    object->f8 = second;
    object->fC = third;
    object->f10 = source->fC;
    const Ptr<Object_08BBE560> old = slot->old;
    slot->old = object;
    if (old == 0u) {
        return object;
    }
    const Ptr<Object_08BC3CE8_vtable> vtable = old->method_table;
    const u32 destroy = vtable->destroy;
    frame.close();
    low_word_before(game, vtable);
    return call_address(game, destroy, {old, third}).v0;
}

// Allocates a 0x14-byte holder (vtable 0x08CC4458) copying the four words at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
GT_FUNCTION(0x08BC3F18u, Class_08CC4428_replace_held_four_words, Word, (Game &game, u32, Ptr<Object_08BC3F18_1> slot, Ptr<Object_08BC3F18_2> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBE628> object = static_cast<u32>(operator_new(game, 0x14u));
    object->method_table = pointer_cast<Object_08BC3F18_vtable>(methods_08CC4458);
    const u32 first = source->f0;
    const u32 second = source->f4;
    const u32 third = source->f8;
    const u32 fourth = source->fC;
    object->f4 = first;
    object->f8 = second;
    object->fC = third;
    object->f10 = fourth;
    const Ptr<Object_08BBE628> old = slot->old;
    slot->old = object;
    if (old == 0u) {
        return object;
    }
    const Ptr<Object_08BC3F18_vtable> vtable = old->method_table;
    const u32 destroy = vtable->destroy;
    frame.close();
    low_word_before(game, vtable);
    return call_address(game, destroy, {old, third, fourth}).v0;
}

// Looks up the node for `key` in the manager held by `pair`, creates a 0x10-byte handle and a counted block (0x08CC55E0)
// copying the pair's block, attaches them to the node and returns {handle, block} in *out; {0, 0} when no manager or the
// node is the manager's sentinel, releasing the lock 0x08BBCFA0(pair) on every exit past the null manager.
GT_FUNCTION(0x08BD837Cu, replace_keyed_entry_object, Void, (Game &game, Ptr<Object_08BD837C> out, Ptr<Object_08BBCFA0> pair, u32 key, u32, u32 pool_argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (pair->f0 == 0u) {
        out->f0 = 0u;
        out->f4 = 0u;
        return;
    }
    RecursiveLock_acquire(game, address_of(pair->f0->lock));
    const Ptr<Object_08BBEA18> node = find_node_by_string_key(game, pair->f0, key);
    const Ptr<Object_08BBD3B4> manager = pair->f0;
    const Ptr<Object_08ACD404_1> lock = address_of(manager->lock);
    if (node == manager + 0x98u) {
        out->f0 = 0u;
        out->f4 = 0u;
        release_held_lock(game, pair);
        return;
    }
    RecursiveLock_acquire(game, lock);
    const Ptr<Object_08909D98> handle = allocate_aligned_block_3(game, address_of(manager->allocator), 0x10u, pool_argument);
    RecursiveLock_release(game, lock);
    if (handle == 0u) {
        out->f0 = 0u;
        out->f4 = 0u;
        func_08BBFF7C(game, manager, node);
        release_held_lock(game, pair);
        return;
    }
    handle->f0 = 0.0f;
    handle->f4 = 0u;
    handle->f8[0u] = 0u;
    handle->fC = 0.0f;
    const Ptr<Object_08BC789C_shared> block = pair->shared_block;
    const Ptr<Object_08BBD3B4> owner = pair->f0;  // the manager, read again after the allocation
    if (block != 0u) count_up(game, block + 4u);
    local_0 = handle;
    if (block != 0u) {
        count_up(game, block + 4u);
        count_up(game, block + 4u);
    }
    const Ptr<Object_08BD6718> created = static_cast<u32>(operator_new(game, 0x18u));
    created->f4 = 1u;
    created->method_table = methods_08CC55E0;
    created->f8 = 1u;
    created->held_object = handle;
    created->owner = owner;
    created->block = block;
    if (block != 0u) count_up(game, block + 4u);
    put(game, frame.at(4u), created);
    release_block(game, block);
    if (word(game, frame.at(4u)) == 0u) {
        release_resources_2(game, handle);
        free_block_under_lock(game, owner, handle);
        prune_unused_entries(game, owner + 0x98u);
    }
    release_block(game, block);
    ignore_variadic_arguments(game, frame.at(4u), handle, handle);
    release_block(game, block);
    node->fC = local_0;
    const u32 fresh = word(game, frame.at(4u));
    const Ptr<Object_08BC728C_slot> slot = address_of(node->slot);
    if (fresh != 0u) count_up(game, fresh + 8u);
    const u32 previous = slot->previous_value;
    if (previous != 0u && count_down(game, previous + 8u)) {
        call_virtual(game, previous, 0xCu, {previous, 1u});
    }
    slot->previous_value = fresh;
    const u32 result_block = word(game, frame.at(4u));
    out->f0 = local_0;
    out->f4 = result_block;
    if (result_block != 0u) {
        count_up(game, result_block + 4u);
        release_block(game, word(game, frame.at(4u)));
    }
    release_held_lock(game, pair);
}

// Constructs `count` (a1) records of 0x1C bytes at `records` (a0) as copies of the record at `source` (a2): the word at +0,
// then the two vectors of 2-byte elements at +4 (copied with 0x08BDD8D8) and +0x10 (0x08BDD910). A null record is skipped.
GT_FUNCTION(0x08BDE2F0u, construct_records_in_new_block, Void, (Game &game, Ptr<Object_08BDE18C_2> records, u32 count, Ptr<u32> source)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x10u), count);
    if (count == 0u) return;
    Ptr<Object_08BDE18C_2> record = records;
    u32 index = 0u;
    do {
        ++index;
        if (record != 0u) {
            record->f0 = *source;
            copy_vector_r549(game.rt, game.ctx, record + 4u, source + 4u, 0x08BDD8D8u, frame.at(1u));
            copy_vector_r549(game.rt, game.ctx, record + 0x10u, source + 0x10u, 0x08BDD910u, frame.at(0u));
        }
        ++record;
    } while (word(game, frame.at(0x10u)) != index);  // the count lives on the stack
}

// Builds the default element on the frame (vtable 0x08CCFF88, eight 1.0 floats, -1 at +0x30 and +0x50) and inserts it at index into
// the vector at self+0xA8 (0x60-byte records): 0x08BE6244 below the record count (bytes / 0x60), else 0x08BE7DCC past the end.
// Then 0x089D6684 destroys the temporary, and its result is returned.
GT_FUNCTION(0x08BE81A0u, mColorInterpolator_resize_elements, Word, (Game &game, Ptr<mColorInterpolator> self, u32 index)) {
    const Ptr<Object_08BE6244> container = address_of(self->elements);
    const u32 vtable = pointer_cast<Object_08BC3F18_vtable>(methods_08CCFF88);
    GT_FRAME(0x70u);
    const u32 temporary = frame.at(0u);
    Class_08CCF440_construct_2(game, temporary);
    const Ptr<Object_08C10EE8_2> begin = pointer_cast<Object_08C10EE8_2>(container->begin);
    const Ptr<Object_08C10EE8_2> end = pointer_cast<Object_08C10EE8_2>(container->end);
    const u32 limit = static_cast<u32>(signed_of(end - begin) >> 5) * 0xAAAAAAABu;  // exact division by 3 (inverse), not / 3
    put(game, temporary, vtable);
    for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put_float(game, frame.at(offset), 1.0f);
    for (u32 offset = 0x40u; offset <= 0x4Cu; offset += 4u) put_float(game, frame.at(offset), 1.0f);
    put(game, frame.at(0x30u), 0xFFFFFFFFu);
    put(game, frame.at(0x50u), 0xFFFFFFFFu);
    if (index < limit) {
        erase_entry_range(game, container, begin + index * 0x60u, end);
    } else {
        insert_60byte_element_copies(game, container, pointer_cast<Object_08BE7730>(end), index - limit, temporary);
    }
    put(game, temporary, vtable);
    return func_089D6684(game, temporary);
}

// Calls 0x08969B98 with the second argument (a1) as its first argument and self (a0), self+4 and two zeros after it, then returns self.
GT_FUNCTION(0x08BE9218u, mWidget_get_screen_position, Word, (Game &game, Ptr<Object_08BE9218> self, u32 value)) {
    GT_FRAME(0x10u);
    get_screen_box(game, value, address_of(self->f0), address_of(self->y), 0u, 0u);
    return self;
}

} // namespace gt::game
