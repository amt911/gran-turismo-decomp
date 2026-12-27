// Functions that share the helpers of this file.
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
    if (rep == 0x08D74FD0u) return;
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

} // namespace

// Calls the virtual at +0xA0 of *object_slot with a temporary holder built from the text `name` and with `extra`, then releases both.
GT_FUNCTION(0x08A6BCB0u, func_08A6BCB0, Void, (Game &game, Ptr<Object_08A6BCB0> object_slot, Ptr<u8> name, u32 extra)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(4u);
    const u32 holder = frame.at(8u);
    const Ptr<Object_08A6BCB0_object> object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->f0->fA0;
    func_08B85EB8(game, text, name, frame.at(1u));
    func_08A6D2D4(game, holder, text);
    call_pointer(game, method, {object, holder, extra});
    gt_core_holder_destroy(game, holder);
    release_text(game, word(game, text));
}

// Same shape through the virtual at +0x9C, which fills `out` from *object_slot and the holder of the text `name`; returns `out`.
GT_FUNCTION(0x08A6BD88u, func_08A6BD88, Word, (Game &game, u32 out, Ptr<Object_08A6BD88_1> object_slot, Ptr<u8> name)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(4u);
    const u32 holder = frame.at(8u);
    const Ptr<Object_08A6BD88_object> object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->f0->f9C;
    func_08B85EB8(game, text, name, frame.at(1u));
    func_08A6D2D4(game, holder, text);
    call_pointer(game, method, {out, object, holder});
    gt_core_holder_destroy(game, holder);
    release_text(game, word(game, text));
    return out;
}

} // namespace gt::game
