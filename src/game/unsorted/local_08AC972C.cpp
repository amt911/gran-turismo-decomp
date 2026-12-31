// Functions that share the helpers of this file.
#include "gt/globals/08D40.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Searches the objects of the array at word(table+4)+0x30 for the one whose range [running, running + count) holds `index`;
// copies that element to `destination` (size bytes, the last one zeroed) and returns 1, else clears destination and returns 0.
GT_FUNCTION(0x08AC972Cu, Class_08CD6890_copy_indexed_type_fourteen_entry, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<u8> destination, u32 size, Ptr<Object_08AC972C_3> table, u32 index, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>)) {
    GT_FRAME(0x40u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                               {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    VisibleRegisters visible(game);
    visible.set(8u, frame.at(0u));
    visible.set(6u, size);
    visible.set(5u, destination);
    const Ptr<Object_08AC972C_begin> begin = address_of(table->f4->f30);
    visible.set(1u, begin);
    Ptr<u32> cursor = begin->cursor;
    u32 end = begin->end;
    visible.set(4u, index);
    VariableFrame block(game, 0u);
    if (cursor != end) {
        const u32 end_byte = destination + size;
        visible.set(7u, end_byte);
        u32 running = 0u;
        visible.set(2u, running);
        while (cursor != end) {
            const Ptr<Object_08AC972C_element> element = *cursor;
            ++cursor;
            visible.set(0u, cursor);
            if (element != 0u) {
                const u32 inner = element->inner;
                visible.set(3u, inner);
                const u32 count = collect_type_fourteen_entries(game, inner, 0u);
                const u32 stop = count + running;
                if (signed_of(index) >= signed_of(running)) {
                    if (signed_of(index) < signed_of(stop)) {
                        visible.set(1u, block.base());
                        const Ptr<u32> buffer = block.alloca_bytes(count * 4u, 0x1Eu, 4u);
                        collect_type_fourteen_entries(game, inner, buffer);
                        const Ptr<u8> chosen = buffer[index - running];
                        libc_strncpy(game, destination, chosen, size);
                        put8(game, end_byte - 1u, 0u);
                        return 1u;
                    }
                }
                end = begin->end;
                running = stop;
                visible.set(2u, running);
            }
        }
    }
    *destination = 0u;
    return 0u;
}

// Asks each record of the list copy_chain_to_array writes (a stack table sized from word(0x08D40630)) for `key`; the first that answers
// gives its word at +8 to *out (when out is not null) and the result is 1, else 0. extra_a..c go on to lookup_sorted_table_entry.
GT_FUNCTION(0x08ADC764u, find_name_in_all_banks, Word, (Game &game, Ptr<u8> key, u32 out, Ptr<u32> extra_a, u32 extra_b, u32 extra_c)) {
    GT_FRAME(0x50u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                               {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    VisibleRegisters visible(game);
    visible.set(8u, frame.at(0u));
    visible.set(7u, extra_a);
    visible.set(6u, extra_b);
    visible.set(5u, extra_c);
    visible.set(4u, key);
    visible.set(2u, 0u);
    const u32 out_slot = frame.at(0u);
    put(game, out_slot, out);
    call_enter_hook(game);
    VariableFrame block(game, 0u);
    const Ptr<Object_08ADC764_slot> table = block.alloca_bytes(g_entry_count * 4u, 0xFu, 4u);
    const u32 count = copy_chain_to_array(game, pointer_cast<u32>(table));
    visible.set(3u, count);
    call_leave_hook(game);
    visible.set(0u, table);
    for (s32 index = 0; index < signed_of(count); ++index) {
        const Ptr<Object_08ADC764_slot> slot = table + static_cast<u32>(index) * 4u;
        const Ptr<Object_08ADC764_record> record = slot->f0;
        visible.set(0u, slot);
        visible.set(1u, record);
        visible.set(2u, static_cast<u32>(index) + 1u);
        if (lookup_sorted_table_entry(game, record->f8, key, extra_a, extra_b, extra_c) == 0u) continue;
        if (word(game, out_slot) != 0u) {
            const Ptr<Object_08ADC764_target> target = word(game, out_slot);
            target->f0 = record->f8;
        }
        return 1u;
    }
    return 0u;
}

// Collects the non-empty records (three words) of the 16 slots at self+0x928 (stride 0x98) into a stack list (count, then 0x10 bytes
// per entry), up to word(self+0x10) of them, under the lock at self+0x8FC; then send_data_to_entries takes them.
GT_FUNCTION(0x08B3120Cu, send_entry_list, Word, (Game &game, Ptr<Object_08B2F44C> self)) {
    GT_FRAME(0x30u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                               {21u, 0x24u}, {30u, 0x28u}, {31u, 0x2Cu}});
    VisibleRegisters visible(game);
    const u32 lock = self + 0x8FCu;
    visible.set(8u, frame.at(0u));
    visible.set(4u, lock);
    visible.set(2u, 0u);
    visible.set(1u, self);
    const u32 count = self->send_count;
    const u32 entry_size = count * 0x10u + 4u;
    VariableFrame block(game, 0u);
    const Ptr<Object_08B3120C_list> list = block.alloca_bytes(count * 0x10u, 0x20u, 4u);
    visible.set(5u, entry_size);
    gt_libc_memset(game, pointer_cast<u8>(list), 0u, entry_size);
    const u32 header = self->send_count;
    visible.set(3u, list);
    list->header = header;
    Ptr<Object_08B3120C_cursor> cursor = address_of(list->f4);
    visible.set(0u, cursor);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 collected = 0u;
    for (u32 slot = 0u; slot < 16u; ++slot) {
        const Ptr<Object_08B2F5D0_entry> record = self + 0x928u + slot * 0x98u;
        const u32 first = record->f0;
        const u32 second = record->f4;
        if ((first | second) == 0u) continue;
        const u32 limit = self->send_count;
        const u32 third = record->f8;
        ++collected;
        cursor->f0 = first;
        cursor->f4 = second;
        cursor->f8 = third;
        if (collected == limit) {
            ++cursor;
            break;
        }
        ++cursor;
    }
    visible.set(0u, cursor);
    visible.set(2u, collected);
    const u32 left = gt_libc_page_heap_heap_unlock(game, lock);
    if (collected == 0u) return left;
    const u32 size = entry_size - (self->send_count - collected) * 0x10u;
    list->header = collected;
    return send_data_to_entries(game, self, pointer_cast<u8>(list), size, 4u, 1u, 1u);
}

} // namespace gt::game
