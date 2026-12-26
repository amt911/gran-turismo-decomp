// Functions from 08B54000 on, in address order.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_08B540E0(x): the float at 0x08CE0DD0 = x * K, K the float at 0x08CB6190.
GT_FUNCTION(0x08B540E0u, func_08B540E0, Void, (Game &game, float f0)) {
    const float next_f0 = hot::psp_mul(f0, float_at(game, 0x08CB6190u));
    put_float(game, 0x08CE0DD0u, next_f0);
}

GT_FUNCTION(0x08B540F8u, func_08B540F8, Float, (Game &game)) {
    return float_at(game, 0x08CE0DD0u);
}

// Loads the vector at 0x08CB6A40 and tail calls 0x08B54104 with the state block's words +0xFE0 / +0xFE4 and the
// state's signed halfword +0x136 times the float at 0x08CB6194.
GT_FUNCTION(0x08B54180u, func_08B54180, Float, (Game &game, u32 a0)) {
    const u32 half = static_cast<u32>(s16_at(game, 0x08D6CF36u));
    const u32 next_a2 = word(game, 0x08D6DDE4u);
    const u32 next_a1 = word(game, 0x08D6DDE0u);
    vfpu::load_quad(game.rt, game.ctx, 0x00u, 0x08CB6A40u);
    const float count = static_cast<float>(static_cast<s32>(half));
    const float next_f0 = hot::psp_mul(count, float_at(game, 0x08CB6194u));
    return func_08B54104(game, a0, next_a1, next_a2, next_f0);
}

// func_08B5420C with other constants:
GT_FUNCTION(0x08B541B4u, func_08B541B4, Float, (Game &game, u32 self, u32 a1)) {
    u32 handle = 0u;
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        handle = word(game, 0x08D6DDE0u);
        result = func_08B56E20(game, 0x08D6D0E0u, a1);
    }
    const float next_f0 = float_at(game, 0x08CE0DD0u);
    vfpu::load_quad(game.rt, game.ctx, 0u, 0x08CB6A50u);
    return func_08B54104(game, self, handle, result, next_f0);
}

// 0x08B5420C (a0 = an object): 0x08B56E20(0x08D6D0E0) after taking the global handle at 0x08D6DDE0, then the constant at
// 0x08CE0DD0 into f12, four words of 0x08CB6A60 into C000, and a tail call 0x08B54104(object, handle, result).
GT_FUNCTION(0x08B5420Cu, func_08B5420C, Float, (Game &game, u32 self, u32 a1)) {
    u32 handle = 0u;
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        handle = word(game, 0x08D6DDE0u);
        result = func_08B56E20(game, 0x08D6D0E0u, a1);
    }
    const float next_f0 = float_at(game, 0x08CE0DD0u);
    vfpu::load_quad(game.rt, game.ctx, 0u, 0x08CB6A60u);
    return func_08B54104(game, self, handle, result, next_f0);
}

// func_08B54288 with other constants:
GT_FUNCTION(0x08B54264u, func_08B54264, Float, (Game &game, u32 a0)) {
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, 0x08CB6A70u);
    const u32 next_a2 = word(game, hot::kGuState + 0xFE4u);
    const float next_f0 = float_at(game, 0x08CE0DD0u);
    const u32 next_a1 = word(game, hot::kGuState + 0xFE0u);
    return func_08B54104(game, a0, next_a1, next_a2, next_f0);
}

// func_08B54288: loads the vector at 0x08CB6A80 into VFPU C000 and tail-calls func_08B54104(a0, the words at
// 0x08D6DDE0 / 0x08D6DDE4, f12 = the float at 0x08CE0DD0).
GT_FUNCTION(0x08B54288u, func_08B54288, Float, (Game &game, u32 a0)) {
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, 0x08CB6A80u);
    const u32 next_a2 = word(game, hot::kGuState + 0xFE4u);
    const float next_f0 = float_at(game, 0x08CE0DD0u);
    const u32 next_a1 = word(game, hot::kGuState + 0xFE0u);
    return func_08B54104(game, a0, next_a1, next_a2, next_f0);
}

// func_08B5436C: copies the 4x4 matrix func_08B56C34(0x08D6D0E0) returns to the state block's +0x1290, through VFPU
// M000 (left loaded); v0 = the state block (0x08D6CE00).
GT_FUNCTION(0x08B5436Cu, func_08B5436C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 matrix = func_08B56C34(game, hot::kGuCommandBlock);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, matrix + 0x10u * column);
    for (u32 column = 0u; column < 4u; ++column)
        vfpu::store_quad(game.rt, game.ctx, column, hot::kGuState + 0x1290u + 0x10u * column);
}

// func_08B54474(a, b): a in VFPU C000 (S000..S002), b in C010 (S010..S012), then func_08B55BC0(0x08D6D0E0).
GT_FUNCTION(0x08B54474u, func_08B54474, Word, (Game &game, u32 a, u32 b)) {
    Frame frame(game, 0x10u);
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, a + 4u * row);
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, 1u + row * 0x20u, b + 4u * row);
    return func_08B55BC0(game, hot::kGuCommandBlock);
}

// func_08B54694(a0, a1): appends seven command words to the list: 0xB2/0xB3 and 0xB4/0xB5 pairs carrying a0 and a1 (24 low bits in the first of each
// pair, the top byte of the argument in bits 16-23 of the second, 0x100 and 0x10 in the low bits), 0x10 / 0x0A words built from the word at 0x08D6CDE4
// (top byte, low 24 bits) and the terminating 0xCC000000. v0 = 0xCC000000, v1 = the new write pointer.
// Branches the routes do not take (checked against the asm by hand): none, the function is straight-line.
GT_FUNCTION(0x08B54694u, func_08B54694, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 t7 = word(game, 0x08D6CDE4u);
    const u32 list = word(game, hot::kGuListPointer);
    const u32 second = 0xB3000000u | ((a0 >> 24) << 16) | 0x100u;
    const u32 fourth = 0xB5000000u | ((a1 >> 24) << 16) | 0x10u;
    const u32 fifth = 0x10000000u | ((t7 >> 24) << 16);
    const u32 sixth = 0x0A000000u | (t7 & 0xFFFFFFu);
    const u32 first = 0xB2000000u | (a0 & 0xFFFFFFu);
    const u32 third = 0xB4000000u | (a1 & 0xFFFFFFu);
    put(game, list, first);
    put(game, list + 4u, second);
    put(game, list + 8u, third);
    put(game, list + 12u, fourth);
    put(game, list + 16u, fifth);
    put(game, list + 20u, sixth);
    put(game, list + 24u, 0xCC000000u);
    put(game, hot::kGuListPointer, list + 0x1Cu);
}

GT_FUNCTION(0x08B54720u, func_08B54720, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 36u, value);
}

GT_FUNCTION(0x08B54728u, func_08B54728, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 36u);
}

// func_08B54730(table, index, a2, a3): the two bytes at table + index * 8 + 0x4E / 0x4F get 32 - clz(a2 - 1) and 32 - clz(a3 - 1) (the bit lengths of the
// last values). v0 = the first byte.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B54730u, func_08B54730, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 entry = a0 + (a1 << 3);
    const u32 low = 32u - static_cast<u32>(std::countl_zero(a2 - 1u));
    const u32 high = 32u - static_cast<u32>(std::countl_zero(a3 - 1u));
    put8(game, entry + 0x4Fu, static_cast<u8>(high));
    put8(game, entry + 0x4Eu, static_cast<u8>(low));
}

// func_08B54760(table, a, b): for entries 0 to 7 (8 bytes each) the bytes +78 and +79 take the bit lengths of a - 1 and b - 1
// (32 - clz), each decreasing by one per entry down to 0. Leaves the last (length - 1) values in v0 and v1.
GT_FUNCTION(0x08B54760u, func_08B54760, Void, (Game &game, u32 entry, u32 a1, u32 a2)) {
    auto first = static_cast<s32>(32 - std::countl_zero(a1 - 1u));
    auto second = static_cast<s32>(32 - std::countl_zero(a2 - 1u));
    for (int i = 0; i < 8; ++i) {
        put8(game, entry + 78u, static_cast<u8>(first));
        put8(game, entry + 79u, static_cast<u8>(second));
        first = first - 1 > 0 ? first - 1 : 0;
        second = second - 1 > 0 ? second - 1 : 0;
        entry += 8u;
    }
}

// Initialises the object at a0: the float 0x08CB619C at +8 and +0xC, zero words at +0, +0x10 and +0x14, the words i << 24 for
// i = 0xC0..0xCA at +0x18 onwards, the byte at +0x15 = 0xFF and at +0xD = 1. v0 = -1, v1 = 1, f0 = the float.
GT_FUNCTION(0x08B547B4u, func_08B547B4, Void, (Game &game, u32 self)) {
    const u32 table = self + 0x18u;
    const float constant = float_at(game, 0x08CB619Cu);
    put_float(game, self + 0xCu, constant);
    put(game, self, 0u);
    put_float(game, self + 8u, constant);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    u32 index = 0xC0u;
    u32 cell = table;
    do {
        put(game, cell, index << 24);
        index += 1u;
        cell += 4u;
    } while (index != 0xCBu);
    put8(game, table + 0x15u, 0xFFFFFFFFu);
    put8(game, table + 0xDu, 1u);
}

GT_FUNCTION(0x08B54808u, func_08B54808, Void, (Game &game, u32 a0)) {
    func_08B547B4(game, a0);
}

GT_FUNCTION(0x08B54810u, func_08B54810, Word, (Game &game, u32 pool)) {
    u32 node = word(game, pool + 0x18u);
    if (node != 0u) {
        put(game, pool + 0x18u, word(game, node + 0x14u));
        return node;
    }
    const u32 index = word(game, pool + 0x10u);
    if (static_cast<s32>(index) < 0x200) {
        put(game, pool + 0x10u, index + 1u);
        node = index * 28u + pool + 0x1Cu;
    }
    return node;
}

// 0x08B54858: clears the seven words of the node at a1 (offsets 0x0-0x18), then pushes it onto the
// list whose head is a0->[0x18]: node->[0x14] = old head, a0->[0x18] = node; returns the old head (v0).
GT_FUNCTION(0x08B54858u, func_08B54858, Void, (Game &game, u32 head, u32 node)) {
    put(game, node + 0x14u, 0u);
    put(game, node + 0xCu, 0u);
    put(game, node + 8u, 0u);
    put(game, node + 4u, 0u);
    put(game, node, 0u);
    put(game, node + 0x10u, 0u);
    put(game, node + 0x18u, 0u);
    const u32 previous = word(game, head + 0x18u);
    put(game, node + 0x14u, previous);
    put(game, head + 0x18u, node);
}

