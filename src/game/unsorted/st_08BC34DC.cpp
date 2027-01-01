// Structured rewrites of functions from 08BC34DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates 8 bytes (0x08B62344), stores the vtable 0x08CC4FE0 at +0 and a copy of the byte at self+4 at +4;
// returns the new object.
GT_FUNCTION(0x08BC34DCu, Class_08CC4FE0_clone, Word, (Game &game, Ptr<Object_08BBDCF4> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBDCF4> object = static_cast<u32>(operator_new(game, 8u));
    object->method_table = pointer_cast<Object_08BC38C0_table>(methods_08CC4FE0);
    object->f4 = self->f4;
    return object;
}

// Allocates an 8-byte block (0x08B62344), zeroes the block and the object's words and byte +8, calls
// 0x08BC4F64(self, block, 0), sets the byte at +8 to 1 and returns self.
GT_FUNCTION(0x08BC4FB8u, Class_08CC4EA8_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC4FB8_block> block = static_cast<u32>(operator_new(game, 8u));
    block->f0 = 0u;
    block->f4 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    func_08BC4F64(game, self, block, 0u);
    self->f8 = 1u;
    return self;
}

// Looks up the entry named by the string at *name (a2) in the list at owner+0x98 (owner = *pair, a1; a0 = out; t0 = alignment)
// under the lock owner+0x6C. When found, 0x08B2CB18(owner+8, 0x124, alignment) allocates a 0x124-byte object, its fields are
// zeroed, a 0x18-byte counted block (vtable 0x08CC5258) wraps it, 0x08B8E380 links it, the entry's handle and block are replaced
// and *out = {object, block}. Missing or failed allocation: *out = {0, 0}. 0x08BBCFA0(pair) closes every path; returns out.
GT_FUNCTION(0x08BC7948u, replace_named_entry_object, Void, (Game &game, Ptr<Object_08BC7948> out, Ptr<Object_08BBCFA0> pair, Ptr<Object_08BC7948_2> name_pointer, u32, u32 alignment)) {
    GT_FRAME(0x50u);
    if (pair->f0 == 0u) {
        out->f0 = 0u;
        out->f4 = 0u;
        return;
    }
    RecursiveLock_acquire(game, address_of(pair->f0->lock));
    const Ptr<Object_08BBD3B4> owner = pair->f0;
    const Ptr<Object_08BBEA18> head = owner + 0x98u;
    Ptr<Object_08BBEA18> node = head;
    const Ptr<Object_08BBEA18> first = head->next;
    if (first != head) {
        const Ptr<Object_08838DA8_1> name = name_pointer->name;
        node = first;
        for (;;) {
            const u32 node_length = word(game, node->name - 0xCu);
            const u32 name_length = word(game, name - 0xCu);
            put(game, frame.at(4u), node_length);
            put(game, frame.at(8u), name_length);
            const Ptr<Object_08BC7948_shorter> shorter = name_length < node_length ? frame.at(8u) : frame.at(4u);
            const u32 compared = gt_libc_memcmp(game, node->name, name, shorter->length);
            if (compared == 0u && node_length == name_length) break;
            node = node->next;
            if (node == head) break;
        }
    }
    if (node == head) {
        out->f0 = 0u;
        out->f4 = 0u;
        release_held_lock(game, pair);
        return;
    }
    const Ptr<Object_08ACD404_1> lock = address_of(owner->lock);
    RecursiveLock_acquire(game, lock);
    const Ptr<Object_089059D4> object = allocate_aligned_block_3(game, address_of(owner->allocator), 0x124u, alignment);
    RecursiveLock_release(game, lock);
    if (object == 0u) {
        out->f0 = 0u;
        out->f4 = 0u;
        func_08BBFF7C(game, owner, node);
        release_held_lock(game, pair);
        return;
    }
    object->members = 0u;
    for (u32 offset : {0x58u, 0x68u, 0x78u, 0x88u, 0x98u, 0xA8u, 0xB8u}) put(game, object + offset, 0u);
    for (u32 index = 0u; index < 5u; ++index) object->fC8[index].f0 = 0u;
    object->fC8[4u].f8 = 0u;
    object->fC8[4u].fC = 0u;
    object->handle_start = 0u;
    object->handle_end = 0u;
    object->f120 = 0u;
    const Ptr<Object_08BC789C_shared> counted = pair->shared_block;
    const Ptr<Object_08BBD3B4> target = pair->f0;
    retain_block(game, counted);
    put(game, frame.at(0xCu), object);
    retain_block(game, counted);
    retain_block(game, counted);
    const Ptr<Object_08BC207C> block = static_cast<u32>(operator_new(game, 0x18u));
    block->f4 = 1u;
    block->method_table = methods_08CC5258;
    block->f8 = 1u;
    block->fC = object;
    block->target_record = target;
    block->shared_block = counted;
    retain_block(game, counted);
    put(game, frame.at(0x10u), block);
    release_block(game, counted);
    const u32 made = word(game, frame.at(0x10u));
    if (made == 0u) {
        if (object->fC8[4u].f8 != 0u) release_members_and_buffers(game, object, 0u);
        release_handle_range(game, object->handle_start, object->handle_end, frame.at(0u));
        const u32 table = object->handle_start;
        if (table != 0u) gt_libc_free(game, table);
        release_block(game, object->fC8[4u].fC);
        const Ptr<Object_08ACD404_1> target_lock = address_of(target->lock);
        const Ptr<Object_08B2C2E0> target_list = address_of(target->allocator);
        RecursiveLock_acquire(game, target_lock);
        free_block_3(game, target_list, object);
        const u32 answer = get_largest_free_block_size(game, target_list);
        if (answer == target->capacity) move_pending_nodes_to_list(game, target_lock);
        RecursiveLock_release(game, target_lock);
        prune_unused_entries(game, target + 0x98u);
    }
    release_block(game, counted);
    ignore_variadic_arguments(game, frame.at(0x10u), object, object);
    release_block(game, counted);
    node->fC = word(game, frame.at(0xCu));
    const u32 made_block = word(game, frame.at(0x10u));
    const Ptr<Object_08BC728C_slot> slot = address_of(node->slot);
    if (made_block != 0u) count_up(game, made_block + 8u);
    const u32 old = slot->previous_value;
    if (old != 0u && count_down(game, old + 8u)) call_virtual(game, old, 0xCu, {old});
    slot->previous_value = made_block;
    out->f0 = word(game, frame.at(0xCu));
    const u32 result_block = word(game, frame.at(0x10u));
    out->f4 = result_block;
    if (result_block != 0u) {
        count_up(game, result_block + 4u);
        release_block(game, word(game, frame.at(0x10u)));
    }
    release_held_lock(game, pair);
}

} // namespace gt::game
