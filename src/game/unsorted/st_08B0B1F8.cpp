// Structured rewrites of functions from 08B0B1F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If table (arg 0) starts with the byte-swapped magic 0x33627067, takes the byte-swapped size at table+4 from arg 1, stores the rest there
// swapped and, when it is not zero, calls 0x08B0B1D8 on each 16-byte entry from table+0x20, as many as the swapped count at table+0xC.
GT_FUNCTION(0x08B0B1F8u, relocate_swapped_table, Word, (Game &game, Ptr<Object_08B0B1F8> table, Ptr<Object_08B0B1F8> available)) {
    GT_FRAME(0x20u);
    constexpr u32 magic = 0x33627067u;
    if (__builtin_bswap32(table->header[0u]) != magic) {
        return magic;
    }
    const u32 size = __builtin_bswap32(table->header[1u]);
    const u32 remaining = available - size;
    table->header[1u] = __builtin_bswap32(remaining);
    if (remaining == 0u) {
        return size;
    }
    Ptr<Object_08B0B1D8> entry = address_of(table->entry);
    for (s32 index = 0; index < signed_of(__builtin_bswap32(table->header[3u])); ++index) {
        relocate_swapped_offset(game, entry, remaining);
        ++entry;
    }
    return 0u;
}

// Initialises self (arg 0) with vtable 0x08CD7B98 and links its node at self+4 at the head of the list at 0x08D7734C.
GT_FUNCTION(0x08B0D800u, construct_and_register_2, Void, (Game &game, Ptr<Object_08B0CE8C> self)) {
    self->method_table = pointer_cast<Object_08B0D01C_table>(methods_08CD7B98);
    const u32 next = g_item_list_head;
    self->self_ref = self;
    self->next = next;
    g_item_list_head = self + 4u;
}

// Sets up the fields of the object at self (arg 0): +0x54, +0x6C, +0x74, +0x78 and +0x70.
GT_FUNCTION(0x08B0DBCCu, init_pointer_and_callbacks, Word, (Game &game, Ptr<Object_08B0DBCC> self)) {
    self->f54 = self + 0xF8u;
    self->first_callback = 0x08B1094Cu;
    self->second_callback = 0x08B10590u;
    self->second_callback_arg = 0u;
    self->first_callback_arg = 0u;
    return 0x08B1094Cu;
}

} // namespace gt::game
