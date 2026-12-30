// Functions that share the helpers of this file.
#include "gt/globals/08CD7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08AFB6B4 and 0x08AFB74C (identical bodies): the base constructor on a0, the vtable, two frame-local helpers
// (0x08AFB4B4 and 0x08AFB0F8 with the frame), then the final call with a0 and the six argument registers.
u32 build_pair(Game &game, u32 self, u32 a1, u32 a2, u32 value, u32 count, u32 extra1) {
    GT_FRAME(0x100u);
    GT_LOCAL(Object_08AFA5C0, sp, 0u);
    Class_08CD77F0_construct_2(game, self);
    put(game, self, methods_08CD7848);
    Class_08CD77F0_construct(game, &sp);
    Class_08CD77F0_destroy(game, &sp);
    return start_flagged_query(game, self, a1, a2, value, count, extra1);
}

} // namespace

GT_FUNCTION(0x08AFB6B4u, func_08AFB6B4, Word, (Game &game, Ptr<Object_08AFA7E8> self, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth)) {
    return build_pair(game, self, second, third, fourth, fifth, sixth);
}

GT_FUNCTION(0x08AFB74Cu, func_08AFB74C, Word, (Game &game, Ptr<Object_08AFA7E8> self, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth)) {
    return build_pair(game, self, second, third, fourth, fifth, sixth);
}

} // namespace gt::game
