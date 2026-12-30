// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Three functions (a0 = an object, a1 = a {word, byte} pair, a2 passed on, a3 sign-extended to a byte): the pair is copied
// into a local at frame + 8 (word at +0, byte at +4) and the target gets (a0, &local, a2, a3). Afterwards the callee's v1
// low byte lands at local - 4 and is read back as the word starting there (the other three bytes are the frame's own
// content, as in the original), s0 keeps v0, and v0 = s0 / v1 = that word.
u64 call_through_pair(Game &game, u32 self, u32 pair_value, u32 third, u32 a3, u32 a4, u32 target) {
    u32 target_result = 0u;
    const u32 fourth = static_cast<u32>(static_cast<s32>(static_cast<s8>((a3) & 0xFFu)));
    GT_FRAME(0x30u);
    const u32 local = frame.at(8u);
    put8(game, frame.at(0xCu), u8_at(game, pair_value + 4u));
    put(game, local, word(game, pair_value));
    const GuestResult result = call_address(game, target, {self, local, third, fourth, a4});
    target_result = result.v0;
    put(game, frame.at(0x14u), result.v1);
    put8(game, frame.at(4u), u8_at(game, frame.at(0x14u)));
    return pair(target_result, word(game, frame.at(4u)));
}

} // namespace

GT_FUNCTION(0x08C67778u, NumPut_do_put_unsigned_long, DoubleWord, (Game &game, Ptr<Object_08C59E90> self, Ptr<Object_08C67778_1> pair_value, u32 third, u32 a3, u32 a4)) {
    return call_through_pair(game, self, pair_value, third, a3, a4, 0x08C67404u);
}

} // namespace gt::game
