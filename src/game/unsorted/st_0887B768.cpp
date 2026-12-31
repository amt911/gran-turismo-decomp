// Structured rewrites of functions from 0887B768 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self = a0: stores vtable 0x08CC1460, runs 0x08882854(word(self+0xC), word(self+8)), releases the helper at self+0x10 through its slot 0 (the table
// and word(self+0xC)), clears both fields, stores vtable 0x08CBF428 and tail-calls 0x08B64654(self).
GT_FUNCTION(0x08882928u, Class_08CC1460_destroy_and_free, Void, (Game &game, Ptr<Object_08881A4C> self)) {
    GT_FRAME(0x10u);
    const u32 table = methods_08CC1460;
    const Ptr<Object_088737EC> first = self->first_table;
    const Ptr<Object_0886AF24> second = self->f8;
    self->method_table = table;
    release_block_and_handle(game, first, second);
    const Ptr<Object_08882928_helper> helper = self->helper;
    if (helper != 0u) {
        const Ptr<u32> vtable = helper->vtable;
        call_pointer(game, *vtable, {helper, self->first_table});
        self->helper = 0u;
        self->first_table = 0u;
    }
    self->method_table = methods_08CBF428;
    frame.close();
    operator_delete(game, self);
}

// self = manager, key, ids = u16 id list, count, flag_a, flag_b. When 0x088D4C50(word(self+4)+4) is zero, activates each object 0x088DA588
// returns; then scans the ids until one reports through 0x088D6204/0x088DB2C8; finally posts a 0x25 record per id.
GT_FUNCTION(0x0888BD14u, Class_08CC1B78_activate_slots_and_schedule_finish, Word, (Game &game, Ptr<Object_0888B1F8> self, Ptr<Object_0888BD14_1> key, Ptr<u16> ids, s32 count, u32 flag_a_word, u32 flag_b_word)) {
    u32 result = 0u;
    const u32 flag_a = flag_a_word & 0xFFu;
    const u32 flag_b = flag_b_word & 0xFFu;
    GT_FRAME(0xE0u);
    const u32 found = RaceParameter_endless(game, address_of(self->entry_list->course_codes[0u]));
    if (found == 0u) {
        if (count <= 0) return found;
        for (s32 i = 0; i < count; ++i) {
            const u32 object = get_slot_selected_object(game, self->entry_list, ids[i]);
            if (object == 0u) continue;
            if (flag_b != 0u) {
                call_virtual(game, object, 0x1Cu, {object, 1u});
                call_virtual(game, object, 0x18u, {object, 1u, 0x50u});
            } else {
                call_virtual(game, object, 0x1Cu, {object, 1u});
                call_virtual(game, object, 0x14u, {object, 0u});
            }
        }
    } else if (count <= 0) {
        return flag_a ^ 1u;
    }
    const u32 posted_flag = flag_a ^ 1u;
    put(game, frame.at(0xA0u), posted_flag);
    u32 matched = 0u;
    u32 visited = 0u;
    Ptr<u16> cursor = ids;
    do {
        const u32 id = *cursor;
        const Ptr<Object_088D0918> slot = get_slot_subobject(game, self->entry_list, id);
        func_088D0918(game, slot);
        const u32 kind = RaceParameter_finish_type(game, key); result = kind;
        if (kind == 0u) {
            if ((result = is_mask_bit_set_2(game, self->entry_list, id)) != 0u) {
                func_08917AB0(game, self->race_manager);
                matched = 1u;
                const Ptr<Object_08865F04_2> owner = self->entry_list;
                const u32 value = RaceParameter_time_to_finish(game, key);
                result = schedule_delayed_deadline(game, owner, value, word(game, frame.at(0xA0u)) & 0xFFu, 0x22u);
            }
        } else if (kind == 1u) {
            func_08917AB0(game, self->race_manager);
            matched = 1u;
            const Ptr<Object_08865F04_2> owner = self->entry_list;
            const u32 value = RaceParameter_time_to_finish(game, key);
            result = schedule_delayed_deadline(game, owner, value, word(game, frame.at(0xA0u)) & 0xFFu, 0x22u);
        }
        ++visited;
        ++cursor;
    } while (visited != static_cast<u32>(count) && matched == 0u);
    cursor = ids;
    for (s32 i = 0; i < count; ++i) {
        const u32 id = *cursor;
        put(game, frame.at(0u), 0x25u);
        put(game, frame.at(8u), id);
        ++cursor;
        put(game, frame.at(0xCu), 0x22u);
        put8(game, frame.at(0x10u), flag_a);
        const u32 status = is_mask_bit_set_2(game, self->entry_list, id);
        put8(game, frame.at(0x11u), status);
        result = invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
    }
    return result;
}

} // namespace gt::game
