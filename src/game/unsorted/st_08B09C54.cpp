// Structured rewrites of functions from 08B09C54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D47.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08B1F7B4(0x08D47414, self + 0x2C) when self is non-null; returns self (v0) otherwise.
GT_FUNCTION(0x08B09C54u, remove_from_global_list_2, Word, (Game &game, u32 self)) {
    if (self == 0u) return self;
    return remove_node_if_present_locked(game, &g_global_list, self + 0x2Cu);
}

// Calls 0x08B09264(self, value), then tail-calls 0x08B09298(self, value).
GT_FUNCTION(0x08B0A0CCu, reset_and_copy_ten_words_2, Void, (Game &game, Ptr<Object_088D4768_1> self, Ptr<Object_088D45D8_1> value)) {
    {
        GT_FRAME(0x10u);
        clear_ten_words(game, self);
    }
    copy_ten_words(game, self, value);
}

// Tail-calls 0x08B1F9B4(0x08D47414, self + 0x2C) when self is non-null; returns self (v0) otherwise.
GT_FUNCTION(0x08B0A1CCu, append_node_if_present, Word, (Game &game, Ptr<Object_088E49C8_1> self)) {
    if (self == 0u) return self;
    return append_node_locked_2(game, &g_global_list, address_of(self->node));
}

// Under the mutex at self+0x48 (guest::heap_lock / guest::heap_unlock), walks the 16-slot ring at self from index +4 toward
// head +0 for steps steps; returns the +8 word of the slot reached when the steps run out, 0 otherwise.
GT_FUNCTION(0x08B0AA7Cu, peek_ring_entry, Word, (Game &game, Ptr<Object_08B0AA7C> self, s32 remaining)) {
    GT_FRAME(0x20u);
    const u32 lock = self + 0x48u;
    gt_libc_page_heap_heap_lock(game, lock);
    u32 index = self->tail;
    const u32 head = self->f0;
    u32 result = 0u;
    if (index != head && remaining >= 0) {
        for (;;) {
            const u32 entry = self + index * 4u;
            index = (index + 1u) & 0xFu;
            if (remaining == 0) result = word(game, entry + 8u);
            remaining -= 1;
            if (index == head) break;
            if (remaining < 0) break;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// Tail-calls 0x08B0AC14(0, 0xFFFF).
GT_FUNCTION(0x08B0ACC4u, func_08B0ACC4, Word, (Game &game)) {
    return init_or_destroy_light_mutex_group(game, 0u, 0xFFFFu);
}

// Tail-calls 0x08B0AC14(1, 0xFFFF).
GT_FUNCTION(0x08B0ACD0u, func_08B0ACD0, Word, (Game &game)) {
    return init_or_destroy_light_mutex_group(game, 1u, 0xFFFFu);
}

// Frees word(self+0xC) through guest::free, clears the byte at self+8 and zeroes self+0x10 and self+0xC.
GT_FUNCTION(0x08B0B120u, free_buffer_2, Void, (Game &game, Ptr<Object_08B0B120> self)) {
    GT_FRAME(0x10u);
    const u32 block = self->block;
    self->f8 = 0u;
    gt_libc_free(game, block);
    self->f10 = 0u;
    self->block = 0u;
}

// Counts up from 0 while the counter is below the byte-swapped word at self+0xC (signed compare); returns v0 = 0, v1 = the
// count (limit + 1 when the limit is positive, else 1).
GT_FUNCTION(0x08B0B1B8u, count_up_to_limit, DoubleWord, (Game &game, Ptr<Object_08B0B1B8> self)) {
    const u32 limit = __builtin_bswap32(self->fC);
    const s32 signed_limit = static_cast<s32>(limit);
    return pair(0u, signed_limit > 0 ? limit + 1u : 1u);
}

// Forwards to the object at self+4 (tail-calls 0x08B0B748(object, flag)) when flag is set and the object is non-null.
GT_FUNCTION(0x08B0B7B8u, apply_to_entry_words, Void, (Game &game, Ptr<Object_08B0B7B8> self, u32 flag)) {
    if (flag == 0u) return;
    const Ptr<Object_08B0B748> object = self->f4;
    if (object == 0u) return;
    for_each_entry_word(game, object, flag);
}

// Forwards to the object at self+4 (tail-calls 0x08B0B7DC(object, flag)) when flag is set and the object is non-null.
GT_FUNCTION(0x08B0B84Cu, apply_to_member_entries, Void, (Game &game, Ptr<Object_08B0B84C> self, u32 flag)) {
    if (flag == 0u) return;
    const Ptr<Object_08B0B7DC> object = self->f4;
    if (object == 0u) return;
    for_each_entry_word_2(game, object, flag);
}

} // namespace gt::game
