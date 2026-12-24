// Structured rewrites of functions from 08B14188 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B14188 {

using namespace gt::game::structured;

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
                if (call(rt, ctx, 0x08B3412Cu) != sector_bytes) {
                    put(rt, self + 0x278u, 2u);
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                const u64 chunk = remaining <= 0x20000u ? remaining : 0x20000u;
                const u32 size = static_cast<u32>(chunk);
                if (remaining <= 0x20000u) {
                    put(rt, frame.at(4u), size);
                    put(rt, frame.at(0u), size);
                }
                const u32 read = call(rt, ctx, 0x08B33D3Cu, {file, buffer, size});
                put(rt, frame.at(8u), read);
                if (read != size) {
                    put(rt, self + 0x278u, 2u);
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                const u32 written = call(rt, ctx, 0x08C7B238u,
                                         {0x08CB4BD4u, 0u, static_cast<u32>(done), static_cast<u32>(done >> 32), buffer, size});
                remaining -= chunk;
                done += chunk;
                if (written != read) {
                    put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {written}));
                    call(rt, ctx, 0x08C7B228u);
                    break;
                }
                const u32 copied = word(rt, self + 0x274u) + size;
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
    call(rt, ctx, guest::free, {buffer});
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

// Looks up the slot of the object at self+0x1E0 under 0x08B344E0 / 0x08B3457C. With 0xB0000 set in 0x08B2DDF4's answer
// the record at self+0x258..0x260 is reset to -1; otherwise 0x08B3412C gives the slot and, when it differs from the stored
// one, the record is rewritten through 0x08B11E3C and (for a positive slot) 0x08B144F0. Returns the slot.
void func_08B14724(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = self + 0x1E0u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {object});
    const u32 flags = call(rt, ctx, 0x08B2DDF4u, {object});
    u32 slot = 0xFFFFFFFFu;
    if ((flags & 0xB0000u) != 0u) {
        put(rt, self + 0x260u, 0xFFFFFFFFu);
        put8(rt, self + 0x258u, 0u);
        put(rt, self + 0x25Cu, 0xFFFFFFFFu);
    } else {
        slot = call(rt, ctx, 0x08B3412Cu, {object});
        if (slot != word(rt, self + 0x25Cu)) {
            put(rt, self + 0x260u, 0xFFFFFFFFu);
            put(rt, self + 0x25Cu, slot);
            put8(rt, self + 0x258u, 0u);
            call(rt, ctx, 0x08B11E3Cu, {self});
            if (signed_of(slot) > 0) {
                const u32 ok = call(rt, ctx, 0x08B144F0u, {self});
                put8(rt, self + 0x258u, ok);
                if (ok != 0u) put(rt, self + 0x260u, slot);
            }
        }
        slot = word(rt, self + 0x260u);
    }
    call(rt, ctx, 0x08B3457Cu, {object});
    give(ctx, slot);
}

// Calls virtual +0xA0 of self, passes the result to 0x08B17A98, then calls virtual +0xB8 when record+0x7C is 8 else
// virtual +0xBC (with that result as a1 and a2), stores its answer at record+0xA8 and tail-calls 0x08B17AA8 on the +0xA0 result.
void func_08B16B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    u32 handle;
    {
        GuestFrame frame(ctx, 0x10u);
        handle = call_virtual(rt, ctx, self, 0xA0u, {self});
        const u32 second = call(rt, ctx, 0x08B17A98u, {handle});
        const u32 kind = word(rt, record + 0x7Cu);
        u32 answer;
        if (kind == 8u) {
            answer = call_virtual(rt, ctx, self, 0xB8u, {self, second, second});
        } else {
            answer = call_virtual(rt, ctx, self, 0xBCu, {self, second, second});
        }
        put(rt, record + 0xA8u, answer);
    }
    tail_call(ctx, 0x08B17AA8u, {handle});
}

// Compares the two lists `first` (a0) and `second` (a1): 0x08B1F4E8/0x08B1F6D8 prepare the second, then the loop walks
// both through 0x08B1F67C and 0x08B1F4F4, and 0x08B1F5DC reports; returns the last 0x08B1F5DC result.
void func_08B1F1C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 size = call(rt, ctx, 0x08B1F4E8u, {second});
    call(rt, ctx, 0x08B1F6D8u, {second, 0u, size});
    for (;;) {
        const u32 p = call(rt, ctx, 0x08B1F67Cu, {first, frame.at(0u)});
        const u32 q = call(rt, ctx, 0x08B1F67Cu, {p, frame.at(4u)});
        const u32 slot = word(rt, frame.at(0u));
        if ((call(rt, ctx, 0x08B1F4F4u, {first, p, slot}) & 0xFFu) == 0u) continue;
        if (q != 0u) {
            const u32 current = word(rt, frame.at(0u));
            call(rt, ctx, 0x08B1F5DCu, {first, p, q, current, current + 1u});
            continue;
        }
        const u32 slot4 = word(rt, frame.at(4u));
        const u32 done = call(rt, ctx, 0x08B1F5DCu, {p, 0u, second, slot4, slot4 + 1u});
        if ((done & 0xFFu) == 0u) continue;
        const u32 last_slot = word(rt, frame.at(0u));
        call(rt, ctx, 0x08B1F5DCu, {first, p, second, last_slot, last_slot + 1u});
        break;
    }
}

} // namespace st_08B14188
} // namespace gt::game

GT_DECOMP(0x08B14188u, gt::game::st_08B14188::func_08B14188, gt::ReturnKind::Word);
GT_DECOMP(0x08B14724u, gt::game::st_08B14188::func_08B14724, gt::ReturnKind::Word);
GT_DECOMP(0x08B16B1Cu, gt::game::st_08B14188::func_08B16B1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1F1C4u, gt::game::st_08B14188::func_08B1F1C4, gt::ReturnKind::Word);
