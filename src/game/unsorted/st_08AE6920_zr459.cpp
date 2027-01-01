// Structured rewrites of functions from 08AE6920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"
#include "gt/sound/voices.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Stores the 16-bit value (a2) at index a1 of the halfword table a0: directly for a1 in [0xD, 0x25); for a1 in [2, 0xD)
// only when bit a1 of the halfword at a0+2 is clear or the value changes, then setting that bit at a0 and a0+2.
GT_FUNCTION(0x08AE6920u, set_table_value, Void, (Game &game, Ptr<s16> table, u32 index, u32 value)) {
    const Ptr<s16> slot = address_of(table[index]);
    if (index - 0xDu < 0x18u) {
        *slot = value;
        return;
    }
    if (index - 2u >= 0xBu) return;
    const u32 bit = 1u << (index & 31u);
    if ((table[1u] >> (index & 31u)) & 1) {
        if (*slot == signed_of(value)) return;
    }
    *slot = value;
    const u32 flags = static_cast<u32>(*table);
    const u32 changed = static_cast<u32>(table[1u]) | bit;
    table[1u] = changed;
    *table = flags | bit;
}

// Releases the node 0x08AE655C(a0, 0) (nothing when null): announces it to 0x08AE85E8(a0, 0x08CDFDB8), runs
// 0x08AE6E4C on +0x28, clears its +0xC and moves it into the circular list whose sentinel is 0x08D4098C.
GT_FUNCTION(0x08AE6B34u, release_record_and_fades, Void, (Game &game, u32 object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE6B34_head> node = get_active_record_2(game, object, 0u);
    if (node == 0u) return;
    dispatch_record_message(game, object, &g_record_release_message);
    release_all_fade_nodes(game, address_of(node->fade_nodes));
    const Ptr<Object_08AE6B34_head> next = node->next;
    node->fC = 0u;
    constexpr u32 kSentinel = &g_slot_pool;
    if (next != node) {
        next->f4 = node->f4;
        const Ptr<Object_08AE6B34_head> previous = node->f4;
        node->f4 = node;
        previous->next = next;
        node->next = node;
    }
    const Ptr<Object_08AE6B34_head> last = word(game, kSentinel);
    node->f4 = kSentinel;
    last->f4 = node;
    const Ptr<Object_08AE6B34_head> head = node->f4;
    node->next = last;
    head->next = node;
}

// Stores context at +0x14 and value at +0x10 of record a0 (56 bytes each) in the array at *(0x08D40A3C).
GT_FUNCTION(0x08AE9E94u, set_record_callback, Void, (Game &game, u32 index, u32 value, u32 context)) {
    const u32 offset = (index * 8u - index) * 8u;
    const Ptr<Object_08AE9E94_record> record = g_level_record_table + offset;
    record->context = context;
    record->f10 = value;
}

// Shuts down the subsystem if it is running: deletes the handle, runs 0x08B84698 and frees the pending record block.
// No arguments; state lives at 0x08D41AD0.
GT_FUNCTION(0x08AEC1A4u, shut_down_sas, Void, (Game &game)) {
    constexpr u32 kState = &g_08D41AD0;
    GT_FRAME(0x10u);
    if (word(game, kState + 0x494u) == 0u) {
          // the high half of the state address
        return;
    }
    const u32 handle = word(game, kState + 0x49Cu);
    if (signed_of(handle) >= 0) {
        platform::delete_semaphore(game, handle);
        put(game, kState + 0x49Cu, 0xFFFFFFFFu);
    }
    sound::stop_voices(game);
    const u32 pending = word(game, kState + 0x4B0u);
    if (pending == 0u) return;
    call_hook_if_non_null(game, pending);
    put(game, kState + 0x4B0u, 0u);
}

// (self, event, scope): event 0 lets the node at scope+0x48 produce a handle into self+0x1C and clears bits of self[4]
// (mask 0xED); events 1..6 act on that handle, when it is not negative, through the jump table at 0x08C92574.
GT_FUNCTION(0x08AEF714u, handle_channel_event, Void, (Game &game, Ptr<Object_08AEF1D0> self, u32 event, Ptr<Object_08AEDBF8_1> scope)) {
    GT_FRAME(0x10u);
    if (event == 0u) {
        const Ptr<Object_08AEF484_holder> node = scope->holder;
        const u32 kind = node->kind;
        if (kind == 1u || kind == 2u) {
            const u32 amount = word(game, node + (kind == 2u ? 4u : 8u));
            const u32 base = scope->f2C;
            const u32 high = scope->f38 < 0 ? 0xFFFFFFFFu : u32(scope->high);
            const u32 sum = amount + base;
            u32 handle;
            if (kind == 2u) {
                handle = open_channel_entry_mode_one(game, scope->f0, scope->member, scope->f20, node->offset, sum, scope->f28, high, scope->f4C);
            } else {
                handle = open_channel_entry_mode_zero(game, scope->f0, scope->member, scope->f20, sum, scope->f28, high);
            }
            self->handle = handle;
            if (signed_of(handle) < 0) return;
        }
        const u32 flags = self->flags & 0xEDu;
        self->flags = flags;
        return;
    }
    const u32 handle = self->handle;
    if (signed_of(handle) < 0 || event >= 7u) return;
    switch (event) {
    case 1u:
        return;
    case 2u:
    case 3u:
        mark_available_record_active(game, self->handle);
        self->handle = 0xFFFFFFFFu;
        return;
    case 4u:
        apply_panned_volumes(game, self, scope);
        return;
    case 5u:
        table_channel_scopes[handle] = scope;
        set_record_clamped_value(game, self->handle, scope);
        return;
    default:
        set_record_option_byte(game, self->handle, scope);
        return;
    }
}

} // namespace gt::game
