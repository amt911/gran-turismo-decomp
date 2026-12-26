// Structured rewrites of functions from 08BB9460 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases one reference held at object+0x10; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BB9460u, func_08BB9460, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x10u) - 1u;
    put(game, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Clears the byte at self+0x14 and the word at self+8.
GT_FUNCTION(0x08BBA564u, func_08BBA564, Void, (Game &game, u32 self)) {
    put8(game, self + 0x14u, 0u);
    put(game, self + 0x8u, 0u);
}

// Destructor for the object at a0: sets vtable 0x08CC3F38, releases the owner at +0xC via its first vtable slot, clears the
// pair at +8, and sets vtable 0x08CBF518.
GT_FUNCTION(0x08BBB0DCu, func_08BBB0DC, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    put(game, object, 0x08CC3F38u);
    const u32 owner = word(game, object + 0xCu);
    if (owner != 0u) {
        const u32 vtable = word(game, owner);
        call_pointer(game, word(game, vtable), {owner, word(game, object + 0x8u)});
        put(game, object + 0x8u, 0u);
        put(game, object + 0xCu, 0u);
    }
    put(game, object, 0x08CBF518u);
    return 0x08CBF518u;
}

// Computes out = v / sqrt(0x08BBBEC4(v)) by calling 0x08BBBECC(out, v, &scale) with scale = 1/sqrt.
GT_FUNCTION(0x08BBBEF8u, func_08BBBEF8, Void, (Game &game, u32 out, u32 v)) {
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const float root = func_08BBBEC4(game, v, v);
    const float scale = 1.0f / std::sqrt(root);
    put_float(game, frame.at(0u), scale);
    func_08BBBECC(game, out, v, frame.at(0u));
}

// Looks up table[index] in the table at 0x08CE1248.
GT_FUNCTION(0x08BBC044u, func_08BBC044, Word, (Game &game, u32 index)) {
    return word(game, 0x08CE1248u + index * 4u);
}

// Releases one reference held at object+8; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC0F4u, func_08BBC0F4, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x8u) - 1u;
    put(game, object + 0x8u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+8; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC140u, func_08BBC140, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x8u) - 1u;
    put(game, object + 0x8u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC18Cu, func_08BBC18C, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) - 1u;
    put(game, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC1D0u, func_08BBC1D0, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) - 1u;
    put(game, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC214u, func_08BBC214, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) - 1u;
    put(game, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC258u, func_08BBC258, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) - 1u;
    put(game, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC29Cu, func_08BBC29C, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) - 1u;
    put(game, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        func_08B64654(game, object);
        return;
    }
}

} // namespace gt::game
