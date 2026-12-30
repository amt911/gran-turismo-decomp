// Structured rewrites of functions from 08811684 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C87.hpp"
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0892.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08811684_r144 {

using namespace gt::game::structured;

} // namespace st_08811684_r144
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08811684_r144;

// Registers an error table: with a0 == 1 gives v0 = 0xFFFF, and when a1 is also 0xFFFF it logs two messages
// (0x08B2095C) and tail-calls 0x08A92114 with the handler table; otherwise v0 is 1 (or 0xFFFF after a0 == 1).
GT_FUNCTION(0x08817A68u, mCalendar_enlist_class, Word, (Game &game, u32 selector, u32 code)) {
    {
        GT_FRAME(0x10u);
        if (selector != 1u) {
            return 1u;
        }
        if (code != 0xFFFFu) return 0xFFFFu;
        func_08B2095C(game, &g_mcalendar_garage_event_map, data_garage_event_entries, 5u);
        func_08B2095C(game, &g_mcalendar_run_course_event_map, data_run_course_event_entries, 5u);
    }
    return ClassRecord_enlist(game, &g_calendar_class_record, text_08C98D3C, 0x1Cu, 0x08817A1Cu, 0x08818C2Cu, 0x08817A40u);
}

// For every row (0x22 bytes, pointer at table + 0x30, row count at table + 0) and each of its 32 entries with a flag nibble set, counts
// those that 0x0881A8C0 does not know yet and, when `limit` is zero, records them with 0x0881B758. Returns the count.
GT_FUNCTION(0x0881B820u, add_unowned_car_colors, Word, (Game &game, Ptr<Object_0881A880> self, Ptr<Object_0881A880> table, u32 limit_word)) {
    const u32 limit = limit_word & 0xFFu;
    GT_FRAME(0x40u);
    const s32 rows = table->row_count;
    put(game, frame.at(8u), limit);
    put(game, frame.at(0u), static_cast<u32>(rows));
    put(game, frame.at(4u), 0u);
    if (rows > 0) {
        s32 row = 0;
        u32 offset = 0u;
        do {
            for (u32 entry = 0u; entry < 0x20u; ++entry) {
                const Ptr<Object_0892C810_1> record = table->entry_base + offset;
                if ((record->f2[entry] & 0xFu) == 0u) continue;
                const u32 key = record->f0;
                // A nonzero answer ends the row.
                if (is_record_flag_set(game, text_08C98F20, record, key, 0u) != 0u) break;
                // a1 is left as the previous call left it.
                const s32 known = signed_of(get_color_owned_count(game, self, record, key, 0u, entry));
                if (known > 0) continue;
                put(game, frame.at(4u), word(game, frame.at(4u)) + 1u);
                if (word(game, frame.at(8u)) == 0u) add_owned_car(game, self, table, key, 0u, entry);
            }
            ++row;
            offset += 0x22u;
        } while (s32_at(game, frame.at(0u)) != row);
    }
    return word(game, frame.at(4u));
}

} // namespace gt::game

