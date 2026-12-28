// Functions from 08BB0000 on, in address order.
#include "gt/types/088B.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BB0AC0u, func_08BB0AC0, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC3030u;
    return 0x08CC3030u;
}

GT_FUNCTION(0x08BB0AD0u, func_08BB0AD0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC3030u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB0AE0u, func_08BB0AE0, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC3030u;
    return 0x08CC3030u;
}

GT_FUNCTION(0x08BB0AF0u, func_08BB0AF0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC3030u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB0B00u, func_08BB0B00, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC3030u;
    return 0x08CC3030u;
}

GT_FUNCTION(0x08BB0B10u, func_08BB0B10, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC3030u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB0B20u, func_08BB0B20, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC3030u;
    return 0x08CC3030u;
}

GT_FUNCTION(0x08BB0B30u, func_08BB0B30, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC3030u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB0B40u, func_08BB0B40, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC3030u;
    return 0x08CC3030u;
}

GT_FUNCTION(0x08BB0B50u, func_08BB0B50, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC3030u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB0B60u, func_08BB0B60, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC3030u;
    return 0x08CC3030u;
}

GT_FUNCTION(0x08BB0B70u, func_08BB0B70, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC3030u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB0B80u, func_08BB0B80, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC3030u;
    return 0x08CC3030u;
}

GT_FUNCTION(0x08BB0B90u, func_08BB0B90, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC3030u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB0BA0u, func_08BB0BA0, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC3030u;
    return 0x08CC3030u;
}

GT_FUNCTION(0x08BB0BB0u, func_08BB0BB0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC3030u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB0BC0u, func_08BB0BC0, Word, (Game &game, Ptr<Object_088B26BC> a0)) {
    a0->f0 = 0x08CC3138u;
    return 0x08CC3138u;
}

GT_FUNCTION(0x08BB0BD0u, func_08BB0BD0, Void, (Game &game, Ptr<Object_088B26BC> self)) {
    self->f0 = 0x08CC3138u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB0BE0u, func_08BB0BE0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB0BE8u, func_08BB0BE8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB0BF0u, func_08BB0BF0, Void, (Game &)) {
}

GT_FUNCTION(0x08BB0BF8u, func_08BB0BF8, Void, (Game &)) {
}

GT_FUNCTION(0x08BB0C00u, func_08BB0C00, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB0C08u, func_08BB0C08, Word, (Game &game, Ptr<Object_088B31D0> a0)) {
    a0->f0 = 0x08CC31A0u;
    return 0x08CC31A0u;
}

GT_FUNCTION(0x08BB0C18u, func_08BB0C18, Void, (Game &game, Ptr<Object_088B31D0> self)) {
    self->f0 = 0x08CC31A0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB0C28u, func_08BB0C28, Word, (Game &game, Ptr<Object_088984E4> a0)) {
    u32 made = 0u;
    {
        Frame frame(game, 0x10u);
        made = func_088B16D4(game, a0);
    }
    return func_088B18A8(game, made);
}

GT_FUNCTION(0x08BB0C48u, func_08BB0C48, Word, (Game &game)) {
    return func_088B18B8(game);
}

GT_FUNCTION(0x08BB0C50u, func_08BB0C50, Void, (Game &game, u32)) {
    func_088B1930(game);
}

// func_08BB0C58 / func_08BB0C78(first, last, value): every word of [first, last) = *value.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): an empty range (returns at once; the load of *value in the delay slot has no effect).
GT_FUNCTION(0x08BB0C58u, func_08BB0C58, Void, (Game &game, Ptr<u32> p, Ptr<Object_08BB0C58_1> last, Ptr<Object_08BB0C58_2> a2)) {
    if (p == last) return;
    const u32 value = a2->f0;
    do {
        *p = value;
        ++p;
    } while (p != last);
}

GT_FUNCTION(0x08BB0C78u, func_08BB0C78, Void, (Game &game, Ptr<u32> p, u32 last, Ptr<Object_08BB0C78_2> a2)) {
    if (p == last) return;
    const u32 value = a2->f0;
    do {
        *p = value;
        ++p;
    } while (p != last);
}

