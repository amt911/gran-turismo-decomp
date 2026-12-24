// Structured rewrites of functions from 08B3141C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3141C {

using namespace gt::game::structured;

// Dispatches on selector (a1) for the object self (a0) with first (a2), second (a3), third (t0): 2 checks the step
// (byte +6 clear requires second == 8 and third == *(self+0x10000+0x9638..0x963C) with the high word non-negative,
// else tail-calls 0x08B2FBEC; byte +7 zero runs 0x08B2FE44 then returns 0x08B315D8 if still zero, else byte +7,
// or tail-calls 0x08B30A6C when the byte is set); 3, 8, 10 run 0x08B2F5D0 and 0x08B31150 then tail-call 0x08B3120C;
// 7 runs 0x08B2FA04, 0x08B3120C, 0x08B31328 then tail-calls 0x08B30A6C; 9 tail-calls 0x08B2F70C(self, 8); the rest
// tail-call 0x08B30A6C.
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
        if (flag != 0u) {
            give(ctx, flag);
            return;
        }
        call(rt, ctx, 0x08B2FE44u, {self, first, 0u, 0u});
        flag = u8_at(rt, self + 7u);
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
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08C7A930u, {0x08CB549Cu, 1u, value, 0u});
    give(ctx, signed_of(result) < 0 ? 0u : result);
}

// Walks the list that 0x08C7AEF8 returns for the record at a0 (whose word +4 must be 2) and copies up to a2 entries of
// 0x14 bytes into the output at a1: word +4 to +0, words +8..+0xF to +4, and the six bytes at +0x10 to +0xC. Returns
// -1 when the record is not of type 2, 0 for an empty or failed list, else the number of entries copied.
void func_08B31FAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x1F0u);
    u32 written = 0xFFFFFFFFu;
    if (word(rt, record + 4u) == 2u) {
        put(rt, frame.at(0u), 0u);
        const s32 status = signed_of(call(rt, ctx, 0x08C7AEF8u, {frame.at(0u), 0u}));
        if (status >= 0) {
            if (word(rt, frame.at(0u)) == 0u) {
                written = 0u;
            } else {
                const s32 second_status = signed_of(call(rt, ctx, 0x08C7AEF8u, {frame.at(0u), frame.at(4u)}));
                u32 node = word(rt, frame.at(0u));
                if (second_status >= 0 && node != 0u) {
                    u32 dest = out;
                    u32 copied = 0u;
                    for (;;) {
                        put(rt, dest, word(rt, node + 4u));
                        call(rt, ctx, 0x08B7C830u, {dest + 4u, node + 8u, 8u});
                        put(rt, dest + 0xCu, unaligned_word(rt, node + 0x10u));
                        put8(rt, dest + 0x10u, u8_at(rt, node + 0x14u));
                        put8(rt, dest + 0x11u, u8_at(rt, node + 0x15u));
                        ++copied;
                        dest += 0x14u;
                        if (copied == count) break;
                        node = word(rt, node);
                        if (node == 0u) break;
                    }
                    written = copied;
                } else {
                    written = 0u;
                }
            }
        }
    }
    give(ctx, written);
}

// (source = a0, a2:a3 = two keys, t0/t1 = two flags, t2 = optional output word): 0x08B33C0C looks the source up; when the
// handle is non-negative and the keys are not both zero, 0x08B33B30 checks them and 0x08B33D3C reads on a match (or
// both keys zero); 0x08B33A24 always releases. The handle (or its release answer, or 0x80020324 on a mismatch) goes to
// the output word when given. Returns the read value when 0x08B33D3C's answer is non-negative, else 0.
void func_08B33F44(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 key_a = argument(ctx, 2);
    const u32 key_b = argument(ctx, 3);
    const u32 flag_t0 = argument(ctx, 4);
    const u32 flag_t1 = argument(ctx, 5);
    const u32 out = argument(ctx, 6);
    GuestFrame frame(ctx, 0x30u);
    u32 result = 0u;
    const u32 handle = call(rt, ctx, 0x08B33C0Cu, {source, 1u, 0u, key_b});
    u32 stored = handle;
    if (signed_of(handle) >= 0) {
        bool read = (key_a | key_b) == 0u;
        if (!read) {
            const u64 checked = call_wide(rt, ctx, 0x08B33B30u, {handle, flag_t0, key_a, key_b, 0u});
            const u32 value = static_cast<u32>(checked);
            const u32 second = static_cast<u32>(checked >> 32);
            if (signed_of(second) < 0) {
                stored = call(rt, ctx, 0x08B33A24u, {handle});
                if (out != 0u) put(rt, out, stored);
                give(ctx, result);
                return;
            } else if (value == key_a && second == key_b) {
                read = true;
            } else {
                call(rt, ctx, 0x08B33A24u, {handle});
                stored = 0x80020324u;
                if (out != 0u) put(rt, out, stored);
                give(ctx, result);
                return;
            }
        }
        if (read) {
            const u32 answer = call(rt, ctx, 0x08B33D3Cu, {handle, flag_t0, flag_t1});
            if (signed_of(answer) >= 0) {
                result = answer;
                stored = 0u;
            } else {
                stored = answer;
            }
            const u32 released = call(rt, ctx, 0x08B33A24u, {handle});
            if (stored == 0u) stored = released;
        }
    }
    if (out != 0u) put(rt, out, stored);
    give(ctx, result);
}

// Swaps the shared-pointer handle at `slot` with the held handle at `held_at`: releases the old held handle, takes the
// new one over and retains it, then releases the temporary handle at `slot`.
static void swap_handle_r182(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 held_at) {
    release_block(rt, ctx, word(rt, held_at));
    const u32 next = word(rt, slot);
    if (next != 0u) {
        put(rt, held_at, next);
        count_up(rt, ctx, next + 4u);
    }
    release_block(rt, ctx, slot);
}

} // namespace st_08B3141C
} // namespace gt::game

GT_DECOMP(0x08B3141Cu, gt::game::st_08B3141C::func_08B3141C, gt::ReturnKind::Word);
GT_DECOMP(0x08B318E4u, gt::game::st_08B3141C::func_08B318E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B31FACu, gt::game::st_08B3141C::func_08B31FAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B33F44u, gt::game::st_08B3141C::func_08B33F44, gt::ReturnKind::Word);
