// Structured rewrites of functions from 08924690 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/types/0893.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08924690 {

using namespace gt::game::structured;

} // namespace st_08924690
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08924690;

// Returns the value paired with the key in argument 1 in the table of (key, value) pairs at 0x08CDDDAC (key -1 ends it);
// when the key is not there, the first pair's value.
GT_FUNCTION(0x0893641Cu, find_table_value_with_fallback, Word, (Game &game, u32, u32 key)) {
    const Ptr<Object_0893641C_table> table = &g_lookup_table_with_fallback;
    const u32 first_key = table->first_key;
    const u32 fallback = table->f4;
    if (first_key == 0xFFFFFFFFu) {
        return fallback;
    }
    u32 index = 0u;
    for (u32 entry_key = first_key; entry_key != key;) {
        ++index;
        entry_key = table[index].first_key;
        if (entry_key == 0xFFFFFFFFu) {
            return fallback;
        }
    }
    return table[index].f4;
}

} // namespace gt::game

