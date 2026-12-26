// Structured rewrites of functions from 08B87440 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B87440 {

using namespace gt::game::structured;

namespace {

// Copies the halfwords of [first, last) to destination (nothing is stored while it is null); returns the end of the copy.
static u32 copy_halfwords_873(Runtime &rt, u32 first, u32 last, u32 destination) {
    for (u32 source = first; source != last; source += 2u) {
        if (destination != 0u) put16(rt, destination, u16_at(rt, source));
        destination += 2u;
    }
    return destination;
}

} // namespace

} // namespace st_08B87440
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B87440;

// Destructor: sets its own table, destroys the holder at +0x38, then sets the base table and tail-calls 0x08A7D4E4 on the object (a0).
GT_FUNCTION(0x08B87440u, func_08B87440, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CB8400u);
        gt_core_holder_destroy(game, object + 0x38u);
        put(game, object, 0x08CB7440u);
    }
    return func_08A7D4E4(game, object);
}

// Assigns source (a1) to the member at +0x100 of the object (a0): 0x089641C4, then the word at +0x10. Self-assignment is skipped.
GT_FUNCTION(0x08B886C4u, func_08B886C4, Void, (Game &game, u32 a0, u32 source)) {
    const u32 member = a0 + 0x100u;
    Frame frame(game, 0x10u);
    if (source != member) {
        func_089641C4(game, member, source);
        put(game, member + 0x10u, word(game, source + 0x10u));
    }
}

// Destroys and frees the object in a1, if there is one: 0x0880BEF8, then 0x08B64654.
GT_FUNCTION(0x08B88F00u, func_08B88F00, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_0880BEF8(game, object);
    }
    func_08B64654(game, object);
}

// Destructor of the object in a1: the holder at +0x2D8, the vectors of 32-byte (+0x23C) and 16-byte (+0x230) elements, then the object.
GT_FUNCTION(0x08B896E4u, func_08B896E4, Void, (Game &game, u32, u32 object)) {
    Frame frame(game, 0x20u);
    if (object == 0u) return;
    gt_core_holder_destroy(game, object + 0x2D8u);

    const u32 wide_vector = object + 0x23Cu;
    func_08B891AC(game, word(game, wide_vector), word(game, wide_vector + 4u));
    const u32 wide = word(game, wide_vector);
    if (wide != 0u) func_08A5BC54(game, wide);

    const u32 narrow_vector = object + 0x230u;
    func_08B891BC(game, word(game, narrow_vector), word(game, narrow_vector + 4u));
    const u32 narrow = word(game, narrow_vector);
    if (narrow != 0u) func_08A5BC54(game, narrow);

    func_08B64654(game, object);
}

// Ring of 100 (a0, a1 = step): advances the position at +8 (wrapping once) and takes the step from the total at +0xC. Returns the new position.
GT_FUNCTION(0x08B89DACu, func_08B89DAC, Void, (Game &game, u32 ring, u32 step)) {
    u32 position = word(game, ring + 8u) + step;
    const u32 total = word(game, ring + 0xCu) - step;
    if (position >= 100u) position -= 100u;
    put(game, ring + 8u, position);
    put(game, ring + 0xCu, total);
}

// Ring of 100 (a0, a1 = step): advances the position at +4 (wrapping once) and adds the step to the total at +0xC. Returns the new position.
GT_FUNCTION(0x08B89DD4u, func_08B89DD4, Void, (Game &game, u32 ring, u32 step)) {
    u32 position = word(game, ring + 4u) + step;
    const u32 total = word(game, ring + 0xCu) + step;
    if (position >= 100u) position -= 100u;
    put(game, ring + 4u, position);
    put(game, ring + 0xCu, total);
}

// Calls the function pointer at +4 of a0 with a2 as its first argument.
GT_FUNCTION(0x08B8A624u, func_08B8A624, Word, (Game &game, u32 functor, u32 a1, u32 value)) {
    Frame frame(game, 0x10u);
    return call_pointer(game, word(game, functor + 4u), {value, a1}).v0;
}

// Fills the halfwords of [first, last) (a0, a1) with the one at a2; returns last (v0 is left alone for an empty range).
GT_FUNCTION(0x08B8A6D8u, func_08B8A6D8, Void, (Game &game, u32 first, u32 last, u32 a2)) {
    const u32 value = u16_at(game, a2);
    if (first == last) return;
    for (u32 cursor = first; cursor != last; cursor += 2u) put16(game, cursor, value);
}

// Copies the halfwords of [a0, a1) to a2; returns the end of the copy.
GT_FUNCTION(0x08B8A6FCu, func_08B8A6FC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    (void)(copy_halfwords_873(game, a0, a1, a2));
}

// Copies the halfwords of [a0, a1) to a2; returns the end of the copy.
GT_FUNCTION(0x08B8A7F8u, func_08B8A7F8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return copy_halfwords_873(game, a0, a1, a2);
}

// Returns the 64-bit constant stored at 0x08C88094.
GT_FUNCTION(0x08B8C410u, func_08B8C410, DoubleWord, (Game &game)) {
    return pair(word(game, 0x08C88094u), word(game, 0x08C88098u));
}

} // namespace gt::game
