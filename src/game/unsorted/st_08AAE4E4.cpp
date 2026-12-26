// Structured rewrites of functions from 08AAE4E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAE4E4 {

using namespace gt::game::structured;

namespace {

// Calls the member function at slot `slot` of `object`: v0 and v1 start as the function and its table, so a callee that
// never writes them hands them back; a1 is passed on as given.
static GuestResult call_slot_384(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 second_argument) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    give_pair(ctx, target, table);
    return call_full(rt, ctx, target, {object, second_argument});
}

// Drops one reference to the shared text whose characters pointer is at `text`: nothing for the shared empty string
// (block 0x08D74FD0); otherwise the count at characters-4 down, and when it reaches zero the block's destroy with `flag`.
static void release_text_384(Runtime &rt, AllegrexContext &ctx, u32 text, u32 flag) {
    const u32 characters = word(rt, text);
    const u32 block = characters - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {block, flag});
}

// Drops one reference to the shared block of a string temporary at `text`, leaving v0 = the block.
static void drop_block_384(Runtime &rt, AllegrexContext &ctx, u32 text, u32 flag) {
    const u32 block = word(rt, text);
    give(ctx, block);
    release_text_384(rt, ctx, text, flag);
}

} // namespace

} // namespace st_08AAE4E4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AAE4E4;

// Copies the holder `object` (a0) into `argument` (a1): copies the object under the name 0x08CF6ED8, and unless the
// value at +0x14 is kind 7, builds a 0x14-byte object (class word 0x08CD5E30) with the value at +0xC and 0 at +0x10,
// resets `object` with it, and destroys the temporaries. Returns `object`.
GT_FUNCTION(0x08AAE700u, func_08AAE700, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 copy = frame.at(0x8u);
    const u32 temporary = frame.at(0xCu);
    gt_core_holder_copy_2(game, object, 0x08CF6ED8u);
    if (word(game, source + 0x14u) != 0x7u) {
        put(game, frame.at(0x4u), source);
        func_08AAE20C(game, copy, frame.at(0x4u));
        const u32 node = func_08A5BC20(game, 0x14u, 4u);
        func_08A5B828(game, node);
        put(game, node, 0x08CD5E30u);
        func_08AAE214(game, node + 0xCu, copy);
        put8(game, node + 0x10u, 0u);
        put(game, frame.at(0x0u), node);
        gt_core_holder_copy_2(game, temporary, frame.at(0x0u));
        if (object != temporary) gt_core_holder_reset(game, object, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
        gt_core_holder_destroy(game, copy);
    }
    return object;
}

// Formats `described` (a1) into the text `output` (a0): opens a message at sp+4 (0x08AAB5DC), writes into it (handle
// 0x08AABA8C) its virtual +0x24 result as text (0x08A7BDB0), the literal 0x08CB3A48, its +0x14 as a string
// (0x08AAB710), the literal 0x08CB3A58, its +0x18 as a number (0x08AAB8F0) and 0x08CB3A5C; assembles the text
// (0x08AAB540), hands it to 0x08B88F44(output, text), releases the message's block and returns `output`.
GT_FUNCTION(0x08AAF720u, func_08AAF720, Word, (Game &game, u32 output, u32 described)) {
    Frame frame(game, 0x30u);
    const u32 message = frame.at(0x4u);
    func_08AAB5DC(game, message);
    const u32 handle = func_08AABA8C(game, message, 0x08CB3A44u);
    const u32 member = call_virtual(game, described, 0x24u, {described}).v0;
    const u32 text = func_08A7BDB0(game, member);
    const u32 second = func_08AABA8C(game, handle, text);
    const u32 third = func_08AABA8C(game, second, 0x08CB3A48u);
    const u32 fourth = func_08AAB710(game, third, described + 0x14u);
    const u32 fifth = func_08AABA8C(game, fourth, 0x08CB3A58u);
    const u32 sixth = func_08AAB8F0(game, fifth, word(game, described + 0x18u));
    func_08AABA8C(game, sixth, 0x08CB3A5Cu);
    const u32 assembled = func_08AAB540(game, message);
    func_08B88F44(game, output, assembled);
    drop_block_384(game.rt, game.ctx, message, frame.at(0x0u));
    return output;
}

// Sets the holder `target` (a1) to a bool object (0x08A97A6C) holding whether the halfword at self+0x14 is zero, then
// destroys the temporary slot.
GT_FUNCTION(0x08AB0B34u, func_08AB0B34, Word, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    adhoc_new_bool_object(game, slot, u16_at(game, self + 0x14u) < 1u ? 1u : 0u);
    if (target != slot) gt_core_holder_reset(game, target, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// Sets the holder `target` (a1) to an integer object (0x08A85B1C) holding minus the halfword at self+0x14, then
// destroys the temporary slot.
GT_FUNCTION(0x08AB0B7Cu, func_08AB0B7C, Word, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    adhoc_new_integer_object(game, slot, 0u - u16_at(game, self + 0x14u));
    if (target != slot) gt_core_holder_reset(game, target, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// Increments the 16-bit counter at self+0x14, stores the old value in an integer object in `target` (a1) and destroys
// the temporary slot.
GT_FUNCTION(0x08AB0CBCu, func_08AB0CBC, Word, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = u16_at(game, self + 0x14u);
    put16(game, self + 0x14u, old + 1u);
    adhoc_new_integer_object(game, slot, old);
    if (target != slot) gt_core_holder_reset(game, target, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// Decrements the 16-bit counter at self+0x14, stores the old value in an integer object in `target` (a1) and destroys
// the temporary slot.
GT_FUNCTION(0x08AB0D10u, func_08AB0D10, Word, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = u16_at(game, self + 0x14u);
    put16(game, self + 0x14u, old - 1u);
    adhoc_new_integer_object(game, slot, old);
    if (target != slot) gt_core_holder_reset(game, target, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

} // namespace gt::game

