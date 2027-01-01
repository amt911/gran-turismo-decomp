// Structured rewrites of functions from 089D31C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089D.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089D31C0 {

using namespace gt::game::structured;

namespace {

// Drops one use of the string whose characters start at `text`; the shared empty string (0x08D74FD0) is left alone.
static void release_text_073(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}
static void copy_pair_073(Runtime &rt, u32 to, u32 from) {
    const u32 low = word(rt, from);
    const u32 high = word(rt, from + 4u);
    put(rt, to, low);
    put(rt, to + 4u, high);
}
// Calls function(object, name, &first, &second) with stack copies of the constant pairs at `source` and `source - 8`.
static void add_with_pairs_073(Runtime &rt, AllegrexContext &ctx, u32 function, u32 object, u32 name, u32 copy, u32 source) {
    copy_pair_073(rt, copy, source);
    copy_pair_073(rt, copy - 8u, source - 8u);
    call(rt, ctx, function, {object, name, copy, copy - 8u});
}

} // namespace

} // namespace st_089D31C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089D31C0;

// Has the source (a1) write a text into a stack buffer through its virtual at +8, hands that text to 0x08B855E0 for the
// object (a0) at +0x150, and releases the temporaries.
GT_FUNCTION(0x089D43F8u, mListBox_load_navigate_sound, Void, (Game &game, Ptr<mListBox> object, Ptr<Object_089D43F8_1> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 4u);
    const u32 stream = frame.at(8u);
    const u32 empty = &g_empty_string_table;
    const Ptr<Object_089D43F8_table> table = source->table;
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0xCu), empty);
    text = empty;
    put(game, stream, methods_08CCD9D8);
    put(game, frame.at(0x14u), address_of(text));
    call_pointer(game, table->method, {source, stream, table});
    const u32 written = word(game, frame.at(0xCu));
    put(game, stream, methods_08CCD990);
    release_text_073(game.rt, game.ctx, written, frame.at(1u));
    String_assign(game, address_of(object->navigate_sound), &text);
    release_text_073(game.rt, game.ctx, text, frame.at(0u));
}

} // namespace gt::game

