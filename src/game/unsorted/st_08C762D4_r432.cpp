// Structured rewrites of functions from 08C762D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/types/08C7.hpp"
#include "game_exception.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clamps `count` (a5) to what is left of the string at *a3 past `position` (a4) and tail calls 0x08C75FF8(a0, a1, a2, data, length).
// A position past the end goes to the error report 0x08B5AEDC; if that returns, it lands in the next function (0x08C7631C), frame open.
GT_FUNCTION(0x08C762D4u, func_08C762D4, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 position = a4;
    const u32 count = a5;
    u32 data = 0u;
    u32 length = 0u;
    {
        Frame frame(game, 0x10u);
        const Saved callers(game, frame, {{31u, 0x0u}});
        const u32 text = word(game, a3);
        const u32 size = word(game, text - 0xCu);
        if (size < position) {
            leave_through(game, frame, throw_out_of_range_address, 0x08C7631Cu,
                          {text_08CB58D8, a1, a2, text, count, count, position});  // the `size < position` test
            return 1u;
        }
        const u32 remaining = size - position;
        const bool fits = count < remaining;
        data = text + position;
        length = fits ? count : remaining;
    }
    return replace_characters(game, a0, a1, a2, data, length);
}

// Fills the pair a0 and the object a1 for the source t1 (six words, copied to the stack) using 0x08C76B7C(a1, a1, a2, a3, t0, ...);
// when that fails the pair holds -1 and 0s, otherwise 0x08B618AC links the two and the words go to the object and the pair. Returns the pair.
GT_FUNCTION(0x08C77B74u, seek_to_position, Word, (Game &game, Ptr<Object_08C77B74> pair, Ptr<Object_08C76AFC> object, u32 argument2, u32 argument3, u32 argument4, Ptr<u32> source)) {
    GT_FRAME(0x90u);
    const Saved callers(game, frame, {{20u, 0x80u}, {19u, 0x7Cu}, {18u, 0x78u}, {17u, 0x74u}, {16u, 0x70u}, {31u, 0x84u}});
    u32 words[6];
    for (unsigned i = 0u; i < 6u; ++i) words[i] = source[i];
    pair->f0 = 0xFFFFFFFFu;
    for (unsigned i = 0u; i < 6u; ++i) pair->f8[i] = 0u;
    pair->f4 = 0xFFFFFFFFu;
    for (unsigned i = 0u; i < 6u; ++i) put(game, frame.at(0x18u + i * 4u), words[i]);
    if (terminate_output(game, object) == 0u) {
        return pair;
    }
    const u64 both = seek_file_checked_range(game, address_of(object->stream), 0u, argument2, argument3, argument4);
    const u32 low = static_cast<u32>(both);
    const u32 high = static_cast<u32>(both >> 32);
    put(game, frame.at(0x48u), low);
    put(game, frame.at(0x4Cu), high);
    u32 copied[6];
    for (unsigned i = 0u; i < 6u; ++i) copied[i] = word(game, frame.at(0x18u + i * 4u));
    const u32 field = object->f78;
    const Ptr<u8> linked = object->f94;
    pair->f0 = low;
    pair->f4 = high;
    object->f9C = linked;
    for (unsigned i = 0u; i < 6u; ++i) put(game, frame.at(0x50u + i * 4u), 0u);
    object->fC = field;
    object->is_buffered = 0u;
    object->f82 = 0u;
    object->fA0 = linked;
    object->f4 = field;
    object->f8 = field;
    object->f14 = 0u;
    object->f10 = 0u;
    object->f18 = 0u;
    for (unsigned i = 0u; i < 6u; ++i) object->f48[i] = copied[i];
    for (unsigned i = 0u; i < 6u; ++i) pair->f8[i] = copied[i];
    for (unsigned i = 0u; i < 6u; ++i) put(game, frame.at(0x30u + i * 4u), copied[i]);
    for (unsigned i = 0u; i < 6u; ++i) put(game, frame.at(i * 4u), copied[i]);
    return pair;
}

} // namespace gt::game
