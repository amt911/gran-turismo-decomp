// Structured rewrites of functions from 0881AC4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881AC4C {

using namespace gt::game::structured;

namespace {

// Script accessor of the integer at field of the object the engine hands out: with write > 0 the value of *value_holder
// (virtual +0x3C) is stored there; otherwise a new integer object with it is left in *result.
static void integer_field_accessor_704(Runtime &rt, AllegrexContext &ctx, u32 field) {
    const u32 result = argument(ctx, 0);
    const s32 write = signed_of(argument(ctx, 2));
    const u32 value_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (write > 0) {
        const u32 owner_holder = frame.at(8u);
        call(rt, ctx, 0x0881BD98u, {owner_holder});
        const u32 owner = word(rt, owner_holder);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
        const u32 object = call(rt, ctx, 0x0881B068u, {owner});
        call(rt, ctx, guest::holder_destroy, {owner_holder});
        const u32 subject = word(rt, value_holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        put(rt, object + field, value);
        return;
    }
    const u32 owner_holder = frame.at(4u);
    call(rt, ctx, 0x0881BD98u, {owner_holder});
    const u32 owner = word(rt, owner_holder);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
    const u32 object = call(rt, ctx, 0x0881B068u, {owner});
    call(rt, ctx, guest::holder_destroy, {owner_holder});
    const u32 made_holder = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {made_holder, word(rt, object + field)});
    const u32 made = word(rt, made_holder);
    if (result != made_holder) {
        call(rt, ctx, guest::holder_reset, {result, made});
        call(rt, ctx, guest::holder_destroy, {made_holder});
    } else {
        call(rt, ctx, guest::holder_destroy, {made_holder, made});  // a1 still holds the object here
    }
}

} // namespace

} // namespace st_0881AC4C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0881AC4C;

// Calls 0x0881AB64 with the object and the address of its field +0x34.
GT_FUNCTION(0x0881AC4Cu, func_0881AC4C, Void, (Game &game, Ptr<Object_0881A880> object, u32, u32 a2, Ptr<Object_0881A880> a3, u32 a4)) {
    Frame frame(game, 0x10u);
    func_0881AB64(game, object, address_of(object->f34), a2, a3, a4);
}

// The 8-byte entry at collection + 0x354 of the favourite index of the collection, or null when that index is negative.
GT_FUNCTION(0x0881AEC8u, CarCollection_get_favorite, Word, (Game &game, Ptr<Object_0881A880> collection, u32 a1, u32 a2, u32 a3, u32 a4)) {
    Frame frame(game, 0x10u);
    const s32 index = signed_of(CarCollection_get_index_favorite(game, collection, a1, a2, a3, a4));
    return index < 0 ? 0u : collection + static_cast<u32>(index) * 8u + 0x354u;
}

// Forwards to 0x0881B07C with (1, 0xFFFF).
GT_FUNCTION(0x0881B0CCu, func_0881B0CC, Word, (Game &game)) {
    return func_0881B07C(game, 1u, 0xFFFFu);
}

// Passes to 0x0881B40C the result of 0x0881B068 and what the object of *holder (second argument) returns from virtual +0xDC.
GT_FUNCTION(0x0881BC1Cu, func_0881BC1C, Word, (Game &game, Ptr<Object_0881B068> a0, Ptr<Object_0881BC1C_1> holder)) {
    u32 owner;
    u32 value;
    {
        Frame frame(game, 0x10u);
        owner = func_0881B068(game, a0);
        const u32 object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        value = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    }
    return func_0881B40C(game, owner, value);
}

// Forwards to 0x0881C3E8 with the global word at 0x08CE2AC0.
GT_FUNCTION(0x0881C890u, func_0881C890, Word, (Game &game)) {
    return func_0881C3E8(game, word(game, 0x08CE2AC0u));
}

// Script native (result, -, argc, argv): with arguments, stores in *result a new bool object holding what
// MCarCollection::updateParamForFavorite answers for the entry made from argv.
GT_FUNCTION(0x0881EE14u, MCarCollection_updateParamForFavorite, Void, (Game &game, u32 result, u32 a1, s32 argc, Ptr<Object_0881BF5C_2> argv)) {
    Frame frame(game, 0x30u);
    if (argc <= 0) return;

    const u32 owner_holder = frame.at(8u);
    func_0881BD98(game, owner_holder, a1);
    const Ptr<Object_0881B068> owner = word(game, owner_holder);
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A880> collection = func_0881B068(game, owner);
    gt_core_holder_destroy(game, owner_holder);

    const u32 entry_holder = frame.at(4u);
    func_088547C4(game, entry_holder, argv);
    const Ptr<Object_0881B068> entry_object = word(game, entry_holder);
    if (entry_object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881AFA0_1> entry = func_08854678(game, entry_object);
    gt_core_holder_destroy(game, entry_holder);

    const u32 updated = CarCollection_update_param_for_favorite(game, collection, entry);
    const u32 made_holder = frame.at(0u);
    adhoc_new_bool_object(game, made_holder, updated);
    if (result != made_holder) gt_core_holder_reset(game, result, word(game, made_holder));
    gt_core_holder_destroy(game, made_holder);
}

// Forwards its two arguments to 0x0881F5CC with two zeros after them.
GT_FUNCTION(0x0881FAECu, func_0881FAEC, Word, (Game &game, Ptr<Object_0881F5CC> a0, u32 a1)) {
    return func_0881F5CC(game, a0, a1, 0u, 0u);
}

// Forwards to 0x088209A0 with (1, 0xFFFF).
GT_FUNCTION(0x08820A3Cu, func_08820A3C, Word, (Game &game)) {
    return func_088209A0(game, 1u, 0xFFFFu);
}

// Forwards to 0x088209A0 with (0, 0xFFFF).
GT_FUNCTION(0x08820A48u, func_08820A48, Word, (Game &game)) {
    return func_088209A0(game, 0u, 0xFFFFu);
}

// With at least two arguments (count, values): builds an object from each of the first two, hands them to 0x08820A54 and
// 0x08820B68, then registers the callback 0x08820DF8.
GT_FUNCTION(0x08820C0Cu, adhoc_init_01CC98_setEventCallback, Word, (Game &game, u32, s32 count, Ptr<Object_08820C0C_2> values)) {
    Frame frame(game, 0x20u);
    if (count < 2) {
        return 1u;
    }
    const u32 first_holder = frame.at(0u);
    const u32 second_holder = frame.at(4u);
    func_089AB370(game, first_holder, pointer_cast<Object_089AB2C4_1>(values));
    func_08820A54(game, word(game, first_holder));
    func_08969244(game, second_holder, address_of(values->f4));
    func_08820B68(game, word(game, second_holder));
    const u32 manager = func_08B0979C(game);
    func_08B0ABC0(game, manager, 0x08820DF8u, 0u);
    gt_core_holder_destroy(game, second_holder);
    return gt_core_holder_destroy(game, first_holder);
}

} // namespace gt::game
