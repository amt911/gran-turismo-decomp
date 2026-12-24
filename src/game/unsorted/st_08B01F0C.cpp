// Structured rewrites of functions from 08B01F0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B01F0C {

using namespace gt::game::structured;

// Forwards to 0x08B01D1C with eight register and four stack arguments; when group (a3) >= other group (t3) the two ends
// are passed swapped, with the side flipped (unless it is 2) and a vector built from the fourth stack word.
void func_08B01F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 side = argument(ctx, 2);
    const u32 group = argument(ctx, 3);
    const u32 first_word = argument(ctx, 4);
    const u32 second_word = argument(ctx, 5);
    const u32 position = argument(ctx, 6);
    const u32 other_group = argument(ctx, 7);
    GuestFrame frame(ctx, 0x50u);
    // The callee-saved registers and ra are visible in the live frame at every call.
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                       {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    const u32 other_first_word = word(rt, frame.at(0x50u));
    const u32 source = word(rt, frame.at(0x5Cu));
    if (signed_of(group) < signed_of(other_group)) {
        put(rt, frame.at(0u), other_first_word);
        put(rt, frame.at(4u), word(rt, frame.at(0x54u)));
        const u32 other_position = word(rt, frame.at(0x58u));
        put(rt, frame.at(0xCu), source);
        put(rt, frame.at(8u), other_position);
        call(rt, ctx, 0x08B01D1Cu,
             {container, out, side, group, first_word, second_word, position, other_group});
    } else {
        const u32 converted = call(rt, ctx, 0x08C46D64u, {source});
        put(rt, frame.at(0x10u), converted);
        call(rt, ctx, 0x08BAE364u, {frame.at(0x14u), converted});
        const u32 other_second_word = word(rt, frame.at(0x54u));
        const u32 other_position = word(rt, frame.at(0x58u));
        const u32 swapped_side = side != 2u ? side ^ 1u : side;
        put(rt, frame.at(0u), first_word);
        put(rt, frame.at(4u), second_word);
        put(rt, frame.at(8u), position);
        put(rt, frame.at(0xCu), frame.at(0x14u));
        call(rt, ctx, 0x08B01D1Cu,
             {container, out, swapped_side, other_group, other_first_word, other_second_word, other_position, group});
    }
}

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

GT_DECOMP(0x08B01F0Cu, gt::game::st_08B01F0C::func_08B01F0C, gt::ReturnKind::Word);
GT_DECOMP(0x08B09C78u, gt::game::st_08B01F0C::func_08B09C78, gt::ReturnKind::Word);
GT_DECOMP(0x08B14188u, gt::game::st_08B01F0C::func_08B14188, gt::ReturnKind::Word);
