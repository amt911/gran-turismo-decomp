// Functions from 08BC0000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BC04A8u, Class_08CC51D0_destroy_and_free, Void, (Game &game, Ptr<Object_08BBD154> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088FC630_counted> shared = self->shared_ref;
        self->method_table = methods_08CC51D0;
        if (shared != 0u) {
                              const u32 uses = shared->use_count;
                              shared->use_count = uses - 1u;
                              if (uses == 1u) {
                                  call_pointer(game, shared->method_table->f8, {shared});
                                  const u32 weak = shared->f8;
                                  shared->f8 = weak - 1u;
                                  if (weak == 1u) call_pointer(game, shared->method_table->fC, {shared});
                              }
                          }
        self->method_table = methods_08CC2548;
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC05FCu, Class_08CC4388_destroy_and_free, Void, (Game &game, Ptr<Object_08BBD210> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088FC6FC_block> shared = self->shared_control;
        self->method_table = methods_08CC4388;
        if (shared != 0u) {
                              const u32 uses = shared->reference_count.f0;
                              shared->reference_count.f0 = uses - 1u;
                              if (uses == 1u) {
                                  call_pointer(game, shared->f0->f8, {shared});
                                  const u32 weak = shared->weak_count.f0;
                                  shared->weak_count.f0 = weak - 1u;
                                  if (weak == 1u) call_pointer(game, shared->f0->destroy, {shared});
                              }
                          }
        self->method_table = methods_08CC2548;
    }
    operator_delete(game, self);
}

// func_XXXXXXXX (shared acquire): see shared_acquire.
GT_FUNCTION(0x08BC0DA8u, copy_shared_reference_2, Void, (Game &game, Ptr<Object_08BC0DA8> dest, Ptr<Object_08AC032C> source)) {
    const Ptr<Object_08BC0DA8_block> block = source->control;
    dest->block = block;
    if (block != 0u) {
        const u32 count = block->reference_count;
        if (count != 0u) block->reference_count = count + 1u;
    }
    const u32 value = source->weak_object;
    dest->f0 = value;
}

// 0x08BC1AFC (a0 = registry (word +0 = implementation, 0: v0 = 0), a1 = pointer to a name string, a2 = pointer to a member-function pair
// (function word, adjustment), a3 = object): under the lock (0x08B34888(impl + 0x6C) .. 0x08BBCFA0(registry)) the list at impl + 0x98
// is searched for an entry named like the string (equal lengths, 0x08B36170 on the common part). Found with a flag byte at +0x14:
// the handler (a 0x14-byte node with the vtable 0x08CC52D0, object, function, adjustment, made by 0x08B62344) is appended to the
// entry's list at +0x18 (head, tail, count); found without the flag: the member function is called at once on object + (adjustment >> 1)
// (a virtual one, adjustment bit 0, through the vtable). v0 = 1 when found, else 0.
GT_FUNCTION(0x08BC1AFCu, call_or_queue_handler, Void, (Game &game, Ptr<Object_08BBCFA0> registry, Ptr<Object_08BC1AFC_1> name, Ptr<Object_08BC1AFC_2> member, Ptr<Object_08AC032C> object)) {
    Ptr<Object_08BBD5F8> inner = 0u;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_10, 0x10u);
    local_10 = member->f0; // the function word lives on the stack and is reloaded after the calls
    const u32 adjustment = member->adjustment;
    const Ptr<Object_08BBD3B4> implementation = registry->f0;
    if (implementation == 0u) {
        return;
    }
    RecursiveLock_acquire(game, address_of(implementation->lock));
    const Ptr<Object_08BBD3B4> impl = registry->f0;
    const Ptr<Object_08BBEA18> sentinel = impl + 0x98u;
    Ptr<Object_08BBEA18> entry = sentinel;
    if (impl->lock.node.f0 != sentinel) {
        const Ptr<Object_08838DA8_1> key = name->key;
        Ptr<Object_08BBEA18> node = impl->lock.node.f0;
        for (;;) {
            entry = node;
            const Ptr<Object_08838DA8_1> entry_name = node->name;
            const u32 entry_length = word(game, entry_name - 0xCu);
            const u32 key_length = word(game, key - 0xCu);
            const u32 common = key_length < entry_length ? key_length : entry_length;
            local_0 = entry_length;
            local_4 = key_length;
            inner = key_length < entry_length ? 1u : 0u; // v1 passes through the compare
            const u32 order = gt_libc_memcmp(game, entry_name, key, common);
            if (order == 0u && entry_length == key_length) break;
            node = entry->next;
            entry = node;
            if (node == sentinel) break;
        }
    }
    if (entry != sentinel) {
        if (entry->enabled != 0u) {
            const Ptr<Object_08BBD5F8> handler = static_cast<u32>(operator_new(game, 0x14u));
            handler->method_table = pointer_cast<Object_08BBD5F8_0>(methods_08CC52D0);
            handler->f8 = object;
            handler->adjustment = adjustment;
            const u32 function = local_10;
            handler->next = 0u;
            handler->function_offset = function;
            const Ptr<Object_08BBD1B8> list = address_of(entry->list);
            const Ptr<Object_08BBD5F8> tail = list->tail;
            list->tail = handler;
            if (tail != 0u) tail->next = handler;
            else entry->list.head = handler;
            handler->next = 0u;
            list->count += 1u;
            inner = handler;
        } else {
            const Ptr<Object_08BC1AFC_target_object> target_object = object + (static_cast<u32>(static_cast<s32>(adjustment) >> 1));
            u32 target;
            if ((adjustment & 1u) == 0u) {
                inner = static_cast<u32>(static_cast<s32>(adjustment) >> 1);
                target = local_10;
            } else {
                const Ptr<Object_08BC1AFC_table> table = target_object->table;
                inner = local_10;
                target = table->f0;
            }
            call_address(game, target, {target_object});
        }
    }
    release_held_lock(game, registry);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08BC1FE8 (a0 = the object): s0 = object->+0x10, lock = s0 + 0x6C, table = s0 + 8. Lock (0x08B34888), refill
