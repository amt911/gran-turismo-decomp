// Structured rewrites of functions from 0880BA98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880BA98 {

using namespace gt::game::structured;

namespace {

// The one-time set-up of a static holder: when the guard byte is clear and the guard is acquired, the holder gets its
// vtable and the guard is released. v0 is left as the original leaves it; `refused` is v0 when the guard is not acquired.
static void init_static_holder_301(Game &game, u32 guard, u32 holder, u32 vtable, u32 refused) {
    if (s8_at(game, guard) != 0) {
        low_word_before(game, 0x08D70000u);
    } else if (call_address(game, 0x08B6441Cu, {guard}).v0 != 0u) {
        put(game, holder, vtable);
        low_word_before(game, vtable);
        cxa_guard_release(game, guard);
    } else {
        low_word_before(game, refused);
    }
}

} // namespace

} // namespace st_0880BA98
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0880BA98;

// Under the lock of `self`: passes `value` to 0x0886978C for the member at +0x30.
GT_FUNCTION(0x0880BA98u, set_named_object_enabled_2, Void, (Game &game, Ptr<Object_0880BA98> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self);
        set_named_object_enabled(game, address_of(self->named_object), value);
    }
    gt_libc_page_heap_heap_unlock(game, self);
}

// Under the lock of `self`: calls 0x08869BB4 on the member at +0x30 with the words at the two slots and the float scale.
GT_FUNCTION(0x0880BAD8u, set_entity_rotation_locked, Void, (Game &game, Ptr<Object_0880BAD8> self, Ptr<Object_0880BAD8_1> first_slot, Ptr<Object_0880BAD8_2> second_slot, float scale)) {
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, self);
        set_entry_rotation_by_key(game, address_of(self->entry), first_slot->first_key, second_slot->second_key, scale);
    }
    gt_libc_page_heap_heap_unlock(game, self);
}

// Under the lock of `self`: calls 0x08869B28 on the member at +0x30 with the words at the two slots and the float angle.
GT_FUNCTION(0x0880BB94u, set_part_angle_locked, Void, (Game &game, Ptr<Object_0880BB94> self, Ptr<Object_0880BB94_1> first_slot, Ptr<Object_0880BB94_2> second_slot, float angle)) {
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, self);
        set_part_angle(game, address_of(self->part), first_slot->first_key, second_slot->second_key, angle);
    }
    gt_libc_page_heap_heap_unlock(game, self);
}

// Binds `self` to `source`: sets up the members at +0x28 and +0x30, records the source at +0x204 and resets +0x200.
GT_FUNCTION(0x0880BFC8u, construct_with_source_2, Word, (Game &game, Ptr<Object_0880BFC8> self, u32 source)) {
    {
        GT_FRAME(0x10u);
        LightMutex_create(game, address_of(self->light_mutex));
        const Ptr<Object_0880BEB0_1> value = resolve_cached_live_target(game, source);
        func_0880BEC4(game, self + 0x28u, value);
        func_08869988(game, self + 0x30u);
        self->source = source;
        self->f200 = 0u;
    }
    return Holder_make_empty(game, self + 0x208u);
}

// Looks up `text` (a leading '/' skipped) from the object at self+4, copies the found data to `out`, at most `limit`
// bytes when `limit` is not negative, and returns the number of bytes copied.
GT_FUNCTION(0x0880D054u, Class_08CBCD10_copy_entry_data_by_path, Word, (Game &game, Ptr<Object_0880B5D8> self, Ptr<s8> text, Ptr<Object_0880D054_2> out, u32 limit)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_2, 2u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 skip = *text == '/' ? 1u : 0u;
    const Ptr<Object_0880BEB0_1> base = self->target;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), text + skip, frame.at(1u));
    const Ptr<u8> data = lookup_unit_entry_by_key(game, base, &local_4, &local_2, &local_8);

    // Releases the temporary string: its header is 0xC below the characters, the use count 4 below; the empty one is static.
    const u32 characters = local_4;
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }

    u32 size = local_8;
    if (signed_of(limit) >= 0 && limit < size) {
        size = limit;
        local_8 = size;
    }
    gt_libc_memcpy(game, out, data, size);
    if (local_2 != 0u) gt_libc_free(game, data);
    return local_8;
}

// When `count` is positive: gets a temporary owner handle from 0x0880F0C0, asks the object at *slot (virtual +0x3C) for a
// value, stores it at +0x290 of the owner's member at +0xE8 and destroys the handle.
GT_FUNCTION(0x0880F1F4u, mRaceDisplayFace_setRemainMaxTime, Void, (Game &game, u32, u32 first, s32 count, Ptr<Object_0880F1F4_3> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0880F0C0, local_0, 0u);
    if (count <= 0) return;
    mRaceDisplayFace_holder_from_2(game, &local_0, first);
    const Ptr<Object_0880F1F4_owner> owner = local_0.f0;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = slot->f0;
    const Ptr<Object_0880F1F4_target> target = owner->target;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x3Cu, {object}).v0;
    target->remain_max_time = result;
    gt_core_holder_destroy(game, &local_0.f0);
}

