// Functions that share the helpers of this file.
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 wsbh(u32 value) {
    return ((value & 0xFF00FF00u) >> 8) | ((value & 0x00FF00FFu) << 8);
}

} // namespace

// func_08B3FA54 with other constants:
GT_FUNCTION(0x08B3F8B0u, func_08B3F8B0, Word, (Game &game, u32 a0)) {
    return wsbh(u16_at(game, a0 + 8u)) & 0xFFFFu;
}

GT_FUNCTION(0x08B3FA54u, func_08B3FA54, Word, (Game &game, u32 a0)) {
    return wsbh(u16_at(game, a0 + 2u)) & 0xFFFFu;
}

} // namespace gt::game
