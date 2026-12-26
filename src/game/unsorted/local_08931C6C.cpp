// Functions that share the helpers of this file.
#include "gt/functions/0893.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Destructor step: sets the table of `self`, releases it, then hands the word at +4 to 0x08937B04.
GT_FUNCTION(0x08931C6Cu, func_08931C6C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC67A8u);
    func_08931B20(game, self);
    const u32 member = word(game, self + 4u);
    frame.close();
    func_08937B04(game, member);
}

// Destructor step: sets the table of `self`, destroys its own part, then goes on with 0x089E4C98.
GT_FUNCTION(0x08A12834u, func_08A12834, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD03E0u);
    func_08A1256C(game, self);
    frame.close();
    return func_089E4C98(game, self);
}

// Destructor step: sets the table of `self`, destroys its own part, then goes on with 0x08A780B0.
GT_FUNCTION(0x08A20FA8u, func_08A20FA8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD0918u);
    func_08A20858(game, self);
    frame.close();
    return func_08A780B0(game, self);
}

// Destructor step: sets the table of `self`, destroys its own part, then goes on with 0x08A780B0.
GT_FUNCTION(0x08A450DCu, func_08A450DC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBE340u);
    func_08A4455C(game, self);
    frame.close();
    return func_08A780B0(game, self);
}

// Destructor step: sets the table of `self`, destroys its own part, then goes on with 0x08AD7DF8.
GT_FUNCTION(0x08AD590Cu, func_08AD590C, Word, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD6EA0u);
    func_08AD5834(game, self);
    frame.close();
    return func_08AD7DF8(game, self);
}

// Walks the voices of `object` (list at +0x18); each one whose owner (+8) matches the request's (+4) gets the message {8, request's value
// at +8} and is marked at +0x55. Returns whether the node that ended the walk has a negative word at +8.
GT_FUNCTION(0x08AE39C4u, func_08AE39C4, Word, (Game &game, u32 object, u32 request)) {
    Frame frame(game, 0x60u);
    const u32 head = word(game, object + 0x18u);
    const u32 value = word(game, request + 8u);
    bool ended = s32_at(game, head + 8u) < 0;
    u32 voice = ended ? 0u : head;
    const u32 owner = word(game, request + 4u);
    while (voice != 0u) {
        if (word(game, voice + 8u) == owner) {
            put(game, frame.at(0u), 8u);
            put(game, frame.at(4u), value);
            func_08AE85E8(game, static_cast<u32>(s16_at(game, voice + 0x1Au)), frame.at(0u));
            put8(game, voice + 0x55u, 1u);
        }
        const u32 next = word(game, voice + 4u);
        ended = s32_at(game, next + 8u) < 0;
        voice = ended ? 0u : next;
    }
    return ended ? 1u : 0u;
}

// Numbers the tree in the 16-byte nodes at `base`: stores `count` (the depth) at +0xE of node `index`, visits the children (+8, +0xA;
// negative: none) and returns the largest depth reached.
GT_FUNCTION(0x08B26E14u, func_08B26E14, Word, (Game &game, u32 base, u32 index, u32 count)) {
    Frame frame(game, 0x20u);
    const u32 node = base + (index << 4);
    const s32 first = s16_at(game, node + 8u);
    put16(game, node + 0xEu, count);
    u32 result = count;
    if (first >= 0) result = func_08B26E14(game, base, static_cast<u32>(first), count + 1u);
    const s32 second = s16_at(game, node + 0xAu);
    u32 other = count;
    if (second >= 0) other = func_08B26E14(game, base, static_cast<u32>(second), count + 1u);
    return result < other ? other : result;
}

// Seeks the file `fd` with sceIoLseek (offset low / high, whence). A seek with no retry pending while 0x08B2DE00 is non-zero answers
// 0x80020321:0; a negative high word with a retry pending starts another round; else the 64-bit answer.
GT_FUNCTION(0x08B33B30u, func_08B33B30, DoubleWord, (Game &game, u32 fd, u32 unused, u32 offset_low, u32 offset_high, u32 whence)) {
    Frame frame(game, 0x20u);
    for (;;) {
        func_08B33AF4(game);
        func_08B33ACC(game, fd);
        const GuestResult seek = call_address(game, 0x08C7A880u, {fd, unused, offset_low, offset_high, whence});
        const bool retry = func_08B33A7C(game, fd) != 0u;
        if (!retry && func_08B2DE00(game) != 0u) return pair(0x80020321u, 0u);
        if (static_cast<s32>(seek.v1) >= 0 || !retry) return pair(seek.v0, seek.v1);
    }
}

} // namespace gt::game
