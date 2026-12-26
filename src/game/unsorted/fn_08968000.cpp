// Functions from 08968000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_08967510 with other constants:
GT_FUNCTION(0x08968544u, func_08968544, Word, (Game &game, u32 self, float f0)) {
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xA4u, std::bit_cast<u32>(f0));
    put(game, self + 0xE0u, flags);
    return flags;
}

// func_0896855C / func_08967510(this, x): stores x at +0xA8 / +0xC4 and sets bit 20 of +0xE0.
GT_FUNCTION(0x0896855Cu, func_0896855C, Word, (Game &game, u32 self, float f0)) {
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xA8u, std::bit_cast<u32>(f0));
    put(game, self + 0xE0u, flags);
    return flags;
}

GT_FUNCTION(0x08968574u, func_08968574, Word, (Game &game, u32 self, float f0)) {
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xACu, std::bit_cast<u32>(f0));
    put(game, self + 0xE0u, flags);
    return flags;
}

GT_FUNCTION(0x0896858Cu, func_0896858C, Word, (Game &game, u32 self, float f0)) {
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xB0u, std::bit_cast<u32>(f0));
    put(game, self + 0xE0u, flags);
    return flags;
}

GT_FUNCTION(0x089685A4u, func_089685A4, Word, (Game &game, u32 self, float f0)) {
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xB4u, std::bit_cast<u32>(f0));
    put(game, self + 0xE0u, flags);
    return flags;
}

// func_089685BC(this, x): stores x at +0xB8 and sets bit 20 of +0xE0.
GT_FUNCTION(0x089685BCu, func_089685BC, Word, (Game &game, u32 self, float f0)) {
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xB8u, std::bit_cast<u32>(f0));
    put(game, self + 0xE0u, flags);
    return flags;
}

GT_FUNCTION(0x089685D4u, func_089685D4, Word, (Game &game, u32 self, float f0)) {
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xBCu, std::bit_cast<u32>(f0));
    put(game, self + 0xE0u, flags);
    return flags;
}

GT_FUNCTION(0x089685ECu, func_089685EC, Word, (Game &game, u32 self, float f0)) {
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xC0u, std::bit_cast<u32>(f0));
    put(game, self + 0xE0u, flags);
    return flags;
}

GT_FUNCTION(0x08968604u, func_08968604, Float, (Game &game, u32 self)) {
    return float_at(game, self + 164u);
}

GT_FUNCTION(0x0896860Cu, func_0896860C, Float, (Game &game, u32 self)) {
    return float_at(game, self + 168u);
}

GT_FUNCTION(0x08968614u, func_08968614, Float, (Game &game, u32 self)) {
    return float_at(game, self + 172u);
}

GT_FUNCTION(0x0896861Cu, func_0896861C, Float, (Game &game, u32 self)) {
    return float_at(game, self + 176u);
}

GT_FUNCTION(0x08968624u, func_08968624, Float, (Game &game, u32 self)) {
    return float_at(game, self + 180u);
}

GT_FUNCTION(0x0896862Cu, func_0896862C, Float, (Game &game, u32 self)) {
    return float_at(game, self + 184u);
}

// func_08968F20 with other constants:
GT_FUNCTION(0x08968634u, func_08968634, Void, (Game &game, u32 self, u32 v)) {
    put(game, self + 0xBCu, word(game, v));
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xE0u, flags);
    put(game, self + 0xC0u, word(game, v + 0x4u));
}

GT_FUNCTION(0x08968658u, func_08968658, Float, (Game &game, u32 self)) {
    return float_at(game, self + 188u);
}

GT_FUNCTION(0x08968660u, func_08968660, Float, (Game &game, u32 self)) {
    return float_at(game, self + 192u);
}

// func_08968668(a, b, c) -> func_089B4754(r, a, c) when b's string is empty, else func_089B3688(r, b, c), for
// r = func_089BD608(a, b, c); 0 without a or r.
GT_FUNCTION(0x08968668u, func_08968668, Word, (Game &game, u32 a, u32 b, u32 c)) {
    if (a == 0u) return 0u;
    u32 r;
    {
        Frame frame(game, 0x10u);
        r = func_089BD608(game, a);
    }
    if (r == 0u) return 0u;
    if (word(game, word(game, b) - 12u) == 0u) return func_089B4754(game, r, a, c);
    else return func_089B3688(game, r, b, c);
}

// 0x08968708 (a0): r = 0x08965D98(a0); when r is zero the answer is 0. Otherwise, while the word at +0xE0 of the current object has
// bit 0x1000, the current object becomes 0x08965D98(current) (0 ends the walk with 0). The answer is the object where it stops.
GT_FUNCTION(0x08968708u, func_08968708, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 current = func_08965D98(game, a0);
    if (current != 0u && (word(game, current + 0xE0u) & 0x1000u) != 0u) {
        for (;;) {
            current = func_08965D98(game, current);
            if (current == 0u || (word(game, current + 0xE0u) & 0x1000u) == 0u) break;
        }
    }
    return current;
}

