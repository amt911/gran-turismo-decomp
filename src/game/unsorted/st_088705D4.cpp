// Structured rewrites of functions from 088705D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Drops the manager's last table entry (manager at a0): clears a flag, releases a slot's reference and either rebuilds the table
// (0x0886BB1C) or re-adds the entry through 0x088758C0; then tail-calls 0x08875DB0 for the remaining last entry.
GT_FUNCTION(0x08875F1Cu, pop_last_table_entry, Void, (Game &game, Ptr<Object_08875974> self, float)) {
    const Ptr<Object_08875F1C_entries> entries = address_of(self->entries);
    u32 remaining;
    {
        GT_FRAME(0x20u);
        const u32 count = entries->count;
        remaining = count;
        if (count != 5u) {
            const Ptr<Object_08875DB0_1> slot = entries + count * 8u + 4u;
            const Ptr<Object_088758C0> object = slot->f0;
              // each failed test below leaves 0
            if ((u16_at(game, object + 0x26u) & 1u) != 0u) {
                const u32 other_index = 1u - u8_at(game, object + 0x25u);
                const Ptr<Object_08875F1C_other> other = pointer_cast<Object_08875F1C_other>(object->slots[other_index].entry);
                if (other != 0u && (other->flags & 1u) != 0u) {
                    const Ptr<Object_088758C0> first = slot->f0;
                    first->flags = with_bit_field(first->flags, 0u, 16u, 1u);
                    const Ptr<Object_088758C0> current_object = slot->f0;
                    const u32 current = u8_at(game, current_object + 0x25u);
                    const Ptr<Object_08875F1C_link> link = pointer_cast<Object_08875F1C_link>(current_object->slots[1u - current].entry);
                    if (link != 0u && (bit_field(link->flags, 1u, 1u) != 0u)) {
                        const u32 acquired = current_object->f18[1u - current].f0;
                        current_object->slots[1u - current].entry = 0u;
                        current_object->f18[1u - current].f0 = 0u;
                        release_block(game, acquired);
                        decrement_second_count(game, self->f0);
                    } else {
                        const u32 acquired = current_object->f18[current].f0;
                        current_object->slots[current].entry = 0u;
                        current_object->f18[current].f0 = 0u;
                        release_block(game, acquired);
                        const Ptr<Object_088758C0> live = slot->f0;
                        const u32 flipped = 1u - u8_at(game, live + 0x25u);
                        put8(game, live + 0x25u, flipped);
                        cache_selected_entry_bounds(game, slot->f0);
                        const u32 used = entries->count;
                        if (signed_of(used) < 5) entries->count = used + 1u;
                    }
                    decrement_count_atomically(game, self->f0);
                    remaining = entries->count;
                }
            }
        }
    }
    if (remaining == 0u) return;
    run_script_stream(game, self, entries + (remaining - 1u) * 8u + 4u);
}

// Destructor of the object at a0: destroys the three sub-objects at +0x40..+0x48 (virtual slot 0x2C, then cleared), sets the
// vtable pair at +0x54/+0x58 to 0x08CC2590/0x08CC26B4, destroys the four sub-objects at +0x118..+0xDC and four at +0xC0..+0x6C
// (virtual slot 0), resets the vtable pair, then drops the shared block at +0x50 (virtual slot 8, then slot 0xC tail-called).
GT_FUNCTION(0x088829A0u, destroy_subobjects_and_shared_block, Void, (Game &game, Ptr<Object_088829A0> self)) {
    u32 block;
    {
        GT_FRAME(0x20u);
        for (u32 offset = 0x40u; offset != 0x4Cu; offset += 4u) {
            const u32 object = word(game, self + offset);
            if (object == 0u) continue;
            call_virtual(game, object, 0x2Cu, {object});
            put(game, self + offset, 0u);
        }
        self->method_table_1 = methods_08CC2590;
        self->method_table_2 = methods_08CC26B4;
        if (self + 0xDCu != 0u) {
            for (u32 offset = 0x12Cu; offset != 0xDCu;) {
                offset -= 0x14u;
                call_virtual(game, self + offset, 0u, {self + offset});
            }
        }
        if (self + 0x6Cu != 0u) {
            for (u32 offset = 0xDCu; offset != 0x6Cu;) {
                offset -= 0x1Cu;
                call_virtual(game, self + offset, 0u, {self + offset});
            }
        }
        self->method_table_1 = methods_08CBF428;
        self->method_table_2 = methods_08CC16A0;
        block = self->shared_block;
        if (block == 0u) {
            return;
        }
        if (!count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const Ptr<Object_088829A0_table> table = Ptr<Object_088829A0_block>(block)->f0;
    call_address(game, table->fC, {block});
}

} // namespace gt::game
