// Structured rewrites of functions from 08961928 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961928_r339 {

using namespace gt::game::structured;

namespace {

// Raises the control block's count at +0x2C between its lock (0x08B34888) and unlock (0x08B34B24).
static void add_control_reference_r339(Runtime &rt, AllegrexContext &ctx, u32 control) {
    call(rt, ctx, 0x08B34888u, {control});
    put(rt, control + 0x2Cu, word(rt, control + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {control});
}

// Under the lock: a zero count destroys the control block, else the count drops and at zero the pair at +0x34 / +0x38 is
// taken and released after the unlock. `pass_owner` hands `owner` as third argument to the second object's release.
static void drop_control_reference_r339(Runtime &rt, AllegrexContext &ctx, u32 control, bool pass_owner, u32 owner) {
    call(rt, ctx, 0x08B34888u, {control});
    if (word(rt, control + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {control});
        const u32 item = word(rt, control + 0x38u);
        if (item != 0u) {
            call_virtual(rt, ctx, item, 0u, {item, word(rt, control + 0x34u)});
            put(rt, control + 0x38u, 0u);
            put(rt, control + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {control});
        call(rt, ctx, 0x08B64654u, {control});
        return;
    }
    put(rt, control + 0x2Cu, word(rt, control + 0x2Cu) - 1u);
    u32 first = 0u;
    u32 second = 0u;
    if (word(rt, control + 0x2Cu) == 0u) {
        const u32 pending = word(rt, control + 0x34u);
        if (pending != 0u) {
            second = word(rt, control + 0x38u);
            first = pending;
            put(rt, control + 0x34u, 0u);
            put(rt, control + 0x38u, 0u);
        }
        if (u8_at(rt, control + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {control});
    }
    call(rt, ctx, 0x08B34B24u, {control});
    if (first != 0u) call_virtual(rt, ctx, first, 8u, {first});
    if (second == 0u) return;
    if (pass_owner) {
        call_virtual(rt, ctx, second, 0u, {second, first, owner});
    } else {
        call_virtual(rt, ctx, second, 0u, {second, first});
    }
}

} // namespace

} // namespace st_08961928_r339
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08961928_r339;

// Builds a 0x6C-byte node (class 0x08CC68D0) from the four-word record at `source`, wires it into the control block of
// `holder`, registers a 0x14-byte counted wrapper around it, then releases the temporary holders. a0 = source, a1..a3 = three
// words, t0 = holder pointer, t1 = a word, t2 = pair of body and control block.
GT_FUNCTION(0x08961928u, func_08961928, Void, (Game &game, u32 source, u32 arg1, u32 arg2, u32 arg3, u32 holder, u32 arg5, u32 pair)) {
    const u32 body = word(game, pair + 4u);
    const u32 block = word(game, pair);
    Frame frame(game, 0x40u);
    const Saved saved(game.rt, game.ctx, frame, {{30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u},
                                      {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x34u}});
    retain_block(game, body);
    const u32 self = static_cast<u32>(func_08B62344(game, 0x6Cu));
    func_08AC0640(game, self);
    put(game, self + 0x30u, 0x08BE27C4u);
    put(game, self, 0x08CC68D0u);
    put(game, self + 0x38u, block);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x3Cu, body);
    retain_block(game, body);
    put(game, self + 0x40u, word(game, source));
    const u32 second_source = word(game, source + 4u);
    put(game, self + 0x44u, second_source);
    retain_block(game, second_source);
    put(game, self + 0x48u, word(game, source + 8u));
    const u32 fourth_source = word(game, source + 0x0Cu);
    put(game, self + 0x4Cu, fourth_source);
    retain_block(game, fourth_source);
    func_08B93CD8(game, self + 0x50u, arg1, frame.at(0u));
    put(game, self + 0x54u, arg2);
    put(game, self + 0x58u, arg3);
    put(game, self + 0x5Cu, arg5);
    put(game, self + 0x64u, 0u);
    put(game, self + 0x68u, 0u);
    const u32 control = word(game, holder);
    add_control_reference_r339(game.rt, game.ctx, control);
    put(game, frame.at(4u), self);
    add_control_reference_r339(game.rt, game.ctx, control);
    add_control_reference_r339(game.rt, game.ctx, control);
    const u32 wrapper = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, wrapper + 4u, 1u);
    put(game, wrapper + 8u, 1u);
    put(game, wrapper, 0x08CC6910u);
    put(game, wrapper + 0x0Cu, self);
    put(game, wrapper + 0x10u, control);
    add_control_reference_r339(game.rt, game.ctx, control);
    put(game, frame.at(8u), wrapper);
    drop_control_reference_r339(game.rt, game.ctx, control, false, 0u);
    if (word(game, frame.at(8u)) == 0u) call_virtual(game, self, 4u, {self});
    drop_control_reference_r339(game.rt, game.ctx, control, true, self);
    func_08BE0828(game, frame.at(8u), self + 0x20u, self);
    func_08BE27C4(game, word(game, frame.at(4u)));
    release_block(game, word(game, frame.at(8u)));
    drop_control_reference_r339(game.rt, game.ctx, control, false, 0u);
    release_block(game, body);
}

} // namespace gt::game
