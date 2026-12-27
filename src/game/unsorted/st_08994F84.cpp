// Structured rewrites of functions from 08994F84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns 0x08CF0000 in v0 and tail-calls 0x08994E6C with the global word at 0x08CF4468 as its argument.
GT_FUNCTION(0x08994F84u, func_08994F84, Word, (Game &game)) {
    const Ptr<Object_08808D54> global = word(game, 0x08CF4468u);
    return func_08994E6C(game, global);
}

// Tail-calls 0x08995188 with (1, 0xFFFF).
GT_FUNCTION(0x089952B0u, func_089952B0, Word, (Game &game)) {
    return func_08995188(game, 1u, 0xFFFFu);
}

// Writes the two vtables 0x08CC9D40 (+0x38) and 0x08CC9AE8 (+0) into the object and tail-calls 0x08994D78(object).
GT_FUNCTION(0x08995714u, func_08995714, Word, (Game &game, Ptr<Object_08994FD4> object)) {
    object->f38 = 0x08CC9D40u;
    object->f0 = 0x08CC9AE8u;
    return func_08994D78(game, pointer_cast<Object_08994660>(object));
}

// Same as 0x08995714: writes the vtables 0x08CC9D40 (+0x38) and 0x08CC9AE8 (+0) and tail-calls 0x08994D78(object).
GT_FUNCTION(0x08995730u, func_08995730, Word, (Game &game, Ptr<Object_08994FD4> object)) {
    object->f38 = 0x08CC9D40u;
    object->f0 = 0x08CC9AE8u;
    return func_08994D78(game, pointer_cast<Object_08994660>(object));
}

// Returns 0x08CF0000 in v0 and tail-calls 0x08995794 with the global word at 0x08CF44BC as its argument.
GT_FUNCTION(0x08995894u, func_08995894, Word, (Game &game)) {
    const Ptr<Object_08808D54> global = word(game, 0x08CF44BCu);
    return func_08995794(game, global);
}

// Calls 0x08BF0A98(); if the word at result+0x14 is null, tail-calls 0x08A027C8(object).
GT_FUNCTION(0x089959D4u, func_089959D4, Word, (Game &game, Ptr<Object_08994FD4> object)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_089959D4_answer> answer = func_08BF0A98(game);
        if (answer->f14 != 0u) return answer;
    }
    return func_08A027C8(game, object);
}

// Tail-calls 0x08995F54 with (1, 0xFFFF).
GT_FUNCTION(0x0899619Cu, func_0899619C, Word, (Game &game)) {
    return func_08995F54(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08995F54 with (0, 0xFFFF).
GT_FUNCTION(0x089961A8u, func_089961A8, Word, (Game &game)) {
    return func_08995F54(game, 0u, 0xFFFFu);
}

// When flag (a1) is set: calls 0x089966DC(object, flag, &x, &y) to fill two floats, copies them (y into the second slot)
// and calls 0x0896A9C4(word(object+0x130), &x, &y, 0, 0).
GT_FUNCTION(0x089969BCu, func_089969BC, Void, (Game &game, Ptr<Object_089699D8> object, Ptr<Object_08808D54> flag)) {
    Frame frame(game, 0x20u);
    const u32 x = frame.at(0u);
    const u32 y = frame.at(4u);
    if (flag == 0u) return;
    func_089966DC(game, object, flag, x, y);
    put(game, frame.at(0xCu), word(game, x));
    put(game, frame.at(8u), word(game, y));
    func_0896A9C4(game, pointer_cast<Object_08808D54>(object->f130), frame.at(0xCu), frame.at(8u), 0u, 0u);
}

// Calls 0x08BF19D4(); if the word at result+0x14 is null, tail-calls 0x08A027C8(object).
GT_FUNCTION(0x089978C8u, func_089978C8, Word, (Game &game, Ptr<Object_089699D8> object)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_089978C8_answer> answer = func_08BF19D4(game);
        if (answer->f14 != 0u) return answer;
    }
    return func_08A027C8(game, object);
}

// Destructor (a0 = object): writes the vtables 0x08CCBE20 (+0) and 0x08CCC078 (+0x38), destroys the members at +0x184
// and +0x180, tears down the two 0xC-byte vector records at +0x164 and +0x158, releases the weak member at +0x154 and
// continues in 0x08994D78(object).
GT_FUNCTION(0x0899796Cu, func_0899796C, Word, (Game &game, Ptr<Object_089699D8> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCBE20u;
    self->f38 = 0x08CCC078u;
    gt_core_holder_destroy(game, self + 0x184u);
    gt_core_holder_destroy(game, address_of(self->f180));
    if (self + 0x158u != 0u && self + 0x158u != self + 0x170u) {
        for (u32 record = self + 0x164u; record >= self + 0x158u; record -= 0xCu) {
            func_08BF0F4C(game, Ptr<Object_0899796C_record>(record)->f0, Ptr<Object_0899796C_record>(record)->f4);
            const u32 current = Ptr<Object_0899796C_record>(record)->f0;
            if (current != 0u) func_08A5BC54(game, current);
        }
    }
    const Ptr<Object_08808D54> member = self->f150.f4;
    if (member != 0u) gt_core_object_release_weak(game, member);
    return func_08994D78(game, pointer_cast<Object_08994660>(self));
}

// Returns 0x08CF0000 in v0 and tail-calls 0x08998CF4 with the global word at 0x08CF4518 as its argument.
GT_FUNCTION(0x08999208u, func_08999208, Word, (Game &game)) {
    const Ptr<Object_08808D54> global = word(game, 0x08CF4518u);
    return func_08998CF4(game, global);
}

} // namespace gt::game
