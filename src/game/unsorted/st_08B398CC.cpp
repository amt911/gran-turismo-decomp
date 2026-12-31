// Structured rewrites of functions from 08B398CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B398CC {

using namespace gt::game::structured;

namespace {

// Copy-and-swap of the handle pair at `slot` (new payload at +4) with the held payload at `held_at`: the old payload
// loses a reference (slot +4 of its vtable runs at zero), the new one gains one and is stored, then 08C50CCC destroys `slot`.
static void swap_handle(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 held_at) {
    const u32 old = word(rt, held_at);
    if (old != 0u) {
        const u32 left = word(rt, old + 4u) - 1u;
        put(rt, old + 4u, left);
        if (left == 0u) call_virtual(rt, ctx, old, 4u, {old});
    }
    const u32 fresh = word(rt, slot + 4u);
    if (fresh != 0u) {
        put(rt, held_at, fresh);
        put(rt, fresh + 4u, word(rt, fresh + 4u) + 1u);
    }
    call(rt, ctx, 0x08C50CCCu, {slot});
}

} // namespace

} // namespace st_08B398CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B398CC;

// (self): when word +0x58 is set calls 0x08B2CE7C(word +0x5C, that word); then when word +4 is set tail-calls
// 0x08B2CE7C(word +0x5C, that word); otherwise returns word +4.
GT_FUNCTION(0x08B3E5F8u, free_held_blocks, Void, (Game &game, Ptr<Object_08B3E5F8> self)) {
    GT_FRAME(0x10u);
    const u32 first = self->f58;
    if (first != 0u) free_block_3(game, self->block_pointer, first);
    const u32 second = self->f4;
    if (second != 0u) {
        const u32 owner = self->block_pointer;
        frame.close();
        free_block_3(game, owner, second);
        return;
    }
}

// (self): tail-calls 0x08B79A88(word +0x58, word +4, word +0xC), returns self.
GT_FUNCTION(0x08B3E65Cu, func_08B3E65C, Void, (Game &game, Ptr<Object_08B3E65C> self)) {
    gt_libc_memcpy(game, self->copy_buffer, pointer_cast<u8>(self->buffer), self->size);
}

// (self): returns 1 when guest::memcmp(word +4, word +0x58, word +0xC) is non-zero, else 0.
GT_FUNCTION(0x08B3E6BCu, has_buffer_mismatch, Word, (Game &game, Ptr<Object_08B3E65C> self)) {
    GT_FRAME(0x10u);
    const u32 compared = gt_libc_memcmp(game, self->buffer, self->copy_buffer, self->size);
    return compared != 0u ? 1u : 0u;
}

// (self): calls 0x08B3FA98(self + 0x12) then tail-calls 0x08B3E788(self).
GT_FUNCTION(0x08B3F478u, reset_both_records, Void, (Game &game, Ptr<Object_08B3E788> self)) {
    {
        GT_FRAME(0x10u);
        reset_record_2(game, address_of(self->record));
    }
    reset_record_3(game, self);
}

// (self): compares the 6-byte key at self+0x10 with an all-zero key on the frame; returns 1 when guest::memcmp reports a
// difference, 0 when the keys are equal.
GT_FUNCTION(0x08B3F910u, has_nonzero_key, Word, (Game &game, Ptr<Object_08B3F7CC> self)) {
    GT_FRAME(0x20u);
    const u32 key_at = frame.at(0u);
    put(game, key_at, 0u);
    put16(game, key_at + 4u, 0u);
    const u32 compared = gt_libc_memcmp(game, self + 0x10u, key_at, 6u);
    return compared != 0u ? 1u : 0u;
}

// (self, argument, raw): calls 0x08B3F838(self, argument, raw), then 0x08B3FA3C(self, raw & 0xFFFF), then tail-calls
// 0x08B3F7A8(self, 2).
GT_FUNCTION(0x08B3FF44u, func_08B3FF44, Void, (Game &game, Ptr<u8> self, u32 second, u32 raw)) {
    const u32 masked = raw & 0xFFFFu;
    {
        GT_FRAME(0x10u);
        clear_record_words_and_bytes(game, self);
        func_08B3FA3C(game, pointer_cast<Object_08B3FA3C>(self), masked);
    }
    func_08B3F7A8(game, pointer_cast<Object_08B3F7A8>(self));
}

// (self): resets the state record: -1 at +0x93C and +0xC0, zeroes the fields between, calls 0x08B3EAE4(self + 0x154),
// memsets +0x454, +0x654 (0x200 bytes) and +0x854 (0x80 bytes) to zero, clears +0x8D8, then tail-calls 0x08B3EBFC(self + 0x8DC).
GT_FUNCTION(0x08B3FF98u, reset_state_record, Word, (Game &game, Ptr<Object_08B08450> self)) {
    {
        GT_FRAME(0x10u);
        self->record_id = 0xFFFFFFFFu;
        for (u32 k = 0u; k < 8u; ++k) self->timestamps[k] = 0u;
        self->request_id = 0xFFFFFFFFu;
        self->busy_flag = 0u;
        self->owner = 0u;
        self->fB4 = 0u;
        for (u32 k = 0u; k < 5u; ++k) self->flags[k] = 0u;
        self->fBC = 0u;
        self->pass_count = 0u;
        self->throttle_state = 0u;
        self->group_limit = 0u;
        self->slot_kind = 0u;
        self->scale = 0u;
        self->current_value = 0u;
        self->search_flag = 0u;
        self->f988 = 0u;
        self->f98C = 0u;
        clear_all_entries(game, self + 0x154u);
        gt_libc_memset(game, self + 0x454u, 0u, 0x200u);
        gt_libc_memset(game, self + 0x654u, 0u, 0x200u);
        gt_libc_memset(game, address_of(self->table.used_flags[0u]), 0u, 0x80u);
        self->table.used_count = 0u;
    }
    return clear_slot_map(game, address_of(self->slot_map));
}

// (self): calls 0x08B40238(self) and stores the low byte of its result at self + 0xB6; returns that result.
GT_FUNCTION(0x08B402ACu, update_cached_byte, Void, (Game &game, Ptr<Object_08B08450> self)) {
    GT_FRAME(0x10u);
    const u32 result = check_object_method_agreement(game, self);
    self->flags[0u] = result;
}

} // namespace gt::game
