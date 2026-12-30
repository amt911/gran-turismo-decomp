// Functions that share the helpers of this file.
#include "gt/functions/0899.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x0899C7F4 and 0x0899CA0C (a0 = slot, a1..t0 = builder arguments): allocate 0x2C bytes, build, then store the block
// into *a0 through 0x089BA130; the two differ only in the builder (0x0899C6E0 / 0x0899C900).
u32 build_2c_and_store(Game &game, u32 slot, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 builder) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0);
    const u32 block = allocate_memory(game, 0x2Cu, 4u);
    call_address(game, builder, {block, arg1, arg2, arg3, arg4});
    put(game, sp, block);
    return func_089BA130(game, slot, sp);
}

} // namespace

GT_FUNCTION(0x0899C7F4u, create_script_event, Word, (Game &game, u32 slot, u32 arg1, u32 arg2, u32 arg3, u32 arg4)) {
    return build_2c_and_store(game, slot, arg1, arg2, arg3, arg4, 0x0899C6E0u);
}

GT_FUNCTION(0x0899CA0Cu, create_script_event_2, Word, (Game &game, u32 slot, u32 arg1, u32 arg2, u32 arg3, u32 arg4)) {
    return build_2c_and_store(game, slot, arg1, arg2, arg3, arg4, 0x0899C900u);
}

} // namespace gt::game
