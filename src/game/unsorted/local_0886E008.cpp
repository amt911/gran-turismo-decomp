// Functions that share the helpers of this file.
#include "gt/globals/08CF2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0893.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The table, its selected record and the signed record index held in the byte at table + 8.
struct Record {
    u32 table;
    u32 record;
    u32 index;
};
Record locate_record(Game &game, u32 self) {
    const u32 table = word(game, self);
    const u32 index = static_cast<u32>(s8_at(game, table + 8u));
    const u32 record = table + (index << 9) - (index << 7);
    return Record{table, record, index};
}
// Stores the low halfword of `value` at `offset` of the selected record.
void store_record_half(Game &game, u32 self, u32 value, u32 offset) {
    const Record r = locate_record(game, self);
    put16(game, r.record + offset, value);
}

} // namespace

// Turns state 6 of `self` on (`enable` != 0) or off if needed, then forwards `enable` to 0x088738DC for the member at self[0x70]+0x28.
GT_FUNCTION(0x0886E008u, set_child_six_enabled, Void, (Game &game, Ptr<Object_0886E008> self, u32 enable)) {
    GT_FRAME(0x10u);
    if (enable != 0u) {
        if (get_child(game, pointer_cast<Object_0886A9A0>(self), 6u) == 0u) {
            attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), address_of(self->child->f28));
        }
    } else {
        if (get_child(game, pointer_cast<Object_0886A9A0>(self), 6u) != 0u) remove_child(game, pointer_cast<Object_0886AA0C>(self), 6u);
    }
    const Ptr<Object_0886AAA4_1> target = address_of(self->child->f28);
    frame.close();
    return func_088738DC(game, target, enable);
}

// 0x088A62E4: a1 stored as the halfword at +0x192; v0 = table.
GT_FUNCTION(0x088A62E4u, CarParameter_set_quicktune_power, Void, (Game &game, u32 self, u32 value)) {
    store_record_half(game, self, value, 0x192u);
}

// 0x088A6324: a1 stored as the halfword at +0x190; v0 = table.
GT_FUNCTION(0x088A6324u, CarParameter_set_quicktune_weight, Void, (Game &game, u32 self, u32 value)) {
    store_record_half(game, self, value, 0x190u);
}

// Destroys the two objects of ring slot `index` (a0): each non-null one gets its virtual +4 and its slot is cleared.
GT_FUNCTION(0x08930888u, destroy_ring_slot_objects, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    for (const u32 base : {(&g_ring_slot_table).address, table_ring_slots.address}) {
        const Ptr<Object_08930888_slot> slot = base + index * 4u;
        const u32 object = slot->f0;
        result = object;
        if (object != 0u) {
            result = call_slot(game, object, 4u, {object}).v0;
            slot->f0 = 0u;
        }
    }
    return result;
}

// Looks up the id at a0 + 0x10/+0x14 through 0x089363FC/0x08936578, fills the stack record with 0x08936544
// and returns 0x08937D90(...) when it succeeds, else 0.
GT_FUNCTION(0x08932248u, get_record_string_by_id, Word, (Game &game, Ptr<Object_08932248> self)) {
    GT_FRAME(0x30u);
    const u32 first = SpecDB_instance(game);
    const u32 second = func_08936578(game, first, 0u, self->record_id_low, self->record_id_high);
    const Ptr<Object_089364AC> third = SpecDB_instance(game);
    const u32 sp = frame.at(0u);
    const u32 found = static_cast<u32>(load_resource_from_indexed_table(game, third, second, 0x22u, sp));
    if (found == 0u) return 0u;
    const Ptr<Object_08932248_again> again = SpecDB_instance(game);
    return get_string_by_index(game, again->f1EC, word(game, sp + 4u));
}

} // namespace gt::game
