// Functions from 08C24000 on, in address order.
#include "gt/types/0881.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C24234u, func_08C24234, Word, (Game &)) {
    return 0x08C8ED5Cu;
}

GT_FUNCTION(0x08C24240u, func_08C24240, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2430Cu, func_08C2430C, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2431Cu, func_08C2431C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2441Cu, func_08C2441C, Void, (Game &game, Ptr<Object_08808D54> a0, u32 a1, Ptr<Object_08C2441C_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8ED8Cu + 4u);
    const u32 static_lo = word(game, 0x08C8ED8Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C24358(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C24464u, func_08C24464, Word, (Game &)) {
    return 0x08C8EDDCu;
}

GT_FUNCTION(0x08C24470u, func_08C24470, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C24478u, func_08C24478, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C24480u, func_08C24480, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C24488u, func_08C24488, Word, (Game &game)) {
    return word(game, 0x08CDF7ECu);
}

GT_FUNCTION(0x08C24494u, func_08C24494, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C2449Cu, func_08C2449C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C244A4u, func_08C244A4, Word, (Game &game, Ptr<Object_08AB133C> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08AB12F8(game);
    return value;
}

GT_FUNCTION(0x08C244C0u, func_08C244C0, Word, (Game &)) {
    return 0x08C8EDDCu;
}

GT_FUNCTION(0x08C244CCu, func_08C244CC, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C244D4u, func_08C244D4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C244DCu, func_08C244DC, Word, (Game &)) {
    return 3u;
}

GT_FUNCTION(0x08C244E4u, func_08C244E4, Word, (Game &game)) {
    return word(game, 0x08CDF7E8u);
}

GT_FUNCTION(0x08C244F0u, func_08C244F0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C244F8u, func_08C244F8, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C24500u, func_08C24500, Word, (Game &game, Ptr<Object_08AAFBB8> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08AAFB74(game);
    return value;
}

GT_FUNCTION(0x08C2451Cu, func_08C2451C, Word, (Game &)) {
    return 0x08C8EDDCu;
}

GT_FUNCTION(0x08C24528u, func_08C24528, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C245C0u, func_08C245C0, Word, (Game &game, Ptr<Object_08AB133C> self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C245F0u, func_08C245F0, Word, (Game &game, Ptr<Object_08AAFBB8> self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

// 0x08C246E4 (a0 = a string object, a1 = a haystack, a2 = a start index, a3 = a needle): walk back from
// min(a2, length - 1) at most that many steps plus one, calling func_08B79998(haystack, the string's signed byte,
// needle); the index of the first zero answer is the return, else -1. An empty string answers -1 at once.
GT_FUNCTION(0x08C246E4u, func_08C246E4, Word, (Game &game, Ptr<Object_08C246E4> holder, Ptr<u8> haystack, u32 start, u32 needle)) {
    Frame frame(game, 0x20u);
    const u32 length = word(game, holder->f0 - 0xCu);
    if (length == 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 highest = length - 1u;
    const u32 steps = start < highest ? start : highest;
    u32 index = steps;
    for (u32 step = 0u;; ++step) {
        const Ptr<u8> text = holder->f0;
        const u32 found = func_08B79998(game, haystack, static_cast<u32>(static_cast<s32>(static_cast<s8>(text[index]))), needle);
        if (found == 0u) {
            return index;
        }
        if (step == steps) {
            return 0xFFFFFFFFu;
        }
        index -= 1u;
    }
}

// func_08C2486C(this, a, b, c): this[0] = func_08B85E00(a, b, c); func_08C00AD4(this, a, b, c): the same with b + a.
GT_FUNCTION(0x08C2486Cu, func_08C2486C, Void, (Game &game, Ptr<Object_08C2486C> a0, Ptr<u8> a1, u32 a2, u32)) {
    Ptr<Object_0880D054_2> answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08B85E00(game, a1, a2);
    a0->f0 = answer;
}

GT_FUNCTION(0x08C248A0u, func_08C248A0, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C248B0u, func_08C248B0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C249B0u, func_08C249B0, Word, (Game &game, Ptr<Object_08808D54> a0, u32 a1, Ptr<Object_08C249B0_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8EE00u + 4u);
    const u32 static_lo = word(game, 0x08C8EE00u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08C248EC(game, a0, a1, frame.at(0u), frame.at(8u));
}

// 0x08C24A38: copies (a1 - a0) bytes from a0 to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08C24A38u, func_08C24A38, Word, (Game &game, Ptr<u8> src, u32 end, Ptr<u8> dst)) {
    if (src != end) {
        const u32 out_end = dst + (end - src);
        while (dst != out_end) {
            if (dst != 0u) {
                const u32 value = *src;
                *dst = value;
            }
            ++src;
            ++dst;
        }
    }
    return dst;
}

// 0x08C24A70 (a0 = owner, a1 = begin, a2 = end): moves [end, word(owner+4)) down to begin with 0x08B79BAC(begin, end,
// word(owner+4) - end), then 0x08C24A18(begin + that length, word(owner+4), sp); the count at +4 drops by (end - begin);
// v0 = begin.
GT_FUNCTION(0x08C24A70u, func_08C24A70, Word, (Game &game, Ptr<Object_08C24A70> owner, Ptr<u8> begin, Ptr<u8> end)) {
    Frame frame(game, 0x30u);
    const u32 moved = end - begin;
    const u32 remaining = owner->f4 - end;
    gt_libc_memmove(game, begin, end, remaining);
    func_08C24A18(game, address_of(begin[remaining]), owner->f4);
    owner->f4 = owner->f4 - moved;
    return begin;
}

GT_FUNCTION(0x08C24C48u, func_08C24C48, Void, (Game &game, Ptr<Object_08A71B00> a0, u32 a1)) {
    func_08AA19C8(game, a0, a1);
}

// func_08C24C48(a0, &local) and the local's first byte.
GT_FUNCTION(0x08C24C50u, func_08C24C50, Word, (Game &game, Ptr<Object_08A71B00> a0)) {
    Frame frame(game, 0x20u);
    func_08C24C48(game, a0, frame.at(0u));
    return u8_at(game, frame.at(0u));
}

GT_FUNCTION(0x08C24C70u, func_08C24C70, Word, (Game &)) {
    return 0x08C8EEA0u;
}

GT_FUNCTION(0x08C24C7Cu, func_08C24C7C, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C24C84u, func_08C24C84, Word, (Game &)) {
    return 0x08C8EEA8u;
}

GT_FUNCTION(0x08C24C90u, func_08C24C90, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C24D5Cu, func_08C24D5C, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C24D6Cu, func_08C24D6C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C24E6Cu, func_08C24E6C, Void, (Game &game, Ptr<Object_08808D54> a0, u32 a1, Ptr<Object_08C24E6C_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8EEBCu + 4u);
    const u32 static_lo = word(game, 0x08C8EEBCu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C24DA8(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C24EB4u, func_08C24EB4, Word, (Game &)) {
    return 0x08C8EFFCu;
}

GT_FUNCTION(0x08C24EC0u, func_08C24EC0, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C24EC8u, func_08C24EC8, Word, (Game &)) {
    return 0x08C8F000u;
}

GT_FUNCTION(0x08C24ED4u, func_08C24ED4, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C24EDCu, func_08C24EDC, Word, (Game &)) {
    return 0x08C8F004u;
}

GT_FUNCTION(0x08C24EE8u, func_08C24EE8, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C24EF0u, func_08C24EF0, Word, (Game &)) {
    return 0x08C8F008u;
}

GT_FUNCTION(0x08C24EFCu, func_08C24EFC, Word, (Game &)) {
    return 28u;
}

// func_08C24F04(first, last): func_08A69D68(p) for each word-sized element p in [first, last).
// Branches the routes do not take (checked against the asm by hand): an empty range (returns).
GT_FUNCTION(0x08C24F04u, func_08C24F04, Void, (Game &game, Ptr<Object_08808608> first, u32 last)) {
    if (first == last) return;
    Frame frame(game, 0x10u);
    u32 p = first;
    do {
        func_08A69D68(game, p);
        p += 4u;
    } while (last != p);
}

GT_FUNCTION(0x08C2516Cu, func_08C2516C, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1, Ptr<Object_08808608> a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const Ptr<Object_08808608> element = source;
                source += 4u;
                if (dest != 0u) func_08A6972C(game, dest, element);
                dest += 4u;
            } while (source != last);
        }
    }
}

// func_08C251D0(dest, count, value): `count` times func_08A6972C(p, value), p from dest advancing by 4, a null p skipped.
GT_FUNCTION(0x08C251D0u, func_08C251D0, Void, (Game &game, u32 p, u32 count, Ptr<Object_08808608> value)) {
    Frame frame(game, 0x20u);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (p != 0u) func_08A6972C(game, p, value);
        p += 4u;
    } while (count != done);
}

GT_FUNCTION(0x08C25238u, func_08C25238, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1, Ptr<Object_08808608> a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const Ptr<Object_08808608> element = source;
                source += 4u;
                if (dest != 0u) func_08A6972C(game, dest, element);
                dest += 4u;
            } while (source != last);
        }
    }
}

// 0x08C252FC (a0 = this vector of words, a1 = other): the vector copy assignment. Words are copied with 0x08A6A23C(dest, source);
// when the other has more elements than this one has room for, a new block is allocated (0x08A5BC20(bytes, 4)), filled by
// 0x08C250A0, the old range destroyed (0x08C24F04) and freed (0x08A5BC54); otherwise the elements are copied over this one's and
// the rest is constructed (0x08C250A0) or the surplus destroyed (0x08C24F98). End pointer = begin + count * 4. v0 = this.
GT_FUNCTION(0x08C252FCu, func_08C252FC, Void, (Game &game, Ptr<Object_08808608> self, Ptr<Object_08A75D88_1> other)) {
    Frame frame(game, 0x30u);
    if (other == self) return;
    u32 source = other->f0;
    const u32 source_end = other->f4;
    const u32 count = static_cast<u32>(static_cast<s32>(source_end - source) >> 2);
    const u32 room = static_cast<u32>(static_cast<s32>(self->f8 - self->f0[0u]) >> 2);
    u32 bytes;
    if (room < count) {
        bytes = count << 2;
        const Ptr<Object_08838DA8_1> block = func_08A5BC20(game, bytes, 4u);
        func_08C250A0(game, source, source_end, block);
        func_08C24F04(game, self->f0[0u], self->f0[1u]);
        const Ptr<Object_08838DA8_1> old = self->f0[0u];
        if (old != 0u) func_08A5BC54(game, old);
        self->f8 = block + bytes;
        self->f0[0u] = block;
    } else {
        const u32 size = static_cast<u32>(static_cast<s32>(self->f0[1u] - self->f0[0u]) >> 2);
        if (size >= count) {
            u32 destination = self->f0[0u];
            for (u32 index = 0u; static_cast<s32>(count) > 0 && index != count; ++index) {
                func_08A6A23C(game, destination, source);
                source += 4u;
                destination += 4u;
            }
            func_08C24F98(game, destination, self->f0[1u]);
        } else {
            u32 destination = self->f0[0u];
            if (static_cast<s32>(size) > 0) {
                for (u32 index = 0u; index != size; ++index) {
                    func_08A6A23C(game, destination, source);
                    source += 4u;
                    destination += 4u;
                }
                source = other->f0;
            }
            const u32 rest = (self->f0[1u] - self->f0[0u]) & ~3u;
            func_08C250A0(game, source + rest, other->f4, self->f0[1u]);
        }
        bytes = count << 2;
    }
    self->f0[1u] = self->f0[0u] + bytes;
}

GT_FUNCTION(0x08C258E4u, func_08C258E4, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C258F0u, func_08C258F0, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C258F8u, func_08C258F8, Word, (Game &game, Ptr<Object_0881C378> a0)) {
    const Ptr<Object_089BA6E8_2> value = a0->fC;
    if (value == 0u) return func_08A76A94(game);
    return value;
}

GT_FUNCTION(0x08C25914u, func_08C25914, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C25920u, func_08C25920, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C25928u, func_08C25928, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C25930u, func_08C25930, Word, (Game &game, Ptr<Object_08A93698> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A93654(game);
    return value;
}

GT_FUNCTION(0x08C2594Cu, func_08C2594C, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C25958u, func_08C25958, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25960u, func_08C25960, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C2596Cu, func_08C2596C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25974u, func_08C25974, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C25980u, func_08C25980, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25988u, func_08C25988, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C25994u, func_08C25994, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2599Cu, func_08C2599C, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C259A8u, func_08C259A8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C259B0u, func_08C259B0, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C259BCu, func_08C259BC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C259C4u, func_08C259C4, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C259D0u, func_08C259D0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C259D8u, func_08C259D8, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C259E4u, func_08C259E4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C259ECu, func_08C259EC, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C259F8u, func_08C259F8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25A00u, func_08C25A00, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C25A0Cu, func_08C25A0C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25A14u, func_08C25A14, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C25A20u, func_08C25A20, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25A28u, func_08C25A28, Word, (Game &)) {
    return 0x08C8F030u;
}

GT_FUNCTION(0x08C25A34u, func_08C25A34, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C25BFCu, func_08C25BFC, Void, (Game &game, u32 owner, Ptr<Object_08B5F174> node)) {
    if (node == 0u) return;
    Frame frame(game, 0x20u);
    do {
        (void)func_08C25BFC(game, owner, node->fC.f0);
        const Ptr<Object_08B5F174> left = node->f8.f0;
        (void)gt_core_holder_destroy(game, node + 0x14u);
        (void)func_08A69D68(game, node + 0x10u);
        func_08A5BC54(game, node);
        node = left;
    } while (node != 0u);
}

// func_08C25CCC(target, a1, a2, key): two holders on the frame are built from key (func_08A76ABC(&a, key), func_08A76ABC(&b, key + 4)); the target's virtual slot 5 runs with
// (a1, &a, &b) and the holders are destroyed (func_08A5B9EC(&b), func_08A5B9EC(&a)).
GT_FUNCTION(0x08C25CCCu, func_08C25CCC, Word, (Game &game, Ptr<Object_08C25A28> target, u32 second, u32, Ptr<Object_08C25CCC_3> key)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(4u);
    const u32 other = frame.at(0u);
    func_08A76ABC(game, first, pointer_cast<Object_08808608>(key));
    func_08A76ABC(game, other, address_of(key->f4));
    call_pointer(game, target->f14, {second, first, other});
    gt_core_holder_destroy(game, other);
    return gt_core_holder_destroy(game, first);
}

GT_FUNCTION(0x08C25D4Cu, func_08C25D4C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A84F28(game, frame.at(0u), a1);
    (void)func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08C26014u, func_08C26014, DoubleWord, (Game &game, Ptr<Object_08C26014> a0)) {
    Frame frame(game, 0x10u);
    u32 first = a0->f0;
    u32 second = a0->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C2618Cu, func_08C2618C, Word, (Game &game, Ptr<Object_08C25A28> self)) {
    self->f0 = 0x08CD4610u;
    return func_08A86D24(game, address_of(self->f0));
}

GT_FUNCTION(0x08C2619Cu, func_08C2619C, Void, (Game &game, Ptr<Object_08C25A28> self)) {
    self->f0 = 0x08CD4610u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A86D24u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C261D8u, func_08C261D8, Word, (Game &game, Ptr<Object_08808D54> target, u32 source, u32 extra)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08C25A28> object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A86BDC(game, address_of(object->f0), source);
    object->f0 = 0x08CD4080u;
    object->f14 = extra;
    put(game, frame.at(0u), object);
    (void)func_08A5D414(game, frame.at(4u), frame.at(0u));
    (void)func_08A7C5C8(game, target, frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x08C265FCu, func_08C265FC, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C265FC_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F054u + 4u);
    const u32 static_lo = word(game, 0x08C8F054u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C264F4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C26C88u, func_08C26C88, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C26C98u, func_08C26C98, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C26DDCu, func_08C26DDC, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C26DDC_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F064u + 4u);
    const u32 static_lo = word(game, 0x08C8F064u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C26CD4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C26E24u, func_08C26E24, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C26E34u, func_08C26E34, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C26F78u, func_08C26F78, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C26F78_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F06Cu + 4u);
    const u32 static_lo = word(game, 0x08C8F06Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C26E70(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C26FC0u, func_08C26FC0, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C26FD0u, func_08C26FD0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C27114u, func_08C27114, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C27114_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F074u + 4u);
    const u32 static_lo = word(game, 0x08C8F074u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C2700C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C2715Cu, func_08C2715C, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2716Cu, func_08C2716C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C272B0u, func_08C272B0, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C272B0_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F07Cu + 4u);
    const u32 static_lo = word(game, 0x08C8F07Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C271A8(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C272F8u, func_08C272F8, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C27308u, func_08C27308, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C2744Cu, func_08C2744C, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C2744C_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F084u + 4u);
    const u32 static_lo = word(game, 0x08C8F084u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C27344(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C27494u, func_08C27494, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C274A4u, func_08C274A4, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C275E8u, func_08C275E8, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C275E8_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F08Cu + 4u);
    const u32 static_lo = word(game, 0x08C8F08Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C274E0(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C27630u, func_08C27630, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C27640u, func_08C27640, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C27784u, func_08C27784, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C27784_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F094u + 4u);
    const u32 static_lo = word(game, 0x08C8F094u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C2767C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C277CCu, func_08C277CC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C277DCu, func_08C277DC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C27920u, func_08C27920, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C27920_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F09Cu + 4u);
    const u32 static_lo = word(game, 0x08C8F09Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C27818(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C27968u, func_08C27968, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C27978u, func_08C27978, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C27ABCu, func_08C27ABC, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C27ABC_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F0A4u + 4u);
    const u32 static_lo = word(game, 0x08C8F0A4u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C279B4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C27B04u, func_08C27B04, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C27B14u, func_08C27B14, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

// func_XXXXXXXX (pair call A: the pair at STATIC and the pair a2 points to are copied to the stack and CALLEE gets pointers to both.)
GT_FUNCTION(0x08C27C58u, func_08C27C58, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C27C58_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8F0ACu + 4u);
    const u32 static_lo = word(game, 0x08C8F0ACu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C27B50(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C27CA0u, func_08C27CA0, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C27CB0u, func_08C27CB0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C27CECu, func_08C27CEC, Word, (Game &)) {
    return 0x08C8F168u;
}

GT_FUNCTION(0x08C27CF8u, func_08C27CF8, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C27D00u, func_08C27D00, Word, (Game &)) {
    return 0u;
}

// func_08C1D198 with other constants:
GT_FUNCTION(0x08C27D08u, func_08C27D08, Word, (Game &game, Ptr<Object_08C27D08> a0)) {
    const Ptr<Object_08B5F174> first = word(game, a0 + 0x28u);
    const Ptr<Object_08B5F174> second = word(game, a0 + 0x24u);
    return first != second ? 1u : 0u;
}

// Replaces the child at self+0x24 with its successor, after registering a new entry and notifying the child.
GT_FUNCTION(0x08C27E30u, func_08C27E30, Word, (Game &game, Ptr<Object_08C27D08> self)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0x0Cu);
    const u32 argument_value = frame.at(4u);
    const u32 created = frame.at(8u);

    func_08A98C1C(game, holder, 2u);
    u32 value = word(game, holder);
    const Ptr<Object_08B5F174> child = word(game, self + 0x24u);
    const u32 map = Ptr<Object_08C27E30_value>(value)->f14;
    const Ptr<Object_08A695FC> entry = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(entry));
    entry->f0 = 0x08CB6B88u;
    func_08A6972C(game, address_of(entry->f14), child + 0x10u);
    put(game, frame.at(0u), entry);
    func_08A76AB4(game, created, frame.at(0u));
    if (map != created) gt_core_holder_reset(game, map, word(game, created));
    gt_core_holder_destroy(game, created);

    value = word(game, self + 0x24u);
    const Ptr<Object_08A5D460> target = Ptr<Object_08B5F174>(value)->f10.f4;
    if (target == 0u) gt_core_null_object_check(game);
    value = word(game, holder);
    const Ptr<Object_08C27E30_table> table = target->f0;
    const u32 source = Ptr<Object_08C27E30_value_v2>(value)->f14;
    const u32 method = table->f1C;
    func_08A76AA0(game, argument_value);
    call_address(game, method, {target, source + 4u, argument_value});
    gt_core_holder_destroy(game, argument_value);

    const Ptr<Object_08808608> slot = address_of(self->f4);
    if (slot != holder) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), word(game, holder));
    const Ptr<Object_08B5F174> next = func_08B5F16C(game, word(game, self + 0x24u));
    put(game, self + 0x24u, next);
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
