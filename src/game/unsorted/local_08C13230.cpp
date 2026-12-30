// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// A tagged callback pair (a0 = the destination, a1 = an object with the pairs at +0x14/+0x18 and +0x1C/+0x20,
// a2 = a base pointer). Each pair is a tagged pointer: a clear low bit calls the pair's own word at +0x14
// (resp. +0x1C) with base + (tag >> 1), a set one calls [word(base + (tag >> 1)) + that word]; the first call also
// gets the pair's own word in a1, the second the first answer. copy_vec4_over_default_2(destination, second answer) runs, the
// word at +0x10 of the second answer is copied to the destination's +0x10, and v0 = the destination (three
// instances: 0x08BF0570, 0x08C08E1C, 0x08C13230).
u32 tagged_pair_call(Game &game, u32 self, u32 holder, u32 base) {
    GT_FRAME(0x10u);
    const u32 first_tag = word(game, holder + 0x18u);
    const u32 first_base = word(game, holder + 0x14u);
    const u32 first_argument = base + static_cast<u32>(static_cast<s32>(first_tag) >> 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(game, word(game, first_argument) + first_base);
    const u32 first = call_pointer(game, first_target, {first_argument, first_base}).v0;
    const u32 second_tag = word(game, holder + 0x20u);
    const u32 second_base = word(game, holder + 0x1Cu);
    const u32 second_argument = first + static_cast<u32>(static_cast<s32>(second_tag) >> 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(game, word(game, second_argument) + second_base);
    const u32 second = call_pointer(game, second_target, {second_argument, first}).v0;
    copy_vec4_over_default_2(game, self, second);
    put(game, self + 0x10u, word(game, second + 0x10u));
    return self;
}

} // namespace

GT_FUNCTION(0x08C13230u, Class_08CD0158_call_tagged_member_pair, Word, (Game &game, Ptr<Object_08C13230> self, Ptr<Object_08C13230_1> holder, u32 base)) {
    return tagged_pair_call(game, self, holder, base);
}

} // namespace gt::game
