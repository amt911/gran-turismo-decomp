// Structured rewrites of functions from 08985DD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call 0x089EC820 with the caller's second argument moved to a2 and a1 = 0x08CA38E0 (a0 is kept).
GT_FUNCTION(0x08985DD4u, func_08985DD4, Word, (Game &game, u32 first, u32 second, u32, u32, u32, u32, u32, u32)) {
    return func_089EC820(game, first, 0x08CA38E0u, second);
}

// Tail call 0x089890C8 with (1, 0xFFFF).
GT_FUNCTION(0x08989258u, func_08989258, Word, (Game &game)) {
    return func_089890C8(game, 1u, 0xFFFFu);
}

// Tail call 0x08989B34 with the word at 0x08CF42F4; v0 holds 0x08CF0000 at entry.
GT_FUNCTION(0x0898A0C0u, func_0898A0C0, Word, (Game &game)) {
    return func_08989B34(game, word(game, 0x08CF42F4u));
}

// Tail call 0x0898DABC with (1, 0xFFFF).
GT_FUNCTION(0x0898DB4Cu, func_0898DB4C, Word, (Game &game)) {
    return func_0898DABC(game, 1u, 0xFFFFu);
}

// Tail call 0x08990190 with the word at 0x08CF4370; v0 holds 0x08CF0000 at entry.
GT_FUNCTION(0x089905C0u, func_089905C0, Word, (Game &game)) {
    return func_08990190(game, word(game, 0x08CF4370u));
}

// (self): constructor; calls 0x08994FD4(self), installs the vtables and fills the fields, including an array of 0x80
// pointers to 0x08D74FD0 + 0xC at +0x228, then sets bit 0x40000 in the flags at +0xE0 (v1 = flags, v0 = 1).
GT_FUNCTION(0x08990FFCu, func_08990FFC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08994FD4(game, self);
    put(game, self, 0x08CCC840u);
    put(game, self + 0x38u, 0x08CCCA9Cu);
    func_08A399C0(game, self + 0x12Cu, 0x08CF6ED8u);
    const u32 sub = self + 0x130u;
    func_08984824(game, sub);
    put(game, self + 0x220u, 0u);
    put(game, self + 0x224u, 0u);
    for (u32 index = 0u; index != 0x80u; ++index) put(game, self + 0x228u + index * 4u, 0x08D74FDCu);
    put(game, self + 0x4A8u, 0u);
    put(game, self + 0x4ACu, 0u);
    put(game, self + 0x4B0u, 0u);
    put(game, self + 0x4B4u, 1u);
    put(game, self + 0x4B8u, 0u);
    put(game, self + 0x4BCu, 0u);
    put8(game, self + 0x4C0u, 0u);
    put8(game, sub + 0xC4u, 1u);
    put8(game, sub + 0x38u, 0u);
    put(game, sub + 0x3Cu, 0u);
    put8(game, sub + 0x36u, 1u);
    put(game, self + 0x120u, 1u);
    const u32 flags = word(game, self + 0xE0u) | 0x40000u;
    put(game, self + 0xE0u, flags);
}

// Tail call 0x089916E8 with (1, 0xFFFF).
GT_FUNCTION(0x08991738u, func_08991738, Word, (Game &game)) {
    return func_089916E8(game, 1u, 0xFFFFu);
}

// Tail call 0x08991794 with the word at 0x08CF4390; v0 holds 0x08CF0000 at entry.
GT_FUNCTION(0x0899185Cu, func_0899185C, Word, (Game &game)) {
    return func_08991794(game, word(game, 0x08CF4390u));
}

} // namespace gt::game
