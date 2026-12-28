// Structured rewrites of functions from 0881C3E8 on, in address order (each was a register-style body before; same address, same behaviour).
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
    constexpr u32 vtable = 0x08CBE450u;
    constexpr u32 guard = 0x08D75128u;
    constexpr u32 entry = 0x08D75130u;
    Frame frame(game, 0x20u);
    func_08A76ACC(game, object);
    put(game, object, vtable);
    const u32 record = static_cast<u32>(func_08B62344(game, 0x448u));
    put(game, record + 0x30u, 0u);
    u32 slot = record + 0x354u;
    for (s32 count = 30; count != 0; --count) {
        func_088A79AC(game, slot, 0u);
        slot += 8u;
    }
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, record + offset, 0u);
    put(game, object + 0x14u, record);
    bool build = false;
    if (s8_at(game, guard) == 0) {
        build = static_cast<u32>(func_08B6441C(game, guard)) != 0u;
    }
    if (build) {
        put(game, entry, 0x08CBE560u);
        result = static_cast<u32>(func_08B64494(game, guard));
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
GT_FUNCTION(0x0881CBE8u, func_0881CBE8, Void, (Game &game, Ptr<Object_0881CAEC> object)) {
    construct_record_owner_004(game, object);
}

// For a positive count (argument 2): looks up a 64-bit id with argument 3 and returns in *argument 0 a boolean object,
// false when the id is -1, else what 0x0881B758 answers for it.
GT_FUNCTION(0x0881CDC4u, MCarCollection_addCar, Void, (Game &game, u32 out, u32 a1, u32 count, u32 source)) {
    Frame frame(game, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 temporary = frame.at(8u);
    func_0881BD98(game, temporary, a1);
    const Ptr<Object_0881B068> object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A880> owner = func_0881B068(game, object);
    gt_core_holder_destroy(game, temporary);

    const u32 id = frame.at(0x10u);
    const u32 extra = frame.at(0xCu);
    func_0881BF5C(game, address_of(owner->f0), count, source, id, extra);
    const u32 low = word(game, id);
    const u32 high = word(game, id + 4u);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        adhoc_new_bool_object(game, holder, 0u);
        hand_over_holder_004(game.rt, game.ctx, out, holder);
        return;
    }
    const u32 found = func_0881B758(game, owner, 0u, low, high, word(game, extra));
    func_0881AC84(game, owner, 0u, word(game, id), word(game, id + 4u), word(game, extra));
    const u32 holder = frame.at(0u);
    adhoc_new_bool_object(game, holder, found);
    hand_over_holder_004(game.rt, game.ctx, out, holder);
}

// For a positive count (argument 2): looks up a 64-bit id with argument 3 and returns in *argument 0 a boolean object,
// false when the id is -1, else what 0x0881B9B4 answers for it.
GT_FUNCTION(0x0881CEF4u, MCarCollection_removeCar, Void, (Game &game, u32 out, u32 a1, u32 count, u32 source)) {
    Frame frame(game, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 temporary = frame.at(8u);
    func_0881BD98(game, temporary, a1);
    const Ptr<Object_0881B068> object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A880> owner = func_0881B068(game, object);
    gt_core_holder_destroy(game, temporary);

    const u32 id = frame.at(0x10u);
    const u32 extra = frame.at(0xCu);
    func_0881BF5C(game, address_of(owner->f0), count, source, id, extra);
    const u32 low = word(game, id);
    const Ptr<Object_0881A880> high = word(game, id + 4u);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        adhoc_new_bool_object(game, holder, 0u);
        hand_over_holder_004(game.rt, game.ctx, out, holder);
        return;
    }
    const u32 found = func_0881B9B4(game, owner, 0u, low, high, word(game, extra));
    const u32 holder = frame.at(0u);
    adhoc_new_bool_object(game, holder, found);
    hand_over_holder_004(game.rt, game.ctx, out, holder);
}

// For a positive count (argument 2): selects the 64-bit id looked up with argument 3, keeping it at +0x10 and its extra word
// at +0xC of the owner, and returns in *argument 0 a boolean object: true only when 0x0881A8C0 accepts the id.
GT_FUNCTION(0x0881D004u, MCarCollection_rideCar, Void, (Game &game, u32 out, u32 a1, u32 count, u32 source)) {
    Frame frame(game, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 temporary = frame.at(0xCu);
    func_0881BD98(game, temporary, a1);
    const Ptr<Object_0881B068> object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A774> owner = func_0881B068(game, object);
    gt_core_holder_destroy(game, temporary);

    const u32 id = frame.at(0x18u);
    const u32 extra = frame.at(0x10u);
    func_0881BF5C(game, pointer_cast<s32>(owner), count, source, id, extra);
    const u32 low = word(game, id);
    const u32 high = word(game, id + 4u);
    u32 holder;
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        owner->f10 = 0xFFFFFFFFu;
        owner->f14 = 0xFFFFFFFFu;
        holder = frame.at(8u);
        const u32 value = word(game, extra);
        owner->f0[0u].fC = value;
        adhoc_new_bool_object(game, holder, 0u);
    } else {
        const u32 verdict = func_0881A8C0(game, owner, 0u, low, high, word(game, extra));
        const u32 new_low = word(game, id);
        if (signed_of(verdict) > 0) {
            const u32 new_high = word(game, id + 4u);
            owner->f10 = new_low;
            owner->f14 = new_high;
            const u32 value = word(game, extra);
            owner->f0[0u].fC = value;
            func_0881AC68(game, owner, value, word(game, id), word(game, id + 4u), word(game, extra));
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
