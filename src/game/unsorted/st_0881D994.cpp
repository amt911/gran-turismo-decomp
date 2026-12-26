// Structured rewrites of functions from 0881D994 on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (collection == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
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

// getIndexFavorite method: gives `out` (a0) the favorite index, in the collection (a1), of the car named by the a2 arguments
// at a3, as an integer; a false bool when they name no car.
void func_0881E9C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 reference = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 engine = engine_of_005(rt, ctx, frame.at(8u), reference);
    call(rt, ctx, 0x0881BF5Cu, {engine, count, arguments, frame.at(0x10u), frame.at(0xCu)});
    const u32 code_low = word(rt, frame.at(0x10u));
    const u32 code_high = word(rt, frame.at(0x14u));
    if (code_low == 0xFFFFFFFFu && code_high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, guest::new_bool_object, {holder, 0u});
        move_holder_005(rt, ctx, out, holder);
        return;
    }
    const u32 index = word(rt, frame.at(0xCu));
    const u32 answer = call(rt, ctx, guest::get_index_favorite, {engine, 0u, code_low, code_high, index});
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {holder, answer});
    move_holder_005(rt, ctx, out, holder);
}

} // namespace st_0881D994
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0881D994;

// Fills the list object (a0) with one item for each of the 100 slots of `base` (a1) from 0x0881ACA0 that holds a car id.
// Returns the object.
GT_FUNCTION(0x0881D994u, func_0881D994, Void, (Game &game, u32 object, u32 base)) {
    Frame frame(game, 0x40u);
    const u32 item = frame.at(0u);
    func_08A98A70(game, object);
    for (u32 slot = 0u; slot < 100u; ++slot) {
        const u32 entry = func_0881ACA0(game, base, slot);
        const u32 id = u16_at(game, entry);
        if (id == 0u) continue;
        const u64 code = SpecDB_car_code_32_to_64(game, id);
        const u32 code_low = static_cast<u32>(code);
        const u32 code_high = static_cast<u32>(code >> 32);
        const u32 record = func_0881A8C0(game, base, 0u, code_low, code_high, u8_at(game, entry + 2u));
        const u32 target = word(game, object);
        if (target == 0u) gt_core_null_object_check(game);
        func_0884CD28(game, item, 0u, code_low, code_high, u8_at(game, entry + 2u), record);
        push_holder_005(game.rt, game.ctx, target + 0x14u, item);
        gt_core_holder_destroy(game, item);
    }
}

// Fills the list object (a0) with one item for each of the 100 slots of `base` (a1) from 0x0881ACB0 that holds a car id.
// Returns the object.
GT_FUNCTION(0x0881DB64u, func_0881DB64, Void, (Game &game, u32 object, u32 base)) {
    Frame frame(game, 0x40u);
    const u32 item = frame.at(0u);
    func_08A98A70(game, object);
    for (u32 slot = 0u; slot < 100u; ++slot) {
        const u32 entry = func_0881ACB0(game, base, slot);
        const u32 id = u16_at(game, entry);
        if (id == 0u) continue;
        const u64 code = SpecDB_car_code_32_to_64(game, id);
        const u32 code_low = static_cast<u32>(code);
        const u32 code_high = static_cast<u32>(code >> 32);
        const u32 record = func_0881A8C0(game, base, 0u, code_low, code_high, u8_at(game, entry + 2u));
        const u32 target = word(game, object);
        if (target == 0u) gt_core_null_object_check(game);
        func_0884CD28(game, item, 0u, code_low, code_high, u8_at(game, entry + 2u), record);
        push_holder_005(game.rt, game.ctx, target + 0x14u, item);
        gt_core_holder_destroy(game, item);
    }
}

// When the count (a2) is positive, gives `out` (a0) a new list with the index of every entry, of the car named by *a3, whose
// byte at +2 has a non-zero low nibble. a1 refers to the car collection.
GT_FUNCTION(0x0881DF14u, MCarCollection_getHavingColorList, Void, (Game &game, u32 out, u32 reference, s32 requested, u32 name_pointer)) {
    Frame frame(game, 0x30u);
    if (requested <= 0) return;
    const u32 item = frame.at(0u);
    const u32 list_holder = frame.at(8u);
    const u32 engine = engine_of_005(game.rt, game.ctx, frame.at(4u), reference);
    const u32 name_object = word(game, name_pointer);
    if (name_object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, name_object, 0x50u, {name_object});
    const u32 code_low = both.v0;
    const u32 code_high = both.v1;
    func_08A98A70(game, list_holder);
    const s32 count = signed_of(func_08930458(game, code_low, code_high));
    const u32 entries = func_0881A840(game, engine, 0u, code_low, code_high);
    for (s32 index = 0; index < count; ++index) {
        if ((u8_at(game, entries + static_cast<u32>(index) + 2u) & 0xFu) == 0u) {
            continue;
        }
        const u32 list = word(game, list_holder);
        if (list == 0u) gt_core_null_object_check(game);
        adhoc_new_integer_object(game, item, static_cast<u32>(index));
        push_holder_005(game.rt, game.ctx, list + 0x14u, item);
        gt_core_holder_destroy(game, item);
    }
    move_holder_005(game.rt, game.ctx, out, list_holder);
}

