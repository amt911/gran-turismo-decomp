// Structured rewrites of functions from 088D6D58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For the entry `index` of `object`: when 0x088DAA8C(object) is below 0x088D9F80(object, index), says whether the entry's
// words at +0x58 / +0x5C (8 bytes per entry) are not both zero; otherwise 1.
GT_FUNCTION(0x088D6D58u, func_088D6D58, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    const s32 limit = signed_of(func_088D9F80(game, object));
    const s32 count = signed_of(func_088DAA8C(game, object));
    if (count >= limit) {
        return 1u;
    }
    const u32 entry = object + index * 8u;
    return (word(game, entry + 0x58u) | word(game, entry + 0x5Cu)) != 0u ? 1u : 0u;
}

// Acts on the 760-byte record `index` of the object (0 when the index is out of range) and returns the record's flag byte +0x2B4.
// A flagged record whose word +4 is 1 first stores the pair from 0x088D9C24 at +0x2D0 and clears the flag.
GT_FUNCTION(0x088D6ECCu, func_088D6ECC, Void, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    if (signed_of(index) < 0 || signed_of(index) >= signed_of(func_088D9F80(game, object))) {
        return;
    }
    func_088D1FBC(game, word(game, object + 0x618u), index, 0u);
    const u32 record = word(game, object + 0xC0u) + index * 760u;
    func_088DE24C(game, object, 1u, 0u);
    const u32 flag = u8_at(game, record + 0x2B4u);
    if (flag != 0u && word(game, record + 4u) == 1u) {
        put(game, record + 0x2C8u, 0u);
        const u64 pair = func_088D9C24(game, object, 0u, word(game, object + 0x90u), word(game, object + 0x94u));
        put(game, record + 0x2D0u, static_cast<u32>(pair));
        put(game, record + 0x2D4u, static_cast<u32>(pair >> 32));
        put8(game, record + 0x2B4u, 0u);
    }
    func_088D9BBC(game, object, 0u, 0u);
}

// When the object has a listener at +0x640 and the record 0x088D9B9C(object, value) has 1 at +0x1C, passes the event on to
// 0x088E46F0(listener, argument, record +0x2E4, flag). Arguments: object, argument, value, flag (low byte).
GT_FUNCTION(0x088D74DCu, func_088D74DC, Word, (Game &game, u32 object, u32 forwarded, u32 value, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    u32 listener = 0u;
    u32 detail = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 present = word(game, object + 0x640u);
        if (present == 0u) {
            return 0u;
        }
        const u32 record = func_088D9B9C(game, object, value);
        const u32 kind = word(game, record + 0x1Cu);
        if (kind != 1u) return 1u;
        listener = word(game, object + 0x640u);
        detail = word(game, record + 0x2E4u);
    }
    return func_088E46F0(game, listener, forwarded, detail, flag);
}

// When the record 0x088D9B9C(object, a1, a2) has 0 at +0x1C and 0x088E85C4(record) answers 3 or 4, goes on to
// 0x088D6A50 with the same three arguments.
GT_FUNCTION(0x088D7560u, func_088D7560, Void, (Game &game, u32 object, u32 second, u32 third)) {
    {
        Frame frame(game, 0x10u);
        const u32 record = func_088D9B9C(game, object, second);
        if (word(game, record + 0x1Cu) != 0u) return;
        const bool wanted = func_088E85C4(game, record) - 3u < 2u;
        if (!wanted) return;
    }
    func_088D6A50(game, object, second, third);
}