// the table with object->+0xC (0x08B2CE7C), and when 0x08B2D1A8(table) equals s0->+0x68 run 0x08B34CA0(lock);
// unlock (0x08B34B24). Then a tail jump to 0x08BBEA18(object->+0x10 + 0x98, s0).
// Branches: the equality (0x08B34CA0 is not run when they differ).
GT_FUNCTION(0x08BC1FE8u, Class_08CC52B8_free_block_and_prune_entries, Void, (Game &game, Ptr<Object_08BC1FE8> self)) {
    u32 owner;
    {
        GT_FRAME(0x20u);
        owner = self->owner;
        const u32 source = self->handle;  // s2: loaded before the lock call
        const Ptr<Object_08ACD404_1> lock = address_of(Ptr<Object_08BC1FE8_owner>(owner)->lock);
        RecursiveLock_acquire(game, lock);
        free_block_3(game, address_of(Ptr<Object_08BC1FE8_owner>(owner)->handle), source);
        const u32 table_answer = get_largest_free_block_size(game, address_of(Ptr<Object_08BC1FE8_owner>(owner)->handle));
        if (table_answer == Ptr<Object_08BC1FE8_owner>(owner)->f68) {  // the asm loads owner->+0x68 after the call returns
            move_pending_nodes_to_list(game, lock);
        }
        RecursiveLock_release(game, lock);
    }
    prune_unused_entries(game, self->owner + 0x98u);
}

GT_FUNCTION(0x08BC21B4u, Class_08CC43B8_construct_from_typed_data, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = get_data_if_type_matches(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) wrap_static_object_record_handle(game, out, found, 0u);
    return out;
}

