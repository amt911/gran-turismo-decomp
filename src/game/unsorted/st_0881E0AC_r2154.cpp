// Structured rewrites of functions from 0881E0AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C87.hpp"
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881E0AC_r2154 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text at `text`; the shared empty string is never counted.
// v0 is left to the caller: the original's copies of this differ in what they put there.
static void release_text_r2154(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_0881E0AC_r2154
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0881E0AC_r2154;

// Gives `out` (a0) a new list with, for each car name in the argument list (a3), an item for every entry of that car whose
// byte at +2 has a non-zero low nibble, or one empty item when it has none. a1 refers to the car collection.
GT_FUNCTION(0x0881E0ACu, MCarCollection_getCarsForMenu, Word, (Game &game, u32 out, u32 reference, u32, Ptr<Object_0881E0AC_3> arguments)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, empty_item, 0u);
    GT_LOCAL(u32, item, 4u);
    GT_LOCAL(u32, names_holder, 0xCu);
    const u32 list_holder = frame.at(0x10u);
    put(game, frame.at(0x28u), out);
    mCarCollection_holder_from(game, &local_8, reference);
    const Ptr<Object_0881B068> engine = local_8;
    if (engine == 0u) gt_core_null_object_check(game);
    const u32 engine_object = func_0881B068(game, engine);
    put(game, frame.at(0x24u), engine_object);
    gt_core_holder_destroy(game, &local_8);
    hArray_holder_from(game, &names_holder, arguments);
    hArray_new_object(game, list_holder);
    put(game, frame.at(0x20u), 0u);
    for (;;) {
        Ptr<Object_0881E0AC_names> names = names_holder;
        if (names == 0u) gt_core_null_object_check(game);
        const Ptr<u32> begin = names->begin;
        const s32 size = signed_of(names->end - begin) >> 2;
        // The index is the frame counter itself, and the array is read again from the holder.
        const u32 index = word(game, frame.at(0x20u));
        if (!(index < static_cast<u32>(size))) break;
        names = names_holder;
        const u32 name_object = names->begin[index];
        if (name_object == 0u) gt_core_null_object_check(game);
        const GuestResult both = call_virtual(game, name_object, 0x50u, {name_object});
        const u32 code_low = both.v0;
        const u32 code_high = both.v1;
        const s32 count = signed_of(get_car_entry_count(game, code_low, code_high));
        const Ptr<Object_0881E0AC_entries> entries = get_car_record(game, word(game, frame.at(0x24u)), 0u, code_low, code_high);
        bool added = false;
        for (s32 position = 0; position < count; ++position) {
            const u32 flags = entries->flags[position] & 0xFu;
            if (flags == 0u) continue;
            const Ptr<Object_0881E0AC_list> list = word(game, list_holder);
            if (list == 0u) gt_core_null_object_check(game);
            func_0884CD28(game, address_of(item), 0u, code_low, code_high, static_cast<u32>(position), flags);
            const Ptr<Object_08B8A03C> list_entries = address_of(list->f14);
            const Ptr<Object_08B859C4_1> finish = list_entries->end;
            if (finish == list_entries->capacity) {
                insert_into_holder_vector(game, list_entries, finish, &item);
            } else if (finish != 0u) {
                Holder_copy_3(game, finish, &item);
                list_entries->end = list_entries->end + 4u;
            } else {
                list_entries->end = finish + 4u;
            }
            gt_core_holder_destroy(game, &item);
            added = true;
        }
        if (added) {
            put(game, frame.at(0x20u), word(game, frame.at(0x20u)) + 1u);
            continue;
        }
        const Ptr<Object_0881E0AC_list_v2> list = word(game, list_holder);
        if (list == 0u) gt_core_null_object_check(game);
        func_0884CD28(game, address_of(empty_item), 0u, code_low, code_high, 0u, 0u);
        const Ptr<Object_08B8A03C> list_entries = address_of(list->f14);
        const Ptr<Object_08B859C4_1> finish = list_entries->end;
        if (finish == list_entries->capacity) {
            insert_into_holder_vector(game, list_entries, finish, &empty_item);
        } else if (finish != 0u) {
            Holder_copy_3(game, finish, &empty_item);
            list_entries->end = list_entries->end + 4u;
        } else {
            list_entries->end = finish + 4u;
        }
        gt_core_holder_destroy(game, &empty_item);
        put(game, frame.at(0x20u), word(game, frame.at(0x20u)) + 1u);
    }
    const u32 target = word(game, frame.at(0x28u));
    if (target != list_holder) gt_core_holder_reset(game, target, word(game, list_holder));
    gt_core_holder_destroy(game, list_holder);
    return gt_core_holder_destroy(game, &names_holder);
}

