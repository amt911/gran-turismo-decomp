// Structured rewrites of functions from 08B3F940 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Compares the 6 bytes at self + 0x10 with zero via guest::memcmp; returns 1 when all are zero, else 0.
GT_FUNCTION(0x08B3F940u, is_key_equal_2, Word, (Game &game, Ptr<Object_08B3F7CC> self, Ptr<Object_08838DA8_1> reference)) {
    GT_FRAME(0x10u);
    const u32 mismatch = gt_libc_memcmp(game, self + 0x10u, reference, 6u);
    return mismatch < 1u ? 1u : 0u;
}

// Stores the byte-swapped low half of value at halfword [self + 2].
GT_FUNCTION(0x08B3FA3Cu, func_08B3FA3C, Void, (Game &game, Ptr<Object_08B3FA3C> self, u32 value)) {
    self->f2 = (value & 0xFFFFu) >> 8 | (value & 0xFFu) << 8;
}

// While the word at 0x08D69500 is non-zero: calls 0x08B40148 on self, then 0x08B2E2B8(0x3E80). v0 ends as that word.
GT_FUNCTION(0x08B40860u, wait_until_flag_clears, Word, (Game &game, Ptr<Object_08B40148> self)) {
    GT_FRAME(0x10u);
    u32 pending = g_global_thread_object;
    while (pending != 0u) {
        func_08B40148(game, self);
        sleep_microseconds(game, 0x3E80u);
        pending = g_global_thread_object;
    }
    return pending;
}

// Builds a 4-byte descriptor at frame+0, fills [out + 8] with the (v0, v1) pair from the object's vtable slot 0x3C,
// then calls the object's vtable slot 0x64(self, out, descriptor, flag).
GT_FUNCTION(0x08B42618u, apply_value_descriptor_to_device, Word, (Game &game, Ptr<Object_08B08450> self, Ptr<Object_08B42618_1> value, Ptr<Object_08B42618_2> out, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x40u);
    const Ptr<Object_08B46270> member = self->owner;
    const GuestResult both = call_virtual(game, member, 0x3Cu, {member});
    out->f8 = both.v0;
    out->fC = both.v1;
    GT_LOCAL(Object_08B3F7CC, descriptor, 0u);
    func_08B3FF90(game, &descriptor, value + 0x12u);
    func_08B3FA3C(game, pointer_cast<Object_08B3FA3C>(&descriptor), 0x4E9Du);
    const Ptr<Object_08B46270> member_again = self->owner;
    return call_virtual(game, member_again, 0x64u, {member_again, out, address_of(descriptor), flag}).v0;
}

// 64-bit difference: the (v1:v0) that 0x08B2E05C(self) returns, minus the 64-bit value at self + 0x4890, borrow included.
GT_FUNCTION(0x08B462B8u, Class_08CDAAB8_get_elapsed_time, DoubleWord, (Game &game, Ptr<Object_08B46270> self)) {
    GT_FRAME(0x10u);
    const u64 time = func_08B2E05C(game);
    const u64 base = self->base_time_low | static_cast<u64>(self->base_time_high) << 32;
    const u64 diff = time - base;
    return pair(static_cast<u32>(diff), static_cast<u32>(diff >> 32));
}

// Virtual call through the object's vtable (+0xA4) with a1 = -1, then continues at 08B1FDA4 with a0 = object + 0x2C.
GT_FUNCTION(0x08B46628u, func_08B46628, Void, (Game &game, Ptr<Object_08B46270> self)) {
    {
        GT_FRAME(0x10u);
        call_virtual(game, self, 0xA4u, {self, 0xFFFFFFFFu});
    }
    func_08B1FDA4(game, address_of(self->record_map));
}

// When the word at +0x4898 of self is not negative: calls platform::net_adhocctl_del_handler with that word as a0, then stores -1 there.
GT_FUNCTION(0x08B46880u, remove_adhocctl_handler, Void, (Game &game, Ptr<Object_08B46270> self)) {
    GT_FRAME(0x10u);
    const u32 handle = self->handler_handle;
    if (static_cast<s32>(handle) >= 0) {
        platform::net_adhocctl_del_handler(game, handle);
        self->handler_handle = 0xFFFFFFFFu;
    }
}

// Calls 0x08B47AD4(self, size), then tail-calls guest::memcpy(self + 0x18, buffer, the halfword at self).
GT_FUNCTION(0x08B47AE8u, set_payload, Void, (Game &game, Ptr<Object_08B47AE8> self, Ptr<u8> buffer, u32 value)) {
    {
        GT_FRAME(0x10u);
        func_08B47AD4(game, address_of(self->f0), value);
    }
    gt_libc_memcpy(game, address_of(self->f18), buffer, self->f0);
}

// Stores the vtable 0x08CDAB78 at [self], sets the subobject vtables at self+0x2C (0x08CDAC38) and self+0xC
// (0x08CDAC48) through 0x08B1FD74, then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08B48748u, Class_08CDAB78_destroy_and_free, Void, (Game &game, Ptr<Object_08B47C50> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CDAB78;
        self->f2C.method_table = methods_08CDAC38;
        func_08B1FD74(game, address_of(self->f2C));
        self->fC.method_table = methods_08CDAC48;
        func_08B1FD74(game, address_of(self->fC));
    }
    operator_delete(game, self);
}

// When byte self[4] is set and the object self[0] is non-null, guest::free(object) runs; then byte self[4] and
// the word self[0] are cleared. v0 is 0 unless that call ran (then its result).
GT_FUNCTION(0x08B487B8u, release_owned_buffer_2, Void, (Game &game, Ptr<Object_08B487AC> self)) {
    GT_FRAME(0x10u);
    if (self->is_loaded != 0u) {
        const Ptr<Object_08B489D0> object = self->owned_buffer;
        if (object != 0u) gt_libc_free(game, object);
    }
    self->is_loaded = 0u;
    self->owned_buffer = 0u;
}

} // namespace gt::game
