// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void run_pair(Game &game, u32 node, u32 flag_word, Frame &frame, u32 self_target, u32 skip, u32 mode) {
    const u32 flag = flag_word & 0xFFu;
    const u32 status = func_08965BD4(game, node);
    if (status != skip) {
        get_screen_box(game, node, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu));
        func_08966040(game, node, mode);
        const float a = float_at(game, frame.at(0u));
        const float b = float_at(game, frame.at(4u));
        put_float(game, frame.at(0x1Cu), a);
        put_float(game, frame.at(0x18u), b);
        const float c = float_at(game, frame.at(8u));
        const float d = float_at(game, frame.at(0xCu));
        put_float(game, frame.at(0x14u), c);
        put_float(game, frame.at(0x10u), d);
        set_rectangle_from_screen_coords(game, node, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x14u), frame.at(0x10u));
    }
    if (flag == 0u) return;
    if (call_pointer(game, word(game, word(game, node) + 0x19Cu), {node}).v0 == 0u) return;
    u32 next = word(game, node + 0xF4u);
    while (next != 0u) {
        call_address(game, self_target, {next, 1u});
        next = func_08968A38(game, next);
    }
}

} // namespace

// The same walk as 0x0896A09C (see run_pair), with 2 as the status that skips the block and mode 2 for 0x08966040; the chain
// recurses into this function.
GT_FUNCTION(0x0896A178u, refresh_tree_kind_two, Void, (Game &game, Ptr<Object_08808D54> node, u32 flag_word)) {
    Frame frame(game, 0x30u);
    run_pair(game, node, flag_word, frame, 0x0896A178u, 2u, 2u);
}

} // namespace gt::game
