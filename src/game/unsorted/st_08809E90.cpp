// Structured rewrites of functions from 08809E90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the object from option: clears four words at +0xC, stores 0x08969244(option) at +0xC, then builds three member
// objects (0x08A7BFD0 with the literals 0x08C98400 / 08 / 10) into +0x10, +0x14 and +0x18 and marks +8 ready (1).
GT_FUNCTION(0x0880B184u, func_0880B184, Void, (Game &game, Ptr<Object_0880B184> self, u32, Ptr<Object_0880B184_2> option)) {
    Frame frame(game, 0x40u);
    for (u32 i = 0u; i < 4u; ++i) self->fC[i] = 0u;
    const u32 name_holder = frame.at(0xCu);
    const u32 text = frame.at(0x10u);
    func_08969244(game, name_holder, option);
    const u32 first = word(game, frame.at(0xCu));
    gt_core_holder_destroy(game, name_holder);
    self->fC[0u] = first;
    // One entry: the literal lives in its own stack slot, and the member is stored before the literal is released.
    auto build = [&](Ptr<Object_08808608> literal, Ptr<u8> string_address, u32 object, u32 member) {
        func_08A69B3C(game, pointer_cast<Object_08A69B3C>(literal), string_address);
        func_08969160(game, text);
        func_08A7BFD0(game, object, text, literal);
        const u32 value = word(game, text);
        gt_core_holder_destroy(game, text);
        put(game, self + member, value);
        func_08A69D68(game, literal);
    };
    build(frame.at(8u), 0x08C98400u, first, 0x10u);
    const u32 second = self->fC[1u];
    build(frame.at(4u), 0x08C98408u, second, 0x14u);
    build(frame.at(0u), 0x08C98410u, second, 0x18u);
    self->f8 = 1u;
}

} // namespace gt::game
