// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool release_string(Game &game, u32 text, u32 empty, u32 free_function, u32 scratch) {
    const u32 block = text - 0xCu;
    if (block == empty) return false;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
        call_address(game, free_function, {block, scratch});
    return true;
}

} // namespace

// 0x08C2DF68 (a1, a2 = pointers to objects): v0 = 1 when the name of the first sorts before the name of the second.
GT_FUNCTION(0x08C2DF68u, func_08C2DF68, Word, (Game &game, u32, u32 a1, u32 second_holder)) {
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    Frame frame(game, 0x40u);
    u32 object = word(game, a1);
    if (object == 0u) gt_core_null_object_check(game);
    u32 target = word(game, word(game, object) + 0xCu);
    call_pointer(game, target, {frame.at(8u), object});
    object = word(game, second_holder);
    if (object == 0u) gt_core_null_object_check(game);
    target = word(game, word(game, object) + 0xCu);
    call_pointer(game, target, {frame.at(4u), object});
    u32 first_text = word(game, frame.at(8u));
    const u32 second_text = word(game, frame.at(4u));
    const u32 first_length = word(game, first_text - 0xCu);
    put(game, frame.at(0xCu), first_length);
    const u32 second_block = second_text - 0xCu;
    const u32 second_length = word(game, second_text - 0xCu);
    const u32 shorter = second_length < first_length ? frame.at(0x10u) : frame.at(0xCu);
    put(game, frame.at(0x10u), second_length);
    u32 difference = first_length - second_length;
    const u32 compared = gt_libc_memcmp(game, first_text, second_text, word(game, shorter));
    if (compared != 0u) difference = compared;
    const u32 result = difference >> 31;
    if (second_block != kEmptyRep) {
        release_string(game, second_text, kEmptyRep, 0x08B8542Cu, frame.at(1u));
        first_text = word(game, frame.at(8u));
    }
    release_string(game, first_text, kEmptyRep, 0x08B8542Cu, frame.at(0u));
    return result;
}

} // namespace gt::game
