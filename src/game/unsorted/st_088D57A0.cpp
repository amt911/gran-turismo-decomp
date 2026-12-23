// Structured rewrites of functions from 088D57A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D57A0 {

using namespace gt::game::structured;

// (holder, source): copies 0x60 bytes from source to *holder, re-reads *holder and copies 0x20 bytes from source + 0x60 and the
// two bytes at source + 0x80; 0x088EF51C(*holder + 0x82) runs and 0x088D4800() answers the length; v0 = source + length.
void func_088D57A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 destination = word(rt, holder);
    for (u32 offset = 0u; offset < 0x60u; offset += 4u) {
        put(rt, destination + offset, word(rt, source + offset));
    }
    destination = word(rt, holder);
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) {
        put(rt, destination + 0x60u + offset, word(rt, source + 0x60u + offset));
    }
    put8(rt, destination + 0x80u, u8_at(rt, source + 0x80u));
    put8(rt, destination + 0x81u, u8_at(rt, source + 0x81u));
    call(rt, ctx, 0x088EF51Cu, {word(rt, holder) + 0x82u});
    const u32 length = call(rt, ctx, 0x088D4800u);
    give(ctx, source + length);
}

// (holder, first, second): 0x089312DC(bswap(word(*holder + 0x2C)), bswap(word(*holder + 0x28))) runs and its answer is the fourth
// argument of the tail call 0x08B3767C(first, second, 0x08CA0AAC, answer).
void func_088D5FDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 record = word(rt, argument(ctx, 0));
        const u32 high = __builtin_bswap32(word(rt, record + 0x28u));
        const u32 low = __builtin_bswap32(word(rt, record + 0x2Cu));
        result = call(rt, ctx, 0x089312DCu, {low, high});
    }
    tail_call(ctx, 0x08B3767Cu, {first, second, 0x08CA0AACu, result});
}

// (holder, first, second): like 0x088D5FDC, the fourth argument of the tail call 0x08B3767C is the answer of 0x089312DC and the
// format is 0x08CA0AB4.
void func_088D6048(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 record = word(rt, argument(ctx, 0));
        const u32 high = __builtin_bswap32(word(rt, record + 0x28u));
        const u32 low = __builtin_bswap32(word(rt, record + 0x2Cu));
        result = call(rt, ctx, 0x089312DCu, {low, high});
    }
    tail_call(ctx, 0x08B3767Cu, {first, second, 0x08CA0AB4u, result});
}

// (holder): 0x0892FFE0(bswap(word(*holder + 0x2C)), bswap(word(*holder + 0x28)), 0x08CE9BE8, 0x40) runs; v0 = 0x08CE9BE8 unless
// it answers 0, then 0.
void func_088D60B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 record = word(rt, argument(ctx, 0));
    const u32 high = __builtin_bswap32(word(rt, record + 0x28u));
    const u32 low = __builtin_bswap32(word(rt, record + 0x2Cu));
    const u32 answer = call(rt, ctx, 0x0892FFE0u, {low, high, 0x08CE9BE8u, 0x40u});
    give(ctx, answer == 0u ? 0u : 0x08CE9BE8u);
}

// (object, key): 0x088D4D88(object) gives a table; with no table v0 = key. Otherwise the key is searched among the first four
// big-endian halfwords of the table: v0 = index of the first match, 0xFFFFFFFF if none, v1 = table + 2 * index (or table + 8).
void func_088D6294(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = call(rt, ctx, 0x088D4D88u, {object});
    if (table == 0u) {
        give(ctx, key);
        return;
    }
    u32 cursor = table;
    u32 result = 0xFFFFFFFFu;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 raw = u16_at(rt, cursor);
        const s32 sign_extended = signed_of(__builtin_bswap32(raw)) >> 16;
        cursor += 2u;
        if (key == static_cast<u32>(sign_extended)) {
            result = index;
            break;
        }
    }
    give_pair(ctx, result, cursor);
}

// (object, a1, a2, a3): when word(object + 0x640) is set, 0x088F8A14(word(object + 0x14C)) gives the fourth argument and the tail
// call is 0x088E4878(word(object + 0x640), a1, a2, result, a3); otherwise the tail call is 0x088DD714(object, a1, a2, a3).
void func_088D69D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    bool active = false;
    u32 slot;
    u32 mapped;
    {
        GuestFrame frame(ctx, 0x20u);
        slot = word(rt, object + 0x640u);
        if (slot != 0u) {
            active = true;
            mapped = call(rt, ctx, 0x088F8A14u, {word(rt, object + 0x14Cu)});
        }
    }
    if (active) tail_call(ctx, 0x088E4878u, {slot, first, second, mapped, third});
    else tail_call(ctx, 0x088DD714u, {object, first, second, third});
}

// (object): word(object + 0x640) zero returns it as 0. Otherwise 0x088E5218(slot) runs; when it is non-zero the byte at
// word(object + 0x130) + 0x1B is incremented, and 0x088E51D0(slot, that byte) is tail-called.
void func_088D6AD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 slot;
    u32 counter;
    {
        GuestFrame frame(ctx, 0x10u);
        slot = word(rt, object + 0x640u);
        if (slot == 0u) {
            give(ctx, 0u);
            return;
        }
        if (call(rt, ctx, 0x088E5218u, {slot}) != 0u) {
            const u32 record = word(rt, object + 0x130u);
            put8(rt, record + 0x1Bu, u8_at(rt, record + 0x1Bu) + 1u);
        }
        counter = word(rt, object + 0x130u);
        slot = word(rt, object + 0x640u);
        give(ctx, counter);
    }
    tail_call(ctx, 0x088E51D0u, {slot, u8_at(rt, counter + 0x1Bu)});
}

