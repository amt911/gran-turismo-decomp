// Structured rewrites of functions from 08B456D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B456D0 {

using namespace gt::game::structured;

} // namespace st_08B456D0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B456D0;

// Calls 0x08B3F8C0(a0 + 0x76, a0 + 0x70) and returns a0 + 0x76.
GT_FUNCTION(0x08B462F8u, Class_08CDAAB8_build_key_from_address, Word, (Game &game, Ptr<Object_08B46270> base)) {
    GT_FRAME(0x10u);
    set_six_byte_key(game, base + 0x76u, base + 0x70u);
    return base + 0x76u;
}

// a0 = self, a1 = object: when 0x08B47CE0(self, object) is non-zero, walks the eight 0x16-byte records at self + 0x489C
// until 0x08B3F910(record) answers 0 and calls 0x08B3F7CC(record, object + 0x1A). Returns the first answer.
GT_FUNCTION(0x08B46444u, Class_08CDAAB8_store_name_in_free_slot, Word, (Game &game, Ptr<Object_08B46270> self, Ptr<Object_08B46444_1> object)) {
    GT_FRAME(0x20u);
    const u32 found = Class_08CDAB78_invoke_callback(game, pointer_cast<Object_08B47C50>(self), object);
    if (found != 0u) {
        Ptr<Object_08B3F7CC> record = self + 0x489Cu;
        for (u32 index = 0u; index != 8u; ++index) {
            if (has_nonzero_key(game, record) == 0u) {
                copy_record_4(game, record, address_of(object->name));
                break;
            }
            ++record;
        }
    }
    return found;
}

// Constructor of the 0x08CDAAB8 object: 0x08B485C8(self), the vtable, the parts at +0x48 and +0x76, the status from
// 0x08B2E05C stored at +0x4890..+0x4898, eight 0x16-byte records at +0x489C initialised, 0x08B1FDA4(self + 0x2C), six
// bytes at +0x70 cleared, then memset(self + 0x8D, 0, 0x4800) tail-called.
GT_FUNCTION(0x08B47588u, Class_08CDAAB8_construct, Void, (Game &game, Ptr<Object_08B46270> self)) {
    {
        GT_FRAME(0x20u);
        Class_08CDAB78_construct(game, pointer_cast<Object_08B47C50>(self));
        self->method_table = pointer_cast<Object_08B400F0_table>(methods_08CDAAB8);
        LightMutex_create(game, address_of(self->mutex));
        reset_record_2(game, self + 0x76u);
        put8(game, self + 0x8Cu, 0u);
        const u64 status = func_08B2E05C(game);
        self->base_time_low = static_cast<u32>(status);
        self->base_time_high = static_cast<u32>(status >> 32);
        self->handler_handle = 0xFFFFFFFFu;
        Ptr<Object_08B3F7CC> record = self + 0x489Cu;
        for (u32 index = 0u; index != 8u; ++index) {
            reset_record_2(game, record);
            ++record;
        }
        func_08B1FDA4(game, address_of(self->record_map));
        for (u32 offset = 0u; offset != 6u; ++offset) put8(game, self + 0x70u + offset, 0u);
    }
    gt_libc_memset(game, self + 0x8Du, 0u, 0x4800u);
}

// a0 = container (virtual slot 0x14 runs first, slot 0x18 last), a1 = key, a2/a3 = two contexts given the entry's blocks
// at +4 / +0x1A through 0x08B3F7CC. The list starts at container + 0x30 and follows its +8 links; the entry whose first
// word equals the key wins. Returns 1 on a hit, 0 otherwise.
GT_FUNCTION(0x08B47708u, find_entry_and_copy_contexts, Word, (Game &game, Ptr<Object_08B46270> container, u32 key, Ptr<Object_08B3F7CC> first_context, Ptr<Object_08B3F7CC> second_context)) {
    GT_FRAME(0x20u);
    call_virtual(game, container, 0x14u, {container});
    for (Ptr<Object_08B464E0_node> node = pointer_cast<Object_08B464E0_node>(container->record_map.head); node != 0u; node = node->next) {
        const Ptr<Object_08B464E0_item> entry = node->item;
        if (key != entry->key) continue;
        if (first_context != 0u) copy_record_4(game, first_context, address_of(entry->first_context));
        if (second_context != 0u) copy_record_4(game, second_context, address_of(entry->second_context));
        call_virtual(game, container, 0x18u, {container});
        return 1u;
          // v0 = 1 set after the call (the caller sees it either way)
    }
    call_virtual(game, container, 0x18u, {container});
    return 0u;
}

// Resets the object at a0: clears words +4, +8, +0x18..+0x24, +0x38, +0x40/+0x44 and byte +0x3C, runs 0x08B1FDA4 on
// self + 0xC and stores a1 at +0x28. Returns 1.
GT_FUNCTION(0x08B47C50u, Class_08CDAB78_reset_state, Word, (Game &game, Ptr<Object_08B47C50> self, u32 value)) {
    GT_FRAME(0x10u);
    self->f4 = 0u;
    self->f8 = 0u;
    func_08B1FDA4(game, address_of(self->fC));
    self->f40 = 0u;
    self->f44 = 0u;
    self->f28 = value;
    self->f18 = 0u;
    self->f1C = 0u;
    self->callback = 0u;
    self->callback_arg = 0u;
    self->f38 = 0u;
    self->f3C = 0u;
    return 1u;
}

// If self (a0) has a function at +0x20, calls it with a1 as its first argument and self + 0x24 as its second; returns 1
// in v0 on entry, or the callee's v0 when it ran.
GT_FUNCTION(0x08B47CE0u, Class_08CDAB78_invoke_callback, Word, (Game &game, Ptr<Object_08B47C50> self, Ptr<Object_08B46444_1> argument1)) {
    GT_FRAME(0x10u);
    const u32 function = self->callback;
    if (function == 0u) return 1u;
    low_word_before(game, 1u);
    return call_address(game, function, {argument1, self->callback_arg}).v0;
}

} // namespace gt::game

