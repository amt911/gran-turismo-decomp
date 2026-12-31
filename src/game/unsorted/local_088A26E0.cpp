// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Takes the first free slot of the pool of `self` for `key` and sets up its 1072-byte object from `args`.
// Returns the object, or 0 when no slot is free.
GT_FUNCTION(0x088A26E0u, create_car_in_free_slot, Word, (Game &game, Ptr<Object_08891080_2> self, u32 key, Ptr<Object_088A26E0_2> args)) {
    GT_FRAME(0x20u);
    const u32 first = args->f0;
    if (first != 0u) set_record_value(game, self->record_map, key, first);
    const s32 count = signed_of(self->slot_count);
    if (count <= 0) return 0u;
    const Ptr<u8> flags = self->slot_flags;
    s32 index = 0;
    while (flags[index] != 0u) {
        ++index;
        if (index == count) return 0u;
    }
    const u32 slot = static_cast<u32>(index);
    const Ptr<Object_088A1324_array> pool = self->entries;
    flags[slot] = 1u;
    const Ptr<Object_088A3710> object = address_of(pool->car_slots[slot]);
    const Ptr<s16> indices = self->slot_map;
    indices[key] = slot;
    if (object == 0u) return 0u;
    const Ptr<Object_0881AFA0_1> extra = args->f4;
    const u32 wide_slot = static_cast<u32>(static_cast<s16>(slot));
    if (extra != 0u) {
        low_word_before(game, indices);
        high_word_before(game, indices + key * 2u);
        set_car_parameter_2(game, object, extra);
    }
    const Ptr<Object_088A26E0_table> table = object->table;
    const u32 method = table->method;
    low_word_before(game, table);
    high_word_before(game, method);
    if (extra != 0u) {
        call_address(game, method, {object, 0u});
    } else {
        call_address(game, method, {object, 0u, slot * 1072u, wide_slot});
    }
    const Ptr<Object_088A6068_1> elements = self->records;
    low_word_before(game, slot * 112u);
    high_word_before(game, elements);
    build_current_entry_parameters(game, address_of(object->car_parameters), elements + slot * 1680u);
    if (args->f9 == 0u) {
        const Ptr<Object_088A3710_1> entries = self->slot_entries;
        func_088A3710(game, object, entries + slot * 20u);
    }
    if (self->is_initialized != 0u) free_node_and_linked(game, self->record_map, key);
    self->used_count += 1u;
    return object;
}

// Allocates and constructs a 0x318-byte object, stores it at object+0x4C4 of the holder's object and ends with
// 0x0892F0A8(that object, object+0x38+384*(s8)(object+8)).
GT_FUNCTION(0x088A657Cu, create_and_unpack_record_sections, Void, (Game &game, Ptr<Object_088A657C> holder)) {
    const Ptr<Object_088A657C_current> object = holder->current;
    Ptr<Object_088A657C_current> current = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0892EFB4> created = static_cast<u32>(operator_new(game, 0x318u));
        clear_allocated_object_fields(game, created);
        object->created_object = created;
        current = holder->current;
    }
    const s32 level = current->level;
    const Ptr<Object_0892F0A8_1> record = address_of(current->records[level]);
    low_word_before(game, static_cast<u32>(level) * 128u);
    high_word_before(game, current);
    unpack_record_sections(game, current->created_object, record);
}

} // namespace gt::game
