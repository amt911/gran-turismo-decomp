// Structured rewrites of functions from 08AADB10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AADB10 {

using namespace gt::game::structured;

} // namespace st_08AADB10
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AADB10;

// Initialises the list at self + 0x24: 0x08C2AE10(head, word(head + 8)) and the ring at self + 0x28 as head's next and
// previous, clearing head + 8 and the tail word. a0 = self.
GT_FUNCTION(0x08AAE288u, Class_08CD5618_clear_tree, Void, (Game &game, Ptr<Object_08AAE288> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const Ptr<Object_08C2AE10> head = address_of(self->tree);
    const u32 tail = self + 0x28u;
    destroy_class_list_subtree(game, head, head->subtree);
    head->f10 = tail;
    head->f14 = 0u;
    head->fC = tail;
    head->subtree = 0u;
}

// Takes the object at source + 0xC (null when that is null or its word(+4) is 0), stores it in a stack slot and passes
// the slot as a1 to 0x08AAE320(self, &slot); returns self. a0 = self, a1 = source.
GT_FUNCTION(0x08AAE358u, set_from_source_object, Void, (Game &game, Ptr<u32> self, Ptr<Object_08AAE358_1> source)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0u);
    Ptr<Object_08AAE358_object> object = source->fC;
    if (object != 0u && object->f4 == 0u) object = 0u;
    put(game, slot, object);
    func_08AAE320(game, self, slot);
}

// Tail call to 0x08AAF50C with a0 = 1, a1 = 0xFFFF; no arguments of its own.
GT_FUNCTION(0x08AAF55Cu, hVoid_enlist_at_start, Word, (Game &game)) {
    return hVoid_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08AAF9C8 with a0 = word(0x08CFF898) and v0 = 0x08D00000 (seen by the callee on entry).
GT_FUNCTION(0x08AAFB68u, hVoid_fill_class, Word, (Game &game)) {
    const Ptr<Object_08808D54> table = g_void_class_handle;
    return hVoid_register_members(game, table);
}

// Tail call to 0x08AAFED0 with a0 = 1, a1 = 0xFFFF; no arguments of its own.
GT_FUNCTION(0x08AAFF20u, hUShort_enlist_at_start, Word, (Game &game)) {
    return hUShort_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08AB102C with a0 = word(0x08CFF8B4) and v0 = 0x08D00000 (seen by the callee on entry).
GT_FUNCTION(0x08AB11CCu, hUShort_fill_class, Word, (Game &game)) {
    const Ptr<Object_08808D54> table = g_ushort_class_handle;
    return hUShort_register_members(game, table);
}

// Tail call to 0x08AB1654 with a0 = 1, a1 = 0xFFFF; no arguments of its own.
GT_FUNCTION(0x08AB16A4u, hUByte_enlist_at_start, Word, (Game &game)) {
    return hUByte_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08AB27D8 with a0 = word(0x08CFF8D0) and v0 = 0x08D00000 (seen by the callee on entry).
GT_FUNCTION(0x08AB2978u, hUByte_fill_class, Word, (Game &game)) {
    const Ptr<Object_08808D54> table = g_ubyte_class_handle;
    return hUByte_register_members(game, table);
}

// Tail call to 0x08AB2C0C with a0 = 1, a1 = 0xFFFF; no arguments of its own.
GT_FUNCTION(0x08AB2C5Cu, hTextReader_enlist_at_start, Word, (Game &game)) {
    return hTextReader_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08AB3034 with a0 = word(0x08CFF8EC) and v0 = 0x08D00000 (seen by the callee on entry).
GT_FUNCTION(0x08AB315Cu, hTextReader_fill_class, Word, (Game &game)) {
    const Ptr<Object_08808D54> table = g_text_reader_class_handle;
    return hTextReader_register_members(game, table);
}

// Appends to the string a0 the characters read from a1 with 0x08AB2B50(a1) until it returns -1; the string is grown
// with 0x08B864EC(string, length + 1) when its capacity is too small or its reference count is positive, and each
// appended byte is followed by the terminator byte at 0x08CB7430. Returns the string.
GT_FUNCTION(0x08AB3258u, read_all_into_string, Word, (Game &game, Ptr<Object_08AB3258> string, Ptr<Object_08A70D40> source)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    string->string_data = pointer_cast<u8>(&g_empty_string_table);
    for (;;) {
        const u32 character = read_char_counting_lines(game, source);
        if (character == 0xFFFFFFFFu) break;
        const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(character)));
        const Ptr<u8> data = string->string_data;
        const u32 new_length = word(game, data - 0xCu) + 1u;
        if (word(game, data - 8u) < new_length || signed_of(word(game, data - 4u)) > 0) {
            reserve_byte_string_capacity(game, pointer_cast<u32>(string), new_length);
        }
        Ptr<u8> current = string->string_data;
        const u32 length = word(game, current - 0xCu);
        const u32 terminator = g_narrow_string_terminator;
        put8(game, current + length, byte);
        current = string->string_data;
        put(game, current - 4u, 0u);
        put(game, current - 0xCu, new_length);
        current[new_length] = terminator;
    }
    return string;
}

} // namespace gt::game

