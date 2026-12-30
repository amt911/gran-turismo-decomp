// Functions that share the helpers of this file.
#include "gt/globals/08CA5.hpp"
#include "gt/types/089A.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The object held by `holder`, which is filled from `source`; an empty one is reported.
u32 fetch_object_066(Game &game, u32 holder, u32 source) {
    mRenderContext_holder_from(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

// Stores the new value of `result` in `slot` and lets go of the two temporary holders.
void return_value_066(Game &game, u32 slot, u32 result, u32 holder) {
    if (slot != result) gt_core_holder_reset(game, slot, word(game, result));
    gt_core_holder_destroy(game, result);
    gt_core_holder_destroy(game, holder);
}

} // namespace

// Script property accessor for the flag byte at +0x200: mode 0 returns it in `slot` as an integer object, mode > 0
// sets it from the first item's virtual +0x3C.
GT_FUNCTION(0x089ADB38u, mRenderContext_clear, Void, (Game &game, u32 slot, u32 source, u32 mode, Ptr<Object_089ADB38_3> items)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, result, 0u);
    GT_LOCAL(u32, holder, 4u);
    if (mode == 0u) {
        const Ptr<Object_089ADB38_object> object = fetch_object_066(game, address_of(holder), source);
        const Ptr<Object_089ADB38_info> info = object->f14;
        const u32 flag = info->f200 != 0u ? 1u : 0u;
        adhoc_new_integer_object(game, address_of(result), flag);
        return_value_066(game, slot, address_of(result), address_of(holder));
    } else if (signed_of(mode) > 0) {
        const Ptr<Object_089ADB38_object_v2> object = fetch_object_066(game, address_of(holder), source);
        const u32 item = items->f0;
        const Ptr<Object_089ADB38_info_v2> info = object->f14;
        if (item == 0u) gt_core_null_object_check(game);
        const u32 flag = call_virtual(game, item, 0x3Cu, {item}).v0 != 0u ? 1u : 0u;
        info->f200 = flag;
        gt_core_holder_destroy(game, &holder);
    }
}

// Script property accessor through 0x089775D8 / 0x08977610: mode 0 returns the value in `slot` as a float object,
// mode > 0 sets it from the first item's virtual +0x54.
GT_FUNCTION(0x089ADD40u, mRenderContext_time_after_last_input, Void, (Game &game, u32 slot, u32 source, u32 mode, Ptr<Object_089ADD40_3> items)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, result, 0u);
    GT_LOCAL(u32, holder, 4u);
    if (mode == 0u) {
        const Ptr<Object_089ADD40_object> object = fetch_object_066(game, address_of(holder), source);
        const float value = get_time_after_last_input(game, object->f14);
        adhoc_new_float_object(game, address_of(result), value);
        return_value_066(game, slot, address_of(result), address_of(holder));
    } else if (signed_of(mode) > 0) {
        const Ptr<Object_089ADD40_object_v2> object = fetch_object_066(game, address_of(holder), source);
        const u32 item = items->f0;
        const Ptr<Object_08977610> info = object->f14;
        // The check's f0 stays for a method that sets none.
        if (item == 0u) float_before(game, call_address(game, 0x08A5BB7Cu, {text_08CA50BC}).f0);
        const float value = call_virtual(game, item, 0x54u, {item}).f0;
        set_time_after_last_input(game, info, value);
        gt_core_holder_destroy(game, &holder);
    }
}

// Script property accessor for the float at +0x170: mode 0 returns it in `slot` as a float object, mode > 0 sets it
// from the first item's virtual +0x54.
GT_FUNCTION(0x089ADE38u, mRenderContext_cursor_speed_ratio, Void, (Game &game, u32 slot, u32 source, u32 mode, Ptr<Object_089ADE38_3> items)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, result, 0u);
    GT_LOCAL(u32, holder, 4u);
    if (mode == 0u) {
        const Ptr<Object_089ADE38_object> object = fetch_object_066(game, address_of(holder), source);
        const Ptr<Object_089ADE38_info> info = object->f14;
        adhoc_new_float_object(game, address_of(result), info->f170);
        return_value_066(game, slot, address_of(result), address_of(holder));
    } else if (signed_of(mode) > 0) {
        const Ptr<Object_089ADE38_object_v2> object = fetch_object_066(game, address_of(holder), source);
        const u32 item = items->f0;
        const Ptr<Object_089ADE38_info_v2> info = object->f14;
        // The check's f0 stays for a method that sets none.
        if (item == 0u) float_before(game, call_address(game, 0x08A5BB7Cu, {text_08CA50BC}).f0);
        const float value = call_virtual(game, item, 0x54u, {item}).f0;
        info->f170 = value;
        gt_core_holder_destroy(game, &holder);
    }
}

} // namespace gt::game
