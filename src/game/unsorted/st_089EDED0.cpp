// Structured rewrites of functions from 089EDED0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x089EDC38 with (0, 0xFFFF).
GT_FUNCTION(0x089EDED0u, func_089EDED0, Void, (Game &game)) {
    func_089EDC38(game, 0u, 0xFFFFu);
}

// Calls 0x08C0B2D8 on self; unless the returned object has a non-zero word at +0x14, tail-calls 0x089E2EE4 with self.
GT_FUNCTION(0x089EF1F4u, func_089EF1F4, Word, (Game &game, Ptr<Object_089EDA30> self)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_089EF1F4_answer> answer = func_08C0B2D8(game);
        if (answer->f14 != 0u) return answer;
    }
    return func_089E2EE4(game, pointer_cast<Object_089E1F4C>(self));
}

// Tail-calls 0x089EF278 with the word at 0x08CF57E4 (the base 0x08CF0000 stays in v0 as the asm leaves it).
GT_FUNCTION(0x089EF564u, func_089EF564, Word, (Game &game)) {
    return func_089EF278(game, word(game, 0x08CF57E4u));
}

// Tail-calls 0x089F0C34 with (1, 0xFFFF).
GT_FUNCTION(0x089F0C84u, func_089F0C84, Word, (Game &game)) {
    return func_089F0C34(game, 0x1u, 0xFFFFu);
}

// Tail-calls 0x089F0F5C with the word at 0x08CF58C0.
GT_FUNCTION(0x089F1054u, func_089F1054, Word, (Game &game)) {
    return func_089F0F5C(game, word(game, 0x08CF58C0u));
}

// Tail-calls 0x089F1850 with (1, 0xFFFF).
GT_FUNCTION(0x089F1AE0u, func_089F1AE0, Word, (Game &game)) {
    return func_089F1850(game, 0x1u, 0xFFFFu);
}

// Fills self's eight string slots self[0x24C..0x268] with fresh func_089E4C14(&temporary, 0x08CF6ED8) values, each stored via
// 0x08A5BAD8 and the temporary destroyed with 0x08A5B9EC, then calls 0x089E1F4C(self, other).
// When other is non-null, copies its eight strings at 0x22C..0x248 (0x08B855E0) and the floats at 0x26C/0x270.
GT_FUNCTION(0x089F37ACu, func_089F37AC, Void, (Game &game, Ptr<Object_089E1C90> self, Ptr<Object_0896E9F4_1> other)) {
    Frame frame(game, 0x40u);
    for (u32 i = 0u; i != 8u; ++i) {
        const u32 temporary = frame.at(0x1Cu - 4u * i);
        const Ptr<Object_089F3108_slot> slot = address_of(self->f24C[i]);
        func_089E4C14(game, temporary, 0x08CF6ED8u);
        if (slot != temporary) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    func_089E1F4C(game, pointer_cast<Object_089E1F4C>(self), other);
    if (other == 0u) return;
    for (u32 offset = 0x22Cu; offset != 0x24Cu; offset += 4u) func_08B855E0(game, self + offset, other + offset);
    const float high = float_of(other->f264.f0[0u].fC);
    const float low = float_of(other->f264.f0[0u].f8);
    put_float(game, self + 0x270u, high);
    put_float(game, self + 0x26Cu, low);
}

// Tail-calls 0x089F4360 with the word at 0x08CF58EC.
GT_FUNCTION(0x089F4500u, func_089F4500, Word, (Game &game)) {
    return func_089F4360(game, word(game, 0x08CF58ECu));
}

// Calls 0x08C0B478 on self; unless the returned object has a non-zero word at +0x14, tail-calls 0x089E2EE4 with self.
GT_FUNCTION(0x089F4640u, func_089F4640, Word, (Game &game, Ptr<Object_089E1C90> self)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_089F4640_answer> answer = func_08C0B478(game);
        if (answer->f14 != 0u) return answer;
    }
    return func_089E2EE4(game, pointer_cast<Object_089E1F4C>(self));
}

// Tail-calls 0x089F54AC with (1, 0xFFFF).
GT_FUNCTION(0x089F54FCu, func_089F54FC, Word, (Game &game)) {
    return func_089F54AC(game, 0x1u, 0xFFFFu);
}

// Tail-calls 0x089F57A8 with the word at 0x08CF59AC.
GT_FUNCTION(0x089F58A0u, func_089F58A0, Word, (Game &game)) {
    return func_089F57A8(game, word(game, 0x08CF59ACu));
}

} // namespace gt::game
