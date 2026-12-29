// Functions that share the helpers of this file.
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

GT_FUNCTION(0x088EF918u, func_088EF918, Word, (Game &game, Ptr<Object_088DB5CC_1> self)) {
    return (static_cast<s32>((sext(u8_at(game, self + 0xCBu), 8u))) > 0) ? 1u : 0u;
}

GT_FUNCTION(0x08AF7FECu, func_08AF7FEC, Word, (Game &game, Ptr<Object_088853F0_1> self)) {
    return sext(self->fE, 16u) >> 31;
}

} // namespace gt::game
