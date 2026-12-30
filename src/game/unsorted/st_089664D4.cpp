// Structured rewrites of functions from 089664D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Applies preset 0-4 (a1) to the object (a0): 0 switches it off through 0x08966480, 1-3 switch it on and hand 0.5, 0.0 or 1.0 to
// 0x089661B8, 4 goes to 0x089662F8. Any other preset does nothing.
GT_FUNCTION(0x089664D4u, apply_vertical_scale_preset, Word, (Game &game, Ptr<Object_08808D54> object, u32 preset)) {
    if (preset >= 5u) {
        return 0u;
    }
    // v0 is left at the address of the jump table entry.
    if (preset == 0u) {
        return Class_08C8B5E0_set_guarded_bit_seven(game, object, 0u);
    }
    if (preset == 4u) {
        return Class_08C8B5E0_set_flag_bits_seven_nine(game, object, 1u);
    }
    {
        GT_FRAME(0x10u);
        Class_08C8B5E0_set_guarded_bit_seven(game, object, 1u);
    }
    const float level = preset == 1u ? 0.5f : preset == 2u ? 0.0f : 1.0f;
    return Class_08C8B5E0_set_scale_y(game, object, level);
}

} // namespace gt::game
