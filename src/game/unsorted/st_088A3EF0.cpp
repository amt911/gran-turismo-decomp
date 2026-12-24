// Structured rewrites of functions from 088A3EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A3EF0 {

using namespace gt::game::structured;

// Forwards to 0x08955AD0(object at this+0x18, 0.0f) when it exists, otherwise returns the null object value (v0 = 0).
void func_088A3EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x18u);
    if (object != 0u) {
        give(ctx, object);
        tail_call(ctx, 0x08955AD0u, {object});
    }
    give(ctx, 0u);
}

// Returns 0 when word(a0 + 0xC0) < word(a0 + 0x64) (signed); else the word at a0 + 0xB8 as a float times the result of
// 0x088CF8B0(a0), truncated toward zero.
void func_088CF978(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (s32_at(rt, self + 0xC0u) < s32_at(rt, self + 0x64u)) {
        give(ctx, 0u);
        return;
    }
    const float scale = static_cast<float>(float_at(rt, self + 0xB8u));
    const float value = call_float(rt, ctx, 0x088CF8B0u, {self}, {0.0f});
    give(ctx, static_cast<u32>(static_cast<s32>(scale * value)));
}

// (object, a1, a2, a3): 0x089624FC(object + 0x6A4, a1, a2, a3); when it answers non-zero: 0x088D5ED0(object + 4, 0, a2, a3),
// stores a2 at +0x6C0 and a3 at +0x6C4, 0x088FE2B4(word(object + 0x14)), 0x08B28C74(object + 0x6CC); v0 = 1 then, else 0.
void func_088D80D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call(rt, ctx, 0x089624FCu, {object + 0x6A4u, first, second, third});
    u32 result = 0u;
    if (answer != 0u) {
        call(rt, ctx, 0x088D5ED0u, {object + 4u, 0u, second, third});
        put(rt, object + 0x6C0u, second);
        call(rt, ctx, 0x088FE2B4u, {word(rt, object + 0x14u)});
        put(rt, object + 0x6C4u, third);
        call(rt, ctx, 0x08B28C74u, {object + 0x6CCu});
        result = 1u;
    }
    give(ctx, result);
}

// Adds a1 to the byte-swapped word at object + 4 and stores the byte-swapped sum back; tail-calls 0890815C(object, sum).
void func_08907634(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = __builtin_bswap32(__builtin_bswap32(word(rt, object + 4u)) + argument(ctx, 1));
    put(rt, object + 4u, value);
    give(ctx, object);
    tail_call(ctx, 0x0890815Cu, {object, __builtin_bswap32(value)});
}

} // namespace st_088A3EF0
} // namespace gt::game

GT_DECOMP(0x088A3EF0u, gt::game::st_088A3EF0::func_088A3EF0, gt::ReturnKind::Word);
GT_DECOMP(0x088CF978u, gt::game::st_088A3EF0::func_088CF978, gt::ReturnKind::Word);
GT_DECOMP(0x088D80D4u, gt::game::st_088A3EF0::func_088D80D4, gt::ReturnKind::Word);
GT_DECOMP(0x08907634u, gt::game::st_088A3EF0::func_08907634, gt::ReturnKind::Word);
