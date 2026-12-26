// Functions from 08C10000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C100A0u, func_08C100A0, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8DC20u + 4u), static_lo = word(game, 0x08C8DC20u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C0FF98(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C100E8u, func_08C100E8, Word, (Game &game, u32 a0)) {
    return func_08A03928(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C100F0u, func_08C100F0, Void, (Game &game, u32 a0)) {
    func_08A03944(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C100F8u, func_08C100F8, Float, (Game &game, u32 a0)) {
    return func_08A0ADE8(game, a0 + 0x20u);
}

GT_FUNCTION(0x08C10100u, func_08C10100, Word, (Game &game, u32 a0, float f0)) {
    return func_08A0B000(game, a0 + 0x20u, f0);
}

GT_FUNCTION(0x08C10108u, func_08C10108, Float, (Game &game, u32 a0)) {
    return func_08A0AE10(game, a0 + 0x20u);
}

GT_FUNCTION(0x08C10110u, func_08C10110, Word, (Game &game, u32 a0, float f0)) {
    return func_08A0AFB0(game, a0 + 0x20u, f0);
}

GT_FUNCTION(0x08C10118u, func_08C10118, Float, (Game &game, u32 a0)) {
    return func_08A0AE38(game, a0 + 0x20u);
}

GT_FUNCTION(0x08C10120u, func_08C10120, Word, (Game &game, u32 a0, float f0)) {
    return func_08A0AF60(game, a0 + 0x20u, f0);
}

GT_FUNCTION(0x08C10134u, func_08C10134, Word, (Game &)) {
    return 0x08C8DC4Cu;
}

GT_FUNCTION(0x08C10140u, func_08C10140, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C10148u, func_08C10148, Word, (Game &)) {
    return 0x08C8DC4Cu;
}

GT_FUNCTION(0x08C10154u, func_08C10154, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C101F4u, func_08C101F4, Float, (Game &game, u32 self)) {
    return float_at(game, self + 32u);
}

GT_FUNCTION(0x08C101FCu, func_08C101FC, Float, (Game &game, u32 self)) {
    return float_at(game, self + 36u);
}

GT_FUNCTION(0x08C10204u, func_08C10204, Float, (Game &game, u32 self)) {
    return float_at(game, self + 40u);
}

GT_FUNCTION(0x08C1020Cu, func_08C1020C, Float, (Game &game, u32 self)) {
    return float_at(game, self + 44u);
}

GT_FUNCTION(0x08C10214u, func_08C10214, Word, (Game &game, u32 a0, float f0)) {
    const u32 member = a0 + 0x20u;
    put(game, member + 0x10u, 0xFFFFFFFFu);
    put_float(game, member + 0xCu, f0);
    return 0xFFFFFFFFu;
}

// Resets the index to -1 and stores the float argument.
GT_FUNCTION(0x08C10228u, func_08C10228, Word, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x30u, 0xFFFFFFFFu);
    put_float(game, a0 + 0x20u, f0);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C10238u, func_08C10238, Word, (Game &game, u32 a0, float f0)) {
    const u32 member = a0 + 0x20u;
    put(game, member + 0x10u, 0xFFFFFFFFu);
    put_float(game, member + 0x4u, f0);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C1024Cu, func_08C1024C, Word, (Game &game, u32 a0, float f0)) {
    const u32 member = a0 + 0x20u;
    put(game, member + 0x10u, 0xFFFFFFFFu);
    put_float(game, member + 0x8u, f0);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C10260u, func_08C10260, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C10788u, func_08C10788, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C10798u, func_08C10798, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C108DCu, func_08C108DC, Word, (Game &game, u32 a0, u32 a1, u32 second, u32)) {
    Frame frame(game, 0x20u);
    const u32 second_hi = word(game, second + 4u);
    const u32 second_lo = word(game, second);
    const u32 static_hi = word(game, 0x08C8DC98u + 4u);
    const u32 static_lo = word(game, 0x08C8DC98u);
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08C107D4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C10928u, func_08C10928, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C10938u, func_08C10938, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C10974u, func_08C10974, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D77030u));
        put(game, 0x08D77030u, node);
    }
    return word(game, 0x08D77030u);
}

GT_FUNCTION(0x08C10990u, func_08C10990, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08A04C3C(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C10998u, func_08C10998, Void, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    func_08C10974(game, self);
}

GT_FUNCTION(0x08C109B4u, func_08C109B4, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D77034u));
        put(game, 0x08D77034u, node);
    }
    return word(game, 0x08D77034u);
}

