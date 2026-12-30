// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The shared body of 0x08A5E338 / 0x08A5E40C / 0x08A835B0 / 0x08A83684 / 0x08A8B410 (a0 = object, a1 = output, a3 =
// pointer to the list object): the list object's virtual at `virtual_offset` runs twice (a2 = the second call's v0 and a3
// its v1 go on), the middle call combines the object's +0x18/+0x1C with it, `last` builds the result at sp from the
// middle call's v0/v1, the result is assigned to a1 when a1 is not sp and destroyed.
u32 build_from_two_virtuals(Game &game, u32 self, u32 out, u32 source, u32 assert_string, u32 virtual_offset, u32 middle, u32 last, bool vtable_in_v1 = true) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + virtual_offset), {object});
    object = word(game, source);
    const u32 first = word(game, self + 0x18u);
    const u32 second = word(game, self + 0x1Cu);
    if (object == 0u) gt_core_null_object_check(game);
    if (vtable_in_v1) high_word_before(game, word(game, object));  // a method with no high word leaves it
    const GuestResult inner = call_pointer(game, word(game, word(game, object) + virtual_offset), {object});
    const GuestResult middle_result = call_address(game, middle, {first, second, inner.v0, inner.v1});
    // The final call's a1 is the middle callee's leftover: the asm never sets it again before the `jal`.
    call_address(game, last, {address_of(local_0), middle_result.a1, middle_result.v0, middle_result.v1});
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08A5E40Cu, build_two_virtuals_value_with_text, Word, (Game &game, Ptr<Object_08A5E40C> self, u32 out, u32, u32 source)) {
    return build_from_two_virtuals(game, self, out, source, text_08CB0080, 0x50u, 0x08B708C4u, 0x08A5DEE8u);
}

GT_FUNCTION(0x08A8B410u, build_from_two_virtuals_2, Word, (Game &game, Ptr<Object_08A5E40C> self, u32 out, u32, u32 source)) {
    return build_from_two_virtuals(game, self, out, source, text_08CB1BE8, 0x58u, 0x08B71720u, 0x08A8B098u, false);
}

} // namespace gt::game