GT_FUNCTION(0x08B54884u, func_08B54884, Word, (Game &game, u32 a0, u32 key)) {
    u32 node = word(game, a0 + 0x14u);
    u32 remembered = 0u;
    while (node != 0u && key != word(game, node + 8u)) {
        if (key < word(game, node + 8u)) {
            remembered = node;
            node = word(game, node + 0x14u);
        } else {
            node = word(game, node + 0x10u);
        }
    }
    if (node == 0u) node = remembered;
    return node;
}

// 0x08B548E4: unlinks the node at a1 (nothing when it is 0). Its predecessor slot (+0x18) takes its successor (+0x10); the
// successor's back link (+0x18) points at that slot. The node's +0x14 chain is then spliced after the last node of the chain
// starting at that successor (or at the slot itself when there is none), and the node's three links are cleared.
// v0 is the node's +0x14 link (its successor in the chain), v1 the last slot written to.
GT_FUNCTION(0x08B548E4u, func_08B548E4, Void, (Game &game, u32, u32 node)) {
    if (node == 0u) return;
    const u32 slot = word(game, node + 0x18u);
    const u32 next = word(game, node + 0x10u);
    put(game, slot, next);
    if (next != 0u) put(game, next + 0x18u, slot);
    u32 tail = slot;
    if (next != 0u) {
        u32 current = next;
        tail = current + 0x14u;
        u32 following = word(game, current + 0x14u);
        while (following != 0u) {
            current = following;
            tail = current + 0x14u;
            following = word(game, current + 0x14u);
        }
    }
    const u32 after = word(game, node + 0x14u);
    if (after != 0u) {
        put(game, tail, after);
        put(game, after + 0x18u, tail);
    }
    put(game, node + 0x18u, 0u);
    put(game, node + 0x14u, 0u);
    put(game, node + 0x10u, 0u);
}

// Whether no used entry is within one step of the current position.
GT_FUNCTION(0x08B54C80u, func_08B54C80, Word, (Game &game, u32 self)) {
    const s32 count = static_cast<s32>(word(game, self + 0x10u));
    u32 result = 1u;
    if (count >= 2 && word(game, word(game, self + 0x14u) + 0x8u) != word(game, self + 0x4u)) {
        u32 entry = self + 0x10u;
        s32 i = 0;
        do {
            const u32 used = word(game, entry + 0xCu);
            ++i;
            if (used != 0u && word(game, self + 0x8u) - word(game, entry + 0x18u) < 2u) {
                result = 0u;
                break;
            }
            entry += 0x1Cu;
        } while (count != i);
    }
    return result;
}

// func_08B54F24(object = a0, a1, a2): object[0] = a1, object[4] = a2, then the tail jump func_08B54E98(object, 0x200, a2).
GT_FUNCTION(0x08B54F24u, func_08B54F24, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    put(game, object, a1);
    put(game, object + 4u, a2);  // the delay slot of the j
    func_08B54E98(game, object, 0x200u);
}

// Clears the first two words and continues with size 0x200.
GT_FUNCTION(0x08B54F34u, func_08B54F34, Word, (Game &game, u32 self)) {
    put(game, self + 0x4u, 0u);
    put(game, self, 0u);
    return func_08B54E98(game, self, 0x200u);
}

// func_08B54F34 with other constants:
GT_FUNCTION(0x08B54F44u, func_08B54F44, Word, (Game &game, u32 self)) {
    put(game, self + 0x4u, 0u);
    put(game, self, 0u);
    return func_08B54E98(game, self, 0x200u);
}

// Clears bits of +0x70 (and records new bits of the mask at +0x48); marks dirty. Returns the old +0x70.
GT_FUNCTION(0x08B54F54u, func_08B54F54, Word, (Game &game, u32 self, u32 bits)) {
    const u32 mask = word(game, self + 0x48u);
    const u32 previous = word(game, self + 0x70u);
    const u32 present = bits & mask;
    const u32 next = previous & ~bits;
    if (bits != present) {
        const u32 changed = word(game, self + 0x44u);
        const u32 dirty = word(game, self + 0x6Cu);
        put(game, self + 0x48u, bits | mask);
        put(game, self + 0x6Cu, dirty | 1u);
        put(game, self + 0x44u, changed | (bits ^ present));
        put(game, self + 0x70u, next);
    } else if (previous != next) {
        const u32 dirty = word(game, self + 0x6Cu);
        put(game, self + 0x70u, next);
        put(game, self + 0x6Cu, dirty | 1u);
    }
    return previous;
}

GT_FUNCTION(0x08B55088u, func_08B55088, Void, (Game &)) {
}

GT_FUNCTION(0x08B55090u, func_08B55090, Void, (Game &)) {
}

GT_FUNCTION(0x08B55098u, func_08B55098, Void, (Game &)) {
}

GT_FUNCTION(0x08B550A0u, func_08B550A0, Void, (Game &)) {
}

// func_08B550E0(n): state +0x60 -= (n + 3) & ~3.
GT_FUNCTION(0x08B550E0u, func_08B550E0, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, hot::kGuState + 96u) - ((a0 + 3u) & ~3u); result = answer;  // the new value stays in v0
    put(game, hot::kGuState + 96u, answer);
    return result;
}

GT_FUNCTION(0x08B55100u, func_08B55100, Word, (Game &)) {
    return 480u;
}

GT_FUNCTION(0x08B55108u, func_08B55108, Word, (Game &)) {
    return 272u;
}

// Writes the screen size (480x272) to the non-null outputs.
GT_FUNCTION(0x08B55110u, func_08B55110, Word, (Game &game, u32 width, u32 height)) {
    if (width != 0u) put(game, width, 0x1E0u);
    if (height != 0u) put(game, height, 0x110u);
    return 0x110u;
}

GT_FUNCTION(0x08B55130u, func_08B55130, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B55138u, func_08B55138, Word, (Game &)) {
    return 2u;
}

// func_08B55140(n, kind, out): when out is set and kind is 13, out = {the three floats at record n + 12.., the float 0 or (when the byte +36 of the
// record is set) the constant at 0x08CB61A0}, where the record is n * 40 bytes into the table at the graphics state - 3640. v0 = the state when out is
// null, 13 for another kind, else the byte (or 0x08CB0000 when it is set).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null out (v0 = the state), another kind (v0 = 13), a set byte at +48 (the constant at 0x08CB61A0).
GT_FUNCTION(0x08B55140u, func_08B55140, Void, (Game &game, u32 a0, u32 a1, u32 out)) {
    u32 answer = 0u;
    const u32 record = hot::kGuState - 3640u + a0 * 40u;
    if (out == 0u) return;
    if (a1 != 13u) return;
    put(game, out, word(game, record + 12u));
    put(game, out + 4u, word(game, record + 16u));
    put(game, out + 8u, word(game, record + 20u));
    answer = u8_at(game, record + 48u);
    u32 last = 0u;
    if (answer != 0u) {
        last = word(game, 0x08CB61A0u);
    }
    put(game, out + 12u, last);
}

GT_FUNCTION(0x08B551A8u, func_08B551A8, Void, (Game &game, u32 a0, u32 a1)) {
    float kept_f0 = 0.0f;
    if (a0 != 0u) { kept_f0 = float_at(game, 0x08D6CF38u); put(game, a0, bits_of(kept_f0)); }
    if (a1 == 0u) return;
    kept_f0 = float_at(game, 0x08D6CF3Cu);
    put(game, a1, bits_of(kept_f0));
}

// 0x08B553F8 (a0 = self, a1/a2 = two words): reserves 0x18 bytes at the object's +0x60 list, writing a1 at -0x14, a2 at
// -8 and the words at +0x2C0/+0x2C4 at -0x18/-0x10 and -0x4/-0xC, then appends the four commands (0x10000000|size,
// 0x01000000|start, 0x1280011C, 0x04010002) to the list at +0x5C. v0 = 2.
GT_FUNCTION(0x08B553F8u, func_08B553F8, Void, (Game &game, u32 self, u32 argument1, u32 argument2)) {
    const u32 first = word(game, self + 0x2C0u);
    const u32 second = word(game, self + 0x2C4u);
    const u32 list = word(game, self + 0x60u);
    const u32 new_list = list - 0x18u;
    put(game, self + 0x60u, new_list);
    put(game, list - 0x14u, argument1);
    put(game, list - 8u, argument2);
    put(game, list - 4u, first);
    put(game, list - 0xCu, second);
    put(game, list - 0x18u, second);
    put(game, list - 0x10u, first);
    const u32 commands = word(game, self + 0x5Cu);
    put(game, commands, 0x10000000u | (((new_list >> 24) & 0xFFu) << 16));
    put(game, commands + 4u, 0x01000000u | (new_list & 0xFFFFFFu));
    put(game, commands + 8u, 0x1280011Cu);
    put(game, commands + 0xCu, 0x04010002u);
    put(game, self + 0x5Cu, commands + 0x10u);
}

// func_08B5547C(a0, a1, a2, a3): two packed words p = (a0 & 0xFFFF) | (a1 << 16) and q = (a2 & 0xFFFF) | (a3 << 16); func_08B59118(kGuState, 0xBFD) then the tail call func_08B553F8(kGuState, p, q).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B5547Cu, func_08B5547C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 first = (a0 & 0xFFFFu) | (a1 << 16);
    const u32 second = (a2 & 0xFFFFu) | (a3 << 16);
    {
        Frame frame(game, 0x10u);
        func_08B59118(game, hot::kGuState, 0xBFDu);
    }
    func_08B553F8(game, hot::kGuState, first, second);
}

// Clamps the depth offset, converts it to an integer and stores it at the graphics state's +0x2C0.
GT_FUNCTION(0x08B554D4u, func_08B554D4, Word, (Game &game, float amount)) {
    u32 returned = 0u;
    const float scale = float_at(game, 0x08D6CE00u + 0x178u);
    if (amount < 0.0f) {
        amount = 0.0f;
    } else {
        const float limit = float_at(game, 0x08CB61A4u);
        if (limit < amount) amount = limit;
    }
    float value = hot::psp_mul(amount, scale);
    value = value + float_at(game, 0x08D6CE00u + 0x188u);
    const float wrap = float_at(game, 0x08CB61A8u);
    u32 result = 0u;
    if (wrap <= value) {
        value = value - wrap;
        result = truncated_word(value) | 0x80000000u;
        returned = 0x80000000u;
    } else {
        result = truncated_word(value);
        returned = 0x08CB0000u;
    }
    put(game, 0x08D6CE00u + 0x2C0u, result);
    return returned;
}

// Scales an integer to float and forwards it.
GT_FUNCTION(0x08B55558u, func_08B55558, Word, (Game &game, u32 a0)) {
    float kept_f0 = 0.0f;
    const float value = static_cast<float>(static_cast<s32>(a0));
    kept_f0 = float_at(game, 0x08CB61ACu);
    const float next_f0 = hot::psp_mul(value, kept_f0);
    return func_08B554D4(game, next_f0);
}

