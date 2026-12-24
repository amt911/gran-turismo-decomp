// Structured rewrites of functions from 08B30A6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B30A6C {

using namespace gt::game::structured;

// Message dispatcher: under the lock at self+0x8FC builds a 0x18-byte message block on the stack
// (id 0x08B2F774(self, selector), payload words, optional first record bytes) and handles the id 11 short-message
// special case (pair at third+4/+8, 0x08B30660 / 0x08B308FC), then switches on the command word at +4:
// 3 builds a request block and calls 0x08B2F950, 4 calls 0x08B2FAD0, 5 copies the pair to self+0x9638, 6..13
// clear a matching entry of the 16-entry table at self+0x95B8, others fall through to the callback at self+0x14.
// Every path ends by unlocking; the callback gets (message, self+0x18).
void func_08B30A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x200u);
    const u32 lock = self + 0x8FCu;
    const u32 message = frame.at(0x20u);
    const u32 request = frame.at(0x38u);
    call(rt, ctx, 0x08B344E0u, {lock});
    if (word(rt, self + 0x14u) == 0u) {
        tail_call(ctx, 0x08B3457Cu, {lock});
        return;
    }
    for (u32 at = 0u; at <= 0x14u; at += 4u) put(rt, message + at, 0u);
    if (first != 0u) {
        put(rt, message + 8u, unaligned_word(rt, first));
        put8(rt, message + 0xCu, u8_at(rt, first + 4u));
        put8(rt, message + 0xDu, u8_at(rt, first + 5u));
    }
    const u32 id = call(rt, ctx, 0x08B2F774u, {self, selector});
    put(rt, message, id);
    put(rt, message + 0x10u, second);
    put(rt, message + 0x14u, third);
    u32 command = 0u;
    bool special = false;
    if (id == 11u && third != 0u && signed_of(second) > 0) {
        const u32 low = unaligned_word(rt, third + 4u);
        const u32 high = unaligned_word(rt, third + 8u);
        command = unaligned_word(rt, third);
        put(rt, message + 4u, command);
        put(rt, message + 0x14u, third + 0xCu);
        put(rt, message + 0x10u, second - 0xCu);
        if ((low | high) != 0u && u8_at(rt, self + 5u) != 0u) {
            if (!(word(rt, self + 0xA0u) == low && word(rt, self + 0xA4u) == high)) {
                if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
                    call(rt, ctx, 0x08B308FCu, {self, third + 0xCu, second - 0xCu, third + 0xCu, 1u, 1u});
                } else {
                    put(rt, frame.at(0u), 1u);
                    put(rt, frame.at(4u), 0u);
                    call(rt, ctx, 0x08B30660u,
                         {self, third + 0xCu, low, high, third + 0xCu, second - 0xCu, command, 1u});
                }
            }
        }
        if (command - 3u < 11u) special = true;
    }
    bool handled = false;
    if (special) {
        switch (command - 3u) {
        case 0u: {
            const u32 record = word(rt, message + 0x14u);
            put(rt, request, word(rt, record));
            put(rt, request + 4u, word(rt, record + 4u));
            put(rt, request + 0xA0u, word(rt, record + 8u));
            put(rt, request + 0xA4u, word(rt, record + 0xCu));
            call(rt, ctx, 0x08B79A88u, {frame.at(0xE0u), record + 0x10u, word(rt, record + 4u)});
            put(rt, request + 8u, word(rt, message + 8u));
            put(rt, request + 0xCu, word(rt, message + 0xCu));
            call(rt, ctx, 0x08B2F950u, {self, request});
            handled = true;
            break;
        }
        case 1u:
            call(rt, ctx, 0x08B2FAD0u, {self, word(rt, message + 0x14u), word(rt, message + 0x10u)});
            handled = true;
            break;
        case 2u:
            if (u8_at(rt, self + 5u) == 0u) {
                const u32 pair = word(rt, message + 0x14u);
                put(rt, self + 0x9638u, word(rt, pair));
                put(rt, self + 0x963Cu, word(rt, pair + 4u));
            }
            handled = true;
            break;
        case 9u:
        case 10u: {
            const u32 key_low = word(rt, message + 8u);
            const u32 key_high = word(rt, message + 0xCu);
            for (u32 index = 0u; index != 16u; ++index) {
                const u32 entry = self + 0x95B8u + index * 8u;
                if (word(rt, entry) != key_low) continue;
                if (word(rt, entry + 4u) == key_high) {
                    put(rt, entry, 0u);
                    put(rt, entry + 4u, 0u);
                    break;
                }
            }
            tail_call(ctx, 0x08B3457Cu, {lock});
            return;
        }
        default:
            break;
        }
    }
    if (!handled) call(rt, ctx, word(rt, self + 0x14u), {message, word(rt, self + 0x18u)});
    tail_call(ctx, 0x08B3457Cu, {lock});
}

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

// For each index below the count at object+0x10 (re-read after every call), tests the bit `index` in the
// bitmap at *bits and calls 0x08B37C24(object, bits, index) when it is set.
void func_08B37D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 bits = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    s32 count = static_cast<s32>(word(rt, object + 0x10u));
    for (s32 index = 0; index < count; ++index) {
        const s32 adjust = index < 0 ? 7 : 0;
        const s32 byte_offset = (index + adjust) >> 3;
        const u32 byte = u8_at(rt, word(rt, bits) + static_cast<u32>(byte_offset));
        const s32 shift = ((index + adjust) & 7) - adjust;
        const bool set = ((static_cast<s32>(byte) >> (shift & 31)) & 1) != 0;
        if (set) {
            call(rt, ctx, 0x08B37C24u, {object, bits, static_cast<u32>(index)});
            count = static_cast<s32>(word(rt, object + 0x10u));
        }
        give(ctx, static_cast<u32>(index) + 1u < static_cast<u32>(count) ? 1u : 0u);
    }
}

} // namespace st_08B30A6C
} // namespace gt::game

GT_DECOMP(0x08B30A6Cu, gt::game::st_08B30A6C::func_08B30A6C, gt::ReturnKind::Word);
GT_DECOMP(0x08B3141Cu, gt::game::st_08B30A6C::func_08B3141C, gt::ReturnKind::Word);
GT_DECOMP(0x08B33F44u, gt::game::st_08B30A6C::func_08B33F44, gt::ReturnKind::Word);
GT_DECOMP(0x08B37D8Cu, gt::game::st_08B30A6C::func_08B37D8C, gt::ReturnKind::Word);
