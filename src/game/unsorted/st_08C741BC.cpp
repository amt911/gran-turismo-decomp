// Structured rewrites of functions from 08C741BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C741BC {

using namespace gt::game::structured;

namespace {

// A string representation keeps its length at data-0xC, its capacity at data-8, a shared flag at data-4, and the
// terminator byte at 0x08CDBE28.
static u32 string_length_212(Runtime &rt, u32 data) { return word(rt, data - 0xCu); }

} // namespace

} // namespace st_08C741BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C741BC;

// Appends the text of the string a1 onto the string a0: the text length sits at data-0xC, the buffer's used length at
// block-0xC, its capacity at block-8 and the shared flag at block-4 (above zero means grow); 0x08C75840 grows, then a byte
// or guest::memcpy copies, the length and flag are stored and the terminator written. Returns a0.
GT_FUNCTION(0x08C75D90u, append_string_object, Word, (Game &game, Ptr<Object_08C75D90> string, Ptr<Object_08C75D90_1> other)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    Ptr<u8> text = other->text;
    const u32 length = string_length_212(game, text);
    if (length != 0u) {
        Ptr<u8> block = string->f0;
        const u32 used = string_length_212(game, block);
        const u32 needed = length + used;
        bool grow = word(game, block - 8u) < needed;
        if (!grow) grow = signed_of(word(game, block - 4u)) > 0;
        u32 base = used;
        if (grow) {
            reserve_string_capacity_2(game, pointer_cast<Object_08C75840>(string), needed);
            text = other->text;
            block = string->f0;
            base = string_length_212(game, block);
        }
        const Ptr<Object_0880D054_2> target = block + base;
        if (length == 1u) {
            target->buffer[0u] = *text;
        } else {
            gt_libc_memcpy(game, target, text, length);
        }
        const Ptr<u8> placed = string->f0;
        put(game, placed - 4u, 0u);
        put(game, placed - 0xCu, needed);
        placed[needed] = g_text_terminator;
    }
    return string;
}

} // namespace gt::game