// func_08B55588(kind, value): flushes the graphics state when its flags are nonzero (func_08B59118(state, flags)), then appends
// 0x04000000 | (kind & 7) << 16 | value & 0xFFFF to the display list; v0 = the list pointer before.
GT_FUNCTION(0x08B55588u, func_08B55588, Word, (Game &game, u32 kind, u32 value)) {
    const u32 flags = word(game, hot::kGuFlags);
    if (flags != 0u) {
        Frame frame(game, 0x10u);
        (void)func_08B59118(game, hot::kGuState, flags);
    }
    const u32 list = word(game, hot::kGuListPointer);
    put(game, list, 0x04000000u | ((kind & 7u) << 16) | (value & 0xFFFFu));
    put(game, hot::kGuListPointer, list + 4u);
    return list;
}

GT_FUNCTION(0x08B556A0u, func_08B556A0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    u32 made = 0u;
    {
        Frame frame(game, 0x10u);
        made = func_08B55630(game, a0, a1, a2, a3, a4, a5);
    }
    func_08B55678(game, made);
}

// 0x08B557B0: the four float arguments are copied into a 0x20-byte frame and handed to 0x08B5A878 as two pointers
// (sp, sp+8); v0 = its result.
GT_FUNCTION(0x08B557B0u, func_08B557B0, Word, (Game &game, float f0, float f1, float f2, float f3)) {
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0x0u), f0);
    put_float(game, frame.at(0x4u), f1);
    put_float(game, frame.at(0x8u), f2);
    put_float(game, frame.at(0xCu), f3);
    return func_08B5A878(game, frame.at(0x0u), frame.at(0x8u));
}

// func_08B55AAC(a0, a1): func_08B5596C(a0, a1, 0x08D6D048) returns a mask; it is or-ed into the words +0x27C and +0x278 of the state, and flag 0x80 is
// set in +0x6C. v0 = mask | the old +0x278, v1 = the state.
GT_FUNCTION(0x08B55AACu, func_08B55AAC, Void, (Game &game, u32 a0, u32 a1)) {
    const Frame original_frame(game, 0x10u);
    const u32 mask = func_08B5596C(game, a0, a1, 0x08D6D048u);
    const u32 high = word(game, hot::kGuState + 0x27Cu);
    const u32 low = word(game, hot::kGuState + 0x278u);
    const u32 flags = word(game, hot::kGuFlags);
    put(game, hot::kGuFlags, flags | 0x80u);
    put(game, hot::kGuState + 0x27Cu, mask | high);
    put(game, hot::kGuState + 0x278u, mask | low);
}

// func_08B55AF8(a0, a1, a2, a3): appends two commands (((a0 + 0xA0) << 24 | a1's low 24 bits, ((a0 + 0xA8) << 24 | a1's top byte << 16 | a3's low
// 11 bits) and sets the pending flags: when flag 8 of state[0x278] is clear or the byte at +0x254 differs from a2, state[0x278] gets 8, [0x27C] gets 8
// and the byte is set to a2; then flags 0x800 are set in +0x278 / +0x27C and 0x80 in +0x6C.
GT_FUNCTION(0x08B55AF8u, func_08B55AF8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 pending = word(game, hot::kGuState + 0x278u);
    const u32 second = ((a0 + 0xA8u) << 24) | ((a1 >> 24) << 16) | (a3 & 0x7FFu);
    const u32 first = ((a0 + 0xA0u) << 24) | (a1 & 0xFFFFFFu);
    if ((pending & 8u) == 0u || a2 != u8_at(game, hot::kGuState + 0x254u)) {
        const u32 other = word(game, hot::kGuState + 0x27Cu);
        put(game, hot::kGuState + 0x278u, pending | 8u);
        put8(game, hot::kGuState + 0x254u, static_cast<u8>(a2));
        put(game, hot::kGuState + 0x27Cu, other | 8u);
    }
    const u32 list = word(game, hot::kGuListPointer);
    put(game, list, first);
    put(game, list + 4u, second);
    const u32 other = word(game, hot::kGuState + 0x27Cu);
    const u32 low = word(game, hot::kGuState + 0x278u);
    const u32 flags = word(game, hot::kGuFlags);
    put(game, hot::kGuFlags, flags | 0x80u);
    put(game, hot::kGuListPointer, list + 8u);
    put(game, hot::kGuState + 0x27Cu, other | 0x800u);
    put(game, hot::kGuState + 0x278u, low | 0x800u);
}

// func_08B55B90(): sets bit 11 in the words +0x278 and +0x27C and bit 7 in the flags.
GT_FUNCTION(0x08B55B90u, func_08B55B90, Void, (Game &game)) {
    const u32 second = word(game, hot::kGuState + 636u), first = word(game, hot::kGuState + 632u), flags = word(game, hot::kGuFlags);
    put(game, hot::kGuFlags, flags | 128u);
    put(game, hot::kGuState + 636u, second | 2048u);
    put(game, hot::kGuState + 632u, first | 2048u);
}

// 0x08B55F14 (a0 = an object, f12 = degrees): the 4x4 matrix at +0xD00 + 4 * word(+0xD10) is multiplied by a rotation about
// the third axis (the angle in quarter turns, reduced modulo 4 first: vrot gives the sine and cosine in C000 / C010, C020 and
// C030 are the unit vectors) and stored back; the words at +0xD18 / +0xD1C are OR'ed with +0xD20 / +0xD24. v0 = 0x3C360B61.
GT_FUNCTION(0x08B55F14u, func_08B55F14, Word, (Game &game, u32 self, float f0)) {
    const u32 angle_bits = std::bit_cast<u32>(f0);
    const u32 index = word(game, self + 0xD10u);
    const u32 flags_a = word(game, self + 0xD18u);
    const u32 extra_a = word(game, self + 0xD20u);
    const u32 matrix = word(game, self + 0xD00u + index * 4u);
    vfpu::move_to(game.ctx, angle_bits, 0x08u);                       // mtv S200
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 0x0Cu + column, matrix + 0x10u * column);
    vfpu::unit(game.ctx, 0x02u, 4u);                                  // vidt.q C020
    put(game, self + 0xD18u, flags_a | extra_a);
    vfpu::unit(game.ctx, 0x03u, 4u);                                  // vidt.q C030
    vfpu::move_to(game.ctx, 0x3C360B61u, 0x28u);                      // mtv S201 (1 / 90)
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x48u, 0x08u, 0x28u, 1u);  // vmul.s S202, S200, S201
    vfpu::load_half(game.ctx, 0x08u, 0x3400u);                        // vfim.s S200, 0.25
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x28u, 0x48u, 0x08u, 1u);  // vmul.s S201, S202, S200
    vfpu::float_to_int(game.ctx, 17u, 0x28u, 0x28u, 0u, 1u);          // vf2iz.s S201, S201, 0
    vfpu::int_to_float(game.ctx, 0x28u, 0x28u, 0u, 1u);               // vi2f.s S201, S201, 0
    vfpu::load_half(game.ctx, 0x08u, 0x4400u);                        // vfim.s S200, 4
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x28u, 0x28u, 0x08u, 1u);  // vmul.s S201, S201, S200
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x48u, 0x48u, 0x28u, 1u);  // vsub.s S202, S202, S201
    vfpu::rotation(game.ctx, 0x00u, 0x48u, 4u, 4u);                   // vrot.q C000, S202, [C, S, 0, 0]
    vfpu::rotation(game.ctx, 0x01u, 0x48u, 4u, 17u);                  // vrot.q C010, S202, [-S, C, 0, 0]
    vfpu::matrix_multiply(game.ctx, 0x04u, 0x2Cu, 0x00u, 4u);         // vmmul.q M100, E300 (encoded 0x2C), M000
    put(game, self + 0xD1Cu, word(game, self + 0xD1Cu) | word(game, self + 0xD24u));
    for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0x04u + column, matrix + 0x10u * column);
    return 0x3C360B61u;
}

// Rotates the current matrix of the stack at a0 by f12 degrees and marks it dirty.
GT_FUNCTION(0x08B55FD0u, func_08B55FD0, Word, (Game &game, u32 stack, float f0)) {
    const u32 angle = std::bit_cast<u32>(f0);
    const u32 index = word(game, stack + 0xD10u);
    const u32 flags = word(game, stack + 0xD18u);
    const u32 mask = word(game, stack + 0xD20u);
    const u32 matrix = word(game, stack + (index << 2) + 0xD00u);
    const u32 dirty = flags | mask;
    vfpu::move_to(game.ctx, angle, 8u);
    vfpu::load_quad(game.rt, game.ctx, 12u, matrix);
    vfpu::load_quad(game.rt, game.ctx, 13u, matrix + 0x10u);
    vfpu::load_quad(game.rt, game.ctx, 14u, matrix + 0x20u);
    vfpu::load_quad(game.rt, game.ctx, 15u, matrix + 0x30u);
    vfpu::unit(game.ctx, 1u, 4u);
    put(game, stack + 0xD18u, dirty);
    vfpu::unit(game.ctx, 3u, 4u);
    vfpu::move_to(game.ctx, 0x3C360B61u, 40u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 72u, 8u, 40u, 1u);
    vfpu::load_half(game.ctx, 8u, 0x3400u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 40u, 72u, 8u, 1u);
    vfpu::float_to_int(game.ctx, 17u, 40u, 40u, 0u, 1u);
    vfpu::int_to_float(game.ctx, 40u, 40u, 0u, 1u);
    vfpu::load_half(game.ctx, 8u, 0x4400u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 40u, 40u, 8u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 72u, 72u, 40u, 1u);
    vfpu::rotation(game.ctx, 0u, 72u, 4u, 24u);
    vfpu::rotation(game.ctx, 2u, 72u, 4u, 2u);
    vfpu::matrix_multiply(game.ctx, 4u, 44u, 0u, 4u);
    const u32 other_flags = word(game, stack + 0xD1Cu);
    const u32 other_mask = word(game, stack + 0xD24u);
    const u32 other_dirty = other_flags | other_mask;
    put(game, stack + 0xD1Cu, other_dirty);
    vfpu::store_quad(game.rt, game.ctx, 4u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 5u, matrix + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 6u, matrix + 0x20u);
    vfpu::store_quad(game.rt, game.ctx, 7u, matrix + 0x30u);
    return 0x3C360B61u;
}

// func_08B5606C: sets bit 1 of the state block's flag word (+0x6C) and tail-calls func_08B55FD0(0x08D6D0E0).
GT_FUNCTION(0x08B5606Cu, func_08B5606C, Word, (Game &game, float f0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, hot::kGuFlags) | 2u;
    put(game, hot::kGuFlags, kept_v1);
    return func_08B55FD0(game, hot::kGuCommandBlock, f0);
}

