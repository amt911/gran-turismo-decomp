// Structured rewrites of functions from 08C06104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C06104 {

using namespace gt::game::structured;

namespace {

// The member function stored at function when adjust is even, otherwise the virtual slot at (object + (adjust >> 1))[0] + function.
static u32 member_function_r423(Runtime &rt, u32 receiver, u32 adjust, u32 function) {
    if ((adjust & 1u) == 0u) return function;
    return word(rt, word(rt, receiver) + function);
}
// Releases the temporary string word at `block`: unless block == 0x08D74FD0, calls 0x08B60804(block - 4, -1) and, when that
// returns nothing positive, 0x08B8542C(block - 0xC, base).
static void release_string_r423(Runtime &rt, AllegrexContext &ctx, u32 block, u32 base) {
    if (block == 0x08D74FD0u) return;
    const u32 owner = block - 0xCu;
    if (signed_of(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {owner, base});
}

} // namespace

} // namespace st_08C06104
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C06104;

// Calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1) with (receiver, function), then the member at
// self+0x1C/+0x20 on its answer + (adjust >> 1) with (receiver, adjust), builds a string from the result at sp+4,
// assigns it to `out` and releases the temporary at sp+4. a0 = self, a1 = out, a2 = holder.
GT_FUNCTION(0x08C06104u, func_08C06104, Void, (Game &game, u32 self, u32 output, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    const u32 adjust = word(game, self + 0x18u);
    const u32 function = word(game, self + 0x14u);
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(game, member_function_r423(game, receiver, adjust, function), {receiver, function}).v0;
    const u32 second_adjust = word(game, self + 0x20u);
    const u32 second_function = word(game, self + 0x1Cu);
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    const u32 result = call_pointer(game, member_function_r423(game, second_receiver, second_adjust, second_function), {second_receiver, second_adjust}).v0;
    func_08B88F44(game, frame.at(4u), result);
    func_08BE9EEC(game, frame.at(8u), frame.at(4u));
    if (output != frame.at(8u)) gt_core_holder_reset(game, output, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    release_string_r423(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
}

// Calls the member at self+0x14/+0x18 on object + (adjust >> 1) with (receiver, object, function), then tail-calls the
// member at self+0x24/+0x28 on its answer + (adjust >> 1) with (receiver, extra). a0 = self, a1 = object, a2 = extra.
GT_FUNCTION(0x08C064C8u, func_08C064C8, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    u32 target;
    u32 receiver;
    {
        Frame frame(game, 0x10u);
        const u32 adjust = word(game, self + 0x18u);
        const u32 function = word(game, self + 0x14u);
        const u32 first_receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 callee = member_function_r423(game, first_receiver, adjust, function);
        const u32 answer = call_pointer(game, callee, {first_receiver, object, function}).v0;
        const u32 second_adjust = word(game, self + 0x28u);
        const u32 second_function = word(game, self + 0x24u);
        receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
        if ((second_adjust & 1u) != 0u) {
            target = word(game, word(game, receiver) + second_function);
        } else {
            target = second_function;
        }
    }
    return call_pointer(game, target, {receiver, extra}).v0;
}

// Allocates a 0x14-byte object (0x08B62344) and initialises it (0x08C1A5EC) from the word at a0+0xC and the float at
// a0+0x18; returns the new object.
GT_FUNCTION(0x08C1A760u, func_08C1A760, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, self + 0xCu);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
    const float value = float_at(game, self + 0x18u);
    func_08C1A5EC(game, object, owner, value);
    return object;
}

} // namespace gt::game
