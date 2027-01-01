// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_unaligned_word(Game &game, u32 address) {
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value |= static_cast<u32>(u8_at(game, address + i)) << (8u * i);
    return value;
}

} // namespace

// Sets the swapped flag and copies an unaligned pair into the object behind a0.
GT_FUNCTION(0x08897584u, set_flag_and_pair, Void, (Game &game, Ptr<Object_08897584> self, u32 source)) {
    self->f0->f9C = __builtin_bswap32(1u);
    const u32 first = own_unaligned_word(game, source);
    const u32 second = own_unaligned_word(game, source + 0x4u);
    const Ptr<Object_08897584_object> object = self->f0;
    object->fA8 = first;
    object->fAC = second;
}

} // namespace gt::game
