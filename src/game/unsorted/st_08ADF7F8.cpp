// Structured rewrites of functions from 08ADF7F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up the entry for a0 in table 0x08C91128 with 0x08ADDD88; if found, calls 0x08ADF670(entry, a1, 0.0),
// otherwise returns 0. v0 is the lookup result or whatever 0x08ADF670 returns.
GT_FUNCTION(0x08ADF7F8u, stop_active_slot, Word, (Game &game, u32 key, u32 extra)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> entry = get_active_slot(game, key, text_08C91128);
    if (entry != 0u) return stop_with_optional_fade(game, entry, extra, 0.0f);
    return entry;
}

} // namespace gt::game
