// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08C2.hpp"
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
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
        call_address(game, free_function, {block, scratch});
    return true;
}

} // namespace

// 0x08C2DF68 (left_holder, a2 = pointers to objects): v0 = 1 when the name of the first sorts before the name of the second.
GT_FUNCTION(0x08C2DF68u, Class_08CD4890_is_name_less, Word, (Game &game, Ptr<u32>, Ptr<Object_08C2DF68_1> left_holder, Ptr<Object_08C2DF68_2> second_holder)) {
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    u32 object = left_holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    u32 target = Ptr<Object_08C2DF68_object>(object)->f0->fC;
    call_pointer(game, target, {address_of(local_8), object});
    object = second_holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    target = Ptr<Object_08C2DF68_object_v2>(object)->f0->fC;
    call_pointer(game, target, {address_of(local_4), object});
    Ptr<Object_08838DA8_1> first_text = local_8;
    const Ptr<Object_08838DA8_1> second_text = local_4;
    const u32 first_length = word(game, first_text - 0xCu);
    put(game, frame.at(0xCu), first_length);
    const u32 second_block = second_text - 0xCu;
    const u32 second_length = word(game, second_text - 0xCu);
    const Ptr<Object_08C2DF68_shorter> shorter = second_length < first_length ? frame.at(0x10u) : frame.at(0xCu);
    put(game, frame.at(0x10u), second_length);
    u32 difference = first_length - second_length;
    const u32 compared = gt_libc_memcmp(game, first_text, second_text, shorter->f0);
    if (compared != 0u) difference = compared;
    const u32 result = difference >> 31;
    if (second_block != kEmptyRep) {
        release_string(game, second_text, kEmptyRep, 0x08B8542Cu, frame.at(1u));
        first_text = local_8;
    }
    release_string(game, first_text, kEmptyRep, 0x08B8542Cu, frame.at(0u));
    return result;
}

} // namespace gt::game
