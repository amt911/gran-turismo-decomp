// Functions that share the helpers of this file.
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_virtual_v0(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_virtual(game, object, slot, arguments).v0;
}

} // namespace

// 0x08B437C0 (a0 = object): renews the object's registration handles. func_08B3EE8C(object + 0x8DC, virtual slot 0x90 with this)
// names the registration; a null answer ends the function after the virtual slot 0x40 runs (v0 = its answer). Otherwise its byte +4
// is set to 1 and the first non-zero flag byte among the table's `count` bytes at object + 0x854 names an entry of the pointer table
// at object + 0x454 (no such byte goes on to the key). Each entry walks its items through the next pointer at entry + 8: an
// item whose byte +8 is set and whose s16 +0x16 differs from the virtual slot 0x90 answer takes that answer again into +0x16. Then
// a 0xC-byte key {0, 0, slot 0x90 answer in the high half of +8} is passed to send_command_to_entries(object, 0x4E23, key, 0xC, 1, 1, 0, 0),
// a zero answer returns v0 = 0, and the 64-bit answer of the virtual slot 0x8C (v0:v1) is stored at +0x30 / +0x34 of every node of
// the list func_08B3F3C8(object + 0x8DC) names (next at node + 8), v0 = 0.
// Branches the compared cases will not take (checked against the asm by hand): the `bltz` arm at 0x08B4384C is dead (the counter
// only counts up from 0, and the index is copied into a3 in the `bgez` delay slot on both arms); a null item slot skips the slot
// work; `count` 0 makes the flag scan read the first byte and stop.
GT_FUNCTION(0x08B437C0u, refresh_registration_handles, Void, (Game &game, Ptr<Object_08B08450> object)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08B3EBF4> registration = address_of(object->slot_map);
    const u32 handle = call_virtual_v0(game, object, 0x90u, {object});
    const Ptr<Object_08B437C0_table> table = func_08B3EE8C(game, registration, handle);
    if (table == 0u) {
        call_virtual(game, object, 0x40u, {object});
        return;
    }
    table->f4 = 1u;
    const Ptr<Object_08B437C0_base> base = object + 0x454u;
    const u32 count = base->count;
    u32 index = 0u;
    bool located = false;
    for (u32 i = 0u; i != count; ++i) {  // count 0 skips the scan (bnel at 0x08B4382C)
        if (base->f400[i] != 0u) {
            index = i;
            located = true;
            break;
        }
    }
    if (located) {
        Ptr<Object_08B437C0_entry> entry = base->entries[index];
        while (entry != 0u) {
            const Ptr<Object_08B437C0_item> item = entry->f0;
            if (item != 0u && item->f8 != 0u) {
                const u32 previous = static_cast<u32>(item->previous);  // the delay slot, so before the call
                if (previous != call_virtual_v0(game, object, 0x90u, {object})) {
                    item->previous = static_cast<u16>(call_virtual_v0(game, object, 0x90u, {object}));
                }
            }
            entry = entry->next;  // the original reads it again after the calls unless the item slot was null
        }
    }
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put16(game, frame.at(8u), 0u);
    const u32 identifier = call_virtual_v0(game, object, 0x90u, {object});
    put16(game, frame.at(0xAu), static_cast<u16>(identifier));
    if (send_command_to_entries(game, object, 0x4E23u, frame.at(0u), 0xCu, 1u, 1u, 0u, 0u) == 0u) return;  // v0 = 0
    const GuestResult low_high = call_virtual(game, object, 0x8Cu, {object, 0u});
    const Ptr<Object_08B437C0_cursor> list = func_08B3F3C8(game, registration);
    if (list != 0u) {
        Ptr<Object_08B437C0_cursor> cursor = list;
        Ptr<Object_08B437C0_node> node = cursor->node;
        while (cursor != 0u) {
            if (node != 0u) {
                node->f30 = low_high.v0;
                node->f34 = low_high.v1;
            }
            cursor = cursor->next;
            if (cursor != 0u) node = cursor->node;
        }
    }
}

} // namespace gt::game
