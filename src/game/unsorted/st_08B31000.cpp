// Structured rewrites of functions from 08B31000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B31000 {

using namespace gt::game::structured;

// Sends a message from the object (a0): first_word (a1), data (a2) of length (a3, at most 0x100 and non-null when
// positive). Refuses (0) when the length is too big, the pointer is null with a positive length, or 0x08B2F5AC() is 0.
// Builds the 0x1A8-byte request at frame + 0x110 (0x08B36018), fills the header (first_word, length, the object's
// +0xA0/+0xA4 words, 0x80 bytes from object + 0x1C via 0x08B7C830, data at +0xA8), stamps it with the 64-bit
// 0x08B2E05C at +0xA0/+0xA4 and frame + 8/+0xC, sends {first_word, length, stamp, data} through 0x08B308FC
// (object, frame, length + 0x10, 3, 1, 0), then 0x08B2F950(object, request) and returns 1.
void func_08B31000(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first_word = argument(ctx, 1);
    const u32 data = argument(ctx, 2);
    const u32 length = argument(ctx, 3);
    GuestFrame frame(ctx, 0x2E0u);
    if (length >= 0x101u) {
        give(ctx, 0u);
        return;
    }
    const bool positive = signed_of(length) > 0;
    if (positive && data == 0u) {
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x08B2F5ACu) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 request = frame.at(0x110u);
    const u32 payload = frame.at(0x1B8u);
    call(rt, ctx, guest::memset, {request, 0u, 0x1A8u});
    put(rt, request, first_word);
    if (positive && data != 0u) call(rt, ctx, guest::memcpy, {payload, data, length});
    put(rt, frame.at(0x11Cu), word(rt, object + 0xA4u));
    put(rt, frame.at(0x114u), length);
    put(rt, frame.at(0x118u), word(rt, object + 0xA0u));
    call(rt, ctx, 0x08B7C830u, {frame.at(0x128u), object + 0x1Cu, 0x80u});
    const u64 stamp = call_wide(rt, ctx, 0x08B2E05Cu);
    const u32 stamp_low = static_cast<u32>(stamp);
    const u32 stamp_high = static_cast<u32>(stamp >> 32);
    const u32 stored_length = word(rt, frame.at(0x114u));
    const u32 stored_first = word(rt, frame.at(0x110u));
    put(rt, frame.at(0u), stored_first);
    put(rt, frame.at(4u), stored_length);
    put(rt, frame.at(8u), stamp_low);
    put(rt, frame.at(0xCu), stamp_high);
    put(rt, frame.at(0x1B0u), stamp_low);
    put(rt, frame.at(0x1B4u), stamp_high);
    call(rt, ctx, guest::memcpy, {frame.at(0x10u), payload, stored_length});
    const u32 total = word(rt, frame.at(4u)) + 0x10u;
    if (call(rt, ctx, 0x08B308FCu, {object, frame.at(0u), total, 3u, 1u, 0u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B2F950u, {object, request});
    give(ctx, 1u);
}

// Dispatches on selector (a1) for the object self (a0) with first (a2), second (a3), third (t0): 2 handles a
// step (shared with 0x08B314E4: byte +7 set is the answer, else 0x08B2FE44 then byte +7, zero tail-calls
// 0x08B30A6C); 3, 8, 10 run 0x08B2F5D0 and 0x08B31150 then tail-call 0x08B3120C; 7 runs 0x08B2FA04, 0x08B3120C,
// 0x08B31328 then tail-calls 0x08B30A6C; 9 tail-calls 0x08B2F70C(self, 8); the rest tail-call 0x08B30A6C.
void func_08B3141C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    if (selector >= 0xBu) {
        tail_call(ctx, 0x08B30A6Cu, {self, selector, first, second, third});
        return;
    }
    switch (selector) {
    case 2u: {
        if (u8_at(rt, self + 6u) == 0u) {
            const u32 base = self + 0x10000u;
            const u32 stored = word(rt, base + 0x963Cu);
            if (signed_of(stored) < 0 || second != 8u || word(rt, third) != word(rt, base + 0x9638u) ||
                word(rt, third + 4u) != stored) {
                tail_call(ctx, 0x08B2FBECu, {self, first, 0u, 0u});
                return;
            }
        }
        u32 flag = u8_at(rt, self + 7u);
        if (flag == 0u) {
            call(rt, ctx, 0x08B2FE44u, {self, first, 0u, 0u});
            flag = u8_at(rt, self + 7u);
        }
        if (flag == 0u) {
            tail_call(ctx, 0x08B30A6Cu, {self, selector, first, second, third});
            return;
        }
        give(ctx, flag);
        return;
    }
    case 3u:
    case 8u:
    case 10u:
        call(rt, ctx, 0x08B2F5D0u, {self, first});
        call(rt, ctx, 0x08B31150u, {self, first});
        tail_call(ctx, 0x08B3120Cu, {self});
        return;
    case 7u:
        call(rt, ctx, 0x08B2FA04u, {self, first});
        call(rt, ctx, 0x08B3120Cu, {self});
        call(rt, ctx, 0x08B31328u, {self, first});
        tail_call(ctx, 0x08B30A6Cu, {self, selector, first, second, third});
        return;
    case 9u:
        tail_call(ctx, 0x08B2F70Cu, {self, 8u});
        return;
    default:
        tail_call(ctx, 0x08B30A6Cu, {self, selector, first, second, third});
        return;
    }
}

// Calls 0x08C7A930(0x08CB549C, 1, a0, 0) and returns its result clamped to at least 0.
void func_08B318E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 result = call(rt, ctx, 0x08C7A930u, {0x08CB549Cu, 1u, value, 0u});
    give(ctx, signed_of(result) < 0 ? 0u : result);
}

