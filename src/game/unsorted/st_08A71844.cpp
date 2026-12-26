// Structured rewrites of functions from 08A71844 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A71844 {

using namespace gt::game::structured;

namespace {

// Shared helpers for the 08A71844..08A77BE4 batch.

// Releases the copy-on-write string whose characters are at `characters` (header 0xC bytes before, count at characters - 4)
// and frees it after the last use. The shared empty string 0x08D74FD0 is left alone.
static void release_string_374(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 allocator) {
    const u32 header = characters - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

// Formats a text on the frame and passes it to the object's virtual +0x108, then releases it.
static void format_and_send_374(Runtime &rt, AllegrexContext &ctx, u32 object, u32 format, u32 text, u32 allocator) {
    call(rt, ctx, 0x08B85EB8u, {text, format, allocator + 1u});
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x108u), {object, text});
    release_string_374(rt, ctx, word(rt, text), allocator);
}

// Replaces the handle at object + 0x38 by a new one from 0x08A76A94, retained and stored.
static void replace_handle_374(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 handle = call(rt, ctx, 0x08A76A94u, {});
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);
}

} // namespace

// (object, text, a2-t3 variadic): formats `text` with the variadic arguments (spilled at frame + 0x428, passed as
// frame + 0) into the buffer at frame + 4, prefixed by word(object) << 2 spaces when the flag byte at +4 is set, passes
// the buffer to 0x08A7677C(object, buffer), sets the flag to whether the last formatted byte is a newline and returns
// the end of the formatted text.
void func_08A767EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x440u);
    put(rt, frame.at(0x428u), argument(ctx, 2));
    put(rt, frame.at(0x42Cu), argument(ctx, 3));
    put(rt, frame.at(0x430u), argument(ctx, 4));
    put(rt, frame.at(0x434u), argument(ctx, 5));
    put(rt, frame.at(0x438u), argument(ctx, 6));
    put(rt, frame.at(0x43Cu), argument(ctx, 7));
    put(rt, frame.at(0u), frame.at(0x428u));
    const u32 buffer = frame.at(4u);
    u32 start = buffer;
    if (u8_at(rt, object + 4u) != 0u) {
        const s32 count = signed_of(word(rt, object) << 2);
        if (count > 0) {
            s32 index = 0;
            do {
                put8(rt, buffer + static_cast<u32>(index), 0x20u);
                ++index;
            } while (index < count);
            start = buffer + static_cast<u32>(index);
        }
    }
    call(rt, ctx, guest::vsprintf, {start, text, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A7677Cu, {object, buffer});
    const u32 end = text + call(rt, ctx, guest::strlen, {text});
    put8(rt, object + 4u, s8_at(rt, end - 1u) == 0xA ? 1u : 0u);
    give(ctx, end);
}

} // namespace st_08A71844
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A71844;

