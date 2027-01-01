// Structured rewrites of functions from 088CF168 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CF168 {

using namespace gt::game::structured;

} // namespace st_088CF168
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088CF168;

// (self, other): counts over other's entries the non-zero answers of its virtuals +0x9C/+0x90/+0x94/+0x98 (each one gets the previous answer
// as a flag) and returns 0, 1 or 2; the last test compares self's floats at +0x28 and +0x140.
GT_FUNCTION(0x088CF168u, evaluate_entry_flag_counts, Word, (Game &game, Ptr<Object_088CEA34> self, Ptr<Object_088CF168_1> other)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    const s32 count = signed_of(call_virtual(game, other, 0x8Cu, {other, other}).v0);
    if (count <= 0) {
        return 1u;
    }
    s32 index = 0;
    u32 total_9c = 0u;
    u32 total_90 = 0u;
    u32 total_94 = 0u;
    u32 total_98 = 0u;
    do {
        const u32 entry = static_cast<u32>(index);
        const u32 flag_9c = call_virtual(game, other, 0x9Cu, {other, entry}).v0 != 0u;
        total_9c += flag_9c;
        const u32 flag_90 = call_virtual(game, other, 0x90u, {other, entry, flag_9c}).v0 != 0u;
        total_90 += flag_90;
        const u32 flag_94 = call_virtual(game, other, 0x94u, {other, entry, flag_90}).v0 != 0u;
        total_94 += flag_94;
        total_98 += call_virtual(game, other, 0x98u, {other, entry, flag_94}).v0 != 0u;
        ++index;
    } while (index != count);
    const u32 all = static_cast<u32>(count);
    if (total_9c == 0u) {
        return 1u;
    } else if (signed_of((result = call_virtual(game, other, 0x88u, {other}).v0)) > 0) {
        return 2u;
    } else if (all == total_90 || all == total_94) {
        return 2u;
    } else if (all == total_98) {
        // v0 stays what the virtual +0x88 returned.
    } else {
        return self->f28 <= self->progress_measure ? 2u : 0u;
    }
    return result;
}

// (object: owner at +0, member at +4): clears it, drops the owner's child at +0xA4, calls the member's virtual +4 and
// ends in the owner's virtual +4; returns 0 when there is no owner.
GT_FUNCTION(0x088E5A34u, destroy_members, Void, (Game &game, Ptr<Object_088DE24C_2> object)) {
    u32 target = 0u;
    Ptr<Object_088EB410> owner = 0u;
    {
        GT_FRAME(0x10u);
        stop_both_members(game, object);
        shut_down_active_children(game, pointer_cast<u32>(object));
        const Ptr<Object_088EB410> first_owner = object->f0;
        const Ptr<Object_088E5A34_child> first_child = first_owner->children[3u].f4;
        if (first_child != 0u) {
            sleep_microseconds(game, 0x4E20u);
            Ptr<Object_088EB410> holder = object->f0;
            const Ptr<Object_088E5A34_child> child = holder->children[3u].f4;
            if (child != 0u) {
                const Ptr<Object_088E5A34_table> table = child->table;
                const u32 method = table->f2C;
                low_word_before(game, table);
                call_address(game, method, {child});
                object->f0->children[3u].f4 = 0u;
                holder = object->f0;
            }
            holder->children[3u].f4 = 0u;
        }
        const Ptr<Object_088E43D0_helper> member = object->partner;
        if (member != 0u) {
            const Ptr<Object_088E43D0_helper_table> table = member->method_table;
            const u32 method = table->f4;
            low_word_before(game, table);
            call_address(game, method, {member});
        }
        owner = object->f0;
        if (owner == 0u) {
            return;
        }
        const Ptr<Object_088E444C_table> owner_table = owner->method_table;
        target = owner_table->destroy_handler;
    }
    call_address(game, target, {owner});
}

} // namespace gt::game

