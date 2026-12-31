// Structured rewrites of functions from 08B208C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Counts the entries of an 8-byte-stride list: the word at +4 of each entry, up to the first that is zero.
GT_FUNCTION(0x08B208C8u, count_entries_until_null, Word, (Game &game, Ptr<Object_08B208C8> value)) {
    u32 count = 0u;
    for (Ptr<Object_08B208C8> entry = value; entry->f4 != 0u; ++entry) ++count;
    return count;
}

// Looks up a name (a1) in the table at a0 (entries at +0, count at +4; each entry is value, name). Returns 1 on a match
// and stores the entry's value through a2 when a2 is set; otherwise 0.
GT_FUNCTION(0x08B209C4u, find_table_value_by_name_string, Void, (Game &game, Ptr<Object_08B209C4> table, Ptr<u8> name, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 count = table->count;
    if (count != 0u) {
        Ptr<Object_08B209C4_entry> entry = table->f0;
        u32 index = 0u;
        do {
            ++index;
            if (gt_libc_strcmp(game, entry->name, name) == 0u) {
                if (out != 0u) *out = entry->f0;
                break;
            }
            ++entry;
        } while (index != count);
    }
}

// Calls 0x08B212D8 with (1u, 0xFFFF).
GT_FUNCTION(0x08B21394u, func_08B21394, Word, (Game &game)) {
    return construct_or_destroy_static_objects(game, 1u, 0xFFFFu);
}

// Calls 0x08B212D8 with (0u, 0xFFFF).
GT_FUNCTION(0x08B213A0u, func_08B213A0, Word, (Game &game)) {
    return construct_or_destroy_static_objects(game, 0u, 0xFFFFu);
}

// Calls 0x08B21B10 with (1u, 0xFFFF).
GT_FUNCTION(0x08B21B74u, func_08B21B74, Word, (Game &game)) {
    return construct_or_destroy_default_packet(game, 1u, 0xFFFFu);
}

// Calls 0x08B21B10 with (0u, 0xFFFF).
GT_FUNCTION(0x08B21B80u, func_08B21B80, Word, (Game &game)) {
    return construct_or_destroy_default_packet(game, 0u, 0xFFFFu);
}

// a0 is an object, a1 is passed to 0x08B21410. False unless bit 0 of the half at +2 of (a0+0x60)+0xF4 is set; then
// compares the low bytes 0x08B21410 gives for that block and for (a0+0x5C)+0xF4: true when first & (first ^ second).
GT_FUNCTION(0x08B2213Cu, is_bit_in_second_only, Word, (Game &game, Ptr<Object_08865F04_1> object, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B2213C_block> block = object->record->fF4;
    bool result = false;
    if ((block->flags & 1u) != 0u) {
        const u32 first = is_bit_set_2(game, pointer_cast<Object_08B21410>(block), key) & 0xFFu;
        const u32 other = object->f5C->fF4;
        const u32 second = is_bit_set_2(game, other, key) & 0xFFu;
        result = (first & (first ^ second)) != 0u;
    }
    return result ? 1u : 0u;
}

// Calls 0x08B22DB8 with (1u, 0xFFFF).
GT_FUNCTION(0x08B22E08u, func_08B22E08, Word, (Game &game)) {
    return func_08B22DB8(game, 1u, 0xFFFFu);
}

// Calls 0x08B22DB8 with (0u, 0xFFFF).
GT_FUNCTION(0x08B22E14u, func_08B22E14, Word, (Game &game)) {
    return func_08B22DB8(game, 0u, 0xFFFFu);
}

// Sets the vtable of a0 to 0x08CD95E0, calls 0x08B1FA64(0x08D68C8C, a0+0x2C), then continues in 0x08B28DC4 with a0+4.
GT_FUNCTION(0x08B23D68u, Class_08CD95E0_destroy, Word, (Game &game, Ptr<Object_08B23BA8> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CD95E0;
        remove_node_locked(game, &g_static_list_node, object + 0x2Cu);
    }
    return LightMutex_delete_mutex(game, object + 4u);
}

// Calls 0x08B23F3C with (0u, 0xFFFF).
GT_FUNCTION(0x08B23F88u, func_08B23F88, Word, (Game &game)) {
    return construct_or_destroy_static_list_2(game, 0u, 0xFFFFu);
}

// Calls 0x08B23F3C with (1u, 0xFFFF).
GT_FUNCTION(0x08B23F94u, func_08B23F94, Word, (Game &game)) {
    return construct_or_destroy_static_list_2(game, 1u, 0xFFFFu);
}

} // namespace gt::game
