// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x0884DDA8 family (a0 = the output string, a1 unused, a2 = a count, a3 = pointer to the held object): `make` fills the
// temporary at sp+4, `convert` turns the object it wrote (asserted non-null) into a value; the temporary is released. With a
// positive count the held object's virtual +0x3C is forwarded to `set` (as 0/1 for the `as_bool` sites), otherwise `get`
// formats the value into the temporary at sp and that is assigned to the output (then released as well).
u32 convert_from_source(Game &game, u32 out, u32 a1, u32 count, u32 holder, u32 make, u32 make_message, u32 convert, u32 held_message, u32 set, u32 get, bool as_bool) {
    Frame frame(game, 0x30u);
    const u32 made = frame.at(4u);
    call_address(game, make, {made, a1});
    const u32 object = word(game, made);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = call_address(game, convert, {object}).v0;
    gt_core_holder_destroy(game, made);
    if (static_cast<s32>(count) > 0) {
        const u32 held = word(game, holder);
        if (held == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, word(game, word(game, held) + 0x3Cu), {held}).v0;
        return call_address(game, set, {converted, as_bool ? (value != 0u ? 1u : 0u) : value}).v0;
    }
    const u32 text = call_address(game, get, {converted}).v0;
    adhoc_new_integer_object(game, frame.at(0u), text);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace

GT_FUNCTION(0x0884E7E4u, MCarDriverParameter_academy_flag, Word, (Game &game, u32 out, u32 a1, u32 count, Ptr<Object_0884E7E4_3> holder)) {
    return convert_from_source(game, out, a1, count, holder, 0x0884D660u, 0x08C9D198u, 0x0884D3D8u, 0x08C9D158u, 0x088970C8u, 0x088970B8u, true);
}

} // namespace gt::game
