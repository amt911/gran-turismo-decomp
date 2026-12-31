// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Applies one request to its entry of the table: patches a copy of the entry's state, updates the entry's object and stores the copy back.
// Words of the request, of the object and of the stack block are read where the original reads them, again after calls.
GT_FUNCTION(0x0888D9A8u, Class_08CC1B78_apply_entry_record_update, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 race_handle, Ptr<Object_0888D9A8_2> request)) {
    GT_FRAME(0x100u);
    // The saved registers' slots: a count of more than 22 in the block runs into them, here and in merge_record_into_slot, which copies them to the table.
    const SavedAndReloaded saved(game, frame, {{16u, 0xD0u}, {17u, 0xD4u}, {18u, 0xD8u}, {19u, 0xDCu}, {20u, 0xE0u},
                                               {21u, 0xE4u}, {22u, 0xE8u}, {23u, 0xECu}, {30u, 0xF0u}, {31u, 0xF4u}});
    // 0x0888DD40: every path ends here; a set byte at +5 of the request gives the last call's result, a clear one gives 0.
    const auto finish = [&]() -> u32 {
        const u32 flag = static_cast<u32>(static_cast<s8>(static_cast<u8>(request->f5)));
        if (flag != 0u) return func_088936DC(game, self->callback_target);
        return flag;
    };
    const Ptr<Object_08861538_1> table = self->record_table;
    if (table == 0u || table->f1C34 == 0u) return finish();
    const u32 base = frame.at(0u);
    const Ptr<Object_0888D9A8_buffer> buffer = base + 0x10u;
    const u32 index = static_cast<u32>(static_cast<s16>(static_cast<u16>(request->index)));
    // 0x0888D9F4: the entry's state comes into the stack block.
    copy_record_2(game, address_of(buffer->record), address_of(table->rows[index]));
    // 0x0888DA20: patch the block: a flag byte, the request's halfword, a count of one and the request count byte.
    const u32 request_count = static_cast<u32>(static_cast<s8>(static_cast<u8>(request->request_count)));
    const s32 new_flag = static_cast<s8>(static_cast<u8>(request->f5));
    const u32 fresh = new_flag != 0 ? 1u : 0u;
    const u32 old_count = buffer->record.level;
    u32 counter_byte = (request_count + 1u) & 0xFFu;
    if (fresh != 0u) counter_byte = 0u;
    buffer->record.f11 = 1u;
    buffer->record.level = counter_byte;
    buffer->record.position = request->position;
    buffer->record.flagged = fresh;
    // 0x0888DA54: a new request carries its own 64-bit pair (the halfword's sign as the high word), an old one keeps
    // the block's.
    u32 pair_low;
    u32 pair_high;
    if (fresh != 0u) {
        pair_low = request->pair_low;
        pair_high = static_cast<u32>(static_cast<s32>(pair_low) >> 31);
    } else {
        pair_low = buffer->record.key_low;
        pair_high = buffer->record.key_high;
    }
    buffer->record.key_low = pair_low;
    buffer->record.key_high = pair_high;
    // 0x0888DA90: `count` words from the request's +0x10 and `count` sign-extended halfwords from its +0x50.
    const u32 count = old_count + 1u;
    for (u32 i = 0u; i < count; ++i) {
        buffer->record.time_gaps[i] = request->time_gaps[i];
        buffer->record.scaled_time_gaps[i] = static_cast<u32>(static_cast<s16>(static_cast<u16>(request->scaled_time_gaps[i])));
    }
    // 0x0888DAB4: the entry's id object, then the request's word at +0x70.
    const Ptr<Object_0888C228_1> moved = get_slot_subobject(game, self->entry_list, index);
    u32 request_word = request->request_word;
    if (fresh != 0u) {
        // 0x0888DAE8: the stored pair decides whether the request is written back (the table's byte at +0x1C35
        // flips the sense of the comparison).
        const Ptr<Object_08861538_1> current = self->record_table;  // the table is read again after the call
        const Ptr<Object_0888A878> entry = address_of(current->rows[index + 4u]);
        // An entry whose byte at +0x11 is clear is always overwritten (`beqz v0, 0x0888DB30`); a set one is overwritten
        // unless its stored pair equals the request's, or the table's sense byte (+0x1C35) matches the pair order.
        // The block's pair is read from the stack again, after the call above.
        const u32 block_low = buffer->record.key_low;
        const u32 block_high = buffer->record.key_high;
        bool replace = true;
        if (entry->f11 != 0u) {
            const u32 stored_low = entry->key_low;
            const u32 stored_high = entry->key_high;
            const u32 sense = current->descending;
            if (stored_low == block_low && stored_high == block_high) {
                replace = false;
            } else {
                bool lower;
                if (block_high < stored_high) lower = true;
                else if (block_high != stored_high) lower = false;
                else lower = block_low < stored_low;
                replace = sense != (lower ? 1u : 0u);
            }
        }
        if (replace) {
            copy_record_2(game, entry, address_of(buffer->record));
            insert_into_ranked_list(game, self->record_table, address_of(buffer->record));
        }
        // 0x0888DB48: the argument block (index and word read again from the request), then the moved entry's update (its +0x38
        // takes the first answer). Byte and word of the request are read again after it, and the holder after the write-back.
        const u32 count_after = static_cast<u32>(static_cast<s16>(static_cast<u16>(request->position))) + 1u;
        const u32 index_after = static_cast<u32>(static_cast<s16>(static_cast<u16>(request->index)));
        request_word = request->request_word;
        const Ptr<Object_08865F04_2> holder = self->entry_list;
        put(game, base, index_after);
        put(game, base + 4u, request_word);
        put(game, base + 8u, count_after);
        moved->extra_input_step = get_extra_input_step(game, pointer_cast<Object_088D1858_2>(holder->race_session.channel.head), base);
        const u32 word_after = request->request_word;
        const u32 byte_after = static_cast<u32>(static_cast<s8>(static_cast<u8>(request->request_count)));
        record_sample_and_best_delta(game, moved, byte_after, word_after);
        update_entry_from_position(game, moved, request->pair_low);
        const u32 last_word = request->request_word;
        moved->total_time = last_word;
        moved->position = last_word;
        // 0x0888DBB4: the counter by index, wrapped to a halfword; `(wrapped - 1) % 100` picks the slot at +0x1C of
        // the 432-byte record (the remainder keeps the sign of the dividend).
        const Ptr<Object_0888B88C_uses> record = address_of(self->record_table->counters[index]);
        const u32 wrapped = static_cast<u32>(static_cast<s16>(static_cast<u16>((record->f2 + request->position))));
        record->f4 = wrapped;
        const s32 slot = static_cast<s32>(wrapped) - 1;
        record->f1C[slot % 100] = buffer->record.key_low;
    } else {
        // 0x0888DC1C: an old request only fills the argument block and refreshes the moved entry once.
        const u32 count_after = static_cast<u32>(static_cast<s16>(static_cast<u16>(request->position)));
        const Ptr<Object_08865F04_2> holder = self->entry_list;
        put(game, base + 4u, request_word);
        put(game, base + 8u, count_after);
        put(game, base, index);
        const u32 byte_at_call = static_cast<u32>(static_cast<s8>(static_cast<u8>(request->request_count)));
        moved->extra_input_step = get_input_edge_state(game, pointer_cast<Object_088D1858_2>(holder->race_session.channel.head), base, byte_at_call);
        const u32 byte_after = static_cast<u32>(static_cast<s8>(static_cast<u8>(request->request_count)));
        record_sample_and_best_delta(game, moved, byte_after, request->request_word);
    }
    // 0x0888DC58: the block goes back, then the two id lookups must agree before the last step.
    copy_record_2(game, address_of(self->record_table->rows[index]), address_of(buffer->record));
    merge_record_into_slot(game, self->record_table, index, address_of(buffer->record));
    if (RaceParameter_race_type(game, race_handle) != 0u) return finish();
    if (find_position_of_id(game, self->entry_list, index) != 1u) return finish();
    const u64 both = get_entry_differences(game, self, index, fresh, 1u);
    const u32 first = static_cast<u32>(both);
    const u32 second = static_cast<u32>(both >> 32);  // the call's high word, stored in the block
    put(game, base, first);
    put(game, base + 4u, second);
    buffer->fB0 = first;
    buffer->fB4 = second;
    u32 selected;
    if (fresh != 0u) {
        selected = word(game, self->entry_list->race_session.channel.head + 0x20Cu);
    } else {
        // 0x0888DCE8: the compiler reaches the slot as `base + 12 * slot - 12`, then loads at +0xC.
        const u32 slot_index = moved->slot_index;
        selected = word(game, self->entry_list->race_session.channel.head + slot_index * 12u);
    }
    if (is_value_matching(game, self->race_manager, selected, 0u) == 0u) return finish();
    if (word(game, base + 4u) != 0u) return finish();  // read again from the block after the call
    post_message_eighteen(game, self, 0u, 0u, base);
    return finish();
}

} // namespace gt::game
