// Structured rewrites of functions from 0885BCA8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885BCA8 {

using namespace gt::game::structured;

} // namespace st_0885BCA8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0885BCA8;

// Reads the 8-byte entry `index` (index) of the table whose base word is at *table (a0), starting at +0x38: v0:v1.
GT_FUNCTION(0x0885BCA8u, RaceOperator_get_series_course_code, DoubleWord, (Game &game, Ptr<Object_0885BCA8> table, u32 index)) {
    const u32 entry = table->entries + index * 8u;
    return pair(word(game, entry + 0x38u), word(game, entry + 0x3Cu));
}

// Clears the +0x78 word of *object (operator_object) and writes the byte flag (mode & 0xFF) to +0x16; a nonzero flag clears +0x15 and
// sets +0x17 to 1, a zero flag clears +0x17. Returns the object pointer.
GT_FUNCTION(0x0885BE34u, RaceOperator_set_replay_mode, Void, (Game &game, Ptr<Object_0885BE34> operator_object, u32 mode)) {
    const u32 flag = mode & 0xFFu;
    const Ptr<Object_0885BE34_object> object = operator_object->f0;
    object->f78 = 0u;
    object->replay_mode = flag;
    if (flag != 0u) {
        object->f17 = 1u;
        object->f15 = 0u;
    } else {
        object->f17 = 0u;
    }
}

// Initializes the operator at self (a0): calls 0x088627F4(self->4), 0x08B2E2B8(300000), sets the vtable +0x10 word to -1,
// then scans indices below the limit from 0x0885EC1C(self->4) with 0x0885E4DC(self->4, index) until one answers nonzero, and
// stores that index at vtable +0x10. Returns 1.
GT_FUNCTION(0x0885BF5Cu, set_up_replay_race, Word, (Game &game, Ptr<Object_0885BF5C> self)) {
    GT_FRAME(0x10u);
    set_up_race_from_replay(game, self->f4);
    sleep_microseconds(game, 0x000493E0u);
    self->table->f10 = 0xFFFFFFFFu;
    u32 index = 0u;
    while (static_cast<s32>(index) < static_cast<s32>(func_0885EC1C(game, self->f4))) {
        const u32 found = check_replay_entry_fields(game, self->f4, index);
        if (found != 0u) {
            self->table->f10 = index;
            return 1u;
        }
        index += 1u;
    }
    return 1u;
}

// Walks the records (0x188 bytes each) of the table at *(*owner (a0)); for each with a nonzero byte at +0x16 and a word at
// +0x1C other than -1, calls 0x0885EC98(owner->4, field). Returns 0 when there were records, the count otherwise.
GT_FUNCTION(0x0885C2C8u, gather_all_allowed_actions, Word, (Game &game, Ptr<Object_0885C2C8> owner)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0885C2C8_table> table = owner->allowed_action_table;
    const s32 count = static_cast<s32>(table->count);
    if (count <= 0) {
        return static_cast<u32>(count);
    }
    u32 offset = 0u;
    for (s32 index = 0; index < static_cast<s32>(owner->allowed_action_table->count); ++index, offset += 0x188u) {
        const Ptr<Object_0885C2C8_record> record = owner->allowed_action_table->f0 + offset;
        if (record->is_enabled == 0u) continue;
        const u32 field = record->f1C;
        if (field == 0xFFFFFFFFu) continue;
        gather_entry_allowed_actions(game, owner->f4, field);
    }
    return 0u;
}

// Decrements the +0x30 word of *object (member) when it is positive; returns the old value.
GT_FUNCTION(0x0885C88Cu, pop_series_course_code, Word, (Game &game, Ptr<Object_0885C88C> member)) {
    const Ptr<Object_0885C88C_object> object = member->f0;
    const u32 value = object->course_code;
    if (static_cast<s32>(value) > 0) object->course_code = value - 1u;
    return value;
}

// When the byte at +0x16 of self (a0) is set, tail-calls guest::deep_copy(self + 0x120, self + 0x50); returns the byte
// (+0x16, a1 = self + 0x50) when it is clear.
GT_FUNCTION(0x0885D52Cu, copy_parameter_if_present, Void, (Game &game, Ptr<Object_0885D52C> self)) {
    const u32 flag = self->parameter_present;
    if (flag == 0u) {
        return;
    }
    CarParameter_deep_copy(game, address_of(self->second_car_parameter), address_of(self->first_car_parameter));
}

} // namespace gt::game

