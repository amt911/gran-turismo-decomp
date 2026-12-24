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
    float answer = 0.0f;
    {
        GuestFrame frame(ctx, 0x10u);
        answer = call_float(rt, ctx, 0x08B8C5D4u, {value, second});
    }
    tail_call(ctx, 0x08C31878u, {second}, {answer});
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
GT_DECOMP(0x08C306D0u, gt::game::st_08C2A304::func_08C306D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C3181Cu, gt::game::st_08C2A304::func_08C3181C, gt::ReturnKind::Word);
GT_DECOMP(0x08C318A0u, gt::game::st_08C2A304::func_08C318A0, gt::ReturnKind::Word);
GT_DECOMP(0x08C319A4u, gt::game::st_08C2A304::func_08C319A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C31B2Cu, gt::game::st_08C2A304::func_08C31B2C, gt::ReturnKind::Word);
GT_DECOMP(0x08C31C34u, gt::game::st_08C2A304::func_08C31C34, gt::ReturnKind::Word);
GT_DECOMP(0x08C31D3Cu, gt::game::st_08C2A304::func_08C31D3C, gt::ReturnKind::Word);