// Rotates the current matrix of the stack at a0 by f12 degrees around the axis (f13, f14, f15) and marks it dirty.
GT_FUNCTION(0x08B56148u, func_08B56148, Void, (Game &game, u32 stack, float f0, float f1, float f2, float f3)) {
    const u32 index = word(game, stack + 0xD10u);
    const u32 flags = word(game, stack + 0xD18u);
    const u32 other_flags = word(game, stack + 0xD1Cu);
    const u32 mask = word(game, stack + 0xD20u);
    const u32 other_mask = word(game, stack + 0xD24u);
    const u32 matrix = word(game, stack + (index << 2) + 0xD00u);
    const u32 dirty = flags | mask;
    const u32 other_dirty = other_flags | other_mask;
    vfpu::load_quad(game.rt, game.ctx, 12u, matrix);
    vfpu::load_quad(game.rt, game.ctx, 13u, matrix + 0x10u);
    vfpu::load_quad(game.rt, game.ctx, 14u, matrix + 0x20u);
    vfpu::load_quad(game.rt, game.ctx, 15u, matrix + 0x30u);
    const u32 axis_x = std::bit_cast<u32>(f1);
    put(game, stack + 0xD18u, dirty);
    vfpu::move_to(game.ctx, axis_x, 9u);
    const u32 axis_y = std::bit_cast<u32>(f2);
    put(game, stack + 0xD1Cu, other_dirty);
    vfpu::move_to(game.ctx, axis_y, 41u);
    const u32 angle = std::bit_cast<u32>(f0);
    const u32 axis_z = std::bit_cast<u32>(f3);
    vfpu::move_to(game.ctx, angle, 8u);
    vfpu::move_to(game.ctx, axis_z, 73u);
    vfpu::dot(game.ctx, 105u, 9u, 9u, 3u);
    vfpu::move_to(game.ctx, 0x3C360B61u, 40u);
    vfpu::unary(game.ctx, 17u, 105u, 105u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 72u, 8u, 40u, 1u);
    vfpu::scale(game.ctx, 9u, 9u, 105u, 3u);
    vfpu::load_half(game.ctx, 8u, 0x3400u);
    vfpu::vector_init(game.ctx, 105u, 1u, false);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 40u, 72u, 8u, 1u);
    vfpu::float_to_int(game.ctx, 17u, 40u, 40u, 0u, 1u);
    vfpu::int_to_float(game.ctx, 40u, 40u, 0u, 1u);
    vfpu::load_half(game.ctx, 8u, 0x4400u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 40u, 40u, 8u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 72u, 72u, 40u, 1u);
    vfpu::vector_init(game.ctx, 104u, 1u, true);
    vfpu::rotation(game.ctx, 8u, 72u, 2u, 1u);
    vfpu::unary(game.ctx, 2u, 72u, 8u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 104u, 104u, 40u, 1u);
    vfpu::scale(game.ctx, 10u, 9u, 104u, 3u);
    vfpu::unary(game.ctx, 0u, 4u, 40u, 1u);
    vfpu::scale(game.ctx, 32u, 9u, 10u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 5u, 72u, 73u, 1u);
    vfpu::scale(game.ctx, 33u, 9u, 42u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 6u, 8u, 41u, 1u);
    vfpu::scale(game.ctx, 34u, 9u, 74u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 36u, 8u, 73u, 1u);
    vfpu::unit(game.ctx, 35u, 4u);
    vfpu::unary(game.ctx, 0u, 37u, 40u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 38u, 72u, 9u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 68u, 72u, 41u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 69u, 8u, 9u, 1u);
    vfpu::unary(game.ctx, 0u, 70u, 40u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 32u, 32u, 36u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 33u, 33u, 37u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 34u, 34u, 38u, 3u);
    vfpu::matrix_multiply(game.ctx, 8u, 44u, 0u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 8u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 9u, matrix + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 10u, matrix + 0x20u);
    vfpu::store_quad(game.rt, game.ctx, 11u, matrix + 0x30u);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B56250: set bit 1 of the graphics state flags (0x08D6CE6C = kGuFlags) and tail-call 0x08B56148 with the
// command block 0x08D6D0E0. The flag store is the jump's delay slot; v0 is the state block address the asm leaves.
// ---------------------------------------------------------------------------------------------------------------
GT_FUNCTION(0x08B56250u, func_08B56250, Void, (Game &game, float f0, float f1, float f2, float f3)) {
    const u32 flags = word(game, hot::kGuFlags) | 2u;
    put(game, hot::kGuFlags, flags);
    func_08B56148(game, hot::kGuCommandBlock, f0, f1, f2, f3);
}

// 0x08B56270 (a0 = a matrix holder, f12 / f13 / f14 = three scales): the matrix is the word at
// a0 + 0xD00 + 4 * word(a0 + 0xD10); its column C020 is scaled by f12, C030 by f13 and C010 by f14, and the four words
// at +0xD18..+0xD24 are ORed in pairs (v0 = the first pair, v1 = the second). No frame.
GT_FUNCTION(0x08B56270u, func_08B56270, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    const u32 matrix = word(game, self + word(game, self + 0xD10u) * 4u + 0xD00u);
    vfpu::move_to(game.ctx, std::bit_cast<u32>(f0), 0u);        // mtv v0, S000
    vfpu::load_quad(game.rt, game.ctx, 2u, matrix);                           // lv.q C020, 0x0
    vfpu::move_to(game.ctx, std::bit_cast<u32>(f1), 32u);       // mtv a1, S001
    vfpu::load_quad(game.rt, game.ctx, 3u, matrix + 0x10u);                   // lv.q C030, 0x10
    vfpu::load_quad(game.rt, game.ctx, 1u, matrix + 0x20u);                   // lv.q C010, 0x20
    vfpu::move_to(game.ctx, std::bit_cast<u32>(f2), 64u);       // mtv a1, S002
    const u32 low = word(game, self + 0xD18u);
    const u32 high = word(game, self + 0xD1Cu);
    vfpu::scale(game.ctx, 1u, 1u, 64u, 4u);                              // vscl.q C010, C010, S002
    const u32 extra_low = word(game, self + 0xD20u);
    vfpu::scale(game.ctx, 2u, 2u, 0u, 4u);                               // vscl.q C020, C020, S000
    const u32 extra_high = word(game, self + 0xD24u);
    vfpu::scale(game.ctx, 3u, 3u, 32u, 4u);                              // vscl.q C030, C030, S001
    put(game, self + 0xD18u, low | extra_low);
    put(game, self + 0xD1Cu, high | extra_high);
    vfpu::store_quad(game.rt, game.ctx, 1u, matrix + 0x20u);
    vfpu::store_quad(game.rt, game.ctx, 2u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 3u, matrix + 0x10u);
    // The registers the asm leaves behind on the exit: a1 = f14's bits (the last `mfc1 a1, f14`), a2 = the
    // second word of the first OR, a3 = the second word of the second OR, t0 = the matrix pointer.
}

// 0x08B56300: transforms (f12, f13, f14, 1) by the current matrix's transpose (vhtfm4 C010, E100, C000) and stores it as the
// matrix's fourth column (+0x30); merges the pending words; v0 ends as the bits of f14, v1 as the merged high word.
GT_FUNCTION(0x08B56300u, func_08B56300, Word, (Game &game, u32 block, float f0, float f1, float f2)) {
    u32 result = 0u;
    constexpr u32 kStackIndex = 0xD10u;
    constexpr u32 kSlotTable = 0xD00u;
    constexpr u32 kPendingLow = 0xD18u;
    constexpr u32 kMergeLow = 0xD20u;
    constexpr u32 kPendingHigh = 0xD1Cu;
    constexpr u32 kMergeHigh = 0xD24u;
    const u32 matrix = word(game, block + (word(game, block + kStackIndex) << 2) + kSlotTable);
    vfpu::move_to(game.ctx, std::bit_cast<u32>(f0), 0x00u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, matrix + 16u * column);
    vfpu::move_to(game.ctx, std::bit_cast<u32>(f1), 0x20u);
    vfpu::move_to(game.ctx, std::bit_cast<u32>(f2), 0x40u);
    {
        const u32 low = word(game, block + kPendingLow) | word(game, block + kMergeLow);
        const u32 high = word(game, block + kPendingHigh) | word(game, block + kMergeHigh);
        put(game, block + kPendingLow, low);
        put(game, block + kPendingHigh, high);
    }
    result = std::bit_cast<u32>(f2);   // mfc1 v0, f14 after the merge: v0 ends as the third float's bits
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 3u);
    vfpu::store_quad(game.rt, game.ctx, 1u, matrix + 0x30u);
    return result;
}

// 0x08B56384 (a0 = this): ORs the pairs at +0xD18/+0xD20 and +0xD1C/+0xD24 back into +0xD18/+0xD1C, takes the record at
// this + 0xD00 + (this->0xD10) * 4 and hands it to 0x08B57F2C(record, record). v0 = the +0xD18 word.
GT_FUNCTION(0x08B56384u, func_08B56384, Void, (Game &game, u32 self)) {
    const u32 index = word(game, self + 0xD10u);
    const u32 first = word(game, self + 0xD18u) | word(game, self + 0xD20u);
    const u32 second = word(game, self + 0xD1Cu) | word(game, self + 0xD24u);
    const u32 record = word(game, self + (index << 2) + 0xD00u);
    put(game, self + 0xD18u, first);
    put(game, self + 0xD1Cu, second);
    func_08B57F2C(game, record, record);
}

// func_08B563C0(): bit 1 of the flags, then func_08B56384(block) (tail call).
GT_FUNCTION(0x08B563C0u, func_08B563C0, Void, (Game &game)) {
    put(game, hot::kGuFlags, word(game, hot::kGuFlags) | 2u);
    func_08B56384(game, hot::kGuCommandBlock);
}

// 0x08B563E0: transposes the current matrix in place and merges the pending words.
GT_FUNCTION(0x08B563E0u, func_08B563E0, Void, (Game &game, u32 block)) {
    constexpr u32 kStackIndex = 0xD10u;
    constexpr u32 kSlotTable = 0xD00u;
    constexpr u32 kPendingLow = 0xD18u;
    constexpr u32 kMergeLow = 0xD20u;
    constexpr u32 kPendingHigh = 0xD1Cu;
    constexpr u32 kMergeHigh = 0xD24u;
    const u32 matrix = word(game, block + (word(game, block + kStackIndex) << 2) + kSlotTable);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 0u, column, matrix + 16u * column);
    {
        const u32 low = word(game, block + kPendingLow) | word(game, block + kMergeLow);
        const u32 high = word(game, block + kPendingHigh) | word(game, block + kMergeHigh);
        put(game, block + kPendingLow, low);
        put(game, block + kPendingHigh, high);
    }
    for (unsigned row = 0u; row < 4u; ++row) vfpu::store_quad(game.rt, game.ctx, 0x20u + 0u * 4u + row, matrix + 16u * row);
}

