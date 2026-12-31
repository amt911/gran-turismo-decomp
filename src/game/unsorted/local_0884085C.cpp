// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/0884.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Gives the temporary holder's object to target (unless they are the same) and destroys the temporary.
void keep_temporary(Game &game, u32 target, u32 temporary) {
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    gt_core_holder_destroy(game, temporary);
}
// Drops one reference of the string at slot; the shared empty string is left alone.
void release_string(Game &game, u32 slot) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}
// The object a holder points to; a null one is reported first.
u32 checked_object(Game &game, u32 holder) {
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

} // namespace

// Nothing when count < 2. The name is the string of args[0], the value is read from args[1] (as 64 bits when it is of one of two
// kinds); a new value object made from the lookup goes to target.
GT_FUNCTION(0x0884085Cu, MSpecDB_checkGenericFlag, Void, (Game &game, u32 target, u32 count, Ptr<Object_0884085C_2> args)) {
    if (static_cast<s32>(count) < 2) return;
    GT_FRAME(0x30u);
    const u32 text = frame.at(8u);
    u32 object = checked_object(game, args);
    call_virtual(game, object, 0xCu, {text, object});
    object = checked_object(game, args + 4u);
    bool wide = gt_game_isInstanceOf(game, object, hULong_the_class(game)) != 0u;
    if (!wide) {
        object = checked_object(game, args + 4u);
        wide = gt_game_isInstanceOf(game, object, hLong_the_class(game)) != 0u;
    }
    object = args->f4;
    const Ptr<u8> characters = word(game, text);
    if (object == 0u) gt_core_null_object_check(game);
    u32 value;
    if (wide) {
        const GuestResult number = call_virtual(game, object, 0x50u, {object});
        value = is_record_flag_set(game, characters, number.a1, number.v0, number.v1);
    } else {
        value = is_named_flag_set(game, characters, call_virtual(game, object, 0x3Cu, {object}).v0);
    }
    GT_LOCAL(u32, temporary, 4u);
    adhoc_new_bool_object(game, address_of(temporary), value);
    keep_temporary(game, target, address_of(temporary));
    release_string(game, text);
}

// A script property of an object named by source. With count > 0 the value in holder is set (a string or a 64-bit number);
// otherwise the property is read into a new value object that goes to target.
GT_FUNCTION(0x08849B8Cu, mRaceParameter_course_code, Void, (Game &game, u32 target, u32 source, u32 count, u32 holder)) {
    const bool set = static_cast<s32>(count) > 0;
    GT_FRAME(0x40u);
    const u32 slot = frame.at(set ? 0xCu : 8u);
    mRaceParameter_holder_from(game, slot, source);
    const u32 value = word(game, slot);
    if (value == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08861CB0_1> object = func_08846E50(game, value);
    gt_core_holder_destroy(game, slot);
    if (!set) {
        const u64 number = get_course_code(game, object);
        GT_LOCAL(u32, temporary, 4u);
        adhoc_new_long_object(game, &temporary, 0u, static_cast<u32>(number), static_cast<u32>(number >> 32));
        keep_temporary(game, target, address_of(temporary));
        return;
    }
    u32 argument = checked_object(game, holder);
    const u32 kind = hString_the_class(game);
    const bool text = gt_game_isInstanceOf(game, argument, kind) != 0u;
    argument = checked_object(game, holder);
    if (text) {
        const u32 string = frame.at(0x10u);
        call_virtual(game, argument, 0xCu, {string, argument});
        set_course_code_from_string(game, object, word(game, string));
        release_string(game, string);
        return;
    }
    const GuestResult number = call_virtual(game, argument, 0x50u, {argument});
    set_course_code(game, object, number.a1, number.v0, number.v1, 0u);
}

} // namespace gt::game
