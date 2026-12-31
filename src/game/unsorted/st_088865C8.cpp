// Structured rewrites of functions from 088865C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088865C8 {

using namespace gt::game::structured;

namespace {

// The constructor that 0x088865C8 and 0x08886814 share word for word.
static void construct_object_315(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 empty_list = table_shared_text;

    put(rt, self + 0x50u, methods_08CC1798);
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x44u, 0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    const u32 field_64 = word(rt, self + 0x64u);
    put(rt, self + 0x60u, 0u);
    put(rt, self + 0x64u, field_64 & ~3u);

    const u32 part = call(rt, ctx, 0x08B62344u, {0xECu});
    put(rt, part, methods_08CC1800);
    put(rt, part + 4u, 0u);
    put(rt, part + 8u, 0u);
    for (u32 offset = 0xCu; offset < 0x14u; offset += 4u) put(rt, part + offset, empty_list);
    for (u32 offset = 0x14u; offset < 0x24u; offset += 8u) {
        put(rt, part + offset, 0u);
        put(rt, part + offset + 4u, 0u);
    }
    put8(rt, part + 0x24u, 0u);
    put8(rt, part + 0x25u, 0u);
    const u32 part_flags = word(rt, part + 0x24u);
    put(rt, part, methods_08CC17C0);
    put(rt, part + 0x24u, with_bit_field(part_flags, 0u, 16u, 1u));
    put(rt, self + 0x68u, part);

    // The control block of the shared pointer {part, node} at +0x68.
    const u32 node = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, node, methods_08CC1840);
    put(rt, node + 4u, 1u);
    put(rt, node + 8u, 1u);
    put(rt, node + 0xCu, part);
    put(rt, self + 0x6Cu, node);
    call(rt, ctx, 0x08B8E380u, {self + 0x6Cu, part, part, 1u});

    const u32 flags = word(rt, self + 0x78u);
    put_float(rt, self + 0x160u, 3.0f);
    put(rt, self + 0x78u, with_bit_field(with_bit_field(flags, 0u, 0u, 12u) | 0x1000u, 0u, 13u, 3u));
    put_float(rt, self + 0x168u, 1.0f / 60.0f);
    put_float(rt, self + 0x170u, 1.0f);
    put(rt, self + 0x188u, empty_list);
    put(rt, self + 0x70u, 0u);
    put(rt, self + 0x74u, 0u);
    put16(rt, self + 0x7Au, 0u);
    put16(rt, self + 0x9Au, 0u);
    put(rt, self + 0x15Cu, 0u);
    put(rt, self + 0x164u, 0u);
    put(rt, self + 0x16Cu, 0u);
    put(rt, self + 0x184u, empty_list);
    put(rt, self + 0x18Cu, 0u);
    put(rt, self + 0x190u, 0u);
    put(rt, self + 0x194u, 0u);
    for (u32 i = 0u; i < 0x20u; ++i) put(rt, self + 0x198u + i * 4u, 0u);
    for (u32 i = 0u; i < 0x10u; ++i) {
        const u32 record = self + 0x2B8u + i * 6u;
        put8(rt, record, 0u);
        put16(rt, record + 2u, 0xFFFFu);
        put16(rt, record + 4u, 0xFFFFu);
    }

    call(rt, ctx, 0x08B4E648u, {self});
    call(rt, ctx, 0x08B945C4u, {self + 0x188u, table_08C89A48, 0u});
    call(rt, ctx, 0x08884DA0u, {self, 1u});
    for (u32 i = 0u; i < 2u; ++i) {
        put(rt, self + 0x174u + i * 4u, 0u);
        put(rt, self + 0x17Cu + i * 4u, 0u);
    }
    give(ctx, 2u);
}

} // namespace

} // namespace st_088865C8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088865C8;

// Forwards to 0x08886B00 with the words at +0xC and +8 of the object in a0, and a1 as third argument.
GT_FUNCTION(0x08886DE0u, set_own_source_from_text, Void, (Game &game, Ptr<Object_0886AAA4_1> object, u32 value)) {
    GT_FRAME(0x10u);
    set_source_from_text(game, pointer_cast<Object_088737EC>(object->target), object->source, value);
}

