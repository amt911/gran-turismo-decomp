// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Destructor: sets the vtable, destroys the member at +0x68, then the base.
GT_FUNCTION(0x08A1A968u, func_08A1A968, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD0698u);
    func_08B28DC4(game, self + 0x68u);
    frame.close();
    func_08ACFFC4(game, self);
}

// Destructor: sets the vtable, destroys the holders at +0x1C and +0x18, then the base.
GT_FUNCTION(0x08A8A650u, func_08A8A650, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD3438u);
    gt_core_holder_destroy(game, self + 0x1Cu);
    gt_core_holder_destroy(game, self + 0x18u);
    frame.close();
    return func_08A5D354(game, self);
}

// Destructor: sets the vtable, destroys the member at +4, then releases through func_08C4C3E0 with the part at +0x2C.
GT_FUNCTION(0x08B083A8u, func_08B083A8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD79E0u);
    func_08B28DCC(game, self + 0x4u);
    frame.close();
    func_08C4C3E0(game, self + 0x2Cu, self);
}

// Destructor: sets the vtable, destroys the members, then the base.
GT_FUNCTION(0x08B24158u, func_08B24158, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD9600u);
    func_08B28BE0(game);
    func_08B28BE0(game);
    func_08B28DC4(game, self + 0x1Cu);
    frame.close();
    return func_08B24A0C(game, self);
}

// Copies the 0x60-byte elements [first, last) to `destination`, with vtable 0x08CCFF88 and the two sub-blocks copied through func_0896418C.
GT_FUNCTION(0x08C10EE8u, func_08C10EE8, Void, (Game &game, u32 first, u32 last, u32 destination)) {
    Frame frame(game, 0x30u);
    for (u32 element = first; element != last; element += 0x60u, destination += 0x60u) {
        if (destination == 0u) continue;
        u32 fields[7];
        for (u32 i = 0u; i < 7u; ++i) fields[i] = word(game, element + 4u + 4u * i);
        for (u32 i = 0u; i < 7u; ++i) put(game, destination + 4u + 4u * i, fields[i]);
        put(game, destination, 0x08CCFF88u);
        func_0896418C(game, destination + 0x20u, element + 0x20u);
        put(game, destination + 0x30u, word(game, element + 0x30u));
        func_0896418C(game, destination + 0x40u, element + 0x40u);
        put(game, destination + 0x50u, word(game, element + 0x50u));
    }
}

} // namespace gt::game
