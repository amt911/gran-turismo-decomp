// Functions that share the helpers of this file.
#include "gt/globals/08D6C.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/commands.hpp"

namespace gt::game {

using namespace structured;
using render::Command;

namespace {

u32 append_two(Runtime &rt, u32 first, u32 second) {
    const u32 list = word(rt, hot::kGuListPointer);
    put(rt, list, first);
    put(rt, list + 4u, second);
    put(rt, hot::kGuListPointer, list + 8u);
    return list + 8u;
}

void set_flags(Runtime &rt, u32 bits) {
    put(rt, hot::kGuFlags, word(rt, hot::kGuFlags) | bits);
}

} // namespace

// func_08B550A8(x) -> the new list pointer: appends 0x10000000 | (x >> 24) << 16 and 0x0A000000 | x & 0xFFFFFF.
GT_FUNCTION(0x08B550A8u, func_08B550A8, Void, (Game &game, u32 x)) {
    (void)(append_two(game, render::base_of(x), render::command(Command::Call, x)));
}

GT_FUNCTION(0x08B55EF4u, func_08B55EF4, Void, (Game &game, float f0, float f1, float f2, float f3, float f4, float f5)) {
    set_flags(game, 2u);
    func_08B55EC0(game, hot::kGuCommandBlock, f0, f1, f2, f3, f4, f5);
}

GT_FUNCTION(0x08B55FB0u, func_08B55FB0, Word, (Game &game, float f0)) {
    set_flags(game, 2u);
    return func_08B55F14(game, hot::kGuCommandBlock, f0);
}

GT_FUNCTION(0x08B56128u, func_08B56128, Word, (Game &game, float f0)) {
    set_flags(game, 2u);
    return func_08B5608C(game, hot::kGuCommandBlock, f0);
}

GT_FUNCTION(0x08B562E0u, func_08B562E0, Void, (Game &game, float f0, float f1, float f2)) {
    set_flags(game, 2u);
    func_08B56270(game, hot::kGuCommandBlock, f0, f1, f2);
}

GT_FUNCTION(0x08B56364u, func_08B56364, Word, (Game &game, float f0, float f1, float f2)) {
    set_flags(game, 2u);
    return func_08B56300(game, hot::kGuCommandBlock, f0, f1, f2);
}

GT_FUNCTION(0x08B56510u, func_08B56510, Void, (Game &game)) {
    set_flags(game, 2u);
    func_08B564C8(game, hot::kGuCommandBlock);
}

// func_08B566BC(x): bit 1 of the flags, then func_08B56674(block, x).
GT_FUNCTION(0x08B566BCu, func_08B566BC, Word, (Game &game, u32 a0)) {
    set_flags(game, 2u);
    return func_08B56674(game, hot::kGuCommandBlock, a0);
}

// The same with bit 1 of the flags set first.
GT_FUNCTION(0x08B56940u, func_08B56940, Word, (Game &game)) {
    set_flags(game, 2u);
    return func_08B56900(game, hot::kGuCommandBlock);
}

// func_08B57154(i): byte 1 at 0x08D6CE0C + i * 40 - 3601; bit 10 of the flags.
GT_FUNCTION(0x08B57154u, func_08B57154, Void, (Game &game, u32 a0)) {
    put8(game, data_08D6CE0C + a0 * 40u - 3601u, 1u);
    set_flags(game, 1024u);
}

} // namespace gt::game
