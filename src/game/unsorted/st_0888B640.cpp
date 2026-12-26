// Structured rewrites of functions from 0888B640 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888B640 {

using namespace gt::game::structured;

namespace {

// Posts message 0xF with two words (a1 at +8, a2 at +0xC) to the object at self+0x18 through 0x088936A4.
static void post_message_720(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 id) {
    put(rt, frame.at(0u), id);
    give(ctx, id);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
}

} // namespace

} // namespace st_0888B640
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0888B640;

// Moves the selection of self (only in state +0x1C == 1) from `from` (a1) to `to` (a2), using the view at +4 and the list
// at +0x14.
GT_FUNCTION(0x0888BAF0u, func_0888BAF0, Word, (Game &game, u32 self, u32 from, u32 to)) {
    u32 result = 0u;
    u32 target = 0u;
    u32 first = 0u;
    u32 second = 0u;
    {
        Frame frame(game, 0x10u);
        if (word(game, self + 0x1Cu) != 1u) return 1u;
        if (signed_of(to) < 0) {
            target = 0x088DA964u;
            first = word(game, self + 4u);
            second = from;
        } else if (to == from) {
            target = 0x08891E08u;
            first = word(game, self + 0x14u);
            second = 0u;
        } else {
            func_08891E08(game, word(game, self + 0x14u), 1u);
            func_08892678(game, word(game, self + 0x14u));
            const u32 cursor = func_08891644(game, word(game, self + 0x14u));
            const u32 row = func_08891488(game, cursor);
            if (signed_of(row) >= 0) {
                target = 0x088DA8DCu;
                first = word(game, self + 4u);
                second = row;
            } else {
                if ((result = func_08891624(game, word(game, self + 0x14u))) == 0u) return result;
                const u32 item = func_088DA788(game, word(game, self + 4u), from);
                if (s32_at(game, item + 0x14u) <= 0) return item;
                if ((result = func_088915A8(game, word(game, self + 0x14u))) == 0u) return result;
                target = 0x088DA8DCu;
                first = word(game, self + 4u);
                second = to;
            }
        }
    }
    return call_address(game, target, {first, second, to}).v0;
}

// Closes the screen of self: stops the list by the state at +0x1C, resets the slots of every entry unless the race is
// endless, sends message 5 to +0x18 and runs the callback at +0x24 with +0x30.
GT_FUNCTION(0x0888BC00u, func_0888BC00, Word, (Game &game, u32 self)) {
    Frame frame(game, 0xC0u);
    const u32 state = word(game, self + 0x1Cu);
    if (state == 2u) {
        func_08891560(game, word(game, self + 0x14u));
    } else {
        if (state == 1u) func_08891EF8(game, word(game, self + 0x14u), 0u);
    }
    func_089178AC(game);
    if (RaceParameter_endless(game, word(game, self + 4u) + 4u) == 0u) {
        const s32 count = signed_of(func_088D9F80(game, word(game, self + 4u)));
        for (s32 index = 0; index < count; ++index) {
            const u32 object = func_088DA588(game, word(game, self + 4u), static_cast<u32>(index));
            if (object == 0u) continue;
            call_virtual(game, object, 0x1Cu, {object, 1u});
            call_virtual(game, object, 0x18u, {object, 1u, 0x32u});
        }
    }
    put(game, frame.at(0u), 5u);
    func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
    const u32 callback = word(game, self + 0x24u);
    if (callback != 0u) return call_pointer(game, callback, {word(game, self + 0x30u)}).v0;
    return callback;
}

// When entry `key` (a1) of self is flagged 0x20 and idle, and `value` (a2) is one of three named ids, clears the pending
// byte and runs self's virtual slot 0x70 for that key.
GT_FUNCTION(0x0888C0E4u, func_0888C0E4, Word, (Game &game, u32 self, u32 key, u32 value)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 flags = func_0889417C(game, word(game, self + 0xCu));
    const u32 flag_bits = word(game, flags);
    const u32 pending = word(game, word(game, self + 4u) + 0x618u);
    if ((flag_bits & 0x20u) == 0u) return flags;
    const u32 entry = func_088DA788(game, word(game, self + 4u), key);
    for (const u32 offset : {0x25u, 0x27u, 0x26u}) {
        const u32 busy = u8_at(game, entry + offset);
        if (busy != 0u) return busy;
    }
    const u32 waiting = u8_at(game, pending);
    if (waiting == 0u) return waiting;
    if ((result = func_088DB2C8(game, word(game, self + 4u), key)) == 0u) return result;
    const u32 index = func_088E0BE4(game, word(game, self + 4u), value);
    if (index != (result = func_088DAF90(game, word(game, self + 4u), 0x08CA0770u)) &&
        index != (result = func_088DAF90(game, word(game, self + 4u), 0x08CA0778u)) &&
        index != (result = func_088DAF90(game, word(game, self + 4u), 0x08CA0780u)))
        return result;
    put16(game, frame.at(0u), key);
    put8(game, word(game, word(game, self + 4u) + 0x618u), 0u);
    return call_virtual(game, self, 0x70u, {self, word(game, self + 4u) + 4u, frame.at(0u), 1u, 0u, 0u}).v0;
}

