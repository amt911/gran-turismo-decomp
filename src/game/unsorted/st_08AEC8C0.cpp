// Structured rewrites of functions from 08AEC8C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEC8C0 {

using namespace gt::game::structured;

// Shifts the argument registers down (a2 = a1, a3 = a2, t0 = a3, t2 = t0, t3 = t1), zeroes a1 and t1, puts -1 on the
// stack, and calls 0x08AED688 with all eight argument registers set.
void func_08AED98C(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4);
    const u32 arg5 = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 0xFFFFFFFFu);
    call(rt, ctx, 0x08AED688u, {arg0, 0u, arg1, arg2, arg3, 0u, arg4, arg5});
}

// (index, complain): returns the voice record word(0x08D41AD0 + 0x478) + 0x60B0 * index when 0 <= index < count (+0x47C)
// and its byte +0x3A is zero; otherwise logs when complain is set and bit 0 of 0x08CDFB3C is set, and returns 0.
void func_08AEDA20(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kBlock = 0x08D41AD0u;
    const s32 index = signed_of(argument(ctx, 0));
    const u32 complain = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (index >= 0 && index < signed_of(word(rt, kBlock + 0x47Cu))) {
        const u32 record = word(rt, kBlock + 0x478u) + static_cast<u32>(index) * 0x60B0u;
        if (record != 0u && u8_at(rt, record + 0x3Au) == 0u) {
            give(ctx, record);
            return;
        }
    }
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0x9D4u, 0x08C92334u, complain,
                                    static_cast<u32>(index), argument(ctx, 6), argument(ctx, 7)});
        give(ctx, 0u);
        return;
    }
    give(ctx, 0u);
}

// When 0x08D41AD0 + 0x4DC is set, tears down the sound session: stops the handle +0x4EC (0x08C7AA08 / 0x08C7A9D8 /
// 0x08C7AAA0, clearing +0x4E8), closes the handles +0x4FC..+0x4F0 (0x08C7A9C8 / 0x08C7A9E0) and frees +0x500 (0x08AD85C8);
// then zeroes the 8 words at +0x514 and returns that address.
void func_08AEE490(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kBlock = 0x08D41AD0u;
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, kBlock + 0x4DCu) == 0u) {
        give(ctx, 0x08D40000u);
        return;
    }
    if (signed_of(word(rt, kBlock + 0x4ECu)) >= 0) {
        put(rt, kBlock + 0x4E8u, 0u);
        call(rt, ctx, 0x08C7AA08u, {word(rt, kBlock + 0x4F0u), 1u});
        call(rt, ctx, 0x08C7A9D8u, {word(rt, kBlock + 0x4ECu), 0u});
        call(rt, ctx, 0x08C7AAA0u, {word(rt, kBlock + 0x4ECu)});
        put(rt, kBlock + 0x4ECu, 0xFFFFFFFFu);
    }
    if (signed_of(word(rt, kBlock + 0x4FCu)) >= 0) {
        call(rt, ctx, 0x08C7A9C8u, {word(rt, kBlock + 0x4FCu)});
        put(rt, kBlock + 0x4FCu, 0xFFFFFFFFu);
    }
    if (signed_of(word(rt, kBlock + 0x4F8u)) >= 0) {
        call(rt, ctx, 0x08C7A9E0u, {word(rt, kBlock + 0x4F8u)});
        put(rt, kBlock + 0x4F8u, 0xFFFFFFFFu);
    }
    if (signed_of(word(rt, kBlock + 0x4F4u)) >= 0) {
        call(rt, ctx, 0x08C7A9E0u, {word(rt, kBlock + 0x4F4u)});
        put(rt, kBlock + 0x4F4u, 0xFFFFFFFFu);
    }
    if (signed_of(word(rt, kBlock + 0x4F0u)) >= 0) {
        call(rt, ctx, 0x08C7A9E0u, {word(rt, kBlock + 0x4F0u)});
        put(rt, kBlock + 0x4F0u, 0xFFFFFFFFu);
    }
    if (word(rt, kBlock + 0x500u) != 0u) {
        call(rt, ctx, 0x08AD85C8u, {word(rt, kBlock + 0x500u)});
        put(rt, kBlock + 0x500u, 0u);
    }
    const u32 cleared = kBlock + 0x514u;
    put(rt, cleared, 0u);
    put(rt, cleared + 4u, 0u);
    put(rt, cleared + 8u, 0u);
    put(rt, cleared + 0xCu, 0u);
    put(rt, cleared + 0x10u, 0u);
    put(rt, cleared + 0x14u, 0u);
    put(rt, cleared + 0x18u, 0u);
    put(rt, cleared + 0x1Cu, 0u);
    give(ctx, cleared);
}

// Polls the word at a0 up to ten times, calling 0x08C7A988(100000) between polls; returns the word when it turns non-zero,
// else the last wait's answer.
void func_08AEE6E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 pointer = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (u32 tries = 0u;;) {
        const u32 value = word(rt, pointer);
        ++tries;
        if (value != 0u) {
            give(ctx, value);
            return;
        }
        call(rt, ctx, 0x08C7A988u, {100000u});
        if (tries >= 10u) return;
    }
}

} // namespace st_08AEC8C0
} // namespace gt::game

GT_DECOMP(0x08AED98Cu, gt::game::st_08AEC8C0::func_08AED98C, gt::ReturnKind::Word);
GT_DECOMP(0x08AEDA20u, gt::game::st_08AEC8C0::func_08AEDA20, gt::ReturnKind::Word);
GT_DECOMP(0x08AEE490u, gt::game::st_08AEC8C0::func_08AEE490, gt::ReturnKind::Word);
GT_DECOMP(0x08AEE6E0u, gt::game::st_08AEC8C0::func_08AEE6E0, gt::ReturnKind::Word);