// (source, holder, -, object): reads the s16 at source + 0x14, multiplies it by the object's virtual +0x38 result and
// puts the integer product into `holder` through a scratch (0x08A85B1C + holder_reset), then destroys the scratch.
GT_FUNCTION(0x08A736A8u, func_08A736A8, Word, (Game &game, u32 source, u32 holder, u32, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 list = word(game, object);
    const s32 field = s16_at(game, source + 0x14u);
    if (list == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, list, 0x38u, {list}).v0;
    const u32 product = static_cast<u32>(static_cast<s64>(field) * signed_of(value));
    adhoc_new_integer_object(game, frame.at(0u), product);
    if (holder != frame.at(0u)) gt_core_holder_reset(game, holder, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// (result, object): builds the description text of `object` (0x08AAB5DC builder, name, member at +0x14 via virtual +0xC
// or "none", suffix 0x08CB0C5C), stores it through 0x08B88F44 into `result` and releases the temporaries. Returns result.
GT_FUNCTION(0x08A7481Cu, func_08A7481C, Word, (Game &game, u32 result, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 builder = frame.at(8u);
    const u32 holder = frame.at(4u);
    func_08AAB5DC(game, builder);
    func_08AABA8C(game, builder, 0x08CB0C40u);
    const u32 label = func_08A5D454(game, object);
    const u32 stream = func_08AABA8C(game, builder, label);
    func_08AABA8C(game, stream, 0x08CB0C50u);
    const u32 member = word(game, object + 0x14u);
    if (member == 0u) {
        func_08AABA8C(game, builder, 0x08CB0C54u);
    } else {
        call_virtual(game, member, 0xCu, {holder, member});
        func_08AAB710(game, builder, holder);
        release_string_374(game.rt, game.ctx, word(game, holder), frame.at(1u));
    }
    func_08AABA8C(game, builder, 0x08CB0C5Cu);
    const u32 text = func_08AAB540(game, builder);
    func_08B88F44(game, result, text);
    release_string_374(game.rt, game.ctx, word(game, builder), frame.at(0u));
    return result;
}

// (self, holder, name, arg): runs 0x08A98220(self, holder, name, arg), sets the vtable to 0x08CD3AE8, builds
// the name string (0x08A7F8E8), copies it and appends the object at word(holder) + 4 (with its strlen) into a third
// string that 0x08A69654 stores at self + 0x14, releases the three strings and calls 0x08A76ABC(self + 0x18, arg).
GT_FUNCTION(0x08A75738u, func_08A75738, Void, (Game &game, u32 self, u32 holder, u32 name, u32 arg)) {
    Frame frame(game, 0x30u);
    func_08A98220(game, self, holder);
    put(game, self, 0x08CD3AE8u);
    func_08A7F8E8(game, frame.at(4u), name, 0u, 0x08CB0D94u);
    func_08B88F44(game, frame.at(8u), frame.at(4u));
    func_08BEED1C(game, frame.at(8u), 0x08CB0D94u, 2u);
    const u32 object = word(game, word(game, holder) + 4u);
    func_08B88F44(game, frame.at(0xCu), frame.at(8u));
    const u32 size = gt_libc_strlen(game, object);
    func_08BEED1C(game, frame.at(0xCu), object, size);
    func_08A69654(game, self + 0x14u, frame.at(0xCu));
    release_string_374(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(2u));
    release_string_374(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(1u));
    release_string_374(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
    func_08A76ABC(game, self + 0x18u, arg);
}

// (self, arg): zeroes the three words of self, allocates 4 bytes (0x08A5BC20), stores the block at +0, +4 and
// block + 4 at +8, runs the initialisers on frame + 4 and the block (0x08C251D0(block, 1, frame+4, frame)), stores
// word(self) + 4 at +4 and calls 0x08A6A23C(block, arg). Returns that call's result.
GT_FUNCTION(0x08A75B38u, func_08A75B38, Word, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x30u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    const u32 block = func_08A5BC20(game, 4u, 4u);
    put(game, self + 8u, block + 4u);
    put(game, self, block);
    put(game, self + 4u, block);
    func_08A696E4(game, frame.at(4u));
    func_08C251D0(game, block, 1u, frame.at(4u));
    func_08A69D68(game, frame.at(4u));
    const u32 current = word(game, self);
    put(game, self + 4u, current + 4u);
    return func_08A6A23C(game, current, arg);
}

// (first, second): calls 0x08C252FC when they differ, then returns `first`.
GT_FUNCTION(0x08A75D88u, func_08A75D88, Void, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    if (first != second) func_08C252FC(game, first, second);
}

// (self, a1, a2, a3): dispatches virtual +0x24(self, a1), then tail-calls virtual +0x11C of the result with
// (result, a1, a2, a3).
GT_FUNCTION(0x08A76E94u, func_08A76E94, Word, (Game &game, u32 self, u32 arg1, u32 arg2, u32 arg3)) {
    Frame frame(game, 0x10u);
    const u32 result = call_virtual(game, self, 0x24u, {self}).v0;
    const u32 vtable = word(game, result);
    const u32 next = word(game, vtable + 0x11Cu);
    frame.close();
    low_word_before(game, vtable);
    return call_address(game, next, {result, arg1, arg2, arg3}).v0;
}

// (self, -, a2, arg): returns 1. When a2 == 1, 0x08A76ABC(frame) yields the object at frame + 0 (checked through
// 0x08A5BB7C with 0x08CB0E38 when null), calls its virtual +0xE8(object, arg) and destroys the holder at frame.
GT_FUNCTION(0x08A77BE4u, func_08A77BE4, Word, (Game &game, u32, u32 a1, u32 mode, u32 arg)) {
    Frame frame(game, 0x20u);
    if (mode != 1u) return 1u;
    func_08A76ABC(game, frame.at(0u), a1);
    const u32 owner = word(game, frame.at(0u));
    if (owner == 0u) gt_core_null_object_check(game);
    call_virtual(game, owner, 0xE8u, {owner, arg});
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game

GT_DECOMP(0x08A767ECu, gt::game::st_08A71844::func_08A767EC, gt::ReturnKind::Word);
