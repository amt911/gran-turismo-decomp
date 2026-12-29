// Functions that share the helpers of this file.
#include "gt/types/08A8.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 truncate(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

// Float field truncated to an integer (the integer bits stay in f0).
GT_FUNCTION(0x08A87894u, func_08A87894, Word, (Game &game, Ptr<Object_08A876C8> self)) {
    const s32 value = truncate(self->f14);
    return static_cast<u32>(value);
}

} // namespace gt::game
