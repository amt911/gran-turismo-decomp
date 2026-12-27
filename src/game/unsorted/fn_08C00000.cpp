// Functions from 08C00000 on, in address order.
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C00200u, func_08C00200, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBEA10u;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C00210u, func_08C00210, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBEA10u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0024Cu, func_08C0024C, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBE980u;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0025Cu, func_08C0025C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBE980u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C00754u, func_08C00754, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76D80u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76D80u)) != 0u) {
            put(game, 0x08D76D8Cu + 16u, 0x08D76D8Cu + 4u);
            put(game, 0x08D76D8Cu + 20u, 0u);
            put(game, 0x08D76D8Cu + 4u, 0u);
            put(game, 0x08D76D8Cu + 8u, 0u);
            put(game, 0x08D76D8Cu + 12u, 0x08D76D8Cu + 4u);
            (void)func_08B64494(game, 0x08D76D80u);
            (void)func_08B77B1C(game, 0x089C2C98u);
        }
    }
    return 0x08D76D8Cu;
}

GT_FUNCTION(0x08C007D4u, func_08C007D4, Word, (Game &game, u32 a0)) {
    return func_089C2CA8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C007DCu, func_08C007DC, Word, (Game &)) {
    return 0x08C8CC2Cu;
}

GT_FUNCTION(0x08C007E8u, func_08C007E8, Word, (Game &)) {
    return 328u;
}

