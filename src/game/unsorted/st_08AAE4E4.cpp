// Structured rewrites of functions from 08AAE4E4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Fills the 0x40-byte structure at sp+0 with three temporaries (strings at sp+8 and sp+0xC, value a2 in the third): the
// pair from 0x08C35350(self+0x24, string) is stored at sp+0x14 (high) and sp+0 / sp+0x10 (low), its low byte at sp+4.
void func_08AAE678(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 first = frame.at(0x8u);
    const u32 second = frame.at(0xCu);
    call(rt, ctx, 0x08A6972Cu, {first});
    call(rt, ctx, 0x08AAE214u, {second, third});
    call_full(rt, ctx, 0x08C35350u, {self + 0x24u, first});
    const u32 low = given(ctx);
    const u32 high = given_high(ctx);
    put(rt, frame.at(0x14u), high);
    put(rt, frame.at(0x0u), low);
    put8(rt, frame.at(0x4u), u8_at(rt, frame.at(0x14u)));
    put(rt, frame.at(0x10u), low);
    call(rt, ctx, guest::holder_destroy, {second});
    call(rt, ctx, 0x08A69D68u, {first});
}

// Copies the holder `object` (a0) into `argument` (a1): copies the object under the name 0x08CF6ED8, and unless the
// value at +0x14 is kind 7, builds a 0x14-byte object (class word 0x08CD5E30) with the value at +0xC and 0 at +0x10,
// resets `object` with it, and destroys the temporaries. Returns `object`.
void func_08AAE700(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 copy = frame.at(0x8u);
    const u32 temporary = frame.at(0xCu);
    call(rt, ctx, guest::holder_copy_2, {object, 0x08CF6ED8u});
    if (word(rt, source + 0x14u) != 0x7u) {
        put(rt, frame.at(0x4u), source);
        call(rt, ctx, 0x08AAE20Cu, {copy, frame.at(0x4u)});
        const u32 node = call(rt, ctx, 0x08A5BC20u, {0x14u, 4u});
        call(rt, ctx, 0x08A5B828u, {node});
        put(rt, node, 0x08CD5E30u);
        call(rt, ctx, 0x08AAE214u, {node + 0xCu, copy});
        put8(rt, node + 0x10u, 0u);
        put(rt, frame.at(0x0u), node);
        call(rt, ctx, guest::holder_copy_2, {temporary, frame.at(0x0u)});
        if (object != temporary) call(rt, ctx, guest::holder_reset, {object, word(rt, temporary)});
        call(rt, ctx, guest::holder_destroy, {temporary});
        call(rt, ctx, guest::holder_destroy, {copy});
    }
    give(ctx, object);
}

// Formats `described` (a1) into the text `output` (a0): opens a message at sp+4 (0x08AAB5DC), writes into it (handle
// 0x08AABA8C) its virtual +0x24 result as text (0x08A7BDB0), the literal 0x08CB3A48, its +0x14 as a string
// (0x08AAB710), the literal 0x08CB3A58, its +0x18 as a number (0x08AAB8F0) and 0x08CB3A5C; assembles the text
// (0x08AAB540), hands it to 0x08B88F44(output, text), releases the message's block and returns `output`.
void func_08AAF720(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 described = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 message = frame.at(0x4u);
    call(rt, ctx, 0x08AAB5DCu, {message});
    const u32 handle = call(rt, ctx, 0x08AABA8Cu, {message, 0x08CB3A44u});
    const u32 member = call_virtual(rt, ctx, described, 0x24u, {described});
    const u32 text = call(rt, ctx, 0x08A7BDB0u, {member});
    const u32 second = call(rt, ctx, 0x08AABA8Cu, {handle, text});
    const u32 third = call(rt, ctx, 0x08AABA8Cu, {second, 0x08CB3A48u});
    const u32 fourth = call(rt, ctx, 0x08AAB710u, {third, described + 0x14u});
    const u32 fifth = call(rt, ctx, 0x08AABA8Cu, {fourth, 0x08CB3A58u});
    const u32 sixth = call(rt, ctx, 0x08AAB8F0u, {fifth, word(rt, described + 0x18u)});
    call(rt, ctx, 0x08AABA8Cu, {sixth, 0x08CB3A5Cu});
    const u32 assembled = call(rt, ctx, 0x08AAB540u, {message});
    call(rt, ctx, 0x08B88F44u, {output, assembled});
    drop_block_384(rt, ctx, message, frame.at(0x0u));
    give(ctx, output);
}