// func_08B56434(): func_08B563E0(0x08D6D0E0) and then the graphics library's flag word (+0x6C of its state) gets bit 1 set. v0 = the new flags, v1 = the state's
// address.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B56434u, func_08B56434, Void, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        func_08B563E0(game, hot::kGuCommandBlock);
    }
    const u32 flags = word(game, hot::kGuFlags) | 2u;
    put(game, hot::kGuFlags, flags);
}

// Clears three words of the current entry and ORs the pending 64-bit flags into the accumulated ones.
GT_FUNCTION(0x08B56468u, func_08B56468, Void, (Game &game, u32 self)) {
    const u32 index = word(game, self + 0xD10u);
    const u32 entry = word(game, self + (index << 2) + 0xD00u);
    put(game, entry + 0x30u, 0u);
    put(game, entry + 0x38u, 0u);
    put(game, entry + 0x34u, 0u);
    const u32 low = word(game, self + 0xD18u);
    const u32 high = word(game, self + 0xD1Cu);
    const u32 add_low = word(game, self + 0xD20u);
    const u32 add_high = word(game, self + 0xD24u);
    put(game, self + 0xD18u, low | add_low);
    put(game, self + 0xD1Cu, high | add_high);
}

// func_08B564A8(): the flag word D_08D6CE6C gets bit 2 and the tail jump func_08B56468(0x08D6D0E0) follows (v0 = 0x08D6CE00, v1 = the new flags).
GT_FUNCTION(0x08B564A8u, func_08B564A8, Void, (Game &game)) {
    const u32 flags = word(game, hot::kGuFlags) | 2u;
    put(game, hot::kGuFlags, flags);
    func_08B56468(game, hot::kGuCommandBlock);
}

// 0x08B564C8: overwrites the current matrix with the identity (vmidt M000) and merges the pending words; v0 is the matrix.
GT_FUNCTION(0x08B564C8u, func_08B564C8, Void, (Game &game, u32 block)) {
    constexpr u32 kStackIndex = 0xD10u;
    constexpr u32 kSlotTable = 0xD00u;
    constexpr u32 kPendingLow = 0xD18u;
    constexpr u32 kMergeLow = 0xD20u;
    constexpr u32 kPendingHigh = 0xD1Cu;
    constexpr u32 kMergeHigh = 0xD24u;
    const u32 matrix = word(game, block + (word(game, block + kStackIndex) << 2) + kSlotTable);
    vfpu::matrix_init(game.ctx, 0u, 4u, 3u);
    {
        const u32 low = word(game, block + kPendingLow) | word(game, block + kMergeLow);
        const u32 high = word(game, block + kPendingHigh) | word(game, block + kMergeHigh);
        put(game, block + kPendingLow, low);
        put(game, block + kPendingHigh, high);
    }
    for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, matrix + 16u * column);
}

// 0x08B5661C (a0 = an object): the 4x4 matrix at the object's +0xD00 + 4 * word(+0xD10) is multiplied by M000
// (vmmul.q M100, M200, M000) and stored back; the words at +0xD18 / +0xD1C are OR'ed with +0xD20 / +0xD24.
GT_FUNCTION(0x08B5661Cu, func_08B5661C, Word, (Game &game, u32 self)) {
    constexpr u32 kTransposedMatrix2 = 0x28u;
    const u32 index = word(game, self + 0xD10u);
    const u32 flags_a = word(game, self + 0xD18u);
    const u32 flags_b = word(game, self + 0xD1Cu);
    const u32 matrix = word(game, self + 0xD00u + index * 4u);
    const u32 extra_a = word(game, self + 0xD20u);
    const u32 extra_b = word(game, self + 0xD24u);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 8u + column, matrix + 0x10u * column);
    vfpu::matrix_multiply(game.ctx, 4u, kTransposedMatrix2, 0u, 4u);
    put(game, self + 0xD18u, flags_a | extra_a);
    put(game, self + 0xD1Cu, flags_b | extra_b);
    for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    return flags_a | extra_a;
}

// 0x08B56674 (a0 = the command block, a1 = the source): sixteen lv.s (S000,S020,S040,S060,S001,...) of the source's
// 0x40 bytes; the tail jump keeps a0 / a1 as they are.
GT_FUNCTION(0x08B56674u, func_08B56674, Word, (Game &game, u32 a0, u32 source)) {
    for (u32 column = 0u; column != 4u; ++column)
        for (u32 row = 0u; row != 4u; ++row)
            vfpu::load_scalar(game.rt, game.ctx, column + row * 0x20u, source + 0x10u * column + 4u * row);
    return func_08B5661C(game, a0);
}

// 0x08B566E0 (a1 = four matrix columns): loads VFPU C000..C030 from a1 and tail calls func_08B5661C.
GT_FUNCTION(0x08B566E0u, func_08B566E0, Void, (Game &game, u32 a0, u32 matrix)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 0u, column, matrix + 0x10u * column);
    func_08B5661C(game, a0);
}

// (a0, out, a2, a3, t0): the matrix 0x08B56FAC(a0, t0, a3 & 0xFF) returns, written to the unaligned `out`, as it is
// when the low byte of a2 is 0, else transposed.
GT_FUNCTION(0x08B566F8u, func_08B566F8, Void, (Game &game, u32 self, u32 out, u32 a2, u32 a3, u32 source)) {
    const u32 transpose = a2 & 0xFFu;
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x10u);
    const u32 matrix = func_08B56FAC(game, self, source, flag);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, matrix + 0x10u * column);
    // C000.. are registers 0..3, the rows R000.. are 0x20..0x23.
    const u32 first = transpose != 0u ? 0x20u : 0x00u;
    for (u32 line = 0u; line < 4u; ++line) {
        vfpu::store_quad_left(game.rt, game.ctx, first + line, out + 0x10u * line + 0xCu);
        vfpu::store_quad_right(game.rt, game.ctx, first + line, out + 0x10u * line);
    }
}

// ---- 0x08B567B0: the 0x40-byte record selected by a0->+0xD10 at a0 + 0xD00 is copied to a1 (a column a row at a time,
// svl/svr); v0 = a0 + the index * 4. ----
GT_FUNCTION(0x08B567B0u, func_08B567B0, Void, (Game &game, u32 self, u32 destination)) {
    const u32 index = word(game, self + 0xD10u);
    const u32 slot = self + index * 4u;
    const u32 source = word(game, slot + 0xD00u);
    ; // lw $v1, 0xD00($v0): v1 stays the record pointer at exit
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, source);
    vfpu::load_column(game.rt, game.ctx, 0u, 1u, source + 0x10u);
    vfpu::load_column(game.rt, game.ctx, 0u, 2u, source + 0x20u);
    vfpu::load_column(game.rt, game.ctx, 0u, 3u, source + 0x30u);
    vfpu::store_quad_left(game.rt, game.ctx, 0u, destination + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 0u, destination);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, destination + 0x1Cu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, destination + 0x10u);
    vfpu::store_quad_left(game.rt, game.ctx, 2u, destination + 0x2Cu);
    vfpu::store_quad_right(game.rt, game.ctx, 2u, destination + 0x20u);
    vfpu::store_quad_left(game.rt, game.ctx, 3u, destination + 0x3Cu);
    vfpu::store_quad_right(game.rt, game.ctx, 3u, destination + 0x30u);
}

GT_FUNCTION(0x08B567F4u, func_08B567F4, Void, (Game &game, u32 a0)) {
    func_08B567B0(game, hot::kGuCommandBlock, a0);
}

// a0 = the object, a1 = a matrix: copies it to the current entry ([a0 + 0xD00 + 4 * [a0 + 0xD10]]) and merges the
// dirty bits of +0xD20 / +0xD24 into +0xD18 / +0xD1C.
GT_FUNCTION(0x08B56804u, func_08B56804, DoubleWord, (Game &game, u32 self, u32 source)) {
    const u32 depth = word(game, self + 0xD10u);
    u32 low = word(game, self + 0xD18u);
    u32 high = word(game, self + 0xD1Cu);
    const u32 extraLow = word(game, self + 0xD20u);
    const u32 extraHigh = word(game, self + 0xD24u);
    low |= extraLow;
    high |= extraHigh;
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, source + 0x10u * column);
    put(game, self + 0xD18u, low);
    put(game, self + 0xD1Cu, high);
    const u32 target = word(game, depth * 4u + self + 0xD00u);
    for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, column, target + 0x10u * column);
    return pair(low, high);
}

// func_08B56804 for a source that need not be 16-byte aligned: sixteen lv.s.
GT_FUNCTION(0x08B56858u, func_08B56858, Word, (Game &game, u32 self, u32 source)) {
    const u32 depth = word(game, self + 0xD10u);
    u32 low = word(game, self + 0xD18u);
    u32 high = word(game, self + 0xD1Cu);
    const u32 extraLow = word(game, self + 0xD20u);
    const u32 extraHigh = word(game, self + 0xD24u);
    const u32 target = word(game, depth * 4u + self + 0xD00u);
    low |= extraLow;
    high |= extraHigh;
    for (u32 column = 0u; column < 4u; ++column)
        for (u32 row = 0u; row < 4u; ++row)
            vfpu::load_scalar(game.rt, game.ctx, column + row * 0x20u, source + 0x10u * column + 4u * row);
    put(game, self + 0xD18u, low);
    put(game, self + 0xD1Cu, high);
    for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, column, target + 0x10u * column);
    return low;
}

// func_08B568DC(matrix = a0): the graphics library's flag word D_08D6CE6C gets bit 2 and the tail jump func_08B56858(0x08D6D0E0, matrix) follows (v1 = 0x08D6CE00, v0 = the new flags).
GT_FUNCTION(0x08B568DCu, func_08B568DC, Word, (Game &game, u32 matrix)) {
    const u32 flags = word(game, hot::kGuFlags) | 2u;
    put(game, hot::kGuFlags, flags);
    return func_08B56858(game, hot::kGuCommandBlock, matrix);
}

// ---- 0x08B56960: copies the 0x40-byte record a0->+0xD10 selects at a0 + 0xD00 to its +0x40 and advances the
// pointer; v0 = the new pointer. The four quad columns stay in C000-C030, as the original leaves them. ----
GT_FUNCTION(0x08B56960u, func_08B56960, Word, (Game &game, u32 self)) {
    const u32 index = word(game, self + 0xD10u);
    const u32 slot = self + 0xD00u + index * 4u;
    const u32 source = word(game, slot);
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, source);
    vfpu::load_column(game.rt, game.ctx, 0u, 1u, source + 0x10u);
    vfpu::load_column(game.rt, game.ctx, 0u, 2u, source + 0x20u);
    vfpu::load_column(game.rt, game.ctx, 0u, 3u, source + 0x30u);
    const u32 next = source + 0x40u;
    vfpu::store_quad(game.rt, game.ctx, 0u, source + 0x40u);
    vfpu::store_quad(game.rt, game.ctx, 1u, source + 0x50u);
    vfpu::store_quad(game.rt, game.ctx, 2u, source + 0x60u);
    vfpu::store_quad(game.rt, game.ctx, 3u, source + 0x70u);
    put(game, slot, next);
    // The asm leaves a0 = the slot (after `addu a0, a0, v0`) and v1 = the record it loaded.
    return next;
}

