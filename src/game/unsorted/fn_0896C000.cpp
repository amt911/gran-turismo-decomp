// Functions from 0896C000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0896C068u, func_0896C068, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BE9C08(game);
    }
    func_0896BF44(game, object);
}

// As 0896457C for the object at self + 0x24, with 0x08A76AAC(slot, 0x08CF6ED8) first (slot = sp + 0).
GT_FUNCTION(0x0896D65Cu, func_0896D65C, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    const u32 self = a0 + 0x24u;
    const u32 slot = frame.at(0u);
    func_08A76AAC(game, slot, 0x08CF6ED8u);
    if (self != slot) gt_core_holder_reset(game, self, word(game, slot));
    gt_core_holder_destroy(game, slot);
}

// func_0896D6A4(this, x): the member +0xA0 reset (func_0897D9C0 from kLookupTable), func_0896D65C(+0xD0,
// x, this) when set, then func_089BA68C(this, x).
GT_FUNCTION(0x0896D6A4u, func_0896D6A4, Void, (Game &game, u32 self, u32 x)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_0897D9C0(game, frame.at(0u), kLookupTable);
    if (self + 0xA0u != frame.at(0u)) (void)gt_core_holder_reset(game, self + 0xA0u, word(game, frame.at(0u)));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    if (const u32 object = word(game, self + 0xD0u); object != 0u) (void)func_0896D65C(game, object);
    func_089BA68C(game, self);
}

// func_08C723C0 with other constants:
GT_FUNCTION(0x0896D98Cu, func_0896D98C, Word, (Game &game, u32 a0)) {
    return func_0896D850(game, a0, 0x0u);
}

