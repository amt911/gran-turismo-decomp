// Functions that share the helpers of this file.
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Sets the vtables of self, calls func_089B8884 on its member at +0x64, and tail-calls func_089BBAC8(self).
GT_FUNCTION(0x089B9908u, func_089B9908, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCA7C8u);
    put(game, self + 0x38u, 0x08CCA978u);
    Frame frame(game, 0x10u);
    func_089B8884(game, self + 0x64u);
    frame.close();
    return func_089BBAC8(game, self);
}

// Destroys the panel at self: sets its vtables, destroys six holders, releases three strings, and calls the base destructor.
// Returns what func_08A08B2C leaves in v0.
GT_FUNCTION(0x089E2430u, func_089E2430, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBC4E0u);
    put(game, self + 56u, 0x08CBC71Cu);
    Frame frame(game, 0x20u);
    for (const u32 member : {544u, 540u, 536u, 532u, 528u, 524u}) gt_core_holder_destroy(game, self + member);
    const u32 data428 = word(game, self + 428u);
    if (data428 - 12u != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, data428 - 4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, data428 - 12u);
    const u32 data424 = word(game, self + 424u);
    if (data424 - 12u != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, data424 - 4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, data424 - 12u);
    const u32 data420 = word(game, self + 420u);
    if (data420 - 12u != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, data420 - 4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, data420 - 12u);
    return func_08A08B2C(game, self);
}

// Sets the vtables of self, tears down its members in order, and tail-calls func_08B11918(self).
GT_FUNCTION(0x08B11D20u, func_08B11D20, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD7D60u);
    put(game, self + 0xA0u, 0x08CD7E40u);
    Frame frame(game, 0x10u);
    func_08B2B910(game, self + 0x280u);
    func_08B28DC4(game, self + 0x1E0u);
    func_08B28DC4(game, self + 0x1B8u);
    func_08B0CEB4(game, self + 0xA0u);
    frame.close();
    func_08B11918(game, self);
}

// Sets the vtables of self, calls func_08B1FD74 on its member at +0xA0, and tail-calls func_08B11918(self).
GT_FUNCTION(0x08B17C78u, func_08B17C78, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD91C8u);
    put(game, self + 0xA0u, 0x08CD7C98u);
    Frame frame(game, 0x10u);
    func_08B1FD74(game, self + 0xA0u);
    frame.close();
    func_08B11918(game, self);
}

// Sets the vtables of self, calls func_08B1FD74 on its member at +0x2C, and tail-calls func_08B28DC4(self + 4).
GT_FUNCTION(0x08B22AACu, func_08B22AAC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9588u);
    put(game, self + 0x2Cu, 0x08CD95A0u);
    Frame frame(game, 0x10u);
    func_08B1FD74(game, self + 0x2Cu);
    frame.close();
    return func_08B28DC4(game, self + 0x4u);
}

} // namespace gt::game
