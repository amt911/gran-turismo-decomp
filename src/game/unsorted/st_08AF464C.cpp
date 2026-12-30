// Structured rewrites of functions from 08AF464C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0888.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AF.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08AF6D14(self); if it returns non-zero, tail-calls 0x08AF7504(self) after closing the frame, otherwise
// returns that result (v0 from the first call).
GT_FUNCTION(0x08AF75A0u, reset_entries_if_held, Void, (Game &game, Ptr<Object_0890153C> self)) {
    GT_FRAME(0x10u);
    const u32 holds = func_08AF6D14(game, pointer_cast<Object_08AF6D14>(self));
    if (holds != 0u) {
        frame.close();
        reset_entries_and_restore_magic(game, self);
    }
}

// When +0x34 of the object is set, gets a [begin, end) range of 8-byte entries from 0x08AF9DF0(object, a3, a2, a3) and
// calls 0x08AFA208(object, a1, low byte of a2, entry +4, t0) on each.
GT_FUNCTION(0x08AFA2BCu, apply_to_matching_entries, Void, (Game &game, Ptr<Object_088853F0_1> object, u32 target, u32 selector, u32 key, Ptr<Object_08AF7FF8_1> extra)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    if (object->name_entries == 0u) {
        return;
    }
    const u64 range = find_string_range(game, object, key, selector, key);
    const u32 end = static_cast<u32>(range >> 32);
    local_10 = static_cast<u32>(range);
    local_14 = end;
    local_0 = static_cast<u32>(range);
    local_4 = end;
    for (Ptr<Object_08AFA2BC_entry> entry = static_cast<u32>(range); entry != end; ++entry) {
        run_entry_by_selector(game, object, target, selector & 0xFFu, entry->f4, extra);
    }
}

} // namespace gt::game
