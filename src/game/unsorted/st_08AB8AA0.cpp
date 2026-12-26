// Structured rewrites of functions from 08AB8AA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies the 8-byte pair at src (a1) to dst (a0) and the reversed pair to dst + 8; v0/v1 end as the second pair's low/high words.
GT_FUNCTION(0x08AB9120u, func_08AB9120, Void, (Game &game, u32 dst, u32 src)) {
    const u32 low = word(game, src);
    const u32 high = word(game, src + 4u);
    put(game, dst, low);
    put(game, dst + 4u, high);
    const u32 second_low = word(game, src + 4u);
    const u32 second_high = word(game, src);
    put(game, dst + 0xCu, second_low);
    put(game, dst + 8u, second_high);
}

// Builds the pair (a1, a2) in two stack slots and passes it to 0x08AB9120 with dst = a0.
GT_FUNCTION(0x08AB9144u, func_08AB9144, Void, (Game &game, u32 dst, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    put(game, frame.at(4u), a2);
    func_08AB9120(game, dst, frame.at(0u));
}

// Adds delta (a1) to the field at self + 8 and subtracts it from self + 0xC; returns the new field at +0xC.
GT_FUNCTION(0x08AB9168u, func_08AB9168, Void, (Game &game, u32 self, u32 delta)) {
    const u32 plus = word(game, self + 8u) + delta;
    const u32 minus = word(game, self + 0xCu) - delta;
    put(game, self + 0xCu, minus);
    put(game, self + 8u, plus);
}

// Rounds size (a1) up to 16 and, when self + 4 is null, allocates 0x08B2B4D8(0x10, size), storing the block at +4 and the size at +8.
// Returns the block, or 0 when one was already present.
GT_FUNCTION(0x08AB9448u, func_08AB9448, Word, (Game &game, u32 self, u32 a1)) {
    const u32 size = (a1 + 0xFu) & ~0xFu;
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (word(game, self + 4u) == 0u) {
        result = func_08B2B4D8(game, 0x10u, size);
        put(game, self + 8u, size);
        put(game, self + 4u, result);
    }
    return result;
}

// Tail call 0x08B1F9B4(0x08CFF988, a0 + 8).
GT_FUNCTION(0x08AB95DCu, func_08AB95DC, Word, (Game &game, u32 a0)) {
    return func_08B1F9B4(game, 0x08CFF988u, a0 + 8u);
}

// Tail call 0x08B1F7B4(0x08CFF988, a0 + 8).
GT_FUNCTION(0x08AB95ECu, func_08AB95EC, Word, (Game &game, u32 a0)) {
    return func_08B1F7B4(game, 0x08CFF988u, a0 + 8u);
}

// Walks the global list at 0x08D7717C and asks each node's object through vtable slot 0x40 with (object, a0).
// Returns 1 when any answers non-zero, else 0.
GT_FUNCTION(0x08AB9624u, func_08AB9624, Word, (Game &game, u32 argument_value)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, 0x08D7717Cu);
    if (node == 0u) {
        return 0u;
    }
    for (;;) {
        const u32 object = word(game, node + 4u);
        if (call_virtual(game, object, 0x40u, {object, argument_value}).v0 != 0u) {
            return 1u;
        }
        node = word(game, node);
        if (node == 0u) {
            return 0u;
        }
    }
}

// Walks the global list at 0x08D7717C and asks each node's object through vtable slot 0x30 with (object, a0).
// Returns 1 when any answers non-zero, else 0.
GT_FUNCTION(0x08AB98E8u, func_08AB98E8, Word, (Game &game, u32 argument_value)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, 0x08D7717Cu);
    if (node == 0u) {
        return 0u;
    }
    for (;;) {
        const u32 object = word(game, node + 4u);
        if (call_virtual(game, object, 0x30u, {object, argument_value}).v0 != 0u) {
            return 1u;
        }
        node = word(game, node);
        if (node == 0u) {
            return 0u;
        }
    }
}

// No arguments: walks the global list at 0x08D7717C, inserts each node's record into the table at 0x08CFFA10 (via 0x08B1FC10) before the
// first entry whose +8 value is not below the record's virtual +8 value, calls virtual +0x10 on every table entry, then tail-calls 0x08ABA264.
GT_FUNCTION(0x08AB9B04u, func_08AB9B04, Void, (Game &game)) {
    constexpr u32 kList = 0x08D7717Cu;
    constexpr u32 kTable = 0x08CFFA10u;
    {
        Frame frame(game, 0x20u);
        Saved saved(game.rt, game.ctx, frame, {{20u, 0x10u}, {31u, 0x18u}, {21u, 0x14u}, {19u, 0x0Cu},
                                     {18u, 0x08u}, {17u, 0x04u}, {16u, 0x00u}});
        for (u32 node = word(game, kList); node != 0u; node = word(game, node)) {
            const u32 record = word(game, node + 4u);
            const u32 value = call_virtual(game, record, 8u, {record}).v0;
            u32 entry = word(game, kTable + 4u);
            while (entry != 0u) {
                const u32 object = word(game, entry);
                const u32 other = call_virtual(game, object, 8u, {object}).v0;
                if (value < other) break;
                entry = word(game, entry + 8u);
            }
            func_08B1FC10(game, kTable, entry, record + 0xCu);
        }
        for (u32 entry = word(game, kTable + 4u); entry != 0u; entry = word(game, entry + 8u)) {
            const u32 object = word(game, entry);
            call_virtual(game, object, 0x10u, {object});
        }
    }
    func_08ABA264(game);
}

// Tail call 0x08B1F9B4(0x08CFF9BC, a0 + 8).
GT_FUNCTION(0x08AB9C28u, func_08AB9C28, Void, (Game &game, u32 a0)) {
    func_08B1F9B4(game, 0x08CFF9BCu, a0 + 8u);
}

// Tail call 0x08B1F7B4(0x08CFF9BC, a0 + 8).
GT_FUNCTION(0x08AB9C38u, func_08AB9C38, Void, (Game &game, u32 a0)) {
    func_08B1F7B4(game, 0x08CFF9BCu, a0 + 8u);
}

} // namespace gt::game
