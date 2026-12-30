// Structured rewrites of functions from 08AEC1A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C92.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns 1 when memcmp(path, 0x08C924B4, 6) is 0 (equal), else 0 (sltiu v0, v0, 1 of the memcmp result).
GT_FUNCTION(0x08AEE5A0u, matches_six_byte_prefix, Word, (Game &game, Ptr<Object_08838DA8_1> path)) {
    GT_FRAME(0x10u);
    const u32 compared = gt_libc_memcmp(game, path, text_08C924B4, 6u);
    return compared < 1u ? 1u : 0u;
}

// Returns 1 when memcmp(path, 0x08C924BC, 4) is 0 (equal), else 0 (sltiu v0, v0, 1 of the memcmp result).
GT_FUNCTION(0x08AEE5C8u, matches_four_byte_prefix, Word, (Game &game, Ptr<Object_08838DA8_1> path)) {
    GT_FRAME(0x10u);
    const u32 compared = gt_libc_memcmp(game, path, text_08C924BC, 4u);
    return compared < 1u ? 1u : 0u;
}

} // namespace gt::game
