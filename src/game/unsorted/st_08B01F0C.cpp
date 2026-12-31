// Structured rewrites of functions from 08B01F0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/modules.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Under the heap lock on 0x08D473C0, reads the record at [a0]+0xD4: when byte +0x29 is set, asks 0x08B09530(record) and
// 0x08B09530(a1) and, if both answer the same, clears byte +0x28 and answers 1. Otherwise, byte +0x29 still set answers 0;
// clear, it runs 0x08B09298(record, a1), sets +0x29, clears +0x28 and answers 1.
GT_FUNCTION(0x08B09C78u, store_record_if_free_or_same, Word, (Game &game, Ptr<Object_08B09C78> self, u32 key)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, &g_record_mutex);
    const Ptr<Object_08B09C78_record> record = address_of(self->f0->fD4);
    if (record->is_active != 0u) {
        const u32 first = func_08B09530(game, address_of(record->f0));
        const u32 second = func_08B09530(game, key);
        if (first == second) {
            record->f28 = 0u;
            gt_libc_page_heap_heap_unlock(game, &g_record_mutex);
            return 1u;
        }
    }
    if (record->is_active != 0u) {
        gt_libc_page_heap_heap_unlock(game, &g_record_mutex);
        return 0u;
    }
    copy_ten_words(game, record, key);
    record->is_active = 1u;
    record->f28 = 0u;
    gt_libc_page_heap_heap_unlock(game, &g_record_mutex);
    return 1u;
}

// Writes the save of self (a0): copies the file named at self+0xAC to storage in 0x20000-byte chunks, then the 0x40-byte
// key block. The outcome is left at self+0x278; returns 1 when it is 0 after the key block, else 0.
GT_FUNCTION(0x08B14188u, Class_08CD7D60_write_save_to_storage, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    const u32 save = get_string_or_default(game, text_08CB4BA0, 0u);
    platform::preacc_7ada3927(game, {save});
    const u32 busy = platform::preacc_2ec3f4d9(game, {save});
    if (busy != 0u) {
        put(game, self + 0x278u, convert_error_to_result(game, busy));
        return 0u;
    }
    u64 remaining = func_08B1212C(game, self);
    const u32 buffer = allocate_aligned_with_retry(game, 0x40u, 0x20000u);
    local_10 = buffer;
    const u32 sector_bytes = func_08B3412C(game);
    local_C = sector_bytes;
    const u32 file = open_tracked_file(game, self + 0xACu, 0x4001u, 0u);
    if (signed_of(file) < 0) {
        put(game, self + 0x278u, 2u);
    } else {
        const u64 position = seek_file_with_retry(game, file, 0u, word(game, self + 0x254u), 0u, 0u);
        if (word(game, self + 0x254u) != static_cast<u32>(position) || static_cast<u32>(position >> 32) != 0u) {
            put(game, self + 0x278u, 2u);
            platform::preacc_a0eaf444(game, {});
        } else {
            u64 done = 0u;
            for (;;) {
                // The chunk size is kept in the frame, twice.
                local_4 = 0x20000u;
                local_0 = 0x20000u;
                if (u8_at(game, self + 0x27Cu) != 0u) {
                    put(game, self + 0x278u, 1u);
                    platform::preacc_a0eaf444(game, {});
                    break;
                }
                const u32 current_bytes = func_08B3412C(game);
                if (local_C != current_bytes) {
                    put(game, self + 0x278u, 2u);
                    platform::preacc_a0eaf444(game, {});
                    break;
                }
                u64 chunk = 0x20000u;
                if (remaining <= 0x20000u) {
                    chunk = remaining;
                    local_4 = static_cast<u32>(chunk);
                    local_0 = static_cast<u32>(chunk);
                }
                const u32 read = read_file_3(game, file, local_10, local_4);
                const u32 wanted = local_0;
                local_8 = read;
                if (read != wanted) {
                    put(game, self + 0x278u, 2u);
                    platform::preacc_a0eaf444(game, {});
                    break;
                }
                const u32 written = platform::preacc_b03ff882(game, {text_08CB4BD4, 0u, static_cast<u32>(done), static_cast<u32>(done >> 32), local_10, local_4});
                remaining -= chunk;
                done += chunk;
                if (written != local_8) {
                    put(game, self + 0x278u, convert_error_to_result(game, written));
                    platform::preacc_a0eaf444(game, {});
                    break;
                }
                const u32 copied = word(game, self + 0x274u) + local_4;
                put(game, self + 0x274u, copied);
                if (remaining == 0u) {
                    const u32 error = platform::preacc_110e318b(game, {});
                    if (error != 0u) put(game, self + 0x278u, convert_error_to_result(game, error));
                    break;
                }
            }
        }
        close_handle_with_retry(game, file);
    }
    gt_libc_free(game, local_10);
    if (word(game, self + 0x278u) != 0u) {
        return 0u;
    }

    const GuestResult both = call_virtual(game, self, 0x24u, {self});
    const u32 id_low = both.v0;
    const u32 id_high = both.v1;
    const u32 key_block = table_save_key_block;
    if (build_sealed_status_record(game, key_block, 0u, id_low, id_high) == 0u) {
        put(game, self + 0x278u, 2u);
        return 0u;
    }
    xor_with_keystream(game, 0u, key_block, 0x40u);
    u32 key = 0xCCu;
    for (u32 i = 0u; i < 0x40u; ++i) {
        const u32 byte = u8_at(game, key_block + i);
        put8(game, key_block + i, byte ^ key);
        key = byte;
    }
    u32 error = platform::preacc_2ec3f4d9(game, {save, key});
    if (error == 0u) {
        const u32 written = platform::preacc_ad639111(game, {text_08CB4BE4, key_block, 0x40u});
        if (written != 0x40u) {
            put(game, self + 0x278u, convert_error_to_result(game, written));
            platform::preacc_a0eaf444(game, {});
            return word(game, self + 0x278u) == 0u ? 1u : 0u;
        }
        error = platform::preacc_110e318b(game, {});
        if (error == 0u) {
            return word(game, self + 0x278u) == 0u ? 1u : 0u;
        }
    }
    const u32 outcome = convert_error_to_result(game, error);
    put(game, self + 0x278u, outcome);
    return outcome == 0u ? 1u : 0u;
}

} // namespace gt::game
