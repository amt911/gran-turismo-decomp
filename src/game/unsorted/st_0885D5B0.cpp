// Structured rewrites of functions from 0885D5B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885D5B0 {

using namespace gt::game::structured;

// Counts how many of the two flag bytes at object+0x40 are exactly 1.
void func_0885D5B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 set = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        if (u8_at(rt, object + 0x40u + i) == 1u) ++set;
    }
    give(ctx, set);
}

// For both entries of the object: a flagged entry (byte at +0x40+i) whose word at +0x44+4i is not -1 gets -1 and loses the flag.
// Then the two words at +0x118 become -1.
void func_0885DA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 flag = object + 0x40u + i;
        const u32 slot = object + 0x44u + 4u * i;
        if (u8_at(rt, flag) != 0u && word(rt, slot) != 0xFFFFFFFFu) {
            put(rt, slot, 0xFFFFFFFFu);
            put8(rt, flag, 0u);
        }
    }
    for (u32 i = 0u; i < 2u; ++i) put(rt, object + 0x118u + 4u * i, 0xFFFFFFFFu);
    give(ctx, 2u);
}

// Gets the entry for the key pair (a2, a3) among eight 0x18-byte entries at a0+0x3E90: the one holding it, else the one with
// the largest positive s16 at +0xA, else the last one not below the running minimum. Keys it, clears its fields, returns it.
void func_0885DDD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0) + 0x3E90u;
    const u32 key_low = argument(ctx, 2);
    const u32 key_high = argument(ctx, 3);
    u32 target = 0u;
    u32 fallback = 0u;
    s32 highest = 0;
    s32 lowest = 0;
    bool reused = false;
    for (u32 offset = 0u; offset != 0xC0u; offset += 0x18u) {
        const u32 entry = table + offset;
        if (word(rt, entry) == key_low && word(rt, entry + 4u) == key_high) {
            target = entry;
            reused = false;
            break;
        }
        const s32 age = s16_at(rt, entry + 0xAu);
        if (highest < age) {
            target = entry;
            highest = age;
            reused = true;
        } else if (age >= lowest) {
            fallback = entry;
            lowest = age;
        }
    }
    if (target == 0u) {
        target = fallback;
        reused = true;
    }
    put(rt, target, key_low);
    put(rt, target + 4u, key_high);
    put16(rt, target + 0xAu, 0u);
    if (reused) {
        put16(rt, target + 0x10u, 0u);
        put16(rt, target + 0x12u, 0u);
        put(rt, target + 0xCu, 0u);
    }
    give(ctx, target);
}

// Sets the byte at a0+0x3E8C+a1 to 1.
void func_0885DFE4(Runtime &rt, AllegrexContext &ctx) {
    put8(rt, argument(ctx, 0) + argument(ctx, 1) + 0x3E8Cu, 1u);
    give(ctx, 1u);
}

// Forwards its second and third arguments to 0x08891124.
void func_0885E144(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08891124u, {argument(ctx, 1), argument(ctx, 2)});
}

// Tail call of 0x088912CC with the second and third arguments.
void func_0885E164(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088912CCu, {argument(ctx, 1), argument(ctx, 2)});
}

// Tail call of 0x0885E360 with (1, 0xFFFF).
void func_0885E3E4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0885E360u, {1u, 0xFFFFu});
}

// Tail call of 0x0885E360 with (0, 0xFFFF).
void func_0885E3F0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0885E360u, {0u, 0xFFFFu});
}

// Address of byte 6 of record a1 (0x50 bytes each, from +0x4120 of the block a0 points to), or 0 when its byte +0x17 is 0.
void func_0885E524(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, argument(ctx, 0)) + argument(ctx, 1) * 0x50u + 0x4120u;
    give(ctx, u8_at(rt, record + 0x17u) != 0u ? record + 6u : 0u);
}

// Address of record a1 (0x50 bytes each, from +0x4120 of the block a0 points to), or 0 when its byte +0x17 is 0.
void func_0885E54C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, argument(ctx, 0)) + argument(ctx, 1) * 0x50u + 0x4120u;
    give(ctx, u8_at(rt, record + 0x17u) != 0u ? record : 0u);
}

// The word at +0x24 of record a1 (0x50 bytes each, from +0x4120 of the block a0 points to).
void func_0885E5A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, argument(ctx, 0)) + argument(ctx, 1) * 0x50u + 0x4120u;
    give(ctx, word(rt, record + 0x24u));
}

// Tail call of 0x08917848 on the member at +0x5CC of the block a0 points to, with 0.
void func_0885E6D0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08917848u, {word(rt, argument(ctx, 0)) + 0x5CCu, 0u});
}

} // namespace st_0885D5B0
} // namespace gt::game

GT_DECOMP(0x0885D5B0u, gt::game::st_0885D5B0::func_0885D5B0, gt::ReturnKind::Word);
GT_DECOMP(0x0885DA18u, gt::game::st_0885D5B0::func_0885DA18, gt::ReturnKind::Word);
GT_DECOMP(0x0885DDD8u, gt::game::st_0885D5B0::func_0885DDD8, gt::ReturnKind::Word);
GT_DECOMP(0x0885DFE4u, gt::game::st_0885D5B0::func_0885DFE4, gt::ReturnKind::Word);
GT_DECOMP(0x0885E144u, gt::game::st_0885D5B0::func_0885E144, gt::ReturnKind::Word);
GT_DECOMP(0x0885E164u, gt::game::st_0885D5B0::func_0885E164, gt::ReturnKind::Word);
GT_DECOMP(0x0885E3E4u, gt::game::st_0885D5B0::func_0885E3E4, gt::ReturnKind::Word);
GT_DECOMP(0x0885E3F0u, gt::game::st_0885D5B0::func_0885E3F0, gt::ReturnKind::Word);
GT_DECOMP(0x0885E524u, gt::game::st_0885D5B0::func_0885E524, gt::ReturnKind::Word);
GT_DECOMP(0x0885E54Cu, gt::game::st_0885D5B0::func_0885E54C, gt::ReturnKind::Word);
GT_DECOMP(0x0885E5A0u, gt::game::st_0885D5B0::func_0885E5A0, gt::ReturnKind::Word);
GT_DECOMP(0x0885E6D0u, gt::game::st_0885D5B0::func_0885E6D0, gt::ReturnKind::Word);