// (result, key, count, arguments): takes up to two leading string arguments, then a value, an object and up to two more
// values, has 0x0885CBCC build from them and the owner found by key, and stores the answer as an object in *result.
GT_FUNCTION(0x08825C00u, MRaceOperator_makeReservation, Void, (Game &game, u32 result, u32 key, s32 count, Ptr<Object_08825C00_3> arguments)) {
    GT_FRAME(0x70u);
    put(game, frame.at(0x38u), result);
    if (count <= 0) return;

    GT_LOCAL(u32, first_string, 0x20u);
    GT_LOCAL(u32, second_string, 0x24u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&first_string), table_race_reservation_strings, frame.at(5u));
    String_from_text(game, pointer_cast<Object_08B85EB8>(&second_string), text_08C9A180, frame.at(4u));

    u32 strings = 0u;
    const u32 first = arguments->f0[0u].item[0u];
    if (first == 0u) gt_core_null_object_check(game);
    const u32 string_class = hString_the_class(game);
    if (gt_game_isInstanceOf(game, first, string_class) != 0u) {
        const u32 source = arguments->f0[0u].item[0u];
        if (source == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 0x1Cu);
        call_virtual(game, source, 0xCu, {address_of(text), source});
        String_assign(game, &first_string, &text);
        const u32 characters = text;
        release_text_r2154(game.rt, game.ctx, characters, frame.at(3u));
        strings = 1u;
        if (count >= 2) {
            const u32 second = arguments->f4;
            if (second == 0u) gt_core_null_object_check(game);
            const u32 second_class = hString_the_class(game);
            if (gt_game_isInstanceOf(game, second, second_class) != 0u) {
                const u32 second_source = arguments->f4;
                if (second_source == 0u) gt_core_null_object_check(game);
                GT_LOCAL(u32, second_text, 0x18u);
                call_virtual(game, second_source, 0xCu, {address_of(second_text), second_source});
                String_assign(game, &second_string, &second_text);
                release_text_r2154(game.rt, game.ctx, second_text, frame.at(2u));
                strings = 2u;
            }
        }
    }

    GT_LOCAL(u32, record_holder, 0x14u);
    mRaceOperator_holder_from(game, &record_holder, key);
    const Ptr<Object_08825C00_record> record = record_holder;
    if (record == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885CBCC> owner = record->owner;
    gt_core_holder_destroy(game, &record_holder);

    const u32 extras = frame.at(0x28u);
    for (u32 i = 0u; i < 2u; ++i) put(game, extras + i * 4u, 0u);
    put(game, frame.at(0x34u), 0u);
    const bool too_few = count - signed_of(strings) < 3;
    if (!too_few) {
        GT_LOCAL(u32, value_holder, 0x10u);
        mCarParameter_holder_from(game, &value_holder, address_of(arguments->f0[strings]));
        const Ptr<Object_0881B068> value_object = value_holder;
        if (value_object == 0u) gt_core_null_object_check(game);
        const u32 value = func_08854678(game, value_object);
        put(game, frame.at(0x34u), value);
        gt_core_holder_destroy(game, &value_holder);

        const u32 object = arguments->f0[strings + 1u].item[0u];
        if (object == 0u) gt_core_null_object_check(game);
        const u32 answered = call_virtual(game, object, 0x30u, {object}).v0;
        put(game, frame.at(0x30u), answered);

        s32 index = signed_of(strings + 2u);
        Ptr<Object_0881BF5C_2> element = address_of(arguments->f0[strings + 2u]);
        for (u32 i = 0u; i < 2u; ++i) {
            const bool in_range = index < count;
            ++index;
            const u32 item = in_range ? u32(element->item[0u]) : 0u;
            if (item != 0u) {
                GT_LOCAL(u32, extra_holder, 0xCu);
                mCarDriverParameter_holder_from(game, &extra_holder, element);
                const u32 extra = extra_holder;
                if (extra == 0u) gt_core_null_object_check(game);
                put(game, extras + i * 4u, func_0884D3D8(game, extra));
                gt_core_holder_destroy(game, &extra_holder);
            }
            ++element;
        }
    }

    // The object is 0 when the count is too small; otherwise it is read back from the frame, like the strings and the value.
    const u32 object_argument = too_few ? 0u : word(game, frame.at(0x30u));
    const u32 built = add_reservation(game, owner, first_string, second_string, object_argument, word(game, frame.at(0x34u)), extras);
    GT_LOCAL(u32, made, 8u);
    adhoc_new_integer_object(game, address_of(made), built);
    const u32 target = word(game, frame.at(0x38u));
    const u32 made_object = made;
    if (target != address_of(made)) gt_core_holder_reset(game, target, made_object);
    gt_core_holder_destroy(game, &made);

    const u32 second_characters = second_string;
      // the upper half of the empty string's address
    release_text_r2154(game.rt, game.ctx, second_characters, frame.at(1u));
    release_text_r2154(game.rt, game.ctx, first_string, frame.at(0u));
}

} // namespace gt::game