// Holders from members (holder_from_member): func_0896DBC4 (+0x90 of func_08969244's object).
GT_FUNCTION(0x0896DBC4u, func_0896DBC4, Void, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08969244(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    put(game, frame.at(4u), word(game, object + 144u));
    (void)func_08A76AAC(game, frame.at(8u), frame.at(4u));
    if (out != frame.at(8u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(8u)));
    (void)gt_core_holder_destroy(game, frame.at(8u));
    gt_core_holder_destroy(game, frame.at(0u));
}

//REG HOT116(0x08892C28u, func_08892C28, Word);
// func_0896E9F4(self, other): the copy-assignment self = other after func_089BD1E0(self). Nothing more when other is 0. Copies
// the 16 bytes at +0x70 (unless same), runs func_089B8BA0(self + 0x84), then for every node of other's chain (+0x90, next at +0x54)
// func_08A77444(frame, node), func_08A0FD80(frame +4, frame) and func_089B8C6C(self + 0x84, frame word +4, self->+0x90),
// destroying both frame objects; the ten floats at +0xA4..+0xC8; func_08B855E0(self + 0xCC, other + 0xCC); the bit fields of
// the word at +0xE0 one at a time (bits 0-14, 16, 17, 18-20, 21-22, 23, 24, 25) and of +0xE4 (bits 0-1 copied, bit 2 set, bits
// 3-4 cleared); when bit 17 is set and other has a block at +0xD0 it is copied to self's (created by func_08968FE4 when
// missing; func_08A5BAD8 for the value object at +0x24); the floats +0xD4..+0xDC; func_0896890C(self); finally the 0x32 bytes at
// the +0x80 blocks when both exist.
GT_FUNCTION(0x0896E9F4u, func_0896E9F4, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x30u);
    func_089BD1E0(game, self, other);
    if (other == 0u) return;
    const auto insert = [](u32 destination, u32 source, unsigned position, unsigned size) {
        const u32 mask = ((1u << size) - 1u) << position;
        return (destination & ~mask) | ((source << position) & mask);
    };
    const auto extract = [](u32 source, unsigned position, unsigned size) { return (source >> position) & ((1u << size) - 1u); };
    const u32 inner = self + 0x70u;
    const u32 other_inner = other + 0x70u;
    if (inner != other_inner) {
        const u32 a = word(game, other_inner + 0xCu);
        const u32 b = word(game, other + 0x70u);
        const u32 c = word(game, other_inner + 4u);
        const u32 d = word(game, other_inner + 8u);
        put(game, inner + 0xCu, a);
        put(game, self + 0x70u, b);
        put(game, inner + 4u, c);
        put(game, inner + 8u, d);
    }
    const u32 list = self + 0x84u;
    func_089B8BA0(game, list);
    u32 node = word(game, other + 0x90u);
    const u32 extra = word(game, list + 0xCu);
    while (node != 0u) {
        func_08A77444(game, frame.at(0u), node);
        func_08A0FD80(game, frame.at(4u), frame.at(0u));
        gt_core_holder_destroy(game, frame.at(0u));
        func_089B8C6C(game, list, word(game, frame.at(4u)), extra);
        gt_core_holder_destroy(game, frame.at(4u));
        node = word(game, node + 0x54u);
    }
    for (u32 offset = 0xA4u; offset <= 0xC8u; offset += 4u) put(game, self + offset, word(game, other + offset));
    func_08B855E0(game, self + 0xCCu, other + 0xCCu);
    u32 flags = insert(word(game, self + 0xE0u), word(game, other + 0xE0u), 0u, 4u);
    put(game, self + 0xE0u, flags);
    static constexpr unsigned kFields[][2] = {{4u, 4u}, {8u, 4u}, {12u, 1u}, {13u, 1u}, {14u, 1u}};
    for (const auto &field : kFields) {
        flags = insert(flags, extract(word(game, other + 0xE0u), field[0], field[1]), field[0], field[1]);
        put(game, self + 0xE0u, flags);
    }
    flags = insert(flags, u16_at(game, other + 0xE2u), 16u, 1u);
    put(game, self + 0xE0u, flags);
    flags = insert(flags, extract(word(game, other + 0xE0u), 17u, 1u), 17u, 1u);
    put(game, self + 0xE0u, flags);
    if ((flags & 0x20000u) != 0u) {
        const u32 source = word(game, other + 0xD0u);
        if (source != 0u) {
            u32 target = word(game, self + 0xD0u);
            if (target == 0u) {
                target = func_08968FE4(game);
                put(game, self + 0xD0u, target);
            }
            const u32 current = word(game, other + 0xD0u);
            if (target != current) {
                const u32 a = word(game, current);
                const u32 b = word(game, current + 4u);
                const u32 c = word(game, current + 8u);
                const u32 d = word(game, current + 0xCu);
                put(game, target, a);
                put(game, target + 4u, b);
                put(game, target + 8u, c);
                put(game, target + 0xCu, d);
            }
            if (target + 0x10u != current + 0x10u) {
                const u32 a = word(game, current + 0x1Cu);
                const u32 b = word(game, current + 0x10u);
                const u32 c = word(game, current + 0x14u);
                const u32 d = word(game, current + 0x18u);
                put(game, target + 0x1Cu, a);
                put(game, target + 0x10u, b);
                put(game, target + 0x14u, c);
                put(game, target + 0x18u, d);
            }
            put(game, target + 0x20u, word(game, current + 0x20u));
            if (target + 0x24u != current + 0x24u) gt_core_holder_reset(game, target + 0x24u, word(game, current + 0x24u));
            u32 tail = insert(word(game, target + 0x28u), word(game, current + 0x28u), 0u, 1u);
            put(game, target + 0x28u, tail);
            tail = insert(tail, extract(word(game, current + 0x28u), 1u, 1u), 1u, 1u);
            put(game, target + 0x28u, tail);
            flags = word(game, self + 0xE0u);
        }
    }
    const u32 d4 = word(game, other + 0xD4u);
    const u32 d8 = word(game, other + 0xD8u);
    const u32 dc = word(game, other + 0xDCu);
    put(game, self + 0xD4u, d4);
    put(game, self + 0xD8u, d8);
    put(game, self + 0xDCu, dc);
    u32 second = word(game, self + 0xE4u);
    static constexpr unsigned kMoreFields[][2] = {{18u, 1u}, {19u, 1u}, {20u, 1u}};
    for (const auto &field : kMoreFields) {
        flags = insert(flags, extract(word(game, other + 0xE0u), field[0], field[1]), field[0], field[1]);
        put(game, self + 0xE0u, flags);
    }
    second = insert(second, word(game, other + 0xE4u), 0u, 1u);
    put(game, self + 0xE4u, second);
    second = insert(second, extract(word(game, other + 0xE4u), 1u, 1u), 1u, 1u);
    second |= 4u;
    second = insert(second, 0u, 3u, 2u);
    put(game, self + 0xE4u, second);
    flags = insert(flags, extract(word(game, other + 0xE0u), 21u, 2u), 21u, 2u);
    put(game, self + 0xE0u, flags);
    flags = insert(flags, extract(word(game, other + 0xE0u), 23u, 1u), 23u, 1u);
    put(game, self + 0xE0u, flags);
    flags = insert(flags, u8_at(game, other + 0xE3u), 24u, 1u);
    put(game, self + 0xE0u, flags);
    flags = insert(flags, extract(word(game, other + 0xE0u), 25u, 1u), 25u, 1u);
    put(game, self + 0xE0u, flags);
    func_0896890C(game, self);
    const u32 target_block = word(game, self + 0x80u);
    if (target_block == 0u) return;
    const u32 source_block = word(game, other + 0x80u);
    if (source_block == 0u) return;
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, target_block + offset, word(game, source_block + offset));
    const u32 last = u16_at(game, source_block + 0x30u);
    put16(game, target_block + 0x30u, last);
}

