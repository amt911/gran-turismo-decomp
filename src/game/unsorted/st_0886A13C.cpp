// Structured rewrites of functions from 0886A13C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886A13C {

using namespace gt::game::structured;

namespace {

// Drops one reference of a copy-on-write string (`data` points at the characters, the 12-byte header is before them);
// the shared empty one at 0x08D75298 is never counted. 0x08B60804 adds to the count and returns what it was.
static void release_string_022(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == data_shared_empty_cell) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {header, allocator});
    }
}

} // namespace

} // namespace st_0886A13C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886A13C;

// Drains the ring of 132-byte messages of the object (a0) until 0x08875090(a0 + 8) answers or the ring is empty:
// tag 0 goes to 0x088750AC, tag 1 to 0x088750C8. Returns 0 if one of those handlers answered 0, else 1.
GT_FUNCTION(0x0886A13Cu, process_queued_messages, Void, (Game &game, Ptr<Object_0886A13C> self, float step)) {
    GT_FRAME(0x420u);
    GT_LOCAL(u8, local_0, 0u);
    const Ptr<Object_08875088> channel = address_of(self->channel);
    const Ptr<Object_0886A13C_ring> ring = address_of(self->ring);
    const u32 lock = self + 0x4210u;
    u32 result = 1u;
    func_08875088(game, channel, step);
    while (is_either_check_true_for_held(game, channel) == 0u) {
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 tail = ring->tail;
        const u32 head = ring->head;
        s32 tag = -1;
        Ptr<Object_08875108_1> value = 0u;
        if (head != tail) {
            const Ptr<Object_0886A13C_entry> entry = address_of(ring->entries[tail]);
            libc_strncpy(game, &local_0, address_of(entry->text), 0x7Eu);
            const u32 next = (ring->tail + 1u) & 0x7Fu;
            value = entry->f0;
            ring->tail = next;
            tag = entry->tag;
        }
        gt_libc_page_heap_heap_unlock(game, lock);
        if (tag < 0) break;
        func_08875108(game, channel, value);
        if (tag == 0) {
            if (run_commands_and_notify_2(game, channel, &local_0) == 0u) result = 0u;
        } else if (tag == 1) {
            if (set_held_slot_source(game, channel, &local_0) == 0u) result = 0u;
        }
        func_08875108(game, channel, 0u);
    }
}

// Shuts the object (a0) down: clears the flag at +0x20, calls its virtual +8 for indexes 0..2, detaches the pointer at
// +0x1C from the member at +4 and ends in 0x0886B5A4 on that member.
GT_FUNCTION(0x0886AB7Cu, shut_down_2, Void, (Game &game, Ptr<Object_0886AB7C> self)) {
    const Ptr<Object_0886B5A4> member = address_of(self->member);
    {
        GT_FRAME(0x10u);
        self->f20 = 0u;
        for (u32 index = 0u; index != 3u; ++index) {
            const Ptr<Object_0886AB7C_table> table = self->table;
            const u32 method = table->method;
            low_word_before(game, table);
            call_address(game, method, {self, index, 0u});
        }
        const Ptr<Object_0886BD00> child = self->child;
        if (child != 0u) {
            if (func_0886B2F4(game, pointer_cast<Object_0886B2F4>(child)) == self) {
                func_0886B2E8(game, pointer_cast<Object_0886B2E8>(self->child), 0u);
            }
            remove_record_node(game, self->child, member);
        }
    }
    queue_for_deferred_release(game, member);
}

// Constructor (a0 = object, a1 = name or null, a2 = index): clears the fields and copies the name to +0x44, or formats a
// numbered default name from the counter at 0x08CE2E28.
GT_FUNCTION(0x0886AD04u, Class_08CBF710_construct_2, Void, (Game &game, Ptr<Object_08854CAC> self, Ptr<u8> name, u32 index)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_0887C5AC_vtable>(methods_08CBF710);
    func_08B93A24(game, address_of(self->f4), self);
    self->f1C = index;
    self->f20 = 0u;
    func_0887C7A0(game, address_of(self->f64), self);
    for (u32 i = 0u; i < 3u; ++i) self->f4.key[i] = 0u;
    for (u32 i = 0u; i < 8u; ++i) self->f24[i] = 0u;
    const Ptr<Object_0886AD04_counter> counter = &g_cbf710_construct_counter;
    if (name != 0u) {
        const s32 first = s8(*name);
        if (first != 0) {
            libc_strncpy(game, address_of(self->name), name, 0x1Fu);
            self->f63 = 0u;
            return;
        }
    }
    const u32 number = counter->number;
    gt_libc_sprintf(game, self + 0x44u, text_08C9F65C, number);
    counter->number += 1u;
}