// (object, a1, a2, a3, t0): word(object + 0x640) zero returns 0. Otherwise 0x088D9B9C(object, a1) gives a record; if its +0x1C is
// 1 the tail call is 0x088E46DC(slot, word(record + 0x2E4), a2, a3, t0), else v0 = 1.
void func_088D7658(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    bool tail = false;
    u32 slot;
    u32 offset;
    {
        GuestFrame frame(ctx, 0x20u);
        slot = word(rt, object + 0x640u);
        if (slot == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 record = call(rt, ctx, 0x088D9B9Cu, {object, first});
        if (word(rt, record + 0x1Cu) == 1u) {
            tail = true;
            slot = word(rt, object + 0x640u);
            offset = word(rt, record + 0x2E4u);
        } else {
            give(ctx, 1u);
        }
    }
    if (tail) tail_call(ctx, 0x088E46DCu, {slot, offset, second, third, fourth});
}

// (object, index): 0 when index is negative or not below 0x088D9F80(object, index). Otherwise looks at the record at
// word(object + 0xC0) + index * 760: when word(object + 0x640) is set and the record's +0x1C is 1, or byte +0x2B4 is zero and
// word +0x2C8 is not 1, answers 0. Else selector = word(record + 0x1FC): >= 0 calls 0x088DE8D4(object, selector) then
// 0x088DE8D4(object, index); -1 or -3 calls 0x088DE8D4(object, index); anything else answers 0. v0 = the last call's answer.
void func_088D7D04(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(call(rt, ctx, 0x088D9F80u, {object, index}))) {
        const u32 scaled = ((index << 7) - (index << 5) - index) << 3;
        const u32 record = word(rt, object + 0xC0u) + scaled;
        bool blocked = false;
        if (word(rt, object + 0x640u) != 0u && word(rt, record + 0x1Cu) == 1u) blocked = true;
        if (!blocked && !(u8_at(rt, record + 0x2B4u) == 0u && word(rt, record + 0x2C8u) != 1u)) {
            const s32 selector = s32_at(rt, record + 0x1FCu);
            if (selector >= 0) {
                call(rt, ctx, 0x088DE8D4u, {object, static_cast<u32>(selector)});
                result = call(rt, ctx, 0x088DE8D4u, {object, index});
            } else if (selector == -1 || selector == -3) {
                result = call(rt, ctx, 0x088DE8D4u, {object, index});
            }
        }
    }
    give(ctx, result);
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
        put(rt, object + 0x6C4u, third);
        call(rt, ctx, 0x088FE2B4u, {word(rt, object + 0x14u)});
        call(rt, ctx, 0x08B28C74u, {object + 0x6CCu});
        result = 1u;
    }
    give(ctx, result);
}

// (object, a1, t2, a3, t0): 0x088D876C(object, a1), 0x088D8074(object, t2, a2, a3), then tail call 0x088D80C0(object, t0).
void func_088D88A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 sixth = argument(ctx, 6);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x088D876Cu, {object, first});
        call(rt, ctx, 0x088D8074u, {object, sixth, second, third});
    }
    tail_call(ctx, 0x088D80C0u, {object, fourth});
}

// (object, clear, stop): byte(object + 0x5B4) = 0; when clear (low byte) is non-zero word(object + 0x640) = 0; 0x08B3457C runs on
// object + 0xC8 (v0 = its answer); when the old word +0x640 was non-zero and stop (low byte) is zero the tail call is
// 0x088E4160(object + 0xC8).
void func_088D9BBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 clear = argument(ctx, 1) & 0xFFu;
    const u32 stop = argument(ctx, 2) & 0xFFu;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 old = word(rt, object + 0x640u);
        give(ctx, object);
        put8(rt, object + 0x5B4u, 0u);
        if (clear != 0u) put(rt, object + 0x640u, 0u);
        call(rt, ctx, 0x08B3457Cu, {object + 0xC8u});
        tail = old != 0u && stop == 0u;
    }
    if (tail) tail_call(ctx, 0x088E4160u, {object + 0xC8u});
}

} // namespace st_088D57A0
} // namespace gt::game

GT_DECOMP(0x088D57A0u, gt::game::st_088D57A0::func_088D57A0, gt::ReturnKind::Word);
GT_DECOMP(0x088D5FDCu, gt::game::st_088D57A0::func_088D5FDC, gt::ReturnKind::Word);
GT_DECOMP(0x088D6048u, gt::game::st_088D57A0::func_088D6048, gt::ReturnKind::Word);
GT_DECOMP(0x088D60B4u, gt::game::st_088D57A0::func_088D60B4, gt::ReturnKind::Word);
GT_DECOMP(0x088D6294u, gt::game::st_088D57A0::func_088D6294, gt::ReturnKind::Word);
GT_DECOMP(0x088D69D0u, gt::game::st_088D57A0::func_088D69D0, gt::ReturnKind::Word);
GT_DECOMP(0x088D6AD0u, gt::game::st_088D57A0::func_088D6AD0, gt::ReturnKind::Word);
GT_DECOMP(0x088D7658u, gt::game::st_088D57A0::func_088D7658, gt::ReturnKind::Word);
GT_DECOMP(0x088D7D04u, gt::game::st_088D57A0::func_088D7D04, gt::ReturnKind::Word);
GT_DECOMP(0x088D80D4u, gt::game::st_088D57A0::func_088D80D4, gt::ReturnKind::Word);
GT_DECOMP(0x088D88A8u, gt::game::st_088D57A0::func_088D88A8, gt::ReturnKind::Word);
GT_DECOMP(0x088D9BBCu, gt::game::st_088D57A0::func_088D9BBC, gt::ReturnKind::Word);