GT_FUNCTION(0x08B569A0u, func_08B569A0, Word, (Game &game)) {
    return func_08B56960(game, hot::kGuCommandBlock);
}

// Caches the index a1 at +0xD10. When it changes, the halfword of table 0x08C9566C (index 2*a1) goes to +0xD20 and +0xD22 and
// the word of table 0x08C9565C (index 4*a1) to +0xD24. v0 = that word (its address when unchanged), v1 = the halfword (or 0x08C9566C).
GT_FUNCTION(0x08B569ACu, func_08B569AC, Void, (Game &game, u32 self, u32 index)) {
    const u32 cached = word(game, self + 0xD10u);
    const u32 word_entry = (index << 2) + 0x08C9565Cu;
    const u32 half_entry = (index << 1) + 0x08C9566Cu;
    if (index != cached) {
        const u32 half = u16_at(game, half_entry);
        const u32 value = word(game, word_entry);
        put(game, self + 0xD10u, index);
        put16(game, self + 0xD20u, half);
        put(game, self + 0xD20u + 4u, value);
        put16(game, self + 0xD20u + 2u, half);
    }
}

// func_08B56A00(x): func_08B569AC(block, x); func_08B569A0(): func_08B56960(block); func_08B567F4(x): func_08B567B0(block, x).
GT_FUNCTION(0x08B56A00u, func_08B56A00, Void, (Game &game, u32 a0)) {
    func_08B569AC(game, hot::kGuCommandBlock, a0);
}

GT_FUNCTION(0x08B56A10u, func_08B56A10, Void, (Game &game, u32 a0)) {
    float kept_f0 = 0.0f;
    kept_f0 = float_at(game, 0x08CB61B8u);
    put(game, a0 + 0x10u, 0u);
    put(game, a0, bits_of(kept_f0));
    kept_f0 = float_at(game, 0x08CB61BCu);
    put(game, a0 + 4u, bits_of(kept_f0));
}

// a0 = the object: copies the matrix at [a0 + 0xD00] to +0x700 and sets the dirty bits 0x01C001C0 / 0x01C00180.
GT_FUNCTION(0x08B56A30u, func_08B56A30, DoubleWord, (Game &game, u32 self)) {
    u32 high = word(game, self + 0xD1Cu);
    u32 low = word(game, self + 0xD18u);
    const u32 source = word(game, self + 0xD00u);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, source + 0x10u * column);
    low |= 0x01C001C0u;
    high |= 0x01C00180u;
    vfpu::store_quad(game.rt, game.ctx, 0x00u, self + 0x700u);
    put(game, self + 0xD18u, low);
    vfpu::store_quad(game.rt, game.ctx, 0x01u, self + 0x710u);
    vfpu::store_quad(game.rt, game.ctx, 0x02u, self + 0x720u);
    put(game, self + 0xD1Cu, high);
    vfpu::store_quad(game.rt, game.ctx, 0x03u, self + 0x730u);
    return pair(low, high);
}

// 0x08B56A88: when bit 9 is set, 0x08B55E30 builds a matrix in the frame from (0, f1, f2, 0, f3, f4) = the floats at +0xD30 /
// +0xD34 / +0xD28 / +0xD2C; its fourth column gains the third column times *(+0xD38), the third column becomes zero and the
// result is stored at +0x7C0. v0 is block + 0x7C0 either way.
GT_FUNCTION(0x08B56A88u, func_08B56A88, Word, (Game &game, u32 block)) {
    constexpr u32 kPendingHigh = 0xD1Cu;
    Frame frame(game, 0x50u);
    const float next_f0 = 0.0f;
    const float next_f3 = 0.0f;
    const u32 flags = word(game, block + kPendingHigh);
    if ((flags & 0x200u) != 0u) {
        const float next_f1 = float_at(game, block + 0xD30u);
        const float next_f2 = float_at(game, block + 0xD34u);
        const float next_f4 = float_at(game, block + 0xD28u);
        const float next_f5 = float_at(game, block + 0xD2Cu);
        put(game, block + kPendingHigh, flags & ~0x200u);
        func_08B55E30(game, frame.at(0u), next_f0, next_f1, next_f2, next_f3, next_f4, next_f5);
        {
            u32 address = frame.at(0u);
            for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 0u, column, address + 16u * column);
        }
        vfpu::load_scalar(game.rt, game.ctx, 4u, block + 0xD38u);
        vfpu::scale(game.ctx, 4u, 2u, 4u, 4u);
        vfpu::vector_init(game.ctx, 2u, 4u, false);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 3u, 3u, 4u, 4u);
        {
            u32 address = block + 0x7C0u;
            for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
        }
    }
    return block + 0x7C0u;
}

GT_FUNCTION(0x08B56B10u, func_08B56B10, Word, (Game &game, u32 block)) {
    constexpr u32 kPendingHigh = 0xD1Cu;
    const u32 flags = word(game, block + kPendingHigh);
    if ((flags & 0x1000u) == 0u) return block + 0x880u;
    const u32 left_matrix = word(game, block + 0xD04u);
    const u32 right_matrix = word(game, block + 0xD0Cu);
    put(game, block + kPendingHigh, flags & ~0x1000u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, right_matrix + 16u * column);
    vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
    {
        u32 address = block + 0x880u;
        for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
    }
    return block + 0x880u;
}

// 0x08B56B70: initialises the state block: the pointer table (+0xD00 the block, +0xD04 / +0xD08 / +0xD0C the matrices at +0x400 /
// +0x500 / +0x580), sixteen words cleared from +0xD3C, the pending and merge words, the stack index, 0x08B56A10 on +0xD28 / +0xD20,
// and the identity in the three matrices at +0x8C0, +0x700 and +0xA80 and in the one at +0x730.
GT_FUNCTION(0x08B56B70u, func_08B56B70, Void, (Game &game, u32 block)) {
    constexpr u32 kSlotTable = 0xD00u;
    constexpr u32 kPendingLow = 0xD18u;
    constexpr u32 kPendingHigh = 0xD1Cu;
    constexpr u32 kStackIndex = 0xD10u;
    Frame frame(game, 0x10u);
    put(game, block + 0xD04u, block + 0x400u);
    put(game, block + 0xD08u, block + 0x500u);
    put(game, block + 0xD0Cu, block + 0x580u);
    put(game, block + kSlotTable, block);
    for (u32 index = 0u; index != 16u; ++index) put(game, block + 0xD3Cu + 4u * index, 0u);
    put(game, block + kPendingLow, 0u);
    put(game, block + kPendingHigh, 0u);
    put(game, block + kStackIndex, 0u);
    put16(game, block + 0xD20u, 0xCB1u);
    put(game, block + 0xD24u, 0x0CB10CB0u);
    put16(game, block + 0xD22u, 0xCB1u);
    func_08B56A10(game, block + 0xD28u);
    vfpu::matrix_init(game.ctx, 0u, 4u, 3u);
    for (unsigned column = 0u; column < 4u; ++column) {
        vfpu::store_quad(game.rt, game.ctx, column, block + 0x8C0u + 16u * column);
        vfpu::store_quad(game.rt, game.ctx, column, block + 0x700u + 16u * column);
        vfpu::store_quad(game.rt, game.ctx, column, block + 0xA80u + 16u * column);
    }
}

GT_FUNCTION(0x08B56C34u, func_08B56C34, Word, (Game &game, u32 block)) {
    constexpr u32 kPendingHigh = 0xD1Cu;
    const u32 flags = word(game, block + kPendingHigh);
    if ((flags & 0x10u) == 0u) return block + 0x680u;
    const u32 left_matrix = word(game, block + 0xD04u);
    const u32 right_matrix = word(game, block + 0xD00u);
    put(game, block + kPendingHigh, flags & ~0x10u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, right_matrix + 16u * column);
    vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
    {
        u32 address = block + 0x680u;
        for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
    }
    return block + 0x680u;
}

GT_FUNCTION(0x08B56C94u, func_08B56C94, Word, (Game &game, u32 block)) {
    constexpr u32 kPendingHigh = 0xD1Cu;
    const u32 flags = word(game, block + kPendingHigh);
    if ((flags & 0x20u) == 0u) return block + 0x6C0u;
    const u32 left_matrix = word(game, block + 0xD08u);
    const u32 right_matrix = word(game, block + 0xD00u);
    put(game, block + kPendingHigh, flags & ~0x20u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, right_matrix + 16u * column);
    vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
    {
        u32 address = block + 0x6C0u;
        for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
    }
    return block + 0x6C0u;
}

// 0x08B56CF4: when bit 8 is set, matrix at +0x780 = *(+0xD04) x the matrix at +0x700 (vmmul M000, E200, M100).
GT_FUNCTION(0x08B56CF4u, func_08B56CF4, Word, (Game &game, u32 block)) {
    constexpr u32 kPendingHigh = 0xD1Cu;
    const u32 flags = word(game, block + kPendingHigh);
    if ((flags & 0x100u) == 0u) return block + 0x780u;
    const u32 left_matrix = word(game, block + 0xD04u);
    {
        u32 address = block + 0x700u;
        for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, address + 16u * column);
    }
    put(game, block + kPendingHigh, flags & ~0x100u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
    vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
    {
        u32 address = block + 0x780u;
        for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
    }
    return block + 0x780u;
}

// 0x08B56D4C (a0 = object): with bit 10 of the word at +0xD1C set, clears it, takes the matrix 0x08B56A88(object) and the
// one at *(object + 0xD00), multiplies them (vmmul.q M000, E200, M100) and stores the four columns at +0x840 .. +0x870;
// v0 = object + 0x800 either way. The earlier draft loaded the second matrix into C000..C030 instead of C100..C130 and
// multiplied M200 (the untransposed operand), so C000 and the stored matrix came out zero.
GT_FUNCTION(0x08B56D4Cu, func_08B56D4C, Word, (Game &game, u32 self)) {
    constexpr u32 kTransposedMatrix2 = 0x28u;
    Frame frame(game, 0x10u);
    const u32 flags = word(game, self + 0xD1Cu);
    const u32 cleared = flags & ~0x400u;
    ;  // `ins $v1, $zero, 10, 1`, in the branch's delay slot
    if ((flags & 0x400u) != 0u) {
        put(game, self + 0xD1Cu, cleared);  // the jal's delay slot
        const u32 matrix = func_08B56A88(game, self);
        for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 8u + column, matrix + 0x10u * column);
        const u32 other = word(game, self + 0xD00u);
        for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, other + 0x10u * column);
        vfpu::matrix_multiply(game.ctx, 0u, kTransposedMatrix2, 4u, 4u);
        for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, column, self + 0x840u + 0x10u * column);
    }
    return self + 0x800u;
}

