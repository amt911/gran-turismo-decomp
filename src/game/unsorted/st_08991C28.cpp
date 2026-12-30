// Structured rewrites of functions from 08991C28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF4.hpp"
#include "gt/functions/0899.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08991C28 {

using namespace gt::game::structured;

} // namespace st_08991C28
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08991C28;

// Tail call to 0x08991BD8 with a0 = 1 and a1 = 0xFFFF (a small wrapper setting two fixed arguments).
GT_FUNCTION(0x08991C28u, func_08991C28, Word, (Game &game)) {
    return mSequenceActor_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x089921F0 with a0 loaded from the global at 0x08CF43AC (v0 is left holding 0x08CF0000).
GT_FUNCTION(0x089922D0u, mSequenceActor_fill_class, Word, (Game &game)) {
    return func_089921F0(game, g_08CF43AC);
}

// Tail call to 0x0899268C with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x089926DCu, func_089926DC, Word, (Game &game)) {
    return mScrolledWindow_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08992E7C with a0 loaded from the global at 0x08CF43C8.
GT_FUNCTION(0x08992F5Cu, mScrolledWindow_fill_class, Word, (Game &game)) {
    return func_08992E7C(game, g_08CF43C8);
}

// Tail call to 0x08993304 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08993468u, func_08993468, Word, (Game &game)) {
    return mScrollbar_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08993304 with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08993474u, func_08993474, Word, (Game &game)) {
    return mScrollbar_enlist_class(game, 0u, 0xFFFFu);
}

// Tail call to 0x08993FCC with a0 loaded from the global at 0x08CF43F4.
GT_FUNCTION(0x089940B0u, mScrollbar_fill_class, Word, (Game &game)) {
    return func_08993FCC(game, g_08CF43F4);
}

// Tail call to 0x089944CC with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x0899455Cu, func_0899455C, Word, (Game &game)) {
    return mScrollable_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x089944CC with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08994568u, func_08994568, Word, (Game &game)) {
    return mScrollable_enlist_class(game, 0u, 0xFFFFu);
}

} // namespace gt::game