// 0x08968770: walks the chain 0x08965BCC() returns while the word at +0xE0 of a node has bit 0x1000 set, and returns
// the first node without it (0 when the chain ends).
GT_FUNCTION(0x08968770u, func_08968770, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 node = func_08965BCC(game, a0);
    // every later call takes the previous answer as its argument (`addu $a0, $v0, $zero` before the loop), so the list is walked
    while (node != 0u && (word(game, node + 0xE0u) & 0x1000u) != 0u) node = func_08965BCC(game, node);
    return node;
}

// Copies the second vector of a1's +0xD0 record, or writes (0, 0, 0, 1).
GT_FUNCTION(0x089688BCu, func_089688BC, Word, (Game &game, u32 out, u32 a1)) {
    const u32 source = word(game, a1 + 0xD0u);
    if (source != 0u) {
        const u32 x = word(game, source + 0x10u);
        const u32 w = word(game, source + 0x1Cu);
        const u32 y = word(game, source + 0x14u);
        const u32 z = word(game, source + 0x18u);
        put(game, out, x);
        put(game, out + 4u, y);
        put(game, out + 8u, z);
        put(game, out + 0xCu, w);
    } else {
        put_float(game, out + 0xCu, 1.0f);
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        put_float(game, out + 8u, 1.0f);
    }
    return out;
}

// func_0896890C(this): the 52-byte transform block +0x80 follows func_08966174 — created (scales 0.5,
// the low flag bits set) when it is wanted and missing, released (func_08965B78) when it is not.
GT_FUNCTION(0x0896890Cu, func_0896890C, Void, (Game &game, u32 self)) {
    bool wanted;
    u32 current;
    {
        Frame frame(game, 0x10u);
        wanted = func_08966174(game, self) != 0u;
        current = word(game, self + 0x80u);
        if (wanted && current == 0u) {
            const u32 block = func_08A5BC20(game, 52u, 4u);
            if (block != 0u) {
                const u32 half = std::bit_cast<u32>(0.5f);
                const u32 flags = (word(game, block + 48u) | 15u) & ~0x1FF0u;
                put(game, block + 36u, half);
                put(game, block + 48u, flags);
                for (u32 at = 0; at < 32u; at += 4u) put(game, block + at, 0u);
                put(game, block + 32u, half);
                for (u32 at = 40u; at < 48u; at += 2u) put16(game, block + at, 0u);
            }
            put(game, self + 0x80u, block);
        }
    }
    if (!wanted && current != 0u) {
        put(game, self + 0x80u, 0u);
        func_08965B78(game, current);
    }
}

// func_089689C8(this, on): when virtual +0x194 holds and bit 1 of +0xE4 changes to `on`, it is stored with the
// dirty bit 3, then func_0896890C(this).
GT_FUNCTION(0x089689C8u, func_089689C8, Void, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    const u32 on = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        answer = call_pointer(game, word(game, word(game, self) + 0x194u), {self}).v0;
        if (answer == 0u) return;
    }
    const u32 flags = word(game, self + 0xE4u);
    if (on == ((flags >> 1) & 1u)) return;
    put(game, self + 0xE4u, (flags & ~2u) | ((on & 1u) << 1) | 8u);
    func_0896890C(game, self);
}

GT_FUNCTION(0x08968A38u, func_08968A38, Word, (Game &game, u32 self)) {
    return word(game, self + 84u);
}

// func_08968A40(this): when the virtual +0x19C(this) is non-zero: func_08968A40(child) and child = func_08968A38(child) down the chain from +0xF4.
GT_FUNCTION(0x08968A40u, func_08968A40, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    if (call_pointer(game, word(game, word(game, self) + 412u), {self}).v0 == 0u) return;
    u32 child = word(game, self + 244u);
    while (child != 0u) {
        (void)func_08968A40(game, child);
        child = func_08968A38(game, child);
    }
}

GT_FUNCTION(0x08968A98u, func_08968A98, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 object = func_08968A38(game, a0);
    while (object != 0u && (word(game, object + 0xE0u) & 0x1000u) != 0u) object = func_08968A38(game, object);
    return object;
}

// func_08968B00(x, node): every attachment of node (+0x90 chain by +0x54) gets its virtual +0x1C0(x); when
// node's virtual +0x19C allows, the same for each child (+0xF4, next func_08968A38), recursively.
GT_FUNCTION(0x08968B00u, func_08968B00, Void, (Game &game, u32 x, u32 node)) {
    Frame frame(game, 0x10u);
    for (u32 item = word(game, node + 144u); item != 0u; item = word(game, item + 84u))
        (void)call_address(game, word(game, word(game, item) + 448u), {item, x});
    if (call_pointer(game, word(game, word(game, node) + 412u), {node}).v0 == 0u) return;
    for (u32 child = word(game, node + 244u); child != 0u; child = func_08968A38(game, child))
        (void)func_08968B00(game, x, child);
}

