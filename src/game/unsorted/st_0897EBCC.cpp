// Structured rewrites of functions from 0897EBCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = object, a2 = mode, a3 = pointer: mode 0 takes a handle from 0x0897E844, passes its 0x0897E2C8 answer with a frame
// holder to 0x08A6D2D4 and releases both holders; mode 1 takes the slot pointer's virtual +0x0C into a frame string,
// 0x0897E6A4 fills it and it is released. Any other mode leaves v0 = 1.
GT_FUNCTION(0x0897FFA4u, func_0897FFA4, Word, (Game &game, u32 object, u32 a1, u32 mode, u32 pointer)) {
    Frame frame(game, 0x40u);
    if (mode == 0u) {
        const u32 slot = frame.at(0xCu);
        func_0897E844(game, slot, a1);
        const u32 handle = word(game, slot);
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 handle_result = func_0897E2C8(game, handle);
        const u32 pending = frame.at(0x10u);
        func_08A6D2D4(game, pending, handle_result);
        if (object != pending) gt_core_holder_reset(game, object, word(game, pending));
        gt_core_holder_destroy(game, pending);
        return gt_core_holder_destroy(game, slot);
    } else if (mode == 1u) {
        const u32 slot = frame.at(8u);
        func_0897E844(game, slot, a1);
        const u32 handle = word(game, slot);
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 entry = word(game, pointer);
        if (entry == 0u) gt_core_null_object_check(game);
        call_virtual(game, entry, 0xCu, {frame.at(4u), entry});
        func_0897E6A4(game, handle, frame.at(4u));
        const u32 data = word(game, frame.at(4u));
        const u32 header = data - 0xCu;
        if (header != 0x08D74FD0u) {
            if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0)
                func_08B8542C(game, header);
        }
        return gt_core_holder_destroy(game, slot);
    } else {
        return 1u;
    }
}

// a0 = object, a2 = mode, a3 = pointer: mode 0 takes a handle from 0x0897E844, boxes its float at +0x200 with
// 0x08A87EEC into a frame holder and releases both holders; mode 1 takes the slot pointer's virtual +0x54 float into the
// handle's +0x200 and releases the handle. Any other mode leaves v0 = 1.
GT_FUNCTION(0x0898037Cu, func_0898037C, Word, (Game &game, u32 object, u32 a1, u32 mode, u32 pointer)) {
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        const u32 slot = frame.at(4u);
        func_0897E844(game, slot, a1);
        const u32 handle = word(game, slot);
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 out = frame.at(8u);
        adhoc_new_float_object(game, out, float_at(game, handle + 0x200u));
        if (object != out) gt_core_holder_reset(game, object, word(game, out));
        gt_core_holder_destroy(game, out);
        return gt_core_holder_destroy(game, slot);
    } else if (mode == 1u) {
        const u32 slot = frame.at(0u);
        func_0897E844(game, slot, a1);
        const u32 handle = word(game, slot);
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 entry = word(game, pointer);
        if (entry == 0u) gt_core_null_object_check(game);
        const float value = call_pointer(game, word(game, word(game, entry) + 0x54u), {entry}).f0;
        put_float(game, handle + 0x200u, value);
        return gt_core_holder_destroy(game, slot);
    } else {
        return 1u;
    }
}

// a0 = object, a2 = mode, a3 = slot: mode 0 takes a handle from 0x0897E844, passes its +0x120 to 0x08A6D2D4 into a frame
// holder and releases both; mode 1 takes the slot pointer's virtual +0x0C into a frame string, 0x08B855E0 copies it to
// self + 0x120, the mode byte goes at self + 0x1B4 and the string and holder are released. Any other mode leaves v0 = 1.
GT_FUNCTION(0x0898071Cu, func_0898071C, Word, (Game &game, u32 object, u32 a1, u32 mode, u32 slot)) {
    Frame frame(game, 0x40u);
    if (mode == 0u) {
        const u32 value_slot = frame.at(0xCu);
        func_0897E844(game, value_slot, a1);
        const u32 handle = word(game, value_slot);
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 pending = frame.at(0x10u);
        func_08A6D2D4(game, pending, handle + 0x120u);
        if (object != pending) gt_core_holder_reset(game, object, word(game, pending));
        gt_core_holder_destroy(game, pending);
        return gt_core_holder_destroy(game, value_slot);
    } else if (mode == 1u) {
        const u32 holder_slot = frame.at(8u);
        func_0897E844(game, holder_slot, a1);
        const u32 self = word(game, holder_slot);
        if (self == 0u) gt_core_null_object_check(game);
        const u32 pointer = word(game, slot);
        if (pointer == 0u) gt_core_null_object_check(game);
        call_virtual(game, pointer, 0xCu, {frame.at(4u), pointer});
        func_08B855E0(game, self + 0x120u, frame.at(4u));
        put8(game, self + 0x1B4u, mode);
        const u32 data = word(game, frame.at(4u));
        const u32 header = data - 0xCu;
        if (header != 0x08D74FD0u) {
            if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0)
                func_08B8542C(game, header);
        }
        return gt_core_holder_destroy(game, holder_slot);
    } else {
        return 1u;
    }
}

} // namespace gt::game
