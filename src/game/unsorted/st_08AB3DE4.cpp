// Structured rewrites of functions from 08AB3DE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08AB3D94 with a0 = 1 and a1 = 0xFFFF; no arguments read.
GT_FUNCTION(0x08AB3DE4u, hRegexp_enlist_at_start, Word, (Game &game)) {
    return hRegexp_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AB4248 with a0 = word at 0x08CFF90C (the address is left in v0).
GT_FUNCTION(0x08AB43A8u, hRegexp_fill_class, Word, (Game &game)) {
    return hRegexp_register_members(game, g_regexp_class_handle);
}

// Tail-calls 0x08AB4B78 with a0 = 1 and a1 = 0xFFFF; no arguments read.
GT_FUNCTION(0x08AB4BC8u, hNumeric_enlist_at_start, Word, (Game &game)) {
    return hNumeric_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AB4EE8 with a0 = word at 0x08CFF928 (the address is left in v0).
GT_FUNCTION(0x08AB4FE0u, hNumeric_fill_class, Word, (Game &game)) {
    return hNumeric_register_members(game, g_numeric_class_handle);
}

// Tail-calls 0x08C37B00(object, (s16)value).
GT_FUNCTION(0x08AB5510u, hBinaryWriter_writeShort, Word, (Game &game, Ptr<Object_08AB5510> object, u32 value)) {
    return write_int16(game, object, static_cast<u32>(static_cast<s32>(static_cast<s16>(value))));
}

// Tail-calls 0x08AB5558 with a0 = 1 and a1 = 0xFFFF; no arguments read.
GT_FUNCTION(0x08AB55A8u, hBinaryWriter_enlist_at_start, Word, (Game &game)) {
    return hBinaryWriter_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AB5B2C with a0 = word at 0x08CFF948 (the address is left in v0).
GT_FUNCTION(0x08AB5E44u, hBinaryWriter_fill_class, Word, (Game &game)) {
    return hBinaryWriter_register_members(game, g_binary_writer_class_handle);
}

// Tail-calls 0x08AB5FE8 with a0 = 1 and a1 = 0xFFFF; no arguments read.
GT_FUNCTION(0x08AB6038u, hBinaryReader_enlist_at_start, Word, (Game &game)) {
    return hBinaryReader_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AB6654 with a0 = word at 0x08CFF964 (the address is left in v0).
GT_FUNCTION(0x08AB6958u, hBinaryReader_fill_class, Word, (Game &game)) {
    return hBinaryReader_register_members(game, g_binary_reader_class_handle);
}

// String scanner (leaf): the cursor at *(self+4) is advanced past blanks; returns 0x3B at NUL, 0x20 at ';', 9 at ' ',
// 0xA at '\t', 0xD at '\n' (cursor not advanced), 0xD at '\r' (advanced). A null cursor returns with v0 unchanged.
GT_FUNCTION(0x08AB83CCu, skip_to_delimiter, Void, (Game &game, Ptr<Object_088755E4_2> self)) {
    u32 cursor = self->cursor;
    if (cursor == 0u) return;
    s32 ch = s8_at(game, cursor);
    for (;;) {
        if (ch == 0) {  return; }
        if (ch == 0x3B) {  return; }
        if (ch == 0x20) {  return; }
        if (ch == 0x9) {  return; }
        if (ch == 0xA) {  return; }
        if (ch == 0xD) return;
        cursor += 1u;
        self->cursor = cursor;
        ch = s8_at(game, cursor);
    }
}

// Calls 0x08B93CD8(self, a1, sp), clears *(self+8), sets *(self+4) to *self (refreshing *self through 0x08BAFF30 when
// *(v1-4) >= 0), then calls 0x08AB836C(self).
GT_FUNCTION(0x08AB859Cu, set_source_text, Void, (Game &game, Ptr<Object_08AB859C> self, u32 arg1)) {
    GT_FRAME(0x20u);
    String_construct_characters(game, pointer_cast<Object_08B93CD8>(self), arg1, frame.at(0u));
    self->f8 = 0u;
    u32 object = self->f0;
    if (s32_at(game, object - 4u) >= 0) {
        make_string_unshareable(game, pointer_cast<Object_08BAFF30>(self));
        object = self->f0;
    }
    self->f4 = object;
    skip_blank_characters(game, pointer_cast<Object_08AB836C>(self));
}

} // namespace gt::game