// func_08968B9C(x, node): virtual +0x1BC(x) of each of node's attachments (+0x90, next +0x54); when node's
// virtual +0x19C holds, the same for each child (+0xF4, next func_08968A38), recursively.
GT_FUNCTION(0x08968B9Cu, func_08968B9C, Void, (Game &game, u32 x, u32 node)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    for (u32 item = word(game, node + 144u); item != 0u; item = word(game, item + 84u))
        (void)call_address(game, word(game, word(game, item) + 0x1BCu), {item, x});
    answer = call_pointer(game, word(game, word(game, node) + 0x19Cu), {node}).v0;
    if (answer == 0u) return;
    for (u32 child = word(game, node + 244u); child != 0u; child = func_08968A38(game, child))
        (void)func_08968B9C(game, x, child);
}

// func_08968C38(this) -> a test of the nibbles of the flags at +0xE0: 0 unless bit 14 is set; then,
// with the 0xF00 nibble clear, 1 unless the 0xF0 nibble shares no bit with the low one; otherwise
// whether the 0xF00 nibble shares no bit with (the 0xF0 nibble ^ the low byte).
GT_FUNCTION(0x08968C38u, func_08968C38, Word, (Game &game, u32 a0)) {
    const u32 x = word(game, a0 + 0xE0u);
    u32 result = 0u;
    if ((x & 0x4000u) != 0u) {
        const u32 mid = (x >> 4) & 0xFu;
        const u32 high = (x >> 8) & 0xFu;
        result = (((mid ^ x) & high) == 0u) ? 1u : 0u;
        if ((x & 0xF00u) == 0u) {
            result = 1u;
            if ((x & 0xF0u) != 0u) result = ((x & mid) != 0u) ? 1u : 0u;
        }
    }
    return result;
}

// func_08968C84(this) -> func_08968C38(this) and bit 17 of the flags at +0xE0.
GT_FUNCTION(0x08968C84u, func_08968C84, Word, (Game &game, u32 self)) {
    u32 ok;
    {
        Frame frame(game, 0x10u);
        ok = func_08968C38(game, self);
    }
    return ok != 0u && (word(game, self + 0xE0u) & 0x20000u) != 0u ? 1u : 0u;
}

// func_08968CCC(this, x): when func_08968C38 allows, for x in mode 2 (func_089A91CC) — or mode 1 with bit 15
// of +0xE0 or bit 6 of +0xE4 set — func_089AD0E0(x, this), virtual +0x228(x), then func_089A8D6C(x, this).
GT_FUNCTION(0x08968CCCu, func_08968CCC, Void, (Game &game, u32 self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        if (func_08968C38(game, self) == 0u) {
            return;
        }
        const u32 mode = func_089A91CC(game, x);
        const bool go = mode == 1u ? (word(game, self + 0xE0u) & 0x8000u) != 0u || (word(game, self + 0xE4u) & 64u) != 0u : mode == 2u;
        if (!go) {
            return;
        }
        (void)func_089AD0E0(game, x, self);
        call_pointer(game, word(game, word(game, self) + 0x228u), {self, x});
    }
    func_089A8D6C(game, x, self);
}

// func_08968D94(this) -> 1 when func_08966168(this) holds and flag 0x4000 or 0x80000 (+0xE0) is set.
GT_FUNCTION(0x08968D94u, func_08968D94, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_08966168(game, self) != 0u) {
        const u32 flags = word(game, self + 0xE0u);
        if ((flags & 0x4000u) != 0u || (flags & 0x80000u) != 0u) result = 1u;
    }
    return result;
}

// func_08968DE4(this): moves bit 3 of the flags at +0xE4 into bit 4 (bit 3 cleared).
GT_FUNCTION(0x08968DE4u, func_08968DE4, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0xE4u);
    const u32 bit3 = (flags >> 3) & 1u;
    put(game, a0 + 0xE4u, (flags & ~0x18u) | (bit3 << 4));
    return bit3;
}

GT_FUNCTION(0x08968E00u, func_08968E00, Void, (Game &game, u32 object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, 0x08CF3EF0u);
        for (; object != 0u; object = func_08965CE0(game, object)) (void)func_08966074(game, object, flag);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF3EF0u);
}

GT_FUNCTION(0x08968E68u, func_08968E68, Word, (Game &game, u32 self)) {
    return word(game, self + 84u);
}

// Ancestor walkers (first_ancestor): func_08968E70 (func_08968E68), func_08968A98 (func_08968A38).
GT_FUNCTION(0x08968E70u, func_08968E70, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 object = func_08968E68(game, a0);
    while (object != 0u && (word(game, object + 0xE0u) & 0x1000u) != 0u) object = func_08968E68(game, object);
    return object;
}

// func_08968ED8(this, const float v[2]): +0xA4 = v[0], +0xA8 = v[1], setting bit 20 of +0xE0.
GT_FUNCTION(0x08968ED8u, func_08968ED8, Word, (Game &game, u32 self, u32 a1)) {
    put(game, self + 0xA4u, word(game, a1));
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    const u32 second = word(game, a1 + 0x4u);
    put(game, self + 0xE0u, flags);
    put(game, self + 0xA8u, second);
    return 0x100000u;
}