GT_FUNCTION(0x08C109D0u, func_08C109D0, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08C109B4(game, self);
}

GT_FUNCTION(0x08C109ECu, func_08C109EC, Word, (Game &)) {
    return 0x08C8DD18u;
}

GT_FUNCTION(0x08C109F8u, func_08C109F8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C10A00u, func_08C10A00, Word, (Game &)) {
    return 0x08C8DD18u;
}

GT_FUNCTION(0x08C10A0Cu, func_08C10A0C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C10A14u, func_08C10A14, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCFF88u);
    return func_089D6684(game, self);
}

GT_FUNCTION(0x08C10A24u, func_08C10A24, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCFF88u);
    {
        Frame frame(game, 0x10u);
        func_089D6684(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C10C38u, func_08C10C38, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C10C80u, func_08C10C80, Void, (Game &game, u32 a0)) {
    func_08A057F0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C10C88u, func_08C10C88, Word, (Game &game, u32 a0)) {
    return func_08A05884(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C10D98u, func_08C10D98, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8DD6Cu + 4u), static_lo = word(game, 0x08C8DD6Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C10C90(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C10DE0u, func_08C10DE0, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D77020u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D77020u)) != 0u) {
            put(game, 0x08D77038u + 16u, 0x08D77038u + 4u);
            put(game, 0x08D77038u + 20u, 0u);
            put(game, 0x08D77038u + 4u, 0u);
            put(game, 0x08D77038u + 8u, 0u);
            put(game, 0x08D77038u + 12u, 0x08D77038u + 4u);
            (void)func_08B64494(game, 0x08D77020u);
            (void)func_08B77B1C(game, 0x08A05BD4u);
        }
    }
    return 0x08D77038u;
}

GT_FUNCTION(0x08C10E60u, func_08C10E60, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D77028u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D77028u)) != 0u) {
            put(game, 0x08D77050u + 16u, 0x08D77050u + 4u);
            put(game, 0x08D77050u + 20u, 0u);
            put(game, 0x08D77050u + 4u, 0u);
            put(game, 0x08D77050u + 8u, 0u);
            put(game, 0x08D77050u + 12u, 0x08D77050u + 4u);
            (void)func_08B64494(game, 0x08D77028u);
            (void)func_08B77B1C(game, 0x08A05BE4u);
        }
    }
    return 0x08D77050u;
}

