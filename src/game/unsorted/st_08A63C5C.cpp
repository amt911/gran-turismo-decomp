// Structured rewrites of functions from 08A63C5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A63C5C {

using namespace gt::game::structured;

namespace {

// Takes the top entry off the stack of pointers: its virtual +0xC (given the owner) and then +4 run on it.
static void retire_top_entry_811(Runtime &rt, AllegrexContext &ctx, u32 stack, u32 owner) {
    const u32 entry = word(rt, word(rt, stack + 4u) - 4u);
    call_virtual(rt, ctx, entry, 0xCu, {entry, owner});
    call_virtual(rt, ctx, entry, 4u, {entry});
}

// Writes the tag byte at +4 (clearing the upper bits of that word), a word at +8 and the vtable at +0.
static void init_word_value_811(Runtime &rt, AllegrexContext &ctx, u32 tag, u32 value, u32 vtable) {
    const u32 object = argument(ctx, 0);
    put8(rt, object + 4u, tag);
    const u32 header = word(rt, object + 4u) & 0xFFu;
    put(rt, object + 8u, value);
    put(rt, object + 4u, header);
    put(rt, object, vtable);
    give(ctx, vtable);
}

} // namespace

} // namespace st_08A63C5C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A63C5C;

// Writes the tag byte at +4 (clearing the upper bits of that word), a byte value at +8 and the vtable at +0.
static u32 init_byte_value_811(Game &game, u32 object, u32 byte_value, u32 tag, u32 vtable) {
    put8(game, object + 4u, tag);
    const u32 header = word(game, object + 4u) & 0xFFu;
    put8(game, object + 8u, byte_value);
    put(game, object + 4u, header);
    put(game, object, vtable);
    return vtable;
}

// Sets the tag byte (tag) and vtable 0x08CD2868 of the object in a0, then continues in 0x08A6972C on object+8 with source.
GT_FUNCTION(0x08A644FCu, Class_08CD2868_construct, Void, (Game &game, Ptr<Object_08A644FC> object, u32 tag, Ptr<u32> source)) {
    put8(game, object + 4u, tag);
    const u32 header = object->header & 0xFFu;
    object->method_table = methods_08CD2868;
    object->header = header;
    Symbol_copy(game, address_of(object->symbol), source);
}

// Sets the tag byte (tag) and vtable 0x08CD2868 of the object in a0, then continues in 0x08A6972C on object+8 with source.
GT_FUNCTION(0x08A64528u, Class_08CD2868_construct_2, Word, (Game &game, Ptr<Object_08A644FC> object, u32 tag, Ptr<u32> source)) {
    put8(game, object + 4u, tag);
    const u32 header = object->header & 0xFFu;
    object->method_table = methods_08CD2868;
    object->header = header;
    return Symbol_copy(game, address_of(object->symbol), source);
}

// Sets tag 0x22 and vtable 0x08CD2DE0 of the object in a0, then continues in 0x08A6972C on object+8.
GT_FUNCTION(0x08A66AD0u, Class_08CD2DE0_construct_2, Void, (Game &game, Ptr<Object_08A627A8> object, Ptr<u32> source)) {
    put8(game, object + 4u, 0x22u);
    const u32 header = object->header & 0xFFu;
    object->method_table = methods_08CD2DE0;
    object->header = header;
    Symbol_copy(game, address_of(object->symbol), source);
}

// Constructs the value object in a0: tag 0x41, the byte byte_value at +8, vtable 0x08CD35E8.
GT_FUNCTION(0x08A68B2Cu, Class_08CD35E8_construct, Word, (Game &game, Ptr<Object_08A68B2C> object, u32 byte_value)) {
    return init_byte_value_811(game, object, byte_value, 0x41u, methods_08CD35E8);
}

// Constructs the value object in a0: tag 0x41, the byte byte_value at +8, vtable 0x08CD35E8.
GT_FUNCTION(0x08A68B54u, Class_08CD35E8_construct_2, Void, (Game &game, Ptr<Object_08A63714> object, u32 byte_value)) {
    init_byte_value_811(game, object, byte_value, 0x41u, methods_08CD35E8);
}

// Calls 0x08A68DA4 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A68DF4u, hTextWriter_enlist_at_start, Word, (Game &game)) {
    return hTextWriter_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A69208 on the object whose pointer is in the global at 0x08CFF304.
GT_FUNCTION(0x08A69330u, hTextWriter_fill_class, Word, (Game &game)) {
    return hTextWriter_register_members(game, g_htextwriter_class);
}

} // namespace gt::game

