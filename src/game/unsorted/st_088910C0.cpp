// Structured rewrites of functions from 088910C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08890288(a0+8, word at a0, word at a0+4) inside a 0x10-byte frame and returns its result.
GT_FUNCTION(0x088910C0u, func_088910C0, Word, (Game &game, u32 self)) {
    const u32 low = word(game, self);
    const u32 high = word(game, self + 4u);
    Frame frame(game, 0x10u);
    return func_08890288(game, self + 8u, low, high);
}

// When 0x08891568 accepts (a0, a1), configures the sub-object at (*a0)+0x14: 0x08891D60(sub, 1),
// 0x08891D28(sub, a1 & 0xFF), then tail-calls 0x08891984(sub) after closing the frame.
GT_FUNCTION(0x08891E08u, func_08891E08, Word, (Game &game, u32 self, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    const u32 flag = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        if ((result = func_08891568(game, self)) == 0u) return result;
        const u32 object = word(game, self);
        func_08891D60(game, object + 0x14u, 1u);
        func_08891D28(game, word(game, self) + 0x14u, flag);
        answer = word(game, self) + 0x14u;
    }
    return func_08891984(game, answer);
}

// Destructor: stores vtable 0x08CC20A8, releases the objects at +0x38 and +0x30 through their slot +4 and clears both slots,
// calls 0x088F897C(self) and tail-calls 0x08B64654(self).
GT_FUNCTION(0x0889844Cu, func_0889844C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC20A8u);
        const u32 first = word(game, self + 0x38u);
        if (first != 0u) call_virtual(game, first, 4u, {first});
        put(game, self + 0x38u, 0u);
        const u32 second = word(game, self + 0x30u);
        if (second != 0u) call_virtual(game, second, 4u, {second});
        put(game, self + 0x30u, 0u);
        func_088F897C(game, self);
    }
    func_08B64654(game, self);
}

} // namespace gt::game
