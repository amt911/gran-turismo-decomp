// Structured rewrites of functions from 08BCCA54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BCCA54 {

using namespace gt::game::structured;

namespace {

// For every halfword code in [a1, a2) that 0x089063A8 accepts, looks it up, reads its float from the table of the record
// at a3 and hands both to `apply`; then copies the five-word record to a0, which is returned.
static void apply_codes_145(Runtime &rt, AllegrexContext &ctx, u32 apply) {
    const u32 destination = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 owner = word(rt, record);
    const u32 field_10 = word(rt, record + 0x10u);
    const u32 table = word(rt, record + 0xCu);
    const u32 field_4 = word(rt, record + 4u);
    const u32 filter = word(rt, record + 8u);
    for (u32 cursor = first; cursor != end;) {
        const u32 code = u16_at(rt, cursor);
        const u32 accepted = call(rt, ctx, 0x089063A8u, {table, filter, code});
        cursor += 2u;
        if (accepted == 0u) continue;
        put16(rt, frame.at(0u), code);
        const u32 found = call(rt, ctx, 0x08BD32A8u, {field_4, frame.at(0u)});
        const u32 entry = word(rt, table + 0x30u) + code * 48u + 4u;
        const float value = call_float(rt, ctx, 0x08906304u, {field_10, entry});
        call(rt, ctx, apply, {owner, found}, {value});
    }
    put(rt, destination + 0x10u, field_10);
    put(rt, destination + 4u, field_4);
    put(rt, destination + 8u, filter);
    put(rt, destination, owner);
    put(rt, destination + 0xCu, table);
    give(ctx, destination);
}

} // namespace

} // namespace st_08BCCA54
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BCCA54;

// Destructor shared by two bound-callback objects: sets `vtable`, calls the member function at +0xC (virtual when bit 0 of
// +0x10 is set) on the target at +8 adjusted by +0x10 >> 1, then leaves the base vtable.
static u32 destroy_bound_145(Game &game, u32 object, u32 vtable) {
    GT_FRAME(0x10u);
    const u32 flags = word(game, object + 0x10u);
    put(game, object, vtable);
    const s32 adjust = signed_of(flags) >> 1;
    const u32 target = word(game, object + 8u) + static_cast<u32>(adjust);
    u32 function;
    if ((flags & 1u) != 0u) {
        function = word(game, word(game, target) + word(game, object + 0xCu));
    } else {
        function = word(game, object + 0xCu);
    }
    call_pointer(game, function, {target, static_cast<u32>(adjust)});
    put(game, object, methods_08CC52E0);
    return methods_08CC52E0;
}

// Update of the object at a0: handles the pending flag at +0x538, then sets every not yet set flag byte of the nodes in
// the list at +0x540 from 0x08BBD828.
GT_FUNCTION(0x08BCF61Cu, update_pending_data_and_nodes, Word, (Game &game, Ptr<Object_08BBD828> self)) {
    GT_FRAME(0x30u);
    const u32 pending = self->pending;
    if (pending != 0u) {
        const Ptr<Object_089000BC> part = address_of(self->part);
        put(game, frame.at(0u), pending);
        func_08900148(game, part);
        deserialize_from_source_2(game, frame.at(0u), part);
        fix_up_default_values(game, part);
    }
    func_0890633C(game);
    u32 returned = func_08906378(game, address_of(self->f34));

    const Ptr<Object_08BCF61C_head> head = address_of(self->head);
    for (Ptr<Object_08BCF61C_node> node = head->f0; node != head; node = node->next) {
        const u32 done = node->fC;
        returned = done;
        if (done != 0u) continue;
        const u32 object = node->f8;
        const Ptr<u8> answer = call_virtual(game, object, 8u, {object}).v0;
        const u32 result = invoke_if_name_matches_2(game, self, answer, node->f8); returned = result;
        node->fC = result;
    }
    return returned;
}

// Destructor of a bound-callback object (vtable 0x08CC53F8) at a0: runs its member function once.
GT_FUNCTION(0x08BCF86Cu, Class_08CC53F8_destroy, Word, (Game &game, Ptr<Object_08BBBFC4> object)) {
    return destroy_bound_145(game, object, methods_08CC53F8);
}

// Fires the callback of the object at a0 while holding a reference, and returns the word it left at +0x1C.
GT_FUNCTION(0x08BD3DE4u, invoke_stored_method_3, Word, (Game &game, Ptr<Object_08BD3DE4> self)) {
    GT_FRAME(0x10u);
    const u32 block = self->block;
    retain_block(game, block);
    const u32 selector = self->selector;
    self->fE = 0u;
    self->f1C = 0u;
    const u32 base = self->base;
    const Ptr<Object_08BD3DE4_target> target = base + static_cast<u32>(signed_of(selector) >> 1);
    u32 function;
    if ((selector & 1u) != 0u) {
        function = word(game, target->method_table + self->method_offset);
    } else {
        function = self->method_offset;
    }
    call_pointer(game, function, {target, selector, base});
    const u32 result = self->f1C;
    release_block(game, block);
    return result;
}

