// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The shared body of 0x08828024 / 0x088280F8 / 0x088281CC / 0x088282A0: a temporary at sp+4 gets a value from
// func_088248E4, its +0x14 goes through the site's own accessor, the temporary is released with func_08A5B9EC, a
// second temporary at sp+8 comes from func_08824774, func_08A52AB8(sp, second, value, -1, 0, 0) builds the result,
// which is assigned to a0 when a0 is not sp; both temporaries are released. v0 = the last release's answer.
u32 build_value_from_temporaries(Game &game, u32 out, u32 a1, u32 accessor) {
    Frame frame(game, 0x30u);
    func_088248E4(game, frame.at(4u), a1);
    u32 first = word(game, frame.at(4u));
    if (first == 0u) gt_core_null_object_check(game);
    first = word(game, first + 0x14u);
    gt_core_holder_destroy(game, frame.at(4u));
    const u32 value = call_address(game, accessor, {first}).v0;
    func_08824774(game, frame.at(8u));
    const u32 second = word(game, frame.at(8u));
    if (second == 0u) gt_core_null_object_check(game);
    func_08A52AB8(game, frame.at(0u), second, value, 0xFFFFFFFFu, 0u, 0u);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    return gt_core_holder_destroy(game, frame.at(8u));
}

} // namespace

GT_FUNCTION(0x088281CCu, MRaceOperator_getMemoryAssign_WithoutReplay, Word, (Game &game, u32 out, u32 a1)) {
    return build_value_from_temporaries(game, out, a1, 0x0885C3B0u);
}

} // namespace gt::game
