// Structured rewrites of functions from 08B62884 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B62884 {

using namespace gt::game::structured;

} // namespace st_08B62884
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B62884;

// Compares the words at +4 of a0 and a1: when they differ returns 0; when equal writes 6 at a3+4, 8 at a3+0xC and a2 at a3, and returns 1.
GT_FUNCTION(0x08B62884u, ClassTypeInfo_do_upcast_result, Word, (Game &game, Ptr<Object_08B6259C> first, Ptr<Object_08B62884_1> second, u32 base, Ptr<Object_08B62884_3> out)) {
    if (first->key != second->key) {
        return 0u;
    }
    out->f4 = 6u;
    out->previous = 8u;
    out->base = base;
    return 1u;
}

// object = a0. The item [0x08B5C2B0(0x08D721D4) * 4 + object[0][1]] of the array (object[0] is a descriptor whose word 1 points
// to the table). v0 = that item.
GT_FUNCTION(0x08B64C80u, get_entry_for_locale_id, Word, (Game &game, Ptr<Object_08B64C80> object)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_2);
    const Ptr<Object_08B64C80_descriptor> descriptor = object->descriptor;
    const Ptr<u32> table = descriptor->table;
    return table[index];
}

// object = a0. Installs the vtable at 0x08CDC170, initialises the member at object + 8 through 0x08B61BC8, releases the pointer
// at object + 0x18 through 0x08B61FC0 when the byte at object + 0xC is set and the pointer is there, calls 0x08B5C280 on the
// object and tail-calls 0x08B64654 with a0 = the object.
GT_FUNCTION(0x08B64F08u, Ctype_destroy_and_free, Void, (Game &game, Ptr<Object_08B64CD0> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CDC170;
        func_08B61BC8(game, address_of(object->f8));
        if (object->fC != 0u) {
            const u32 pointer = object->buffer;
            if (pointer != 0u) operator_delete_array(game, pointer);
        }
        func_08B5C280(game, address_of(object->method_table));
    }
    operator_delete(game, object);
}

// Calls 0x08B60804(0x08D72B98, 1) and returns its result plus 4.
GT_FUNCTION(0x08B655C4u, reserve_next_index, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return exchange_and_add(game, &g_next_index_counter, 1u) + 4u;
}

// (a0, high_word): returns the pair v0 = a0, v1 = a3 = high_word & 0x7FFFFFFF.
GT_FUNCTION(0x08B6E268u, func_08B6E268, DoubleWord, (Game &, u32 low, u32 high_word)) {
    const u32 high = high_word & 0x7FFFFFFFu;
    return pair(low, high);
}

// Returns ((high_word & 0x7FFFFFFF) + 0x80100000) >> 31 (the new high_word is the masked value plus 0x80100000).
GT_FUNCTION(0x08B6E27Cu, func_08B6E27C, Word, (Game &, u32, u32 high_word)) {
    const u32 value = (high_word & 0x7FFFFFFFu) + 0x80100000u;
    return value >> 31;
}

} // namespace gt::game