// 0x08BB0D40 (a0 = first, a1 = end, a2 = descriptor: function at +0, stride at +4): for each 0x400-byte block from
// a0 to a1 the descriptor's function is called with (block + stride/2), or with the target
// [word(argument) + function] when the stride's low bit is set. v0 = the function, v1 = the stride.
GT_FUNCTION(0x08BB0D40u, func_08BB0D40, DoubleWord, (Game &game, Ptr<Object_088B4740> begin, Ptr<Object_088B4740> end, Ptr<Object_08BB0D40_2> descriptor)) {
    Frame frame(game, 0x40u);
    const u32 function = descriptor->f0;
    const u32 stride = descriptor->f4;
    if (begin == end) {
        return pair(function, stride);
    }
    const u32 half = static_cast<u32>(static_cast<s32>(stride) >> 1);
    const bool indirect = (stride & 1u) != 0u;
    Ptr<Object_088B4740> source = begin;
    Ptr<Object_08BB0D40_object> object = begin + half;
    do {
        u32 target = function;
        if (indirect) target = word(game, object->f0 + function);
        ++source;
        call_pointer(game, target, {object});
        ++object;
    } while (end != source);
    return pair(function, stride);
}

GT_FUNCTION(0x08BB0E20u, func_08BB0E20, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    (void)func_088BA424(game, self, pointer_cast<Object_088BA424_1>(a1), 1u);
}

// func_XXXXXXXX (call with a constant): see call_with_constant.
GT_FUNCTION(0x08BB0E4Cu, func_08BB0E4C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    (void)func_088BA424(game, self, a1, 8u);
}

GT_FUNCTION(0x08BB0E78u, func_08BB0E78, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    (void)func_088BA424(game, self, pointer_cast<Object_088BA424_1>(a1), 1u);
    return self;
}

GT_FUNCTION(0x08BB0EA4u, func_08BB0EA4, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    func_088BA534(game, self, a1, 1u);
}

GT_FUNCTION(0x08BB0ED0u, func_08BB0ED0, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    func_088BA534(game, self, a1, 8u);
}

GT_FUNCTION(0x08BB0EFCu, func_08BB0EFC, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    func_088BA534(game, self, a1, 1u);
    return self;
}