// Converts the signed halfword at a0+0x14 to a soft double (0x08B71CE0) and, when it is negative, multiplies it by 7.5
// (0x08B71328 with the double 7.5 = 0x40F00000_00000000). Returns the 64-bit result.
void func_08AAFD80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 index = s16_at(rt, self + 0x14u);
    GuestFrame frame(ctx, 0x10u);
    call_full(rt, ctx, 0x08B71CE0u, {static_cast<u32>(index)});
    const u32 low = given(ctx);
    const u32 high = given_high(ctx);
    give_pair(ctx, low, high);  // a call that never writes v0/v1 hands back the double
    if (index < 0) call_full(rt, ctx, 0x08B71328u, {low, high, 0u, 0x40F00000u});
}

// Sets the holder `target` (a1) to a bool object (0x08A97A6C) holding whether the halfword at self+0x14 is zero, then
// destroys the temporary slot.
void func_08AB0B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, guest::new_bool_object, {slot, u16_at(rt, self + 0x14u) < 1u ? 1u : 0u});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Sets the holder `target` (a1) to an integer object (0x08A85B1C) holding minus the halfword at self+0x14, then
// destroys the temporary slot.
void func_08AB0B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, guest::new_integer_object, {slot, 0u - u16_at(rt, self + 0x14u)});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Increments the 16-bit counter at self+0x14, stores the old value in an integer object in `target` (a1) and destroys
// the temporary slot.
void func_08AB0CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = u16_at(rt, self + 0x14u);
    put16(rt, self + 0x14u, old + 1u);
    call(rt, ctx, guest::new_integer_object, {slot, old});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Decrements the 16-bit counter at self+0x14, stores the old value in an integer object in `target` (a1) and destroys
// the temporary slot.
void func_08AB0D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = u16_at(rt, self + 0x14u);
    put16(rt, self + 0x14u, old - 1u);
    call(rt, ctx, guest::new_integer_object, {slot, old});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Converts the signed byte at a0+0x14 to a soft double (0x08B71CE0) and, when it is negative, multiplies it by 3.75
// (0x08B71328 with the double 3.75 = 0x40700000_00000000). Returns the 64-bit result.
void func_08AB1504(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 index = s8_at(rt, self + 0x14u);
    GuestFrame frame(ctx, 0x10u);
    call_full(rt, ctx, 0x08B71CE0u, {static_cast<u32>(index)});
    const u32 low = given(ctx);
    const u32 high = given_high(ctx);
    give_pair(ctx, low, high);  // a call that never writes v0/v1 hands back the double
    if (index < 0) call_full(rt, ctx, 0x08B71328u, {low, high, 0u, 0x40700000u});
}

} // namespace st_08AAE4E4
} // namespace gt::game

GT_DECOMP(0x08AAE678u, gt::game::st_08AAE4E4::func_08AAE678, gt::ReturnKind::Word);
GT_DECOMP(0x08AAE700u, gt::game::st_08AAE4E4::func_08AAE700, gt::ReturnKind::Word);
GT_DECOMP(0x08AAF720u, gt::game::st_08AAE4E4::func_08AAF720, gt::ReturnKind::Word);
GT_DECOMP(0x08AAFD80u, gt::game::st_08AAE4E4::func_08AAFD80, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08AB0B34u, gt::game::st_08AAE4E4::func_08AB0B34, gt::ReturnKind::Word);
GT_DECOMP(0x08AB0B7Cu, gt::game::st_08AAE4E4::func_08AB0B7C, gt::ReturnKind::Word);
GT_DECOMP(0x08AB0CBCu, gt::game::st_08AAE4E4::func_08AB0CBC, gt::ReturnKind::Word);
GT_DECOMP(0x08AB0D10u, gt::game::st_08AAE4E4::func_08AB0D10, gt::ReturnKind::Word);
GT_DECOMP(0x08AB1504u, gt::game::st_08AAE4E4::func_08AB1504, gt::ReturnKind::DoubleWord);
