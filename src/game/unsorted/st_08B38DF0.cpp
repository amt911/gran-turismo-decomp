// Structured rewrites of functions from 08B38DF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B38DF0 {

using namespace gt::game::structured;

namespace {

// The first active node in the slots after `index` of a four-slot map (values at +0, flags at +0x20), or 0.
static u32 first_active_after_639(Runtime &rt, u32 map, u32 index, u32 count) {
    for (u32 next = index + 1u; next < 4u; ++next) {
        if (signed_of(next) < signed_of(count) && signed_of(next) >= 0 && u8_at(rt, map + 0x20u + next) != 0u) {
            const u32 node = word(rt, map + next * 4u);
            if (node != 0u) return node;
        }
    }
    return 0u;
}

} // namespace

} // namespace st_08B38DF0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B38DF0;

// Destructor of `object`: releases the members at +0x1C and +0x14 and the counted buffer at +0x10, then runs
// 0x08B64654 on the object.
GT_FUNCTION(0x08B38DF0u, func_08B38DF0, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CDA928u);
        func_08C50CCC(game, object + 0x1Cu);
        func_08C50CCC(game, object + 0x14u);
        const u32 buffer = word(game, object + 0x10u);
        put(game, object + 0xCu, 0x08CDA8F8u);
        if (buffer != 0u) {
            const u32 references = word(game, buffer + 4u) - 1u;
            put(game, buffer + 4u, references);
            if (references == 0u) call_pointer(game, word(game, word(game, buffer) + 4u), {buffer});
        }
        put(game, object, 0x08CD9428u);
    }
    func_08B64654(game, object);
}

// Builds `object` from `source` with 0x08B3DF80(object, source, 2, 1), then runs the hook at 0x08D694F0, if set, with
// (object, source, 1).
GT_FUNCTION(0x08B3A584u, func_08B3A584, Word, (Game &game, u32 object, u32 source)) {
    {
        Frame frame(game, 0x10u);
        func_08B3DF80(game);
    }
    const u32 hook = word(game, 0x08D694F0u);
      // the high half of the hook's address
    if (hook != 0u) return call_address(game, hook, {object, source, 1u}).v0;
    return 0x08D70000u;
}

// Initialises `object`: field +0x10 = 1000, the half at +0x28 = -1, the 0x20 bytes at +0x34 and the other fields zeroed.
GT_FUNCTION(0x08B3E280u, func_08B3E280, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, object + 0x10u, 1000u);
    put(game, object + 0x18u, 0u);
    put(game, object + 0x20u, 0u);
    put(game, object + 0x1Cu, 0u);
    put(game, object + 0x24u, 0u);
    put16(game, object + 0x28u, 0xFFFFu);
    put16(game, object, 0u);
    put(game, object + 4u, 0u);
    put8(game, object + 8u, 0u);
    put(game, object + 0xCu, 0u);
    put8(game, object + 0x14u, 0u);
    put8(game, object + 0x15u, 0u);
    put(game, object + 0x2Cu, 0u);
    put(game, object + 0x30u, 0u);
    result = gt_libc_memset(game, object + 0x34u, 0u, 0x20u);
    put(game, object + 0x5Cu, 0u);
    put(game, object + 0x54u, 0u);
    put(game, object + 0x58u, 0u);
    return result;
}

// Resets `object`: the words at +8 and +0xC become -1, 0x08B3F838 clears the member at +0x12, the rest is zeroed.
GT_FUNCTION(0x08B3E788u, func_08B3E788, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    put(game, object + 0xCu, 0xFFFFFFFFu);
    put(game, object + 8u, 0xFFFFFFFFu);
    put16(game, object, 0u);
    put16(game, object + 2u, 0u);
    put8(game, object + 4u, 0u);
    put8(game, object + 5u, 0u);
    put16(game, object + 0x10u, 0u);
    func_08B3F838(game, object + 0x12u);
    put(game, object + 0x48u, 0u);
    put(game, object + 0x4Cu, 0u);
    put(game, object + 0x28u, 0u);
    for (u32 offset = 0x30u; offset <= 0x44u; offset += 4u) put(game, object + offset, 0u);
    return 0u;
}

// Clears the two 0x320-byte blocks of `object` and the two words at +0x640 and +0x644.
GT_FUNCTION(0x08B3E8B4u, func_08B3E8B4, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    gt_libc_memset(game, object, 0u, 0x320u);
    result = gt_libc_memset(game, object + 0x320u, 0u, 0x320u);
    put(game, object + 0x644u, 0u);
    put(game, object + 0x640u, 0u);
    return result;
}

