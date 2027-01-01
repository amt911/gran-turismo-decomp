// Structured rewrites of functions from 0897EBCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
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
GT_FUNCTION(0x0897FFA4u, mToolTipFace_localized_text_page, Word, (Game &game, u32 object, u32 source, u32 mode, Ptr<Object_0897FFA4_3> pointer)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        GT_LOCAL(u32, slot, 0xCu);
        mToolTipFace_holder_from(game, address_of(slot), source);
        const u32 handle = slot;
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 handle_result = func_0897E2C8(game, handle);
        GT_LOCAL(u32, pending, 0x10u);
        StringObject_make(game, &pending, handle_result);
        if (object != address_of(pending)) gt_core_holder_reset(game, object, pending);
        gt_core_holder_destroy(game, &pending);
        return gt_core_holder_destroy(game, &slot);
    } else if (mode == 1u) {
        GT_LOCAL(u32, slot, 8u);
        mToolTipFace_holder_from(game, address_of(slot), source);
        const Ptr<Object_0897E6A4> handle = slot;
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 entry = pointer->entry;
        if (entry == 0u) gt_core_null_object_check(game);
        call_virtual(game, entry, 0xCu, {address_of(local_4), entry});
        func_0897E6A4(game, handle, &local_4);
        const u32 data = local_4;
        const u32 header = data - 0xCu;
        if (header != &g_empty_string_sentinel) {
            if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, header);
        }
        return gt_core_holder_destroy(game, &slot);
    } else {
        return 1u;
    }
}

// a0 = object, a2 = mode, a3 = pointer: mode 0 takes a handle from 0x0897E844, boxes its float at +0x200 with
// 0x08A87EEC into a frame holder and releases both holders; mode 1 takes the slot pointer's virtual +0x54 float into the
// handle's +0x200 and releases the handle. Any other mode leaves v0 = 1.
GT_FUNCTION(0x0898037Cu, mToolTipFace_velocity, Word, (Game &game, u32 object, u32 source, u32 mode, Ptr<Object_0898037C_3> pointer)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, slot, 4u);
        mToolTipFace_holder_from(game, address_of(slot), source);
        const Ptr<Object_0898037C_handle> handle = slot;
        if (handle == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, out, 8u);
        adhoc_new_float_object(game, address_of(out), handle->f200);
        if (object != address_of(out)) gt_core_holder_reset(game, object, out);
        gt_core_holder_destroy(game, &out);
        return gt_core_holder_destroy(game, &slot);
    } else if (mode == 1u) {
        GT_LOCAL(u32, slot, 0u);
        mToolTipFace_holder_from(game, address_of(slot), source);
        const Ptr<Object_0898037C_handle_v2> handle = slot;
        if (handle == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0898037C_entry> entry = pointer->entry;
        if (entry == 0u) gt_core_null_object_check(game);
        const float value = call_pointer(game, entry->method_table->f54, {entry}).f0;
        handle->f200 = value;
        return gt_core_holder_destroy(game, &slot);
    } else {
        return 1u;
    }
}

// a0 = object, a2 = mode, a3 = slot: mode 0 takes a handle from 0x0897E844, passes its +0x120 to 0x08A6D2D4 into a frame
// holder and releases both; mode 1 takes the slot pointer's virtual +0x0C into a frame string, 0x08B855E0 copies it to
// self + 0x120, the mode byte goes at self + 0x1B4 and the string and holder are released. Any other mode leaves v0 = 1.
GT_FUNCTION(0x0898071Cu, mToolTipFace_font, Word, (Game &game, u32 object, u32 source, u32 mode, Ptr<Object_0898071C_3> slot)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        GT_LOCAL(u32, value_slot, 0xCu);
        mToolTipFace_holder_from(game, address_of(value_slot), source);
        const Ptr<Object_0898071C_handle> handle = value_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, pending, 0x10u);
        StringObject_make(game, &pending, address_of(handle->font_name));
        if (object != address_of(pending)) gt_core_holder_reset(game, object, pending);
        gt_core_holder_destroy(game, &pending);
        return gt_core_holder_destroy(game, &value_slot);
    } else if (mode == 1u) {
        GT_LOCAL(u32, holder_slot, 8u);
        mToolTipFace_holder_from(game, address_of(holder_slot), source);
        const Ptr<Object_0898071C_self> self = holder_slot;
        if (self == 0u) gt_core_null_object_check(game);
        const u32 pointer = slot->f0;
        if (pointer == 0u) gt_core_null_object_check(game);
        call_virtual(game, pointer, 0xCu, {address_of(local_4), pointer});
        String_assign(game, address_of(self->font_name), &local_4);
        self->mode = mode;
        const u32 data = local_4;
        const u32 header = data - 0xCu;
        if (header != &g_empty_string_sentinel) {
            if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, header);
        }
        return gt_core_holder_destroy(game, &holder_slot);
    } else {
        return 1u;
    }
}

} // namespace gt::game