// When bit 0 of a0+0x26 is set, starts the list at a0+0xC, stores the signed byte a0+0x25 at a2+0x7334 and, if the list
// accepts it, passes its two handles to 0x08BD3088.
GT_FUNCTION(0x08BD4654u, Class_08CC54E0_process_list_if_enabled, Word, (Game &game, Ptr<Object_08BD343C> self, u32 a1, Ptr<Object_08BD4654_2> out)) {
    u32 result = 0u;
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08BD3088, local_20, 0x20u);
    const Ptr<Object_089099A0> list = address_of(self->list);
    const u32 enabled = u16_at(game, self + 0x26u) & 1u;
    if (enabled == 0u) return enabled;
    convert_and_forward_value(game, list, a1);
    const u32 selected = static_cast<u32>(s8_at(game, self + 0x25u));
    out->f7334 = selected;
    const u32 flags = self->flags;
    const Ptr<Object_08AF7FF8_1> owner = self->holder;
    if ((result = func_089099A0(game, list)) == 0u) return result;
    const Ptr<u16> first = func_08909A28(game, list);
    const u32 second = get_counted_array_end(game, list);
    put(game, frame.at(0u), out);
    put(game, frame.at(4u), owner);
    put8(game, frame.at(8u), bit_field(flags, 17u, 1u));
    process_halfword_range(game, &local_20, first, second, frame.at(0u));
    return local_20.scale;
}

// Runs 0x08BD5B24(a0, a1, a2), then 0x08908F00 on each of the a2 64-byte entries of the table at *a1 (if any) with a0.
GT_FUNCTION(0x08BD5C88u, apply_to_table_entries, Void, (Game &game, u32 value, Ptr<Object_08BD5B24_1> table, u32 count)) {
    GT_FRAME(0x20u);
    func_08BD5B24(game, value, table);
    const Ptr<Object_08908F00> entries = table->entries;
    if (entries == 0u) return;
    for (u32 index = 0u; index != count; ++index) {
        const Ptr<Object_08908F00> current = table->entries;
        apply_to_members(game, current + index * 64u, value);
    }
}

// Looks up the node for key a1 in the object at *a0; either queues the callback {a2[0], a2[1]} on receiver a3 in the node
// (when its byte +0x14 is set) or calls it at once. Returns 1 if it did either, else 0.
GT_FUNCTION(0x08BD5F20u, call_or_queue_callback, Void, (Game &game, Ptr<Object_08BBCFA0> slot, u32 key, Ptr<Object_08BD5F20_2> callback, Ptr<Object_088AFBA4> receiver)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BBD3B4> head = slot->f0;
    const u32 function_field = callback->function_field;
    const u32 selector = callback->selector;
    if (head != 0u) {
        RecursiveLock_acquire(game, address_of(head->lock));
        const Ptr<Object_08BBEA18> node = find_node_by_string_key(game, slot->f0, key);
        const Ptr<Object_08BBEA18> sentinel = slot->f0 + 0x98u;
        if (sentinel != node) {
            if (node->enabled != 0u) {
                const Ptr<Object_08BD6054> entry = static_cast<u32>(operator_new(game, 0x14u));
                const Ptr<Object_08BBD1B8> list = address_of(node->list);
                entry->f0 = methods_08CC55F8;
                entry->f8 = receiver;
                entry->selector = selector;
                entry->function_field = function_field;
                entry->f4 = 0u;
                const Ptr<Object_08BD6054> tail = pointer_cast<Object_08BD6054>(list->tail);
                list->tail = pointer_cast<Object_08BBD5F8>(entry);
                if (tail != 0u) {
                    tail->f4 = entry;
                } else {
                    node->list.head = pointer_cast<Object_08BBD5F8>(entry);
                }
                entry->f4 = 0u;
                list->count += 1u;
            } else {
                const Ptr<Object_08BD5F20_target> target = receiver + static_cast<u32>(signed_of(selector) >> 1);
                u32 function = function_field;
                if ((selector & 1u) != 0u) function = word(game, target->method_table + function_field);
                call_pointer(game, function, {target});
            }
        }
        release_held_lock(game, slot);
    }
}

// Destructor of a bound-callback object (vtable 0x08CC55F8) at a0: runs its member function once.
GT_FUNCTION(0x08BD6054u, Class_08CC55F8_destroy, Word, (Game &game, Ptr<Object_08BD6054> object)) {
    return destroy_bound_145(game, object, methods_08CC55F8);
}

} // namespace gt::game