// Copies the first 0x320 bytes of `object` to +0x320, then selection-sorts the 8-byte entries there (count at +0x644,
// all but the last position) so that the largest sign-extended low word comes first.
GT_FUNCTION(0x08B3E908u, func_08B3E908, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 entries = object + 0x320u;
    for (u32 offset = 0u; offset != 0x320u; offset += 4u) put(game, entries + offset, word(game, object + offset));
    const u32 count = word(game, object + 0x644u);
    const s32 last = signed_of(count - 1u);
    if (last <= 0) {
        return;
    }
    u32 index = 0u;
    do {
        const u32 slot = entries + index * 8u;
        const u32 low = word(game, slot);
        const u32 high = word(game, slot + 4u);
        u32 position = index;
        u32 best_low = low;
        s32 best_high = signed_of(low) >> 31;
        if (signed_of(index + 1u) < signed_of(count)) {
            for (u32 scan = index + 1u; scan != count; ++scan) {
                const s32 other_high = s32_at(game, entries + scan * 8u + 4u);
                const u32 other_low = word(game, entries + scan * 8u);
                if (best_high < other_high || (best_high == other_high && best_low < other_low)) {
                    best_low = other_low;
                    best_high = signed_of(other_low) >> 31;
                    position = scan;
                }
            }
        }
        const u32 target = entries + position * 8u;
        put(game, target, low);
        put(game, target + 4u, high);
        put(game, slot, best_low);
        put(game, slot + 4u, static_cast<u32>(best_high));
        ++index;
    } while (signed_of(index) < last);
}

// Forwards to the handler at object+0xC, if any, with (a1, a2, word at object+0x14); returns the object otherwise.
GT_FUNCTION(0x08B3ED00u, func_08B3ED00, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    const u32 handler = word(game, object + 0xCu);
    if (handler != 0u) {
        call_address(game, handler, {a1, a2, word(game, object + 0x14u)});
    }
}

// Forwards to the handler at object+0x10, if any, with (a1, a2, word at object+0x14); returns the object otherwise.
GT_FUNCTION(0x08B3ED24u, func_08B3ED24, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    const u32 handler = word(game, object + 0x10u);
    if (handler != 0u) {
        call_address(game, handler, {a1, a2, word(game, object + 0x14u)});
    }
}

// Removes `key` from a four-slot map (nodes at +0, keys at +0x10, active bytes at +0x20, count +0x24, used +0x28,
// owner +0x2C): unlinks the node from its neighbours and hands node[0] and then the node to 0x08B2CE7C.
GT_FUNCTION(0x08B3F4D0u, func_08B3F4D0, Void, (Game &game, u32 map, u32 key)) {
    Frame frame(game, 0x10u);
    const u32 count = word(game, map + 0x24u);
    if (count == 0u) return;
    u32 index = 0u;
    for (;;) {
        const u32 active = u8_at(game, map + 0x20u + index);
        u32 seen = active;
        if (active != 0u) {
            seen = word(game, map + 0x10u + index * 4u);
            if (key == seen) break;
        }
        ++index;
        if (index == count) {
            return;
        }
    }
    const u32 slot = map + index * 4u;
    const u32 node = word(game, slot);
    if (node == 0u) return;
    const u32 payload = word(game, node);
    if (payload == 0u) return;

    const u32 used = word(game, map + 0x28u);
    put(game, slot, 0u);
    put8(game, map + 0x20u + index, 0u);
    put(game, map + 0x28u, used - 1u);

    // The nearest active node before the removed one.
    u32 before = 0u;
    for (u32 step = 0u; step != index && before == 0u; ++step) {
        const u32 previous = index - 1u - step;
        if (signed_of(previous) < signed_of(count) && u8_at(game, map + 0x20u + previous) != 0u) {
            before = word(game, map + previous * 4u);
        }
    }
    const u32 after = first_active_after_639(game, map, index, count);
    if (before != 0u) {
        if (after != 0u) put(game, after + 4u, before);
        put(game, before + 8u, after);
    } else if (after != 0u) {
        put(game, after + 4u, 0u);
    }
    func_08B2CE7C(game, word(game, map + 0x2Cu), payload);
    const u32 owner = word(game, map + 0x2Cu);
    frame.close();
    func_08B2CE7C(game, owner, node);
}

// Compares `left` with `right`: through 0x08B3F964 (16) when 0x08B3F910(left) says so, else as 16 equal bytes.
GT_FUNCTION(0x08B3F9E0u, func_08B3F9E0, Word, (Game &game, u32 left, u32 right)) {
    Frame frame(game, 0x10u);
    if (func_08B3F910(game, left) != 0u) {
        return func_08B3F964(game, left, right);
    }
    const u32 difference = gt_libc_memcmp(game, left, right, 0x10u);
    return difference == 0u ? 1u : 0u;
}

// When `enabled` (a1) and 0x08B3F910(object) both are nonzero, fills a stack buffer with 0x08B3FA98 and returns
// 0x08B3F964(object, buffer); otherwise returns 0.
GT_FUNCTION(0x08B3FAC4u, func_08B3FAC4, Word, (Game &game, u32 object, u32 enabled, u32, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    if (enabled == 0u) return 0u;
    const u32 buffer = frame.at(4u);
    if ((result = func_08B3F910(game, object)) == 0u) return result;
    func_08B3FA98(game, buffer);
    return func_08B3F964(game, object, buffer);
}

// Clears `object` with 0x08B3F838, passes `source` to 0x08B3F7B4, then runs 0x08B3F7A8(object, 2).
GT_FUNCTION(0x08B3FE20u, func_08B3FE20, Word, (Game &game, u32 object, u32 source)) {
    {
        Frame frame(game, 0x10u);
        func_08B3F838(game, object);
        func_08B3F7B4(game, object, source);
    }
    return func_08B3F7A8(game, object);
}

} // namespace gt::game
