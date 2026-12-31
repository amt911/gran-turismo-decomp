// Structured rewrites of functions from 08B9ED30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC05F8; fields +4..+0x1C
// are copied and the new block is returned in v0.
GT_FUNCTION(0x08B9ED30u, Class_08CC05F8_clone_object, Word, (Game &game, Ptr<Object_08B9C388> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9C388> copy = static_cast<u32>(operator_new(game, 0x20u));
    copy->method_table = pointer_cast<Object_08B9F2AC_table>(methods_08CC05F8);
    // All fields are read before the first is written: the new block may overlap the source.
    const u32 last_field = source->f1C;
    u32 fields[6];
    for (u32 i = 0u; i < 6u; ++i) fields[i] = source->f4[i];
    copy->f1C = last_field;
    for (u32 i = 0u; i < 6u; ++i) copy->f4[i] = fields[i];
    return copy;
}

// Erases the shared pointers [a1, a2) from the vector a0: the tail is assigned down keeping the reference counts,
// 0x08BA8FB0 destroys the leftover ones and the end pointer moves back. Returns a1.
GT_FUNCTION(0x08BA9710u, erase_shared_pointer_range, Void, (Game &game, Ptr<Object_08BA9710> vector, Ptr<Object_08BA8FB0> first, Ptr<Object_08BA9710_2> last)) {
    GT_FRAME(0x50u);
    const Saved saved(game.rt, game.ctx, frame, {{30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {17u, 0x24u}, {31u, 0x44u},
                                       {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}});
    Ptr<Object_08BA8FB0> destination = first;
    const s32 count = signed_of(vector->end - last) >> 3;
    put(game, frame.at(0x10u), last);
    if (count > 0) {
        Ptr<Object_08BA9710_2> source = last;
        for (s32 index = 0; index != count; ++index, ++source, ++destination) {
            destination->f0 = source->f0;
            const u32 previous = destination->previous;
            const u32 block = source->block;
            if (block == previous) continue;
            retain_block(game, block);
            release_block(game, destination->previous);
            destination->previous = block;
        }
    }
    release_erased_shared_pointers(game, destination, vector->end, frame.at(0u));
    const u32 removed = (word(game, frame.at(0x10u)) - first) & ~7u;
    vector->end = vector->end - removed;
}

// Allocates a 0x14-byte object (0x08B62344), sets its vtable to 0x08CC3D88, copies the words at +0x10, +4, +8 and +0xC
// of source into it and returns it.
GT_FUNCTION(0x08BB9A54u, Class_08CC3D88_clone, Word, (Game &game, Ptr<Object_08BB9A54> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BB9A54> object = static_cast<u32>(operator_new(game, 0x14u));
    object->method_table = pointer_cast<Object_08BB9B04_table>(methods_08CC3D88);
    const u32 field_10 = source->f10;
    const u32 field_4 = source->f4;
    const u32 field_8 = source->f8;
    const u32 field_c = source->fC;
    object->f10 = field_10;
    object->f4 = field_4;
    object->f8 = field_8;
    object->fC = field_c;
    return object;
}

// Allocates a 0x18-byte holder (vtable 0x08CC4970) copying the five words at source (a2), swaps it into *slot (a1),
// and destroys the old holder through vtable slot 4 (tail call); returns the new holder when there was none.
GT_FUNCTION(0x08BC3D94u, Class_08CC4940_replace_held_five_words, Word, (Game &game, u32, Ptr<Object_08BC3D94_1> slot, Ptr<Object_08BC3D94_2> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBDDBC> object = static_cast<u32>(operator_new(game, 0x18u));
    object->method_table = pointer_cast<Object_08BC3D94_vtable>(methods_08CC4970);
    const u32 first_word = source->f0;
    const u32 second_word = source->f4;
    const u32 fifth_word = source->f10;
    const u32 third_word = source->f8;
    const u32 fourth_word = source->fC;
    object->f8 = second_word;
    object->f4 = first_word;
    object->fC = third_word;
    object->f10 = fourth_word;
    object->f14 = fifth_word;
    const Ptr<Object_08BBDDBC> old = slot->old;
    slot->old = object;
    if (old == 0u) {
        return object;
    }
    const Ptr<Object_08BC3D94_vtable> vtable = old->method_table;
    const u32 destroy = vtable->f4;
    frame.close();
    low_word_before(game, vtable);
    return call_address(game, destroy, {old, third_word, fourth_word, fifth_word}).v0;
}

// Looks up the entry named by the string at *key (a2) in the list at owner+0x98 (owner = *pair, a1; a0 = out; a3 = value;
// t0 = extra) under the lock owner+0x6C. Missing or value 0: *out = {0, 0}. Otherwise 0x08B2CB18 makes a handle, a
// 0x18-byte counted block (vtable 0x08CC52B8: handle, owner, pair block) wraps it, the entry's handle and block are
// replaced and *out = {handle, block}. 0x08BBCFA0(pair) closes every path; returns out.
GT_FUNCTION(0x08BC728Cu, replace_named_entry_block, Void, (Game &game, Ptr<Object_08BC728C> out, Ptr<Object_08BC728C_1> pair, Ptr<Object_08BC728C_2> key, u32 value, u32 extra)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x10u), pair);
    if (pair->owner == 0u) {
        out->f0 = 0u;
        out->f4 = 0u;
        return;
    }
    RecursiveLock_acquire(game, address_of(pair->owner->lock));
    const Ptr<Object_08BC1FE8_owner> owner = pair->owner;
    const Ptr<Object_08BBEA18> head = owner + 0x98u;
    Ptr<Object_08BBEA18> node = head;
    const Ptr<Object_08BBEA18> first = head->next;
    if (first != head) {
        const Ptr<Object_08838DA8_1> name = key->name;
        node = first;
        for (;;) {
            const u32 node_length = word(game, node->name - 0xCu);
            put(game, frame.at(0u), node_length);
            const u32 key_length = word(game, name - 0xCu);
            put(game, frame.at(4u), key_length);
            const u32 shorter_slot = key_length < node_length ? 4u : 0u;
            const Ptr<Object_08838DA8_1> node_name = node->name;
            const u32 compared = gt_libc_memcmp(game, node_name, name, word(game, frame.at(shorter_slot)));
            if (compared == 0u && node_length == key_length) break;
            node = node->next;
            if (node == head) break;
        }
    }
    if (node == head) {
        out->f0 = 0u;
        out->f4 = 0u;
    } else if (value == 0u) {
        destroy_and_free_entry(game, owner + 0x98u, node);
        out->f0 = 0u;
        out->f4 = 0u;
    } else {
        const Ptr<Object_08ACD404_1> lock = address_of(owner->lock);
        RecursiveLock_acquire(game, lock);
        const u32 handle = allocate_aligned_block_3(game, address_of(owner->handle), value, extra);
        RecursiveLock_release(game, lock);
        const Ptr<Object_08BC1FE8_owner> target = pair->owner;
        const u32 counted = pair->f4;
        retain_block(game, counted);
        put(game, frame.at(8u), handle);
        retain_block(game, counted);
        retain_block(game, counted);
        const Ptr<Object_08BC1FE8> block = static_cast<u32>(operator_new(game, 0x18u));
        block->f4 = 1u;
        block->method_table = methods_08CC52B8;
        block->f8 = 1u;
        block->handle = handle;
        block->owner = target;
        block->f14 = counted;
        retain_block(game, counted);
        put(game, frame.at(0xCu), block);
        release_block(game, counted);
        const u32 made = word(game, frame.at(0xCu));
        if (made == 0u) {
            const Ptr<Object_08ACD404_1> target_lock = address_of(target->lock);
            const Ptr<Object_08B2C2E0> target_list = address_of(target->handle);
            RecursiveLock_acquire(game, target_lock);
            free_block_3(game, target_list, handle);
            const u32 answer = get_largest_free_block_size(game, target_list);
            if (answer == target->f68) move_pending_nodes_to_list(game, target_lock);
            RecursiveLock_release(game, target_lock);
            prune_unused_entries(game, target + 0x98u);
        }
        release_block(game, counted);
        ignore_variadic_arguments(game, frame.at(0xCu), handle, handle);
        release_block(game, counted);
        node->fC = word(game, frame.at(8u));
        const u32 made_block = word(game, frame.at(0xCu));
        const Ptr<Object_08BC728C_slot> slot = address_of(node->slot);
        if (made_block != 0u) count_up(game, made_block + 8u);
        const u32 old = slot->previous_value;
        if (old != 0u && count_down(game, old + 8u)) call_virtual(game, old, 0xCu, {old, 1u});
        slot->previous_value = made_block;
        const u32 result_handle = word(game, frame.at(8u));
        const u32 result_block = word(game, frame.at(0xCu));
        out->f0 = result_handle;
        out->f4 = result_block;
        if (result_block != 0u) {
            count_up(game, result_block + 4u);
            release_block(game, word(game, frame.at(0xCu)));
        }
    }
    release_held_lock(game, word(game, frame.at(0x10u)));
}

} // namespace gt::game
