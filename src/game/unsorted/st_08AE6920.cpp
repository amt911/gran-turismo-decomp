// Structured rewrites of functions from 08AE6920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE6920 {

using namespace gt::game::structured;

// Walks the list at word(self + 0x18) + 4: an entry whose word +8 is negative becomes null and stops it, otherwise
// 0x08AE740C(entry) runs and the next head is reloaded; v0 = 1 when the walk stopped on that negative word.
void func_08AE74F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 list = argument(ctx, 0) + 0x18u;
    u32 result = 0u;
    for (;;) {
        u32 entry = word(rt, list + 4u);
        const bool negative = s32_at(rt, entry + 8u) < 0;
        if (negative) entry = 0u;
        result = negative ? 1u : 0u;
        if (entry == 0u) break;
        call(rt, ctx, 0x08AE740Cu, {entry});
    }
    give(ctx, result);
}

// a0 = object, a1 = key, a2 = shift: walks the chain from object+0x1C; every node whose (s32)word(+8) >> shift equals
// the key goes to 0x08AE740C(node, next, a2) and the walk goes on. v0/v1 are what the last step left.
void func_08AE753C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 key = argument(ctx, 1);
    const u32 shift = argument(ctx, 2);
    u32 call_arg = shift;
    const u32 link = word(rt, argument(ctx, 0) + 0x1Cu);
    u32 flag = s32_at(rt, link + 8u) < 0 ? 1u : 0u;
    u32 value = link;
    u32 node = flag == 0u ? link : 0u;
    while (node != 0u) {
        const u32 next = word(rt, node + 4u);
        value = static_cast<u32>(s32_at(rt, node + 8u) >> (shift & 31u));
        flag = s32_at(rt, next + 8u) < 0 ? 1u : 0u;
        const u32 following = flag == 0u ? next : 0u;
        if (value == key) {
            const gt::GuestResult result = call_full(rt, ctx, 0x08AE740Cu, {node, next, call_arg});
            flag = result.v0;
            value = result.v1;
            call_arg = 0x08D409A4u;  // 0x08AE740C always leaves its list head's address in a2
        }
        node = following;
    }
    give_pair(ctx, flag, value);
}

// a0 = record of 12-byte entries from +0x1A, a1 = float array, f12 = scale: for the four entries whose halfword +6 is
// set, adds scale * (s16)+8 * 0x08CB6140 * 0x08CB6144 / (s16)+0xA to the float at a1 and stores its fractional part.
void func_08AE87F8(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_argument(ctx, 0);
    const float k1 = float_at(rt, 0x08CB6140u);
    const float k2 = float_at(rt, 0x08CB6144u);
    u32 record = argument(ctx, 0) + 0x1Au;
    u32 slot = argument(ctx, 1);
    for (s32 i = 3; i >= 0; --i) {
        give(ctx, 0u);
        if (s16_at(rt, record + 6u) != 0) {
            const float numerator = static_cast<float>(s16_at(rt, record + 8u));
            const u32 divisor = static_cast<u32>(s16_at(rt, record + 0xAu));
            const float scaled = psp_mul(psp_mul(psp_mul(scale, numerator), k1), k2);
            const float term = scaled / static_cast<float>(s16_at(rt, record + 0xAu));
            const float total = float_at(rt, slot) + term;
            const float whole = static_cast<float>(static_cast<s32>(total));  // trunc.w.s then cvt.s.w
            put_float(rt, slot, total - whole);
            give(ctx, divisor);
        }
        record += 0xCu;
        slot += 4u;
    }
}

