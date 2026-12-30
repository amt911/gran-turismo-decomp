// Functions that share the helpers of this file.
#include "gt/globals/08CD7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// construct_from_source / construct_from_source_2: the object at a0 gets its vtable, the 8-byte value at a1 and the byte flag_word; v0 = 0x08B0C9B8.
u32 build_object(Game &game, u32 self, u32 source, u32 flag_word) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    Class_08CD7B50_construct_2(game, self);
    put(game, self, methods_08CD7B68);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    const u32 low = word(game, source);
    const u32 high = word(game, source + 4u);
    put8(game, self + 0x14u, flag);
    put(game, self + 0x28u, low);
    put(game, self + 0x2Cu, high);
    put(game, self + 0x18u, 0x08B0C9B8u);
    put8(game, self + 0x30u, 0u);
    put(game, self + 0x1Cu, 0u);
    return 0x08B0C9B8u;
}

} // namespace

GT_FUNCTION(0x08B0CC6Cu, construct_from_source, Word, (Game &game, Ptr<Object_08B0C23C> self, u32 source, u32 flag_word)) {
    return build_object(game, self, source, flag_word);
}

GT_FUNCTION(0x08B0CCECu, construct_from_source_2, Word, (Game &game, Ptr<Object_08B0C23C> self, u32 source, u32 flag_word)) {
    return build_object(game, self, source, flag_word);
}

} // namespace gt::game
