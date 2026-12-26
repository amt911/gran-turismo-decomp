// Functions that share the helpers of this file.
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_counted(Game &game, u32 pointer, u32 marker) {
    if (pointer - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, pointer - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, pointer - 0xCu);
}

} // namespace

// 0x089B8F38 (a0 = this, a1 = a list node, a2 = a holder): 0x08A5BA28(node, node) runs and the node's word +0x48, when
// set, goes through 0x089B8BAC(node + 0x48, node); this's word +4 gets its virtual +0x18C(node, holder) while
// 0x08B344EC(0x08CF4C2C) holds a lock, the node is spliced between holder's neighbours (word +0x50 and +0x54: the two ends
// are rewired, this's words +0xC and +0x10 take the node when they are missing, and the node's +0x50/+0x54 take the
// holder's, which are cleared) with 0x089BA6CC(node, this) and 0x089BA6CC(holder, 0) on either side;
// 0x08B34584(0x08CF4C2C) releases the lock, 0x08A7DE18(this's word +4, 0x08A7BCC0(holder)) registers, 0x08A5B970(holder)
// and 0x08A7BDB0(node) run, a local description (0x08B85EB8(&local, 0x08A7BDB0(node), &marker)) is handed to
// word(0x08A7BDB0(node) + 0x108), the local's block is released and this's word +4 gets virtual +0x188(node).
GT_FUNCTION(0x089B8F38u, func_089B8F38, Void, (Game &game, u32 self, u32 node, u32 holder)) {
    Frame frame(game, 0x30u);
    gt_core_object_retain(game, node);
    if (word(game, node + 0x48u) != 0u) func_089B8BAC(game, word(game, node + 0x48u), node);
    const u32 manager = word(game, self + 4u);
    call_pointer(game, word(game, word(game, manager) + 0x18Cu), {manager, holder});
    func_08B344EC(game, 0x08CF4C2Cu);
    const u32 next = word(game, holder + 0x50u);
    const u32 previous = word(game, holder + 0x54u);  // the asm tests this before the stores below
    if (next != 0u) {
        put(game, next + 0x54u, node);
    } else {
        put(game, self + 0xCu, node);
    }
    if (previous != 0u) {
        put(game, previous + 0x50u, node);
    } else {
        put(game, self + 0x10u, node);
    }
    // The asm reloads both holder words after those stores, then stores them into node before the call.
    const u32 holder_previous = word(game, holder + 0x54u);
    const u32 holder_next = word(game, holder + 0x50u);
    put(game, node + 0x54u, holder_previous);
    put(game, node + 0x50u, holder_next);
    func_089BA6CC(game, node, self);
    put(game, holder + 0x50u, 0u);
    put(game, holder + 0x54u, 0u);
    func_089BA6CC(game, holder, 0u);
    func_08B34584(game, 0x08CF4C2Cu);
    const u32 object = word(game, self + 4u);
    const u32 described = func_08A7BCC0(game, holder);
    func_08A7DE18(game, object, described);
    gt_core_object_release(game, holder);
    // The asm loads the function from node's vtable before 0x08A7BDB0 runs (its delay slot), not from the answer.
    const u32 function = word(game, word(game, node) + 0x108u);
    const u32 registry = func_08A7BDB0(game, node);
    func_08B85EB8(game, frame.at(4u), registry, frame.at(1u));
    // `jalr $s0` (9040) does not load v0: the callee starts with v0 = 0x08B85EB8's answer, so this is a plain `call`,
    // not `call_indirect` (which would put the target in v0).
    call_address(game, function, {node, frame.at(4u)});
    release_counted(game, word(game, frame.at(4u)), frame.at(0u));
    const u32 other = word(game, self + 4u);
    call_pointer(game, word(game, word(game, other) + 0x188u), {other, node});
}

} // namespace gt::game