GT_FUNCTION(0x08968EFCu, func_08968EFC, Void, (Game &game, u32 self, u32 v)) {
    put(game, self + 0xACu, word(game, v));
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xE0u, flags);
    put(game, self + 0xB0u, word(game, v + 0x4u));
}

// func_08968F20(this, const float v[2]): +0xB4/+0xB8 = v and flag 0x100000 set (+0xE0).
GT_FUNCTION(0x08968F20u, func_08968F20, Void, (Game &game, u32 self, u32 v)) {
    put(game, self + 0xB4u, word(game, v));
    const u32 flags = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xE0u, flags);
    put(game, self + 0xB8u, word(game, v + 0x4u));
}

// Copies the vector a1 points at through +0xD0, or writes (0, 0, 0, 1).
GT_FUNCTION(0x08968F44u, func_08968F44, Word, (Game &game, u32 out, u32 a1)) {
    const u32 source = word(game, a1 + 0xD0u);
    if (source != 0u) {
        const u32 w = word(game, source + 0xCu);
        const u32 x = word(game, source);
        const u32 y = word(game, source + 4u);
        const u32 z = word(game, source + 8u);
        put(game, out, x);
        put(game, out + 4u, y);
        put(game, out + 8u, z);
        put(game, out + 0xCu, w);
    } else {
        put_float(game, out + 0xCu, 1.0f);
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        put_float(game, out + 8u, 1.0f);
    }
    return out;
}

GT_FUNCTION(0x08968F90u, func_08968F90, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B855E0(game, a0 + 204u, a1);
}

// func_08968FE4() -> a new 44-byte transform (identity scale, cleared rest, an empty value at +0x24).
GT_FUNCTION(0x08968FE4u, func_08968FE4, Word, (Game &game)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x10u);
    const u32 object = func_08A5BC20(game, 44u, 4u);
    if (object != 0u) {
        const u32 one = std::bit_cast<u32>(1.0f);
        put(game, object + 0x4u, 0u);
        put(game, object + 0x8u, one);
        put(game, object + 0x14u, 0u);
        put(game, object + 0x18u, one);
        put(game, object + 0xCu, one);
        put(game, object, 0u);
        put(game, object + 0x1Cu, one);
        put(game, object + 0x10u, 0u);
        put(game, object + 0x20u, 0u);
        (void)func_08A76AAC(game, object + 0x24u, kLookupTable);
        put(game, object + 0x28u, word(game, object + 0x28u) & ~3u);
    }
    return object;
}

GT_FUNCTION(0x08969160u, func_08969160, Void, (Game &game, u32 a0)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u; func_089BAC44(game, a0, kLookupTable); }

GT_FUNCTION(0x0896916Cu, func_0896916C, Word, (Game &game, u32 a0)) {
    return func_089BAC44(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08969178u, func_08969178, Void, (Game &game, u32 a0, u32 a1)) {
    func_089BAC34(game, a0, a1);
}

GT_FUNCTION(0x08969180u, func_08969180, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BAC34(game, a0, a1);
}

GT_FUNCTION(0x08969188u, func_08969188, Void, (Game &game, u32 a0, u32 a1)) {
    func_089BAC44(game, a0, a1);
}

GT_FUNCTION(0x08969190u, func_08969190, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BAC44(game, a0, a1);
}

GT_FUNCTION(0x08969198u, func_08969198, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08965B94(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08969244u, func_08969244, Void, (Game &game, u32 out, u32 source)) {
    func_089BAC44(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08969198(game, out, source);
}

// 0x08969284: the same shape, its own selection helper.
GT_FUNCTION(0x08969284u, func_08969284, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_089BAC44(game, self, 0x08CF6ED8u);
    }
    return func_08969198(game, self, handle);
}

// func_08969330(this) -> bit 1 of the flags at +0xE0, read under the lock at 0x08CF3F18.
GT_FUNCTION(0x08969330u, func_08969330, Word, (Game &game, u32 self)) {
    constexpr u32 kFlagsLock = 0x08CF3F18u;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kFlagsLock);
    const u32 flags = word(game, self + 0xE0u);
    (void)gt_libc_page_heap_heap_unlock(game, kFlagsLock);
    return (flags >> 1) & 1u;
}

// Chain appliers (apply_to_chain): func_08969380 (func_0896601C, lock 0x08CF3F18), func_08968E00
// (func_08966074, lock 0x08CF3EF0).
GT_FUNCTION(0x08969380u, func_08969380, Void, (Game &game, u32 object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, 0x08CF3F18u);
        for (; object != 0u; object = func_08965CE0(game, object)) (void)func_0896601C(game, object, flag);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF3F18u);
}

// 0x089693E8 (a0 = object): bit 2 of the word at +0xE0, read between the two calls on the lock word.
GT_FUNCTION(0x089693E8u, func_089693E8, Word, (Game &game, u32 object)) {
    constexpr u32 kLockWord = 0x08CF3EF0u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, kLockWord);
    const u32 flags = word(game, object + 0xE0u);
    gt_libc_page_heap_heap_unlock(game, kLockWord);
    return (flags >> 2u) & 1u;
}