GT_FUNCTION(0x08BB1304u, func_08BB1304, Void, (Game &, u32 cursor, Ptr<u8> last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BB1314u, func_08BB1314, Void, (Game &, u32 cursor, Ptr<Object_08BB1314_1> last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BB153Cu, func_08BB153C, Void, (Game &game, u32 a0)) {
    func_088B230C(game, a0 + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BB15DCu, func_08BB15DC, Word, (Game &game, u32 a0)) {
    return func_088B32FC(game, a0 + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BB15E4u, func_08BB15E4, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    (void)func_088BA424(game, self, a1, 4u);
}

// func_XXXXXXXX (call with a constant): func_088BA424(this, a1, CONSTANT); v0 = this.
GT_FUNCTION(0x08BB1610u, func_08BB1610, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    (void)func_088BA424(game, self, pointer_cast<Object_088BA424_1>(a1), 1u);
    return self;
}

GT_FUNCTION(0x08BB163Cu, func_08BB163C, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    (void)func_088BA424(game, self, pointer_cast<Object_088BA424_1>(a1), 1u);
}

GT_FUNCTION(0x08BB1668u, func_08BB1668, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    func_088BA534(game, self, a1, 4u);
}

GT_FUNCTION(0x08BB1694u, func_08BB1694, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    func_088BA534(game, self, a1, 1u);
    return self;
}

GT_FUNCTION(0x08BB16C0u, func_08BB16C0, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    func_088BA534(game, self, a1, 1u);
}

GT_FUNCTION(0x08BB1710u, func_08BB1710, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC3240u;
    return 0x08CC3240u;
}

GT_FUNCTION(0x08BB1720u, func_08BB1720, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC3240u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB1730u, func_08BB1730, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB1738u, func_08BB1738, Void, (Game &)) {
}

GT_FUNCTION(0x08BB1740u, func_08BB1740, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB1748u, func_08BB1748, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB1750u, func_08BB1750, Float, (Game &)) {
    return 0.0f;
}

// func_08A06EAC with other constants:
GT_FUNCTION(0x08BB1758u, func_08BB1758, Word, (Game &game, Ptr<Object_08BB1758> a0)) {
    const Ptr<Object_08BB1758_vtable> vtable = a0->f0;
    const u32 method = vtable->f20;
    low_word_before(game, method);
    return call_pointer(game, method, {a0, 0u}).v0;
}

GT_FUNCTION(0x08BB176Cu, func_08BB176C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB1774u, func_08BB1774, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB177Cu, func_08BB177C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB1784u, func_08BB1784, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB178Cu, func_08BB178C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB1794u, func_08BB1794, Void, (Game &)) {
}

GT_FUNCTION(0x08BB179Cu, func_08BB179C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB17A4u, func_08BB17A4, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB17ACu, func_08BB17AC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC3200u;
    return 0x08CC3200u;
}

GT_FUNCTION(0x08BB17BCu, func_08BB17BC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC3200u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BB17CCu, func_08BB17CC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BB17D4u, func_08BB17D4, Void, (Game &)) {
}

GT_FUNCTION(0x08BB17DCu, func_08BB17DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB17E4u, func_08BB17E4, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB17ECu, func_08BB17EC, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB17F4u, func_08BB17F4, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB17FCu, func_08BB17FC, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB1804u, func_08BB1804, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB180Cu, func_08BB180C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB1814u, func_08BB1814, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    (void)func_088BA424(game, self, pointer_cast<Object_088BA424_1>(a1), 180u);
    return self;
}

GT_FUNCTION(0x08BB1840u, func_08BB1840, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    (void)func_088BA424(game, self, pointer_cast<Object_088BA424_1>(a1), 200u);
    return self;
}

// func_XXXXXXXX (call with a constant): worker(this, a1, CONSTANT); v0 = this.
GT_FUNCTION(0x08BB186Cu, func_08BB186C, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    (void)func_088BA424(game, self, pointer_cast<Object_088BA424_1>(a1), 168u);
    return self;
}

GT_FUNCTION(0x08BB1898u, func_08BB1898, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    func_088BA534(game, self, a1, 0xB4u);
    return self;
}

GT_FUNCTION(0x08BB18C4u, func_08BB18C4, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    func_088BA534(game, self, a1, 0xC8u);
    return self;
}

GT_FUNCTION(0x08BB18F0u, func_08BB18F0, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> a1)) {
    Frame frame(game, 0x10u);
    func_088BA534(game, self, a1, 0xA8u);
    return self;
}

GT_FUNCTION(0x08BB1B08u, func_08BB1B08, Void, (Game &)) {
}

GT_FUNCTION(0x08BB1B10u, func_08BB1B10, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BB1B20u, func_08BB1B20, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BB1B30u, func_08BB1B30, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// Whether the count at +0x10 is below the argument.
GT_FUNCTION(0x08BB1B40u, func_08BB1B40, Word, (Game &game, Ptr<Object_08BB1B40> a0, u32 a1)) {
    return a0->f10 < a1 ? 1u : 0u;
}

GT_FUNCTION(0x08BB1B4Cu, func_08BB1B4C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// func_08BB1B5C(first, last, dest) -> dest after: *dest++ = *first++ for each word of [first, last), a null dest only advancing.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty range (the copy loop, null dest included).
GT_FUNCTION(0x08BB1B5Cu, func_08BB1B5C, Word, (Game &game, Ptr<u32> source, u32 last, Ptr<u32> destination)) {
    if (source != last) {
        do {
            if (destination != 0u) *destination = *source;
            ++source;
            ++destination;
        } while (last != source);
    }
    return destination;
}

GT_FUNCTION(0x08BB1B8Cu, func_08BB1B8C, Void, (Game &, Ptr<Object_08BB1B8C> cursor, u32 last)) {
    while (cursor != last) ++cursor;
}

// 0x08BB1B9C: copies the (a2 - a1) & ~3 bytes of the buffer tail: calls 0x08B79BAC(a1, a2, n), then 0x08BB1B8C(n + a1, *(a0+4), sp)
// and *(a0+4) -= the byte count; v0 = a1.
GT_FUNCTION(0x08BB1B9Cu, func_08BB1B9C, Word, (Game &game, Ptr<Object_08BB1B9C> self, Ptr<u8> a1, Ptr<u8> a2)) {
    Frame frame(game, 0x30u);
    const u32 count = (a2 - a1) & ~3u;
    const u32 n = self->f4 - a2;
    gt_libc_memmove(game, a1, a2, n);
    const u32 remaining = self->f4;
    func_08BB1B8C(game, n + a1, remaining);
    self->f4 -= count;
    return a1;
}

GT_FUNCTION(0x08BB1C1Cu, func_08BB1C1C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// 0x08BB1C2C: the same as 0x08BB1B9C with 0x08BB1C1C as its second callee.
GT_FUNCTION(0x08BB1C2Cu, func_08BB1C2C, Word, (Game &game, Ptr<Object_08BB1C2C> self, Ptr<u8> a1, Ptr<u8> a2)) {
    Frame frame(game, 0x30u);
    const u32 count = (a2 - a1) & ~3u;
    const u32 n = self->f4 - a2;
    gt_libc_memmove(game, a1, a2, n);
    const u32 remaining = self->f4;
    func_08BB1C1C(game, n + a1, remaining);
    self->f4 -= count;
    return a1;
}

// func_08BB1D0C(begin, end, key, compare): the upper bound of *key in the sorted words [begin, end): while the length is positive, half = length / 2 and
// compare(begin[half], *key) decides (non-zero: begin = &begin[half] + 4 and the length drops by half + 1, else the length is half). v0 = begin.
// Branches: both outcomes of every test occur in the compared cases.
GT_FUNCTION(0x08BB1D0Cu, func_08BB1D0C, Word, (Game &game, Ptr<u32> begin, u32 a1_given, Ptr<Object_08BB1D0C_2> key, u32 compare)) {
    s32 length = static_cast<s32>(a1_given - begin) >> 2;
    Frame frame(game, 0x20u);
    while (length > 0) {
        const s32 half = length >> 1;
        const u32 middle = begin + (static_cast<u32>(half) << 2);
        const u32 a1 = key->f0;
        const u32 answer = call_address(game, compare, {word(game, middle), a1}).v0;
        if (answer != 0u) {
            begin = middle + 4u;
            length = length - half - 1;
        } else {
            length = half;
        }
    }
    return begin;
}

// func_08BB2620(first, last, dest) -> dest after: *dest++ = *first++ for each pointer of [first, last) (a null dest only advancing); each non-null
// pointer's count (word +16) is incremented.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty range (the copy loop, null dest and null elements included).
GT_FUNCTION(0x08BB2620u, func_08BB2620, Word, (Game &game, Ptr<Object_08BB2620> source, Ptr<Object_08BB24B0_1> last, Ptr<u32> destination)) {
    if (source != last) {
        do {
            const Ptr<Object_08BB2620> at = source;
            ++source;
            if (destination != 0u) {
                const Ptr<Object_08BB2620_object> object = at->f0;
                *destination = object;
                if (object != 0u) object->f10 += 1u;
            }
            ++destination;
        } while (source != last);
    }
    return destination;
}

// 0x08BB2B00 (a0 = holder with the slot array end at +4, a1 = the slot array to store, a2 = the source array): the
// assign-and-release pair for `count = (word(a0+4) - a2) / 4` entries. For each entry: the new node's use count (+0x10)
// goes up, the slot takes it, and when the old node's count reaches 0 it is destroyed - its word at +0xC unlinked from
// the list at +0xC (count +0x1C going down), the word at +0xC cleared, 0x08BB1FF0(node), then the two holder objects of
// the block 0x08BB1F48() (+0x34 rebuilt through 0x08BB1D0C(object, +0x28, sp+4, 0x08BB1B40) with the wanted type 4 and
// then 0x14) are unlinked and the node released. Then 0x08BB24B0(a1, word(a0+4), sp) and word(a0+4) -= (a2 - a1) & ~3;
// v0 = a1.
GT_FUNCTION(0x08BB2B00u, func_08BB2B00, Void, (Game &game, Ptr<Object_08BB2B00> self, Ptr<u32> current, Ptr<u32> source)) {
    Frame frame(game, 0x50u);
    const s32 count = signed_of(self->f4 - source) >> 2;
    put(game, frame.at(0x10u), source);
    put(game, frame.at(0x14u), self + 4u);
    Ptr<u32> slot = current;
    if (count > 0) {
        Ptr<u32> from = source;
        s32 index = 0;
        do {
            const Ptr<Object_08BB2B00_node> node = *from;
            if (node != 0u) node->f10 += 1u;
            const Ptr<Object_08BB2660_head> previous = *slot;
            *slot = node;
            if (previous != 0u) {
                const u32 uses = previous->f10 - 1u;
                previous->f10 = uses;
                if (uses == 0u) {
                    const Ptr<Object_08BB2660_head> list = previous->fC;
                    Ptr<Object_08BB3B64> holder = func_08BB1F48(game);
                    put(game, frame.at(4u), 4u);
                    Ptr<Object_08BB2660_entry> object = holder->f34;
                    if (object == 0u || object->f10 != 4u) {
                        const Ptr<Object_08BB2B00_owner> owner = pointer_cast<Object_08BB2B00_owner>(holder->f24.f0);
                        object = Ptr<Object_08BB2B00_given>(func_08BB1D0C(game, pointer_cast<u32>(owner), holder->f24.f4, frame.at(4u), 0x08BB1B40u))->f0;
                        holder->f34 = object;  // the new object is what the list update below works on
                    }
                    if (list != 0u) {
                        const Ptr<Object_08BB2660_head> next = object->fC;
                        object->f1C -= 1u;
                        list->f0 = next;
                        object->fC = list;
                    }
                    previous->fC = 0u;
                    func_08BB1FF0(game, pointer_cast<Object_08BB1FF0>(previous));
                    holder = func_08BB1F48(game);
                    put(game, frame.at(4u), 0x14u);
                    object = holder->f34;
                    if (object == 0u || object->f10 != 0x14u) {
                        const Ptr<Object_08BB2B00_owner> owner = pointer_cast<Object_08BB2B00_owner>(holder->f24.f0);
                        object = Ptr<Object_08BB2B00_given_v2>(func_08BB1D0C(game, pointer_cast<u32>(owner), holder->f24.f4, frame.at(4u), 0x08BB1B40u))->f0;
                        holder->f34 = object;  // the new object is what the list update below works on
                    }
                    if (previous != 0u) {
                        const Ptr<Object_08BB2660_head> next = object->fC;
                        object->f1C -= 1u;
                        previous->f0 = next;
                        object->fC = previous;
                    }
                }
            }
            ++index;
            ++from;
            ++slot;
        } while (count != index);
    }
    func_08BB24B0(game, slot, word(game, word(game, frame.at(0x14u))));  // a0 = s2, advanced once per entry
    self->f4 -= ((word(game, frame.at(0x10u)) - current) & ~3u);
}

// Returns a block to the free list of a heap, merging it with its neighbours.
GT_FUNCTION(0x08BB3490u, func_08BB3490, Void, (Game &game, Ptr<Object_08BB3490> handle)) {
    Frame frame(game, 0x20u);
    func_08BB1B30(game, handle->f0, handle->f4);
    u32 block = handle->f0;
    if (block == 0u) {
        return;
    }
    if (u8_at(game, 0x08D75F50u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D75F50u)) != 0u) {
        put(game, 0x08D75F74u, 0x1001u);
        put(game, 0x08D75F68u, 0x08D75F68u);
        put(game, 0x08D75F6Cu, 0u);
        put(game, 0x08D75F60u, 0u);
        put(game, 0x08D75F64u, 0u);
        put(game, 0x08D75F70u, 0x08D75F68u);
        put(game, 0x08D75F78u, 0u);
        put(game, 0x08D75F7Cu, 0u);
        put(game, 0x08D75F80u, 0u);
        put(game, 0x08D75F5Cu, 0u);
        func_08B64494(game, 0x08D75F50u);
        func_08B77B1C(game, 0x088B8234u);
    }
    Ptr<Object_08BB3490_after> previous = word(game, 0x08D75F70u);
    block -= 8u;
    for (;;) {
        const Ptr<Object_08BB3490_after> next = previous->f0;
        if (previous < block && block < next) break;
        if (previous >= next && (previous < block || block < next)) break;
        previous = next;
    }
    const u32 total = word(game, 0x08D75F7Cu);
    put(game, 0x08D75F7Cu, total - Ptr<Object_08BB3490_after>(block)->f4);
    const u32 size = Ptr<Object_08BB3490_after>(block)->f4;
    const Ptr<Object_08BB3490_after> next = previous->f0;
    if (block + (size << 3) == next) {
        const u32 next_size = next->f4;
        const Ptr<Object_08BB3490_after> after = next->f0;
        Ptr<Object_08BB3490_after>(block)->f4 = size + next_size;
        Ptr<Object_08BB3490_after>(block)->f0 = after;
    } else {
        Ptr<Object_08BB3490_after>(block)->f0 = next;
    }
    const u32 previous_size = previous->f4;
    if (block == previous + (previous_size << 3)) {
        const u32 block_size = Ptr<Object_08BB3490_after>(block)->f4;
        const Ptr<Object_08BB3490_after> after = Ptr<Object_08BB3490_after>(block)->f0;
        previous->f4 = previous_size + block_size;
        previous->f0 = after;
    } else {
        previous->f0 = block;
    }
    put(game, 0x08D75F70u, previous);
}

} // namespace gt::game
