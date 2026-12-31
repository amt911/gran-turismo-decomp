// Structured rewrites of functions from 08A695F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards the constants 1 and 0xFFFF to 0x08A695A0.
GT_FUNCTION(0x08A695F0u, hSymbol_enlist_at_start, Word, (Game &game)) {
    return hSymbol_enlist_class(game, 1u, 0xFFFFu);
}

// Loads the field at +0x14 of the object, then the word at +4 of that field, and forwards it to 0x08B77BF4.
GT_FUNCTION(0x08A695FCu, hSymbol_to_double, DoubleWord, (Game &game, Ptr<hSymbol> self)) {
    const Ptr<Object_08A695FC_field> field = self->symbol_value;
    const Ptr<Object_08838DA8_1> inner = field->string;
    return func_08B77BF4(game, pointer_cast<u8>(inner));
}

// Creates a value through 0x08AACAF8(table 0x08CFF060), stores it at self, and when non-null hands it to 0x08A69638.
GT_FUNCTION(0x08A69654u, set_interned_name, Void, (Game &game, Ptr<Object_08A69654> self, u32 key)) {
    GT_FRAME(0x10u);
    const u32 value = find_or_create_name_entry(game, &g_name_registry, key);
    self->name = value;
    if (value != 0u) { frame.close(); increment_reference_count(game, value); }
}

// Stores the node into the slot and takes a reference on it (0x08A69638) when it is not null.
GT_FUNCTION(0x08A69798u, set_and_retain_node, Void, (Game &game, Ptr<Object_08A69798> self, Ptr<Object_08A69798_1> node)) {
    self->node = node;
    if (node != 0u) increment_reference_count(game, pointer_cast<Object_08A69638>(node));
}

// Stores the node into the slot and takes a reference on it (0x08A69638) when it is not null.
GT_FUNCTION(0x08A697B4u, set_and_retain_node_2, Void, (Game &game, Ptr<Object_08A697B4> self, u32 node)) {
    self->node = node;
    if (node != 0u) increment_reference_count(game, node);
}

// Builds a value from holder->+0 (via its virtual +0x5C into frame +4), wraps a 0x18-byte block constructed with it (vtable
// 0x08CB6B88, 0x08A6972C at +0x14) in a temporary holder (0x08A76AB4 / 0x08A76ABC), destroys the temporary and the frame
// value, and returns result.
GT_FUNCTION(0x08A69D84u, hSymbol_converted, Word, (Game &game, Ptr<hSymbol> result, u32, Ptr<Object_08A69D84_2> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, value, 4u);
    GT_LOCAL(u32, temporary, 8u);
    Ptr<Object_08A69D84_object> object = holder->f0;
    if (object == 0u) {
        gt_core_null_object_check(game);
        object = holder->f0;
    }
    const Ptr<Object_08A69D84_table> table = object->f0;
    const u32 method = table->method;
    call_pointer(game, method, {address_of(value), object});
    const Ptr<hSymbol> block = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(block));
    block->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(block->symbol_value), &value);
    local_0 = block;
    Holder_copy(game, &temporary, address_of(local_0));
    Holder_copy_3(game, result, &temporary);
    gt_core_holder_destroy(game, &temporary);
    Symbol_release(game, &value);
    return result;
}

// Returns *slot when null; otherwise tail-calls 0x08A69D3C with it (v0 holds the loaded pointer).
GT_FUNCTION(0x08A6A220u, release_reference_4, Void, (Game &game, Ptr<Object_08A6A220> self)) {
    const u32 object = self->f0;
    if (object != 0u) release_name_reference(game, object);
}

// Loads the object at 0x08CFF320 into a0 and tail-calls 0x08A6A94C; v0 holds 0x08D00000.
GT_FUNCTION(0x08A6AB5Cu, hSymbol_fill_class, Word, (Game &game)) {
    const Ptr<Object_08808D54> object = g_hsymbol_class;
    return hSymbol_register_members(game, object);
}

// Forwards the constants 1 and 0xFFFF to 0x08A6ACFC.
GT_FUNCTION(0x08A6AD4Cu, hStringStream_enlist_at_start, Word, (Game &game)) {
    return hStringStream_enlist_class(game, 1u, 0xFFFFu);
}

// Loads the object at 0x08CFF33C into a0 and tail-calls 0x08A6B044; v0 holds 0x08D00000.
GT_FUNCTION(0x08A6B154u, hStringStream_fill_class, Word, (Game &game)) {
    const Ptr<Object_08808D54> object = g_hstringstream_class;
    return hStringStream_register_members(game, object);
}

// Calls 0x08A9FB90(object->+0x14, frame_zero) with a zeroed stack word and returns its result.
GT_FUNCTION(0x08A6C004u, hString_to_bool, Word, (Game &game, Ptr<hString> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08838DA8_1> object = self->string_data;
    local_0 = 0u;
    return parse_prefixed_number(game, object, &local_0);
}

// Calls 0x08A9FCD8(object->+0x14, frame_zero) with a zeroed stack word and returns its result.
GT_FUNCTION(0x08A6C110u, hString_to_uint32, Word, (Game &game, Ptr<hString> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08838DA8_1> object = self->string_data;
    local_0 = 0u;
    return parse_unsigned_with_radix(game, object, &local_0);
}

} // namespace gt::game
