// Structured rewrites of functions from 089273D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Address of one of two members of the object (argument 0): +0x2010 when the byte at +0x204C is set, else +0x1FD4.
GT_FUNCTION(0x089273D8u, func_089273D8, Word, (Game &game, u32 object)) {
    return u8_at(game, object + 0x204Cu) != 0u ? object + 0x2010u : object + 0x1FD4u;
}

// Calls virtual +0xC with 0x20 on the member 0x089273D8 picks for the owner (argument 0). When it answers nonzero, the
// owner's counter at +0x2050 advances, wrapping to 0 at 2, and the result is 1; else 0.
GT_FUNCTION(0x08927E4Cu, func_08927E4C, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x10u);
    const u32 member = func_089273D8(game, owner);
    if (call_virtual(game, member, 0xCu, {member, 0x20u}).v0 == 0u) {
        return 0u;
    }
    const u32 count = word(game, owner + 0x2050u) + 1u;
    put(game, owner + 0x2050u, count);
    if (signed_of(count) >= 2) put(game, owner + 0x2050u, 0u);
    return 1u;
}

// Calls 0x088DF13C on argument 1 with the word at +0x1FB0 of argument 0; true when the result has a nonzero word at +0x54.
GT_FUNCTION(0x08927EACu, func_08927EAC, Word, (Game &game, u32 object, u32 target)) {
    Frame frame(game, 0x10u);
    const u32 key = word(game, object + 0x1FB0u);
    const u32 found = func_088DF13C(game, target, key);
    return word(game, found + 0x54u) != 0u ? 1u : 0u;
}

// Reciprocal of the integer at +0x94 of the block 0x089277B4 returns for argument 0.
GT_FUNCTION(0x08928124u, func_08928124, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 block = func_089277B4(game, a0);
    return 1.0f / static_cast<float>(s32_at(game, block + 0x94u));
}

// When the predicates on the record (argument 1) and on the object (argument 0) all answer and the record's entry that
// 0x088DA5F4 finds has a zero word at +0x10, continues in 0x089281E4(object, 0).
GT_FUNCTION(0x089289D0u, func_089289D0, Word, (Game &game, u32 object, u32 record)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        if ((result = RaceParameter_online_on(game, record + 4u)) == 0u) return result;
        if ((result = func_089273B4(game, object)) == 0u) return result;
        if ((result = func_089277BC(game, object)) == 0u) return result;
        const u32 index = func_089275A8(game, object);
        if (signed_of(index) < 0) return index;
        const u32 entry = func_088DA5F4(game, record, index);
        if (entry == 0u || word(game, entry + 0x10u) != 0u) return entry;
    }
    return func_089281E4(game, object, 0u);
}

// The angle in degrees at +0x80 of the block 0x08927120 returns for argument 0, in radians.
GT_FUNCTION(0x08928D44u, func_08928D44, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 block = func_08927120(game, a0);
    return float_at(game, block + 0x80u) * float_of(0x3C8EFA35u);
}

// Resets the pair at argument 0: word +0 to zero and float +4 to 0.1.
GT_FUNCTION(0x089298A8u, func_089298A8, Void, (Game &game, u32 pair)) {
    put_float(game, pair + 4u, 0.1f);
    put(game, pair, 0u);
}

// Resets the object (argument 0): 0x0892B440 on it, then clears +0x20..+0x28, the pair at +0x2C and +0x34..+0x38.
GT_FUNCTION(0x08929980u, func_08929980, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_0892B440(game, object);
    put(game, object + 0x20u, 0u);
    put(game, object + 0x24u, 0u);
    put(game, object + 0x28u, 0u);
    func_089298A8(game, object + 0x2Cu);
    put(game, object + 0x38u, 0u);
    put(game, object + 0x34u, 0u);
}

// 0x08929ADC with 0 and 0xFFFF.
GT_FUNCTION(0x08929C38u, func_08929C38, Void, (Game &game)) {
    func_08929ADC(game, 0u, 0xFFFFu);
}

// 0x08929ADC with 1 and 0xFFFF.
GT_FUNCTION(0x08929C44u, func_08929C44, Void, (Game &game)) {
    func_08929ADC(game, 1u, 0xFFFFu);
}

// 0x08929F14 with 1 and 0xFFFF.
GT_FUNCTION(0x08929FC0u, func_08929FC0, Void, (Game &game)) {
    func_08929F14(game, 1u, 0xFFFFu);
}

// 0x08929F14 with 0 and 0xFFFF.
GT_FUNCTION(0x08929FCCu, func_08929FCC, Void, (Game &game)) {
    func_08929F14(game, 0u, 0xFFFFu);
}

} // namespace gt::game
