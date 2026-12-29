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

// One-time setup of `obj` (a0): if the flag byte at +0x60 is clear it is set to 1 and the object built by 0x08B1B92C
// from a callback record (0x08B1A284, obj) and a1, a2, 0 is stored at +0x5C; either way v0 is the flag byte's old value.
GT_FUNCTION(0x08B19F10u, func_08B19F10, Void, (Game &game, Ptr<Object_08B19F10> a0, u32 a1, u32 a2)) {
    const Ptr<Object_08B19F10> obj = a0;
    const u32 first = a1;
    const u32 second = a2;
    GT_FRAME(0x20u);
    const u32 flag = u8_at(game, obj + 0x60u);
    if (flag != 0u) {
        return;
    }
    put8(game, obj + 0x60u, 1u);
    put(game, frame.at(0u), 0x08B1A284u);
    put(game, frame.at(4u), obj);
    put(game, obj + 0x5Cu, func_08B1B92C(game, frame.at(0u), first, second, 0u));
}

// Tail call of 0x08B1A5E8 with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1A62Cu, func_08B1A62C, Void, (Game &game)) {
    func_08B1A5E8(game, 0u, 0xFFFFu);
}

// Tail call of 0x08B1A5E8 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1A638u, func_08B1A638, Void, (Game &game)) {
    func_08B1A5E8(game, 1u, 0xFFFFu);
}

// Tail call of 0x08B1A904 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1A9ACu, func_08B1A9AC, Word, (Game &game)) {
    return func_08B1A904(game, 1u, 0xFFFFu);
}

// Tail call of 0x08B1A904 with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08B1A9B8u, func_08B1A9B8, Word, (Game &game)) {
    return func_08B1A904(game, 0u, 0xFFFFu);
}

// Decodes the UTF-8 character at the cursor *a0: its byte length comes from the table at 0x08C9316C indexed by the
// lead byte, and the code point is returned in v0 (lead & 0x7F for 1 byte, the two-byte or three-byte form otherwise,
// 0 for an unknown length). When a1's low byte is nonzero the cursor advances by that length.
GT_FUNCTION(0x08B1AE1Cu, func_08B1AE1C, Word, (Game &game, Ptr<Object_08B1AE1C> a0, u32 a1)) {
    const Ptr<Object_08B1AE1C> cursor = a0;
    const u32 advance = a1 & 0xFFu;
    const Ptr<Object_08B1AE1C_text> text = cursor->f0;
    const u32 lead = text->f0;
    const s32 length = table_08C9316C[lead];
    u32 code;
    if (length == 2) {
        code = ((lead & 0x1Fu) << 6) | (text->f1 & 0x3Fu);
    } else if (length == 3) {
        code = ((lead & 0xFu) << 12) | ((text->f1 & 0x3Fu) << 6) | (text->f2 & 0x3Fu);
    } else {
        code = length == 1 ? (lead & 0x7Fu) : 0u;
    }
    if (advance != 0u) cursor->f0 = text + static_cast<u32>(length);
    return code;
}

// Linear combination of three inputs: (a0 * 0xF0) * 15 + a1 * 60 + a2, all 32-bit.
GT_FUNCTION(0x08B1B5E0u, func_08B1B5E0, Word, (Game &, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0;
    const u32 second = a1;
    const u32 third = a2;
    const u32 scaled = (first << 8) - (first << 4);
    const u32 other = (second << 6) - (second << 2);
    return ((scaled << 4) - scaled) + other + third;
}

// Splits a0 (seconds) into three byte fields: hours = a0 / 3600, minutes = (a0 mod 3600) / 60, seconds = the rest
// (signed divisions by multiply-high and shift). Answers hours | minutes << 8 | seconds << 16.
GT_FUNCTION(0x08B1B6A8u, func_08B1B6A8, Word, (Game &, s32 total)) {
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
