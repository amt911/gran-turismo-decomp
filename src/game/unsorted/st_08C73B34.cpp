// Structured rewrites of functions from 08C73B34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Loads the table word at +0 of `string` and the count word 12 bytes before it, then tail-calls 0x08C73A98 with them and `position`.
GT_FUNCTION(0x08C73B34u, func_08C73B34, Word, (Game &game, u32 self, Ptr<Object_08C73B34_1> string, u32 position)) {
    const Ptr<u8> table = string->f0;
    const u32 count = word(game, table - 0xCu);
    return find_first_in_set(game, self, table, position, count);
}

// Loads the table word at +0 of `string` and the offset word 12 bytes before it, then tail-calls 0x08C73B40 with them and `start`.
GT_FUNCTION(0x08C73BF4u, func_08C73BF4, Word, (Game &game, u32 self, Ptr<Object_08C73BF4_1> string, u32 start)) {
    const Ptr<u8> table = string->f0;
    const u32 offset = word(game, table - 0xCu);
    return find_last_in_set(game, self, table, start, offset);
}

// Loads the table word at +0 of `string` and the count word 12 bytes before it, then tail-calls 0x08C73C00 with them and `index`.
GT_FUNCTION(0x08C73C98u, func_08C73C98, Word, (Game &game, u32 self, Ptr<Object_08C73C98_1> string, u32 index)) {
    const Ptr<u8> table = string->f0;
    const u32 count = word(game, table - 0xCu);
    return find_first_not_in_set(game, self, table, index, count);
}

// Writes to *out (a0) the table pointer of object moved by the offset word 12 bytes before that table; returns out in v0 and the address in v1.
GT_FUNCTION(0x08C73F4Cu, func_08C73F4C, Word, (Game &game, Ptr<Object_08C73F4C> out, Ptr<Object_08C73F4C_1> object)) {
    const u32 table = object->f0;
    const u32 offset = word(game, table - 0xCu);
    const u32 moved = table + offset;
    out->f0 = moved;
    return out;
}

// a0 = object: constructor — sets the vtable words at +0 and +0xAC, runs 0x08C786B4 on +8, installs the base table and its
// offset slot, zeroes +4, sets +0xAC to 0x08CDB088 and tail-calls 0x08B6543C on +0xAC.
GT_FUNCTION(0x08C79828u, Ifstream_destroy, Void, (Game &game, Ptr<Object_08C79828> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = methods_08CDC314;
        self->fAC.method_table = methods_08CDC328;
        Filebuf_destroy(game, address_of(self->filebuf));
        const Ptr<Object_08C79828_word_table> word_table = &g_ifstream_table;
        const u32 base = word_table->f4;
        const u32 second = word_table->f8;
        const u32 offset = word(game, base - 0xCu);
        self->f0 = base;
        const Ptr<Object_08C79828_second_slot> second_slot = self + offset;
        second_slot->f0 = second;
        self->f4 = 0u;
        self->fAC.method_table = methods_08CDB088;
    }
    destroy_callback_list_and_reference(game, address_of(self->fAC));
}

} // namespace gt::game
