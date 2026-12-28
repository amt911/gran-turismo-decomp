// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void fill_block(Runtime &rt, const GuestFrame &frame, u32 data, u32 copy_at) {
    const u32 lo = word(rt, data);
    const u32 hi = word(rt, data + 4u);
    for (u32 offset = 0u; offset <= 0x14u; offset += 4u) put(rt, frame.at(offset), 0u);
    put(rt, frame.at(copy_at), lo);
    put(rt, frame.at(copy_at + 4u), hi);
}

} // namespace

// 0x08AC0BF0 (72 B): copies the pair at a1 to sp+0x10, zeroes sp+0..+0xC, calls 0x08AC0AAC(a0, sp, sp+8, a2 & 0xFF).
GT_FUNCTION(0x08AC0BF0u, func_08AC0BF0, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x30u);
    const u32 flag = a2 & 0xFFu;
    fill_block(game, frame, a1, 0x10u);
    return func_08AC0AAC(game, a0, frame.at(0u), frame.at(8u), flag);
}

// 0x08AC0C70 (72 B): copies the pair at a2 to sp+0x10, calls 0x08AC0A14(a0, a1, sp, sp+8, a3 & 0xFF).
GT_FUNCTION(0x08AC0C70u, func_08AC0C70, Word, (Game &game, u32 a0, Ptr<Object_08AC04B4_4> a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 flag = a3 & 0xFFu;
    fill_block(game, frame, a2, 0x10u);
    return func_08AC0A14(game, a0, a1, frame.at(0u), frame.at(8u), flag);
}

// 0x08AC0CB8 (72 B): copies the pair at a1 to sp+8, calls 0x08AC0AAC(a0, sp, sp+8, a2 & 0xFF).
GT_FUNCTION(0x08AC0CB8u, func_08AC0CB8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x30u);
    const u32 flag = a2 & 0xFFu;
    fill_block(game, frame, a1, 0x08u);
    return func_08AC0AAC(game, a0, frame.at(0u), frame.at(8u), flag);
}

// 0x08AC0D38 (72 B): copies the pair at a2 to sp+8, calls 0x08AC0A14(a0, a1, sp, sp+8, a3 & 0xFF).
GT_FUNCTION(0x08AC0D38u, func_08AC0D38, Word, (Game &game, u32 a0, Ptr<Object_08AC04B4_4> a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 flag = a3 & 0xFFu;
    fill_block(game, frame, a2, 0x08u);
    return func_08AC0A14(game, a0, a1, frame.at(0u), frame.at(8u), flag);
}

// 0x08AC119C (72 B): copies the pair at a2 to sp+0x10, calls 0x08AC1060(a0, a1, sp, sp+8, a3 & 0xFF).
GT_FUNCTION(0x08AC119Cu, func_08AC119C, Word, (Game &game, Ptr<Object_08AC0248_1> a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 flag = a3 & 0xFFu;
    fill_block(game, frame, a2, 0x10u);
    return func_08AC1060(game, a0, a1, frame.at(0u), frame.at(8u), flag);
}

} // namespace gt::game