// Asks the object self (a0) for virtual +0x64 then +0x10; when both are non-zero, 0x08C7AF20(9, frame, 0) fills a
// 16-byte record and, if non-negative, the record is copied to a1 (4 unaligned words, may be unaligned). Returns 1
// when copied (v1 = record +4, a0 = record +0xC, a1 = record +8), else 0.
void func_08B31C7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x90u);
    u32 result = 0u;
    if (call_virtual(rt, ctx, self, 0x64u, {self}) != 0u) {
        if (call_virtual(rt, ctx, self, 0x10u, {self}) != 0u) {
            if (signed_of(call(rt, ctx, 0x08C7AF20u, {9u, frame.at(0u), 0u})) >= 0) {
                for (u32 index = 0u; index < 4u; ++index) {
                    put_unaligned(rt, destination + 4u * index, word(rt, frame.at(4u * index)));
                }
                result = 1u;
            }
        }
    }
    give(ctx, result);
}

// The object's (a0) virtual +0x64 must answer non-zero. Then channel 0xD of 0x08C7AF20 fills the frame: its first
// word must be 1 (stored as a byte at a1; otherwise returns 1). Channel 0xE fills the frame again and its 0x80 bytes
// are copied to the block a2 (16-byte copies when a2 is 4-aligned, else bytes), then channel 0xF's first halfword
// goes to the word at t0. Returns 1 on success, 0 when a channel answers negative or +0x64 is zero.
void func_08B31D40(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag_out = argument(ctx, 1);
    const u32 block = argument(ctx, 2);
    const u32 word_out = argument(ctx, 4);
    GuestFrame frame(ctx, 0x90u);
    if (call_virtual(rt, ctx, object, 0x64u, {object}) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08C7AF20u, {0xDu, frame.at(0u)})) < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 present = word(rt, frame.at(0u)) == 1u ? 1u : 0u;
    put8(rt, flag_out, present);
    if (present == 0u) {
        give(ctx, 1u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08C7AF20u, {0xEu, frame.at(0u)})) < 0) {
        give(ctx, 0u);
        return;
    }
    if ((block & 3u) == 0u) {
        for (u32 offset = 0u; offset != 0x80u; offset += 0x10u) {
            for (u32 i = 0u; i < 0x10u; i += 4u) put(rt, block + offset + i, word(rt, frame.at(offset + i)));
        }
    } else {
        for (u32 offset = 0u; offset != 0x80u; ++offset) put8(rt, block + offset, u8_at(rt, frame.at(offset)));
    }
    if (signed_of(call(rt, ctx, 0x08C7AF20u, {0xFu, frame.at(0u)})) < 0) {
        give(ctx, 0u);
        return;
    }
    put(rt, word_out, u16_at(rt, frame.at(0u)));
    give(ctx, 1u);
}

// Under the lock from 0x08B35214(), allocates the 0x2C00-byte block from 0x08B318E4 into *out (a0) and stores it;
// unlocks, releases the holder from 0x08B2E0B0(out), and returns the 0x08C7AF08() answer.
void func_08B323E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = call(rt, ctx, 0x08B2E0B0u, {out});
    const u32 lock = call(rt, ctx, 0x08B35214u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 kept = call(rt, ctx, 0x08C7AF08u);
    const u32 block = call(rt, ctx, 0x08B318E4u, {0x2C00u});
    put(rt, out, block);
    call(rt, ctx, guest::heap_unlock, {lock});
    call(rt, ctx, 0x08B2E0A4u, {holder});
    give(ctx, kept);
}

