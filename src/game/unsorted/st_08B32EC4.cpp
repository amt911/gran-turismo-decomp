// Structured rewrites of functions from 08B32EC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of `self` (a0): runs 0x08B219B0 on it, sets the vtable 0x08CDA840, then tail-calls 0x08B34DA8(self + 4).
GT_FUNCTION(0x08B32EC4u, Class_08CDA840_construct, Void, (Game &game, Ptr<Object_08B32EC4> self)) {
    {
        GT_FRAME(0x10u);
        func_08B219B0(game, address_of(self->method_table));
        self->method_table = methods_08CDA840;
    }
    func_08B34DA8(game, address_of(self->f4));
}

// (kind, value): for kind 0 or 1 with value 0xFFFF, runs that kind's setup call and tail-calls its second step. Returns what
// that leaves; otherwise 0xFFFF (kind 0 or 1) or 1 (other kinds).
GT_FUNCTION(0x08B33328u, run_static_init_or_teardown_2, Void, (Game &game, u32 kind, u32 value)) {
    if (kind == 1u) {
        if (value == 0xFFFFu) {
            {
                GT_FRAME(0x10u);
                Class_08CD0E30_construct(game, &g_controller_poll_globals, text_08CB54C0, 0u);
            }
            reset_kind_one_state(game, &g_controller_sampling_state);
            return;
        }
    } else if (kind == 0u) {
        if (value == 0xFFFFu) {
            {
                GT_FRAME(0x10u);
                func_08B34DA0(game);
            }
            Class_08CD0E30_destroy(game, &g_controller_poll_globals);
            return;
        }
    }
}

// Removes the entry `object` (a0) from the table at 0x08D6921C: finds its index with 0x08B33898, drops the count at
// 0x08D6925C and shifts the later entries down. Returns 1 when the index was not negative, else 0.
GT_FUNCTION(0x08B33950u, remove_table_entry, Word, (Game &game, u32 object)) {
    GT_FRAME(0x10u);
    enter_critical_section(game, &g_tracked_file_table_lock);
    const u32 found = find_key_position(game, object);
    const s32 index = signed_of(found);
    u32 kept = 0u;
    if (index >= 0) {
        kept = 1u;
        const u32 count = g_tracked_file_count;
        const s32 remaining = signed_of(count - 1u);
        g_tracked_file_count = count - 1u;
        if (index < remaining) {
            for (s32 i = 0; i < remaining - index; ++i) {
                const Ptr<Object_08B33950_from> from = table_tracked_file_handles + static_cast<u32>(index + i + 1) * 4u;
                const Ptr<Object_08B33950_to> to = table_tracked_file_handles + static_cast<u32>(index + i) * 4u;
                to->f0 = from->f0;
            }
        }
    }
    leave_critical_section(game, &g_tracked_file_table_lock);
    return kept;
}

// Reallocate (block a0, size a1): gets a new block from 0x08B35DA0(size, size); when both are non-null copies `size` bytes
// from the old one. A non-null old block is then freed, even if the allocation failed. Returns the new block.
GT_FUNCTION(0x08B35E3Cu, gt_libc_realloc, Word, (Game &game, Ptr<u8> old_block, u32 size)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0880D054_2> block = static_cast<u32>(gt_libc_malloc(game, size));
    if (block != 0u && old_block != 0u) gt_libc_memcpy(game, block, old_block, size);
    if (old_block != 0u) gt_libc_free(game, old_block);
    return block;
}

// (object): finds the first set flag byte in +0x20.. within count +0x24 and, if there is one, walks the list at
// object + 4*index, calling 0x08B2CE7C(word +0x2C, ...) on each node's first word and on the node; then zeroes the
// words and flags +0..+0x2B. Returns object + 0x10.
GT_FUNCTION(0x08B3EBFCu, clear_slot_map, Word, (Game &game, Ptr<Object_08B3EBF4> object)) {
    GT_FRAME(0x10u);
    const u32 count = object->count;
    u32 index = 0u;
    while (index < count && object->flags.f0[index] == 0u) ++index;
    if (index < count) {
        Ptr<Object_08B3EBFC_next> node = pointer_cast<Object_08B3EBFC_next>(object->slots[index].node);
        while (node != 0u) {
            const u32 first = node->f0;
            if (first != 0u) free_block_3(game, object->pool, first);
            const Ptr<Object_08B3EBFC_next> next = node->f8;
            free_block_3(game, object->pool, node);
            node = next;
        }
    }
    const Ptr<Object_08B3EBFC_result> table = address_of(object->seen);
    const Ptr<Object_08B3EBFC_flags> flags = address_of(object->flags);
    table->f0[0u] = 0u;
    flags->f0[0u] = 0u;
    object->used_count = 0u;
    table->fC = 0u;
    flags->f3 = 0u;
    object->slots[0u].node = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    object->fC = 0u;
    table->f0[1u] = 0u;
    table->f8 = 0u;
    flags->f0[1u] = 0u;
    flags->f2 = 0u;
    return table;
}

// (self, key): finds the first set flag byte in self+0x20.. within count +0x24, then walks the chain at self[index] calling
// 0x08B3F9E0(record + 0x12, key) on each node's record until one answers non-zero; returns that record, or 0.
GT_FUNCTION(0x08B3F144u, find_record_by_key_2, Word, (Game &game, Ptr<Object_08B3EBF4> self, Ptr<Object_08838DA8_1> key)) {
    GT_FRAME(0x10u);
    const u32 count = self->count;
    u32 index = 0u;
    while (index < count && self->flags.f0[index] == 0u) ++index;
    if (index < count) {
        for (Ptr<Object_08B3F144_node> node = pointer_cast<Object_08B3F144_node>(self->slots[index].node); node != 0u; node = node->next) {
            const Ptr<Object_08B42618_1> record = node->record;
            if (is_sixteen_byte_key_equal(game, record + 0x12u, key) != 0u) {
                return record;
            }
        }
    }
    return 0u;
}

} // namespace gt::game
