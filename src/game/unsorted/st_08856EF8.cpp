// Structured rewrites of functions from 08856EF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9E.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08856EF8 {

using namespace gt::game::structured;

namespace {

// Allocates a part of `size` bytes, constructs it with `constructor` and stores it at `offset` of the object `self` points to.
static void attach_part_019(Runtime &rt, AllegrexContext &ctx, u32 self, u32 size, u32 constructor, u32 offset) {
    const u32 object = word(rt, self);
    const u32 part = call(rt, ctx, 0x08B62344u, {size});
    call(rt, ctx, constructor, {part});
    put(rt, object + offset, part);
}

} // namespace

} // namespace st_08856EF8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08856EF8;

// The script accessor of one tuning value of a car: with `writing` clear it boxes what `getter` gives into `result`,
// else it passes the number held by `holder` to `setter`.
static u32 quicktune_attribute_019(Game &game, u32 result, u32 source, u32 writing, u32 holder, u32 getter, u32 setter) {
    GT_FRAME(0x20u);
    if (writing == 0u) {
        GT_LOCAL(u32, handle, 4u);
        mCarParameter_holder_from(game, &handle, source);
        const u32 owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 parameter = func_08854678(game, owner);
        const u32 value = call_address(game, getter, {parameter}).v0;
        GT_LOCAL(u32, boxed, 8u);
        adhoc_new_integer_object(game, address_of(boxed), value);
        const u32 body = boxed;
        if (result != address_of(boxed)) gt_core_holder_reset(game, result, body);
        gt_core_holder_destroy(game, &boxed);
        return gt_core_holder_destroy(game, &handle);
    }
    GT_LOCAL(u32, handle, 0u);
    mCarParameter_holder_from(game, &handle, source);
    const u32 owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 parameter = func_08854678(game, owner);
    const u32 number = word(game, holder);
    if (number == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, number, 0x3Cu, {number}).v0;
    call_address(game, setter, {parameter, value});
    return gt_core_holder_destroy(game, &handle);
}

// Script attribute quicktune_power: a2 = 0 reads it into the holder a0, else writes it from the holder a3.
GT_FUNCTION(0x08856EF8u, MCarParameter_quicktune_power, Word, (Game &game, u32 result, u32 source, u32 writing, u32 holder)) {
    return quicktune_attribute_019(game, result, source, writing, holder, guest::quicktune_power, guest::set_quicktune_power);
}

// Script attribute quicktune_weight: a2 = 0 reads it into the holder a0, else writes it from the holder a3.
GT_FUNCTION(0x08856FF8u, MCarParameter_quicktune_weight, Word, (Game &game, u32 result, u32 source, u32 writing, u32 holder)) {
    return quicktune_attribute_019(game, result, source, writing, holder, guest::quicktune_weight, guest::set_quicktune_weight);
}

// Script attribute quicktune_maxspeed: a2 = 0 reads it into the holder a0, else writes it from the holder a3.
GT_FUNCTION(0x088570F8u, MCarParameter_quicktune_maxspeed, Word, (Game &game, u32 result, u32 source, u32 writing, u32 holder)) {
    return quicktune_attribute_019(game, result, source, writing, holder, guest::quicktune_maxspeed, guest::set_quicktune_maxspeed);
}

// Sets up the object a0: passes it a temporary string through its virtual +0x108, takes a weak reference to the object
// 0x08A76A94 gives (kept at +0x38) and registers three handlers.
GT_FUNCTION(0x08858AC4u, mCarObject_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 method = self->method_table->registration_method;
    String_from_text(game, text, text_08C9E5D0, frame.at(1u));
    call_address(game, method, {self, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> shared = hObject_the_class(game);
    if (shared != 0u) gt_core_object_retain_weak(game, shared);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, shared);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08858D90u);
    register_native_method(game, self, text_08C9E5DC, 0x08858958u);
    return register_native_method(game, self, text_08C9E5E8, 0x08858870u);
}

