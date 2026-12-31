// Functions that share the helpers of this file.
#include "gt/types/08BB.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Puts `item` (if any) back into the pool of size class `key`; the class record found is cached at context +0x34.
// `key_slot` is guest stack space that holds the key for the search.
void return_to_class(Game &game, u32 key, u32 item, u32 key_slot) {
    const u32 context = get_size_class_pools(game);
    put(game, key_slot, key);
    u32 record = word(game, context + 0x34u);
    if (record == 0u || word(game, record + 0x10u) != key) {
        const u32 found = find_upper_bound(game, word(game, context + 0x24u), word(game, context + 0x28u), key_slot, 0x08BB1B40u);
        record = word(game, found);
        put(game, context + 0x34u, record);
    }
    if (item != 0u) {
        const u32 head = word(game, record + 0xCu);
        const u32 count = word(game, record + 0x1Cu) - 1u;
        put(game, record + 0x1Cu, count);
        put(game, item, head);
        put(game, record + 0xCu, item);
    }
}
// Frees a shared record: its chain word (+0xC) to the size class 4 pool, then the record to the size class 0x14 pool.
void free_record(Game &game, u32 record, u32 key_slot) {
    return_to_class(game, 4u, word(game, record + 0xCu), key_slot);
    put(game, record + 0xCu, 0u);
    release_node_chain(game, record);
    return_to_class(game, 0x14u, record, key_slot);
}
// Clears the field, drops one use of its record and frees it on the last.
void drop_record_field(Game &game, u32 field, u32 key_slot) {
    const u32 record = word(game, field);
    put(game, field, 0u);
    if (record == 0u) return;
    const u32 uses = word(game, record + 0x10u) - 1u;
    put(game, record + 0x10u, uses);
    if (uses == 0u) free_record(game, record, key_slot);
}

} // namespace

// The teardown of a container `self`: empties its tree (+4..+0x14) and the range at +0x18, then drops the shared records
// at +0x28, +0x24 and +0x2C (the one at +0x28 is also freed first when its count is already 0). Last +0x30 = 0.
GT_FUNCTION(0x08BB2FB4u, destroy_tree_container, Void, (Game &game, Ptr<Object_08BB2CFC> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08BB295C> header = address_of(self->f4);
    for_each_node_pointer(game, word(game, self + 0xCu), header, 0x08BB1B08u);
    destroy_binary_tree_subtree(game, self, word(game, self + 8u));
    put(game, self + 0x10u, header);
    put(game, self + 0xCu, header);
    put(game, self + 8u, 0u);
    self->f4.element = 0u;
    for_each_counted_pointer(game, word(game, self + 0x18u), self->counted_pointers.end, 0x08BB1B08u);
    erase_handle_range(game, address_of(self->counted_pointers), word(game, self + 0x18u), self->counted_pointers.end);
    const Ptr<Object_08BB2FB4_record> record = self->record;
    if (record != 0u && record->reference_count == 0u) free_record(game, record, frame.at(0u));
    drop_record_field(game, self + 0x28u, frame.at(0u));
    drop_record_field(game, self + 0x24u, frame.at(0u));
    drop_record_field(game, self + 0x2Cu, frame.at(0u));
    self->f30 = 0u;
}

} // namespace gt::game