// Four checks on the same object with the same flag (low byte of a1): 1 only when all of them agree.
GT_FUNCTION(0x088D9B1Cu, func_088D9B1C, Void, (Game &game, u32 object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    func_088D8918(game, object, flag);
    func_088D9178(game, object, flag);
    func_088D9588(game, object, flag);
    func_088D7F94(game);
}

// Whether the race held at object + 4 has no limit for its completion type: type 0 asks the laps limit, 1 the minute
// limit, 2 is always 1, any other 0.
GT_FUNCTION(0x088D9D50u, func_088D9D50, Word, (Game &game, u32 a0)) {
    const u32 handler = a0 + 4u;
    Frame frame(game, 0x10u);
    const u32 type = RaceParameter_complete_type(game, handler);
    if (type == 1u) {
        return RaceParameter_race_limit_minute(game, handler) == 0u ? 1u : 0u;
    } else if (type == 2u) {
        return 1u;
    } else if (type == 0u) {
        return RaceParameter_race_limit_laps(game, handler) == 0u ? 1u : 0u;
    } else {
        return 0u;
    }
}

// Goes on to 0x088E7EDC with the 760-byte record `index` of the object, a3 and a2; a2 == -1 stands for the index itself.
GT_FUNCTION(0x088DA550u, func_088DA550, Void, (Game &game, u32 object, u32 index, u32 target, u32 extra)) {
    const u32 offset = index * 760u;
    const u32 record = word(game, object + 0xC0u) + offset;
    func_088E7EDC(game, record, extra, target == 0xFFFFFFFFu ? index : target);
}

// When 0x088D9F80(object, index) is non-zero, updates record `index` (760 bytes each) and looks the index up in the object
// at +0x14C; what is found goes to 0x088F8924.
GT_FUNCTION(0x088DA964u, func_088DA964, Word, (Game &game, u32 object, u32 index)) {
    u32 result = 0u;
    u32 found = 0u;
    {
        Frame frame(game, 0x10u);
        if ((result = func_088D9F80(game, object)) == 0u) return result;
        func_088E89E4(game, word(game, object + 0xC0u) + index * 760u);
        found = (result = func_088F8D58(game, word(game, object + 0x14Cu), index));
        if (found == 0u) return result;
    }
    return func_088F8924(game, found);
}

// Waits, in sleeps of 10000, until the 64-bit clock of 0x088D9C70 passes its value on entry plus `index` * 1000 (returns 0),
// or until the counter at +2 of the record at object + 0x130 reaches its limit at +0x10 (returns 1).
GT_FUNCTION(0x088DB810u, func_088DB810, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    const u64 start = func_088D9C70(game, object);
    const u64 deadline = start + static_cast<u64>(static_cast<s64>(signed_of(index * 1000u)));
    u32 record = word(game, object + 0x130u);
    while (u16_at(game, record + 2u) < u16_at(game, record + 0x10u)) {
        if (deadline < func_088D9C70(game, object)) {
            return 0u;
        }
        func_08B2E2B8(game, 10000u);
        record = word(game, object + 0x130u);
    }
    return 1u;
}

// Services the object at +0x640. When it has something pending: either marks the record at +0x130 and raises +0x5BF / +0x5C4,
// or hands the two words 0x088E48B0 wrote to the hook at +0x134 (virtual +0x3C); then 0x088E4910 closes it.
GT_FUNCTION(0x088DBE80u, func_088DBE80, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 source = word(game, object + 0x640u);
    put(game, object + 0xB0u, 0u);
    if (func_088E48DC(game, source) == 0u) return;
    if (func_088E48B0(game, word(game, object + 0x640u), frame.at(0u)) == 0u) {
        const u32 record = word(game, object + 0x130u);
        put8(game, record + 0x1Au, u8_at(game, record + 1u));
        put8(game, object + 0x5BFu, 1u);
        put(game, object + 0x5C4u, 1u);
    } else {
        const u32 hook = word(game, object + 0x134u);
        if (hook != 0u) {
            call_virtual(game, hook, 0x3Cu, {hook, frame.at(0u), word(game, frame.at(0u)), word(game, frame.at(4u))});
        }
    }
    func_088E4910(game, word(game, object + 0x640u));
}

// Forwards an event (first, second, third, fourth) of `owner` (fifth argument) to the node at owner + 0x134: second == -1 goes
// to virtual +0x1C, no third to +0x24; otherwise 0x088DC90C decides between virtual +0x20 and 0x088D74DC.
GT_FUNCTION(0x088DCBD4u, func_088DCBD4, Void, (Game &game, u32 first, u32 second, u32 third, u32 fourth, u32 owner)) {
    const u32 node = word(game, owner + 0x134u);
    if (node == 0u) return;
    if (second == 0xFFFFFFFFu) {
        const u32 table = word(game, node);
        call_address(game, word(game, table + 0x1Cu), {node, first});
        return;
    }
    const u32 flag = fourth != 0u ? 1u : 0u;
    if (third == 0u) {
        const u32 table = word(game, node);
        call_address(game, word(game, table + 0x24u), {node, first, second, flag});
        return;
    }
    u32 handled = 0u;
    {
        Frame frame(game, 0x20u);
        handled = func_088DC90C(game, owner, first);
    }
    if (handled == 0u) {
        const u32 table = word(game, node);
        call_address(game, word(game, table + 0x20u), {node, first, second, third, fourth});
        return;
    }
    func_088D74DC(game, owner, first, second, 0u);
}

// Hands record `index` (760 bytes each, table at +0xC0), the object at +0x618 and the lookup of the key at +0x14
// to 0x088E9054 with a float argument of 0.
GT_FUNCTION(0x088DCEF4u, func_088DCEF4, Word, (Game &game, u32 object, u32 index)) {
    u32 record = 0u;
    u32 target = 0u;
    u32 found = 0u;
    {
        Frame frame(game, 0x10u);
        record = word(game, object + 0xC0u) + index * 760u;
        const u32 key = word(game, object + 0x14u);
        target = word(game, object + 0x618u);
        found = func_088FE518(game, key);
    }
    // The last thing done, with the frame already closed: the original jumps there.
    return func_088E9054(game, record, target, found, 0u, 0.0f);
}

} // namespace gt::game
