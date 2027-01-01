// Structured rewrites of functions from 08A32A14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A32A14 {

using namespace gt::game::structured;

namespace {

// Releases the string held at text_slot: the header is 0xC bytes before the characters, and unless it is the shared empty one
// its count (data - 4) drops by one; with none left, the header is freed.
static void release_text_363(Runtime &rt, AllegrexContext &ctx, u32 text_slot, u32 scratch) {
    const u32 data = word(rt, text_slot);
    const u32 header = data - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Replaces the weakly counted handle at object + 0x38 with a new one from 0x08A76A94, retaining the new and releasing the old.
static void install_handle_363(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);
}

} // namespace

} // namespace st_08A32A14
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A32A14;

// Clears the head of the object and the three words at +0x408, then continues in 0x08C1ABE0(object + 0x408, 0, argument 1).
GT_FUNCTION(0x08A32A14u, construct_mxml_member, Word, (Game &game, Ptr<Object_08A32A14> object, Ptr<u32> value)) {
    const Ptr<Object_08C1ABE0> member = address_of(object->member);
    member->begin = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    member->end = 0u;
    member->capacity = 0u;
    return insert_holder_into_vector(game, member, 0u, value);
}

// Clears the head of the object and the three words at +0x408, then continues in 0x08C1ABE0(object + 0x408, 0, argument 1).
GT_FUNCTION(0x08A32BC8u, func_08A32BC8, Word, (Game &game, Ptr<Object_08A32BC8> object, Ptr<u32> value)) {
    const Ptr<Object_08C1ABE0> member = address_of(object->member);
    member->begin = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    member->end = 0u;
    member->capacity = 0u;
    return insert_holder_into_vector(game, member, 0u, value);
}

// Stores the seven fields of the record.
GT_FUNCTION(0x08A33410u, set_date_time_fields, Void, (Game &game, Ptr<Object_08A33410> record, u32 field_14, u32 field_16, u32 field_17, u32 field_18, u32 field_19, u32 field_1a, u32 field_1c)) {
    record->millisecond = field_1c;
    record->f14 = field_14;
    record->f16 = field_16;
    record->day = field_17;
    record->hour = field_18;
    record->minute = field_19;
    record->f1A = field_1a;
}

// Copies the seven fields of the record into the out pointers.
GT_FUNCTION(0x08A33430u, get_date_time_fields, Word, (Game &game, Ptr<Object_08A33430> record, Ptr<u32> out_14, Ptr<u32> out_16, Ptr<u32> out_17, Ptr<u32> out_18, Ptr<u32> out_19, Ptr<u32> out_1a, Ptr<Object_08A33430_7> out_1c)) {
    *out_14 = static_cast<u32>(record->year);
    *out_16 = record->month;
    *out_17 = record->day;
    *out_18 = record->hour;
    *out_19 = record->minute;
    *out_1a = record->f1A;
    const u32 field_1c = record->millisecond;
    out_1c->millisecond = field_1c;
    return field_1c;
}