// If the object (a0) has +0x40 set and bit 0 of its record's halfword +0x26 is clear: two updates, then 0x08886B00
// with a1 and the list at +0x184.
GT_FUNCTION(0x08886E04u, reload_source_from_text, Word, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_0886AF24> value)) {
    {
        GT_FRAME(0x10u);
        if (self->container.f8[0u] == 0u) {
            return 0u;
        }
        const Ptr<Object_08AF8590> record = self->second_node.f8[0u];
        if ((u16_at(game, record + 0x26u) & 1u) != 0u) {
            return 1u;
        }
        detach_and_release_archive(game, self);
        release_held_object_via_virtual(game, self);
    }
    return set_source_from_text(game, self, value, word(game, self + 0x184u));
}

// Rebuilds the object (a0) from the source (a1): resizes the shared-pointer list of the current slot to the item count
// and copies every item's {value, block} pair into it.
GT_FUNCTION(0x08889628u, Class_08CC19B0_refill_slot_item_list, Void, (Game &game, Ptr<Object_08888640> self, Ptr<Object_08889244_1> source, u32 a2)) {
    GT_FRAME(0x40u);
    Class_08CC1950_refresh_entries_from_source(game, pointer_cast<Object_088884F0>(self), source, a2);
    const Ptr<Object_08B1BE48> source_count = source->source_count;
    if (source_count == 0u) return;

    const Ptr<Object_08B1C2BC> slots = address_of(self->slots);
    update_second_word_if_given_2(game, pointer_cast<Object_08B1BE50>(slots), source_count);
    const u32 slot = slots->slot_index;
    set_bit_3(game, pointer_cast<Object_08B1BE50>(slots), slot);
    const u32 total = func_088884D4(game, pointer_cast<Object_088884D4>(self));

    const Ptr<Object_08BA9710> list = address_of(self->slot_item_lists[slot]);
    put(game, frame.at(0u), 0u);  // an empty shared pointer, the fill value
    put(game, frame.at(4u), 0u);
    const Ptr<Object_08BA8D90_1> end = list->end;
    const Ptr<Object_08BA8FB0> begin = pointer_cast<Object_08BA8FB0>(self->slot_item_lists[slot].begin);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
    if (total < size) {
        erase_shared_pointer_range(game, list, begin + total * 8u, pointer_cast<Object_08BA9710_2>(self->slot_item_lists[slot].end));
    } else {
        insert_n_shared_pairs_2(game, list, self->slot_item_lists[slot].end, total - size, frame.at(0u));
    }
    release_block(game, word(game, frame.at(4u)));

    if (signed_of(total) <= 0) return;
    for (u32 index = 0u; index != total; ++index) {
        const Ptr<Object_08889628_item> item = func_088884C4(game, pointer_cast<Object_088884C4>(self), index);
        const u32 block = item->block;
        const u32 value = item->f0;
        retain_block(game, block);
        const Ptr<Object_08BA8D90> element = list->begin + index * 8u;
        const u32 old_block = element->old_block;
        element->f0 = value;
        if (block != old_block) {
            retain_block(game, block);
            release_block(game, element->old_block);
            element->old_block = block;
        }
        release_block(game, block);
    }
}

// Selects the slot for the word at +0x10 of a1, then calls virtual +0x34 (with a1) on every non-null item of that slot's
// list in the object (a0).
GT_FUNCTION(0x088898DCu, forward_event_to_slot_items, Void, (Game &game, Ptr<Object_088881C8> self, Ptr<Object_088881C8_1> source)) {
    const Ptr<Object_088898DC_slots> slots = address_of(self->slots);
    GT_FRAME(0x10u);
    store_accepted_value(game, pointer_cast<Object_08B1BF1C>(slots), source->f10);
    const s32 slot = slots->slot;
    if (slot < 0) {
        return;
    }
    const Ptr<Object_088898DC_list> list = self + static_cast<u32>(slot) * 12u + 0x1Cu;
    Ptr<Object_088898DC_begin> begin = list->begin;
    u32 end = list->end_record.f0;
    for (s32 index = 0; index < (signed_of(end - begin) >> 3); ++index) {
        const u32 item = begin[index].f0;
        if (item == 0u) continue;
        call_virtual(game, item, 0x34u, {item, source});
        end = list->end_record.f0;
        begin = list->begin;
    }
}

