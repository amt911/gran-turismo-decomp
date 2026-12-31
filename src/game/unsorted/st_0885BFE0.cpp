// Structured rewrites of functions from 0885BFE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885BFE0 {

using namespace gt::game::structured;

} // namespace st_0885BFE0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0885BFE0;

// Locks the member at +8, calls 0x0885BF5C(this) when the byte at vtable +0x17 is set or 0x0885CF00(this) otherwise,
// unlocks and returns the pick's result.
GT_FUNCTION(0x0885D010u, set_up_race_locked, Word, (Game &game, Ptr<Object_0885BF5C> self)) {
    GT_FRAME(0x10u);
    const u32 lock = self + 8u;
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_0885CF00_table> vtable = self->table;
    u32 result;
    if (vtable->use_replay_race != 0u) result = set_up_replay_race(game, self);
    else result = submit_pending_drivers(game, self);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// Finds a slot of this + 0x118 (two words) that is free (-1) or holds `value`; the slot takes `value` and the object at
// this + 0xB8 + 0x30 * slot is set up by 0x08897470(record, extra). Returns 1 when a slot was taken, 0 otherwise.
GT_FUNCTION(0x0885D950u, assign_keyed_slot, Word, (Game &game, Ptr<Object_0885D950> self, u32 value, Ptr<Object_0885C1D0_3> extra)) {
    GT_FRAME(0x10u);
    for (u32 index = 0u; index < 2u; ++index) {
        const Ptr<Object_0885D950_slot_address> slot_address = address_of(self->slot_addresses[index]);
        const u32 slot = slot_address->slot_index;
        if (slot == 0xFFFFFFFFu || slot == value) {
            assign_from(game, address_of(self->slot_values[index]), extra);
            slot_address->slot_index = value;
            return 1u;
        }
    }
    return 0u;
}

// Creates a node with 0x08896CD8(self + 0x5BC, third, first, fourth, flag); when one is returned its word +4 takes
// `second`, 0x088F9480 registers it with a1 = node, a2 = first, a3 = fourth, 0x0889717C(third, node, first, fourth)
// gates 0x088F8924(node) and the byte at +0x50 is `flag`.
GT_FUNCTION(0x0885DF24u, create_slot_driver, Void, (Game &game, Ptr<Object_0885DDD8> self, u32 first, u32 second, Ptr<Object_0885C1D0_3> third, u32 fourth, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_088F8924> node = create_by_driver_type(game, address_of(self->f5BC), third, first, fourth, flag);
    if (node == 0u) return;
    node->f4 = second;
    set_slot_object(game, self->slot_objects, node, first, fourth);
    if (func_0889717C(game, pointer_cast<Object_0889717C>(third)) != 0u) func_088F8924(game, node);
    node->f50 = flag;
}

// Calls 0x088CA548(first), then tail-calls 0x088C97A4(result, second, third & 0xFF).
GT_FUNCTION(0x0885E25Cu, forward_to_static_instance, Word, (Game &game, u32 first, u32 second, u32 a2)) {
    const u32 third = a2 & 0xFFu;
    u32 result;
    {
        GT_FRAME(0x10u);
        result = get_forwarded_static_instance(game);
    }
    return func_088C97A4(game, result, second, third);
}

// Registration (selector 1) or destruction (selector 0) of the script bindings at 0x08CE2D7C / 0x08CE2D90, only for
// priority 0xFFFF; tail-calls 0x08B88CD4 or 0x08B88DAC, and returns 1 otherwise.
GT_FUNCTION(0x0885E360u, register_or_destroy_script_bindings, Word, (Game &game, u32 selector, u32 priority)) {
    u32 result = 1u;
    if (selector == 1u) {
        if (priority == 0xFFFFu) {
            {
                GT_FRAME(0x10u);
                reset_script_binding_record(game, &g_script_binding_record);
            }
            return Class_08CBCD48_construct(game, &g_script_binding_class_record, text_08C9F58C, &g_script_binding_record);
        }
        return 0xFFFFu;
    }
    if (selector == 0u) {
        result = 0xFFFFu;
        if (priority == 0xFFFFu) return Class_08CBCD48_destroy(game, &g_script_binding_class_record);
    }
    return result;
}

// Runs the step 0x088DA394 on word(self)[0x5AC] while 0x088DA3EC reports work, waiting 1000 between steps while the
// 64-bit time pair returned alongside is positive. Returns 1 when done, 0 when time ran out.
GT_FUNCTION(0x0885EAFCu, wait_while_entries_match, Word, (Game &game, Ptr<Object_0885EAFC> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_2> object = self->f0->f5AC;
    set_timeout_deadline(game, object, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu);
    while (do_network_entries_match(game, object) != 0u) {
        const u64 both = get_timeout_time_left(game, object);
        const u32 low = static_cast<u32>(both);
        const u32 high = static_cast<u32>(both >> 32);
        if (query_exit_game_flag(game) != 0u) {
            return 1u;
        }
        if (!(signed_of(high) > 0 || (high == 0u && low != 0u))) {
            update_ready_count_target(game, object);
            return 0u;
        }
        sleep_microseconds(game, 0x3E8u);
    }
    return 1u;
}

// Looks up an entry with 0x088F8D0C(word(self)[0x5B4], argument, index); a negative index is first replaced by
// 0x088F8A14(word(self)[0x5B4]) and answers 0 when still negative. Returns the entry + 0x20, or 0 when there is none.
GT_FUNCTION(0x0885ECF4u, Organizer_get_entried_driver_parameter, Word, (Game &game, Ptr<Object_0885ECF4> self, u32 value, s32 index)) {
    GT_FRAME(0x10u);
    if (index < 0) {
        index = signed_of(func_088F8A14(game, self->f0->f5B4, value));
        if (index < 0) {
            return 0u;
        }
    }
    const u32 entry = get_slot_entry_2(game, self->f0->f5B4, value, static_cast<u32>(index));
    return entry != 0u ? entry + 0x20u : 0u;
}

} // namespace gt::game

