// Structured rewrites of functions from 08C2A304 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C2A304 {

using namespace gt::game::structured;

// Copies 0x0C-byte records from first up to end into out: each is prepared by 0x08A6972C, its word +4 is copied and
// 0x08A76ABC copies +8. Returns the output cursor; a zero destination skips the copy but still advances.
void func_08C2C46C(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 source = begin;
    u32 destination = out;
    if (begin != end) {
        do {
            if (destination != 0u) {
                call(rt, ctx, 0x08A6972Cu, {destination, source});
                put(rt, destination + 4u, word(rt, source + 4u));
                call(rt, ctx, 0x08A76ABCu, {destination + 8u, source + 8u});
            }
            source += 0xCu;
            destination += 0xCu;
        } while (end != source);
    }
    give(ctx, destination);
}

// Stores the vtable 0x08CD4610 at self, calls 0x08A86D24(self), then tail-calls 0x08A5BC54(self, 0x14, 4).
void func_08C2D8E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD4610u);
        call(rt, ctx, 0x08A86D24u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x14u, 4u});
}

// Gcd-cycle rotate of the 4-byte reference-counted elements in [first, last) about middle; first == middle returns with v0
// untouched, last == middle returns last - first. The cycle count comes from 0x08BF8BD4, swaps go through 0x08A5BAD8 and
// the temporary is copied by 0x08A76ABC and destroyed by 0x08A5B9EC.
void func_08C2E514(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    if (first == middle) return;
    if (last == middle) {
        give(ctx, last - first);
        return;
    }
    GuestFrame frame(ctx, 0x60u);
    const s32 total = static_cast<s32>(last - first) >> 2;
    const s32 k = static_cast<s32>(middle - first) >> 2;
    const s32 l = total - k;
    if (k == l) {
        call(rt, ctx, 0x08C2E14Cu, {first, middle, middle});
        return;
    }
    const s32 divisor = static_cast<s32>(call(rt, ctx, 0x08BF8BD4u, {static_cast<u32>(total), static_cast<u32>(k)}));
    if (divisor <= 0) return;
    const u32 step = static_cast<u32>(k) << 2;
    const u32 other_step = static_cast<u32>(l) << 2;
    u32 cursor = first;
    u32 forward_limit = first + other_step;
    u32 cycle = 0u;
    do {
        call(rt, ctx, 0x08A76ABCu, {frame.at(0u), cursor});
        u32 resting = cursor;
        if (k < l) {
            const s32 cycles = l / divisor;
            if (cycles > 0) {
                u32 p = cursor;
                for (s32 j = 0; j != cycles; ++j) {
                    if (p > forward_limit) {
                        const u32 back = p - other_step;
                        if (back != p) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, back)});
                        p = back;
                    }
                    const u32 next = p + step;
                    if (next != p) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, next)});
                    p = next;
                }
                resting = p;
            }
        } else {
            const s32 cycles = k / divisor - 1;
            if (cycles > 0) {
                u32 p = cursor;
                for (s32 j = 0; j != cycles; ++j) {
                    const u32 limit = last - step;
                    if (p < limit) {
                        const u32 next = p + step;
                        if (p != next) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, next)});
                        p = next;
                    }
                    const u32 back = p - other_step;
                    if (p != back) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, back)});
                    p = back;
                }
                resting = p;
            }
        }
        if (resting != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {resting, word(rt, frame.at(0u))});
        ++cycle;
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        cursor += 4u;
        forward_limit += 4u;
    } while (static_cast<u32>(divisor) != cycle);
}

// Vector append of the value at a2: if position (a1) is the end and there is room, 0x08A76ABC copies the element in place;
// otherwise 0x08B8A03C grows. Returns the address of the element at index (position - begin) / 4.
void func_08C2F2E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 begin = word(rt, self);
    u32 end = word(rt, self + 4u);
    const u32 capacity = word(rt, self + 8u);
    const s32 index = static_cast<s32>(position - begin) >> 2;
    if (end != capacity && end == position) {
        if (end != 0u) {
            call(rt, ctx, 0x08A76ABCu, {end, value});
            end = word(rt, self + 4u);
        }
        put(rt, self + 4u, end + 4u);
    } else {
        call(rt, ctx, 0x08B8A03Cu, {self, position, value, end, capacity, begin});
    }
    give(ctx, word(rt, self) + static_cast<u32>(index) * 4u);
}