// Releases what it holds, sets the method tables of its bases.
GT_FUNCTION(0x08BC2224u, Class_08CC4200_destroy, Word, (Game &game, Ptr<Object_088F200C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC2214_shared> shared = self->shared;
    self->method_table = methods_08CC4200;
    self->second_method_table = methods_08CC4250;
    self->third_method_table = methods_08CC4264;
    if (shared != 0u) {
        const u32 uses = shared->use_count;
        shared->use_count = uses - 1u;
        if (uses == 1u) {
            const Ptr<Object_08BC2214_again> table = shared->method_table;
            call_pointer(game, table->f8, {shared});
            const u32 weaks = shared->weak_count;
            shared->weak_count = weaks - 1u;
            if (weaks == 1u) {
                const Ptr<Object_08BC2214_again> again = shared->method_table;
                call_pointer(game, again->fC, {shared});
            }
        }
    }
    self->method_table = methods_08CBF518;
    self->third_method_table = methods_08CBF560;
    self->second_method_table = methods_08CBF548;
    return methods_08CBF548;
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BC2214u, Class_08CC4264_destroy, Word, (Game &game, u32 part)) {
    return Class_08CC4200_destroy(game, part - 0xCu);
}

GT_FUNCTION(0x08BC221Cu, Class_08CC4250_destroy, Word, (Game &game, u32 part)) {
    return Class_08CC4200_destroy(game, part - 0x8u);
}

// Releases what it holds, sets the method tables of its bases and frees the object.
GT_FUNCTION(0x08BC230Cu, Class_08CC4200_destroy_and_delete, Void, (Game &game, Ptr<Object_088F200C> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BC2214_shared> shared = self->shared;
        self->method_table = methods_08CC4200;
        self->second_method_table = methods_08CC4250;
        self->third_method_table = methods_08CC4264;
        if (shared != 0u) {
            const u32 uses = shared->use_count;
            shared->use_count = uses - 1u;
            if (uses == 1u) {
                const Ptr<Object_08BC2214_again> table = shared->method_table;
                call_pointer(game, table->f8, {shared});
                const u32 weaks = shared->weak_count;
                shared->weak_count = weaks - 1u;
                if (weaks == 1u) {
                    const Ptr<Object_08BC2214_again> again = shared->method_table;
                    call_pointer(game, again->fC, {shared});
                }
            }
        }
        self->third_method_table = methods_08CBF560;
        self->second_method_table = methods_08CBF548;
        self->method_table = methods_08CBF518;
    }
    operator_delete(game, self);
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BC22FCu, Class_08CC4264_destroy_2, Void, (Game &game, u32 part)) {
    Class_08CC4200_destroy_and_delete(game, part - 0xCu);
}

GT_FUNCTION(0x08BC2304u, Class_08CC4250_destroy_and_delete, Void, (Game &game, u32 part)) {
    Class_08CC4200_destroy_and_delete(game, part - 0x8u);
}

GT_FUNCTION(0x08BC250Cu, func_08BC250C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC251Cu, func_08BC251C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC252Cu, func_08BC252C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC253Cu, func_08BC253C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC254Cu, func_08BC254C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC255Cu, func_08BC255C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC256Cu, func_08BC256C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC257Cu, func_08BC257C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC258Cu, func_08BC258C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC259Cu, func_08BC259C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC25ACu, func_08BC25AC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC25BCu, func_08BC25BC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC25CCu, func_08BC25CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC25DCu, func_08BC25DC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC25ECu, func_08BC25EC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC25FCu, func_08BC25FC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC260Cu, func_08BC260C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC261Cu, func_08BC261C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC262Cu, func_08BC262C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC263Cu, func_08BC263C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

// Class_08CC44E8_construct(object = a0, value, a2): object[0] = 0x08CC44E8 (a vtable), object[8] = value, object[0xC] = a2, object[4] = 0; then the tail jump append_node_to_external_list(init_static_object_record(), object, a2). v0 is init_static_object_record's answer (the vtable address when it sets none).
GT_FUNCTION(0x08BC264Cu, Class_08CC44E8_construct, Void, (Game &game, Ptr<Object_08BBD138> object, u32 value, u32 a2)) {
    GT_FRAME(0x10u);
    object->f8 = value;
    object->method_table = methods_08CC44E8;
    object->fC = a2;
    object->f4 = 0u;  // the delay slot of the jal
    const Ptr<Object_08B18DC4> answer = static_cast<u32>(init_static_object_record(game));
    append_node_to_external_list(game, answer, pointer_cast<Object_08B18DC4_1>(object));
}

GT_FUNCTION(0x08BC2690u, func_08BC2690, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC26A0u, func_08BC26A0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC2F74u, func_08BC2F74, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC2F84u, func_08BC2F84, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC2F94u, func_08BC2F94, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC2FA4u, func_08BC2FA4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC2FB4u, func_08BC2FB4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC2FC4u, func_08BC2FC4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC2FD4u, func_08BC2FD4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC2FE4u, func_08BC2FE4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC2FF4u, func_08BC2FF4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC3004u, func_08BC3004, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3014u, func_08BC3014, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC3024u, func_08BC3024, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3034u, func_08BC3034, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC3044u, func_08BC3044, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3054u, func_08BC3054, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BC3064u, func_08BC3064, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

// Class_08CC4F50_clone with other constants:
GT_FUNCTION(0x08BC3074u, Class_08CC4F08_clone, Word, (Game &game, Ptr<Object_08BBDC2C> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBDC2C> block = static_cast<u32>(operator_new(game, 8u));
    block->method_table = methods_08CC4F08;
    copy_construct_string(game, address_of(block->string), address_of(source->string));
    return block;
}

// Makes an 8-byte block (0x08B62344), sets its first word to 0x08CC4F50 and initialises its part at +4 with 0x08C7464C,
// with a1 = the caller's a0 + 4. Returns the block.
GT_FUNCTION(0x08BC30C4u, Class_08CC4F50_clone, Word, (Game &game, Ptr<Object_08BBE3D0> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBE3D0> block = static_cast<u32>(operator_new(game, 8u));
    block->method_table = pointer_cast<Object_08BC3AC0_vtable>(methods_08CC4F50);
    share_counted_buffer_3(game, block + 4u, source + 4u);
    return block;
}

GT_FUNCTION(0x08BC33B0u, Class_08CC4F98_clone, Word, (Game &game, Ptr<Object_08BBDB64> value)) {
    Ptr<Object_08BBDB64> result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08BBDB64> self = value;
        const Ptr<Object_08BBDB64> object = static_cast<u32>(operator_new(game, 8u)); result = object;
        object->method_table = pointer_cast<Object_08BC3954_table>(methods_08CC4F98);
        if (true) object->f4 = self->f4;
        else put(game, object + 4u, word(game, self + 4u));
    }
    return result;
}

GT_FUNCTION(0x08BC33ECu, Class_08CC5100_clone, Word, (Game &game, Ptr<Object_08BBDE84> value)) {
    Ptr<Object_08BBDE84> result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08BBDE84> self = value;
        const Ptr<Object_08BBDE84> object = static_cast<u32>(operator_new(game, 8u)); result = object;
        object->method_table = pointer_cast<Object_08BC3670_table>(methods_08CC5100);
        if (false) put8(game, object + 4u, u8_at(game, self + 4u));
        else object->f4 = self->f4;
    }
    return result;
}

GT_FUNCTION(0x08BC3518u, func_08BC3518, Word, (Game &game, Ptr<Object_08BBD9D4> self)) {
    self->method_table = methods_08CBFF70;
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC3528u, func_08BC3528, Void, (Game &game, Ptr<Object_08BBD9D4> self)) {
    self->method_table = methods_08CBFF70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3538u, Class_08CC5160_replace_held_word_pair, Word, (Game &game, u32, Ptr<Object_08BC3538_1> slot, Ptr<Object_08BC3538_2> source)) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    GT_FRAME(0x10);
    const Ptr<Object_08BBD9D4> object = static_cast<u32>(operator_new(game, 0x10));
    object->method_table = methods_08CC5190;
    const u32 first = source->f0;
    const u32 second = source->f4;
    object->f8 = first;
    object->fC = second;
    const Ptr<Object_08BBD9D4> previous = slot->previous;
    slot->previous = object;
    if (previous != 0) {
        const u32 table = previous->method_table;
        low_word_before(game, table);
        frame.close();
        return call_table(game, table, 0x4, {previous}).v0;
    }
    return object;
}

GT_FUNCTION(0x08BC35B4u, func_08BC35B4, Word, (Game &game, Ptr<Object_08BBE0DC> self)) {
    self->method_table = methods_08CBFF70;
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC35C4u, func_08BC35C4, Void, (Game &game, Ptr<Object_08BBE0DC> self)) {
    self->method_table = methods_08CBFF70;
    operator_delete(game, self);
}

// Class_08CC5160_replace_held_word_pair with other constants:
GT_FUNCTION(0x08BC35D4u, Class_08CC5118_replace_held_word_pair, Word, (Game &game, u32, Ptr<Object_08BC35D4_1> slot, Ptr<Object_08BC35D4_2> source)) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    GT_FRAME(0x10);
    const Ptr<Object_08BBE0DC> object = static_cast<u32>(operator_new(game, 0x10));
    object->method_table = methods_08CC5148;
    const u32 first = source->f0;
    const u32 second = source->f4;
    object->f8 = first;
    object->fC = second;
    const Ptr<Object_08BBE0DC> previous = slot->previous;
    slot->previous = object;
    if (previous != 0) {
        const u32 table = previous->method_table;
        low_word_before(game, table);
        frame.close();
        return call_table(game, table, 0x4, {previous}).v0;
    }
    return object;
}

GT_FUNCTION(0x08BC3650u, func_08BC3650, Word, (Game &game, Ptr<Object_08BBDE84> self)) {
    self->method_table = pointer_cast<Object_08BC3670_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC3660u, func_08BC3660, Void, (Game &game, Ptr<Object_08BBDE84> self)) {
    self->method_table = pointer_cast<Object_08BC3670_table>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3670u, Class_08CC50D0_replace_held_word_value, Word, (Game &game, u32, Ptr<Object_08BC3670_1> slot, Ptr<Object_08BC3670_2> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BBDE84> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08BC3670_table>(methods_08CC5100);
        object->f4 = source->f0;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08BBDE84>(previous)->method_table;
        destructor = Ptr<Object_08BC3670_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08BC36E4u, func_08BC36E4, Word, (Game &game, Ptr<Object_08BBE014> self)) {
    self->method_table = methods_08CBFF70;
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC36F4u, func_08BC36F4, Void, (Game &game, Ptr<Object_08BBE014> self)) {
    self->method_table = methods_08CBFF70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3704u, Class_08CC5088_replace_held_halfword_value, Word, (Game &game, u32, Ptr<Object_08BC3704_1> slot, Ptr<u16> source)) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    GT_FRAME(0x10);
    const Ptr<Object_08BBE014> object = static_cast<u32>(operator_new(game, 8));
    object->method_table = methods_08CC50B8;
    object->f4 = *source;
    const Ptr<Object_08BBE014> previous = slot->previous;
    slot->previous = object;
    if (previous != 0) {
        const u32 table = previous->method_table;
        low_word_before(game, table);
        frame.close();
        return call_table(game, table, 0x4, {previous}).v0;
    }
    return object;
}

GT_FUNCTION(0x08BC3778u, func_08BC3778, Word, (Game &game, Ptr<Object_08BBDF4C> self)) {
    self->method_table = methods_08CBFF70;
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC3788u, func_08BC3788, Void, (Game &game, Ptr<Object_08BBDF4C> self)) {
    self->method_table = methods_08CBFF70;
    operator_delete(game, self);
}

// Class_08CC5088_replace_held_halfword_value with other constants:
GT_FUNCTION(0x08BC3798u, Class_08CC5040_replace_held_halfword_value, Word, (Game &game, u32, Ptr<Object_08BC3798_1> slot, Ptr<u16> source)) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    GT_FRAME(0x10);
    const Ptr<Object_08BBDF4C> object = static_cast<u32>(operator_new(game, 8));
    object->method_table = methods_08CC5070;
    object->f4 = *source;
    const Ptr<Object_08BBDF4C> previous = slot->previous;
    slot->previous = object;
    if (previous != 0) {
        const u32 table = previous->method_table;
        low_word_before(game, table);
        frame.close();
        return call_table(game, table, 0x4, {previous}).v0;
    }
    return object;
}

