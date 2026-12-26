// Structured rewrites of functions from 0899C650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns the global object at 0x08CF46E0 by tail-calling 0x0899C558 with it; v0 holds 0x08CF0000 at entry.
GT_FUNCTION(0x0899C650u, func_0899C650, Word, (Game &game)) {
    return func_0899C558(game, word(game, 0x08CF46E0u));
}

// Runs the update for self: 0x0897006C(self), then 0x0899D0D0 and 0x0899D108 with self and the float at self+0x120; returns 1.
GT_FUNCTION(0x0899D38Cu, func_0899D38C, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_0897006C(game, self, a1, a2);
    func_0899D0D0(game, self, float_at(game, self + 0x120u));
    func_0899D108(game, self, float_at(game, self + 0x120u));
    return 1u;
}

// Tail-calls 0x0899D690 with the constants (1, 0xFFFF).
GT_FUNCTION(0x0899D8B8u, func_0899D8B8, Word, (Game &game)) {
    return func_0899D690(game, 1u, 0xFFFFu);
}

// If the record from 0x08BF4318() has its word at +0x14 set, returns it; otherwise tail-calls 0x08A0E050(self).
GT_FUNCTION(0x0899E1A8u, func_0899E1A8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 answer = func_08BF4318(game);
        if (word(game, answer + 0x14u) != 0u) return answer;
    }
    return func_08A0E050(game, self);
}

// Returns the global object at 0x08CF470C by tail-calling 0x0899E370 with it; v0 holds 0x08CF0000 at entry.
GT_FUNCTION(0x0899E65Cu, func_0899E65C, Word, (Game &game)) {
    return func_0899E370(game, word(game, 0x08CF470Cu));
}

// Rebuilds the list of owner (a0) and walks it (rebuilding through 0x08A36C3C when 0x0899D044 and 0x0899D3CC accept it), then
// hands argument (a1) to the object at owner+0x160 and runs 0x089AA910, 0x089AF5E8 and 0x089AB114 on it; copies the float
// at owner+0x120 to owner+0x150 (also the returned f0) and sets the flags at owner+0x13C.
GT_FUNCTION(0x0899FAB0u, func_0899FAB0, Void, (Game &game, u32 owner, u32 argument_value)) {
    Frame frame(game, 0x40u);
    const u32 cursor = frame.at(8u);
    if (func_0899D044(game, owner) != 0u) {
        if (func_0899D3CC(game, owner) != 0u) {
            put(game, frame.at(0xCu), 0u);
            func_0896A9C4(game, word(game, owner + 0x158u), frame.at(0xCu), 0u, 0u, 0u);
            const u32 holder = word(game, owner + 0x158u);
            func_0896A35C(game, owner, 0u, 0u, frame.at(0xCu), 0u);
            func_0896A9C4(game, holder, 0u, 0u, frame.at(0xCu), 0u);
        } else {
            put(game, frame.at(0xCu), 0u);
            func_0896A9C4(game, word(game, owner + 0x158u), 0u, frame.at(0xCu), 0u, 0u);
            const u32 holder = word(game, owner + 0x158u);
            func_0896A35C(game, owner, 0u, 0u, 0u, frame.at(0xCu));
            func_0896A9C4(game, holder, 0u, 0u, 0u, frame.at(0xCu));
        }
    }
    func_08A36C3C(game, cursor);
    const u32 head = word(game, frame.at(8u));
    if (head == 0u) gt_core_null_object_check(game);
    func_08A34DA8(game, head, 0x08CA4A14u);
    gt_core_holder_destroy(game, cursor);
    put(game, owner + 0x13Cu, (word(game, owner + 0x13Cu) | 8u) & ~0x10u);
    if (word(game, owner + 0x160u) != 0u) {
        const u32 first = frame.at(0x10u);
        const u32 second = frame.at(0x14u);
        const u32 temporary = frame.at(4u);
        func_08A76AA0(game, first);
        func_08A76AA0(game, second);
        put(game, frame.at(0u), argument_value);
        func_08A76AAC(game, temporary, frame.at(0u));
        if (second != temporary) gt_core_holder_reset(game, second, word(game, frame.at(4u)));
        gt_core_holder_destroy(game, temporary);
        const u32 target = word(game, owner + 0x160u);
        if (target == 0u) gt_core_null_object_check(game);
        call_virtual(game, target, 0xCCu, {target, first, 1u, second});
        gt_core_holder_destroy(game, second);
        gt_core_holder_destroy(game, first);
    }
    const u32 state = func_089AA910(game, argument_value);
    put(game, owner + 0x13Cu, with_bit_field(word(game, owner + 0x13Cu), state, 2u, 1u));
    func_089AF5E8(game, argument_value, 0u);
    func_089AB114(game, argument_value, word(game, owner + 0x154u));
    const float moved = float_at(game, owner + 0x120u);
    put_float(game, owner + 0x150u, moved);
}

// If bit 3 of owner's flags at +0x13C is set, sets bit 4 and calls 0x0899FD68, returning 2; otherwise returns 0.
GT_FUNCTION(0x089A0120u, func_089A0120, Word, (Game &game, u32 owner, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 flags = word(game, owner + 0x13Cu);
    u32 result = 0u;
    if ((flags & 8u) != 0u) {
        put(game, owner + 0x13Cu, flags | 0x10u);
        func_0899FD68(game, owner, a1);
        result = 2u;
    }
    return result;
}

// Tail-calls 0x089A07B0 with the constants (1, 0xFFFF).
GT_FUNCTION(0x089A0974u, func_089A0974, Word, (Game &game)) {
    return func_089A07B0(game, 1u, 0xFFFFu);
}

// Returns the float at table (at object+0xA8) + index * 40 + 0x20.
GT_FUNCTION(0x089A0B98u, func_089A0B98, Float, (Game &game, u32 object, u32 index)) {
    const u32 table = word(game, object + 0xA8u);
    return float_at(game, table + index * 40u + 0x20u);
}

// Returns the float at table (at object+0xA8) + index * 40 + 0x24.
GT_FUNCTION(0x089A0BB4u, func_089A0BB4, Float, (Game &game, u32 object, u32 index)) {
    const u32 table = word(game, object + 0xA8u);
    return float_at(game, table + index * 40u + 0x24u);
}

// If the record from 0x08BF4B68() has its word at +0x14 set, returns it; otherwise tail-calls 0x089D7D14(self).
GT_FUNCTION(0x089A1584u, func_089A1584, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 answer = func_08BF4B68(game);
        if (word(game, answer + 0x14u) != 0u) return answer;
    }
    return func_089D7D14(game, self);
}

// Calls 0x08BF4BE8(self); if its word at +0x14 is set returns it, otherwise tail-calls 0x089D8EB8(self).
GT_FUNCTION(0x089A1628u, func_089A1628, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 record;
    {
        Frame frame(game, 0x10u);
        record = func_08BF4BE8(game);
    }
    result = record;
    if (word(game, record + 0x14u) == 0u) return func_089D8EB8(game, self);
    return result;
}

} // namespace gt::game