// Destructor step of a node: restores its two vtables, destroys the object held at +0xE8/+0xEC and goes on in 0x0896BC0C.
GT_FUNCTION(0x0880F5C8u, mRaceDisplayFace_destroy, Word, (Game &game, Ptr<mRaceDisplayFace> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mRaceDisplayFace;
        self->second_method_table = methods_08CB99E0;
        const u32 holder = self->holder;
        if (holder != 0u) {
            call_virtual(game, holder, 0u, {holder, self->state});
            self->holder = 0u;
            self->state = 0u;
        }
    }
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

// Constructor of the node at `self`: sets its vtables, creates and initialises its 0x2E0-byte state (+0xE8) and points
// +0xEC at the static holder of that state.
GT_FUNCTION(0x0880FCD8u, mRaceDisplayFace_construct, Void, (Game &game, Ptr<mRaceDisplayFace> self)) {
    GT_FRAME(0x10u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mRaceDisplayFace;
    self->second_method_table = methods_08CB99E0;
    const Ptr<Object_0880FCD8_state> state = static_cast<u32>(operator_new(game, 0x2E0u));
    state->f0 = 0u;
    state->f4 = 0u;
    state->f8 = 0u;
    state->f9 = 0u;
    state->f10 = 0u;
    state->f238 = 0u;
    state->f234 = 0u;
    state->f230 = 0u;
    state->f244 = 0u;
    state->f240 = 0u;
    state->f26C = 0xFFFFFFFFu;
    state->f290 = 0x005B8D7Fu;
    state->f2CA = 4u;
    state->f2D4 = 1.0f;
    state->f23C = 0u;
    state->f270 = 0u;
    state->f274 = 0u;
    state->f278 = 0u;
    state->f294 = 0u;
    state->f2C8 = 0u;
    Holder_make_empty(game, state + 0x2D8u);
    self->state = state;
    init_static_holder_301(game, &g_race_display_face_is_ready, &g_race_display_face_methods, methods_08CBCFE8, 0u);
    self->holder = &g_race_display_face_methods;
}

// Packs the arguments (registers and four stack words) into a 0x20-byte record and hands it to 0x08818168.
GT_FUNCTION(0x08818210u, append_run_course_event, Void, (Game &game, Ptr<Object_08818210> self, u32 first, u32 second, u32, u32 flag, u32 extra, u32 last)) {
    Frame frame(game, 0xB0u);
    const u32 record = frame.at(0u);
    put8(game, record + 4u, 3u);
    const u32 stack_kind = word(game, frame.at(0xB0u));
    const u32 stack_value = u8_at(game, frame.at(0xB4u));
    const u32 stack_flag = u8_at(game, frame.at(0xB8u));
    put8(game, record + 5u, stack_kind);
    const u32 stack_word = word(game, frame.at(0xBCu));
    put(game, record, first);
    put(game, record + 8u, stack_value);
    put8(game, record + 0xCu, stack_flag);
    put(game, record + 0x10u, second);
    put8(game, record + 0x14u, flag);
    put(game, record + 0x18u, last);
    put(game, record + 0x1Cu, stack_word);
    append_record_to_ring(game, pointer_cast<Object_08818168>(self), record);
}

// When `count` is at least 4: looks up a node for `key`, gets the values of the four objects listed at `parts` (the third
// is optional) and passes them all with the node's record to 0x08818264.
GT_FUNCTION(0x0881829Cu, MCalendar_putRunLicenseEvent, Void, (Game &game, u32, u32 key, s32 count, Ptr<Object_0881829C_3> parts)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (count < 4) return;
    mCalendar_holder_from(game, &local_0, key);
    const u32 node = local_0;
    if (node == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08818264> record = func_08817A54(game, node);
    gt_core_holder_destroy(game, &local_0);

    const u32 first_part = parts->first_part;
    if (first_part == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, first_part, 0x44u, {first_part}).v0;

    const u32 second_part = parts->second_part;
    if (second_part == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, second_part, 0x44u, {second_part}).v0;

    const u32 optional_part = parts->optional_part;
    u32 optional = 0u;
    if (optional_part != 0u) optional = call_virtual(game, optional_part, 0x44u, {optional_part}).v0;

    const u32 last_part = parts->last_part;
    if (last_part == 0u) gt_core_null_object_check(game);
    const u32 last = call_virtual(game, last_part, 0x3Cu, {last_part}).v0;

    append_run_license_event(game, record, record->f0, first, second, optional, last);
}

} // namespace gt::game
