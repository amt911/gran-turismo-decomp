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

// Copies the two words at `pair` to offset 0x10 of a zeroed stack block and calls func_08AC0AAC with the block, its offset 8 and the low byte of `flag_word`.
GT_FUNCTION(0x08AC0BF0u, func_08AC0BF0, Word, (Game &game, u32 first, u32 pair, u32 flag_word)) {
    Frame frame(game, 0x30u);
    const u32 flag = flag_word & 0xFFu;
    fill_block(game, frame, pair, 0x10u);
    return func_08AC0AAC(game, first, frame.at(0u), frame.at(8u), flag);
}

// Copies the two words at `pair` to offset 0x10 of a zeroed stack block and calls func_08AC0A14 with the block, its offset 8 and the low byte of `flag_word`.
GT_FUNCTION(0x08AC0C70u, func_08AC0C70, Word, (Game &game, u32 first, Ptr<Object_08AC04B4_4> second, u32 pair, u32 flag_word)) {
    Frame frame(game, 0x30u);
    const u32 flag = flag_word & 0xFFu;
    fill_block(game, frame, pair, 0x10u);
    return func_08AC0A14(game, first, second, frame.at(0u), frame.at(8u), flag);
}

// Copies the two words at `pair` to offset 8 of a zeroed stack block and calls func_08AC0AAC with the block, its offset 8 and the low byte of `flag_word`.
GT_FUNCTION(0x08AC0CB8u, func_08AC0CB8, Word, (Game &game, u32 first, u32 pair, u32 flag_word)) {
    Frame frame(game, 0x30u);
    const u32 flag = flag_word & 0xFFu;
    fill_block(game, frame, pair, 0x08u);
    return func_08AC0AAC(game, first, frame.at(0u), frame.at(8u), flag);
}

// Copies the two words at `pair` to offset 8 of a zeroed stack block and calls func_08AC0A14 with the block, its offset 8 and the low byte of `flag_word`.
GT_FUNCTION(0x08AC0D38u, func_08AC0D38, Word, (Game &game, u32 first, Ptr<Object_08AC04B4_4> second, u32 pair, u32 flag_word)) {
    Frame frame(game, 0x30u);
    const u32 flag = flag_word & 0xFFu;
    fill_block(game, frame, pair, 0x08u);
    return func_08AC0A14(game, first, second, frame.at(0u), frame.at(8u), flag);
}

// Copies the two words at `pair` to offset 0x10 of a zeroed stack block and calls func_08AC1060 with the block, its offset 8 and the low byte of `flag_word`.
GT_FUNCTION(0x08AC119Cu, func_08AC119C, Word, (Game &game, Ptr<Object_08AC0248_1> first, u32 second, u32 pair, u32 flag_word)) {
    Frame frame(game, 0x30u);
    const u32 flag = flag_word & 0xFFu;
    fill_block(game, frame, pair, 0x10u);
    return func_08AC1060(game, first, second, frame.at(0u), frame.at(8u), flag);
}

} // namespace gt::game
