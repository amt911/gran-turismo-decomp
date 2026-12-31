// Structured rewrites of functions from 0881D994 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C98.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881D994 {

using namespace gt::game::structured;

namespace {

static u32 engine_of_005(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 reference) {
    call(rt, ctx, 0x0881BD98u, {holder, reference});
    const u32 collection = word(rt, holder);
    if (collection == 0u) call(rt, ctx, guest::null_object_check, {text_08C98F48});
    const u32 engine = call(rt, ctx, 0x0881B068u, {collection});
    call(rt, ctx, guest::holder_destroy, {holder});
    return engine;
}

static void move_holder_005(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 holder) {
    if (destination != holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Appends the holder at `item` to the vector (end at +4, capacity end at +8); leaves the capacity end in v0 when nothing is called.
static void push_holder_005(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 item) {
    u32 end = word(rt, vector + 4u);
    const u32 capacity_end = word(rt, vector + 8u);
    give(ctx, capacity_end);
    if (end == capacity_end) {
        call(rt, ctx, 0x08B8A03Cu, {vector, end, item});
        return;
    }
    if (end != 0u) {
        call(rt, ctx, 0x08A76ABCu, {end, item});
        end = word(rt, vector + 4u);
    }
    put(rt, vector + 4u, end + 4u);
}

} // namespace

} // namespace st_0881D994
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0881D994;

// Fills the list object (a0) with one item for each of the 100 slots of `base` (a1) from 0x0881ACA0 that holds a car id.
// Returns the object.
GT_FUNCTION(0x0881D994u, populate_recently_rode_cars_list, Void, (Game &game, Ptr<u32> object, Ptr<Object_0881ACA0> base)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, item, 0u);
    hArray_new_object(game, object);
    for (u32 slot = 0u; slot < 100u; ++slot) {
        const Ptr<Object_0881ACA0_result> entry = func_0881ACA0(game, base, slot);
        const u32 id = entry->id;
        if (id == 0u) continue;
        const u64 code = SpecDB_car_code_32_to_64(game, id);
        const u32 code_low = static_cast<u32>(code);
        const u32 code_high = static_cast<u32>(code >> 32);
        const u32 record = get_color_owned_count(game, base, 0u, code_low, code_high, entry->color_code);
        const Ptr<Object_08A8220C> target = *object;
        if (target == 0u) gt_core_null_object_check(game);
        func_0884CD28(game, address_of(item), 0u, code_low, code_high, entry->color_code, record);
        push_holder_005(game.rt, game.ctx, target + 0x14u, address_of(item));
        gt_core_holder_destroy(game, &item);
    }
}

// Fills the list object (a0) with one item for each of the 100 slots of `base` (a1) from 0x0881ACB0 that holds a car id.
// Returns the object.
GT_FUNCTION(0x0881DB64u, list_newly_gained_cars, Void, (Game &game, Ptr<u32> object, Ptr<Object_0881ACB0> base)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, item, 0u);
    hArray_new_object(game, object);
    for (u32 slot = 0u; slot < 100u; ++slot) {
        const Ptr<Object_0881ACB0_result> entry = func_0881ACB0(game, base, slot);
        const u32 id = entry->id;
        if (id == 0u) continue;
        const u64 code = SpecDB_car_code_32_to_64(game, id);
        const u32 code_low = static_cast<u32>(code);
        const u32 code_high = static_cast<u32>(code >> 32);
        const u32 record = get_color_owned_count(game, base, 0u, code_low, code_high, entry->color_code);
        const Ptr<Object_08A8220C> target = *object;
        if (target == 0u) gt_core_null_object_check(game);
        func_0884CD28(game, address_of(item), 0u, code_low, code_high, entry->color_code, record);
        push_holder_005(game.rt, game.ctx, target + 0x14u, address_of(item));
        gt_core_holder_destroy(game, &item);
    }
}

// When the count (a2) is positive, gives `out` (a0) a new list with the index of every entry, of the car named by *a3, whose
// byte at +2 has a non-zero low nibble. a1 refers to the car collection.
GT_FUNCTION(0x0881DF14u, MCarCollection_getHavingColorList, Void, (Game &game, u32 out, u32 reference, s32 requested, Ptr<Object_0881DF14_3> name_pointer)) {
    GT_FRAME(0x30u);
    if (requested <= 0) return;
    GT_LOCAL(u32, item, 0u);
    GT_LOCAL(u32, list_holder, 8u);
    const u32 engine = engine_of_005(game.rt, game.ctx, frame.at(4u), reference);
    const u32 name_object = name_pointer->name_object;
    if (name_object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, name_object, 0x50u, {name_object});
    const u32 code_low = both.v0;
    const u32 code_high = both.v1;
    hArray_new_object(game, &list_holder);
    const s32 count = signed_of(get_car_entry_count(game, code_low, code_high));
    const Ptr<Object_0881DF14_entries> entries = get_car_record(game, engine, 0u, code_low, code_high);
    for (s32 index = 0; index < count; ++index) {
        if ((entries->nibbles[index] & 0xFu) == 0u) {
            continue;
        }
        const u32 list = list_holder;
        if (list == 0u) gt_core_null_object_check(game);
        adhoc_new_integer_object(game, address_of(item), static_cast<u32>(index));
        push_holder_005(game.rt, game.ctx, list + 0x14u, address_of(item));
        gt_core_holder_destroy(game, &item);
    }
    move_holder_005(game.rt, game.ctx, out, address_of(list_holder));
}

