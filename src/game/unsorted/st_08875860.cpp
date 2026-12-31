// Structured rewrites of functions from 08875860 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08875860 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty one is left alone.
static void release_string_717(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, data_shared_empty_cell);
    if (header == data_shared_empty_cell) return;
    const u32 uses = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
    if (signed_of(uses) <= 0) call(rt, ctx, 0x08B93554u, {header, scratch});
}

} // namespace

} // namespace st_08875860
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08875860;

// Forwards to 0x088756F0 with the first argument and 0x08C9FF6C in place of the second; the original second argument moves to a2.
GT_FUNCTION(0x08875860u, func_08875860, Word, (Game &game, Ptr<Object_088756F0> owner, Ptr<u8> qualifier_argument)) {
    return find_by_name_and_qualifier(game, owner, text_08C9FF6C, qualifier_argument);
}

// Looks up the object held at *self through 0x0886B010 and, when found, tail-calls 0x0886B060 on it.
GT_FUNCTION(0x08875878u, resolve_target_from_bound_object, Word, (Game &game, Ptr<Object_08875878> self)) {
    u32 result = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        target = (result = func_0886B010(game, self->bound_object, 0u));
    }
    if (target == 0u) return result;
    return func_0886B060(game, self->bound_object, 0u);
}

// Copies the extent (start at +8, length at +4) of the entry selected by byte +0x25 into self+0x28 / self+0x2C; v0 is the end, 0 if no entry.
GT_FUNCTION(0x088758C0u, cache_selected_entry_bounds, Void, (Game &game, Ptr<Object_088758C0> self)) {
    const Ptr<Object_088758C0_slot> slot = address_of(self->slots[u8_at(game, self + 0x25u)]);
    const Ptr<Object_088758C0_entry> entry = slot->entry;
    if (entry == 0u) {
        return;
    }
    const Ptr<Object_088758C0_start> start = entry->start;
    const u32 length = entry->length;
    self->start = start;
    const u32 end = start + length;
    self->end = end;
}

// Tail-calls 0x08876188 with the caller's first two arguments and flags (1, 0).
GT_FUNCTION(0x08876B50u, func_08876B50, Void, (Game &game, u32 object, u32 arguments)) {
    create_child_from_arguments(game, object, arguments, 1u, 0u);
}

// Tail-calls 0x08876188 with the caller's first two arguments and flags (0, 0).
GT_FUNCTION(0x08876B5Cu, func_08876B5C, Void, (Game &game, u32 object, u32 arguments)) {
    create_child_from_arguments(game, object, arguments, 0u, 0u);
}

// Tail-calls 0x08876188 with the caller's first two arguments and flags (0, 1).
GT_FUNCTION(0x08876B68u, func_08876B68, Void, (Game &game, u32 object, u32 arguments)) {
    create_child_from_arguments(game, object, arguments, 0u, 1u);
}

// Builds a text and its number through 0x08B77BFC; when the count at frame+0xC is positive passes it to owner->[0] through
// 0x0886D3AC, then releases the text.
GT_FUNCTION(0x088788A4u, set_string_entry_from_text, Void, (Game &game, Ptr<Object_088788A4> owner, u32 source_text)) {
    GT_FRAME(0x30u);
    const u32 text = frame.at(4u);
    Tokenizer_start(game, text, source_text);
    const Ptr<Object_08838DA8_1> first = Tokenizer_next_word(game, text);
    const Ptr<s8> second = Tokenizer_next_word(game, text);
    const u32 number = func_08B77BFC(game, second);
    if (s32_at(game, frame.at(0xCu)) > 0) set_string_entry_by_key(game, owner->string_entries, number, first);
    release_string_717(game.rt, game.ctx, word(game, text), frame.at(0u));
}

// Tail-calls 0x0887BDBC with (1, 0xFFFF).
GT_FUNCTION(0x0887BE58u, func_0887BE58, Word, (Game &game)) {
    return init_id_table(game, 1u, 0xFFFFu);
}

} // namespace gt::game
