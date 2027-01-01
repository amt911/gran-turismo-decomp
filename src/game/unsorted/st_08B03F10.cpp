// Structured rewrites of functions from 08B03F10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B03F10 {

using namespace gt::game::structured;

} // namespace st_08B03F10
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B03F10;

// (self, f12): walks the chain of 6-byte records starting at the signed halfword index self+0x98 into the table *(self+0xA0)
// (negative: none); each record whose halfword +2 is non-negative with bit 14 clear goes to 0x08B07F6C(self+0xC8, self, record,
// f12); the next record is the signed halfword +4 index (negative ends the walk).
GT_FUNCTION(0x08B03F10u, solve_record_chain_constraints, Void, (Game &game, Ptr<Object_08AFD994_1> self, float value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    const Ptr<Object_08B03F10_list> list = self->node_array.f40;
    const s32 first_index = s16_at(game, self + 0x98u);
    Ptr<Object_08B059D0_2> record = 0u;
    if (first_index >= 0) record = list->records + static_cast<u32>(first_index) * 6u;
    const u32 stale = local_0;
    local_10 = stale;
    local_C = 0u;
    local_8 = record;
    local_4 = list;
    local_14 = list;
    local_18 = record;
    local_1C = 0u;
    while (record != 0u) {
        const s32 flags = s16(record->flags);
        if (flags >= 0 && bit_field(static_cast<u32>(flags), 14u, 1u) == 0u) {
            solve_constraints_and_update_resting(game, address_of(self->constraints), self, record, value);
        }
        const s32 next_index = record->next_index;
        if (next_index < 0) break;
        const Ptr<Object_08B020EC_base> table = list->records;
        record = table + static_cast<u32>(next_index) * 6u;
    }
}

// (owner, object, extra): walks the 8-byte-record list at owner+0x44 starting from the signed halfword slot object+0xEC
// (negative: none); a record whose halfword +2 is non-negative goes to 0x08B047D0(owner, object, that, record, extra), any
// other to 0x08B046C0(owner, object, record, extra, extra); the next record is the signed halfword link +6.
GT_FUNCTION(0x08B04A40u, visit_element_nodes, Void, (Game &game, Ptr<Object_08B03CE4> owner, Ptr<Object_08B047D0_1> object, u32 extra)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);
    const s32 first = object->first_index;
    if (first < 0) return;
    const Ptr<Object_08B04A40_links> links = address_of(owner->links);
    Ptr<Object_08B047D0_3> record = links->records + static_cast<u32>(first) * 8u;
    const u32 garbage = local_10;
    local_30 = garbage;
    local_1C = 0u;
    local_18 = record;
    local_14 = links;
    local_20 = garbage;
    local_24 = links;
    local_28 = record;
    local_2C = 0u;
    local_0 = garbage;
    local_4 = links;
    local_8 = record;
    local_C = 0u;
    local_34 = links;
    local_38 = record;
    local_3C = 0u;
    while (record != 0u) {
        const s32 link = record->link;
        if (link >= 0) {
            report_chain_nodes(game, owner, object, static_cast<u32>(link), record, extra);
        } else {
            visit_chain_nodes(game, owner, object, pointer_cast<Object_08B046C0_2>(record), extra);
        }
        const s32 next_index = record->next_index;
        if (next_index < 0) break;
        const Ptr<Object_08B047D0_3> table = links->records;
        record = table + static_cast<u32>(next_index) * 8u;
    }
}

// Takes the flag at [object]->0x1A8 when it is clear (sets it to 1), stores the low byte of `value` at [object]+0, then clears
// the flag again when it is 1. The ll/sc pairs are plain loads and stores.
GT_FUNCTION(0x08B09040u, set_use_lan, Void, (Game &game, Ptr<Object_08B089DC> object, u32 value_word)) {
    const u32 value = value_word & 0xFFu;
    const Ptr<Object_08B08D54_flag> flag = address_of(object->inner->lock);
    const u32 locked = flag->state;
    if (locked != 0u) return;
    flag->state = 1u;
    object->inner->f0 = value;
    const Ptr<Object_08B08D54_flag> flag_again = address_of(object->inner->lock);
    if (flag_again->state != 1u) return;  // v0 stays 1, the result of the comparison
    flag_again->state = 0u;
      // the successful sc
}

} // namespace gt::game