// Stores the vtable 0x08CB7440 at self, calls 0x08A7D4E4(self), then tail-calls 0x08A5BC54(self, 0x38, 4).
void func_08C306D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CB7440u);
        call(rt, ctx, 0x08A7D4E4u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x38u, 4u});
}

// Calls 0x08C31414(a2, a1) for a 64-bit result and tail-calls 0x08C317F4(a1, a1, v0, v1).
void func_08C3181C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    u32 low, high;
    {
        GuestFrame frame(ctx, 0x10u);
        const u64 answer = call_wide(rt, ctx, 0x08C31414u, {value, second});
        low = static_cast<u32>(answer);
        high = static_cast<u32>(answer >> 32);
    }
    tail_call(ctx, 0x08C317F4u, {second, second, low, high});
}

// Calls 0x08B8C5D4(a2, a1) for a float in f0 and tail-calls 0x08C31878(a1, f0).
void func_08C318A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B8C5D4u, {value, second});
    }
    tail_call(ctx, 0x08C31878u, {second});  // f0 becomes the callee's f12
}

// Calls 0x08C31504(a2, a1) for a 64-bit result and tail-calls 0x08C3197C(a1, a1, v0, v1).
void func_08C319A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    u32 low, high;
    {
        GuestFrame frame(ctx, 0x10u);
        const u64 answer = call_wide(rt, ctx, 0x08C31504u, {value, second});
        low = static_cast<u32>(answer);
        high = static_cast<u32>(answer >> 32);
    }
    tail_call(ctx, 0x08C3197Cu, {second, second, low, high});
}

// Calls 0x08C31474(a2, a1) and tail-calls 0x08C31B00(a1, result).
void func_08C31B2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    u32 answer;
    {
        GuestFrame frame(ctx, 0x10u);
        answer = call(rt, ctx, 0x08C31474u, {value, second});
    }
    tail_call(ctx, 0x08C31B00u, {second, answer});
}

// Calls 0x08C314BC(a2, a1) and tail-calls 0x08C31C08(a1, result).
void func_08C31C34(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    u32 answer;
    {
        GuestFrame frame(ctx, 0x10u);
        answer = call(rt, ctx, 0x08C314BCu, {value, second});
    }
    tail_call(ctx, 0x08C31C08u, {second, answer});
}

// Calls 0x08B8C590(a2, a1) and tail-calls 0x08C31D10(a1, result).
void func_08C31D3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    u32 answer;
    {
        GuestFrame frame(ctx, 0x10u);
        answer = call(rt, ctx, 0x08B8C590u, {value, second});
    }
    tail_call(ctx, 0x08C31D10u, {second, answer});
}

} // namespace st_08C2A304
} // namespace gt::game

GT_DECOMP(0x08C2C46Cu, gt::game::st_08C2A304::func_08C2C46C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2D8E0u, gt::game::st_08C2A304::func_08C2D8E0, gt::ReturnKind::Word);
GT_DECOMP(0x08C2E514u, gt::game::st_08C2A304::func_08C2E514, gt::ReturnKind::Word);
GT_DECOMP(0x08C2F2E4u, gt::game::st_08C2A304::func_08C2F2E4, gt::ReturnKind::Word);
GT_DECOMP(0x08C306D0u, gt::game::st_08C2A304::func_08C306D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C3181Cu, gt::game::st_08C2A304::func_08C3181C, gt::ReturnKind::Word);
GT_DECOMP(0x08C318A0u, gt::game::st_08C2A304::func_08C318A0, gt::ReturnKind::Word);
GT_DECOMP(0x08C319A4u, gt::game::st_08C2A304::func_08C319A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C31B2Cu, gt::game::st_08C2A304::func_08C31B2C, gt::ReturnKind::Word);
GT_DECOMP(0x08C31C34u, gt::game::st_08C2A304::func_08C31C34, gt::ReturnKind::Word);
GT_DECOMP(0x08C31D3Cu, gt::game::st_08C2A304::func_08C31D3C, gt::ReturnKind::Word);
