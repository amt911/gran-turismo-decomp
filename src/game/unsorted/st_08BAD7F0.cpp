// Structured rewrites of functions from 08BAD7F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destructor: sets the vtable at +0 to 0x08CC2F78, releases the shared pointers at +0x28, +0x20, +0x14 and +0xC, then
// tail-calls the base destructor 0x08B64654(self).
GT_FUNCTION(0x08BB017Cu, func_08BB017C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC2F78u);
        release_block(game, word(game, self + 0x28u));
        release_block(game, word(game, self + 0x20u));
        release_block(game, word(game, self + 0x14u));
        release_block(game, word(game, self + 0xCu));
    }
    func_08B64654(game, self);
}

// Destructor: sets the vtable at +0 to 0x08CC2FC0, disposes the member at +0x58 (unless it is 0x08D75298, through
// 0x08B60804(holder - 4, -1) and 0x08B93554(holder - 0xC, sp)), releases the shared pointers at +0x54, +0x4C, +0x3C and
// +0x2C, releases the second count of the one at +0x24, sets vtable 0x08CC3000 and calls 0x08B64654(self) for the result.
GT_FUNCTION(0x08BB0860u, func_08BB0860, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 holder = word(game, self + 0x58u);
    const u32 object = holder - 0xCu;
    put(game, self, 0x08CC2FC0u);
    if (object != 0x08D75298u) {
        if (signed_of(func_08B60804(game, holder - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B93554(game, object);
    }
    release_block(game, word(game, self + 0x54u));
    release_block(game, word(game, self + 0x4Cu));
    release_block(game, word(game, self + 0x3Cu));
    put(game, self, 0x08CC2FE0u);
    release_block(game, word(game, self + 0x2Cu));
    const u32 last = word(game, self + 0x24u);
    if (last != 0u && count_down(game, last + 8u)) call_virtual(game, last, 0xCu, {last});
    put(game, self, 0x08CC3000u);
    func_08B64654(game, self);
}

// Inserts the item *value at at in the array self {begin +0, end +4, capacity +8}: when full or at is not the end calls
// 0x08BB35FC(self, at, value), else appends in place. Returns the address of the item at the original index.
GT_FUNCTION(0x08BB3AE4u, func_08BB3AE4, Word, (Game &game, u32 self, u32 at, u32 value)) {
    Frame frame(game, 0x10u);
    u32 begin = word(game, self);
    const u32 end = word(game, self + 4u);
    const u32 capacity = word(game, self + 8u);
    const s32 index = signed_of(at - begin) >> 2;
    if (end == capacity || end != at) {
        func_08BB35FC(game, self, at, value);
        begin = word(game, self);
    } else {
        u32 next = end + 4u;
        if (end != 0u) {
            put(game, end, word(game, value));
            begin = word(game, self);
            next = word(game, self + 4u) + 4u;
        }
        put(game, self + 4u, next);
    }
    return begin + static_cast<u32>(index) * 4u;
}

// Allocates an 8-byte object (0x08B62344) with vtable 0x08CC3CC8 and a copy of the float at +4 of self; returns it.
GT_FUNCTION(0x08BB9AA8u, func_08BB9AA8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8u));
    put(game, object, 0x08CC3CC8u);
    put(game, object + 4u, bits_of(float_at(game, self + 4u)));
    return object;
}

} // namespace gt::game