// When the count (a2) is positive, asks 0x0881B950 about the collections referred to by a1 and a3 and gives `out` (a0) a new
// object whose two members are the two integers it answered.
GT_FUNCTION(0x0881E458u, MCarCollection_getDiffInfo, Void,
            (Game &game, u32 out, u32 first_reference, s32 requested, u32 second_reference)) {
    Frame frame(game, 0x40u);
    if (requested <= 0) return;
    const u32 member_value = frame.at(0u);
    const u32 first_value = frame.at(4u);
    const u32 first_count = frame.at(0x10u);
    const u32 second_count = frame.at(0x14u);
    const u32 result = frame.at(0x18u);
    const u32 first = engine_of_005(game.rt, game.ctx, frame.at(0xCu), first_reference);
    const u32 second = engine_of_005(game.rt, game.ctx, frame.at(8u), second_reference);
    func_0881B950(game, first, second, first_count, second_count);
    func_08A98C1C(game, result, 2u);
    const u32 first_member = word(game, word(game, result) + 0x14u);
    adhoc_new_integer_object(game, first_value, word(game, first_count));
    move_holder_005(game.rt, game.ctx, first_member, first_value);
    const u32 members = word(game, word(game, result) + 0x14u);
    adhoc_new_integer_object(game, member_value, word(game, second_count));
    move_holder_005(game.rt, game.ctx, members + 4u, member_value);
    move_holder_005(game.rt, game.ctx, out, result);
}

// removeFavorite method: when the argument count (a2) is positive, removes the car named by the arguments (a3) from the
// favorites of the collection (a1) and gives `out` (a0) the answer as a bool; false when the arguments name no car.
GT_FUNCTION(0x0881E5B0u, MCarCollection_removeFavorite, Void, (Game &game, u32 out, u32 reference, u32 count, u32 arguments)) {
    Frame frame(game, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 engine = engine_of_005(game.rt, game.ctx, frame.at(8u), reference);
    func_0881BF5C(game, engine, count, arguments, frame.at(0x10u), frame.at(0xCu));
    const u32 code_low = word(game, frame.at(0x10u));
    const u32 code_high = word(game, frame.at(0x14u));
    if (code_low == 0xFFFFFFFFu && code_high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        adhoc_new_bool_object(game, holder, 0u);
        move_holder_005(game.rt, game.ctx, out, holder);
        return;
    }
    const u32 index = word(game, frame.at(0xCu));
    const u32 answer = CarCollection_remove_favorite(game, engine, 0u, code_low, code_high, index);
    const u32 holder = frame.at(0u);
    adhoc_new_bool_object(game, holder, answer);
    move_holder_005(game.rt, game.ctx, out, holder);
}

// pushFavorite method: when the argument count (a2) is positive, adds the car named by the arguments (a3) to the favorites
// of the collection (a1) and gives `out` (a0) the answer as a bool; false when the arguments name no car.
GT_FUNCTION(0x0881EAD0u, MCarCollection_pushFavorite, Void, (Game &game, u32 out, u32 reference, u32 count, u32 arguments)) {
    Frame frame(game, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 engine = engine_of_005(game.rt, game.ctx, frame.at(8u), reference);
    func_0881BF5C(game, engine, count, arguments, frame.at(0x10u), frame.at(0xCu));
    const u32 code_low = word(game, frame.at(0x10u));
    const u32 code_high = word(game, frame.at(0x14u));
    if (code_low == 0xFFFFFFFFu && code_high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        adhoc_new_bool_object(game, holder, 0u);
        move_holder_005(game.rt, game.ctx, out, holder);
        return;
    }
    const u32 index = word(game, frame.at(0xCu));
    const u32 answer = CarCollection_push_favorite(game, engine, 0u, code_low, code_high, index);
    const u32 holder = frame.at(0u);
    adhoc_new_bool_object(game, holder, answer);
    move_holder_005(game.rt, game.ctx, out, holder);
}

} // namespace gt::game

GT_DECOMP(0x0881E9C4u, gt::game::st_0881D994::func_0881E9C4, gt::ReturnKind::Word);
