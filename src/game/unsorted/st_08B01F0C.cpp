// Structured rewrites of functions from 08B01F0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Under the heap lock on 0x08D473C0, reads the record at [a0]+0xD4: when byte +0x29 is set, asks 0x08B09530(record) and
// 0x08B09530(a1) and, if both answer the same, clears byte +0x28 and answers 1. Otherwise, byte +0x29 still set answers 0;
// clear, it runs 0x08B09298(record, a1), sets +0x29, clears +0x28 and answers 1.
GT_FUNCTION(0x08B09C78u, func_08B09C78, Word, (Game &game, Ptr<Object_08B09C78> self, u32 key)) {
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, 0x08D473C0u);
    const Ptr<Object_08B09C78_record> record = address_of(self->f0->fD4);
    if (record->f29 != 0u) {
        const u32 first = func_08B09530(game, address_of(record->f0));
        const u32 second = func_08B09530(game, key);
        if (first == second) {
            record->f28 = 0u;
            gt_libc_page_heap_heap_unlock(game, 0x08D473C0u);
            return 1u;
        }
    }
    if (record->f29 != 0u) {
        gt_libc_page_heap_heap_unlock(game, 0x08D473C0u);
        return 0u;
    }
    func_08B09298(game, record, key);
    record->f29 = 1u;
    record->f28 = 0u;
    gt_libc_page_heap_heap_unlock(game, 0x08D473C0u);
    return 1u;
}

// Writes the save of self (a0): copies the file named at self+0xAC to storage in 0x20000-byte chunks, then the 0x40-byte
// key block. The outcome is left at self+0x278; returns 1 when it is 0 after the key block, else 0.
GT_FUNCTION(0x08B14188u, func_08B14188, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    Frame frame(game, 0x50u);
    const u32 save = func_08B1D7F0(game, 0x08CB4BA0u, 0u);
    call_address(game, 0x08C7B218u, {save});
    const u32 busy = call_address(game, 0x08C7B210u, {save}).v0;
    if (busy != 0u) {
        put(game, self + 0x278u, func_08B120BC(game, busy));
        return 0u;
    }
    u64 remaining = func_08B1212C(game, self);
    const u32 buffer = func_08B2B4D8(game, 0x40u, 0x20000u);
    put(game, frame.at(0x10u), buffer);
    const u32 sector_bytes = func_08B3412C(game);
    put(game, frame.at(0xCu), sector_bytes);
    const u32 file = func_08B33C0C(game, self + 0xACu, 0x4001u, 0u);
    if (signed_of(file) < 0) {
        put(game, self + 0x278u, 2u);
    } else {
        const u64 position = func_08B33B30(game, file, 0u, word(game, self + 0x254u), 0u, 0u);
        if (word(game, self + 0x254u) != static_cast<u32>(position) || static_cast<u32>(position >> 32) != 0u) {
            put(game, self + 0x278u, 2u);
            call_address(game, 0x08C7B228u, {});
        } else {
            u64 done = 0u;
            for (;;) {
                // The chunk size is kept in the frame, twice.
                put(game, frame.at(4u), 0x20000u);
                put(game, frame.at(0u), 0x20000u);
                if (u8_at(game, self + 0x27Cu) != 0u) {
                    put(game, self + 0x278u, 1u);
                    call_address(game, 0x08C7B228u, {});
                    break;
                }
                const u32 current_bytes = func_08B3412C(game);
                if (word(game, frame.at(0xCu)) != current_bytes) {
                    put(game, self + 0x278u, 2u);
                    call_address(game, 0x08C7B228u, {});
                    break;
                }
                u64 chunk = 0x20000u;
                if (remaining <= 0x20000u) {
                    chunk = remaining;
                    put(game, frame.at(4u), static_cast<u32>(chunk));
                    put(game, frame.at(0u), static_cast<u32>(chunk));
                }
                const u32 read = func_08B33D3C(game, file, word(game, frame.at(0x10u)), word(game, frame.at(4u)));
                const u32 wanted = word(game, frame.at(0u));
                put(game, frame.at(8u), read);
                if (read != wanted) {
                    put(game, self + 0x278u, 2u);
                    call_address(game, 0x08C7B228u, {});
                    break;
                }
                const u32 written = call_address(game, 0x08C7B238u, {0x08CB4BD4u, 0u, static_cast<u32>(done), static_cast<u32>(done >> 32), word(game, frame.at(0x10u)), word(game, frame.at(4u))}).v0;
                remaining -= chunk;
                done += chunk;
                if (written != word(game, frame.at(8u))) {
                    put(game, self + 0x278u, func_08B120BC(game, written));
                    call_address(game, 0x08C7B228u, {});
                    break;
                }
                const u32 copied = word(game, self + 0x274u) + word(game, frame.at(4u));
                put(game, self + 0x274u, copied);
                if (remaining == 0u) {
                    const u32 error = call_address(game, 0x08C7B208u, {}).v0;
                    if (error != 0u) put(game, self + 0x278u, func_08B120BC(game, error));
                    break;
                }
            }
        }
        func_08B33A24(game, file);
    }
    gt_libc_free(game, word(game, frame.at(0x10u)));
    if (word(game, self + 0x278u) != 0u) {
        return 0u;
    }

    const GuestResult both = call_virtual(game, self, 0x24u, {self});
    const u32 id_low = both.v0;
    const u32 id_high = both.v1;
    const u32 key_block = 0x08D47500u;
    if (func_08B136A8(game, key_block, 0u, id_low, id_high) == 0u) {
        put(game, self + 0x278u, 2u);
        return 0u;
    }
    func_08B13DC8(game, 0u, key_block, 0x40u);
    u32 key = 0xCCu;
    for (u32 i = 0u; i < 0x40u; ++i) {
        const u32 byte = u8_at(game, key_block + i);
        put8(game, key_block + i, byte ^ key);
        key = byte;
    }
    u32 error = call_address(game, 0x08C7B210u, {save, key}).v0;
    if (error == 0u) {
        const u32 written = call_address(game, 0x08C7B230u, {0x08CB4BE4u, key_block, 0x40u}).v0;
        if (written != 0x40u) {
            put(game, self + 0x278u, func_08B120BC(game, written));
            call_address(game, 0x08C7B228u, {});
            return word(game, self + 0x278u) == 0u ? 1u : 0u;
        }
        error = call_address(game, 0x08C7B208u, {}).v0;
        if (error == 0u) {
            return word(game, self + 0x278u) == 0u ? 1u : 0u;
        }
    }
    const u32 outcome = func_08B120BC(game, error);
    put(game, self + 0x278u, outcome);
    return outcome == 0u ? 1u : 0u;
}

} // namespace gt::game
