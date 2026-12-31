// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one use of the shared string whose characters start at `text`; the empty string (08D74FD0) is left alone.
void release_text(Game &game, u32 text) {
    const u32 rep = text - 0xCu;
    if (rep == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

} // namespace

// Calls the virtual at +0xA0 of *object_slot with a temporary holder built from the text `name` and with `extra`, then releases both.
GT_FUNCTION(0x08A6BCB0u, call_method_with_name_and_value, Void, (Game &game, Ptr<Object_08A6BCB0> object_slot, u32 name, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, holder, 8u);
    const Ptr<Object_08A6BCB0_object> object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->f0->fA0;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), name, frame.at(1u));
    StringObject_make(game, &holder, &text);
    call_pointer(game, method, {object, address_of(holder), extra});
    gt_core_holder_destroy(game, &holder);
    release_text(game, text);
}

// Same shape through the virtual at +0x9C, which fills `out` from *object_slot and the holder of the text `name`; returns `out`.
GT_FUNCTION(0x08A6BD88u, invoke_virtual_with_named_text, Word, (Game &game, u32 out, Ptr<Object_08A6BD88_1> object_slot, u32 name)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, holder, 8u);
    const Ptr<Object_08A6BD88_object> object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->method_table->f9C;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), name, frame.at(1u));
    StringObject_make(game, &holder, &text);
    call_pointer(game, method, {out, object, address_of(holder)});
    gt_core_holder_destroy(game, &holder);
    release_text(game, text);
    return out;
}

} // namespace gt::game
