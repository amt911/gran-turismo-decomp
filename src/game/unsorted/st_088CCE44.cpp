// Structured rewrites of functions from 088CCE44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CCE44 {

using namespace gt::game::structured;

// Looks up the object at word[a0 + 4] with 0x088DA5F4 and tail-calls its virtual +8 method with (object, 0).
void func_088CE770(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x088DA5F4u, {word(rt, holder + 4u)});
    }
    if (object == 0u) return;
    tail_call(ctx, word(rt, word(rt, object) + 8u), {object, 0u});
}

// Looks up the object at word[a0 + 4] with 0x088DA5F4 and tail-calls its virtual +8 method with (object, 1).
void func_088CE7B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x088DA5F4u, {word(rt, holder + 4u)});
    }
    if (object == 0u) return;
    tail_call(ctx, word(rt, word(rt, object) + 8u), {object, 1u});
}

// Initialises the object: zeroes the header and members, builds the sub-objects through 0x088CEA34, 0x088CEA60 and
// 0x088CEA7C (with 0x08CDD21C), then tail-calls 0x088CED68.
void func_088CEDC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object + 0x130u, 0x78u);
        put(rt, object + 0x00u, 0u);
        put(rt, object + 0x04u, 0u);
        put(rt, object + 0x08u, 0u);
        put(rt, object + 0x0Cu, 0u);
        put(rt, object + 0x10u, 0u);
        put(rt, object + 0x98u, 0u);
        put(rt, object + 0x9Cu, 0u);
        put8(rt, object + 0x94u, 0u);
        put8(rt, object + 0x95u, 0u);
        put(rt, object + 0x134u, 0u);
        put(rt, object + 0x124u, 0u);
        call(rt, ctx, 0x088CEA34u, {object});
        call(rt, ctx, 0x088CEA60u, {object});
        put_float(rt, object + 0x13Cu, 1.0f);
        put(rt, object + 0x140u, 0u);
        put(rt, object + 0x144u, 0u);
        put(rt, object + 0x148u, 0u);
        put(rt, object + 0x14Cu, 0u);
        put(rt, object + 0x150u, 0u);
        put(rt, object + 0x154u, 0u);
        put(rt, object + 0x158u, 0u);
        call(rt, ctx, 0x088CEA7Cu, {object, 0x08CDD21Cu});
        put(rt, object + 0xA0u, 0u);
        put8(rt, object + 0xA4u, 0u);
        put8(rt, object + 0xA5u, 0u);
    }
    tail_call(ctx, 0x088CED68u, {object});
}

// Stores the four words a1..t0 at +0, +4, +8, +0xC, clears +0x124, +0xA0 and the bytes +0xA4, +0xA5, and tail-calls
// 0x088CEA34 with the object.
void func_088CEF14(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object + 0x0u, argument(ctx, 1));
    put(rt, object + 0x4u, argument(ctx, 2));
    put(rt, object + 0x8u, argument(ctx, 3));
    put(rt, object + 0xCu, argument(ctx, 4));
    put(rt, object + 0x124u, 0u);
    put(rt, object + 0xA0u, 0u);
    put8(rt, object + 0xA4u, 0u);
    put8(rt, object + 0xA5u, 0u);
    tail_call(ctx, 0x088CEA34u, {object});
}