// When `self` has flag 4 at +0x60 and bit 27 at +0xE0, builds an object from a fixed name, hands it `item` and `value` through slot 0xCC
// and returns what slot 0x3C of the child it gives back answers. Returns 1 otherwise; bit 27 is cleared when no object could be built.
GT_FUNCTION(0x0896F7C4u, func_0896F7C4, Word, (Game &game, u32 self, u32 item, u32 value)) {
    Frame frame(game, 0x50u);
    if ((word(game, self + 0x60u) & 4u) == 0u || (word(game, self + 0xE0u) & 0x08000000u) == 0u) return 1u;
    const u32 item_slot = frame.at(0x8u), item_holder = frame.at(0xCu), name = frame.at(0x10u);
    const u32 made = frame.at(0x14u), output = frame.at(0x18u), array = frame.at(0x1Cu), array_end = frame.at(0x24u);
    const u32 value_slot = frame.at(0x0u), value_holder = frame.at(0x4u);
    func_08A76AA0(game, made);
    func_08A69B3C(game, name, 0x08CA2B28u);
    func_08A7BFD0(game, self, made, name);
    func_08A69D68(game, name);
    if (word(game, made) == 0u) {
        put(game, self + 0xE0u, word(game, self + 0xE0u) & ~0x08000000u);
        gt_core_holder_destroy(game, made);
        return 1u;
    }
    func_08A76AA0(game, output);
    for (u32 element = array; element != array_end; element += 4u) func_08A76AA0(game, element);
    put(game, item_slot, item);
    func_08A76AAC(game, item_holder, item_slot);
    gt_core_holder_reset(game, array, word(game, item_holder));
    gt_core_holder_destroy(game, item_holder);
    put(game, value_slot, value);
    func_08A76AAC(game, value_holder, value_slot);
    gt_core_holder_reset(game, array + 4u, word(game, value_holder));
    gt_core_holder_destroy(game, value_holder);
    const u32 object = word(game, made);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCCu, {object, output, 2u, array});
    const u32 child = word(game, output);
    u32 result = 1u;
    if (child != 0u) result = call_virtual(game, child, 0x3Cu, {child}).v0;
    for (u32 element = array_end; element != array;) {
        element -= 4u;
        gt_core_holder_destroy(game, element);
    }
    gt_core_holder_destroy(game, output);
    gt_core_holder_destroy(game, made);
    return result;
}

} // namespace gt::game