GT_FUNCTION(0x08B56DC0u, func_08B56DC0, Word, (Game &game, u32 block)) {
    constexpr u32 kPendingHigh = 0xD1Cu;
    const u32 flags = word(game, block + kPendingHigh);
    if ((flags & 0x800u) == 0u) return block + 0x840u;
    const u32 left_matrix = word(game, block + 0xD0Cu);
    const u32 right_matrix = word(game, block + 0xD00u);
    put(game, block + kPendingHigh, flags & ~0x800u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, right_matrix + 16u * column);
    vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
    {
        u32 address = block + 0x840u;
        for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
    }
    return block + 0x840u;
}

// 0x08B56F34: when bit 7 is set, matrix at +0x740 = (0x08B56EC0(block, 6) matrix) x *(+0xD00); v0 is block + 0x740 either way.
GT_FUNCTION(0x08B56F34u, func_08B56F34, Word, (Game &game, u32 block)) {
    constexpr u32 kPendingHigh = 0xD1Cu;
    constexpr u32 kSlotTable = 0xD00u;
    Frame frame(game, 0x10u);
    const u32 flags = word(game, block + kPendingHigh);
    if ((flags & 0x80u) != 0u) {
        put(game, block + kPendingHigh, flags & ~0x80u);
        const u32 left_matrix = func_08B56EC0(game, block, 6u);
        for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
        {
            u32 address = word(game, block + kSlotTable);
            for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, address + 16u * column);
        }
        vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
        {
            u32 address = block + 0x740u;
            for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
        }
    }
    return block + 0x740u;
}

GT_FUNCTION(0x08B56FACu, func_08B56FAC, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 next_a2 = a2 & (0xFFu);
    return call_address(game, next_a2 == 0u ? 0x08B56E20u : 0x08B56EC0u, {a0, a1, next_a2}).v0;
}

GT_FUNCTION(0x08B56FC8u, func_08B56FC8, Void, (Game &)) {
}

GT_FUNCTION(0x08B56FD0u, func_08B56FD0, Void, (Game &)) {
}

// 0x08B56FD8 (a0 = a 4x4 float matrix, with the rows at +0, +4 ... +0x2C): copies twelve of its floats into a frame
// block with the constant at 0x08CB61C0 and three zeroed words, then calls 0x08B566BC with that block and a1..a3.
GT_FUNCTION(0x08B56FD8u, func_08B56FD8, Word, (Game &game, u32 mat)) {
    Frame frame(game, 0x50u);
    const u32 sp = frame.at(0);
    const float m00 = float_at(game, mat + 0x00u);
    const float m2c = float_at(game, mat + 0x2Cu);
    const float m10 = float_at(game, mat + 0x10u);
    const float m20 = float_at(game, mat + 0x20u);
    const float m04 = float_at(game, mat + 0x04u);
    const float m14 = float_at(game, mat + 0x14u);
    const float m24 = float_at(game, mat + 0x24u);
    const float m08 = float_at(game, mat + 0x08u);
    const float m18 = float_at(game, mat + 0x18u);
    const float m28 = float_at(game, mat + 0x28u);
    const float m0c = float_at(game, mat + 0x0Cu);
    const float m1c = float_at(game, mat + 0x1Cu);
    const float constant = float_at(game, 0x08CB61C0u);
    put_float(game, sp + 0x00u, m00);
    put_float(game, sp + 0x04u, m10);
    put_float(game, sp + 0x08u, m20);
    put(game, sp + 0x0Cu, 0u);
    put_float(game, sp + 0x10u, m04);
    put_float(game, sp + 0x14u, m14);
    put_float(game, sp + 0x18u, m24);
    put(game, sp + 0x1Cu, 0u);
    put_float(game, sp + 0x20u, m08);
    put_float(game, sp + 0x24u, m18);
    put_float(game, sp + 0x28u, m28);
    put(game, sp + 0x2Cu, 0u);
    put_float(game, sp + 0x30u, m0c);
    put_float(game, sp + 0x34u, m1c);
    put_float(game, sp + 0x38u, m2c);
    put_float(game, sp + 0x3Cu, constant);
    return func_08B566BC(game, sp);
}

GT_FUNCTION(0x08B5706Cu, func_08B5706C, Void, (Game &)) {
}

GT_FUNCTION(0x08B57074u, func_08B57074, Void, (Game &)) {
}

GT_FUNCTION(0x08B5707Cu, func_08B5707C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B57084u, func_08B57084, Void, (Game &)) {
}

GT_FUNCTION(0x08B5708Cu, func_08B5708C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B57094u, func_08B57094, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B5709Cu, func_08B5709C, Void, (Game &)) {
}

GT_FUNCTION(0x08B570A4u, func_08B570A4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570ACu, func_08B570AC, Void, (Game &)) {
}

GT_FUNCTION(0x08B570B4u, func_08B570B4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570BCu, func_08B570BC, Void, (Game &)) {
}

GT_FUNCTION(0x08B570C4u, func_08B570C4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570CCu, func_08B570CC, Void, (Game &)) {
}

GT_FUNCTION(0x08B570D4u, func_08B570D4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570DCu, func_08B570DC, Void, (Game &)) {
}

GT_FUNCTION(0x08B570E4u, func_08B570E4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570ECu, func_08B570EC, Void, (Game &)) {
}

GT_FUNCTION(0x08B570F4u, func_08B570F4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570FCu, func_08B570FC, Void, (Game &)) {
}

GT_FUNCTION(0x08B57104u, func_08B57104, Void, (Game &)) {
}

GT_FUNCTION(0x08B5710Cu, func_08B5710C, Void, (Game &)) {
}

GT_FUNCTION(0x08B57114u, func_08B57114, Void, (Game &)) {
}

// func_08B5711C(mask) / func_08B57138(mask): clears the bits of `mask` in the word +0x48 / +0x278 of the state.
GT_FUNCTION(0x08B5711Cu, func_08B5711C, Void, (Game &game, u32 a0)) {
    put(game, hot::kGuState + 72u, word(game, hot::kGuState + 72u) & ~a0);
}

// Clears a flag byte of record a0 (40 bytes each).
GT_FUNCTION(0x08B5718Cu, func_08B5718C, Word, (Game &game, u32 a0)) {
    const u32 record = a0 * 40u + 0x08D6CE0Cu;
    put8(game, record - 0xE12u, 0u);
    return 0x08D6CE0Cu;
}

// func_08B571AC(mask): sets the bits of `mask` in the word +0x44 and bit 0 of the flags.
GT_FUNCTION(0x08B571ACu, func_08B571AC, Void, (Game &game, u32 a0)) {
    const u32 mask = word(game, hot::kGuState + 68u), flags = word(game, hot::kGuFlags);
    put(game, hot::kGuFlags, flags | 1u);
    put(game, hot::kGuState + 68u, mask | a0);
}

// func_08B571F4(values): appends four display-list words (commands 226..229) to the graphics library's list: command << 24 | the four values at
// values + 16 i + {12, 8, 4, 0}, each clamped to -8..7 and kept to 4 bits, in nibbles 3..0. The list pointer advances by 16; v0 = the library state.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a value below -8 or above 7 (the clamps).
GT_FUNCTION(0x08B571F4u, func_08B571F4, Void, (Game &game, u32 values)) {
    u32 list = word(game, hot::kGuListPointer);
    const auto nibble = [&](u32 at) {
        s32 v = static_cast<s32>(word(game, at));
        if (v < -8) v = -8;
        if (v > 7) v = 7;
        return static_cast<u32>(v) & 0xFu;
    };
    for (u32 command = 226u; command != 230u; ++command) {
        const u32 packed = (command << 24) | (nibble(values + 12u) << 12) | (nibble(values + 8u) << 8) |
                                     (nibble(values + 4u) << 4) | nibble(values);
        put(game, list, packed);
        values += 16u;
        list += 4u;
    }
    put(game, hot::kGuListPointer, list);
}

// func_08B57278(a, b): state +0x23C = a code from (a, b), bit 9 of the flags.
GT_FUNCTION(0x08B57278u, func_08B57278, Void, (Game &game, u32 a, u32 b)) {
    u32 code;
    if (a == 2u) code = 0u;  // the original branches straight to the store of 0
    else if (b == 1u) code = 2u;
    else if (b == 0u) code = 1u;
    else if (b == 2u) code = 3u;
    else if (b == 4u) code = 4u;
    else code = 0u;
    const u32 flags = word(game, hot::kGuFlags) | 512u;
    put(game, hot::kGuState + 572u, code);
    put(game, hot::kGuFlags, flags);
}

// Forwards with the third argument, an integer, as a float.
GT_FUNCTION(0x08B57300u, func_08B57300, Word, (Game &game, u32 a0, u32, u32 a2)) {
    const float next_f0 = static_cast<float>(static_cast<s32>(a2));
    return func_08B572C8(game, a0, next_f0);
}

// 0x08B57714: appends the two-word command built from a1 to the display list at a0 + 0x5C and stores a1 at
// a0 + 0x244; v0 = the first command word (0x5C prefix).
GT_FUNCTION(0x08B57714u, func_08B57714, Word, (Game &game, u32 self, u32 value)) {
    const u32 pointer = word(game, self + 0x5Cu);
    const u32 first = 0x5C000000u | (value & 0xFFFFFFu);
    const u32 second = 0x5D000000u | ((value >> 24) & 0xFFu);
    put(game, self + 0x244u, value);
    put(game, pointer, first);
    put(game, pointer + 4u, second);
    put(game, self + 0x5Cu, pointer + 8u);
    return first;
}

// func_08B57744(): func_08B57714(state) (tail call).
GT_FUNCTION(0x08B57744u, func_08B57744, Void, (Game &game, u32, u32 a1)) {
    func_08B57714(game, hot::kGuState, a1);
}

// func_08B57780(a0, a1): func_08B57714(state, func_08B57E68(a1)) (a tail call).
GT_FUNCTION(0x08B57780u, func_08B57780, Void, (Game &game, u32, u32 a1)) {
    const Frame original_frame(game, 0x10u);
    const u32 value = func_08B57E68(game, a1);
    func_08B57714(game, hot::kGuState, value);
}

// 0x08B577A8: a1's four words are packed by func_08B57F14, then written into the graphics library's state block (+0x5C / +0x244).
GT_FUNCTION(0x08B577A8u, func_08B577A8, Word, (Game &game, u32, u32 a1)) {
    u32 packed;
    {
        Frame frame(game, 0x10u);
        packed = func_08B57F14(game, a1);
    }
    return func_08B57714(game, hot::kGuState, packed);
}