GT_FUNCTION(0x08C10EE0u, func_08C10EE0, Word, (Game &game, u32 a0)) {
    return func_08A05C98(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C10FE4u, func_08C10FE4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C10FF4u, func_08C10FF4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C11138u, func_08C11138, Word, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8DD74u + 4u), static_lo = word(game, 0x08C8DD74u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08C11030(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C11180u, func_08C11180, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C11190u, func_08C11190, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

// func_08C11318(self, other): the libstdc++ vector<96-byte element>::operator= (returns self; nothing when other is self).
// With n = other's count: when self's capacity is below n a block of n elements is made (func_08A5BC20(bytes, 4)),
// filled by func_08C10EE8, the old range destroyed (func_08BE5C58) and freed (func_08A5BC54); else the first min(n, size)
// elements are assigned one by one (words +4, +8, five more words +0xC..+0x1C, then the two 32-byte parts at +0x20 and
// +0x40 through func_089641C4 unless identical, each followed by its word +0x10) and the rest is constructed
// (func_08C10EE8) or the surplus destroyed (func_08BE59D4). self->+4 = self->+0 + n * 96.
GT_FUNCTION(0x08C11318u, func_08C11318, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), other);
    if (other != self) {
        const auto assign_part = [&](u32 target, u32 source) {
            if (target != source) {
                func_089641C4(game, target, source);
                put(game, target + 0x10u, word(game, source + 0x10u));
            }
        };
        const auto assign_element = [&](u32 target, u32 source) {
            u32 words[7];  // all read before the first store: a target may overlap its source
            for (u32 index = 0u; index < 7u; ++index) words[index] = word(game, source + 4u + index * 4u);
            for (u32 index = 0u; index < 7u; ++index) put(game, target + 4u + index * 4u, words[index]);
            assign_part(target + 0x20u, source + 0x20u);
            assign_part(target + 0x40u, source + 0x40u);
        };
        u32 source = word(game, other);
        const u32 source_end = word(game, other + 4u);
        const u32 begin = word(game, self);
        const u32 end = word(game, self + 4u);
        const u32 capacity = static_cast<u32>(signed_of(word(game, self + 8u) - begin) >> 5) * 0xAAAAAAABu;
        const u32 count = static_cast<u32>(signed_of(source_end - source) >> 5) * 0xAAAAAAABu;
        if (capacity < count) {
            const u32 bytes = static_cast<u32>(signed_of(source_end - source) >> 5) << 5;
            const u32 block = func_08A5BC20(game, bytes, 4u);
            func_08C10EE8(game, source, source_end, block);
            func_08BE5C58(game, word(game, self), word(game, self + 4u), frame.at(3u));
            const u32 old = word(game, self);
            if (old != 0u) func_08A5BC54(game, old);
            put(game, self + 8u, block + bytes);
            put(game, self, block);
            put(game, self + 4u, block + bytes);
        } else {
            const u32 size = static_cast<u32>(signed_of(end - begin) >> 5) * 0xAAAAAAABu;
            u32 target = begin;
            if (!(size < count)) {
                for (u32 done = 0u; signed_of(count) > 0 && done != count; ++done) {
                    assign_element(target, source);
                    target += 0x60u;
                    source += 0x60u;
                }
                func_08BE59D4(game, target, word(game, self + 4u), frame.at(2u));
            } else {
                put(game, frame.at(0x14u), size);
                for (u32 done = 0u; signed_of(size) > 0 && done != size; ++done) {
                    assign_element(target, source);
                    target += 0x60u;
                    source += 0x60u;
                }
                const u32 first = word(game, self), last = word(game, self + 4u);  // read again after the assigns
                func_08C10EE8(game, word(game, other) + ((last - first) & ~31u), word(game, other + 4u), last);
            }
            put(game, self + 4u, word(game, self) + (count << 7) - (count << 5));
        }
    }
}

GT_FUNCTION(0x08C11B58u, func_08C11B58, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C11BBC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C11BBCu, func_08C11BBC, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08C11C30u, func_08C11C30, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C11C94: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C11C94u, func_08C11C94, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08C12008u, func_08C12008, Word, (Game &, u32 self)) {
    return self + 304u;
}

GT_FUNCTION(0x08C12010u, func_08C12010, Word, (Game &, u32 self)) {
    return self + 352u;
}

GT_FUNCTION(0x08C12018u, func_08C12018, Word, (Game &, u32 self)) {
    return self + 384u;
}

GT_FUNCTION(0x08C12020u, func_08C12020, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D77070u));
        put(game, 0x08D77070u, node);
    }
    return word(game, 0x08D77070u);
}

GT_FUNCTION(0x08C1203Cu, func_08C1203C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08A06E58(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// func_08C12060(first, last): func_089F9B74(p) for each 16-byte element p of [first, last).
GT_FUNCTION(0x08C12060u, func_08C12060, Void, (Game &game, u32 first, u32 last)) {
    if (first == last) return;
    Frame frame(game, 0x10u);
    u32 p = first;
    do {
        func_089F9B74(game, p);
        p += 16u;
    } while (last != p);
}

GT_FUNCTION(0x08C120A4u, func_08C120A4, Word, (Game &)) {
    return 0x08C8DDC4u;
}

GT_FUNCTION(0x08C120B0u, func_08C120B0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C120B8u, func_08C120B8, Word, (Game &)) {
    return 0x08C8DDC4u;
}

GT_FUNCTION(0x08C120C4u, func_08C120C4, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C120CCu, func_08C120CC, Word, (Game &)) {
    return 0x08C8DDC4u;
}

GT_FUNCTION(0x08C120D8u, func_08C120D8, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C120E0u, func_08C120E0, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C12180u, func_08C12180, Word, (Game &)) {
    return 0x08C8DDC4u;
}

GT_FUNCTION(0x08C1218Cu, func_08C1218C, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C12194u, func_08C12194, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089FA280(game, self, 0u);
    return self;
}

GT_FUNCTION(0x08C121C0u, func_08C121C0, Void, (Game &)) {
}

GT_FUNCTION(0x08C1227Cu, func_08C1227C, Float, (Game &game, u32 self)) {
    return float_at(game, self + 316u);
}

GT_FUNCTION(0x08C12284u, func_08C12284, Void, (Game &game, u32 at, u32 last)) {
    if (last == at) return;
    Frame frame(game, 0x10u);
    do {
        func_089F9B74(game, at);
        at += 16u;
    } while (last != at);
}

// 0x196 (0x08C122C8, a0 = vector with its end pointer at +4, a1 = destination, a2 = source): moves
// (word(a0+4) - a2) / 0x10 records of 0x10 bytes from a2 on to a1 through 0x089FB570, then 0x08C12284(next, end, &temp)
// and shrinks the end pointer by (source - destination) with the low four bits cleared. v0 = the destination.
GT_FUNCTION(0x08C122C8u, func_08C122C8, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x40u);
    const s32 count = static_cast<s32>(word(game, self + 4u) - source) >> 4;
    u32 next = destination;
    if (count > 0) {
        for (s32 index = 0; index < count; ++index) {
            func_089FB570(game, next, source + static_cast<u32>(index) * 0x10u);
            next += 0x10u;
        }
    }
    func_08C12284(game, next, word(game, self + 4u));
    put(game, self + 4u, word(game, self + 4u) - ((source - destination) & ~15u));
}

GT_FUNCTION(0x08C12458u, func_08C12458, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const u32 element = source;
                source += 0x10u;
                if (dest != 0u) func_089FA280(game, dest, element);
                dest += 0x10u;
            } while (source != last);
        }
    }
}

