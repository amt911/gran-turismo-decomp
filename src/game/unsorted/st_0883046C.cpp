// Structured rewrites of functions from 0883046C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C88.hpp"
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883046C {

using namespace gt::game::structured;

namespace {

// The script's running context, read through 0x088297A8 into the stack slot `holder` (which is destroyed again).
static u32 script_context_010(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 source) {
    call(rt, ctx, 0x088297A8u, {holder, source});
    const u32 held = word(rt, holder);
    if (held == 0u) call(rt, ctx, guest::null_object_check, {text_08C9A2F8});
    const u32 context = call(rt, ctx, 0x088294D0u, {held});
    call(rt, ctx, guest::holder_destroy, {holder});
    return context;
}

// The object a smart pointer holds, reported through the release-build check when it is null.
static u32 checked_object_010(Runtime &rt, AllegrexContext &ctx, u32 pointer) {
    const u32 object = word(rt, pointer);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08C9A2B4});
    return object;
}

// Assigns the holder in the stack slot `holder` to `destination` (unless they are the same) and destroys the slot.
static void move_holder_010(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 holder) {
    if (destination != holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Drops one use of a reference-counted string given its characters; the shared empty string is left alone.
static void release_string_010(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 header = characters - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    const u32 uses = call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu});
    if (signed_of(uses) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_0883046C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0883046C;

// A boolean from two virtual getters of the object (slots 0xDC and 0xD8), combined with the context by `combine`.
static void combine_getters_010(Game &game, u32 destination, u32 source, s32 count, u32 pointer, u32 combine) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const u32 context = script_context_010(game.rt, game.ctx, frame.at(4u), source);
    const u32 first_object = checked_object_010(game.rt, game.ctx, pointer);
    const u32 first = call_virtual(game, first_object, 0xDCu, {first_object, 0u}).v0;
    const u32 second_object = checked_object_010(game.rt, game.ctx, pointer);
    const u32 second = call_virtual(game, second_object, 0xD8u, {second_object}).v0;
    const u32 result = call_address(game, combine, {context, first, second}).v0;
    adhoc_new_bool_object(game, frame.at(0u), result);
    move_holder_010(game.rt, game.ctx, destination, frame.at(0u));
}

// When count (a2) > 0, calls 0x088DA9E0 with the context's converted value and the virtual +0x3C of the object at a3;
// a result that is not negative is stored in the destination (a0) as an integer object.
GT_FUNCTION(0x0883046Cu, MOrganizer_getGhostSlotID, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const Ptr<Object_0885EDEC> context = script_context_010(game.rt, game.ctx, frame.at(4u), source);
    const Ptr<Object_08865F04_2> converted = func_0885EDEC(game, context);
    const u32 object = checked_object_010(game.rt, game.ctx, pointer);
    const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 result = get_slot_value_or_minus_one(game, converted, value);
    if (signed_of(result) < 0) return;
    adhoc_new_integer_object(game, frame.at(0u), result);
    move_holder_010(game.rt, game.ctx, destination, frame.at(0u));
}

// When count (a2) > 0, takes a 64-bit value from the object at a3 (parsed by 0x08931014 when it is a string, else its
// virtual +0x50), passes it to 0x0885FD54 and stores the boolean answer in the destination (a0).
GT_FUNCTION(0x08830D6Cu, MOrganizer_reloadCourse, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    GuestResult both{};
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const Ptr<Object_0885E9B8> context = script_context_010(game.rt, game.ctx, frame.at(8u), source);
    const u32 probe = checked_object_010(game.rt, game.ctx, pointer);
    const u32 string_class = hString_the_class(game);
    const bool is_string = gt_game_isInstanceOf(game, probe, string_class) != 0u;
    const u32 object = checked_object_010(game.rt, game.ctx, pointer);
    u32 low = 0u;
    u32 high = 0u;
    if (is_string) {
        call_virtual(game, object, 0xCu, {frame.at(0xCu), object});
        const u64 parsed = get_specdb_slot_34_value(game, word(game, frame.at(0xCu)));
        const u32 characters = word(game, frame.at(0xCu));
        low = static_cast<u32>(parsed);
        high = static_cast<u32>(parsed >> 32);
        release_string_010(game.rt, game.ctx, characters, frame.at(0u));
    } else {
        low = (both = call_virtual(game, object, 0x50u, {object})).v0;
        high = both.v1;
    }
    const u32 result = reload_course(game, context, 0u, low, high);
    adhoc_new_bool_object(game, frame.at(4u), result);
    move_holder_010(game.rt, game.ctx, destination, frame.at(4u));
}

// When count (a2) > 0, gets a string from the object at a3 (virtual +0xC), passes it with the context to 0x088DAF90 and
// stores the integer answer in the destination (a0).
GT_FUNCTION(0x088312C0u, MOrganizer_getGadgetIDFromName, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const u32 object = checked_object_010(game.rt, game.ctx, pointer);
    call_virtual(game, object, 0xCu, {frame.at(0xCu), object});
    const Ptr<Object_0881B068> context = script_context_010(game.rt, game.ctx, frame.at(8u), source);
    const Ptr<Object_08865F04_2> target = func_0885EDF8(game, context);
    const u32 result = find_element_index_by_key_2(game, target, word(game, frame.at(0xCu)));
    adhoc_new_integer_object(game, frame.at(4u), result);
    move_holder_010(game.rt, game.ctx, destination, frame.at(4u));
    release_string_010(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(0u));
}

// Makes a temporary at sp+4, fills it from the chain 0x08B0979C / 0x08B0980C / 0x08B08AC0, converts it to an object with
// 0x08848DB8 and assigns that to the destination (a0).
GT_FUNCTION(0x08833454u, MOrganizer_extractRaceParameterFromGameWorld, Void, (Game &game, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08861CB0_1, local_4, 4u);
    Class_08CC36F8_construct(game, &local_4);
    const Ptr<Object_08B0980C> root = func_08B0979C(game);
    const Ptr<Object_08B089DC> node = func_08B0980C(game, root);
    const u32 data = func_08B08AC0(game, node);
    read_header_from_buffer(game, &local_4, data);
    mRaceParameter_new_object_for(game, address_of(local_0), address_of(local_4));
    move_holder_010(game.rt, game.ctx, destination, address_of(local_0));
    release_owned_object(game, &local_4);
}

// When count (a2) > 0, passes the context and the virtual +0xDC and +0xD8 of the object at a3 to 0x08864AC8 and stores
// the boolean answer in the destination (a0).
GT_FUNCTION(0x08833850u, MOrganizer_prepareReplayBuffer, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    combine_getters_010(game, destination, source, count, pointer, 0x08864AC8u);
}

// When count (a2) > 0, passes the context and the virtual +0xDC and +0xD8 of the object at a3 to 0x0885EEC0 and stores
// the boolean answer in the destination (a0).
GT_FUNCTION(0x088339F8u, MOrganizer_beginExternalReplayBuffer, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    combine_getters_010(game, destination, source, count, pointer, 0x0885EEC0u);
}

// With count (a2) > 0 it is a setter: the virtual +0x3C of the object at a3 picks 0x0885EF18 (non-zero) or 0x0885EF0C.
// Otherwise a getter: stores in the destination (a0) an integer object with what 0x0885EEEC reads.
GT_FUNCTION(0x088341ECu, MOrganizer_pauseHandleAvailable, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0885EEEC> context = script_context_010(game.rt, game.ctx, frame.at(4u), source);
    if (count <= 0) {
        const u32 value = get_pause_handle_available(game, context);
        adhoc_new_integer_object(game, frame.at(0u), value);
        move_holder_010(game.rt, game.ctx, destination, frame.at(0u));
        return;
    }
    const u32 object = checked_object_010(game.rt, game.ctx, pointer);
    if (call_virtual(game, object, 0x3Cu, {object}).v0 != 0u) {
        func_0885EF18(game, context);
    } else {
        func_0885EF0C(game, context);
    }
}

// When count (a2) > 0, hands the string made from the first argument of the list (a3) to 0x088350E4 of the current
// record; when there is a second one of the class 0x088292D0 gives, it is assigned to the record's +0x7C.
GT_FUNCTION(0x088355B4u, set_name_and_organizer, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_088355B4_3> list)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (count <= 0) return;
    mRaceFadeActor_holder_from_2(game, address_of(local_0), source);
    mWidget_holder_from(game, address_of(local_4), address_of(list->f0));
    const Ptr<mRaceFadeActor> record = local_0;
    u32 name = local_4;
    if (record == 0u) {
        gt_core_null_object_check(game);
        name = local_4;
    }
    func_088350E4(game, record, name);
    if (count >= 2) {
        const u32 second = list->f4.f0;
        if (second == 0u) gt_core_null_object_check(game);
        const u32 wanted_class = mOrganizer_the_class(game);
        if (gt_game_isInstanceOf(game, second, wanted_class) != 0u) {
            mOrganizer_holder_from(game, &local_8, address_of(list->f4));
            const u32 current = local_0;
            if (current == 0u) gt_core_null_object_check(game);
            move_holder_010(game.rt, game.ctx, current + 0x7Cu, address_of(local_8));
        }
    }
    gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// Sets up the object (a0): passes a temporary string to its virtual +0x108, replaces the weak reference at +0x38 and
// registers its handlers and two attribute pairs of member-function descriptors.
GT_FUNCTION(0x088357A0u, mRaceFadeActor_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, frame.at(4u), text_08C9B5DC, frame.at(1u));
    call_address(game, method, {object, frame.at(4u)});
    release_string_010(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));

    const Ptr<Object_08808D54> found = mActor_the_class(game);
    if (found != 0u) gt_core_object_retain_weak(game, found);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, found);

    register_method_by_symbol(game, object, &g_method_symbol, 0x08835760u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x088355B4u);

    const u32 first_low = method_08C880D4[0u];
    const u32 first_high = g_08C880D8;
    const u32 second_low = method_08C880CC[0u];
    const u32 second_high = g_08C880D0;
    put(game, frame.at(0x20u), first_low);
    put(game, frame.at(0x24u), first_high);
    local_18[0] = second_low;
    local_18[1] = second_high;
    register_paired_member_2(game, object, text_08C9B5EC, frame.at(0x20u), address_of(local_18[0]));

    const u32 third_low = method_08C880C4[0u];
    const u32 third_high = g_08C880C8;
    const u32 fourth_low = method_08C880BC[0u];
    const u32 fourth_high = g_08C880C0;
    local_10[0] = third_low;
    local_10[1] = third_high;
    local_8[0] = fourth_low;
    local_8[1] = fourth_high;
    return register_paired_member(game, object, text_08C9B5F4, address_of(local_10[0]), address_of(local_8[0]));
}

} // namespace gt::game