// Updates the object's mode and counter and fills the floats at +0x138/+0x13C from the handle of word[+0xC] according
// to the mode; v0 = 4, 1, the handle's byte or the last call's result.
void func_088CF328(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, object + 0x12Cu) == 2u) {
        const u32 next = word(rt, object + 0x128u) + 1u;
        const bool below = static_cast<s32>(next) < static_cast<s32>(word(rt, object + 0x124u));
        put(rt, object + 0x128u, next);
        if (!below) {
            if (u8_at(rt, object + 0x94u) == 0u) {
                put(rt, object + 0x12Cu, 4u);
                give(ctx, 4u);
                return;
            }
            put(rt, object + 0x128u, 0u);
        }
    }
    const u32 quiet = u8_at(rt, object + 0x95u);
    if (quiet != 0u) {
        put_float(rt, object + 0x13Cu, 100.0f);
        put(rt, object + 0x138u, 0u);
        give(ctx, quiet);
        return;
    }
    const u32 handle = call(rt, ctx, 0x088FE2FCu, {word(rt, object + 0xCu)});
    if (handle == 0u) return;
    const u32 mode = word(rt, object + 0x12Cu);
    if (mode == 0u || mode == 2u) {
        put_float(rt, object + 0x138u, call_float(rt, ctx, 0x088FDC78u, {handle, word(rt, object + 0x128u)}));
        put_float(rt, object + 0x13Cu, call_float(rt, ctx, 0x088FDCF4u, {handle, word(rt, object + 0x128u)}));
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    put_float(rt, object + 0x138u, call_float(rt, ctx, 0x088FDB9Cu, {handle, word(rt, object + 0x128u)}));
    put(rt, object + 0xE4u, 0u);
}

// Converts the object's word +0xAC to float, divides by the result of 0x088FB028(0x088FE518(word[+0xC])), stores the
// quotient at +0xDC and a level 0..4 at +0xE0 (v0 = the level).
void func_088CF7DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 handle = call(rt, ctx, 0x088FE518u, {word(rt, object + 0xCu)});
    const float divisor = call_float(rt, ctx, 0x088FB028u, {handle});
    const s32 count = s32_at(rt, object + 0xACu);
    const float ratio = static_cast<float>(count) / divisor;
    if (ratio < 0.25f) {
        put(rt, object + 0xE0u, 0u);
    } else if (ratio < 0.5f) {
        put(rt, object + 0xE0u, 1u);
        give(ctx, 1u);
    } else if (ratio < 0.75f) {
        put(rt, object + 0xE0u, 2u);
        give(ctx, 2u);
    } else if (ratio < 1.0f) {
        put(rt, object + 0xE0u, 3u);
        give(ctx, 3u);
    } else {
        put(rt, object + 0xE0u, 4u);
        give(ctx, 4u);
    }
    put_float(rt, object + 0xDCu, static_cast<float>(count) / divisor);
}

// If word[+0xC0] < word[+0x64] (signed) leaves v0 = 1, else calls 0x088CF978 then 0x088CF2CC(self, word[+0xB4], its
// result), stores that at +0xB4 and adds the float +0xD4 into +0xD0; always clears +0xD4 and +0xB8.
void func_088CF9C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (s32_at(rt, object + 0xC0u) < s32_at(rt, object + 0x64u)) {
        give(ctx, 1u);
    } else {
        call(rt, ctx, 0x088CF978u);
        const u32 result = call(rt, ctx, 0x088CF2CCu, {object, word(rt, object + 0xB4u), given(ctx)});
        put(rt, object + 0xB4u, result);
        put_float(rt, object + 0xD0u, float_at(rt, object + 0xD0u) + float_at(rt, object + 0xD4u));
    }
    put(rt, object + 0xD4u, 0u);
    put(rt, object + 0xB8u, 0u);
}

// Looks up an entry through 0x088DA788(word[self], word[self + 0x10]); when its +0x14 and +0x18 words match and entry[0]
// is not below entry[+0xC], asks the handle of word[+0xC] for a distance and returns 1 when it is positive, else 0.
void func_088CFCD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x088DA788u, {word(rt, self), word(rt, self + 0x10u)});
    u32 result = 0u;
    if (word(rt, entry + 0x14u) == word(rt, entry + 0x18u) && !(float_at(rt, entry) < float_at(rt, entry + 0xCu))) {
        const u32 handle = call(rt, ctx, 0x088FE2FCu, {word(rt, self + 0xCu)});
        if (handle != 0u) {
            if (u8_at(rt, self + 0x95u) != 0u) {
                if (static_cast<s32>(word(rt, entry + 0x18u)) >= 2) {
                    const u32 owner = call(rt, ctx, 0x088FE518u, {word(rt, self + 0xCu)});
                    if (static_cast<s32>(call(rt, ctx, 0x088FB144u, {owner},
                                              {0.0f, float_at(rt, entry + 0x4u), float_at(rt, entry)})) > 0) {
                        result = 1u;
                    }
                }
            } else {
                const u32 owner = call(rt, ctx, 0x088FE518u, {word(rt, self + 0xCu)});
                const float zero = call_float(rt, ctx, 0x088FDC18u, {handle});
                if (static_cast<s32>(call(rt, ctx, 0x088FB144u, {owner},
                                          {zero, float_at(rt, entry + 0x4u), float_at(rt, entry)})) > 0) {
                    result = 1u;
                }
            }
        }
    }
    give(ctx, result);
}