GT_FUNCTION(0x08C124BCu, func_08C124BC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const u32 element = source;
                source += 0x10u;
                if (dest != 0u) func_089FA280(game, dest, element);
                dest += 0x10u;
            } while (source != last);
        }
    }
}

GT_FUNCTION(0x08C125E0u, func_08C125E0, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C12628u, func_08C12628, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD00C8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C12638u, func_08C12638, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD00C8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C12AE8u, func_08C12AE8, Void, (Game &game, u32 a0)) {
    func_08A08934(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C12AF0u, func_08C12AF0, Word, (Game &game, u32 a0)) {
    return func_08A08A38(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C12AF8u, func_08C12AF8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C12B08u, func_08C12B08, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C12B44u, func_08C12B44, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD00C8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C12B54u, func_08C12B54, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD00C8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C12B90u, func_08C12B90, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE210u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C12BA0u, func_08C12BA0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE210u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C13078u, func_08C13078, Word, (Game &game, u32 a0)) {
    return func_08A08EF8(game, a0 + 0xFFFFFFC8u);
}

// Reads a value through two member-function pointers, formats it with a temporary into a1.
GT_FUNCTION(0x08C13628u, func_08C13628, Void, (Game &game, u32 self, u32 out, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 delta = word(game, self + 0x18u);
    const u32 base = word(game, holder);
    const u32 pointer = word(game, self + 0x14u);
    const u32 object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(game, word(game, object) + pointer);
    const u32 first = call_pointer(game, method, {object, pointer, base, delta}).v0;
    const u32 second_delta = word(game, self + 0x20u);
    const u32 second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(game, word(game, second) + word(game, self + 0x1Cu));
    else
        target = word(game, self + 0x1Cu);
    const u32 value = call_pointer(game, target, {second, first}).v0;
    func_089FA280(game, sp + 4u, value);
    func_08C0C384(game, sp, sp + 4u);
    if (out != sp) gt_core_holder_reset(game, out, word(game, sp));
    gt_core_holder_destroy(game, sp);
    func_089F9B74(game, sp + 4u);
}

GT_FUNCTION(0x08C13CB0u, func_08C13CB0, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C13D14: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C13D14u, func_08C13D14, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08C13D88u, func_08C13D88, Word, (Game &game, u32 self)) {
    return word(game, self + 36u);
}

GT_FUNCTION(0x08C13D90u, func_08C13D90, Word, (Game &game, u32 self)) {
    return word(game, self + 40u);
}

GT_FUNCTION(0x08C13D98u, func_08C13D98, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x28u) & 15u;
}

GT_FUNCTION(0x08C13DA4u, func_08C13DA4, Float, (Game &game, u32 self)) {
    return float_at(game, self + 44u);
}

GT_FUNCTION(0x08C13DACu, func_08C13DAC, Float, (Game &game, u32 self)) {
    return float_at(game, self + 48u);
}

GT_FUNCTION(0x08C13DB4u, func_08C13DB4, Word, (Game &)) {
    return 0x08C8DF40u;
}

GT_FUNCTION(0x08C13DC0u, func_08C13DC0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C13DC8u, func_08C13DC8, Word, (Game &)) {
    return 0x08C8DF40u;
}

GT_FUNCTION(0x08C13DD4u, func_08C13DD4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C13DDCu, func_08C13DDC, Word, (Game &)) {
    return 0x08C8DF40u;
}

GT_FUNCTION(0x08C13DE8u, func_08C13DE8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C13E78u, func_08C13E78, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

} // namespace gt::game