// Constructor of the object in a0: two vtables, an empty container at +0xC (reserved through 0x08BA9878 with 0x10) and
// a1 at +0x18.
GT_FUNCTION(0x088899D4u, construct_container_base, Void, (Game &game, Ptr<Object_088884F0> self, u32 owner)) {
    const Ptr<Object_08B8EA8C> container = address_of(self->entries);
    self->method_table = methods_08CC1950;
    self->secondary_method_table = methods_08CC198C;
    self->counted_object = 0u;
    self->entries.begin = 0u;
    container->end = 0u;
    container->f8 = 0u;
    self->maker_id = owner;
    reserve_vector_capacity_2(game, container, 0x10u);
}

// For item a1 of the object (a0): when allowed, runs virtual +0x70 with the index; otherwise counts a use in the item's
// record and posts message 0x21 with the index.
GT_FUNCTION(0x0888B88Cu, Class_08CC1B78_use_item_or_post_request, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 index)) {
    GT_FRAME(0xB0u);
    const Ptr<u32> state = func_0889417C(game, self->fC);
    if ((*state & 2u) != 0u && is_mask_bit_set_2(game, self->entry_list, index) != 0u) {
        put16(game, frame.at(0u), index);
        put8(game, self->entry_list->race_session.channel.head, 0u);
        return call_virtual(game, self, 0x70u, {self, self->entry_list + 4u, frame.at(0u), 1u, 0u, 0u}).v0;
    }
    const Ptr<Object_0888B88C_uses> uses = address_of(self->record_table->counters[index]);
    uses->use_count += 1u;
    const Ptr<Object_08865F04_4> receiver = self->callback_target;
    put(game, frame.at(8u), 0x21u);
    put(game, frame.at(0x10u), index);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(receiver), frame.at(8u));
}

// Creates the 0x1D8-byte object and stores it at a0[0]; a0[1] receives the static object at 0x08D75E90, built on first use.
GT_FUNCTION(0x0888ED2Cu, create_object_and_get_static, Word, (Game &game, Ptr<Object_0888ED2C> out)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_0888ED2C_object> object = static_cast<u32>(operator_new(game, 0x1D8u));
    Class_08CC36F8_construct(game, address_of(object->f188));
    Class_08CC1DD8_construct(game, address_of(object->f190));
    Class_08CC1DA8_construct_2(game, address_of(object->f198));
    object->f0 = 0u;
    gt_libc_memset(game, address_of(object->f8), 0u, 0x178u);
    object->f180 = 0u;
    object->f184 = 0u;
    for (u32 i = 0u; i < 4u; ++i) object->f1A0[i] = 0u;
    for (u32 offset = 0x1B0u; offset < 0x1D0u; offset += 8u) {
        put(game, object + offset, 0u);
        put(game, object + offset + 4u, 0u);
    }
    object->f1D0 = 0xFFFFFFFFu;
    object->f1D4 = 0u;
    out->f0 = object;

    const Ptr<s8> guard = pointer_cast<s8>(&g_singleton_object_is_ready);
    const Ptr<u32> shared = &g_singleton_object;
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        *shared = methods_08CC1D18;
        result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(guard)));
    } else {
        result = 0x08D70000u;
    }
    out->shared = shared;
    return result;
}

// Sum of what 0x088D9FD8 and 0x088EF80C(4) answer.
GT_FUNCTION(0x0888F390u, get_total_size, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 first = get_size_aligned_to_sixteen_2(game);
    const u32 second = func_088EF80C(game);
    return first + second;
}

// Forwards its eight arguments to 0x0888F558 with a ninth argument of 1 on the stack.
GT_FUNCTION(0x0888FBD8u, write_replay_data_with_flag, Void, (Game &game, u32 stream, Ptr<Object_08865F04_2> source, u32 replay, Ptr<Object_08865F04_2> sizer, u32 buffer_owner, u32 holder, u32 count, u32 selected)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 1u);
    write_replay_data(game, stream, source, replay, sizer, buffer_owner, holder, count, selected);
}

// Forwards the eight register arguments to 0x0888F558 with a ninth argument of 0 on the stack.
GT_FUNCTION(0x0888FBF8u, write_replay_data_without_flag, Void, (Game &game, Ptr<Object_0888F53C> stream, Ptr<Object_08865F04_2> source, u32 replay, Ptr<Object_08865F04_2> sizer, u32 buffer_owner, u32 holder, u32 count, u32 selected)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    write_replay_data(game, stream, source, replay, sizer, buffer_owner, holder, count, selected);
}

} // namespace gt::game

