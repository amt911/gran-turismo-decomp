// Structured rewrites of functions from 0890703C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0890.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890703C {

using namespace gt::game::structured;

} // namespace st_0890703C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0890703C;

// Finds the first 0x40-byte entry of the table (count +0x10, entries +0x14) for which 0x08909348(entry, key) is not
// negative. Returns the entry (or 0) in v0 and that float (or -1) in v1 and f0.
GT_FUNCTION(0x08909468u, find_first_entry_in_front, DoubleWord, (Game &game, Ptr<Object_08909468> table, Ptr<Vector3> key)) {
    GT_FRAME(0x40u);
    Ptr<Object_08908F70> found = 0u;
    float score = -1.0f;
    for (s32 index = 0; index < signed_of(table->count); ++index) {
        const Ptr<Object_08908F70> entry = table->entries + static_cast<u32>(index) * 0x40u;
        const float result = get_first_item_plane_distance(game, entry, key);
        if (0.0f <= result) {
            found = entry;
            score = result;
            break;
        }
    }
    return pair(found, bits_of(score));
}

} // namespace gt::game
