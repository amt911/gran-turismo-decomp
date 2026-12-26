// Functions that share the helpers of this file.
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_unaligned_word(Runtime &rt, u32 address) {
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value |= static_cast<u32>(u8_at(rt, address + i)) << (8u * i);
    return value;
}

} // namespace

// Sets the swapped flag and copies an unaligned pair into the object behind a0.
GT_FUNCTION(0x08897584u, func_08897584, Void, (Game &game, u32 self, u32 source)) {
    put(game, word(game, self) + 0x9Cu, __builtin_bswap32(1u));
    const u32 first = own_unaligned_word(game, source);
    const u32 second = own_unaligned_word(game, source + 0x4u);
    const u32 object = word(game, self);
    put(game, object + 0xA8u, first);
    put(game, object + 0xACu, second);
}

} // namespace gt::game
