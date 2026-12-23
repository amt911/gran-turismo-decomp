// Structured rewrites of functions from 0881AC4C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Calls 0x0881AB64 with the object and the address of its field +0x34.
void func_0881AC4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0881AB64u, {object, object + 0x34u});
}

// The 8-byte entry at collection + 0x354 of the favourite index of the collection, or null when that index is negative.
void func_0881AEC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 collection = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 index = signed_of(call(rt, ctx, guest::get_index_favorite, {collection}));
    give(ctx, index < 0 ? 0u : collection + static_cast<u32>(index) * 8u + 0x354u);
}

// Forwards to 0x0881B07C with (1, 0xFFFF).
void func_0881B0CC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0881B07Cu, {1u, 0xFFFFu});
}

// Passes to 0x0881B40C the result of 0x0881B068 and what the object of *holder (second argument) returns from virtual +0xDC.
void func_0881BC1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 1);
    u32 owner, value;
    {
        GuestFrame frame(ctx, 0x10u);
        owner = call(rt, ctx, 0x0881B068u);
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
        value = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    }
    tail_call(ctx, 0x0881B40Cu, {owner, value});
}

// Forwards to 0x0881C3E8 with the global word at 0x08CE2AC0.
void func_0881C890(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x0881C3E8u, {word(rt, 0x08CE2AC0u)});
}

// Script native (result, -, argc, argv): with arguments, stores in *result a new bool object holding what
// MCarCollection::updateParamForFavorite answers for the entry made from argv.
void func_0881EE14(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 argc = signed_of(argument(ctx, 2));
    const u32 argv = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (argc <= 0) return;

    const u32 owner_holder = frame.at(8u);
    call(rt, ctx, 0x0881BD98u, {owner_holder});
    const u32 owner = word(rt, owner_holder);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
    const u32 collection = call(rt, ctx, 0x0881B068u, {owner});
    call(rt, ctx, guest::holder_destroy, {owner_holder});

    const u32 entry_holder = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {entry_holder, argv});
    const u32 entry_object = word(rt, entry_holder);
    if (entry_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F58u});
    const u32 entry = call(rt, ctx, 0x08854678u, {entry_object});
    call(rt, ctx, guest::holder_destroy, {entry_holder});

    const u32 updated = call(rt, ctx, guest::update_param_for_favorite, {collection, entry});
    const u32 made_holder = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {made_holder, updated});
    if (result != made_holder) call(rt, ctx, guest::holder_reset, {result, word(rt, made_holder)});
    call(rt, ctx, guest::holder_destroy, {made_holder});
}

// Script accessor (result, -, write, value holder) of the integer at +0x20.
void func_0881F1DC(Runtime &rt, AllegrexContext &ctx) {
    integer_field_accessor_704(rt, ctx, 0x20u);
}

// Script accessor (result, -, write, value holder) of the integer at +0x24.
void func_0881F2D8(Runtime &rt, AllegrexContext &ctx) {
    integer_field_accessor_704(rt, ctx, 0x24u);
}

// Forwards its two arguments to 0x0881F5CC with two zeros after them.
void func_0881FAEC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0881F5CCu, {argument(ctx, 0), argument(ctx, 1), 0u, 0u});
}

// Forwards to 0x088209A0 with (1, 0xFFFF).
void func_08820A3C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088209A0u, {1u, 0xFFFFu});
}

// Forwards to 0x088209A0 with (0, 0xFFFF).
void func_08820A48(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088209A0u, {0u, 0xFFFFu});
}

// With at least two arguments (count, values): builds an object from each of the first two, hands them to 0x08820A54 and
// 0x08820B68, then registers the callback 0x08820DF8.
void func_08820C0C(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 1));
    const u32 values = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count < 2) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0u);
    const u32 first_holder = frame.at(0u);
    const u32 second_holder = frame.at(4u);
    call(rt, ctx, 0x089AB370u, {first_holder, values});
    call(rt, ctx, 0x08820A54u, {word(rt, first_holder)});
    call(rt, ctx, 0x08969244u, {second_holder, values + 4u});
    call(rt, ctx, 0x08820B68u, {word(rt, second_holder)});
    const u32 manager = call(rt, ctx, 0x08B0979Cu);
    call(rt, ctx, 0x08B0ABC0u, {manager, 0x08820DF8u, 0u});
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, guest::holder_destroy, {first_holder});
}

} // namespace st_0881AC4C
} // namespace gt::game

GT_DECOMP(0x0881AC4Cu, gt::game::st_0881AC4C::func_0881AC4C, gt::ReturnKind::Word);
GT_DECOMP(0x0881AEC8u, gt::game::st_0881AC4C::func_0881AEC8, gt::ReturnKind::Word);
GT_DECOMP(0x0881B0CCu, gt::game::st_0881AC4C::func_0881B0CC, gt::ReturnKind::Word);
GT_DECOMP(0x0881BC1Cu, gt::game::st_0881AC4C::func_0881BC1C, gt::ReturnKind::Word);
GT_DECOMP(0x0881C890u, gt::game::st_0881AC4C::func_0881C890, gt::ReturnKind::Word);
GT_DECOMP(0x0881EE14u, gt::game::st_0881AC4C::func_0881EE14, gt::ReturnKind::Void);
GT_DECOMP(0x0881F1DCu, gt::game::st_0881AC4C::func_0881F1DC, gt::ReturnKind::Word);
GT_DECOMP(0x0881F2D8u, gt::game::st_0881AC4C::func_0881F2D8, gt::ReturnKind::Word);
GT_DECOMP(0x0881FAECu, gt::game::st_0881AC4C::func_0881FAEC, gt::ReturnKind::Word);
GT_DECOMP(0x08820A3Cu, gt::game::st_0881AC4C::func_08820A3C, gt::ReturnKind::Word);
GT_DECOMP(0x08820A48u, gt::game::st_0881AC4C::func_08820A48, gt::ReturnKind::Word);
GT_DECOMP(0x08820C0Cu, gt::game::st_0881AC4C::func_08820C0C, gt::ReturnKind::Word);