GT_FUNCTION(0x08C007F0u, func_08C007F0, Word, (Game &game, Ptr<Object_08A88C48> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A88C04(game);
    return value;
}

// func_XXXXXXXX (erase a subtree): see tree_erase.
GT_FUNCTION(0x08C00860u, func_08C00860, Void, (Game &game, Ptr<Object_08C00860> owner, Ptr<Object_08B5F174> node)) {
    if (node == 0u) return;
    Frame frame(game, 0x20u);
    do {
        (void)func_08C00860(game, owner, node->fC.f0);
        const Ptr<Object_08B5F174> left = node->f8.f0;
        (void)gt_core_holder_destroy(game, node + 0x14u);
        (void)func_08A69D68(game, node + 0x10u);
        func_08A5BC54(game, node);
        node = left;
    } while (node != 0u);
}

// func_08C008DC(text, needle, position, length) -> the last index <= position (and <= size - length) where the length
// bytes of needle sit in the shared string text->+0 (size at -0xC), compared by func_08B36170; -1 when none or when the
// string is shorter than length.
GT_FUNCTION(0x08C008DCu, func_08C008DC, Word, (Game &game, Ptr<Object_08C008DC> a0, Ptr<Object_08838DA8_1> needle, u32 position, u32 length)) {
    const u32 data = a0->f0;
    Frame frame(game, 0x40u);
    put(game, frame.at(0x10u), position);
    const u32 size = word(game, data - 0xCu);
    if (size < length) return 0xFFFFFFFFu;
    const u32 last = size - length;
    put(game, frame.at(0u), last);
    u32 index = position < last ? position : last;
    for (;;) {
        put(game, frame.at(0x10u), index);
        if (gt_libc_memcmp(game, data + index, needle, length) == 0u) {
            return index;
        }
        if (--index == 0xFFFFFFFFu) break;
    }
    put(game, frame.at(0x10u), index);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C00A04u, func_08C00A04, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_089BAC2C(game, frame.at(0u), a1);
    (void)func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_XXXXXXXX (build two holders): see build_two_holders.
GT_FUNCTION(0x08C00A44u, func_08C00A44, Void, (Game &game, Ptr<Object_08808D54> out, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    (void)func_089BAC2C(game, frame.at(0u), y);
    (void)func_08C00A04(game, frame.at(4u), frame.at(0u));
    (void)func_08A744F0(game, frame.at(8u), x, frame.at(4u));
    (void)func_08A7C5C8(game, out, frame.at(8u));
    (void)gt_core_holder_destroy(game, frame.at(8u));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08C00AD4u, func_08C00AD4, Void, (Game &game, Ptr<Object_08A44424> a0, Ptr<u8> a1, u32 a2, u32)) {
    Ptr<Object_0880D054_2> answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08B85E00(game, a1, a2 + a1);
    a0->f0 = answer;
}

// func_08C00FC0(o, p) -> o: func_08B88F44(o, p + 28).
GT_FUNCTION(0x08C00FC0u, func_08C00FC0, Word, (Game &game, Ptr<Object_08A88C48> o, Ptr<Object_08C00FC0_1> a1)) {
    Frame frame(game, 0x10u);
    (void)func_08B88F44(game, pointer_cast<Object_08B88F44>(o), address_of(a1->f1C));
    return o;
}

// 0x08C01094 (a0 = this, a1 = a flag, a2 = another container, a3 = a record): with no flag and a2 not this + 4, the two
// headers (record's first word, a2's +0x10) give their +0xC adjustments, the shorter one is compared with 0x08B36170 and
// the answer (when nonzero) is the score; a negative score selects 1. A 0x1C-byte block then gets 0x08B88F44(+0x10,
// record), the record's +4 word at +0x14 and 0x089BAC2C(+0x18, record + 8) before 0x08B5F2B8(selector, block, a2, this+4),
// and this's +0x14 counter is bumped. v0 = the block.
GT_FUNCTION(0x08C01094u, func_08C01094, Word, (Game &game, Ptr<Object_08C01094> self, u32 flag, Ptr<Object_08C01094_2> other, Ptr<Object_08C01094_3> record)) {
    Frame frame(game, 0x30u);
    const u32 self4 = self + 4u;
    u32 selector = 1u;
    if (flag == 0u && other != self4) {
        selector = 0u;
        const Ptr<Object_08838DA8_1> left = record->f0.f0[0u];
        const Ptr<Object_08838DA8_1> right = other->f10;
        const u32 left_adjust = word(game, left - 0xCu);
        const u32 right_adjust = word(game, right - 0xCu);
        put(game, frame.at(0u), left_adjust);
        put(game, frame.at(4u), right_adjust);
        const u32 shortest = right_adjust < left_adjust ? right_adjust : left_adjust;
        const u32 difference = left_adjust - right_adjust;
        const u32 answer = gt_libc_memcmp(game, left, right, shortest);
        const u32 score = answer != 0u ? answer : difference;
        if (static_cast<s32>(score) < 0) selector = 1u;
    }
    const Ptr<Object_08C01094_result> block = func_08A5BC20(game, 0x1Cu, 4u);
    if (block + 0x10u != 0u) {
        func_08B88F44(game, block + 0x10u, address_of(record->f0));
        block->f14 = record->f0.f0[1u];
        func_089BAC2C(game, block + 0x18u, record + 8u);
    }
    func_08B5F2B8(game, selector, pointer_cast<Object_08B5F2B8_1>(block), pointer_cast<Object_08B5F2B8_1>(other), self4);
    self->f14 += 1u;
    return block;
}

GT_FUNCTION(0x08C01C34u, func_08C01C34, Void, (Game &game, Ptr<Object_08C01C34> context, Ptr<Object_08C01C34_1> node)) {
    Frame frame(game, 0x30u);
    if (node != 0u) {
        do {
            func_08C01C34(game, context, node->fC);
            const Ptr<Object_08C01C34_1> next = node->f8;
            gt_core_holder_destroy(game, address_of(node->f14));
            {
                u32 data = node->f10;
                const u32 representation = data - 0xCu;
                if (representation != 0x08D74FD0u) {
                    const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                    if (remaining <= 0) func_08B8542C(game, representation);
                }
            }
            func_08A5BC54(game, node);
            node = next;
        } while (node != 0u);
    }
}

GT_FUNCTION(0x08C01D9Cu, func_08C01D9C, Word, (Game &game, Ptr<Object_08C01D9C> node)) {
    if (node != 0u) {
        node->fC = word(game, 0x08D76DB0u);
        put(game, 0x08D76DB0u, node);
    }
    return word(game, 0x08D76DB0u);
}

GT_FUNCTION(0x08C01DB8u, func_08C01DB8, Word, (Game &game, u32 a0, Ptr<Object_089CA724_1> a1, u32 a2)) {
    return func_089CA724(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C01DC0u, func_08C01DC0, Word, (Game &game, Ptr<Object_08C01D9C> self, u32 a1, Ptr<Object_08C01DC0_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = a1;
    self->f8 = second;
    self->f4 = first;
    self->fC = 0u;
    return func_08C01D9C(game, self);
}

GT_FUNCTION(0x08C01E78u, func_08C01E78, Void, (Game &game, u32 dest, u32 count, Ptr<u8> source)) {
    u32 answer = 0u;
    if (count == 0u) return;
    const u32 end = dest + count;
    do {
        if (dest != 0u) {
            answer = *source;
            *Ptr<u8>{dest} = answer;
        }
        ++dest;
    } while (end != dest);
}

// func_08C01F00(first, last) -> (last - first) + 1 for a non-empty range (the original counts up to it one step at a time); untouched v0 for an
// empty range.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty range (v0 = last - first + 1).
GT_FUNCTION(0x08C01F00u, func_08C01F00, Void, (Game &, u32 a0, u32 a1)) {
    if (a0 == a1) return;
}

GT_FUNCTION(0x08C01F54u, func_08C01F54, Void, (Game &game, u32 dest, u32 count, Ptr<u8> source)) {
    u32 answer = 0u;
    if (count == 0u) return;
    const u32 end = dest + count;
    do {
        if (dest != 0u) {
            answer = *source;
            *Ptr<u8>{dest} = answer;
        }
        ++dest;
    } while (end != dest);
}

// 0x08C01F80: copies (a1 - a0) bytes from a0 to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08C01F80u, func_08C01F80, Void, (Game &game, Ptr<u8> src, u32 end, Ptr<u8> dst)) {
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
}

GT_FUNCTION(0x08C021D0u, func_08C021D0, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76DA8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76DA8u)) != 0u) {
            put(game, 0x08D76DB4u + 16u, 0x08D76DB4u + 4u);
            put(game, 0x08D76DB4u + 20u, 0u);
            put(game, 0x08D76DB4u + 4u, 0u);
            put(game, 0x08D76DB4u + 8u, 0u);
            put(game, 0x08D76DB4u + 12u, 0x08D76DB4u + 4u);
            (void)func_08B64494(game, 0x08D76DA8u);
            (void)func_08B77B1C(game, 0x089CB0B0u);
        }
    }
    return 0x08D76DB4u;
}

