// Structured rewrites of functions from 08BBC2E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC2E0u, func_08BBC2E0, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) - 1u;
    put(game, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+0x4AC; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC384u, func_08BBC384, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4ACu) - 1u;
    put(game, object + 0x4ACu, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+0x10; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC584u, func_08BBC584, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x10u) - 1u;
    put(game, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+0x10; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC610u, func_08BBC610, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x10u) - 1u;
    put(game, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+0x14; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC684u, func_08BBC684, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x14u) - 1u;
    put(game, object + 0x14u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+0x28; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC6E8u, func_08BBC6E8, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x28u) - 1u;
    put(game, object + 0x28u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Forwards to 0x08C75EFC with a0 = a1 and a1 = a2 (a2 stays as it is).
GT_FUNCTION(0x08BBC794u, func_08BBC794, Word, (Game &game, u32, u32 a1, u32 a2)) {
    return func_08C75EFC(game, a1, a2);
}

// Under the lock at this+0x6C: 0x08B34888 locks, 0x08B2CE7C(this+8, value) updates the state, and when 0x08B2D1A8(this+8)
// equals the word at this+0x68 the wake-up 0x08B34CA0(lock) runs; the tail call 0x08B34B24(lock) unlocks (v0 is its).
GT_FUNCTION(0x08BBD3B4u, func_08BBD3B4, Word, (Game &game, u32 self, u32 value)) {
    const u32 lock = self + 0x6Cu;
    {
        Frame frame(game, 0x20u);
        func_08B34888(game, lock);
        func_08B2CE7C(game, self + 8u, value);
        const u32 answer = func_08B2D1A8(game, self + 8u);
        if (answer == word(game, self + 0x68u)) func_08B34CA0(game, lock);
    }
    return static_cast<u32>(func_08B34B24(game, lock));
}

// Forwards to 0x08B957D8 with a0 = a1 and a1 = a2 (a2 stays as it is).
GT_FUNCTION(0x08BBD948u, func_08BBD948, Word, (Game &game, u32, u32 a1, u32 a2)) {
    return func_08B957D8(game, a1, a2);
}

// Reassigns the shared reference at self+0x28 (object) / self+0x2C (block) from the 8-byte source {object, block}, releasing
// the previous block. A null source clears the reference and releases the current block (0x08BC0F34 is the last release,
// which tail-jumps through the block's vtable +0xC). v0 keeps the source object word unless a release/count changed it.
GT_FUNCTION(0x08BC0DFCu, func_08BC0DFC, Void, (Game &game, u32 self, u32 source)) {
    {
        Frame frame(game, 0x10u);
        if (source == 0u) {
            const u32 current = word(game, self + 0x2Cu);
            put(game, self + 0x28u, 0u);
            put(game, self + 0x2Cu, 0u);
            if (current != 0u) {
                if (count_down(game, current + 4u)) {
                    call_virtual(game, current, 8u, {current});
                    if (count_down(game, current + 8u)) {
                        frame.close();
                        call_address(game, word(game, word(game, current) + 0xCu), {current});
                    }
                }
            }
            return;
        }
        const u32 object = word(game, source);
        const u32 previous = word(game, self + 0x2Cu);
        put(game, self + 0x28u, object);
        const u32 incoming = word(game, source + 4u);
        if (incoming == previous) {
            return;
        }
        retain_block(game, incoming);
        if (previous != 0u) release_block(game, previous);
        put(game, self + 0x2Cu, incoming);
    }
}

} // namespace gt::game