// Static constructor / destructor of the four 12-byte objects at 0x08CE2E58 (a0 = 1 builds, 0 destroys; a1 must be
// 0xFFFF, the priority).
GT_FUNCTION(0x0886B6F0u, init_or_destroy_static_queues, Word, (Game &game, u32 construct, u32 priority)) {
    u32 result = 0u;
    const Ptr<Object_08B93A2C> begin = &g_deferred_release_queues;
    const Ptr<Object_0886B6F0_end> end = &g_deferred_release_queue_end;
    if (construct == 1u && priority == 0xFFFFu) {
        {
            GT_FRAME(0x10u);
            for (u32 slot = begin; slot != end; slot += 0xCu) Class_08CBF758_construct(game, slot);
        }
        end->f0 = 0u;
        return LightMutex_create(game, &g_deferred_release_mutex);
    }
    if (construct != 0u || priority != 0xFFFFu) return 0xFFFFu;
    GT_FRAME(0x10u);
    LightMutex_delete_mutex(game, &g_deferred_release_mutex);
    Ptr<Object_0886B6F0_end> slot = end;
    do {
        --slot;
        const Ptr<Object_0886B6F0_table> table = slot->f0;
        const u32 destructor = table->destroy_function;
        low_word_before(game, table);
        result = call_address(game, destructor, {slot}).v0;
    } while (slot != begin);
    return result;
}

// Creates on demand the two children (+0x28 and +0x2C) of the block at a0+4; the first one also gets its layout set up
// from the constants at 0x08C89118. Returns the existing second child, or what the last call left.
GT_FUNCTION(0x0886B7E8u, create_children_on_demand, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    GT_FRAME(0x30u);
    Ptr<Object_0886AF24_inner> children = self->inner;
    if (children->child_list == 0u) {
        const Ptr<Object_0886E980> created = static_cast<u32>(operator_new(game, 0x78u));
        construct_first_child(game, created, text_08C9F6B4, self);
        children->child_list = created;
        const Ptr<Object_0886AF24_inner> reloaded = self->inner;
        const Ptr<Object_0886B7E8_found> found = get_child(game, pointer_cast<Object_0886A9A0>(reloaded->child_list), 2u);
        if (found != 0u) {
            const Ptr<Object_08872548_1> target = address_of(found->target);
            for (u32 i = 0u; i < 3u; ++i) {
                put(game, frame.at(i * 4u), table_child_frame_values_2[i]);
                put(game, frame.at(0xCu + i * 4u), table_child_frame_values[i]);
            }
            set_look_at_vectors(game, target, data_look_at_vectors, frame.at(0u), frame.at(0xCu));
            func_08AF4458(game, pointer_cast<Object_08AF4458>(target), 60.0f);
        }
        const Ptr<Object_0886AF24_inner> current = self->inner;
        apply_member_parts(game, pointer_cast<Object_0886ADEC>(current->child_list), 1u);
        children = self->inner;
    }
    const Ptr<Object_0886DE00> second = children->second_child;
    if (second != 0u) {
        return;
    }
    const Ptr<Object_0886DE00> created = static_cast<u32>(operator_new(game, 0x78u));
    construct_derived_child(game, created, text_08C9F6B4, self);
    children->second_child = created;
    const Ptr<Object_0886AF24_inner> current = self->inner;
    apply_member_parts(game, pointer_cast<Object_0886ADEC>(current->second_child), 1u);
}

// First item of the list held by a0+4 that passes both filters (a1 for 0x0886AE8C, a2 for 0x0886AEDC; a null filter
// accepts). Returns the item, or 0.
GT_FUNCTION(0x0886B920u, find_first_matching_item, Word, (Game &game, Ptr<Object_0886B920> self, Ptr<u8> first_filter, Ptr<u8> second_filter)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_0886B920_node> node = self->f4->f4; node != 0u; node = node->next) {
        if (first_filter != 0u && filter_by_virtual_comparison(game, node->item, first_filter) == 0u) continue;
        if (second_filter != 0u && is_name_equal_ignoring_case(game, node->item, second_filter) == 0u) continue;
        return node->item;
    }
    return 0u;
}

