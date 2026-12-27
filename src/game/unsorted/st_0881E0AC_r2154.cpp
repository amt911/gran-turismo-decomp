// Structured rewrites of functions from 0881E0AC on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) return;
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
    Frame frame(game, 0x60u);
    const u32 empty_item = frame.at(0u);
    const u32 item = frame.at(4u);
    const u32 names_holder = frame.at(0xCu);
    const u32 list_holder = frame.at(0x10u);
    put(game, frame.at(0x28u), out);
    func_0881BD98(game, frame.at(8u), reference);
    const Ptr<Object_0881B068> engine = word(game, frame.at(8u));
    if (engine == 0u) gt_core_null_object_check(game);
    const u32 engine_object = func_0881B068(game, engine);
    put(game, frame.at(0x24u), engine_object);
    gt_core_holder_destroy(game, frame.at(8u));
    func_08A98674(game, names_holder, arguments);
    func_08A98A70(game, list_holder);
    put(game, frame.at(0x20u), 0u);
    for (;;) {
        Ptr<Object_0881E0AC_names> names = word(game, names_holder);
        if (names == 0u) gt_core_null_object_check(game);
        const Ptr<u32> begin = names->f14;
        const s32 size = signed_of(names->f18 - begin) >> 2;
        // The index is the frame counter itself, and the array is read again from the holder.
        const u32 index = word(game, frame.at(0x20u));
        if (!(index < static_cast<u32>(size))) break;
        names = word(game, names_holder);
        const u32 name_object = names->f14[index];
        if (name_object == 0u) gt_core_null_object_check(game);
        const GuestResult both = call_virtual(game, name_object, 0x50u, {name_object});
        const u32 code_low = both.v0;
        const u32 code_high = both.v1;
        const s32 count = signed_of(func_08930458(game, code_low, code_high));
        const Ptr<Object_0881E0AC_entries> entries = func_0881A840(game, word(game, frame.at(0x24u)), 0u, code_low, code_high);
        bool added = false;
        for (s32 position = 0; position < count; ++position) {
            const u32 flags = entries->f2[position] & 0xFu;
            if (flags == 0u) continue;
            const Ptr<Object_0881E0AC_list> list = word(game, list_holder);
            if (list == 0u) gt_core_null_object_check(game);
            func_0884CD28(game, item, 0u, code_low, code_high, static_cast<u32>(position), flags);
            const Ptr<Object_08B8A03C> list_entries = address_of(list->f14);
            const Ptr<Object_08B859C4_1> finish = list_entries->f4;
            if (finish == list_entries->f8) {
                func_08B8A03C(game, list_entries, finish, item);
            } else if (finish != 0u) {
                func_08A76ABC(game, finish, item);
                list_entries->f4 = list_entries->f4 + 4u;
            } else {
                list_entries->f4 = finish + 4u;
            }
            gt_core_holder_destroy(game, item);
            added = true;
        }
        if (added) {
            put(game, frame.at(0x20u), word(game, frame.at(0x20u)) + 1u);
            continue;
        }
        const Ptr<Object_0881E0AC_list_v2> list = word(game, list_holder);
        if (list == 0u) gt_core_null_object_check(game);
        func_0884CD28(game, empty_item, 0u, code_low, code_high, 0u, 0u);
        const Ptr<Object_08B8A03C> list_entries = address_of(list->f14);
        const Ptr<Object_08B859C4_1> finish = list_entries->f4;
        if (finish == list_entries->f8) {
            func_08B8A03C(game, list_entries, finish, empty_item);
        } else if (finish != 0u) {
            func_08A76ABC(game, finish, empty_item);
            list_entries->f4 = list_entries->f4 + 4u;
        } else {
            list_entries->f4 = finish + 4u;
        }
        gt_core_holder_destroy(game, empty_item);
        put(game, frame.at(0x20u), word(game, frame.at(0x20u)) + 1u);
    }
    const u32 target = word(game, frame.at(0x28u));
    if (target != list_holder) gt_core_holder_reset(game, target, word(game, list_holder));
    gt_core_holder_destroy(game, list_holder);
    return gt_core_holder_destroy(game, names_holder);
}

