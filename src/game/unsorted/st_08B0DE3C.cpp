// Structured rewrites of functions from 08B0DE3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self): calls the virtual method at slot +8 of `self`'s vtable, then tail-calls its slot +0x10 with a0 = self.
GT_FUNCTION(0x08B0DE3Cu, func_08B0DE3C, Void, (Game &game, u32 self)) {
    u32 target;
    {
        Frame frame(game, 0x10u);
        call_virtual(game, self, 8u, {self});
        target = word(game, word(game, self) + 0x10u);
    }
    call_address(game, target, {self});
}

// (self): calls 0x08B34888 on the member at self + 4, clears the byte at self + 0xE8 and tail-calls 0x08B34B24 on the member.
GT_FUNCTION(0x08B0E31Cu, func_08B0E31C, Void, (Game &game, u32 self)) {
    const u32 member = self + 4u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        func_08B34888(game, member);
        put8(game, self + 0xE8u, 0u);
    }
    func_08B34B24(game, member);
}

// (self): installs the vtables at self + 0 and self + 0xF8, releases the part at +0xF8 through 0x08B1FD74 and tail-calls 0x08B0DDDC.
GT_FUNCTION(0x08B0E8DCu, func_08B0E8DC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(game, self, 0x08CD7C68u);
        put(game, self + 0xF8u, 0x08CD7C98u);
        func_08B1FD74(game, self + 0xF8u);
    }
    func_08B0DDDC(game, self);
}

// (self): installs the vtables at self + 0 and self + 0xF8, releases the part at +0xF8 through 0x08B1FD74 and tail-calls 0x08B0DDDC.
GT_FUNCTION(0x08B0E920u, func_08B0E920, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(game, self, 0x08CD7C68u);
        put(game, self + 0xF8u, 0x08CD7C98u);
        func_08B1FD74(game, self + 0xF8u);
    }
    func_08B0DDDC(game, self);
}

// (record, source, pair): prepares the frame through 0x08B0CE58 / 0x08B0DC34, asks 0x08B0EA48 for an object built from `source`
// and the frame; when there is one, copies `pair` into the frame, sets the object's fields (+0x7C = 1, +0x94 = 9), runs 0x08B0DE3C
// on it, copies 12 words from object + 0xA8 and 3 words from object + 0xD8 into `record`, and passes it to 0x08B0EA58. 0x08B0DCA8
// closes the frame; returns `record`.
GT_FUNCTION(0x08B0EE34u, func_08B0EE34, Void, (Game &game, u32 record, u32 source, u32 pair)) {
    Frame frame(game, 0x140u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x130u}, {17u, 0x134u}, {18u, 0x138u}, {31u, 0x13Cu}});
    func_08B0CE58(game, record);
    func_08B0DC34(game, frame.at(0u));
    const u32 object = func_08B0EA48(game, frame.at(0u), source);
    if (object != 0u) {
        put(game, frame.at(0x120u), word(game, pair));
        put(game, frame.at(0x124u), word(game, pair + 4u));
        put8(game, frame.at(0x128u), 0u);
        put(game, object + 0x7Cu, 1u);
        put(game, object + 0x94u, 9u);
        func_08B0DE3C(game, object);
        for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(game, record + offset, word(game, object + 0xA8u + offset));
        const u32 tail_middle = word(game, object + 0xDCu);
        const u32 tail_end = word(game, object + 0xE0u);
        put(game, record + 0x30u, word(game, object + 0xD8u));
        put(game, record + 0x34u, tail_middle);
        put(game, record + 0x38u, tail_end);
        func_08B0EA58(game, object);
    }
    func_08B0DCA8(game, frame.at(0u));
}

// (record, source, pair): as 0x08B0EE34 with the value 5 stored at object + 0x94.
GT_FUNCTION(0x08B0F608u, func_08B0F608, Void, (Game &game, u32 record, u32 source, u32 pair)) {
    Frame frame(game, 0x140u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x130u}, {17u, 0x134u}, {18u, 0x138u}, {31u, 0x13Cu}});
    func_08B0CE58(game, record);
    func_08B0DC34(game, frame.at(0u));
    const u32 object = func_08B0EA48(game, frame.at(0u), source);
    if (object != 0u) {
        put(game, frame.at(0x120u), word(game, pair));
        put(game, frame.at(0x124u), word(game, pair + 4u));
        put8(game, frame.at(0x128u), 0u);
        put(game, object + 0x7Cu, 1u);
        put(game, object + 0x94u, 5u);
        func_08B0DE3C(game, object);
        for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(game, record + offset, word(game, object + 0xA8u + offset));
        const u32 tail_middle = word(game, object + 0xDCu);
        const u32 tail_end = word(game, object + 0xE0u);
        put(game, record + 0x30u, word(game, object + 0xD8u));
        put(game, record + 0x34u, tail_middle);
        put(game, record + 0x38u, tail_end);
        func_08B0EA58(game, object);
    }
    func_08B0DCA8(game, frame.at(0u));
}

// (record, -, value = 2 words, ranges = 2 pairs, t0 = mode byte): 0x08B0EA48 builds the record; when it is set, the object at
// record + 0x54 gets its vtable slot +8 called, and the returned item takes the mode byte at +0x14, the value at +0x28/+0x2C and a
// zero at +0x30. Clears record + 0x7C, copies the first range (when non-zero) to record + 0x6C/+0x70 and the second to +0x74/+0x78.
// Returns the record.
GT_FUNCTION(0x08B0F840u, func_08B0F840, Word, (Game &game, u32 a0, u32 a1, u32 value, u32 ranges, u32 a4)) {
    const u32 mode = a4 & 0xFFu;
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 record = func_08B0EA48(game, a0, a1);
    if (record != 0u) {
        const u32 owner = word(game, record + 0x54u);
        const u32 item = call_virtual(game, owner, 8u, {owner}).v0;
        put8(game, item + 0x30u, 0u);
        put8(game, item + 0x14u, mode);
        put(game, item + 0x28u, word(game, value));
        put(game, item + 0x2Cu, word(game, value + 4u));
        put(game, record + 0x7Cu, 0u);
        if (word(game, ranges) != 0u) {
            put(game, record + 0x6Cu, word(game, ranges));
            put(game, record + 0x70u, word(game, ranges + 4u));
        }
        if (word(game, ranges + 8u) != 0u) {
            put(game, record + 0x74u, word(game, ranges + 8u));
            put(game, record + 0x78u, word(game, ranges + 0xCu));
        }
    }
    return record;
}

} // namespace gt::game
