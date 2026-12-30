// Functions that share the helpers of this file.
#include "gt/types/0881.hpp"
#include "gt/types/08A8.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds the collection reference in holder, creates the engine from the collection and destroys the holder; returns the engine.
u32 engine_of(Game &game, u32 holder, u32 reference) {
    mCarCollection_holder_from(game, holder, reference);
    const u32 collection = word(game, holder);
    if (collection == 0u) gt_core_null_object_check(game);
    const u32 engine = func_0881B068(game, collection);
    gt_core_holder_destroy(game, holder);
    return engine;
}

// Moves the holder's object into destination (when different) and destroys the holder; returns the destroy result.
u32 move_holder(Game &game, u32 destination, u32 holder) {
    if (destination != holder) gt_core_holder_reset(game, destination, word(game, holder));
    return gt_core_holder_destroy(game, holder);
}

// Calls the object's virtual function at slot; returns its whole result (f0 is the float result).
GuestResult call_virtual_float(Game &game, u32 object, u32 slot) {
    return call_virtual(game, object, slot, {object});
}

} // namespace

// getIndexFavorite method: gives `out` (a0) the favorite index, in the collection (a1), of the car named by the a2 arguments
// at a3, as an integer; a false bool when they name no car.
GT_FUNCTION(0x0881E9C4u, MCarCollection_getIndexFavorite, Word, (Game &game, u32 out, u32 reference, u32 count, u32 arguments)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_0881BF5C_4, local_C, 0xCu);
    GT_LOCAL(Object_0881BF5C_3, local_10, 0x10u);
    const Ptr<Object_0881A880> engine = engine_of(game, address_of(local_8), reference);
    parse_car_argument(game, address_of(engine->row_count), count, arguments, &local_10, &local_C);
    const u32 code_low = local_10.code_low;
    const u32 code_high = local_10.code_high;
    if (code_low == 0xFFFFFFFFu && code_high == 0xFFFFFFFFu) {
        GT_LOCAL(u32, holder, 4u);
        adhoc_new_bool_object(game, address_of(holder), 0u);
        return move_holder(game, out, address_of(holder));
    }
    const u32 index = local_C.index;
    const u32 answer = CarCollection_get_index_favorite(game, engine, 0u, code_low, code_high, index);
    GT_LOCAL(u32, holder, 0u);
    adhoc_new_integer_object(game, address_of(holder), answer);
    return move_holder(game, out, address_of(holder));
}

// Stores the float returned by the object's virtual slot 0x54 into self + 0x14; a1 points to the holder whose object is
// used, and a null object is reported to 0x08A5BB7C first.
GT_FUNCTION(0x08A87BD4u, hFloat_assign_value, Word, (Game &game, Ptr<hFloat> self, Ptr<Object_08A87BD4_1> holder)) {
    const u32 object = holder->f0;
    GT_FRAME(0x10u);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult result = call_virtual_float(game, object, 0x54u);
    self->f14 = result.f0;
    return result.v0;
}

// a2 = mode, a3 = out. In mode 1: 0x08A87CD8 fills the text at frame+4, the object at word(out) is checked and its
// virtual +0x54 called; 0x08A87814(text, f12 = f0) runs; then the text holder is released. Always: 0x08A76AA0 fills
// frame+0, the holder is copied into self when self is not that slot, and the slot is released.
GT_FUNCTION(0x08A87DC4u, apply_float_to_constructed_text, Word, (Game &game, u32 self, u32 second, u32 mode, Ptr<Object_08A87DC4_3> out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 1u) {
        construct_entry_and_assign(game, &local_4, second);
        const Ptr<Object_08A87814> text = local_4;
        if (text == 0u) gt_core_null_object_check(game);
        const u32 object = out->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const float value = call_virtual_float(game, object, 0x54u).f0;
        func_08A87814(game, text, value);
        gt_core_holder_destroy(game, &local_4);
    }
    Holder_make_empty(game, address_of(local_0));
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