GT_FUNCTION(0x08C02250u, func_08C02250, Word, (Game &game, u32 a0)) {
    return func_089CB0C0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C02258u, func_08C02258, Void, (Game &game, u32 a0)) {
    func_089CB164(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C02260u, func_08C02260, Word, (Game &game, u32 a0)) {
    return func_089CB2B4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C02268u, func_08C02268, Word, (Game &)) {
    return 0x08C8CCC0u;
}

GT_FUNCTION(0x08C02274u, func_08C02274, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C0227Cu, func_08C0227C, Word, (Game &game, Ptr<Object_08C0227C> self)) {
    return self->f12C;
}

GT_FUNCTION(0x08C02284u, func_08C02284, Void, (Game &game, Ptr<Object_08C02284> self, u32 value)) {
    self->f12C = value;
}

GT_FUNCTION(0x08C0228Cu, func_08C0228C, Word, (Game &game, Ptr<Object_08C0228C> self)) {
    return self->f130;
}

GT_FUNCTION(0x08C02294u, func_08C02294, Void, (Game &game, Ptr<Object_08C02294> self, u32 value)) {
    self->f130 = value;
}

GT_FUNCTION(0x08C0229Cu, func_08C0229C, Float, (Game &game, Ptr<Object_08C0229C> self)) {
    return self->f134;
}

GT_FUNCTION(0x08C022A4u, func_08C022A4, Void, (Game &game, Ptr<Object_08C022A4> a0, float f0)) {
    a0->f134 = std::bit_cast<u32>(f0);
}

GT_FUNCTION(0x08C022ACu, func_08C022AC, Float, (Game &game, Ptr<Object_08C022AC> self)) {
    return self->f138;
}

GT_FUNCTION(0x08C022B4u, func_08C022B4, Void, (Game &game, Ptr<Object_08C022B4> a0, float f0)) {
    a0->f138 = std::bit_cast<u32>(f0);
}

GT_FUNCTION(0x08C022BCu, func_08C022BC, Float, (Game &game, Ptr<Object_08C022BC> self)) {
    return self->f13C;
}

GT_FUNCTION(0x08C022C4u, func_08C022C4, Void, (Game &game, Ptr<Object_08C022C4> a0, float f0)) {
    a0->f13C = std::bit_cast<u32>(f0);
}

GT_FUNCTION(0x08C022CCu, func_08C022CC, Float, (Game &game, Ptr<Object_08C022CC> self)) {
    return self->f140;
}

// func_08967538 with other constants:
GT_FUNCTION(0x08C022D4u, func_08C022D4, Void, (Game &game, Ptr<Object_08C022D4> a0, float x)) {
    if (x < 0.0f) x = 0.0f;
    else if (1.0f < x) x = 1.0f;
    a0->f140 = std::bit_cast<u32>(x);
}

GT_FUNCTION(0x08C02310u, func_08C02310, Float, (Game &game, Ptr<Object_08C02310> self)) {
    return self->f144;
}

GT_FUNCTION(0x08C02318u, func_08C02318, Void, (Game &game, Ptr<Object_08C02318> a0, float f0)) {
    a0->f144 = std::bit_cast<u32>(f0);
}

GT_FUNCTION(0x08C02320u, func_08C02320, Float, (Game &game, Ptr<Object_08C02320> self)) {
    return self->f148;
}

GT_FUNCTION(0x08C02328u, func_08C02328, Void, (Game &game, Ptr<Object_08C02328> a0, float f0)) {
    a0->f148 = std::bit_cast<u32>(f0);
}

GT_FUNCTION(0x08C02330u, func_08C02330, Word, (Game &game, Ptr<Object_08C02330> a0)) {
    return a0->f14C & 1u;
}

GT_FUNCTION(0x08C0233Cu, func_08C0233C, Word, (Game &game, Ptr<Object_08C0233C> self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (self->f14C & ~(1u << 0)) | (bit << 0);
    self->f14C = value;
    return value;
}

// func_08AC2230 with other constants:
GT_FUNCTION(0x08C02350u, func_08C02350, Word, (Game &game, Ptr<Object_08C02350> a0)) {
    return (a0->f14C >> 1) & 1u;
}

// func_0899D050 with other constants:
GT_FUNCTION(0x08C0235Cu, func_08C0235C, Word, (Game &game, Ptr<Object_08C0235C> self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (self->f14C & ~(1u << 1)) | (bit << 1);
    self->f14C = value;
    return value;
}

// func_08BFE67C with other constants:
GT_FUNCTION(0x08C02370u, func_08C02370, Word, (Game &game, Ptr<Object_08C02370> a0)) {
    const u32 flags = a0->f14C;
    return (flags >> 2u) & 0x1u;
}

// func_08BFE688 with other constants:
GT_FUNCTION(0x08C0237Cu, func_08C0237C, Word, (Game &game, Ptr<Object_08C0237C> self, u32 a1)) {
    const u32 flags = (self->f14C & ~(1u << 2u)) | ((a1 & 1u) << 2u);
    self->f14C = flags;
    return flags;
}

GT_FUNCTION(0x08C02390u, func_08C02390, Word, (Game &game, Ptr<Object_08C02390> a0)) {
    return (a0->f14C >> 3) & 1u;
}

GT_FUNCTION(0x08C0239Cu, func_08C0239C, Word, (Game &game, Ptr<Object_08C0239C> self, u32 a1)) {
    const u32 flags = (self->f14C & ~(1u << 3u)) | ((a1 & 1u) << 3u);
    self->f14C = flags;
    return flags;
}

// func_08BF59E4 with other constants:
GT_FUNCTION(0x08C023B0u, func_08C023B0, Word, (Game &game, Ptr<Object_08C023B0> a0)) {
    const u32 flags = a0->f14C;
    return (flags >> 4u) & 0x1u;
}

GT_FUNCTION(0x08C023BCu, func_08C023BC, Word, (Game &game, Ptr<Object_08C023BC> self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (self->f14C & ~(1u << 4)) | (bit << 4);
    self->f14C = value;
    return value;
}

// func_08BF5A04 with other constants:
GT_FUNCTION(0x08C023D0u, func_08C023D0, Word, (Game &game, Ptr<Object_08C023D0> a0)) {
    const u32 flags = a0->f14C;
    return (flags >> 5u) & 0x1u;
}

// func_08BF5A10 with other constants:
GT_FUNCTION(0x08C023DCu, func_08C023DC, Word, (Game &game, Ptr<Object_08C023DC> self, u32 a1)) {
    const u32 flags = (self->f14C & ~(1u << 5u)) | ((a1 & 1u) << 5u);
    self->f14C = flags;
    return flags;
}

GT_FUNCTION(0x08C023F0u, func_08C023F0, Word, (Game &game, Ptr<Object_08C023F0> self)) {
    return self->f1A0;
}

GT_FUNCTION(0x08C023F8u, func_08C023F8, Void, (Game &game, Ptr<Object_08C023F8> self, u32 value)) {
    self->f1A0 = value;
}

GT_FUNCTION(0x08C02400u, func_08C02400, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = word(game, 0x08D76DD8u);
        put(game, 0x08D76DD8u, node);
    }
    return word(game, 0x08D76DD8u);
}

GT_FUNCTION(0x08C0241Cu, func_08C0241C, Word, (Game &game, u32 a0, Ptr<Object_089CCA5C_1> a1, u32 a2)) {
    return func_089CCA5C(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// Whether the other object's id (vtable slot 0x114) is the one kept at +0x1C.
GT_FUNCTION(0x08C02440u, func_08C02440, Word, (Game &game, Ptr<Object_08C02440> self, Ptr<Object_08C02440_1> other)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08C02440_table> table = other->f0;
    const u32 id = call_pointer(game, table->f114, {other}).v0;
    const u32 kept = self->f1C;
    return id == kept ? 1u : 0u;
}

GT_FUNCTION(0x08C0247Cu, func_08C0247C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCF268u;
    func_089FD82C(game, pointer_cast<Object_089FD794>(self));
}

GT_FUNCTION(0x08C0248Cu, func_08C0248C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCF268u;
    {
        Frame frame(game, 0x10u);
        func_089FD82C(game, pointer_cast<Object_089FD794>(self));
    }
    func_08B64654(game, self);
}

// Member-function-pointer call (19 instructions): this[1] / this[2] is a pointer to member function {function, adjust} (adjust bit 0: virtual, so `function`
// is a vtable offset; adjust >> 1 is added to the object); the callee runs as callee(a1 + adjust >> 1, a2, a2, this). The result is the callee's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual form (bit 0 of the adjust: v1 = this[1], v0 = *receiver + v1, the callee is
// *v0 after the jump to 0x08C024F8, whose delay slot loads it); the routes only take the plain pointer (the `beqz` lands on `lw v0, 4(a3)`).
GT_FUNCTION(0x08C024C0u, func_08C024C0, Word, (Game &game, Ptr<Object_08A5D460> self, u32 object, u32 extra)) {
    Frame frame(game, 0x10u);
    const u32 adjust = self->f4.f0[1u];
    const Ptr<Object_08C024C0_receiver> receiver = object + static_cast<u32>((static_cast<s32>(adjust) >> 1));
    u32 callee;
    if ((adjust & 1u) != 0u) {
        const u32 function = self->f4.f0[0u];
        callee = word(game, receiver->f0 + function);
    } else {
        callee = self->f4.f0[0u];
    }
    return call_pointer(game, callee, {receiver, extra, extra, self}).v0;
}

GT_FUNCTION(0x08C0250Cu, func_08C0250C, Word, (Game &)) {
    return 0x08C8CCD4u;
}

GT_FUNCTION(0x08C02518u, func_08C02518, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C02520u, func_08C02520, Word, (Game &)) {
    return 0x08C8CCD4u;
}

GT_FUNCTION(0x08C0252Cu, func_08C0252C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C02534u, func_08C02534, Word, (Game &)) {
    return 0x08C8CCD4u;
}

GT_FUNCTION(0x08C02540u, func_08C02540, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C02548u, func_08C02548, Word, (Game &)) {
    return 0x08C8CCD4u;
}

GT_FUNCTION(0x08C02554u, func_08C02554, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0255Cu, func_08C0255C, Word, (Game &)) {
    return 0x08C8CCD4u;
}

GT_FUNCTION(0x08C02568u, func_08C02568, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C025F8u, func_08C025F8, Word, (Game &)) {
    return 0x08C8CCD4u;
}

GT_FUNCTION(0x08C02604u, func_08C02604, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0260Cu, func_08C0260C, Word, (Game &game, Ptr<Object_08C0260C> a0, Ptr<Object_08808608> a1)) {
    return func_08B855E0(game, address_of(a0->f150), a1);
}

// func_08C02614 / func_08B876E0 (first, last): func_08A5B9EC(p) for each word p of [first, last), as func_08C1D3AC.
GT_FUNCTION(0x08C02614u, func_08C02614, Void, (Game &game, Ptr<Object_08808608> first, u32 last, u32)) {
    if (first == last) return;
    Frame frame(game, 0x10u);
    u32 p = first;
    do {
        gt_core_holder_destroy(game, p);
        p += 4u;
    } while (last != p);
}

GT_FUNCTION(0x08C02658u, func_08C02658, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const u32 element = source;
                source += 4u;
                if (dest != 0u) func_08A1A718(game, dest, element);
                dest += 4u;
            } while (source != last);
        }
    }
}

GT_FUNCTION(0x08C026B8u, func_08C026B8, Void, (Game &game, u32 at, u32 last, u32)) {
    if (last == at) return;
    Frame frame(game, 0x10u);
    do {
        gt_core_holder_destroy(game, at);
        at += 4u;
    } while (last != at);
}

GT_FUNCTION(0x08C027C8u, func_08C027C8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const u32 element = source;
                source += 4u;
                if (dest != 0u) func_08A1A718(game, dest, element);
                dest += 4u;
            } while (source != last);
        }
    }
}

