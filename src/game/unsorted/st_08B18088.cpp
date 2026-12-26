// Structured rewrites of functions from 08B18088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Updates the counter block of this+0x182C: when func_08B1A844() is non-zero the counter this[0x1858] is cleared and
// func_08B34CA0 runs; otherwise a non-zero counter is decremented and func_08B34C1C runs. Then tail-calls func_08B34B24(block).
GT_FUNCTION(0x08B18088u, func_08B18088, Word, (Game &game, u32 self)) {
    const u32 block = self + 0x182Cu;
    Frame frame(game, 0x10u);
    func_08B34888(game, block);
    if (func_08B1A844(game) != 0u) {
        put(game, self + 0x1858u, 0u);
        func_08B34CA0(game, block);
    } else {
        const u32 count = word(game, self + 0x1858u);
        if (count != 0u) {
            put(game, self + 0x1858u, count - 1u);
            func_08B34C1C(game, block);
        }
    }
    frame.close();
    return static_cast<u32>(func_08B34B24(game, block));
}

// Maps a status code (signed) to a class: 4 for 0x80020321; 0xA for 0x80020193, 0x80020320, 0x80020323 or 0x80020324;
// 2 for 0x80020325; 0x15 otherwise. a1 is left as 0x80020000, and v0 and v1 both hold the class.
GT_FUNCTION(0x08B1830Cu, func_08B1830C, Word, (Game &, u32 code)) {
    u32 result = 0x15u;
    if (code == 0x80020321u) {
        result = 4u;
    } else if (static_cast<s32>(code) > static_cast<s32>(0x80020321u)) {
        if (static_cast<s32>(code) >= static_cast<s32>(0x80020323u) && static_cast<s32>(code) <= static_cast<s32>(0x80020324u)) {
            result = 0xAu;
        } else if (code == 0x80020325u) {
            result = 2u;
        }
    } else if (code == 0x80020193u || code == 0x80020320u) {
        result = 0xAu;
    }
    return result;
}

// Tail-calls func_08B187E4 with (1, 0xFFFF).
GT_FUNCTION(0x08B18898u, func_08B18898, Word, (Game &game)) {
    return func_08B187E4(game, 1u, 0xFFFFu);
}

// Tail-calls func_08B187E4 with (0, 0xFFFF).
GT_FUNCTION(0x08B188A4u, func_08B188A4, Word, (Game &game)) {
    return func_08B187E4(game, 0u, 0xFFFFu);
}

// Tail-calls func_08B188D4 with (1, 0xFFFF).
GT_FUNCTION(0x08B18998u, func_08B18998, Void, (Game &game)) {
    func_08B188D4(game, 1u, 0xFFFFu);
}

// Parses the signed decimal digits in [start, end) into a number: value = value * 10 + (digit - '0') for each byte.
GT_FUNCTION(0x08B18B98u, func_08B18B98, Word, (Game &game, u32 start, u32 end)) {
    u32 value = 0u;
    for (u32 cursor = start; cursor != end; ++cursor) {
        value = value * 10u + static_cast<u32>(s8_at(game, cursor)) - 0x30u;
    }
    return value;
}

// Appends node to the list at list+0xC (head +0, tail +4, count +8, node next at +4), clearing node's next.
// v0 is node+4 (0 when node is null) and v1 the new count.
GT_FUNCTION(0x08B18DC4u, func_08B18DC4, Void, (Game &game, u32 list, u32 node)) {
    const u32 tail = word(game, list + 0x10u);
    put(game, list + 0x10u, node);
    if (tail != 0u) put(game, tail + 0x4u, node);
    else put(game, list + 0xCu, node);
    const u32 next_field = node != 0u ? node + 0x4u : 0u;
    put(game, next_field, 0u);
    const u32 count = word(game, list + 0x14u) + 1u;
    put(game, list + 0x14u, count);
}

// Appends node (next at +0) to the global list at 0x08D688EC and returns the new count in v0.
GT_FUNCTION(0x08B18E40u, func_08B18E40, Void, (Game &game, u32 node)) {
    const u32 list = 0x08D688ECu;
    const u32 tail = word(game, list + 0x4u);
    put(game, list + 0x4u, node);
    if (tail != 0u) put(game, tail, node);
    else put(game, list, node);
    put(game, node, 0u);
    const u32 count = word(game, list + 0x8u) + 1u;
    put(game, list + 0x8u, count);
}

// Walks the list at 0x08D688FC (next at +4) and returns the first node whose virtual +0x14 returns key, or 0.
GT_FUNCTION(0x08B18F18u, func_08B18F18, Word, (Game &game, u32 key)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D688FCu); node != 0u; node = word(game, node + 4u)) {
        const u32 id = call_virtual(game, node, 0x14u, {node}).v0;
        if (id == key) {
            return node;
        }
    }
    return 0u;
}

// Walks the list at 0x08D688FC (next at +4, payload at +8) and returns the first node whose payload compares equal to key
// (guest::strcmp returns 0), or 0 when the list ends.
GT_FUNCTION(0x08B18FA8u, func_08B18FA8, Word, (Game &game, u32 key)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D688FCu); node != 0u; node = word(game, node + 4u)) {
        if (gt_libc_strcmp(game, word(game, node + 8u), key) == 0u) {
            return node;
        }
    }
    return 0u;
}

// Calls func_08B19354 on the pointer stored at *slot and returns its result when non-zero, otherwise 0.
GT_FUNCTION(0x08B1935Cu, func_08B1935C, Word, (Game &game, u32 slot, u32 a1)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 object = word(game, slot);
    if (object != 0u) {
        if ((result = func_08B19354(game, object, a1)) != 0u) return result;
    }
    return 0u;
}

// Tail-calls func_08B19A8C with (1, 0xFFFF).
GT_FUNCTION(0x08B19DBCu, func_08B19DBC, Word, (Game &game)) {
    return func_08B19A8C(game, 1u, 0xFFFFu);
}

} // namespace gt::game
