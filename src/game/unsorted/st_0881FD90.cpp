// Structured rewrites of functions from 0881FD90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With a1 > 0 (signed), calls the vtable slot +0x3C of the object at *a2 (null check 0x08A5BB7C first) and passes its result
// as a0 to a tail call of 0x0881FAF8; with a1 <= 0 it returns at once (v0 untouched).
GT_FUNCTION(0x0881FD90u, allocate_entries_from_argument, Void, (Game &game, u32, s32 count, Ptr<Object_0881FD90_2> slot)) {
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        if (count <= 0) return;
        const u32 object = slot->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 result = call_virtual(game, object, 0x3Cu, {object}).v0;
        answer = result;
    }
    allocate_entry_array(game, answer);
}

// Advances the cursor at object+0x18 by 8: when that is not the slot at a1, resets the cursor from the slot's word
// (guest::holder_reset); then passes 0x088294D0(object) and (word(slot) ? word(slot)+0x14 : 0) to a tail call of 0x0885EFE0,
// with v1 = word(slot).
GT_FUNCTION(0x088294D8u, func_088294D8, Void, (Game &game, Ptr<Object_0881B068> object, Ptr<Object_088294D8_1> slot)) {
    {
        GT_FRAME(0x10u);
        const u32 cursor = object->interface_objects[1u].end + 0x8u;
        if (cursor != slot) gt_core_holder_reset(game, cursor, slot->f0);
        const Ptr<Object_0885EFE0> node = func_088294D0(game, object);
        const u32 value = slot->f0;
        frame.close();
        func_0885EFE0(game, node, value != 0u ? value + 0x14u : 0u);
    }
}

// Like 0x088294D8 with the cursor advanced by 0xC, the offset 0x18 for the non-zero slot and the tail call 0x0885EFEC.
GT_FUNCTION(0x08829538u, func_08829538, Void, (Game &game, Ptr<Object_0881B068> object, Ptr<Object_08829538_1> slot)) {
    {
        GT_FRAME(0x10u);
        const u32 cursor = object->interface_objects[1u].end + 0xCu;
        if (cursor != slot) gt_core_holder_reset(game, cursor, slot->f0);
        const Ptr<Object_0885EFEC> node = func_088294D0(game, object);
        const u32 value = slot->f0;
        frame.close();
        func_0885EFEC(game, node, value != 0u ? value + 0x18u : 0u);
    }
}

// When a2 > 0 (signed): fills a stack holder with 0x088297A8(holder), takes its object (null check 0x08A5BB7C), gets
// 0x088294D0(object), destroys the holder (guest::holder_destroy) and passes the result with source = 0 to 0x0885E18C.
GT_FUNCTION(0x088298E8u, MOrganizer_setBufferDecryptManager, Void, (Game &game, u32, u32 source, s32 count)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    if (count <= 0) return;
    mOrganizer_holder_from(game, &holder, source);
    const Ptr<Object_0881B068> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 item = func_088294D0(game, object);
    gt_core_holder_destroy(game, &holder);
    func_0885E18C(game, item, 0u);
}

// If a2 < 2 (signed) returns at once. Otherwise: takes an item from a stack holder via 0x088297A8/0x088294D0 (null checks
// with 0x08A5BB7C), and if *a3 is set, a second item via 0x08847008/0x08846E50; then calls vtable+0x3C of the object at a3+4
// and finally 0x0885F844(item, second item or 0, that result).
GT_FUNCTION(0x0882B5ACu, MOrganizer_replaceNextGridWithSort, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_0882B5AC_3> pair)) {
    GT_FRAME(0x30u);
    if (count < 2) return;
    GT_LOCAL(u32, probe, 4u);
    mOrganizer_holder_from(game, &probe, source);
    const Ptr<Object_0881B068> object = probe;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E41C> item = func_088294D0(game, object);
    gt_core_holder_destroy(game, &probe);
    Ptr<Object_0885F844_1> second = 0u;
    if (pair->f0 != 0u) {
        GT_LOCAL(u32, inner_slot, 0u);
        mRaceParameter_holder_from(game, &inner_slot, pair);
        const u32 inner = inner_slot;
        if (inner == 0u) gt_core_null_object_check(game);
        second = func_08846E50(game, inner);
        gt_core_holder_destroy(game, &inner_slot);
    }
    const u32 target = pair->target;
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0x3Cu, {target});
    sort_next_grid(game, item, second);
}

// Sets the object's vtable to 0x08CBBBC0 and clears +0x14; if the entry at +0x1C is set, calls its vtable slot 0 with
// (entry, word(object+0x18)) and clears both words; then tail-calls 0x08A2A4B0(object).
GT_FUNCTION(0x0882C16Cu, mOrganizer_destroy_2, Word, (Game &game, Ptr<mOrganizer> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_of_mOrganizer;
        object->f14 = 0u;
        const u32 entry = object->holder_slot.holder;
        if (entry != 0u) {
            call_virtual(game, entry, 0u, {entry, object->holder_slot.f0});
            object->holder_slot.holder = 0u;
            object->holder_slot.f0 = 0u;
        }
    }
    return func_08A2A4B0(game, pointer_cast<mGameObjectManager>(object));
}

// Same initialisation as 0x0882C16C (vtable 0x08CBBBC0, +0x14 cleared, entry at +0x1C released through its vtable slot 0),
// then tail-calls 0x08A2A4B0(object).
GT_FUNCTION(0x0882C1D0u, mOrganizer_destroy, Word, (Game &game, Ptr<mOrganizer> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_of_mOrganizer;
        object->f14 = 0u;
        const u32 entry = object->holder_slot.holder;
        if (entry != 0u) {
            call_virtual(game, entry, 0u, {entry, object->holder_slot.f0});
            object->holder_slot.holder = 0u;
            object->holder_slot.f0 = 0u;
        }
    }
    return func_08A2A4B0(game, pointer_cast<mGameObjectManager>(object));
}

// Calls 0x08A0FD20(out, 0x08CF6ED8), then tail-calls 0x08835334(out, source).
GT_FUNCTION(0x088354ACu, mRaceFadeActor_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    {
        GT_FRAME(0x10u);
        func_08A0FD20(game, out, &g_empty_holder);
    }
    mRaceFadeActor_take_or_empty(game, out, source);
}

// Initialises the object at a0: 0x08A0FDD8(object), vtable 0x08CBDDE8, +0x38 = 0x08CBDFB4, +0x78 = 0, 0x08829680(object+0x7C,
// 0x08CF6ED8), float +0x84 = 4.0, bytes +0x80 and +0x81 = 0.
GT_FUNCTION(0x08835550u, mRaceFadeActor_construct, Void, (Game &game, Ptr<mRaceFadeActor> object)) {
    GT_FRAME(0x10u);
    mActor_construct(game, pointer_cast<mActor>(object));
    object->method_table = methods_of_mRaceFadeActor;
    object->second_method_table = methods_08CBDFB4;
    object->target = 0u;
    func_08829680(game, address_of(object->source), &g_empty_holder);
    object->speed = 4.0f;
    put8(game, object + 0x80u, 0u);
    put8(game, object + 0x81u, 0u);
}

} // namespace gt::game