// Looks up an entry by name (a0 = owner, a1 = index, a2 = name or null for the default), stores its block in the owner's
// table at index and attaches it. Returns 1 on success, 0 otherwise.
GT_FUNCTION(0x0886B9ACu, attach_entry_by_name, Word, (Game &game, Ptr<Object_0886AF24> owner, u32 index, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    if (name == 0u) name = text_08C9F6B4;
    const u32 entry = func_0886B9A4(game, pointer_cast<Object_0886B920>(owner), text_08C9F6BC, name);
    if (entry != 0u) {
        const Ptr<Object_088723E8> block = get_child(game, entry, 2u);
        if (block != 0u) {
            const u32 slot = index * 4u + owner->inner;
            put(game, slot + 0x48u, block);
            const u32 resource = func_088723E8(game, block);
            set_entry_data_unless_locked(game, owner, index, block + 0xCu, resource);
            return 1u;
        }
    }
    return 0u;
}

// Map lookup by the signed key a1 in the map at +0x1C4 of the block at a0+4, inserting an entry with an empty string
// when the key is missing. Returns the entry's value (+0x14).
GT_FUNCTION(0x0886C638u, get_or_insert_string_by_key, Word, (Game &game, Ptr<Object_0886AF24> self, u32 wanted)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B93AB0_1, local_10, 0x10u);
    local_10.key = wanted;
    const Ptr<Object_0886AF24_inner> block = self->inner;
    const Ptr<Object_08B93AB0> map = address_of(block->string_map);
    const u32 header = block + 0x1C8u;
    const Ptr<Object_08B5F174> position = find_lower_bound_node(game, map, &local_10);
    if (position != header && signed_of(local_10.key) >= signed_of(position->entry.f0)) {
        return position->entry.key;
    }
    const u32 key = local_10.key;
    put(game, frame.at(4u), table_shared_text);
    put(game, frame.at(8u), key);
    copy_construct_string(game, frame.at(0xCu), frame.at(4u));
    const Ptr<Object_0886C638_inserted> inserted = insert_by_key_with_hint(game, map, position, frame.at(8u));
    release_string_022(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(1u));
    release_string_022(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
    return inserted->f14;
}

// Destructor of the object (a0): stops its three slots and resources 2, 5 and 6, hands the handle at +0x70 back to the
// object at +0x74 and ends in 0x08B64654.
GT_FUNCTION(0x0886DE00u, Class_08CBF770_destroy_and_free, Void, (Game &game, Ptr<Object_0886DE00> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CBF770;
        for (u32 index = 0u; index != 3u; ++index) set_value_and_notify_children(game, pointer_cast<Object_0886A8B8>(self), index, 0u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 6u);
        const Ptr<Object_08B95540> owner = self->owner;
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, self->child});
            self->owner = 0u;
            self->child = 0u;
        }
        func_0886A858(game, pointer_cast<Object_08854CAC>(self));
    }
    operator_delete(game, self);
}

// Forwards a1 and a2 to the part of the object (a0) at +0x70, making sure resource 5 is running; if the request fails,
// stops resource 5. Returns whether it succeeded.
GT_FUNCTION(0x0886DF08u, forward_text_to_active_part, Void, (Game &game, Ptr<Object_0886DE00> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    if (get_child(game, pointer_cast<Object_0886A9A0>(self), 5u) == 0u) {
        attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), address_of(self->child->f14));
    }
    if (func_0886F874(game) != 0u) {
        return;
    }
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
}

// Derived constructor (a0 = object, a1 = name, a2 = index): builds the 0x3C-byte part at +0x70, points +0x74 at the
// guarded static at 0x08D752E8 and ends in 0x0886AAA4(object, part).
GT_FUNCTION(0x0886E7A8u, construct_derived_child, Void, (Game &game, Ptr<Object_0886DE00> self, Ptr<u8> name, Ptr<Object_0886AF24> index)) {
    const Ptr<s8> guard = &g_08D752E0;
    const Ptr<Object_08B95540> holder = pointer_cast<Object_08B95540>(&g_08D752E8);
    {
        GT_FRAME(0x20u);
        Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(self), name, index);
        self->method_table = methods_08CBF770;
        const Ptr<Object_08871338> part = static_cast<u32>(operator_new(game, 0x3Cu));
        func_08871908(game, part);
        Class_08CBF868_construct_2(game, part + 0x14u);
        func_088744FC(game, address_of(part->f28));
        func_0886F8B4(game);
        self->child = part;
        const s32 initialised = *guard;
        if (initialised == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            holder->method_table = methods_08CBF7A8;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    const Ptr<Object_08871338> part = self->child;
    self->owner = holder;
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), pointer_cast<Object_0886AAA4_1>(part));
}

} // namespace gt::game

