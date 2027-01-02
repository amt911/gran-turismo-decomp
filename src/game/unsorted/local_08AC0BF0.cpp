// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void fill_block(Game &game, const GuestFrame &frame, u32 data, u32 copy_at) {
    const u32 lo = word(game, data);
    const u32 hi = word(game, data + 4u);
    for (u32 offset = 0u; offset <= 0x14u; offset += 4u) put(game, frame.at(offset), 0u);
    put(game, frame.at(copy_at), lo);
    put(game, frame.at(copy_at + 4u), hi);
}

} // namespace

// Copies the two words at `pair` to offset 0x10 of a zeroed stack block and calls func_08AC0AAC with the block, its offset 8 and the low byte of `flag_word`.
GT_FUNCTION(0x08AC0BF0u, call_with_pair_in_second_tail, Word, (Game &game, u32 first, u32 pair, u32 flag_word)) {
    Frame frame(game, 0x30u);
    const u32 flag = flag_word & 0xFFu;
    fill_block(game, frame, pair, 0x10u);
    return func_08AC0AAC(game, first, frame.at(0u), frame.at(8u), flag);
}

// Copies the two words at `pair` to offset 0x10 of a zeroed stack block and calls submit_global_request with the block, its offset 8 and the low byte of `flag_word`.
GT_FUNCTION(0x08AC0C70u, submit_zeroed_request_with_end_pair, Word, (Game &game, u32 first, Ptr<Object_08AC04B4_4> second, u32 pair, u32 flag_word)) {
    Frame frame(game, 0x30u);
    const u32 flag = flag_word & 0xFFu;
    fill_block(game, frame, pair, 0x10u);
    return submit_global_request(game, first, second, frame.at(0u), frame.at(8u), flag);
}

// Copies the two words at `pair` to offset 8 of a zeroed stack block and calls func_08AC0AAC with the block, its offset 8 and the low byte of `flag_word`.
GT_FUNCTION(0x08AC0CB8u, call_with_pair_in_second_head, Word, (Game &game, u32 first, u32 pair, u32 flag_word)) {
    Frame frame(game, 0x30u);
    const u32 flag = flag_word & 0xFFu;
    fill_block(game, frame, pair, 0x08u);
    return func_08AC0AAC(game, first, frame.at(0u), frame.at(8u), flag);
}

// Copies the two words at `pair` to offset 8 of a zeroed stack block and calls submit_global_request with the block, its offset 8 and the low byte of `flag_word`.
GT_FUNCTION(0x08AC0D38u, submit_zeroed_request_with_start_pair, Word, (Game &game, u32 first, Ptr<Object_08AC04B4_4> second, u32 pair, u32 flag_word)) {
    Frame frame(game, 0x30u);
    const u32 flag = flag_word & 0xFFu;
    fill_block(game, frame, pair, 0x08u);
    return submit_global_request(game, first, second, frame.at(0u), frame.at(8u), flag);
}

// Copies the two words at `pair` to offset 0x10 of a zeroed stack block and calls func_08AC1060 with the block, its offset 8 and the low byte of `flag_word`.
GT_FUNCTION(0x08AC119Cu, forward_with_pair_in_second_tail, Word, (Game &game, Ptr<Object_08AC0248_1> first, u32 second, u32 pair, u32 flag_word)) {
    Frame frame(game, 0x30u);
    const u32 flag = flag_word & 0xFFu;
    fill_block(game, frame, pair, 0x10u);
    return func_08AC1060(game, first, second, frame.at(0u), frame.at(8u), flag);
}

} // namespace gt::game
