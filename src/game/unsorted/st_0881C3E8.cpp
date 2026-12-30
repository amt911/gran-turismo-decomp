// Structured rewrites of functions from 0881C3E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0881.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881C3E8 {

using namespace gt::game::structured;

namespace {

// Hands the shared holder built on the stack to `out` (unless it already is `out`) and destroys the temporary.
static void hand_over_holder_004(Runtime &rt, AllegrexContext &ctx, u32 out, u32 holder) {
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace

} // namespace st_0881C3E8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0881C3E8;

// Constructor of an object with a 0x448-byte record at +0x14 and, at +0x18, the table entry built once behind a guard byte.
static u32 construct_record_owner_004(Game &game, u32 object) {
    u32 result = 0u;
    constexpr u32 vtable = methods_of_mCarCollection;
    constexpr u32 guard = &g_static_guard_flag_b;
    constexpr u32 entry = &g_static_guard_storage_b;
    GT_FRAME(0x20u);
    SlotObject_construct(game, object);
    put(game, object, vtable);
    const u32 record = static_cast<u32>(operator_new(game, 0x448u));
    put(game, record + 0x30u, 0u);
    u32 slot = record + 0x354u;
    for (s32 count = 30; count != 0; --count) {
        create_car_parameter(game, slot, 0u);
        slot += 8u;
    }
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, record + offset, 0u);
    put(game, object + 0x14u, record);
    bool build = false;
    if (s8_at(game, guard) == 0) {
        build = static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u;
    }
    if (build) {
        put(game, entry, methods_08CBE560);
        result = static_cast<u32>(cxa_guard_release(game, guard));
    } else {
        result = 0x08D70000u;  // the upper half of the guard's address
    }
    put(game, object + 0x18u, entry);
    return result;
}

// Constructor of the object in argument 0 (argument 1 goes on to the base): vtable, zeroed 0x448-byte record, shared entry.
GT_FUNCTION(0x0881CAECu, func_0881CAEC, Word, (Game &game, Ptr<Object_0881CAEC> object)) {
    return construct_record_owner_004(game, object);
}

// Constructor of the object in argument 0 (argument 1 goes on to the base): vtable, zeroed 0x448-byte record, shared entry.
GT_FUNCTION(0x0881CBE8u, mCarCollection_construct, Void, (Game &game, Ptr<Object_0881CAEC> object)) {
    construct_record_owner_004(game, object);
}

// For a positive count (argument 2): looks up a 64-bit id with argument 3 and returns in *argument 0 a boolean object,
// false when the id is -1, else what 0x0881B758 answers for it.
GT_FUNCTION(0x0881CDC4u, MCarCollection_addCar, Void, (Game &game, u32 out, u32 owner_holder, u32 count, u32 source)) {
    GT_FRAME(0x40u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, temporary, 8u);
    mCarCollection_holder_from(game, &temporary, owner_holder);
    const Ptr<Object_0881B068> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A880> owner = func_0881B068(game, object);
    gt_core_holder_destroy(game, &temporary);

    GT_LOCAL(Object_0881BF5C_3, id, 0x10u);
    GT_LOCAL(Object_0881BF5C_4, extra, 0xCu);
    parse_car_argument(game, address_of(owner->row_count), count, source, &id, &extra);
    const u32 low = id.code_low;
    const u32 high = id.code_high;
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        adhoc_new_bool_object(game, holder, 0u);
        hand_over_holder_004(game.rt, game.ctx, out, holder);
        return;
    }
    const u32 found = add_owned_car(game, owner, 0u, low, high, extra.index);
    insert_added_car_entry(game, owner, 0u, id.code_low, id.code_high, extra.index);
    const u32 holder = frame.at(0u);
    adhoc_new_bool_object(game, holder, found);
    hand_over_holder_004(game.rt, game.ctx, out, holder);
}

// For a positive count (argument 2): looks up a 64-bit id with argument 3 and returns in *argument 0 a boolean object,
// false when the id is -1, else what 0x0881B9B4 answers for it.
GT_FUNCTION(0x0881CEF4u, MCarCollection_removeCar, Void, (Game &game, u32 out, u32 owner_holder, u32 count, u32 source)) {
    GT_FRAME(0x40u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, temporary, 8u);
    mCarCollection_holder_from(game, &temporary, owner_holder);
    const Ptr<Object_0881B068> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A880> owner = func_0881B068(game, object);
    gt_core_holder_destroy(game, &temporary);

    GT_LOCAL(Object_0881BF5C_3, id, 0x10u);
    GT_LOCAL(Object_0881BF5C_4, extra, 0xCu);
    parse_car_argument(game, address_of(owner->row_count), count, source, &id, &extra);
    const u32 low = id.code_low;
    const Ptr<Object_0881A880> high = id.code_high;
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        adhoc_new_bool_object(game, holder, 0u);
        hand_over_holder_004(game.rt, game.ctx, out, holder);
        return;
    }
    const u32 found = remove_owned_car(game, owner, 0u, low, high, extra.index);
    const u32 holder = frame.at(0u);
    adhoc_new_bool_object(game, holder, found);
    hand_over_holder_004(game.rt, game.ctx, out, holder);
}

// For a positive count (argument 2): selects the 64-bit id looked up with argument 3, keeping it at +0x10 and its extra word
// at +0xC of the owner, and returns in *argument 0 a boolean object: true only when 0x0881A8C0 accepts the id.
GT_FUNCTION(0x0881D004u, MCarCollection_rideCar, Void, (Game &game, u32 out, u32 owner_holder, u32 count, u32 source)) {
    GT_FRAME(0x40u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, temporary, 0xCu);
    mCarCollection_holder_from(game, &temporary, owner_holder);
    const Ptr<Object_0881B068> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A774> owner = func_0881B068(game, object);
    gt_core_holder_destroy(game, &temporary);

    GT_LOCAL(Object_0881BF5C_3, id, 0x18u);
    GT_LOCAL(Object_0881BF5C_4, extra, 0x10u);
    parse_car_argument(game, pointer_cast<s32>(owner), count, source, &id, &extra);
    const u32 low = id.code_low;
    const u32 high = id.code_high;
    u32 holder;
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        owner->id_low = 0xFFFFFFFFu;
        owner->id_high = 0xFFFFFFFFu;
        holder = frame.at(8u);
        const u32 value = extra.index;
        owner->f0[0u].fC = value;
        adhoc_new_bool_object(game, holder, 0u);
    } else {
        const u32 verdict = get_color_owned_count(game, owner, 0u, low, high, extra.index);
        const u32 new_low = id.code_low;
        if (signed_of(verdict) > 0) {
            const u32 new_high = id.code_high;
            owner->id_low = new_low;
            owner->id_high = new_high;
            const u32 value = extra.index;
            owner->f0[0u].fC = value;
            insert_ridden_car_entry(game, owner, value, id.code_low, id.code_high, extra.index);
            holder = frame.at(0u);
            adhoc_new_bool_object(game, holder, 1u);
        } else {
            holder = frame.at(4u);
            adhoc_new_bool_object(game, holder, 0u);
        }
    }
    hand_over_holder_004(game.rt, game.ctx, out, holder);
}

} // namespace gt::game