GT_FUNCTION(0x08969B48u, func_08969B48, Void, (Game &game, u32 self)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_089BA630(game, self);
    (void)func_0897D9C0(game, frame.at(0u), kLookupTable);
    if (self + 0xA0u != frame.at(0u)) (void)gt_core_holder_reset(game, self + 0xA0u, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_0896A254(node = a0, recurse = a1 & 0xFF): when node[0xE0] & 0x1000 is set and func_08966174(node) answers 0, func_0896A09C(node, 0) runs, otherwise func_0896A178(node, 0). A non-zero `recurse` then asks node->vtable[0x19C](node) and, when it answers non-zero, walks the chain node[0xF4], next = func_08968A38(child):
// each child gets func_0896A254(child, 1). v0 is the last call's.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (recurse == 0u) return;`; `if (call_virtual(rt, ctx, node, 0x19Cu, {node}) == 0u) return;`; `if (child == 0u) return;`; `} while (child != 0u);`.
GT_FUNCTION(0x0896A254u, func_0896A254, Void, (Game &game, u32 node, u32 a1)) {
    const Frame original_frame(game, 0x10u);
    const u32 recurse = a1 & 0xFFu;
    bool use_09c = false;
    if ((word(game, node + 0xE0u) & 0x1000u) != 0u && func_08966174(game, node) == 0u) use_09c = true;
    if (use_09c) {
        func_0896A09C(game, node, 0u);
    } else {
        func_0896A178(game, node, 0u);
    }
    if (recurse == 0u) return;
    if (call_virtual(game, node, 0x19Cu, {node}).v0 == 0u) return;
    u32 child = word(game, node + 0xF4u);
    if (child == 0u) return;
    do {
        func_0896A254(game, child, 1u);
        child = func_08968A38(game, child);
    } while (child != 0u);
}

// func_0896A540(self): a per-frame step of a node. func_089BB1E8(self); when func_08965BD4(self) is 0, func_08966040(self, 1) when bit 12 of self[0xE0] is set, else func_08966040(self, 2). When func_08968C84(self) is not 0 and self[0xD0] is 0, self[0xD0] = func_08968FE4(). func_0896A254(self, 0). With mode = func_08965BD4(self): mode 2, or mode 1 with func_08965CE0(self) not 0, runs func_0896A35C(self, 0, 0, sp, sp + 4) (the pair (sx, sy)) and, for o = self[0xD0] not null: if bit 0 of o[0x28] is set it is cleared and o[0] / o[8] are divided by sx (when 0 < sx) and o[4] / o[0xC] by sy (when 0 < sy); then the same with bit 1 and o[0x10] / o[0x18] by sx, o[0x14] / o[0x1C] by sy. Then, with f = self[0xE4], when bit 5 is set: it is cleared, and with g = self[0xE0]: g & 0xFF0 == 0 clears bit 14 of g; else when ((g >> 4) & 0xF) & ~((g >> 8) & 0xF) is not 0, self[0xE0] = (g | 0x4000) with bits 4-7 and 8-11 cleared. func_0896A4E0(self); and for c = self[0x90], then c[0x54], ...: the virtual slot 0x12C of c (c).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (word(rt, self + 0xD0u) == 0u) put(rt, self + 0xD0u, call_set(rt, ctx, 0x08968FE4u, {}));`; `if (!scale && mode == 1u) scale = call_set(rt, ctx, 0x08965CE0u, {self}) != 0u;`; `if (scale) {`; `const auto divide = [&](u32 offset, u32 by) {`; `if ((flags & 1u) != 0u) {`; `if (0.0f < float_at(rt, frame.at(0u))) {`; `if (0.0f < float_at(rt, frame.at(4u))) {`; `if ((flags & 2u) != 0u) {`; `if ((f & 0x20u) != 0u) {`; `if ((g & 0xFF0u) == 0u) {`; `else if ((((g >> 4u) & 0xFu) & ~((g >> 8u) & 0xFu)) != 0u) {`.
GT_FUNCTION(0x0896A540u, func_0896A540, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    func_089BB1E8(game, self);
    if (func_08965BD4(game, self) == 0u) {
        const u32 mode_arg = (word(game, self + 0xE0u) & 0x1000u) != 0u ? 1u : 2u;
        func_08966040(game, self, mode_arg);
    }
    if (func_08968C84(game, self) != 0u) {
        if (word(game, self + 0xD0u) == 0u) put(game, self + 0xD0u, func_08968FE4(game));
    }
    func_0896A254(game, self, 0u);
    const u32 mode = func_08965BD4(game, self);
    bool scale = mode == 2u;
    if (!scale && mode == 1u) scale = func_08965CE0(game, self) != 0u;
    if (scale) {
        func_0896A35C(game, self, 0u, 0u, frame.at(0u), frame.at(4u));
        if (word(game, self + 0xD0u) != 0u) {
            const auto divide = [&](u32 offset, u32 by) {
                const u32 o = word(game, self + 0xD0u);
                put_float(game, o + offset, float_at(game, o + offset) / float_at(game, frame.at(by)));
            };
            u32 flags = word(game, word(game, self + 0xD0u) + 0x28u);
            if ((flags & 1u) != 0u) {
                put(game, word(game, self + 0xD0u) + 0x28u, flags & ~1u);
                if (0.0f < float_at(game, frame.at(0u))) {
                    divide(0u, 0u);
                    divide(8u, 0u);
                }
                if (0.0f < float_at(game, frame.at(4u))) {
                    divide(4u, 4u);
                    divide(0xCu, 4u);
                }
                flags = word(game, word(game, self + 0xD0u) + 0x28u);
            }
            if ((flags & 2u) != 0u) {
                put(game, word(game, self + 0xD0u) + 0x28u, flags & ~2u);
                if (0.0f < float_at(game, frame.at(0u))) {
                    divide(0x10u, 0u);
                    divide(0x18u, 0u);
                }
                if (0.0f < float_at(game, frame.at(4u))) {
                    divide(0x14u, 4u);
                    divide(0x1Cu, 4u);
                }
            }
        }
    }
    u32 f = word(game, self + 0xE4u);
    if ((f & 0x20u) != 0u) {
        f &= ~0x20u;
        u32 g = word(game, self + 0xE0u);
        put(game, self + 0xE4u, f);
        if ((g & 0xFF0u) == 0u) {
            put(game, self + 0xE0u, g & ~0x4000u);
        } else if ((((g >> 4u) & 0xFu) & ~((g >> 8u) & 0xFu)) != 0u) {
            g = (g | 0x4000u) & ~0xF0u & ~0xF00u;
            put(game, self + 0xE0u, g);
        }
    }
    result = func_0896A4E0(game, self);
    u32 child = word(game, self + 0x90u);
    while (child != 0u) {
        result = call_pointer(game, word(game, word(game, child) + 0x12Cu), {child}).v0;
        child = word(game, child + 0x54u);
    }
    return result;
}

// func_0896A7B0(this, flag): bit 0 of +0xE4 takes the byte flag (and bit 2 is set); when it changed, +0xE4 is stored and func_0896890C(this, flag) runs;
// unless bit 8 of +0x60 is set: func_0896A4E0(this), then func_0896A254(this, 0) (tail call).
GT_FUNCTION(0x0896A7B0u, func_0896A7B0, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 255u;
    const u32 old = word(game, self + 228u);
    const u32 updated = ((old & ~1u) | (flag & 1u)) | 4u;
    {
        Frame frame(game, 0x10u);
        if (flag != (old & 1u)) {
            put(game, self + 228u, updated);
            (void)func_0896890C(game, self);
        }
        if ((word(game, self + 96u) & 256u) != 0u) return;
        (void)func_0896A4E0(game, self);
    }
    func_0896A254(game, self, 0u);
}

GT_FUNCTION(0x0896A824u, func_0896A824, Void, (Game &game, u32 self, u32 a1)) {
    const u32 value = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        (void)func_0896A7B0(game, self, value);
    }
    func_089689C8(game, self, value);
}

// func_0896A8F8(this): when func_08966174 allows, the transform block (+0x80) takes the size func_0896A35C
// reports (+0x18 / +0x1C, marking +0xE4 bit 3) and mirrors bit 14 of +0xE0 into its +0x30 bit 12 (bit 2).
GT_FUNCTION(0x0896A8F8u, func_0896A8F8, Void, (Game &game, u32 self)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    {
        Frame frame(game, 0x20u);
        answer = func_08966174(game, self);
        if (answer == 0u) return;
        (void)func_0896A35C(game, self, 0u, 0u, frame.at(0u), frame.at(4u));
        u32 block = word(game, self + 0x80u);
        const float w = float_at(game, frame.at(0u));
        if (!(float_at(game, block + 24u) == w)) {
            put(game, block + 24u, std::bit_cast<u32>(w));
            put(game, self + 0xE4u, word(game, self + 0xE4u) | 8u);
            block = word(game, self + 0x80u);
        }
        const float h = float_at(game, frame.at(4u));
        if (!(float_at(game, block + 28u) == h)) {
            put(game, block + 28u, std::bit_cast<u32>(h));
            put(game, self + 0xE4u, word(game, self + 0xE4u) | 8u);
            block = word(game, self + 0x80u);
        }
        const u32 flags = word(game, block + 48u);
        const u32 want = (word(game, self + 0xE0u) >> 14) & 1u;
          // v0 ends as the wanted bit, or as the flag word stored when it changes
        if (want != ((flags >> 12) & 1u)) {
            put(game, block + 48u, (flags & ~0x1000u) | (want << 12));
            answer_2 = word(game, self + 0xE4u) | 4u;
            put(game, self + 0xE4u, answer_2);
        }
    }
}

// Moves a1 and a2 two places up and passes zeros in their place.
GT_FUNCTION(0x0896AD44u, func_0896AD44, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    static_cast<void>(game.rt);
    return func_0896A35C(game, a0, 0u, 0u, a1, a2);
}

// func_0896B0A8(this) -> the word at +0xA0, after func_0896AD58(this) when bit 20 of +0xE0 is set.
GT_FUNCTION(0x0896B0A8u, func_0896B0A8, Word, (Game &game, u32 self)) {
    if ((word(game, self + 0xE0u) & 0x100000u) != 0u) {
        Frame frame(game, 0x10u);
        (void)func_0896AD58(game, self);
    }
    return word(game, self + 0xA0u);
}

// func_0896B0E4(this, x): func_089BA654(this, x); with the owner func_089BD4DC gives: its +0x14C = x,
// func_0896AD58(this) and func_08965B24(+0xD0, x, this) when set; then marks +0xE0 (bit 20) / +0xE4 (bit 2).
GT_FUNCTION(0x0896B0E4u, func_0896B0E4, Word, (Game &game, u32 self, u32 x)) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_089BA654(game, self);
        const u32 owner = func_089BD4DC(game, self);
        if (owner != 0u) {
            put(game, owner + 0x14Cu, x);
            (void)func_0896AD58(game, self);
            if (const u32 object = word(game, self + 0xD0u); object != 0u) (void)func_08965B24(game, object, x, self);
        }
    }
    answer = word(game, self + 0xE4u) | 4u; result = answer;
    kept_v1 = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xE0u, kept_v1);
    put(game, self + 0xE4u, answer);
    return result;
}