// MRaceOperator::clear: under the mutex at a0 + 8, resets the fields of the object a0 points to, its parts, its helper at
// +0x78 and its four 0x188-byte entries.
GT_FUNCTION(0x0885C3C8u, RaceOperator_clear, Word, (Game &game, Ptr<Object_0885C3C8> self)) {
    const Ptr<Object_08ACD7F4_1> mutex = address_of(self->light_mutex);
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, mutex);
        // The object pointer is read again for every store: a store can alias it.
        self->first_owner->entry_count = 0u;
        self->first_owner->f8 = 0u;
        self->first_owner->fC = 1u;
        self->first_owner->f14 = 0u;
        self->first_owner->f16 = 0u;
        self->first_owner->f15 = 0u;
        self->first_owner->f17 = 0u;
        self->first_owner->f18 = 0u;
        self->first_owner->f10 = 0xFFFFFFFFu;
        self->first_owner->f19 = 0u;
        const Ptr<Object_0885C3C8_first_owner> object = self->first_owner;
        object->f2C = 0xFFFFFFFFu;
        object->f28 = 0xFFFFFFFFu;
        const Ptr<Object_0885C3C8_first_owner> first_owner = self->first_owner;
        set_default_2(game, first_owner->handler);
        clear_block(game, self->first_owner->f80);
        func_08893D08(game, self->first_owner->f84);
        reset_record_and_fields(game, self->first_owner->f88);
        const Ptr<Object_0885C3C8_helper> helper = self->first_owner->helper;
        if (helper != 0u) {
            const u32 held = helper->held;
            if (held != 0u) {
                call_virtual(game, held, 0u, {held, helper->f0});
                helper->held = 0u;
                helper->f0 = 0u;
            }
            operator_delete(game, helper);
        }
        self->first_owner->helper = 0u;
        for (u32 offset = 0u; offset != 0x620u; offset += 0x188u) {
            initialize_record(game, self->first_owner->entries + offset);
        }
        u32 address = 0u;
        for (u32 index = 0u; index != 2u; ++index) {
            address = self->first_owner + index * 4u;
            put(game, address + 0x1Cu, 0xFFFFFFFFu);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

// Constructor of the race operator at a0: allocates its 0x138-byte object, four 0x188-byte entries and four parts, then
// clears it with MRaceOperator::clear.
GT_FUNCTION(0x0885C5C0u, construct_race_operator_with_parts, Word, (Game &game, Ptr<Object_0885C3C8> self)) {
    {
        GT_FRAME(0x20u);
        self->f4 = 0u;
        LightMutex_create(game, address_of(self->light_mutex));
        const Ptr<Object_0885C3C8_first_owner> block = static_cast<u32>(operator_new(game, 0x138u));
        self->first_owner = block;
        gt_libc_memset(game, pointer_cast<u8>(block), 0u, 0x138u);
        const Ptr<Object_0885C3C8_first_owner> root = self->first_owner;
        const Ptr<Object_0885C5C0_array> array = static_cast<u32>(operator_new_array(game, 0x628u));
        const Ptr<Object_0885D720> entries = address_of(array->entries);
        array->count = 4u;
        Ptr<Object_0885D720> entry = entries;
        for (s32 left = 4; left != 0; --left) {
            reset_record_pair_entries(game, entry);
            ++entry;
        }
        root->entries = entries;
        self->first_owner->helper = 0u;
        const Ptr<Object_0885C3C8_first_owner> object = self->first_owner;
        const Ptr<Object_08B0980C> manager = func_08B0979C(game);
        const u32 value = func_08B0980C(game, manager);
        object->f8C = value;
        attach_part_019(game.rt, game.ctx, self, 8u, 0x088D65DCu, 0x7Cu);
        attach_part_019(game.rt, game.ctx, self, 8u, 0x08894444u, 0x80u);
        attach_part_019(game.rt, game.ctx, self, 8u, 0x08893F7Cu, 0x84u);
        attach_part_019(game.rt, game.ctx, self, 0x88u, 0x088D441Cu, 0x88u);
        const Ptr<Object_0885C3C8_first_owner> cleared = self->first_owner;
        cleared->f28 = 0xFFFFFFFFu;
        cleared->f2C = 0u;
    }
    return RaceOperator_clear(game, self);
}

// Under the mutex at a0 + 8, adds a record to the table of up to four (a1, a2, the byte object_argument, t0 and t1 describe it) and
// stamps it with the personal id and its index. Returns the index, or -1 when the table is full.
GT_FUNCTION(0x0885CBCCu, add_reservation, Word, (Game &game, Ptr<Object_0885CBCC> self, Ptr<u8> source, u32 parameter, u32 object_argument, Ptr<Object_0881AFA0_1> entries, Ptr<u32> extra)) {
    const u32 flag = object_argument & 0xFFu;
    GT_FRAME(0x30u);
    const u32 mutex = self + 8u;
    gt_libc_page_heap_heap_lock(game, mutex);
    const Ptr<Object_0885CBCC_table> table = self->reservation_table;
    s32 index = signed_of(table->used_count);
    if (index >= 4) {
        index = -1;
    } else {
        const u32 used = static_cast<u32>(index);
        const Ptr<Object_0885D480> record = table->records + used * 392u;
        set_string_or_clear(game, record, source);
        copy_three_char_string(game, address_of(record->parameter_text), parameter);
        fill_entry_record(game, record, flag, entries, extra);
        const u64 id = RaceOperator_personal_id(game, pointer_cast<Object_0885BBD8>(self));
        record->id_low = static_cast<u32>(id);
        record->id_high = static_cast<u32>(id >> 32) | (used << 24);
        self->reservation_table->used_count = used + 1u;
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
    return static_cast<u32>(index);
}

// The spare entry a1 (48 bytes each, from +0xB8) of the record a0, or null when its word at +0x118 + 4 * a1 is -1.
GT_FUNCTION(0x0885DA7Cu, get_spare_driver_parameter, Word, (Game &game, Ptr<Object_0885D4CC> record, u32 index)) {
    const u32 state = record->column_states[index];
    Ptr<Object_0885C1D0_3> entry = 0u;
    if (state != 0xFFFFFFFFu) entry = address_of(record->column_parameters[index]);
    return entry;
}

// Fills the record a0: copies the car parameter a2 (if any) with the target flag target_word, and takes the two entries of the list
// a3 (if any), marking at +0x40 which were taken.
GT_FUNCTION(0x0885DBF4u, fill_entry_record, Void, (Game &game, Ptr<Object_0885D480> record, u32 target_word, Ptr<Object_0881AFA0_1> parameter, Ptr<u32> list)) {
    const u32 target = target_word & 0xFFu;
    GT_FRAME(0x30u);
    record->f16 = 1u;
    if (parameter != 0u) {
        const Ptr<Object_0881AFA0_1> own = address_of(record->parameters);
        CarParameter_deep_copy(game, own, parameter);
        record->f15 = 0u;
        CarParameter_set_target(game, own, target);
        CarParameter_deep_copy(game, address_of(record->parameter_copy), own);
    } else {
        record->f15 = 1u;
    }
    if (list != 0u) {
        for (u32 index = 0u; index != 2u; ++index) {
            const Ptr<Object_0885C1D0_3> item = list[index];
            if (item != 0u && parameter != 0u) {
                assign_from(game, address_of(record->items[index]), item);
                record->f40[index] = 1u;
            } else {
                record->f40[index] = 0u;
            }
            record->f44[index] = 0xFFFFFFFFu;
        }
    }
    record->f24 = 0xFFFFFFFFu;
    record->pending = 0xFFFFFFFFu;
    record->f20 = 0xFFFFFFFFu;
}

// The signed byte at +4 of the data of entry a1 (80 bytes each, from +0x4120 of the block a0 points to); a1 itself when
// that byte is -1.
GT_FUNCTION(0x0885E61Cu, get_mapped_index, Word, (Game &game, Ptr<Object_0885E61C> self, u32 index)) {
    const Ptr<Object_0885E61C_entry> entry = address_of(self->record_table->f4120[index]);
    const Ptr<Object_0885E61C_data> data = entry + entry->data_offset;
    const s32 value = data->mapped_index;
    return value == -1 ? index : static_cast<u32>(value);
}

} // namespace gt::game
