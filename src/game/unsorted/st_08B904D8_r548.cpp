// Structured rewrites of functions from 08B904D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B904D8_r548 {

using namespace gt::game::structured;

namespace {

// A move of `bytes` bytes: a single byte inline, else through 0x08B79A88.
static void move_bytes_r548(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from, u32 bytes) {
    if (bytes == 1u) put8(rt, to, u8_at(rt, from));
    else call(rt, ctx, 0x08B79A88u, {to, from, bytes});
}

} // namespace

} // namespace st_08B904D8_r548
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B904D8_r548;

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC0308; fields +4..+0x1C
// are copied and the new block is returned in v0.
GT_FUNCTION(0x08B9ED9Cu, func_08B9ED9C, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 copy = static_cast<u32>(func_08B62344(game, 0x20u));
    put(game, copy, 0x08CC0308u);
    // All fields are read before the first is written: the two objects may overlap.
    const u32 field_1C = word(game, source + 0x1Cu);
    const u32 field_4 = word(game, source + 4u);
    const u32 field_8 = word(game, source + 8u);
    const u32 field_C = word(game, source + 0xCu);
    const u32 field_10 = word(game, source + 0x10u);
    const u32 field_14 = word(game, source + 0x14u);
    const u32 field_18 = word(game, source + 0x18u);
    put(game, copy + 0x1Cu, field_1C);
    put(game, copy + 4u, field_4);
    put(game, copy + 8u, field_8);
    put(game, copy + 0xCu, field_C);
    put(game, copy + 0x10u, field_10);
    put(game, copy + 0x14u, field_14);
    put(game, copy + 0x18u, field_18);
    return copy;
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC3D88 and the four words of source, swaps it into *slot and
// destroys the old holder through its virtual at +4 (tail call). Returns the new holder when the old one was null.
GT_FUNCTION(0x08BB9B04u, func_08BB9B04, Word, (Game &game, u32, u32 slot, u32 source)) {
    u32 old;
    {
        Frame frame(game, 0x10u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
        put(game, object, 0x08CC3D88u);
        // All words are read before the first is written: the two may overlap.
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 fourth = word(game, source + 0xCu);
        const u32 third = word(game, source + 8u);
        put(game, object + 8u, second);
        put(game, object + 4u, first);
        put(game, object + 0xCu, third);
        put(game, object + 0x10u, fourth);
        old = word(game, slot);
        put(game, slot, object);
        if (old == 0u) return object;
    }
    const u32 table = word(game, old);
    low_word_before(game, table);
    return call_address(game, word(game, table + 4u), {old}).v0;
}

} // namespace gt::game