GT_FUNCTION(0x08BC380Cu, func_08BC380C, Word, (Game &game, Ptr<Object_08BBDA9C> self)) {
    self->method_table = pointer_cast<Object_08BC382C_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC381Cu, func_08BC381C, Void, (Game &game, Ptr<Object_08BBDA9C> self)) {
    self->method_table = pointer_cast<Object_08BC382C_table>(methods_08CBFF70);
    operator_delete(game, self);
}

// Class_08CC0E88_replace_held_byte_value with other constants:
GT_FUNCTION(0x08BC382Cu, Class_08CC4FF8_replace_held_byte_value, Word, (Game &game, u32, Ptr<Object_08BC382C_1> slot, Ptr<u8> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BBDA9C> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08BC382C_table>(methods_08CC5028);
        object->f4 = *source;
        previous = slot->previous;
        slot->previous = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08BBDA9C>(previous)->method_table;
        destructor = Ptr<Object_08BC382C_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08BC38A0u, func_08BC38A0, Word, (Game &game, Ptr<Object_08BBDCF4> self)) {
    self->method_table = pointer_cast<Object_08BC38C0_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC38B0u, func_08BC38B0, Void, (Game &game, Ptr<Object_08BBDCF4> self)) {
    self->method_table = pointer_cast<Object_08BC38C0_table>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC38C0u, Class_08CC4FB0_replace_held_byte_value, Word, (Game &game, Ptr<Object_08B9BD70>, Ptr<Object_08BC38C0_1> slot, Ptr<u8> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BBDCF4> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08BC38C0_table>(methods_08CC4FE0);
        object->f4 = *source;
        previous = slot->previous;
        slot->previous = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08BBDCF4>(previous)->method_table;
        destructor = Ptr<Object_08BC38C0_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08BC3934u, func_08BC3934, Word, (Game &game, Ptr<Object_08BBDB64> self)) {
    self->method_table = pointer_cast<Object_08BC3954_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC3944u, func_08BC3944, Void, (Game &game, Ptr<Object_08BBDB64> self)) {
    self->method_table = pointer_cast<Object_08BC3954_table>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3954u, Class_08CC4F68_replace_held_byte_value, Word, (Game &game, u32, Ptr<Object_08BC3954_1> slot, Ptr<u8> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BBDB64> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08BC3954_table>(methods_08CC4F98);
        object->f4 = *source;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08BBDB64>(previous)->method_table;
        destructor = Ptr<Object_08BC3954_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

// Class_08CC4ED8_replace_held_string_object(unused, holder, value): operator_new(8) allocates the node, vtable 0x08CC4F08 at +0, its +4 is placed
// from `value` by copy_construct_string, the node is pushed at *holder and the previous head is released through its second
// virtual slot (a tail jump). v0 = the previous head.
GT_FUNCTION(0x08BC3C40u, Class_08CC4ED8_replace_held_string_object, Word, (Game &game, u32, Ptr<Object_08BC3C40_1> holder, Ptr<Object_088B0AA0> value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBDC2C> node = static_cast<u32>(operator_new(game, 8u));
    node->method_table = methods_08CC4F08;
    copy_construct_string(game, address_of(node->string), value);
    const Ptr<Object_08BBDC2C> previous = holder->previous;
    holder->previous = node;
    if (previous != 0u) { frame.close(); return call_slot(game, previous, 4u, {previous, value}).v0; }
    return previous;
}

GT_FUNCTION(0x08BC3CC8u, func_08BC3CC8, Word, (Game &game, Ptr<Object_08BBE560> self)) {
    self->method_table = pointer_cast<Object_08BC3CE8_vtable>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC3CD8u, func_08BC3CD8, Void, (Game &game, Ptr<Object_08BBE560> self)) {
    self->method_table = pointer_cast<Object_08BC3CE8_vtable>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3D74u, func_08BC3D74, Word, (Game &game, Ptr<Object_08BBDDBC> self)) {
    self->method_table = pointer_cast<Object_08BC3D94_vtable>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC3D84u, func_08BC3D84, Void, (Game &game, Ptr<Object_08BBDDBC> self)) {
    self->method_table = pointer_cast<Object_08BC3D94_vtable>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3E28u, func_08BC3E28, Word, (Game &game, Ptr<Object_08BBE498> self)) {
    self->method_table = pointer_cast<Object_08BC3E48_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC3E38u, func_08BC3E38, Void, (Game &game, Ptr<Object_08BBE498> self)) {
    self->method_table = pointer_cast<Object_08BC3E48_table>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3E48u, Class_08CC4560_replace_held_structure, Void, (Game &game, u32, Ptr<Object_08BC3E48_1> slot, u32 from)) {
    // Boxes a copy of the structure in a2 and swaps the box into the slot at a1, deleting the old one.
    Ptr<Object_08BBE498> old = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BBE498> box = static_cast<u32>(operator_new(game, 0x2Cu));
        box->method_table = pointer_cast<Object_08BC3E48_table>(methods_08CC4590);
        Ptr<Object_08BC3E48_to> to = address_of(box->f4);
        const u32 end = from + 0x20u;
        do {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            to->f0 = w0;
            to->f4 = w1;
            to->f8 = w2;
            to->fC = w3;
            from += 0x10u;
            ++to;
        } while (from != end);
        const u32 last = word(game, from + 4u);
        const u32 head = word(game, from);
        to->f4 = last;
        to->f0 = head;
        old = slot->f0;
        slot->f0 = box;
    }
    if (old != 0u) {
        const Ptr<Object_08BC3E48_table> table = old->method_table;
        call_address(game, table->f4, {old});
    }
}

GT_FUNCTION(0x08BC3EF8u, func_08BC3EF8, Word, (Game &game, Ptr<Object_08BBE628> self)) {
    self->method_table = pointer_cast<Object_08BC3F18_vtable>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC3F08u, func_08BC3F08, Void, (Game &game, Ptr<Object_08BBE628> self)) {
    self->method_table = pointer_cast<Object_08BC3F18_vtable>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3FA4u, func_08BC3FA4, Word, (Game &game, Ptr<Object_08BBE1A4> self)) {
    self->method_table = methods_08CBFF70;
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BC3FB4u, func_08BC3FB4, Void, (Game &game, Ptr<Object_08BBE1A4> self)) {
    self->method_table = methods_08CBFF70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC3FC4u, func_08BC3FC4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC3FD4u, func_08BC3FD4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

} // namespace gt::game
