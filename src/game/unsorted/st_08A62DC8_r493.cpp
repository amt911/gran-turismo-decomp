// Structured rewrites of functions from 08A62DC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A8.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With a2 == 1: 0x08A82F70 fills the frame slot with a handle; the object *a3 gets its vtable +0x40 method called and
// 0x08A82C24(handle, -, its 64-bit result) follows; the slot is released. Otherwise v0 = 1.
GT_FUNCTION(0x08A82FB0u, set_handle_from_virtual_result, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_08A82FB0_3> cell)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 0u);
    if (mode == 1u) {
        build_handle_from_source(game, &scratch, source);
        const Ptr<Object_08A82C24> handle = scratch;
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 object = cell->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const GuestResult both = call_virtual(game, object, 0x40u, {object});
        const u32 low = both.v0;
        const u32 high = both.v1;
        func_08A82C24(game, handle, 0u, low, high);
        return gt_core_holder_destroy(game, &scratch);
    }
    return 1u;
}

} // namespace gt::game
