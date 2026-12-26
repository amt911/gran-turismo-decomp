// Structured rewrites of functions from 088D57A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (holder, first, second): 0x089312DC(bswap(word(*holder + 0x2C)), bswap(word(*holder + 0x28))) runs and its answer is the fourth
// argument of the tail call 0x08B3767C(first, second, 0x08CA0AAC, answer).
GT_FUNCTION(0x088D5FDCu, func_088D5FDC, Void, (Game &game, u32 a0, u32 first, u32 second)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        const u32 record = word(game, a0);
        const u32 high = __builtin_bswap32(word(game, record + 0x28u));
        const u32 low = __builtin_bswap32(word(game, record + 0x2Cu));
        result = func_089312DC(game, low, high);
    }
    gt_libc_snprintf(game, first, second, 0x08CA0AACu, result);
}

// (holder, first, second): like 0x088D5FDC, the fourth argument of the tail call 0x08B3767C is the answer of 0x089312DC and the
// format is 0x08CA0AB4.
GT_FUNCTION(0x088D6048u, func_088D6048, Void, (Game &game, u32 a0, u32 first, u32 second)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        const u32 record = word(game, a0);
        const u32 high = __builtin_bswap32(word(game, record + 0x28u));
        const u32 low = __builtin_bswap32(word(game, record + 0x2Cu));
        result = func_089312DC(game, low, high);
    }
    gt_libc_snprintf(game, first, second, 0x08CA0AB4u, result);
}

// (holder): 0x0892FFE0(bswap(word(*holder + 0x2C)), bswap(word(*holder + 0x28)), 0x08CE9BE8, 0x40) runs; v0 = 0x08CE9BE8 unless
// it answers 0, then 0.
GT_FUNCTION(0x088D60B4u, func_088D60B4, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 record = word(game, a0);
    const u32 high = __builtin_bswap32(word(game, record + 0x28u));
    const u32 low = __builtin_bswap32(word(game, record + 0x2Cu));
    const u32 answer = func_0892FFE0(game, low, high, 0x08CE9BE8u, 0x40u);
    return answer == 0u ? 0u : 0x08CE9BE8u;
}

// (object, key): 0x088D4D88(object) gives a table; with no table v0 = key. Otherwise the key is searched among the first four
// big-endian halfwords of the table: v0 = index of the first match, 0xFFFFFFFF if none, v1 = table + 2 * index (or table + 8).
GT_FUNCTION(0x088D6294u, func_088D6294, Word, (Game &game, u32 object, u32 key)) {
    Frame frame(game, 0x10u);
    const u32 table = func_088D4D88(game, object);
    if (table == 0u) {
        return key;
    }
    u32 cursor = table;
    u32 result = 0xFFFFFFFFu;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 raw = u16_at(game, cursor);
        const s32 sign_extended = signed_of(__builtin_bswap32(raw)) >> 16;
        cursor += 2u;
        if (key == static_cast<u32>(sign_extended)) {
            result = index;
            break;
        }
    }
    return result;
}

// (object, a1, a2, a3): when word(object + 0x640) is set, 0x088F8A14(word(object + 0x14C)) gives the fourth argument and the tail
// call is 0x088E4878(word(object + 0x640), a1, a2, result, a3); otherwise the tail call is 0x088DD714(object, a1, a2, a3).
GT_FUNCTION(0x088D69D0u, func_088D69D0, Void, (Game &game, u32 object, u32 first, u32 second, u32 third)) {
    bool active = false;
    u32 slot;
    u32 mapped;
    {
        Frame frame(game, 0x20u);
        slot = word(game, object + 0x640u);
        if (slot != 0u) {
            active = true;
            mapped = func_088F8A14(game, word(game, object + 0x14Cu), first);
        }
    }
    if (active) func_088E4878(game, slot, first, second, mapped, third);
    else func_088DD714(game, object, first, second);
}

// (object): word(object + 0x640) zero returns it as 0. Otherwise 0x088E5218(slot) runs; when it is non-zero the byte at
// word(object + 0x130) + 0x1B is incremented, and 0x088E51D0(slot, that byte) is tail-called.
GT_FUNCTION(0x088D6AD0u, func_088D6AD0, Void, (Game &game, u32 object)) {
    u32 slot;
    u32 counter;
    {
        Frame frame(game, 0x10u);
        slot = word(game, object + 0x640u);
        if (slot == 0u) {
            return;
        }
        if (func_088E5218(game, slot) != 0u) {
            const u32 record = word(game, object + 0x130u);
            put8(game, record + 0x1Bu, u8_at(game, record + 0x1Bu) + 1u);
        }
        counter = word(game, object + 0x130u);
        slot = word(game, object + 0x640u);
    }
    func_088E51D0(game, slot, u8_at(game, counter + 0x1Bu));
}

