// Functions that share the helpers of this file.
#include "gt/globals/08D6C.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/commands.hpp"

namespace gt::game {

using namespace structured;
using render::Command;
using render::Pending;

// func_08B550A8(x) -> the new list pointer: appends 0x10000000 | (x >> 24) << 16 and 0x0A000000 | x & 0xFFFFFF.
GT_FUNCTION(0x08B550A8u, func_08B550A8, Void, (Game &game, u32 x)) {
    const Ptr<render::List> list = render_state->list;
    list->word[0] = render::base_of(x);
    list->word[1] = render::command(Command::Call, x);
    render_state->list = list + 8u;
}

GT_FUNCTION(0x08B55EF4u, func_08B55EF4, Void, (Game &game, float f0, float f1, float f2, float f3, float f4, float f5)) {
    render_state->pending |= Pending::Matrices;
    func_08B55EC0(game, address_of(render_state->matrices), f0, f1, f2, f3, f4, f5);
}

GT_FUNCTION(0x08B55FB0u, func_08B55FB0, Word, (Game &game, float f0)) {
    render_state->pending |= Pending::Matrices;
    return func_08B55F14(game, address_of(render_state->matrices), f0);
}

GT_FUNCTION(0x08B56128u, func_08B56128, Word, (Game &game, float f0)) {
    render_state->pending |= Pending::Matrices;
    return func_08B5608C(game, address_of(render_state->matrices), f0);
}

GT_FUNCTION(0x08B562E0u, func_08B562E0, Void, (Game &game, float f0, float f1, float f2)) {
    render_state->pending |= Pending::Matrices;
    func_08B56270(game, address_of(render_state->matrices), f0, f1, f2);
}

GT_FUNCTION(0x08B56364u, func_08B56364, Word, (Game &game, float f0, float f1, float f2)) {
    render_state->pending |= Pending::Matrices;
    return func_08B56300(game, address_of(render_state->matrices), f0, f1, f2);
}

GT_FUNCTION(0x08B56510u, func_08B56510, Void, (Game &game)) {
    render_state->pending |= Pending::Matrices;
    func_08B564C8(game, address_of(render_state->matrices));
}

// func_08B566BC(x): bit 1 of the flags, then func_08B56674(block, x).
GT_FUNCTION(0x08B566BCu, func_08B566BC, Word, (Game &game, u32 a0)) {
    render_state->pending |= Pending::Matrices;
    return func_08B56674(game, address_of(render_state->matrices), a0);
}

// The same with bit 1 of the flags set first.
GT_FUNCTION(0x08B56940u, func_08B56940, Word, (Game &game)) {
    render_state->pending |= Pending::Matrices;
    return func_08B56900(game, address_of(render_state->matrices));
}

// func_08B57154(i): byte 1 at 0x08D6CE0C + i * 40 - 3601; bit 10 of the flags.
GT_FUNCTION(0x08B57154u, func_08B57154, Void, (Game &game, u32 a0)) {
    render_state->lights[a0 - 101u].changed = 1u;
    render_state->pending |= Pending::Lights;
}

} // namespace gt::game
