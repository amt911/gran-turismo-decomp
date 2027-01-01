// Structured rewrites of functions from 08AB8AA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies the 8-byte pair at src (a1) to dst (a0) and the reversed pair to dst + 8; v0/v1 end as the second pair's low/high words.
GT_FUNCTION(0x08AB9120u, copy_pair_and_reversed, Void, (Game &game, Ptr<Object_08A237A8> dst, Ptr<Object_08AB9120_1> src)) {
    const u32 low = src->buffer;
    const u32 high = src->size;
    dst->low = low;
    dst->high = high;
    const u32 second_low = src->size;
    const u32 second_high = src->buffer;
    dst->second_low = second_low;
    dst->second_high = second_high;
}

// Builds the pair (value, size) in two stack slots and passes it to 0x08AB9120 with dst = a0.
GT_FUNCTION(0x08AB9144u, set_buffer_and_size, Void, (Game &game, Ptr<Object_08A237A8> dst, u32 value, u32 size)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AB9120_1, local_0, 0u);
    local_0.buffer = value;
    local_0.size = size;
    copy_pair_and_reversed(game, dst, &local_0);
}

// Adds delta (a1) to the field at self + 8 and subtracts it from self + 0xC; returns the new field at +0xC.
GT_FUNCTION(0x08AB9168u, transfer_amount_between_fields, Void, (Game &game, Ptr<Object_08AB9168> self, u32 delta)) {
    const u32 plus = self->plus_amount + delta;
    const u32 minus = self->minus_amount - delta;
    self->minus_amount = minus;
    self->plus_amount = plus;
}

// Rounds size (requested_size) up to 16 and, when self + 4 is null, allocates 0x08B2B4D8(0x10, size), storing the block at +4 and the size at +8.
// Returns the block, or 0 when one was already present.
GT_FUNCTION(0x08AB9448u, allocate_buffer_once, Word, (Game &game, Ptr<Object_08AB9448> self, u32 requested_size)) {
    const u32 size = (requested_size + 0xFu) & ~0xFu;
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (self->f4 == 0u) {
        result = allocate_aligned_with_retry(game, 0x10u, size);
        self->size = size;
        self->f4 = result;
    }
    return result;
}

// Tail call 0x08B1F9B4(0x08CFF988, self + 8).
GT_FUNCTION(0x08AB95DCu, func_08AB95DC, Word, (Game &game, Ptr<Object_08AB95DC> self)) {
    return append_node_locked_2(game, &g_08CFF988, address_of(self->node));
}

// Tail call 0x08B1F7B4(0x08CFF988, object + 8).
GT_FUNCTION(0x08AB95ECu, func_08AB95EC, Word, (Game &game, u32 object)) {
    return remove_node_if_present_locked(game, &g_08CFF988, object + 8u);
}

// Walks the global list at 0x08D7717C and asks each node's object through vtable slot 0x40 with (object, a0).
// Returns 1 when any answers non-zero, else 0.
GT_FUNCTION(0x08AB9624u, does_any_listener_accept_value, Word, (Game &game, u32 argument_value)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AB9624_node> node = g_listeners_list_head;
    if (node == 0u) {
        return 0u;
    }
    for (;;) {
        const u32 object = node->f4;
        if (call_virtual(game, object, 0x40u, {object, argument_value}).v0 != 0u) {
            return 1u;
        }
        node = node->f0;
        if (node == 0u) {
            return 0u;
        }
    }
}

// Walks the global list at 0x08D7717C and asks each node's object through vtable slot 0x30 with (object, a0).
// Returns 1 when any answers non-zero, else 0.
GT_FUNCTION(0x08AB98E8u, does_any_listener_handle_value, Word, (Game &game, u32 argument_value)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AB98E8_node> node = g_listeners_list_head;
    if (node == 0u) {
        return 0u;
    }
    for (;;) {
        const u32 object = node->f4;
        if (call_virtual(game, object, 0x30u, {object, argument_value}).v0 != 0u) {
            return 1u;
        }
        node = node->next;
        if (node == 0u) {
            return 0u;
        }
    }
}

// No arguments: walks the global list at 0x08D7717C, inserts each node's record into the table at 0x08CFFA10 (via 0x08B1FC10) before the
// first entry whose +8 value is not below the record's virtual +8 value, calls virtual +0x10 on every table entry, then tail-calls 0x08ABA264.
GT_FUNCTION(0x08AB9B04u, initialize_modules_in_order, Void, (Game &game)) {
    constexpr u32 kList = &g_listeners_list_head;
    constexpr u32 kTable = &g_module_table;
    {
        GT_FRAME(0x20u);
        Saved saved(game.rt, game.ctx, frame, {{20u, 0x10u}, {31u, 0x18u}, {21u, 0x14u}, {19u, 0x0Cu},
                                     {18u, 0x08u}, {17u, 0x04u}, {16u, 0x00u}});
        for (Ptr<Object_08AB9B04_node> node = word(game, kList); node != 0u; node = node->next) {
            const Ptr<Object_08AB9B04_record> record = node->f4;
            const u32 value = call_virtual(game, record, 8u, {record}).v0;
            Ptr<Object_08AB9B04_entry> entry = word(game, kTable + 4u);
            while (entry != 0u) {
                const u32 object = entry->f0;
                const u32 other = call_virtual(game, object, 8u, {object}).v0;
                if (value < other) break;
                entry = entry->f8;
            }
            insert_node_before_2(game, kTable, pointer_cast<Object_0886B5A4>(entry), address_of(record->fC));
        }
        for (Ptr<Object_08AB9B04_entry_v2> entry = word(game, kTable + 4u); entry != 0u; entry = entry->f8) {
            const u32 object = entry->f0;
            call_virtual(game, object, 0x10u, {object});
        }
    }
    register_pending_items(game);
}

// Tail call 0x08B1F9B4(0x08CFF9BC, self + 8).
GT_FUNCTION(0x08AB9C28u, func_08AB9C28, Void, (Game &game, Ptr<Object_08AB9C28> self)) {
    append_node_locked_2(game, &g_08CFF9BC, address_of(self->f8));
}

// Tail call 0x08B1F7B4(0x08CFF9BC, object + 8).
GT_FUNCTION(0x08AB9C38u, func_08AB9C38, Void, (Game &game, u32 object)) {
    remove_node_if_present_locked(game, &g_08CFF9BC, object + 8u);
}

} // namespace gt::game
