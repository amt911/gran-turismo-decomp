// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The shared body of 0x08828024 / 0x088280F8 / 0x088281CC / 0x088282A0: a temporary at sp+4 gets a value from
// mRaceOperator_holder_from, its +0x14 goes through the site's own accessor, the temporary is released with gt_core_holder_destroy, a
// second temporary at sp+8 comes from func_08824774, make_record_object(sp, second, value, -1, 0, 0) builds the result,
// which is assigned to a0 when a0 is not sp; both temporaries are released. v0 = the last release's answer.
u32 build_value_from_temporaries(Game &game, u32 out, u32 source, u32 accessor) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    mRaceOperator_holder_from(game, &local_4, source);
    u32 first = local_4;
    if (first == 0u) gt_core_null_object_check(game);
    first = word(game, first + 0x14u);
    gt_core_holder_destroy(game, &local_4);
    const u32 value = call_address(game, accessor, {first}).v0;
    func_08824774(game, address_of(local_8));
    const u32 second = local_8;
    if (second == 0u) gt_core_null_object_check(game);
    make_record_object(game, &local_0, second, value, 0xFFFFFFFFu, 0u, 0u);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &local_8);
}

} // namespace

GT_FUNCTION(0x088281CCu, MRaceOperator_getMemoryAssign_WithoutReplay, Word, (Game &game, u32 out, u32 source)) {
    return build_value_from_temporaries(game, out, source, 0x0885C3B0u);
}

} // namespace gt::game
