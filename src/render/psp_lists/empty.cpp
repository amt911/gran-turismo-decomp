// Functions that do nothing: what is left of the library's own checks.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/types/08B5.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B56FC8u, func_08B56FC8, Void, (Game &)) {
}

GT_FUNCTION(0x08B56FD0u, func_08B56FD0, Void, (Game &)) {
}

// 0x08B56FD8 (a0 = a 4x4 float matrix, with the rows at +0, +4 ... +0x2C): copies twelve of its floats into a frame
// block with the constant at 0x08CB61C0 and three zeroed words, then calls 0x08B566BC with that block and a1..a3.
GT_FUNCTION(0x08B56FD8u, multiply_transposed_matrix, Word, (Game &game, Ptr<Object_08B56FD8> mat)) {
    GT_FRAME(0x50u);
    const u32 sp = frame.at(0);
    const float m00 = mat->f0;
    const float m2c = mat->m2c;
    const float m10 = mat->m10;
    const float m20 = mat->m20;
    const float m04 = mat->m04;
    const float m14 = mat->m14;
    const float m24 = mat->m24;
    const float m08 = mat->m08;
    const float m18 = mat->m18;
    const float m28 = mat->m28;
    const float m0c = mat->fC;
    const float m1c = mat->m1c;
    const float constant = g_transposed_matrix_constant;
    put_float(game, sp + 0x00u, m00);
    put_float(game, sp + 0x04u, m10);
    put_float(game, sp + 0x08u, m20);
    put(game, sp + 0x0Cu, 0u);
    put_float(game, sp + 0x10u, m04);
    put_float(game, sp + 0x14u, m14);
    put_float(game, sp + 0x18u, m24);
    put(game, sp + 0x1Cu, 0u);
    put_float(game, sp + 0x20u, m08);
    put_float(game, sp + 0x24u, m18);
    put_float(game, sp + 0x28u, m28);
    put(game, sp + 0x2Cu, 0u);
    put_float(game, sp + 0x30u, m0c);
    put_float(game, sp + 0x34u, m1c);
    put_float(game, sp + 0x38u, m2c);
    put_float(game, sp + 0x3Cu, constant);
    return PspLists_multiply_matrix(game, sp);
}

GT_FUNCTION(0x08B5706Cu, func_08B5706C, Void, (Game &)) {
}

GT_FUNCTION(0x08B57074u, func_08B57074, Void, (Game &)) {
}

GT_FUNCTION(0x08B5707Cu, func_08B5707C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B57084u, func_08B57084, Void, (Game &)) {
}

GT_FUNCTION(0x08B5708Cu, func_08B5708C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B57094u, func_08B57094, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B5709Cu, func_08B5709C, Void, (Game &)) {
}

GT_FUNCTION(0x08B570A4u, func_08B570A4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570ACu, func_08B570AC, Void, (Game &)) {
}

GT_FUNCTION(0x08B570B4u, func_08B570B4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570BCu, func_08B570BC, Void, (Game &)) {
}

GT_FUNCTION(0x08B570C4u, func_08B570C4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570CCu, func_08B570CC, Void, (Game &)) {
}

GT_FUNCTION(0x08B570D4u, func_08B570D4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570DCu, func_08B570DC, Void, (Game &)) {
}

GT_FUNCTION(0x08B570E4u, func_08B570E4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570ECu, func_08B570EC, Void, (Game &)) {
}

GT_FUNCTION(0x08B570F4u, func_08B570F4, Void, (Game &)) {
}

GT_FUNCTION(0x08B570FCu, func_08B570FC, Void, (Game &)) {
}

GT_FUNCTION(0x08B57104u, func_08B57104, Void, (Game &)) {
}

GT_FUNCTION(0x08B5710Cu, func_08B5710C, Void, (Game &)) {
}

GT_FUNCTION(0x08B57114u, func_08B57114, Void, (Game &)) {
}

} // namespace gt::game