// Forwards (a1, a2, 1) to 0x088D08E0; then, in state +0x1C == 1 with the flag a3 set and `value` (a2) below the limit of
// the table, tail calls 0x088D2594(table, value, 0).
GT_FUNCTION(0x0888C228u, func_0888C228, Void, (Game &game, u32 self, u32 object, u32 value, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    u32 table = 0u;
    {
        Frame frame(game, 0x10u);
        func_088D08E0(game, object, value, 1u);
        if (word(game, self + 0x1Cu) != 1u) return;
        table = word(game, word(game, self + 4u) + 0x618u);
        if (flag == 0u) return;
        const bool below = value < word(game, table + 0x230u);
        if (!below) return;
    }
    func_088D2594(game, table, value, 0u);
}

// Two differences for entry a1 of self: (object word - table word, table word - record word), from the pair at table+0x210
// when the selector a2 is 1, else from the 12-byte entry picked by record+0x30. A nonzero a3 reverses both.
GT_FUNCTION(0x0888CAFCu, func_0888CAFC, DoubleWord, (Game &game, u32 self, u32 key, u32 a2, u32 a3)) {
    const u32 selector = a2 & 0xFFu;
    const u32 reverse = a3 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 world = word(game, self + 4u);
    const u32 table = word(game, world + 0x618u);
    const u32 record = func_088DA788(game, world, key);
    u32 table_time = 0u;
    u32 object_word = 0u;
    u32 table_word = 0u;
    if (selector == 1u) {
        table_time = word(game, table + 0x214u);
        table_word = word(game, table + 0x210u);
        object_word = word(game, record + 0x70u);
    } else {
        const u32 index = word(game, record + 0x30u);
        const u32 entry = table + index * 12u;
        table_time = word(game, entry + 0x14u);
        object_word = word(game, record + index * 4u + 0x100u);
        table_word = word(game, entry + 0x10u);
    }
    const u32 record_word = word(game, record + 0x14u);
    if (reverse == 0u)
        return pair(object_word - table_word, table_time - record_word);
    else
        return pair(table_word - object_word, record_word - table_time);
}

// Like 0x0888C0E4 for the flag bits 0x40 or 4 of entry `key` (a1) and no name test; with bit 4 set, `time` (f12) divided by
// the object's virtual slot 0x10 must also reach 5.0.
GT_FUNCTION(0x0888E62Cu, func_0888E62C, Word, (Game &game, u32 self, u32 key, float time)) {
    u32 result = 0u;
    Frame frame(game, 0x40u);
    const u32 flags = func_0889417C(game, word(game, self + 0xCu));
    const u32 flag_bits = word(game, flags);
    const u32 pending = word(game, word(game, self + 4u) + 0x618u);
    if ((flag_bits & 0x40u) == 0u) {
        if ((flag_bits & 4u) == 0u) return flag_bits & 4u;
    }
    const u32 entry = func_088DA788(game, word(game, self + 4u), key);
    for (const u32 offset : {0x25u, 0x27u, 0x26u}) {
        const u32 busy = u8_at(game, entry + offset);
        if (busy != 0u) return busy;
    }
    const u32 waiting = u8_at(game, pending);
    if (waiting == 0u) return waiting;
    if ((result = func_088DB2C8(game, word(game, self + 4u), key)) == 0u) return result;
    const u32 object = func_088DCD28(game, word(game, self + 4u), key);
    const u32 method = word(game, word(game, object) + 0x10u);
    low_word_before(game, method);
    const float duration = call_address(game, method, {object}).f0;
    const u32 timed = word(game, flags) & 4u;
    if (timed != 0u && !(5.0f <= time / duration)) return timed;
    put16(game, frame.at(0u), key);
    put8(game, word(game, word(game, self + 4u) + 0x618u), 0u);
    return call_virtual(game, self, 0x70u, {self, word(game, self + 4u) + 4u, frame.at(0u), 1u, 0u, 0u}).v0;
}

// Returns the word at [row a1][column a2] of the two-column table at +0x1B0 of the block self (a0) points to.
GT_FUNCTION(0x0888EBF4u, func_0888EBF4, Word, (Game &game, u32 a0, u32 row, u32 column)) {
    const u32 table = word(game, a0);
    return word(game, table + (row * 2u + column) * 4u + 0x1B0u);
}

} // namespace gt::game