// func_08B57820(a, kind, c): kind 1 -> code 144, 0 -> 143, 4 -> 145 (another kind returns 4); then func_08B577D0(kGuState, code, a - 101, c)
// (tail call; v0 = 1 for kind 0 or 1, 4 for kind 4).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a kind other than 0, 1 and 4 (returns 4).
GT_FUNCTION(0x08B57820u, func_08B57820, Void, (Game &game, u32 a, u32 kind, u32 c)) {
    u32 code;
    if (kind == 1u) {
        code = 144u;
    } else if (kind == 0u) {
        code = 143u;
    } else {
        if (kind != 4u) return;
        code = 145u;
    }
    func_08B577D0(game, hot::kGuState, code, a - 101u, c);
}

// a0 = the object, a1 = a slot index (40-byte records at +0x19C): the slot's position is the point in C000 through
// the 3x3 part of the matrix at [a0 + 0xFE0]; marks the slot set (+0x26, +0x27) and the object dirty (0x400).
GT_FUNCTION(0x08B578E8u, func_08B578E8, Void, (Game &game, u32 self, u32 a1)) {
    const u32 slot = self + a1 * 40u + 0x19Cu;
    const u32 matrix = word(game, self + 0xFE0u);
    vfpu::load_quad(game.rt, game.ctx, 0x04u, matrix);
    vfpu::load_quad(game.rt, game.ctx, 0x05u, matrix + 0x10u);
    vfpu::load_quad(game.rt, game.ctx, 0x06u, matrix + 0x20u);
    vfpu::transform(game.ctx, 0x01u, 0x24u, 0x00u, 3u, 3u);
    put8(game, slot + 0x26u, 1u);
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, slot + 0x18u);
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, slot + 0x1Cu);
    put8(game, slot + 0x27u, 1u);
    vfpu::store_scalar(game.rt, game.ctx, 0x41u, slot + 0x20u);
    const u32 flags = word(game, self + 0x6Cu) | 0x400u;
    put(game, self + 0x6Cu, flags);
}

// Appends GE command a2*3+a1 with the float f12 (top 24 bits) to the list at +0x5C.
GT_FUNCTION(0x08B57938u, func_08B57938, Void, (Game &game, u32 self, u32 a1, u32 a2, float f0)) {
    const u32 code = a2 * 3u + a1;
    const u32 bits = std::bit_cast<u32>(f0);
    const u32 list = word(game, self + 0x5Cu);
    const u32 argument_value = bits >> 8;
    const u32 command = (code << 24) | (argument_value & 0xFFFFFFu);
    put(game, list, command);
    put(game, self + 0x5Cu, list + 4u);
}

// func_08B57AB8(id, kind, value): dispatches on kind (jump table at 0x08C9573C, read from the ELF) with s = id - 0x65:
// kinds 0 / 1 / 4 tail-call func_08B577D0(state, 0x8F / 0x90 / 0x91, s, func_08B57E68(value)); 5 loads value's three
// floats into VFPU C000 and tail-calls func_08B578E8(state, s); 6-10 tail-call func_08B57968(s, kind, f12 = *value); 13 loads
// four floats and tail-calls func_08B57860(state, s); 2, 3, 11, 12 and kinds past 13 return.
GT_FUNCTION(0x08B57AB8u, func_08B57AB8, Void, (Game &game, u32 id, u32 kind, u32 value)) {
    const u32 s = id - 0x65u;
    Frame frame(game, 0x10u);
    if (kind >= 14u) return;
    switch (kind) {
    case 0u: case 1u: case 4u: {
        const u32 command = kind == 0u ? 0x8Fu : (kind == 1u ? 0x90u : 0x91u);
        const u32 result = func_08B57E68(game, value);
        frame.close();
        return func_08B577D0(game, 0x08D6CE00u, command, s, result);
    }
    case 5u:
        for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, value + 4u * row);
        frame.close();
        return func_08B578E8(game, 0x08D6CE00u, s);
    case 13u:
        for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, value + 4u * row);
        frame.close();
        return func_08B57860(game, 0x08D6CE00u, s);
    case 6u: case 7u: case 8u: case 9u: case 10u: {
        const float number = float_at(game, value);
        frame.close();
        return func_08B57968(game, s, kind, number);
    }
    default:
        return;
    }
}

// 0x08B57D40: appends one display-list command to the buffer at 0x08D6CE00: writes
// `0xCF000000 | (a0 & 0xFFFFFF)` at the current write pointer (base->[0x5C]), advances it by 4, and
// saves a0 as the previous value (base->[0x190]); returns that previous value (v0, and v1 = the command).
GT_FUNCTION(0x08B57D40u, func_08B57D40, Void, (Game &game, u32 value)) {
    const u32 base = 0x08D6CE00u;
    const u32 write = word(game, base + 0x5Cu);
    const u32 command = 0xCF000000u | (value & 0xFFFFFFu);
    const u32 next = write + 4u;
    put(game, write, command);
    put(game, base + 0x190u, value);
    put(game, base + 0x5Cu, next);
}

// func_08B57D6C(a0..): f15 = the float at 0x08CB61C8 for func_08B57E40, whose result is passed to func_08B57D40 as its only argument (a tail call).
GT_FUNCTION(0x08B57D6Cu, func_08B57D6C, Void, (Game &game, float f0, float f1, float f2)) {
    const Frame original_frame(game, 0x10u);
    const float next_f3 = float_at(game, 0x08CB61C8u);
    const u32 result = func_08B57E40(game, f0, f1, f2, next_f3);
    func_08B57D40(game, result);
}

// func_08B57D90(near, far): records both (+0x194, +0x198) and appends 0xCD000000 | bits(far) >> 8 and 0xCE000000 | bits(K / (far - near)) >> 8, K the float at 0x08CB61CC.
GT_FUNCTION(0x08B57D90u, func_08B57D90, Word, (Game &game, float near_value, float far_value)) {
    const float quotient = float_at(game, 0x08CB61CCu) / (far_value - near_value);
    const u32 list = word(game, hot::kGuListPointer);
    put(game, list, 0xCD000000u | (std::bit_cast<u32>(far_value) >> 8));
    put(game, list + 4u, 0xCE000000u | (std::bit_cast<u32>(quotient) >> 8));
    put_float(game, hot::kGuState + 408u, far_value);
    put(game, hot::kGuListPointer, list + 8u);
    put_float(game, hot::kGuState + 404u, near_value);
    return std::bit_cast<u32>(quotient);  // the last value the original moves through v0
}

// Five floats (f12..f16): f16 scales the colour (f12, f13, f14, f15) in the VFPU, then 0x08B57DF4 packs it.
GT_FUNCTION(0x08B57E10u, func_08B57E10, Word, (Game &game, float f0, float f1, float f2, float f3, float f4)) {
    const u32 first = std::bit_cast<u32>(f0);
    const u32 second = std::bit_cast<u32>(f1);
    const u32 third = std::bit_cast<u32>(f2);
    const u32 fourth = std::bit_cast<u32>(f3);
    const u32 factor = std::bit_cast<u32>(f4);
    vfpu::move_to(game.ctx, factor, 0x00u);
    vfpu::move_to(game.ctx, first, 0x01u);
    vfpu::move_to(game.ctx, second, 0x21u);
    vfpu::move_to(game.ctx, third, 0x41u);
    vfpu::move_to(game.ctx, fourth, 0x61u);
    vfpu::scale(game.ctx, 0x00u, 0x01u, 0x00u, 4u);
    return func_08B57DF4(game);
}

// 0x08B57E68 (a0 = four floats): loads them into VFPU S000..S003 (C000) and tail calls func_08B57DF4.
GT_FUNCTION(0x08B57E68u, func_08B57E68, Word, (Game &game, u32 floats)) {
    vfpu::load_scalar(game.rt, game.ctx, (0u * 0x20u), floats);
    vfpu::load_scalar(game.rt, game.ctx, (1u * 0x20u), floats + 4u);
    vfpu::load_scalar(game.rt, game.ctx, (2u * 0x20u), floats + 8u);
    vfpu::load_scalar(game.rt, game.ctx, (3u * 0x20u), floats + 0xCu);
    return func_08B57DF4(game);
}

// Packs an 8888 colour into 5551.
GT_FUNCTION(0x08B57E7Cu, func_08B57E7C, DoubleWord, (Game &, u32 colour)) {
    const u32 red = (colour >> 3) & 0x1Fu;
    const u32 green = (colour >> 11) & 0x1Fu;
    const u32 blue = (colour >> 19) & 0x1Fu;
    const u32 alpha = (colour >> 31) & 1u;
    const u32 high = blue | (alpha << 5);
    return pair(red | (green << 5) | (high << 10), high);
}

// RGBA5551 to RGBA8888.
GT_FUNCTION(0x08B57E9Cu, func_08B57E9C, Word, (Game &, u32 packed)) {
    const u32 red5 = packed & 0x1Fu;
    const u32 green5 = (packed >> 5) & 0x1Fu;
    const u32 blue5 = (packed >> 10) & 0x1Fu;
    const u32 red = ((red5 >> 2) & ~(0x1Fu << 3)) | (red5 << 3);
    const u32 green = ((green5 >> 2) & ~(0x1Fu << 3)) | (green5 << 3);
    const u32 blue = ((blue5 >> 2) & ~(0x1Fu << 3)) | (blue5 << 3);
    const u32 alpha = ((packed >> 15) & 0x1u) != 0u ? 0xFFu : 0u;
    const u32 low = (red & ~0xFF00u) | ((green & 0xFFu) << 8);
    const u32 high = (blue & ~0xFF00u) | (alpha << 8);
    return (low & 0xFFFFu) | (high << 16);
}

// Packs the top bits of four channels (negative as 0) into one colour word.
GT_FUNCTION(0x08B57EDCu, func_08B57EDC, Word, (Game &, u32 a0, u32 a1, u32 a2, u32 a3)) {
    auto channel = [](u32 value) { return static_cast<s32>(value) > 0 ? value >> 23 : 0u; };
    const u32 low = (channel(a0) & 0xFFFF00FFu) | ((channel(a1) & 0xFFu) << 8);
    const u32 high = (channel(a2) & 0xFFFF00FFu) | ((channel(a3) & 0xFFu) << 8);
    return (high << 16) | low;
}

// Calls 0x08B51F38 with s0 = the sign-extended low byte of a1; v0 = 1 unless the returned record is null, or its byte at +0xC
// is set and its sign-extended byte at +4 differs from s0.
GT_FUNCTION(0x08B57F14u, func_08B57F14, Word, (Game &game, u32 self)) {
    return func_08B57EDC(game, word(game, self), word(game, self + 4u), word(game, self + 8u), word(game, self + 0xCu));
}

} // namespace gt::game