// Calls 0x088D04FC(object + 0x98, object + 0x88), then tail-calls 0x088D04F0(object + 0x88).
void func_088D0674(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = argument(ctx, 0) + 0x88u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088D04FCu, {argument(ctx, 0) + 0x98u, second});
    }
    tail_call(ctx, 0x088D04F0u, {second});
}

// Copies the 0x1CC-byte record from src to dst (unaligned-safe), resets fields when flag & 0xFF == 1, then returns
// src + 0x088D06A4(word[dst + 0x1C4], word[dst + 0x1BC], flag, src + 0x1C0).
void func_088D06AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    for (u32 offset = 0u; offset < 0x1CCu; offset += 4u) put(rt, dst + offset, unaligned_word(rt, src + offset));
    if (flag == 1u) {
        put(rt, dst + 0x78u, 0x481907FFu);
        put(rt, dst + 0x18u, flag);
        put(rt, dst + 0x10u, 0u);
        put(rt, dst + 0x14u, flag);
    }
    const u32 size = call(rt, ctx, 0x088D06A4u, {word(rt, dst + 0x1C4u), word(rt, dst + 0x1BCu), flag, src + 0x1C0u});
    give(ctx, src + size);
}

// Calls 0x088FB100(a1, 0) with the floats at object + 0 and + 4; sets byte +0x3C to 0 when the result is >= 0 (not NaN),
// else 1; v0 = 1.
void func_088D0A60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const float result = call_float(rt, ctx, 0x088FB100u, {argument(ctx, 1), 0u},
                                    {float_at(rt, object), float_at(rt, object + 4u)});
    give(ctx, 1u);
    put8(rt, object + 0x3Cu, 0.0f <= result ? 0u : 1u);
}

} // namespace st_088CCE44
} // namespace gt::game

GT_DECOMP(0x088CE770u, gt::game::st_088CCE44::func_088CE770, gt::ReturnKind::Word);
GT_DECOMP(0x088CE7B0u, gt::game::st_088CCE44::func_088CE7B0, gt::ReturnKind::Word);
GT_DECOMP(0x088CEDC4u, gt::game::st_088CCE44::func_088CEDC4, gt::ReturnKind::Word);
GT_DECOMP(0x088CEF14u, gt::game::st_088CCE44::func_088CEF14, gt::ReturnKind::Word);
GT_DECOMP(0x088CF328u, gt::game::st_088CCE44::func_088CF328, gt::ReturnKind::Word);
GT_DECOMP(0x088CF7DCu, gt::game::st_088CCE44::func_088CF7DC, gt::ReturnKind::Word);
GT_DECOMP(0x088CF9C4u, gt::game::st_088CCE44::func_088CF9C4, gt::ReturnKind::Word);
GT_DECOMP(0x088CFCD4u, gt::game::st_088CCE44::func_088CFCD4, gt::ReturnKind::Word);
GT_DECOMP(0x088D0674u, gt::game::st_088CCE44::func_088D0674, gt::ReturnKind::Word);
GT_DECOMP(0x088D06ACu, gt::game::st_088CCE44::func_088D06AC, gt::ReturnKind::Word);
GT_DECOMP(0x088D0A60u, gt::game::st_088CCE44::func_088D0A60, gt::ReturnKind::Word);
