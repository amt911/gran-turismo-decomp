// Structured rewrites of functions from 0892F878 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF2.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/0893.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0892F878 {

using namespace gt::game::structured;

namespace {

// Fills `record` with the data of the 64-bit entry (low, high) through 0x08936584; false when it has none.
static bool read_record_753(Runtime &rt, AllegrexContext &ctx, u32 low, u32 high, u32 record) {
    const u32 manager = call(rt, ctx, 0x089363FCu, {});
    return call(rt, ctx, 0x08936584u, {manager, 0u, low, high, record}) != 0u;
}

} // namespace

} // namespace st_0892F878
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0892F878;

// The 64-bit value at +8 of entry `index` (16 bytes each) of the table at object+0x10.
GT_FUNCTION(0x0892F878u, func_0892F878, DoubleWord, (Game &game, Ptr<Object_0892C4B8_1> self, u32 index)) {
    const Ptr<Object_0892F868_target> table = self->target;
    const Ptr<Object_0892F878_entry> entry = address_of(table->entry[index]);
    return pair(entry->f8, entry->fC);
}

// The word at +0x10 of entry `index` (16 bytes each) of the table at object+0x10.
GT_FUNCTION(0x0892F890u, func_0892F890, Word, (Game &game, Ptr<Object_0892C4B8_1> self, u32 index)) {
    const Ptr<Object_0892F868_target> table = self->target;
    return table->entries[index].f0;
}

// A field of the record of the entry that 0x0892F95C finds for (a0, kind = a1, a2); the kind picks the field.
// -1 when there is no entry or record, or the kind has no field.
GT_FUNCTION(0x0892FDA0u, get_entry_field_by_kind, Word, (Game &game, Ptr<Object_0892C4B8_1> object, u32 kind, u32 value)) {
    GT_FRAME(0xB0u);
    const u64 entry = find_entry_by_rank_and_value(game, object, kind, value);
    if ((static_cast<u32>(entry) == 0xFFFFFFFFu && static_cast<u32>(entry >> 32) == 0xFFFFFFFFu) || kind >= 0x20u) {
        return 0xFFFFFFFFu;
    }
    const u32 record = frame.at(0u);
    u32 offset = 0u;
    switch (kind) {
    case 1u:
    case 2u:
    case 4u:
    case 5u:
    case 21u:
    case 22u:
    case 23u:
    case 24u:
        offset = 0u;
        break;
    case 3u:
    case 10u:
        offset = 0xCu;
        break;
    case 8u:
    case 27u:
        offset = 2u;
        break;
    case 11u:
        offset = 0x20u;
        break;
    case 15u:
    case 16u:
    case 17u:
    case 18u:
    case 19u:
    case 20u:
    case 28u:
        offset = 4u;
        break;
    case 25u:
        offset = 0x38u;
        break;
    case 13u:
    case 14u:
        // the only kinds whose field is a whole word
        if (read_record_753(game.rt, game.ctx, static_cast<u32>(entry), static_cast<u32>(entry >> 32), record)) {
            return word(game, record);
        } else {
            return 0xFFFFFFFFu;
        }
    case 31u:
        return 30000u;
    default:
        return 0xFFFFFFFFu;
    }
    if (read_record_753(game.rt, game.ctx, static_cast<u32>(entry), static_cast<u32>(entry >> 32), record)) {
        return u16_at(game, record + offset);
    } else {
        return 0xFFFFFFFFu;
    }
}

// The 64-bit result of 0x08930140(object), or that of 0x08930110(object) when the first is -1.
GT_FUNCTION(0x08930170u, find_value_with_fallback, DoubleWord, (Game &game, Ptr<Object_08838DA8_1> object)) {
    {
        GT_FRAME(0x10u);
        const u64 found = find_value_in_slot_zero(game, object);
        if (static_cast<u32>(found) != 0xFFFFFFFFu || static_cast<u32>(found >> 32) != 0xFFFFFFFFu) return found;
    }
    return find_value_in_slot_38(game, object);
}

// A quarter (rounded toward zero) of the word at +8 of the stack block that 0x08930D20(pair, a1, block) fills.
GT_FUNCTION(0x08930DD8u, SpecDB_get_car_sell_price, Word, (Game &game, u32 pair, u32 a1)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    copy_car_record(game, pair, a1, &local_0);
    return static_cast<u32>(s32_at(game, frame.at(8u)) / 4);
}

// 1 when 0x08938CB4 accepts the value of the 64-bit entry of object a0 together with a1, else 0 (also for entry -1).
GT_FUNCTION(0x08930F8Cu, can_load_entry_resource, Word, (Game &game, Ptr<Object_08930F8C> object, Ptr<Object_0880D054_2> second)) {
    GT_FRAME(0x10u);
    const u64 entry = func_08931900(game, object);
    if (static_cast<u32>(entry) == 0xFFFFFFFFu && static_cast<u32>(entry >> 32) == 0xFFFFFFFFu) {
        return 0u;
    }
    const u32 manager = SpecDB_instance(game);
    const u32 value = func_08936578(game, manager, second, static_cast<u32>(entry), static_cast<u32>(entry >> 32));
    const u32 found = load_resource_by_key(game, g_entry_resource_key, value, second);
    return found != 0u ? 1u : 0u;
}

// Ten times the byte at +0x89 of the record at object+4.
GT_FUNCTION(0x089318C4u, func_089318C4, Word, (Game &game, Ptr<Object_089318C4> self)) {
    const Ptr<Object_089318C4_record> record = self->f4;
    return record->f89 * 10u;
}

// Ten times the byte at +0x5E of the record at object+4.
GT_FUNCTION(0x089318DCu, func_089318DC, Word, (Game &game, Ptr<Object_089318DC> self)) {
    const Ptr<Object_089318DC_record> record = self->f4;
    return record->f5E * 10u;
}

// The 64-bit value at +8 of the record at object+4.
GT_FUNCTION(0x08931900u, func_08931900, DoubleWord, (Game &game, Ptr<Object_08930F8C> self)) {
    const Ptr<Object_08931900_record> record = self->record;
    return pair(record->f8, record->fC);
}

} // namespace gt::game

