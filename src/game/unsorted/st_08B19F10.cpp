// Structured rewrites of functions from 08B19F10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C93.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// One-time setup of the object: if the flag byte at +0x60 is clear it is set to 1, and what 0x08B1B92C builds from a callback
// record (0x08B1A284, object), `first` and `second` is stored at +0x5C.
GT_FUNCTION(0x08B19F10u, create_thread_record_once, Void, (Game &game, Ptr<Object_08B19F10> object, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    const u32 already_set_up = u8_at(game, object + 0x60u);
    if (already_set_up != 0u) {
        return;
    }
    put8(game, object + 0x60u, 1u);
    put(game, frame.at(0u), 0x08B1A284u);
    put(game, frame.at(4u), object);
    put(game, object + 0x5Cu, create_tagged_thread_record(game, frame.at(0u), first, second, 0u));
}

// Tail call of 0x08B1A5E8 with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1A62Cu, func_08B1A62C, Void, (Game &game)) {
    init_or_destroy_global(game, 0u, 0xFFFFu);
}

// Tail call of 0x08B1A5E8 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1A638u, func_08B1A638, Void, (Game &game)) {
    init_or_destroy_global(game, 1u, 0xFFFFu);
}

// Tail call of 0x08B1A904 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1A9ACu, func_08B1A9AC, Word, (Game &game)) {
    return func_08B1A904(game, 1u, 0xFFFFu);
}

// Tail call of 0x08B1A904 with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1A9B8u, func_08B1A9B8, Word, (Game &game)) {
    return func_08B1A904(game, 0u, 0xFFFFu);
}

// Decodes the UTF-8 character at the cursor *value: its byte length comes from the table at 0x08C9316C indexed by the
// lead byte, and the code point is returned in v0 (lead & 0x7F for 1 byte, the two-byte or three-byte form otherwise,
// 0 for an unknown length). When advance_word's low byte is nonzero the cursor advances by that length.
GT_FUNCTION(0x08B1AE1Cu, decode_utf8_character, Word, (Game &game, Ptr<Object_08B1AE1C> value, u32 advance_word)) {
    const Ptr<Object_08B1AE1C> cursor = value;
    const u32 advance = advance_word & 0xFFu;
    const Ptr<Object_08B1AE1C_text> text = cursor->text;
    const u32 lead = text->lead_byte;
    const s32 length = table_utf8_character_lengths[lead];
    u32 code;
    if (length == 2) {
        code = ((lead & 0x1Fu) << 6) | (text->f1 & 0x3Fu);
    } else if (length == 3) {
        code = ((lead & 0xFu) << 12) | ((text->f1 & 0x3Fu) << 6) | (text->f2 & 0x3Fu);
    } else {
        code = length == 1 ? (lead & 0x7Fu) : 0u;
    }
    if (advance != 0u) cursor->text = text + static_cast<u32>(length);
    return code;
}

// Three base-60 digits as one number, all 32-bit.
GT_FUNCTION(0x08B1B5E0u, convert_hms_to_seconds, Word, (Game &, u32 first, u32 second, u32 third)) {
    const u32 first_240 = (first << 8) - (first << 4);
    const u32 second_60 = (second << 6) - (second << 2);
    return ((first_240 << 4) - first_240) + second_60 + third;
}

// Splits a0 (seconds) into three byte fields: hours = a0 / 3600, minutes = (a0 mod 3600) / 60, seconds = the rest
// (signed divisions by multiply-high and shift). Answers hours | minutes << 8 | seconds << 16.
GT_FUNCTION(0x08B1B6A8u, split_seconds_into_hms, Word, (Game &, s32 total)) {
    const s32 hours = total / 3600;
    const s32 rest = total - hours * 3600;
    const s32 minutes = rest / 60;
    const s32 seconds = rest - minutes * 60;
    return (static_cast<u32>(hours) & 0xFFu) | ((static_cast<u32>(minutes) & 0xFFu) << 8) |
                  ((static_cast<u32>(seconds) & 0xFFu) << 16);
}

// Tail call of 0x08B1C388 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1C3CCu, func_08B1C3CC, Void, (Game &game)) {
    func_08B1C388(game, 1u, 0xFFFFu);
}

// Tail call of 0x08B1C388 with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1C3D8u, func_08B1C3D8, Void, (Game &game)) {
    func_08B1C388(game, 0u, 0xFFFFu);
}

// Tail call of 0x08B1C40C with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1C450u, func_08B1C450, Void, (Game &game)) {
    func_08B1C40C(game, 1u, 0xFFFFu);
}

} // namespace gt::game