// Calls 0x0896A35C on the object with a zero a1/a2 and two frame buffers (a3, t0) that receive floats a and c; then the object's
// +0xBC = b * a (b the float at the vector argument), +0xC0 = d * c (d the vector's second float), and bit 0x100000 is set in +0xE0.
GT_FUNCTION(0x0896B1F0u, func_0896B1F0, Word, (Game &game, u32 self, u32 vector)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x20u);
    func_0896A35C(game, self, 0u, 0u, frame.at(0u), frame.at(4u));
    const float a = float_at(game, frame.at(0u));
    const float b = float_at(game, vector);
    const float c = float_at(game, frame.at(4u));
    const float ba = b * a;
    put_float(game, self + 0xBCu, ba);
    const float d = float_at(game, vector + 4u);
    kept_v1 = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xE0u, kept_v1);
    const float dc = d * c;
    put_float(game, self + 0xC0u, dc);
    return 0x100000u;
}

// func_0896B7AC(this, float *w, float *h): the widget's size — without func_08966174, func_0896A35C(this,
// 0, 0, w, h); else per axis, the fixed size (constraints +0x80: +0x0 / +0x4, flags +0x30 bits 2 / 3) or the
// measured one (func_0896A35C), 0 when func_08966434 / func_08966370 and the parent (func_08965BE0) is
// collapsed (func_08965CE8); a fixed size is raised to the minimum (+0x8 / +0xC), or set to it with flag
// 0x400 / 0x800.
GT_FUNCTION(0x0896B7ACu, func_0896B7AC, Void, (Game &game, u32 self, u32 w, u32 h)) {
    Frame frame(game, 0x20u);
    if (func_08966174(game, self) == 0u) {
        (void)func_0896A35C(game, self, 0u, 0u, w, h);
        return;
    }
    const auto constraints = [&] { return word(game, self + 128u); };
    const auto measure = [&](u32 out, bool width) {
        (void)func_0896A35C(game, self, 0u, 0u, width ? frame.at(0u) : 0u, width ? 0u : frame.at(0u));
        put(game, out, word(game, frame.at(0u)));
    };
    const auto axis = [&](u32 out, bool width) {
        const unsigned fixed_bit = width ? 4u : 8u;
        if ((word(game, constraints() + 48u) & fixed_bit) == 0u) {
            measure(out, width);
            return;
        }
        put(game, out, word(game, constraints() + (width ? 0u : 4u)));
        if (call_address(game, width ? 0x08966434u : 0x08966370u, {self}).v0 != 0u) {
            const u32 parent = func_08965BE0(game, self);
            if (parent != 0u && func_08965CE8(game, parent) != 0u) put(game, out, 0u);
            else measure(out, width);
        }
        const u32 c = constraints();
        const float minimum = float_at(game, c + (width ? 8u : 12u));
        if (float_at(game, out) < minimum || (word(game, c + 48u) & (width ? 1024u : 2048u)) != 0u) put_float(game, out, minimum);
    };
    axis(w, true);
    axis(h, false);
}

