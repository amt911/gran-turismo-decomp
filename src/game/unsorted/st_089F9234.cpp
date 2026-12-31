// Structured rewrites of functions from 089F9234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/089F.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a temporary from `source` (virtual +8 writes it through a stack record holding an empty string), releases the string,
// hands the temporary to 0x089F7C44 for `object` and then to 0x089F9B74. Arguments: object, source.
GT_FUNCTION(0x089F9234u, set_end_values_from_object, Void, (Game &game, Ptr<Object_089F7C44> object, Ptr<Object_089F9234_1> source)) {
    GT_FRAME(0x50u);
    const Saved callers(game.rt, game.ctx, frame, {{18u, 0x38u}, {16u, 0x30u}, {19u, 0x3Cu}, {31u, 0x40u}, {17u, 0x34u}});
    GT_LOCAL(Object_089F7BD4_1, temporary, 4u);
    const u32 record = frame.at(0x14u);
    const u32 empty_header = &g_empty_string_sentinel;
    construct_with_default_record_2(game, pointer_cast<Object_089F9B34>(&temporary));

    const Ptr<Object_089F9234_table> table = source->method_table;
    put(game, frame.at(0x18u), empty_header + 0xCu);
    put(game, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(game, record, methods_08CCFCB0);
    put(game, frame.at(0x20u), address_of(temporary));
    call_pointer(game, table->set_end_values, {source, record, table});

    const u32 text = word(game, frame.at(0x18u));
    const u32 header = text - 0xCu;
    put(game, record, methods_08CCD990);
      // still in v0 for the callees when the string is the empty one
    if (header != empty_header) {
        const s32 remaining = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, header);
    }
    set_all_end_values_2(game, object, &temporary);
    destroy_range_and_free(game, pointer_cast<Object_089F9B34>(&temporary));
}

} // namespace gt::game
