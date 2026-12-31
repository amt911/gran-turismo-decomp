// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08B1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Resets `target` from `temporary` when they differ, then destroys `temporary`; returns the destroy result.
u32 assign_and_destroy_362(Game &game, u32 target, u32 temporary) {
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

enum class Store { Word, Half, Byte, Float };

// Stores the result of virtual slot `slot` of the object at `source + offset` into `self + 0x14`.
u32 store_virtual_at_14(Game &game, u32 self, u32 source, u32 offset, u32 slot, Store kind) {
    GT_FRAME(0x10u);
    const u32 object = word(game, source + offset);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult value = call_virtual(game, object, slot, {object});
    switch (kind) {
    case Store::Word: put(game, self + 0x14u, value.v0); break;
    case Store::Half: put16(game, self + 0x14u, value.v0); break;
    case Store::Byte: put8(game, self + 0x14u, value.v0); break;
    case Store::Float: put_float(game, self + 0x14u, value.f0); break;
    }
    return value.v0;
}

} // namespace

// Stores into the holder `self` a new boolean object with the answer of func_08B09818 for the global service.
GT_FUNCTION(0x08A2F858u, MPDINetwork_isOnline, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 value = func_08B09818(game, g_pdi_network);
    adhoc_new_bool_object(game, address_of(local_0), value);
    return assign_and_destroy_362(game, self, address_of(local_0));
}

// Stores into the holder `self` a new integer object with the field +0x12A8 of the service's job data.
GT_FUNCTION(0x08A30418u, MPDINetwork_getAdHocMatchingMyIndex, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A30418_jobs> jobs = func_08B09A04(game, g_pdi_network);
    adhoc_new_integer_object(game, address_of(local_0), jobs->my_index);
    return assign_and_destroy_362(game, self, address_of(local_0));
}

// Stores into the holder `self` a new boolean object with the flag byte +5 of the service's job data.
GT_FUNCTION(0x08A30870u, MPDINetwork_isAdHocMatchingHost, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A30870_jobs> jobs = func_08B09A04(game, g_pdi_network);
    adhoc_new_bool_object(game, address_of(local_0), jobs->is_host);
    return assign_and_destroy_362(game, self, address_of(local_0));
}

// Stores into the holder `self` an integer object: the byte read by 0x08B31950 when it succeeds, else 0.
GT_FUNCTION(0x08A30DACu, MNetworkInterface_isDeviceWireless, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (func_08B31950(game, &g_network_manager, &local_0) != 0u) {
        adhoc_new_integer_object(game, address_of(local_8), local_0);
        return assign_and_destroy_362(game, self, address_of(local_8));
    } else {
        adhoc_new_integer_object(game, address_of(local_4), 0u);
        return assign_and_destroy_362(game, self, address_of(local_4));
    }
}

// Stores into the holder `self` the object that 0x08A76AAC makes from 0x08CF6ED8.
GT_FUNCTION(0x08A30E98u, MNetworkInterface_getNatInfo, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Holder_copy_2(game, address_of(local_0), &g_empty_holder);
    return assign_and_destroy_362(game, self, address_of(local_0));
}

// Stores into the holder `self` the object that 0x08A6D2D4 makes from the string at 0x08CFF348.
GT_FUNCTION(0x08A31B0Cu, MHttp3_formUrlEncode, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    StringObject_make(game, &local_0, &g_global_string_object);
    return assign_and_destroy_362(game, self, address_of(local_0));
}

// Stores into self (+0x14) the word result of virtual slot 0x4C of the object held by a1; hInt_assign_value_2 with other constants.
GT_FUNCTION(0x08A5F7ACu, hUInt_assign_value, Word, (Game &game, Ptr<hUInt> self, u32 source)) {
    return store_virtual_at_14(game, self, source, 0u, 0x4Cu, Store::Word);
}

// Stores into self (+0x14) the word result of virtual slot 0x3C of the object held by a1; hUInt_assign_value with other constants.
GT_FUNCTION(0x08A8583Cu, hInt_assign_value, Word, (Game &game, Ptr<hInt> self, u32 source)) {
    return store_virtual_at_14(game, self, source, 0u, 0x3Cu, Store::Word);
}

// Updates the timing state of `self`, clamps and stores the quantised value, then finishes and returns the unlock result.
GT_FUNCTION(0x08B1BD50u, update_elapsed_timing, Word, (Game &game, Ptr<Object_08B1BD50> self)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, self);
    const float value = get_elapsed_fraction(game, address_of(self->elapsed_timer));
    func_08B1BBEC(game, address_of(self->f28));
    const float pending = self->pending_elapsed;
    const float previous = self->previous_elapsed;
    const float scaled = psp_mul(value, 64.0f);
    const float quantised = psp_mul(static_cast<float>(static_cast<s32>(truncated_word(scaled))), 0.015625f);
    self->elapsed_delta = (value + pending) - previous;
    if (1.0f <= pending || previous < value) {
        float clamped = quantised;
        if (clamped < 0.0f) clamped = 0.0f;
        else if (!(clamped < 1.0f)) clamped = 1.0f;
        self->clamped_elapsed = clamped;
    } else {
        self->elapsed_delta = 0.0f;
    }
    self->previous_elapsed = value;
    self->pending_elapsed = 0.0f;
    func_08B1BC8C(game, address_of(self->f78));
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

// Stores into self (+0x14) the word result of virtual slot 0x3C of the object held by a1; hUInt_assign_value with other constants.
GT_FUNCTION(0x08B86B68u, hInt_assign_value_2, Word, (Game &game, Ptr<hInt> self, u32 source)) {
    return store_virtual_at_14(game, self, source, 0u, 0x3Cu, Store::Word);
}

} // namespace gt::game