// (result, key, count, arguments): takes up to two leading string arguments, then a value, an object and up to two more
// values, has 0x0885CBCC build from them and the owner found by key, and stores the answer as an object in *result.
GT_FUNCTION(0x08825C00u, MRaceOperator_makeReservation, Void, (Game &game, u32 result, u32 key, s32 count, Ptr<Object_08825C00_3> arguments)) {
    Frame frame(game, 0x70u);
    put(game, frame.at(0x38u), result);
    if (count <= 0) return;

    const u32 first_string = frame.at(0x20u);
    const u32 second_string = frame.at(0x24u);
    func_08B85EB8(game, first_string, 0x08C87FC0u, frame.at(5u));
    func_08B85EB8(game, second_string, 0x08C9A180u, frame.at(4u));

    u32 strings = 0u;
    const u32 first = arguments->f0[0u].f0[0u];
    if (first == 0u) gt_core_null_object_check(game);
    const u32 string_class = func_08A6BF34(game);
    if (gt_game_isInstanceOf(game, first, string_class) != 0u) {
        const u32 source = arguments->f0[0u].f0[0u];
        if (source == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0x1Cu);
        call_virtual(game, source, 0xCu, {text, source});
        func_08B855E0(game, first_string, text);
        const u32 characters = word(game, text);
        release_text_r2154(game.rt, game.ctx, characters, frame.at(3u));
        strings = 1u;
        if (count >= 2) {
            const u32 second = arguments->f4;
            if (second == 0u) gt_core_null_object_check(game);
            const u32 second_class = func_08A6BF34(game);
            if (gt_game_isInstanceOf(game, second, second_class) != 0u) {
                const u32 second_source = arguments->f4;
                if (second_source == 0u) gt_core_null_object_check(game);
                const u32 second_text = frame.at(0x18u);
                call_virtual(game, second_source, 0xCu, {second_text, second_source});
                func_08B855E0(game, second_string, second_text);
                release_text_r2154(game.rt, game.ctx, word(game, second_text), frame.at(2u));
                strings = 2u;
            }
        }
    }

    const u32 record_holder = frame.at(0x14u);
    func_088248E4(game, record_holder, key);
    const Ptr<Object_08825C00_record> record = word(game, record_holder);
    if (record == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885CBCC> owner = record->f14;
    gt_core_holder_destroy(game, record_holder);

    const u32 extras = frame.at(0x28u);
    for (u32 i = 0u; i < 2u; ++i) put(game, extras + i * 4u, 0u);
    put(game, frame.at(0x34u), 0u);
    const bool too_few = count - signed_of(strings) < 3;
    if (!too_few) {
        const u32 value_holder = frame.at(0x10u);
        func_088547C4(game, value_holder, address_of(arguments->f0[strings]));
        const Ptr<Object_0881B068> value_object = word(game, value_holder);
        if (value_object == 0u) gt_core_null_object_check(game);
        const u32 value = func_08854678(game, value_object);
        put(game, frame.at(0x34u), value);
        gt_core_holder_destroy(game, value_holder);

        const u32 object = arguments->f0[strings + 1u].f0[0u];
        if (object == 0u) gt_core_null_object_check(game);
        const u32 answered = call_virtual(game, object, 0x30u, {object}).v0;
        put(game, frame.at(0x30u), answered);

        s32 index = signed_of(strings + 2u);
        Ptr<Object_0881BF5C_2> element = address_of(arguments->f0[strings + 2u]);
        for (u32 i = 0u; i < 2u; ++i) {
            const bool in_range = index < count;
            ++index;
            const u32 item = in_range ? u32(element->f0[0u]) : 0u;
            if (item != 0u) {
                const u32 extra_holder = frame.at(0xCu);
                func_0884D660(game, extra_holder, element);
                const u32 extra = word(game, extra_holder);
                if (extra == 0u) gt_core_null_object_check(game);
                put(game, extras + i * 4u, func_0884D3D8(game, extra));
                gt_core_holder_destroy(game, extra_holder);
            }
            ++element;
        }
    }

    // The object is 0 when the count is too small; otherwise it is read back from the frame, like the strings and the value.
    const u32 object_argument = too_few ? 0u : word(game, frame.at(0x30u));
    const u32 built = func_0885CBCC(game, owner, word(game, first_string), word(game, second_string), object_argument, word(game, frame.at(0x34u)), extras);
    const u32 made = frame.at(8u);
    adhoc_new_integer_object(game, made, built);
    const u32 target = word(game, frame.at(0x38u));
    const u32 made_object = word(game, made);
    if (target != made) gt_core_holder_reset(game, target, made_object);
    gt_core_holder_destroy(game, made);

    const u32 second_characters = word(game, second_string);
      // the upper half of the empty string's address
    release_text_r2154(game.rt, game.ctx, second_characters, frame.at(1u));
    release_text_r2154(game.rt, game.ctx, word(game, first_string), frame.at(0u));
}

} // namespace gt::game