// Initializes the object (a0): 0x08B321C8(self) must answer non-zero, 0x08B2EEB8(0x08D69110) and 0x08C7AE60()
// must not answer negative. Copies the 9-byte descriptor at self + 0xC into a frame record (8 bytes + byte at
// +0xC), creates a holder via 0x08B2E0B0(first_word, last_byte), takes the lock 0x08B35214(), locks it, resets
// self + 0x18 through 0x08B31918, allocates the 0x2C00-byte pool with 0x08C7AF18(0x2C00, 0x11, frame) (negative
// answer: 0x08B318E4(0x2C00) stored at self + 0x18), unlocks and releases the holder. On allocation failure calls
// 0x08C7AE40 and returns 0. Clears self + 4, registers 0x08B323CC(self) with 0x08C7AED0 (negative answer: frees via
// 0x08B323E4(self + 0x18) and 0x08C7AE40 and returns 0), stores the id at 0x08CE0C84 and returns 1.
void func_08B3265C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08B321C8u, {self}) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B2EEB8u, {0x08D69110u});
    if (signed_of(call(rt, ctx, 0x08C7AE60u)) < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 descriptor = self + 0xCu;
    const u32 first_word = word(rt, descriptor);
    const u32 second_word = word(rt, descriptor + 4u);
    const u32 last_byte = u8_at(rt, descriptor + 8u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(4u), first_word);
    put(rt, frame.at(8u), second_word);
    put8(rt, frame.at(0xCu), last_byte);
    const u32 holder = call(rt, ctx, 0x08B2E0B0u, {first_word, last_byte});
    const u32 lock = call(rt, ctx, 0x08B35214u);
    call(rt, ctx, guest::heap_lock, {lock});
    call(rt, ctx, 0x08B31918u, {self + 0x18u});
    const s32 pool = static_cast<s32>(call(rt, ctx, 0x08C7AF18u, {0x2C00u, 0x11u, frame.at(0u)}));
    if (pool < 0) put(rt, self + 0x18u, call(rt, ctx, 0x08B318E4u, {0x2C00u}));
    call(rt, ctx, guest::heap_unlock, {lock});
    call(rt, ctx, 0x08B2E0A4u, {holder});
    if (pool < 0) {
        call(rt, ctx, 0x08C7AE40u);
        give(ctx, 0u);
        return;
    }
    put(rt, self + 4u, 0u);
    const s32 registered = static_cast<s32>(call(rt, ctx, 0x08C7AED0u, {0x08B323CCu, self}));
    if (registered < 0) {
        call(rt, ctx, 0x08B323E4u, {self + 0x18u});
        call(rt, ctx, 0x08C7AE40u);
        give(ctx, 0u);
        return;
    }
    put(rt, 0x08CE0C84u, static_cast<u32>(registered));
    give(ctx, 1u);
}

// Phase/priority dispatch on the table at 0x08D69170: phase 1 with priority 0xFFFF tail-calls 0x08B328E8,
// phase 0 with priority 0xFFFF tail-calls 0x08B32994; otherwise returns 0xFFFF.
void func_08B329D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) {
            tail_call(ctx, 0x08B328E8u, {0x08D69170u});
            return;
        }
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) {
        tail_call(ctx, 0x08B32994u, {0x08D69170u});
        return;
    }
}

// Calls 0x08B332DC into a 2-word block on the stack, then 0x08B34D40(self + 4). Its block words go to self + 0x10
// (second) and self + 0xC (first), then 0x08B34D80(self + 4).
void func_08B33080(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 sub = self + 4u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B332DCu, {frame.at(0u)});
    call(rt, ctx, 0x08B34D40u, {sub});
    const u32 first = word(rt, frame.at(0u));
    const u32 second = word(rt, frame.at(4u));
    put(rt, self + 0x10u, second);
    put(rt, self + 0xCu, first);
    give_pair(ctx, first, second);
    call(rt, ctx, 0x08B34D80u, {sub});
}

} // namespace st_08B31000
} // namespace gt::game

GT_DECOMP(0x08B31000u, gt::game::st_08B31000::func_08B31000, gt::ReturnKind::Word);
GT_DECOMP(0x08B3141Cu, gt::game::st_08B31000::func_08B3141C, gt::ReturnKind::Word);
GT_DECOMP(0x08B318E4u, gt::game::st_08B31000::func_08B318E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B31C7Cu, gt::game::st_08B31000::func_08B31C7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B31D40u, gt::game::st_08B31000::func_08B31D40, gt::ReturnKind::Word);
GT_DECOMP(0x08B323E4u, gt::game::st_08B31000::func_08B323E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B3265Cu, gt::game::st_08B31000::func_08B3265C, gt::ReturnKind::Word);
GT_DECOMP(0x08B329D8u, gt::game::st_08B31000::func_08B329D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B33080u, gt::game::st_08B31000::func_08B33080, gt::ReturnKind::Word);
