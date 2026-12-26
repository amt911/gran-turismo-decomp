// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The four-element sibling of build_float_strings, in a body of its own: its original keeps the array in s3 (set in
// the delay slot of the filler call) and the count in s2, and one word more than 0x0882EE14 loads — `lw a1, 0x8($sp)`
// is the delay slot of `beq $s6, $s3`, so that word is a1 for the last 0x08A5B9EC whichever way the branch goes.
u32 build_float_strings4(Game &game, u32 output, u32 incoming_a1) {
    Frame frame(game, 0x40u);
    const u32 values = frame.at(0xCu);   // s5
    const u32 array = frame.at(8u);      // s3
    const u32 temporary = frame.at(4u);  // s1
    func_088297A8(game, temporary, incoming_a1);  // a1 is still the caller's
    const u32 object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_088294D0(game, object);
    gt_core_holder_destroy(game, temporary);
    const u32 filled = func_0885E710(game, converted);
    func_08917FAC(game, values, filled, 0u);
    func_08A98C1C(game, array, 4u);
    u32 index = 0u;              // s1
    do {
        const u32 offset = index << 2;
        const u32 element = word(game, word(game, array) + 0x14u) + offset;
        const float value = float_at(game, values + offset);
        ++index;
        adhoc_new_float_object(game, frame.at(0u), value);
        if (element != frame.at(0u)) gt_core_holder_reset(game, element, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    } while (index != 4u);
    // One load for both paths, as the delay slot does it: the array's word is a1 here and for the call after the branch.
    const u32 array_value = word(game, array);
    if (output != array) gt_core_holder_reset(game, output, array_value);
    return gt_core_holder_destroy(game, array);
}

} // namespace

GT_FUNCTION(0x0882EF30u, MOrganizer_getCameraSubjectQuaternion, Word, (Game &game, u32 output, u32 incoming_a1)) {
    return build_float_strings4(game, output, incoming_a1);
}

} // namespace gt::game
