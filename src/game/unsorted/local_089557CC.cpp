// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

GT_FUNCTION(0x089557CCu, func_089557CC, Void, (Game &game, Ptr<Car> self, u32 a1)) {
    u32 answer = 0u;
    Ptr<CarState> kept_v1 = 0u;
    kept_v1 = self->state;
    answer = sext(u16_at(game, kept_v1 + 0x74Cu), 16u);
    if (static_cast<s32>(answer) <= 0) put16(game, kept_v1 + 0x74Cu, a1);
}

GT_FUNCTION(0x08B08A0Cu, func_08B08A0C, Word, (Game &game, Ptr<Object_08B08A0C> manager, u32 a1)) {
    Ptr<Object_08B08A0C_answer> answer = 0u;
    if (a1 != 0u) return 0xFFFFFFFFu;
    answer = manager->f0;
    return sext(answer->f3C, 16u);
}

} // namespace gt::game
