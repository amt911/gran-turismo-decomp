// Structured rewrites of functions from 08A38418 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (object, data, selector): offers the data to 0x08A4EE1C. If taken and flag 0x4000 of +0x58 is set, offers the converted
// character 0x2E three times and returns 1; otherwise keeps the data's 6 bytes at +0x90 and returns 0.
GT_FUNCTION(0x08A4F3CCu, layout_character_or_ellipsis, Word, (Game &game, Ptr<Object_08A4F3CC> object, Ptr<Object_08A4EE1C_1> data, u32 selector)) {
    GT_FRAME(0x30u);
    const u32 mode = selector & 0xFFu;
    const u32 accepted = layout_next_character(game, pointer_cast<Object_08A4CDD8>(object), data, mode);
    if (accepted != 0u && (object->flags & 0x4000u) != 0u) {
        const u64 converted = convert_character_code(game, 0x2Eu);
        const u32 characters = static_cast<u32>(converted);
        put16(game, frame.at(0x14u), static_cast<u32>(converted >> 32));
        const u32 last = u16_at(game, frame.at(0x14u));
        put(game, frame.at(0u), characters);
        put(game, frame.at(0x10u), characters);
        put16(game, frame.at(0x4u), last);
        for (unsigned dot = 0; dot < 3u; ++dot) layout_next_character(game, pointer_cast<Object_08A4CDD8>(object), frame.at(0u), mode);
        return 1u;
    }
    object->f90 = unaligned_word(game, data);
    object->f94 = data->f4;
    return 0u;
}

} // namespace gt::game