// func_0896B9CC(this, x): +0x1BC = x * the first value func_0896A35C(this, 0, 0, &out, 0) writes, and
// bit 20 of +0xE0.
GT_FUNCTION(0x0896B9CCu, func_0896B9CC, Void, (Game &game, u32 self, float x)) {
    float kept_f0 = 0.0f;
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    (void)func_0896A35C(game, self, 0u, 0u, frame.at(0u), 0u);
    kept_f0 = hot::psp_mul(float_at(game, frame.at(0u)), x);
    kept_v1 = word(game, self + 0xE0u) | 0x100000u;
    put(game, self + 0xE0u, kept_v1);
    put(game, self + 0xBCu, std::bit_cast<u32>(kept_f0));
}

// Calls 08BE9B60 on the global object at 08D76A34 with the word at a0+8.
GT_FUNCTION(0x0896BA28u, func_0896BA28, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76A34u + 0x8u);
    func_08BE9B60(game, 0x08D76A34u, argument_value);
}

GT_FUNCTION(0x0896BA78u, func_0896BA78, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08BE9C08(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

// 0x0896BABC (a0 = object): the destructor. Store the vtable 0x08CB92F8 and 0x08CB9530 at +0x38, func_08965B78 on
// the word at +0x80, func_08968F98 on the word at +0xD0, then the object at +0xCC - 0xC is released when it is not the
// table 0x08D74FD0 (func_08B60804 answers > 0, else func_08B8542C); release +0xA0, func_089B8884(+0x84),
// func_089BBAC8(a0), and func_08A5BC54(a0, 0xF0, 4). v0 = the last answer.
GT_FUNCTION(0x0896BABCu, func_0896BABC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CB92F8u);
    put(game, self + 0x38u, 0x08CB9530u);
    func_08965B78(game, word(game, self + 0x80u));
    func_08968F98(game, word(game, self + 0xD0u));
    const u32 holder = word(game, self + 0xCCu);
    const u32 tail = holder - 0xCu;
    if (tail != 0x08D74FD0u) {
        const u32 code = func_08B60804(game, holder - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(code) <= 0) func_08B8542C(game, tail);
    }
    gt_core_holder_destroy(game, self + 0xA0u);
    func_089B8884(game, self + 0x84u);
    func_089BBAC8(game, self);
    func_08A5BC54(game, self);
}

// Initialises the object at a0: its vtable 0x08CB92F8 at +0 and 0x08CB9530 at +0x38 (the sub-object link), then the calls 0x08965B78 on
// its +0x80 member and 0x08968F98 on its +0xD0 member. When the table at +0xCC is not the static one (0x08D74FD0), 0x08B60804 measures it,
// and a non-positive answer reports through 0x08B8542C. Finally 0x08A5B9EC on +0xA0 and 0x089B8884 on +0x84 run, and 0x089BBAC8 on the object.
GT_FUNCTION(0x0896BB6Cu, func_0896BB6C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CB92F8u);
    put(game, self + 0x38u, 0x08CB9530u);
    func_08965B78(game, word(game, self + 0x80u));
    func_08968F98(game, word(game, self + 0xD0u));
    const u32 table = word(game, self + 0xCCu);
    const u32 first = table - 0xCu;
    if (first != 0x08D74FD0u) {
        const u32 status = func_08B60804(game, table - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) func_08B8542C(game, first);
    }
    gt_core_holder_destroy(game, self + 0xA0u);
    func_089B8884(game, self + 0x84u);
    return func_089BBAC8(game, self);
}