// a0 = object: walks the chain from object+0x1C while the link's word +8 is not negative; each node is ORed with the
// object's flags (+0xC, mask 0x160) and its halfword +0x5C takes the object's +0x10 halfword +0x70.
void func_08AE91CC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = argument(ctx, 0);
    const u32 link = word(rt, object + 0x1Cu);
    u32 flag = s32_at(rt, link + 8u) < 0 ? 1u : 0u;
    u32 node = flag == 0u ? link : 0u;
    u32 cursor = node;
    while (node != 0u) {
        const u32 bits = call(rt, ctx, 0x08AE8EACu, {node});
        put(rt, object + 0xCu, word(rt, object + 0xCu) | (bits & 0x160u));
        const u32 source = word(rt, object + 0x10u);
        const s32 merged = s16_at(rt, source + 0x70u) | s16_at(rt, node + 0x5Cu);
        cursor = word(rt, node + 4u);
        put16(rt, node + 0x5Cu, static_cast<u32>(merged));
        flag = s32_at(rt, cursor + 8u) < 0 ? 1u : 0u;
        if (flag != 0u) cursor = 0u;
        node = cursor;
    }
    give(ctx, flag);
}

// a0 = record index: returns the signed byte at record+4 (record = table[index], 56 bytes each).
void func_08AE9EB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, 0x08D40A3Cu) + argument(ctx, 0) * 56u;
    give(ctx, static_cast<u32>(s8_at(rt, record + 4u)));
}

// a0 = record index: returns the 64-bit field at record+0x28 (record = table[index], 56 bytes each).
void func_08AE9ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, 0x08D40A3Cu) + argument(ctx, 0) * 56u;
    give_pair(ctx, word(rt, record + 0x28u), word(rt, record + 0x2Cu));
}

// When the global at 0x08D41AC4 is set: 0x08AD85C8 on the word at its +4, then clear the global and its +4 and +8 words.
void func_08AEA0A4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = 0x08D41AC4u;
    const u32 value = word(rt, slot);
    give(ctx, value);
    if (value != 0u) {
        call(rt, ctx, 0x08AD85C8u, {word(rt, slot + 4u)});
        put(rt, slot, 0u);
        put(rt, slot + 8u, 0u);
        put(rt, slot + 4u, 0u);
    }
}

// Calls 0x08C7AA08(word at 0x08D41ADC, 1).
void func_08AEB798(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7AA08u, {word(rt, 0x08D41ADCu), 1u});
}

// Calls 0x08C7A898(0x08D41AE0, 1).
void func_08AEB7E4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7A898u, {0x08D41AE0u, 1u});
}

// For a non-null self whose first word is non-negative, 0x08C7A9E0 runs on that word; then 0x08AD85C8 runs on self.
void func_08AEB8C8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    if (self != 0u) {
        const u32 value = word(rt, self);
        give(ctx, value);
        if (s32_at(rt, self) >= 0) call(rt, ctx, 0x08C7A9E0u, {value});
        call(rt, ctx, 0x08AD85C8u, {self});
    }
}

} // namespace st_08AE6920
} // namespace gt::game

GT_DECOMP(0x08AE74F4u, gt::game::st_08AE6920::func_08AE74F4, gt::ReturnKind::Word);
GT_DECOMP(0x08AE753Cu, gt::game::st_08AE6920::func_08AE753C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE87F8u, gt::game::st_08AE6920::func_08AE87F8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE91CCu, gt::game::st_08AE6920::func_08AE91CC, gt::ReturnKind::Word);
GT_DECOMP(0x08AE9EB8u, gt::game::st_08AE6920::func_08AE9EB8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE9ED8u, gt::game::st_08AE6920::func_08AE9ED8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08AEA0A4u, gt::game::st_08AE6920::func_08AEA0A4, gt::ReturnKind::Word);
GT_DECOMP(0x08AEB798u, gt::game::st_08AE6920::func_08AEB798, gt::ReturnKind::Word);
GT_DECOMP(0x08AEB7E4u, gt::game::st_08AE6920::func_08AEB7E4, gt::ReturnKind::Word);
GT_DECOMP(0x08AEB8C8u, gt::game::st_08AE6920::func_08AEB8C8, gt::ReturnKind::Word);
