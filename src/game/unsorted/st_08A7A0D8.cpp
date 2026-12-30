// Structured rewrites of functions from 08A7A0D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When `mode` (a2) is 1, builds the object in a stack slot (filled by 0x08A810F4 with the address in a0) and passes it with
// `second` (a3) to 0x08A81F80, then destroys it. v0 is left as the last call returns it (1 when mode != 1).
GT_FUNCTION(0x08A82014u, adhoc_init_27E3E4_erase, Word, (Game &game, u32, u32 source, u32 mode, u32 second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode == 1u) {
        hMap_holder_from(game, &local_0, source);
        const Ptr<Object_08A80F84> value = local_0;
        if (value == 0u) gt_core_null_object_check(game);
        erase_entry_by_key(game, value, second);
        return gt_core_holder_destroy(game, &local_0);
    }
    return 1u;
}

} // namespace gt::game
