// Functions that share the helpers of this file.
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08BA.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

void static_zero3(Game &game, u32 guard, u32 object) {
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) != 0u) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    put(game, object, 0u);
    cxa_guard_release(game, guard);
}

u32 member_function(Game &game, u32 &object, u32 function, u32 adjustment) {
    object += static_cast<u32>(signed_of(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) return word(game, word(game, object) + function);
    return function;
}

// The shared body of Class_08CCE2E8_forward_as_string / Class_08CD02C0_forward_as_string (self, objects, value): p = the member function (self->+0x14,
// self->+0x18) called on objects->+0; then the member function (self->+0x24, self->+0x28) is called on p with a string
// built from value by get_string_value in the frame, which is released after.
void forward_as_string(Game &game, u32 self, u32 objects, u32 value) {
    const u32 object = word(game, objects);
    GT_FRAME(0x30u);
    u32 first = object;
    const u32 getter = member_function(game, first, word(game, self + 0x14u), word(game, self + 0x18u));
    const u32 part = call_pointer(game, getter, {first, object, word(game, self + 0x14u), word(game, self + 0x18u)}).v0;
    u32 second = part;
    const u32 setter = member_function(game, second, word(game, self + 0x24u), word(game, self + 0x28u));
    const u32 text = frame.at(4u);
    get_string_value(game, text, value);
    call_address(game, setter, {second, text});
    release_string(game, text, &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
}

// The shared body of a script property of the object func_08846E50(w) finds, w being the word of the value object
// mRaceParameter_holder_from fills (gt_core_null_object_check(0x08C9CBBC) when 0; destroyed after). With count > 0 the setter gets holder->+0's
// virtual slot 0x3C (gt_core_null_object_check(0x08C9CB80) when that object is 0), as 0/1 when `as_flag`; otherwise
// adhoc_new_integer_object(temp, getter(object)) builds a value object that goes to target.
u32 script_property(Game &game, u32 target, u32 source_holder, u32 count, u32 holder, u32 setter, bool as_flag, u32 getter) {
    const bool set = signed_of(count) > 0;
    GT_FRAME(0x30u);
    const u32 source = frame.at(set ? 8u : 4u);
    mRaceParameter_holder_from(game, source, source_holder);
    const u32 value = word(game, source);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 object = func_08846E50(game, value);
    gt_core_holder_destroy(game, source);
    if (set) {
        const u32 argument = word(game, holder);
        if (argument == 0u) gt_core_null_object_check(game);
        const u32 slot = call_virtual(game, argument, 0x3Cu, {argument}).v0;
        return call_address(game, setter, {object, as_flag ? (slot != 0u ? 1u : 0u) : slot}).v0;
    }
    const u32 temporary = frame.at(0u);
    adhoc_new_integer_object(game, temporary, call_address(game, getter, {object}).v0);
    {
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// The shared body of mGraphFace_head_image_path / mGraphFace_tail_image_path (target, source_holder, count, holder), a script property of the record r, the
// word of the value object mGraphFace_holder_from fills (gt_core_null_object_check(0x08CA7EB4) when 0): with count > 0 `setter`(r, &string),
// the string filled by holder->+0's virtual slot 0xC (gt_core_null_object_check(0x08CA7E0C) first when that object is 0) and released
// after; otherwise StringObject_make(temp, `getter`(r)) builds a value object that goes to target.
u32 record_string_property(Game &game, u32 target, u32 source_holder, u32 count, u32 holder, u32 getter, u32 setter) {
    u32 answer = 0u;
    u32 vtable = 0u;
    GT_FRAME(0x40u);
    if (signed_of(count) <= 0) {
        GT_LOCAL(u32, source, 0xCu);
        GT_LOCAL(u32, temporary, 0x10u);
        mGraphFace_holder_from(game, address_of(source), source_holder);
        const u32 record = source;
        if (record == 0u) gt_core_null_object_check(game);
        StringObject_make(game, &temporary, call_address(game, getter, {record}).v0);
        {
            if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
            gt_core_holder_destroy(game, &temporary);
        }
        return gt_core_holder_destroy(game, &source);
    }
    GT_LOCAL(u32, source, 8u);
    const u32 text = frame.at(4u);
    mGraphFace_holder_from(game, address_of(source), source_holder);
    const u32 record = source;
    if (record == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    vtable = word(game, object);
    answer = word(game, vtable + 0xCu);
    call_pointer(game, answer, {text, object});
    call_address(game, setter, {record, text});
    release_string(game, text, &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
    return gt_core_holder_destroy(game, &source);
}

} // namespace

// MGadgetCondition_getGadgetDBIDFromName(target, source_object, count, holder): nothing when count <= 0. Otherwise r = func_08844634(w) for the word w of the
// value object mGadgetCondition_holder_from fills (gt_core_null_object_check(0x08C9C948) when 0; destroyed after); holder->+0's virtual slot 0xC
// (gt_core_null_object_check(0x08C9C908) first when that object is 0) fills a string, and adhoc_new_integer_object(temp, find_gadget_id_by_name(r, the
// string's characters)) builds a value object that goes to target; the string is released last.
GT_FUNCTION(0x088451C0u, MGadgetCondition_getGadgetDBIDFromName, Void, (Game &game, u32 target, u32 source_object, u32 count, Ptr<Object_088451C0_3> holder)) {
    if (signed_of(count) <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, temporary, 4u);
    GT_LOCAL(u32, source, 8u);
    const u32 text = frame.at(0xCu);
    mGadgetCondition_holder_from(game, &source, source_object);
    const Ptr<Object_08844634> value = source;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 found = func_08844634(game, value);
    gt_core_holder_destroy(game, &source);
    const Ptr<Object_088451C0_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 loaded = object->gadget_db_id;
    const u32 answer = word(game, loaded + 0xCu);
    call_pointer(game, answer, {text, object});
    const u32 index = find_gadget_id_by_name(game, found, word(game, text));
    adhoc_new_integer_object(game, address_of(temporary), index);
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
    release_string(game, text, &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
}

// MRaceParameter_course_layout_no(target, source_holder, count, holder): script_property with RaceParameter_set_course_layout_no / RaceParameter_course_layout_no.
GT_FUNCTION(0x08849D4Cu, MRaceParameter_course_layout_no, Word, (Game &game, u32 target, u32 source_holder, u32 count, u32 holder)) {
    return script_property(game, target, source_holder, count, holder, 0x088D4C78u, false, 0x088D4C6Cu);
}

// MRaceParameter_grid_sort_type(target, source_holder, count, holder): script_property with RaceParameter_set_grid_sort_type / RaceParameter_grid_sort_type.
GT_FUNCTION(0x0884A29Cu, MRaceParameter_grid_sort_type, Word, (Game &game, u32 target, u32 source_holder, u32 count, u32 holder)) {
    return script_property(game, target, source_holder, count, holder, 0x088D4CD0u, false, 0x088D4CDCu);
}

// MRaceParameter_online_on(target, source_holder, count, holder): script_property with RaceParameter_set_online_on (a 0/1 flag) / RaceParameter_online_on.
GT_FUNCTION(0x0884A3ACu, MRaceParameter_online_on, Word, (Game &game, u32 target, u32 source_holder, u32 count, u32 holder)) {
    return script_property(game, target, source_holder, count, holder, 0x088D4CACu, true, 0x088D4C9Cu);
}

// mGraphFace_head_image_path(target, source_holder, count, holder): record_string_property with func_089EDABC / refresh_path_holder_from_string.
GT_FUNCTION(0x089EFF1Cu, mGraphFace_head_image_path, Word, (Game &game, u32 target, u32 source_holder, u32 count, u32 holder)) {
    return record_string_property(game, target, source_holder, count, holder, 0x089EDABCu, 0x089EFEB4u);
}

// mGraphFace_tail_image_path(target, source_holder, count, holder): record_string_property with func_089EDAC4 / func_089F0054.
GT_FUNCTION(0x089F00BCu, mGraphFace_tail_image_path, Word, (Game &game, u32 target, u32 source_holder, u32 count, u32 holder)) {
    return record_string_property(game, target, source_holder, count, holder, 0x089EDAC4u, 0x089F0054u);
}

// MAX_LAPTIME1000_GetRaceTimeString(target, count, holder): nothing when count <= 0. A time in milliseconds -- holder->+0's virtual slot 0x40
// when gt_game_isInstanceOf(o, hLong_the_class()) says the object is of that kind, else its slot 0x3C (gt_core_null_object_check(0x08CAA480)
// for a null object) -- is formatted by format_time into a 0x80-byte frame buffer; StringObject_make(temp, &string) of that
// text builds a value object that goes to target; the string is released last.
GT_FUNCTION(0x08A1FE40u, MAX_LAPTIME1000_GetRaceTimeString, Void, (Game &game, u32 target, u32 count, Ptr<Object_08A1FE40_2> holder)) {
    if (signed_of(count) <= 0) return;
    GT_FRAME(0xA0u);
    const u32 first = holder->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 kind = hLong_the_class(game);
    const u32 matches = gt_game_isInstanceOf(game, first, kind);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 time = call_virtual(game, object, matches != 0u ? 0x40u : 0x3Cu, {object}).v0;
    GT_LOCAL(u8, buffer, 0xCu);
    format_time(game, time, &buffer, 0x80u);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    GT_LOCAL(u32, temporary, 8u);
    String_from_text(game, &text, &buffer, frame.at(1u));
    StringObject_make(game, &temporary, pointer_cast<u32>(&text));
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
      // lui/addiu before the empty-string test
    release_string(game, address_of(text), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
}

// MProductInformation_GetPDIVersion(target): a name chosen by get_product_version() (asked again for each test, compared by gt_libc_strcmp):
// 0x08CAB8BC for 0x08CAB898 or 0x08CAB89C, 0x08CAB8C4 for 0x08CAB8A0, otherwise get_fallback_pdi_version_string(); a string built from it
// (String_from_text) gives StringObject_make(temp, &string), a value object that goes to target; the string is released last.
GT_FUNCTION(0x08A28884u, MProductInformation_GetPDIVersion, Void, (Game &game, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    GT_LOCAL(u32, temporary, 8u);
    const auto is = [&](Ptr<u8> name) {
        const Ptr<u8> current = get_product_version(game);
        return gt_libc_strcmp(game, current, name) == 0u;
    };
    u32 name;
    if (is(text_08CAB898) || is(text_08CAB89C)) name = text_08CAB8BC;
    else if (is(text_08CAB8A0)) name = text_08CAB8C4;
    else name = get_fallback_pdi_version_string(game);
    String_from_text(game, &text, name, frame.at(1u));
    StringObject_make(game, &temporary, pointer_cast<u32>(&text));
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
      // lui/addiu before the empty-string test
    release_string(game, address_of(text), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
}

// hObject_to_string(result, object) -> result: a string built at frame +4 (func_08AAB5DC) from the text 0x08CB0EC8, the name
// func_08A7BDB0(object's virtual slot 0x24), 0x08CB0ECC, object formatted by append_formatted_value_2 and 0x08CB0ED0 (appends by
// append_c_string_3) is copied into result by String_copy(result, func_08AAB540(&string)), then released.
GT_FUNCTION(0x08A78490u, hObject_to_string, Word, (Game &game, Ptr<Object_08A54104_1> result, Ptr<Object_08A54104_1> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    func_08AAB5DC(game, &text);
    const u32 built = append_c_string_3(game, address_of(text), table_hobject_local_text);
    const u32 kind = call_virtual(game, object, 0x24u, {object}).v0;
    const u32 name = func_08A7BDB0(game, kind);
    u32 chain = append_c_string_3(game, built, name);
    chain = append_c_string_3(game, chain, text_08CB0ECC);
    chain = append_formatted_value_2(game, chain, object);
    append_c_string_3(game, chain, table_hobject_chain_text);
    const Ptr<u32> characters = func_08AAB540(game, &text);
    String_copy(game, pointer_cast<Object_08B88F44>(result), characters);
    release_string(game, address_of(text), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
    return result;
}

// func_08BA0D34(holder) -> holder->+0 + 4 when the type tag of holder->+0 (its virtual slot 8, or the static 0x08D75878
// when it is null) is the static tag 0x08D7583C; otherwise 0 (also for a null holder).
GT_FUNCTION(0x08BA0D34u, func_08BA0D34, Word, (Game &game, Ptr<Object_08BA0D34> holder)) {
    if (holder == 0u) {
        return 0u;
    }
    GT_FRAME(0x20u);
    const u32 object = holder->f0;
    u32 tag;
    if (object != 0u) {
        tag = call_virtual(game, object, 8u, {object}).v0;
    } else {
        static_zero3(game, &g_08D75290, &g_08D75878);
        tag = &g_08D75878;
    }
    static_zero3(game, &g_08D757C0, &g_08D7583C);
    return tag == &g_08D7583C ? holder->f0 + 4u : 0u;
}

// Class_08CCE2E8_forward_as_string(self, objects, value): forward_as_string.
GT_FUNCTION(0x08BF2D6Cu, Class_08CCE2E8_forward_as_string, Void, (Game &game, Ptr<Object_08BF2D6C> self, u32 a1, u32 value)) {
    forward_as_string(game, self, a1, value);
}

// Class_08CD02C0_forward_as_string(self, objects, value): forward_as_string (a second copy of the same code).
GT_FUNCTION(0x08C158D8u, Class_08CD02C0_forward_as_string, Void, (Game &game, Ptr<Object_08BF2D6C> self, u32 a1, u32 value)) {
    forward_as_string(game, self, a1, value);
}

} // namespace gt::game
