// Functions that share the helpers of this file.
#include "gt/globals/08C93.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Task body for record {index, session}: waits for the slot's byte +0x11 to clear and for the queue at session+0xF0, then
// notifies, records the answer of 0x088D9C24 in the slot and unlocks the queue. Gives up when 0x08B1A844 answers nonzero.
GT_FUNCTION(0x088DF4F8u, run_slot_setup_task, Word, (Game &game, Ptr<Object_088DF4F8> record)) {
    GT_FRAME(0x20u);
    const u32 index = record->index;
    const Ptr<Object_08865F04_2> session = record->f4;
    const Ptr<Object_088E7E94> slot = address_of(session->slot_table->entries[index]);
    const Ptr<Object_08ACD7F4_1> queue = session + 0xF0u;
    while (slot->busy_flag != 0u) {
        const u32 status = query_exit_game_flag(game);
        if (status != 0u) return status;
        sleep_microseconds(game, 0x1F4u);
    }
    while (try_lock_mutex(game, queue) == 0u) {
        const u32 status = query_exit_game_flag(game);
        if (status != 0u) return status;
        sleep_microseconds(game, 0x1F4u);
    }
    const Ptr<Object_08891080_2> handler = word(game, session + 0x148u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(session->lock);
    call_virtual(game, handler, 0x2Cu, {handler, index});
    gt_libc_page_heap_heap_lock(game, lock);
    slot->f2C8 = 3u;
    const u64 answer = func_088D9C24(game, session, index, session->timestamp_low, session->timestamp_high);
    slot->timestamp_low = static_cast<u32>(answer);
    slot->timestamp_high = static_cast<u32>(answer >> 32);
    slot->pending_flag = 0u;
    gt_libc_page_heap_heap_unlock(game, lock);
    const Ptr<Object_08865F04_2> observer = word(game, session + 0x14Cu);
    if (observer != 0u) mask_slot(game, observer, static_cast<s32>(index));
    frame.close();
    return gt_libc_page_heap_heap_unlock(game, queue);
}

// Walks the halfword stream from self[+0x20] to self[+0x2C]; returns 1 when it ends there, 0 when a check fails.
// Each step reads a halfword index and checks the 16-byte record index*16 of table self[+0x40] with 0x08B278A0(self, +0xC, s8 +0xE),
// stopping on zero. Indexes >= 0x101 use the flag byte at 0x08C937C0+index-0x101 and the table self[+0x48] likewise.
GT_FUNCTION(0x08B27AE8u, write_compressed_symbols, Word, (Game &game, Ptr<Object_08B272A0> self)) {
    Frame frame(game, 0x30u);
    auto &[runtime, context] = game;
    SavedAndReloaded saved(runtime, context, frame,
                           {{18u, 0x8u}, {31u, 0x20u}, {23u, 0x1Cu}, {22u, 0x18u}, {21u, 0x14u},
                            {20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {16u, 0x0u}});
    Ptr<Object_08B28090_1> cursor = self->symbol_buffer;
    const Ptr<Object_08B28090_1> end = self->symbol_cursor;
    if (cursor == end) return 1u;
    const auto check_record = [&](u32 table, u32 index) {
        const Ptr<Object_08B27AE8_record> record = word(game, self + table) + (index << 4);
        return write_bits_2(game, self, record->fC, static_cast<u32>(record->bit_count)) != 0u;
    };
    for (;;) {
        const u32 index = cursor->index;
        Ptr<Object_08B28090_1> next = cursor + 2u;
        if (!check_record(0x40u, index)) return 0u;
        if (index >= 0x101u) {
            Ptr<Object_08B28090_1> second = cursor + 2u;
            const u32 flag = u8_at(game, table_lz77_length_codes + index - 0x101u);
            if (flag != 0u) {
                if (write_bits_2(game, self, cursor->link, static_cast<u32>(s8_at(game, table_lz77_length_codes + index - 0x101u))) == 0u) return 0u;
                second = cursor + 4u;
            }
            const u32 second_index = second->index;
            next = second + 2u;
            if (!check_record(0x48u, second_index)) return 0u;
            const u32 second_flag = u8_at(game, table_lz77_distance_codes + (second_index & 0xFFu));
            if (second_flag != 0u) {
                if (write_bits_2(game, self, second->link, static_cast<u32>(s8_at(game, table_lz77_distance_codes + (second_index & 0xFFu)))) == 0u) return 0u;
                next = second + 4u;
            }
        }
        if (end == next) return 1u;
        cursor = next;
    }
}

} // namespace gt::game
