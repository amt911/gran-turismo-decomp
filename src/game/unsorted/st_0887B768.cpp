// Structured rewrites of functions from 0887B768 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self = a0: stores vtable 0x08CC1460, runs 0x08882854(word(self+0xC), word(self+8)), releases the helper at self+0x10 through its slot 0 (the table
// and word(self+0xC)), clears both fields, stores vtable 0x08CBF428 and tail-calls 0x08B64654(self).
GT_FUNCTION(0x08882928u, func_08882928, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 table = 0x08CC1460u;
    const u32 first = word(game, self + 0xCu);
    const u32 second = word(game, self + 8u);
    put(game, self, table);
    func_08882854(game, first, second);
    const u32 helper = word(game, self + 0x10u);
    if (helper != 0u) {
        const u32 vtable = word(game, helper);
        call_pointer(game, word(game, vtable), {helper, word(game, self + 0xCu)});
        put(game, self + 0x10u, 0u);
        put(game, self + 0xCu, 0u);
    }
    put(game, self, 0x08CBF428u);
    frame.close();
    func_08B64654(game, self);
}

// self = manager, key, ids = u16 id list, count, flag_a, flag_b. When 0x088D4C50(word(self+4)+4) is zero, activates each object 0x088DA588
// returns; then scans the ids until one reports through 0x088D6204/0x088DB2C8; finally posts a 0x25 record per id.
GT_FUNCTION(0x0888BD14u, func_0888BD14, Word, (Game &game, u32 self, u32 key, u32 ids, s32 count, u32 a4, u32 a5)) {
    u32 result = 0u;
    const u32 flag_a = a4 & 0xFFu;
    const u32 flag_b = a5 & 0xFFu;
    Frame frame(game, 0xE0u);
    const u32 found = RaceParameter_endless(game, word(game, self + 4u) + 4u);
    if (found == 0u) {
        if (count <= 0) return found;
        for (s32 i = 0; i < count; ++i) {
            const u32 object = func_088DA588(game, word(game, self + 4u), u16_at(game, ids + static_cast<u32>(i) * 2u));
            if (object == 0u) continue;
            if (flag_b != 0u) {
                call_virtual(game, object, 0x1Cu, {object, 1u});
                call_virtual(game, object, 0x18u, {object, 1u, 0x50u});
            } else {
                call_virtual(game, object, 0x1Cu, {object, 1u});
                call_virtual(game, object, 0x14u, {object, 0u});
            }
        }
    } else if (count <= 0) {
        return flag_a ^ 1u;
    }
    const u32 posted_flag = flag_a ^ 1u;
    put(game, frame.at(0xA0u), posted_flag);
    u32 matched = 0u;
    u32 visited = 0u;
    u32 cursor = ids;
    do {
        const u32 id = u16_at(game, cursor);
        const u32 slot = func_088DA788(game, word(game, self + 4u), id);
        func_088D0918(game, slot);
        const u32 kind = RaceParameter_finish_type(game, key); result = kind;
        if (kind == 0u) {
            if ((result = func_088DB2C8(game, word(game, self + 4u), id)) != 0u) {
                func_08917AB0(game, word(game, self + 8u));
                matched = 1u;
                const u32 owner = word(game, self + 4u);
                const u32 value = RaceParameter_time_to_finish(game, key);
                result = func_088D6FD4(game, owner, value, word(game, frame.at(0xA0u)) & 0xFFu, 0x22u);
            }
        } else if (kind == 1u) {
            func_08917AB0(game, word(game, self + 8u));
            matched = 1u;
            const u32 owner = word(game, self + 4u);
            const u32 value = RaceParameter_time_to_finish(game, key);
            result = func_088D6FD4(game, owner, value, word(game, frame.at(0xA0u)) & 0xFFu, 0x22u);
        }
        ++visited;
        cursor += 2u;
    } while (visited != static_cast<u32>(count) && matched == 0u);
    cursor = ids;
    for (s32 i = 0; i < count; ++i) {
        const u32 id = u16_at(game, cursor);
        put(game, frame.at(0u), 0x25u);
        put(game, frame.at(8u), id);
        cursor += 2u;
        put(game, frame.at(0xCu), 0x22u);
        put8(game, frame.at(0x10u), flag_a);
        const u32 status = func_088DB2C8(game, word(game, self + 4u), id);
        put8(game, frame.at(0x11u), status);
        result = func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
    }
    return result;
}

} // namespace gt::game
