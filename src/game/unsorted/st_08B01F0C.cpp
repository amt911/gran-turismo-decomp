// Structured rewrites of functions from 08B01F0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B01F0C {

using namespace gt::game::structured;

// Under the heap lock on 0x08D473C0, reads the record at [a0]+0xD4: when byte +0x29 is set, asks 0x08B09530(record) and
// 0x08B09530(a1) and, if both answer the same, clears byte +0x28 and answers 1. Otherwise, byte +0x29 still set answers 0;
// clear, it runs 0x08B09298(record, a1), sets +0x29, clears +0x28 and answers 1.
void func_08B09C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {0x08D473C0u});
    const u32 record = word(rt, self) + 0xD4u;
    if (u8_at(rt, record + 0x29u) != 0u) {
        const u32 first = call(rt, ctx, 0x08B09530u, {record});
        const u32 second = call(rt, ctx, 0x08B09530u, {key});
        if (first == second) {
            put8(rt, record + 0x28u, 0u);
            call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
            give(ctx, 1u);
            return;
        }
    }
    if (u8_at(rt, record + 0x29u) != 0u) {
        call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B09298u, {record, key});
    put8(rt, record + 0x29u, 1u);
    put8(rt, record + 0x28u, 0u);
    call(rt, ctx, guest::heap_unlock, {0x08D473C0u});
    give(ctx, 1u);
}

// Writes the save of self (a0): copies the file named at self+0xAC to storage in 0x20000-byte chunks, then the 0x40-byte
// key block. The outcome is left at self+0x278; returns 1 when it is 0 after the key block, else 0.
void func_08B14188(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 save = call(rt, ctx, 0x08B1D7F0u, {0x08CB4BA0u, 0u});
    call(rt, ctx, 0x08C7B218u, {save});
    const u32 busy = call(rt, ctx, 0x08C7B210u, {save});
    if (busy != 0u) {
        put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {busy}));
        give(ctx, 0u);
        return;
    }
    u64 remaining = call_wide(rt, ctx, 0x08B1212Cu, {self});
    const u32 buffer = call(rt, ctx, 0x08B2B4D8u, {0x40u, 0x20000u});
    put(rt, frame.at(0x10u), buffer);
    const u32 sector_bytes = call(rt, ctx, 0x08B3412Cu);
    put(rt, frame.at(0xCu), sector_bytes);
    const u32 file = call(rt, ctx, 0x08B33C0Cu, {self + 0xACu, 0x4001u, 0u});
    if (signed_of(file) < 0) {
        put(rt, self + 0x278u, 2u);
    } else {
        const u64 position = call_wide(rt, ctx, 0x08B33B30u, {file, 0u, word(rt, self + 0x254u), 0u, 0u});
        if (word(rt, self + 0x254u) != static_cast<u32>(position) || static_cast<u32>(position >> 32) != 0u) {
            put(rt, self + 0x278u, 2u);
            call(rt, ctx, 0x08C7B228u);
        } else {
            u64 done = 0u;
            for (;;) {
                // The chunk size is kept in the frame, twice.
                put(rt, frame.at(4u), 0x20000u);
                put(rt, frame.at(0u), 0x20000u);
                if (u8_at(rt, self + 0x27Cu) != 0u) {
                    put(rt, self + 0x278u, 1u);
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                const u32 current_bytes = call(rt, ctx, 0x08B3412Cu);
                if (word(rt, frame.at(0xCu)) != current_bytes) {
                    put(rt, self + 0x278u, 2u);
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                u64 chunk = 0x20000u;
                if (remaining <= 0x20000u) {
                    chunk = remaining;
                    put(rt, frame.at(4u), static_cast<u32>(chunk));
                    put(rt, frame.at(0u), static_cast<u32>(chunk));
                }
                const u32 read = call(rt, ctx, 0x08B33D3Cu, {file, word(rt, frame.at(0x10u)), word(rt, frame.at(4u))});
                const u32 wanted = word(rt, frame.at(0u));
                put(rt, frame.at(8u), read);
                if (read != wanted) {
                    put(rt, self + 0x278u, 2u);
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                const u32 written = call(rt, ctx, 0x08C7B238u,
                                         {0x08CB4BD4u, 0u, static_cast<u32>(done), static_cast<u32>(done >> 32),
                                          word(rt, frame.at(0x10u)), word(rt, frame.at(4u))});
                remaining -= chunk;
                done += chunk;
                if (written != word(rt, frame.at(8u))) {
                    put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {written}));
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                const u32 copied = word(rt, self + 0x274u) + word(rt, frame.at(4u));
                put(rt, self + 0x274u, copied);
                if (remaining == 0u) {
                    give(ctx, copied);
                    const u32 error = call(rt, ctx, 0x08C7B208u);
                    if (error != 0u) put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {error}));
                    break;
                }
            }
        }
        call(rt, ctx, 0x08B33A24u, {file});
    }
    call(rt, ctx, guest::free, {word(rt, frame.at(0x10u))});
    if (word(rt, self + 0x278u) != 0u) {
        give(ctx, 0u);
        return;
    }

    call_virtual(rt, ctx, self, 0x24u, {self});
    const u32 id_low = given(ctx), id_high = given_high(ctx);
    const u32 key_block = 0x08D47500u;
    if (call(rt, ctx, 0x08B136A8u, {key_block, 0u, id_low, id_high}) == 0u) {
        put(rt, self + 0x278u, 2u);
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B13DC8u, {0u, key_block, 0x40u});
    u32 key = 0xCCu;
    for (u32 i = 0u; i < 0x40u; ++i) {
        const u32 byte = u8_at(rt, key_block + i);
        put8(rt, key_block + i, byte ^ key);
        key = byte;
    }
    u32 error = call(rt, ctx, 0x08C7B210u, {save, key});
    if (error == 0u) {
        const u32 written = call(rt, ctx, 0x08C7B230u, {0x08CB4BE4u, key_block, 0x40u});
        if (written != 0x40u) {
            put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {written}));
            call(rt, ctx, 0x08C7B228u);
            give(ctx, word(rt, self + 0x278u) == 0u ? 1u : 0u);
            return;
        }
        error = call(rt, ctx, 0x08C7B208u);
        if (error == 0u) {
            give(ctx, word(rt, self + 0x278u) == 0u ? 1u : 0u);
            return;
        }
    }
    const u32 outcome = call(rt, ctx, 0x08B120BCu, {error});
    put(rt, self + 0x278u, outcome);
    give(ctx, outcome == 0u ? 1u : 0u);
}

} // namespace st_08B01F0C
} // namespace gt::game

GT_DECOMP(0x08B09C78u, gt::game::st_08B01F0C::func_08B09C78, gt::ReturnKind::Word);
GT_DECOMP(0x08B14188u, gt::game::st_08B01F0C::func_08B14188, gt::ReturnKind::Word);
