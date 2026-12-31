// Structured rewrites of functions from 08BA3EEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Applies 0x08AF2978 to each code in [a1, a2) that 0x089063A8 accepts, using the record at a3, then copies the record to
// a0 and returns a0.
GT_FUNCTION(0x08BD32F8u, append_weighted_entries, Void, (Game &game, Ptr<Object_08BD32F8> destination, Ptr<u16> first, u32 end, Ptr<Object_08BD32F8_3> record)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x10u), record->f0);
    const Saved saved(game.rt, game.ctx, frame, {{30u, 0x40u}, {22u, 0x38u}, {21u, 0x34u}, {19u, 0x2Cu}, {23u, 0x3Cu},
                                       {20u, 0x30u}, {18u, 0x28u}, {31u, 0x44u}, {17u, 0x24u}, {16u, 0x20u}});
    const Ptr<Vector4> field_10 = record->f10;
    const Ptr<Object_088853F0_1> table = record->table;
    const Ptr<Object_08BD2DF4> field_4 = record->f4;
    const u32 filter = record->filter;
    for (Ptr<u16> cursor = first; cursor != end;) {
        const u32 code = *cursor;
        const u32 accepted = is_entry_allowed_for_kind(game, table, filter, code);
        ++cursor;
        if (accepted == 0u) continue;
        put16(game, frame.at(0u), code);
        const Ptr<Object_08BD2F04> found = create_halfword_holder(game, field_4, frame.at(0u));
        const Ptr<Object_08885790_position> entry = table->entries + code * 48u + 4u;
        const float value = evaluate_plane_at_point(game, field_10, entry);
        append_weighted_value(game, word(game, frame.at(0x10u)), found, value);
    }
    destination->f10 = field_10;
    destination->f4 = field_4;
    destination->filter = filter;
    destination->f0 = word(game, frame.at(0x10u));
    destination->table = table;
}

// Applies 0x08AF10C4 to each code in [a1, a2) that 0x089063A8 accepts, using the record at a3, then copies the record to
// a0 and returns a0.
GT_FUNCTION(0x08BD344Cu, collect_weighted_codes, Void, (Game &game, Ptr<Object_08BD344C> destination, Ptr<u16> first, u32 end, Ptr<Object_08BD344C_3> record)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x10u), record->f0);
    const Saved saved(game.rt, game.ctx, frame, {{30u, 0x40u}, {22u, 0x38u}, {21u, 0x34u}, {19u, 0x2Cu}, {23u, 0x3Cu},
                                       {20u, 0x30u}, {18u, 0x28u}, {31u, 0x44u}, {17u, 0x24u}, {16u, 0x20u}});
    const Ptr<Vector4> field_10 = record->f10;
    const Ptr<Object_088853F0_1> table = record->table;
    const Ptr<Object_08BD2DF4> field_4 = record->f4;
    const u32 filter = record->f8;
    for (Ptr<u16> cursor = first; cursor != end;) {
        const u32 code = *cursor;
        const u32 accepted = is_entry_allowed_for_kind(game, table, filter, code);
        ++cursor;
        if (accepted == 0u) continue;
        put16(game, frame.at(0u), code);
        const Ptr<Object_08BD2F04> found = create_halfword_holder(game, field_4, frame.at(0u));
        const Ptr<Object_08885790_position> entry = table->entries + code * 48u + 4u;
        const float value = evaluate_plane_at_point(game, field_10, entry);
        append_value_weight_pair(game, word(game, frame.at(0x10u)), found, value);
    }
    destination->f10 = field_10;
    destination->f4 = field_4;
    destination->filter = filter;
    destination->f0 = word(game, frame.at(0x10u));
    destination->table = table;
}

} // namespace gt::game