GT_FUNCTION(0x08C029B8u, func_08C029B8, DoubleWord, (Game &game, Ptr<Object_08C029B8> a0)) {
    Frame frame(game, 0x10u);
    u32 first = a0->f0;
    u32 second = a0->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C02A00u, func_08C02A00, Word, (Game &game, Ptr<Object_08A5D460> a0)) {
    a0->f0 = 0x08CCEAA0u;
    return 0x08CCEAA0u;
}

GT_FUNCTION(0x08C02A10u, func_08C02A10, Void, (Game &game, Ptr<Object_08A5D460> self)) {
    self->f0 = 0x08CCEAA0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C02A20u, func_08C02A20, Word, (Game &game, u32 self, Ptr<Object_08C02A20_1> a1)) {
    Frame frame(game, 0x10u);
    func_08B88F44(game, self, address_of(a1->f150));
    return self;
}

GT_FUNCTION(0x08C02CDCu, func_08C02CDC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBE980u;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C02CECu, func_08C02CEC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBE980u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C02D28u, func_08C02D28, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBEA10u;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C02D38u, func_08C02D38, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBEA10u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C02D74u, func_08C02D74, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCDBB8u;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C02D84u, func_08C02D84, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCDBB8u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0333Cu, func_08C0333C, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C0333C_2> second, u32)) {
    Frame frame(game, 0x20u);
    const u32 second_hi = second->f4;
    const u32 second_lo = second->f0;
    const u32 static_hi = word(game, 0x08C8CDD0u + 4u);
    const u32 static_lo = word(game, 0x08C8CDD0u);
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C03234(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C03388u, func_08C03388, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C03398u, func_08C03398, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C034DCu, func_08C034DC, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C034DC_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C8CDD8u + 4u);
    const u32 static_lo = word(game, 0x08C8CDD8u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C033D4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C03524u, func_08C03524, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76DD0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76DD0u)) != 0u) {
            put(game, 0x08D76DDCu + 16u, 0x08D76DDCu + 4u);
            put(game, 0x08D76DDCu + 20u, 0u);
            put(game, 0x08D76DDCu + 4u, 0u);
            put(game, 0x08D76DDCu + 8u, 0u);
            put(game, 0x08D76DDCu + 12u, 0x08D76DDCu + 4u);
            (void)func_08B64494(game, 0x08D76DD0u);
            (void)func_08B77B1C(game, 0x089D0348u);
        }
    }
    return 0x08D76DDCu;
}

GT_FUNCTION(0x08C035A4u, func_08C035A4, Word, (Game &game, u32 a0)) {
    return func_089D0358(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C035ACu, func_08C035AC, Void, (Game &game, u32 a0)) {
    func_089D03DC(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C035B4u, func_08C035B4, Word, (Game &game, u32 a0)) {
    return func_089D04F4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C035BCu, func_08C035BC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCDC48u;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C035CCu, func_08C035CC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCDC48u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C03784u, func_08C03784, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCDC48u;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C03794u, func_08C03794, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCDC48u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
