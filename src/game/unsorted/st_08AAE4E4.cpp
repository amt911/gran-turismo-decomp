// Structured rewrites of functions from 08AAE4E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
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
    if (block == &g_empty_string_sentinel) return;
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
GT_FUNCTION(0x08AAE700u, Class_08CD55E8_wrap_in_new_object, Word, (Game &game, Ptr<Object_08AAE250> object, Ptr<Object_08AAE700_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, copy, 8u);
    GT_LOCAL(Object_08A5BAB8, temporary, 0xCu);
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(object), &g_empty_holder);
    if (source->f14 != 0x7u) {
        local_4 = source;
        func_08AAE20C(game, &copy, address_of(local_4));
        const Ptr<Object_08AB7190> node = allocate_memory(game, 0x14u, 4u);
        Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(node));
        node->method_table = methods_08CD5E30;
        func_08AAE214(game, address_of(node->fC), &copy);
        put8(game, node + 0x10u, 0u);
        local_0.f0 = node;
        gt_core_holder_copy_2(game, &temporary, &local_0);
        if (object != address_of(temporary)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(object), temporary.core_holder);
        gt_core_holder_destroy(game, &temporary.core_holder);
        gt_core_holder_destroy(game, &copy);
    }
    return object;
}

// Formats `described` (a1) into the text `output` (a0): opens a message at sp+4 (0x08AAB5DC), writes into it (handle
// 0x08AABA8C) its virtual +0x24 result as text (0x08A7BDB0), the literal 0x08CB3A48, its +0x14 as a string
// (0x08AAB710), the literal 0x08CB3A58, its +0x18 as a number (0x08AAB8F0) and 0x08CB3A5C; assembles the text
// (0x08AAB540), hands it to 0x08B88F44(output, text), releases the message's block and returns `output`.
GT_FUNCTION(0x08AAF720u, hVoid_to_string, Word, (Game &game, Ptr<hVoid> output, Ptr<Object_08AAF720_1> described)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, message, 4u);
    func_08AAB5DC(game, &message);
    const u32 handle = append_c_string_3(game, address_of(message), table_void_message_text);
    const u32 member = call_virtual(game, described, 0x24u, {described}).v0;
    const u32 text = func_08A7BDB0(game, member);
    const u32 second = append_c_string_3(game, handle, text);
    const u32 third = append_c_string_3(game, second, text_08CB3A48);
    const u32 fourth = append_text_3(game, third, described + 0x14u);
    const u32 fifth = append_c_string_3(game, fourth, text_08CB3A58);
    const u32 sixth = append_unsigned_int(game, fifth, described->sixth_value);
    append_c_string_3(game, sixth, table_void_sixth_text);
    const Ptr<u32> assembled = func_08AAB540(game, &message);
    String_copy(game, pointer_cast<Object_08B88F44>(output), assembled);
    drop_block_384(game.rt, game.ctx, address_of(message), frame.at(0x0u));
    return output;
}

// Sets the holder `target` (a1) to a bool object (0x08A97A6C) holding whether the halfword at self+0x14 is zero, then
// destroys the temporary slot.
GT_FUNCTION(0x08AB0B34u, is_unsigned_halfword_zero, Word, (Game &game, Ptr<Object_08AB0B34> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_bool_object(game, address_of(slot), self->f14 < 1u ? 1u : 0u);
    if (target != address_of(slot)) gt_core_holder_reset(game, target, slot);
    return gt_core_holder_destroy(game, &slot);
}

// Sets the holder `target` (a1) to an integer object (0x08A85B1C) holding minus the halfword at self+0x14, then
// destroys the temporary slot.
GT_FUNCTION(0x08AB0B7Cu, negate_unsigned_halfword_field, Word, (Game &game, Ptr<Object_08AB0B7C> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), 0u - self->f14);
    if (target != address_of(slot)) gt_core_holder_reset(game, target, slot);
    return gt_core_holder_destroy(game, &slot);
}

// Increments the 16-bit counter at self+0x14, stores the old value in an integer object in `target` (a1) and destroys
// the temporary slot.
GT_FUNCTION(0x08AB0CBCu, post_increment_unsigned_halfword, Word, (Game &game, Ptr<Object_08AB0CBC> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = self->f14;
    self->f14 = old + 1u;
    adhoc_new_integer_object(game, address_of(slot), old);
    if (target != address_of(slot)) gt_core_holder_reset(game, target, slot);
    return gt_core_holder_destroy(game, &slot);
}

// Decrements the 16-bit counter at self+0x14, stores the old value in an integer object in `target` (a1) and destroys
// the temporary slot.
GT_FUNCTION(0x08AB0D10u, post_decrement_unsigned_halfword, Word, (Game &game, Ptr<Object_08AB0D10> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = self->f14;
    self->f14 = old - 1u;
    adhoc_new_integer_object(game, address_of(slot), old);
    if (target != address_of(slot)) gt_core_holder_reset(game, target, slot);
    return gt_core_holder_destroy(game, &slot);
}

} // namespace gt::game