// (object, a1, a2, a3, t0): word(object + 0x640) zero returns 0. Otherwise 0x088D9B9C(object, a1) gives a record; if its +0x1C is
// 1 the tail call is 0x088E46DC(slot, word(record + 0x2E4), a2, a3, t0), else v0 = 1.
GT_FUNCTION(0x088D7658u, func_088D7658, Word, (Game &game, u32 object, u32 first, u32 second, u32 third, u32 fourth)) {
    u32 result = 0u;
    bool tail = false;
    u32 slot;
    u32 offset;
    {
        Frame frame(game, 0x20u);
        slot = word(game, object + 0x640u);
        if (slot == 0u) {
            return 0u;
        }
        const u32 record = func_088D9B9C(game, object, first); result = record;
        if (word(game, record + 0x1Cu) == 1u) {
            tail = true;
            slot = word(game, object + 0x640u);
            offset = word(game, record + 0x2E4u);
        } else {
            result = 1u;
        }
    }
    if (tail) return func_088E46DC(game, slot, offset, second, third, fourth);
    return result;
}

// (object, index): 0 when index is negative or not below 0x088D9F80(object, index). Otherwise looks at the record at
// word(object + 0xC0) + index * 760: when word(object + 0x640) is set and the record's +0x1C is 1, or byte +0x2B4 is zero and
// word +0x2C8 is not 1, answers 0. Else selector = word(record + 0x1FC): >= 0 calls 0x088DE8D4(object, selector) then
// 0x088DE8D4(object, index); -1 or -3 calls 0x088DE8D4(object, index); anything else answers 0. v0 = the last call's answer.
GT_FUNCTION(0x088D7D04u, func_088D7D04, Void, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(func_088D9F80(game, object))) {
        const u32 scaled = ((index << 7) - (index << 5) - index) << 3;
        const u32 record = word(game, object + 0xC0u) + scaled;
        bool blocked = false;
        if (word(game, object + 0x640u) != 0u && word(game, record + 0x1Cu) == 1u) blocked = true;
        if (!blocked && !(u8_at(game, record + 0x2B4u) == 0u && word(game, record + 0x2C8u) != 1u)) {
            const s32 selector = s32_at(game, record + 0x1FCu);
            if (selector >= 0) {
                func_088DE8D4(game, object, static_cast<u32>(selector));
                func_088DE8D4(game, object, index);
            } else if (selector == -1 || selector == -3) {
                func_088DE8D4(game, object, index);
            }
        }
    }
}

// (object, a1, t2, a3, t0): 0x088D876C(object, a1), 0x088D8074(object, t2, a2, a3), then tail call 0x088D80C0(object, t0).
GT_FUNCTION(0x088D88A8u, func_088D88A8, Void, (Game &game, u32 object, u32 first, u32 second, u32 third, u32 fourth, u32, u32 sixth)) {
    {
        Frame frame(game, 0x20u);
        func_088D876C(game, object, first);
        func_088D8074(game, object, sixth, second, third);
    }
    func_088D80C0(game, object);
}

// (object, clear, stop): byte(object + 0x5B4) = 0; when clear (low byte) is non-zero word(object + 0x640) = 0; 0x08B3457C runs on
// object + 0xC8 (v0 = its answer); when the old word +0x640 was non-zero and stop (low byte) is zero the tail call is
// 0x088E4160(object + 0xC8).
GT_FUNCTION(0x088D9BBCu, func_088D9BBC, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    const u32 clear = a1 & 0xFFu;
    const u32 stop = a2 & 0xFFu;
    bool tail = false;
    {
        Frame frame(game, 0x10u);
        const u32 old = word(game, object + 0x640u);
        put8(game, object + 0x5B4u, 0u);
        if (clear != 0u) put(game, object + 0x640u, 0u);
        gt_libc_page_heap_heap_unlock(game, object + 0xC8u);
        tail = old != 0u && stop == 0u;
    }
    if (tail) func_088E4160(game);
}

} // namespace gt::game