// func_0896BDF8(this): constructor — base func_089BB804, vtables 0x08CB92F8 / 0x08CB9530, the size 128 x 128
// at +0x70, the children +0x84 (func_089B883C), the null value +0xA0 (func_0897D9C0), the default flags
// (+0xE0 / +0xE4), scales and anchors.
GT_FUNCTION(0x0896BDF8u, func_0896BDF8, Void, (Game &game, u32 self)) {
    constexpr u32 kNullValue = 0x08CF6ED8u;
    constexpr u32 kEmptyString = 0x08D74FDCu;
    Frame frame(game, 0x10u);
    (void)func_089BB804(game, self);
    put(game, self, 0x08CB92F8u);
    put(game, self + 56u, 0x08CB9530u);
    put_float(game, self + 124u, 128.0f);
    put_float(game, self + 120u, 128.0f);
    put(game, self + 116u, 0u);
    put(game, self + 112u, 0u);
    put(game, self + 128u, 0u);
    (void)func_089B883C(game, self + 132u, self);
    (void)func_0897D9C0(game, self + 160u, kNullValue);
    u32 flags = word(game, self + 224u);
    flags = ((flags & ~0x3FFFu) | 0x4000u) & ~0x8000u;
    flags = ((flags | 0x10000u) & ~0x1E0000u & ~0x600000u) | (2u << 21);
    flags = ((flags & ~0x800000u) | 0x1000000u) & ~0x2000000u;
    flags |= 0x04000000u | 0x08000000u | 0x10000000u | 0x20000000u | 0x40000000u | 0x80000000u;
    put(game, self + 228u, word(game, self + 228u) & ~0x1FFu);
    put_float(game, self + 200u, 1.0f);
    put(game, self + 204u, kEmptyString);
    put_float(game, self + 216u, 0.5f);
    put_float(game, self + 220u, -22.5f);
    put(game, self + 224u, flags);
    put_float(game, self + 164u, 0.5f);
    put_float(game, self + 168u, 0.5f);
    put(game, self + 172u, 0u);
    put(game, self + 176u, 0u);
    put_float(game, self + 180u, 1.0f);
    put_float(game, self + 184u, 1.0f);
    for (const u32 at : {188u, 192u, 196u, 208u}) put(game, self + at, 0u);
    put_float(game, self + 212u, 0.5f);
}

} // namespace gt::game
