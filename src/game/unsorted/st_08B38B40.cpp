// Structured rewrites of functions from 08B38B40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/types/08B3.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the object at a0: vtable 0x08CDA928, table 0x08CDA908, zero fields; +0x10 takes the word at a1+4
// (retained when non-null), then vtable 0x08CDA8E8. Returns 0x08CDA8E8.
GT_FUNCTION(0x08B39424u, func_08B39424, Word, (Game &game, Ptr<Object_08B38C00> self, Ptr<Object_08B39424_1> source)) {
    const u32 table = methods_08CDA908;
    self->method_table = pointer_cast<Object_08B38C00_0>(methods_08CDA928);
    self->reference_count = 0u;
    self->f8 = 0u;
    const Ptr<Object_08C4F1B4> member = source->f4;
    self->method = methods_08CDA8F8;
    self->buffer = member;
    if (member != 0u) retain_block(game, member);
    const u32 vtable = methods_08CDA8E8;
    self->f1C.method_table = table;
    self->method = vtable;
    self->f14.owner = 0u;
    self->f14.method_table = table;
    self->f1C.owner = 0u;
    return vtable;
}

// Same initialisation as 0x08B39424 for the object at a0: vtables 0x08CDA928 then 0x08CDA8E8, table 0x08CDA908, zero
// fields; +0x10 takes the word at a1+4 (retained when non-null). Returns 0x08CDA8E8.
GT_FUNCTION(0x08B39484u, func_08B39484, Void, (Game &game, Ptr<Object_08B38C00> self, Ptr<Object_08B39484_1> source)) {
    const u32 table = methods_08CDA908;
    self->method_table = pointer_cast<Object_08B38C00_0>(methods_08CDA928);
    self->reference_count = 0u;
    self->f8 = 0u;
    const Ptr<Object_08C4F1B4> member = source->f4;
    self->method = methods_08CDA8F8;
    self->buffer = member;
    if (member != 0u) retain_block(game, member);
    const u32 vtable = methods_08CDA8E8;
    self->f1C.method_table = table;
    self->method = vtable;
    self->f14.owner = 0u;
    self->f14.method_table = table;
    self->f1C.owner = 0u;
}

} // namespace gt::game
