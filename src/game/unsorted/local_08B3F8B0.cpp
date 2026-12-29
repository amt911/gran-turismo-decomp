// Functions that share the helpers of this file.
#include "gt/types/08B3.hpp"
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
GT_FUNCTION(0x08B3F8B0u, func_08B3F8B0, Word, (Game &game, Ptr<Object_08B3F8B0> self)) {
    return wsbh(self->f8) & 0xFFFFu;
}

GT_FUNCTION(0x08B3FA54u, func_08B3FA54, Word, (Game &game, Ptr<Object_08B3FA54> self)) {
    return wsbh(self->f2) & 0xFFFFu;
}

} // namespace gt::game