// Builds a new 0x24-byte object, wraps it in a temporary smart pointer and assigns that to the holder in argument 0.
GT_FUNCTION(0x08A34788u, create_new_thread, Word, (Game &game, u32 holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    const Ptr<Object_08A34280> object = allocate_memory(game, 0x24u, 4u);
    mThread_construct(game, object);
    local_0 = object;
    Holder_copy(game, &temporary, address_of(local_0));
    if (holder != address_of(temporary)) gt_core_holder_reset(game, holder, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Sets up the object in argument 0: passes a text to its virtual +0x108, installs a new handle at +0x38 and registers its handlers.
GT_FUNCTION(0x08A34BACu, mThread_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    const Ptr<Object_0880FA20_table> table = object->method_table;
    const u32 set_text = table->registration_method;
    String_from_text(game, &text, text_08CACE80, frame.at(1u));
    call_address(game, set_text, {object, address_of(text)});
    release_text_363(game.rt, game.ctx, address_of(text), frame.at(0u));
    install_handle_363(game.rt, game.ctx, object);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A34788u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A3449Cu);
    register_native_method(game, object, text_08CACE88, 0x08A34450u);
    register_native_method(game, object, text_08CACE90, 0x08A34404u);
    register_attribute(game, object, text_08CACE98, 0x08A347FCu, 0x08A347FCu);
    register_attribute(game, object, text_08CACEA0, 0x08A348C0u, 0x08A348C0u);
    return register_attribute(game, object, text_08CACEAC, 0x08A349BCu, 0x08A349BCu);
}

// When the name in argument 1 differs from the string at 0x08CACEF4, forwards it and float argument 0 to the object at owner + 0x1C.
GT_FUNCTION(0x08A34FB8u, fade_in_music, Void, (Game &game, Ptr<Object_08A34FB8> owner, Ptr<u8> name, float amount)) {
    Ptr<Object_08A3A3E4> object = 0u;
    {
        GT_FRAME(0x20u);
        if (gt_libc_strcmp(game, name, text_08CACEF4) == 0u) return;
        object = owner->f1C;
        if (object == 0u) gt_core_null_object_check(game);
    }
    start_named_playback_with_float(game, object, name, amount);
}

// Continues in 0x08A3A6FC with the object at argument 0 + 0x18.
GT_FUNCTION(0x08A3533Cu, unload_stream, Void, (Game &game, Ptr<Object_08A3533C> self)) {
    Ptr<mMusic> object = 0u;
    {
        GT_FRAME(0x10u);
        object = self->music;
        if (object == 0u) gt_core_null_object_check(game);
    }
    unload_source(game, object);
}

// Constructor of the object in argument 0: base part, table 0x08CCE588, two members at +0x14 / +0x18, one at +0x1C, then 0 and 1.0.
GT_FUNCTION(0x08A35594u, mSound_construct, Void, (Game &game, Ptr<mSound> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    const Ptr<u32> first_member = address_of(object->f14);
    object->method_table = methods_of_mSound;
    mMusic_new_object(game, first_member);
    mMusic_new_object(game, object + 0x18u);
    func_08A3A91C(game, object + 0x1Cu, first_member);
    put_float(game, object + 0x24u, 1.0f);
    put(game, object + 0x20u, 0u);
}

// Only when argument 2 is 1: asks the object at *argument 3 (virtual +0x30) for a byte and hands it to a new object made from argument 1.
GT_FUNCTION(0x08A356E0u, MSound_pauseStream, Word, (Game &game, u32, u32 source, u32 argument_count, Ptr<Object_08A356E0_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (argument_count != 1u) return 1u;
    const u32 provider = object->provider;
    if (provider == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, provider, 0x30u, {provider}).v0 & 0xFFu;
    mSound_holder_from_2(game, &local_0, source);
    const u32 created = local_0;
    if (created == 0u) gt_core_null_object_check(game);
    set_stream_paused(game, created, value);
    return gt_core_holder_destroy(game, &local_0);
}

// Continues in 0x08B48A74(object + 0x14, *argument 1, 0, -1).
GT_FUNCTION(0x08A36E44u, func_08A36E44, Void, (Game &game, Ptr<Object_08A36E44> scoped, Ptr<Object_08A36E44_1> object)) {
    load_file_into_buffer_2(game, address_of(scoped->file_buffer), object->string, 0u, 0xFFFFFFFFu);
}

// Sets up the object in argument 0: passes a text to its virtual +0x108, installs a new handle at +0x38 and registers its handlers.
GT_FUNCTION(0x08A37258u, mRText_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    const Ptr<Object_0880FA20_table> table = object->method_table;
    const u32 set_text = table->registration_method;
    String_from_text(game, &text, text_08CAD0CC, frame.at(1u));
    call_address(game, set_text, {object, address_of(text)});
    release_text_363(game.rt, game.ctx, address_of(text), frame.at(0u));
    install_handle_363(game.rt, game.ctx, object);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A370FCu);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A36DD8u);
    register_native_method(game, object, text_08CAD100, 0x08A37510u);
    register_native_method(game, object, text_08CAD108, 0x08A37010u);
    return register_native_method(game, object, text_08CAD110, 0x08A373A4u);
}

} // namespace gt::game
