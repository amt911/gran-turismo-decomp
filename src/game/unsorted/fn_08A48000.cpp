// Functions from 08A48000 on, in address order.
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A4A2D4u, pdistd_assert, Void, (Game &)) {
}

GT_FUNCTION(0x08A4A2DCu, pdistd_GetHeapTotalSize, Void, (Game &)) {
}

GT_FUNCTION(0x08A4A2E4u, pdistd_DumpMemoryBlock, Void, (Game &)) {
}

// 0x08A4A350 (a1 = a signed count, a2 = a pointer to the holder): 1000, or with a count above zero the virtual at
// +0x3C of the object at *a2 (0x08CAED38 names it when that is null); the answer goes to 0x08B2E2B8 as a0.
GT_FUNCTION(0x08A4A350u, pdistd_DelayThread, Word, (Game &game, u32, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    u32 value = 0x3E8u;
    if (static_cast<s32>(a1) > 0) {
        const u32 object = word(game, a2);
        if (object == 0u) gt_core_null_object_check(game);
        value = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
    }
    frame.close();
    return func_08B2E2B8(game, value);
}

} // namespace gt::game