// When the count (a2) is positive, asks 0x0881B950 about the collections referred to by a1 and a3 and gives `out` (a0) a new
// object whose two members are the two integers it answered.
GT_FUNCTION(0x0881E458u, MCarCollection_getDiffInfo, Void,
            (Game &game, u32 out, u32 first_reference, s32 requested, u32 second_reference)) {
    GT_FRAME(0x40u);
    if (requested <= 0) return;
    const u32 member_value = frame.at(0u);
    const u32 first_value = frame.at(4u);
    GT_LOCAL(Object_0881B950_2, first_count, 0x10u);
    GT_LOCAL(Object_0881B950_3, second_count, 0x14u);
    GT_LOCAL(u32, result, 0x18u);
    const Ptr<Object_0881A880> first = engine_of_005(game.rt, game.ctx, frame.at(0xCu), first_reference);
    const Ptr<Object_0881A880> second = engine_of_005(game.rt, game.ctx, frame.at(8u), second_reference);
    add_unowned_colors_both_ways(game, first, second, &first_count, &second_count);
    ArrayObject_make(game, &result, 2u);
    const u32 first_member = word(game, result + 0x14u);
    adhoc_new_integer_object(game, first_value, first_count.f0);
    move_holder_005(game.rt, game.ctx, first_member, first_value);
    const u32 members = word(game, result + 0x14u);
    adhoc_new_integer_object(game, member_value, second_count.unowned_color_count);
    move_holder_005(game.rt, game.ctx, members + 4u, member_value);
    move_holder_005(game.rt, game.ctx, out, address_of(result));
}

// removeFavorite method: when the argument count (a2) is positive, removes the car named by the arguments (a3) from the
// favorites of the collection (a1) and gives `out` (a0) the answer as a bool; false when the arguments name no car.
GT_FUNCTION(0x0881E5B0u, MCarCollection_removeFavorite, Void, (Game &game, u32 out, u32 reference, u32 count, u32 arguments)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_0881BF5C_4, local_C, 0xCu);
    GT_LOCAL(Object_0881BF5C_3, local_10, 0x10u);
    if (signed_of(count) <= 0) return;
    const Ptr<Object_0881A880> engine = engine_of_005(game.rt, game.ctx, frame.at(8u), reference);
    parse_car_argument(game, address_of(engine->row_count), count, arguments, &local_10, &local_C);
    const u32 code_low = local_10.code_low;
    const u32 code_high = local_10.code_high;
    if (code_low == 0xFFFFFFFFu && code_high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        adhoc_new_bool_object(game, holder, 0u);
        move_holder_005(game.rt, game.ctx, out, holder);
        return;
    }
    const u32 index = local_C.index;
    const u32 answer = CarCollection_remove_favorite(game, engine, 0u, code_low, code_high, index);
    const u32 holder = frame.at(0u);
    adhoc_new_bool_object(game, holder, answer);
    move_holder_005(game.rt, game.ctx, out, holder);
}

// pushFavorite method: when the argument count (a2) is positive, adds the car named by the arguments (a3) to the favorites
// of the collection (a1) and gives `out` (a0) the answer as a bool; false when the arguments name no car.
GT_FUNCTION(0x0881EAD0u, MCarCollection_pushFavorite, Void, (Game &game, u32 out, u32 reference, u32 count, u32 arguments)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_0881BF5C_4, local_C, 0xCu);
    GT_LOCAL(Object_0881BF5C_3, local_10, 0x10u);
    if (signed_of(count) <= 0) return;
    const Ptr<Object_0881A880> engine = engine_of_005(game.rt, game.ctx, frame.at(8u), reference);
    parse_car_argument(game, address_of(engine->row_count), count, arguments, &local_10, &local_C);
    const u32 code_low = local_10.code_low;
    const u32 code_high = local_10.code_high;
    if (code_low == 0xFFFFFFFFu && code_high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        adhoc_new_bool_object(game, holder, 0u);
        move_holder_005(game.rt, game.ctx, out, holder);
        return;
    }
    const u32 index = local_C.index;
    const u32 answer = CarCollection_push_favorite(game, engine, 0u, code_low, code_high, index);
    const u32 holder = frame.at(0u);
    adhoc_new_bool_object(game, holder, answer);
    move_holder_005(game.rt, game.ctx, out, holder);
}

} // namespace gt::game

