// Structured rewrites of functions from 08A71844 on, in address order (each was a register-style body before; same address, same behaviour).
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

// (object): initialises the object: formats a text (0x08CB0A24), passes it to virtual +0x108, replaces the handle at
// +0x38 and registers the five name/handler pairs and the two-argument pair 0x08CB0A58.
void func_08A71844(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    format_and_send_374(rt, ctx, object, 0x08CB0A24u, frame.at(4u), frame.at(0u));
    replace_handle_374(rt, ctx, object);
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A34u, 0x08A71370u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A3Cu, 0x08A70F80u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A44u, 0x08A7150Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A48u, 0x08A70FD4u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A50u, 0x08A71594u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB0A58u, 0x08A71294u, 0x08A71294u});
}

// (object): same initialisation as 0x08A71844 for another class: formats 0x08CB0AC8, replaces the handle at +0x38,
// registers four name/handler pairs and 0x08B8D51C(object, 0x08CB0AF0, 0x08A724B4, 0).
void func_08A72364(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    format_and_send_374(rt, ctx, object, 0x08CB0AC8u, frame.at(4u), frame.at(0u));
    replace_handle_374(rt, ctx, object);
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AD0u, 0x08A71F70u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AD8u, 0x08A7210Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AE0u, 0x08A71EC8u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AE8u, 0x08A71F1Cu});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CB0AF0u, 0x08A724B4u, 0u});
}

// (source, holder, -, object): reads the s16 at source + 0x14, multiplies it by the object's virtual +0x38 result and
// puts the integer product into `holder` through a scratch (0x08A85B1C + holder_reset), then destroys the scratch.
void func_08A736A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 list = word(rt, object);
    const s32 field = s16_at(rt, source + 0x14u);
    if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0BA8u});
    const u32 value = call_virtual(rt, ctx, list, 0x38u, {list});
    const u32 product = static_cast<u32>(static_cast<s64>(field) * signed_of(value));
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), product});
    if (holder != frame.at(0u)) call(rt, ctx, guest::holder_reset, {holder, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// (result, object): builds the description text of `object` (0x08AAB5DC builder, name, member at +0x14 via virtual +0xC
// or "none", suffix 0x08CB0C5C), stores it through 0x08B88F44 into `result` and releases the temporaries. Returns result.
void func_08A7481C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 builder = frame.at(8u);
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {builder});
    call(rt, ctx, 0x08AABA8Cu, {builder, 0x08CB0C40u});
    const u32 label = call(rt, ctx, 0x08A5D454u, {object});
    const u32 stream = call(rt, ctx, 0x08AABA8Cu, {builder, label});
    call(rt, ctx, 0x08AABA8Cu, {stream, 0x08CB0C50u});
    const u32 member = word(rt, object + 0x14u);
    if (member == 0u) {
        call(rt, ctx, 0x08AABA8Cu, {builder, 0x08CB0C54u});
    } else {
        call_virtual(rt, ctx, member, 0xCu, {holder, member});
        call(rt, ctx, 0x08AAB710u, {builder, holder});
        release_string_374(rt, ctx, word(rt, holder), frame.at(1u));
    }
    call(rt, ctx, 0x08AABA8Cu, {builder, 0x08CB0C5Cu});
    const u32 text = call(rt, ctx, 0x08AAB540u, {builder});
    call(rt, ctx, 0x08B88F44u, {result, text});
    release_string_374(rt, ctx, word(rt, builder), frame.at(0u));
    give(ctx, result);
}

// (self, holder, name, arg): runs 0x08A98220(self, holder, name, arg), sets the vtable to 0x08CD3AE8, builds
// the name string (0x08A7F8E8), copies it and appends the object at word(holder) + 4 (with its strlen) into a third
// string that 0x08A69654 stores at self + 0x14, releases the three strings and calls 0x08A76ABC(self + 0x18, arg).
void func_08A75738(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    const u32 arg = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A98220u, {self, holder, name, arg});
    put(rt, self, 0x08CD3AE8u);
    call(rt, ctx, 0x08A7F8E8u, {frame.at(4u), name, 0u, 0x08CB0D94u});
    call(rt, ctx, 0x08B88F44u, {frame.at(8u), frame.at(4u)});
    call(rt, ctx, 0x08BEED1Cu, {frame.at(8u), 0x08CB0D94u, 2u});
    const u32 object = word(rt, word(rt, holder) + 4u);
    call(rt, ctx, 0x08B88F44u, {frame.at(0xCu), frame.at(8u)});
    const u32 size = call(rt, ctx, guest::strlen, {object});
    call(rt, ctx, 0x08BEED1Cu, {frame.at(0xCu), object, size});
    call(rt, ctx, 0x08A69654u, {self + 0x14u, frame.at(0xCu)});
    release_string_374(rt, ctx, word(rt, frame.at(0xCu)), frame.at(2u));
    release_string_374(rt, ctx, word(rt, frame.at(8u)), frame.at(1u));
    release_string_374(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    call(rt, ctx, 0x08A76ABCu, {self + 0x18u, arg});
}

// (self, arg): zeroes the three words of self, allocates 4 bytes (0x08A5BC20), stores the block at +0, +4 and
// block + 4 at +8, runs the initialisers on frame + 4 and the block (0x08C251D0(block, 1, frame+4, frame)), stores
// word(self) + 4 at +4 and calls 0x08A6A23C(block, arg). Returns that call's result.
void func_08A75B38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {4u, 4u});
    put(rt, self + 8u, block + 4u);
    put(rt, self, block);
    put(rt, self + 4u, block);
    call(rt, ctx, 0x08A696E4u, {frame.at(4u)});
    call(rt, ctx, 0x08C251D0u, {block, 1u, frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(4u)});
    const u32 current = word(rt, self);
    put(rt, self + 4u, current + 4u);
    call(rt, ctx, 0x08A6A23Cu, {current, arg});
}

// (first, second): calls 0x08C252FC when they differ, then returns `first`.
void func_08A75D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (first != second) call(rt, ctx, 0x08C252FCu, {first, second});
    give(ctx, first);
}

// (self, arg): when the object at self + 8 exists, tail-calls its virtual +0x108(owner, arg, strlen(arg)).
// Without one it returns with the registers unchanged.
void func_08A7677C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 8u);
    if (owner == 0u) return;
    const u32 length = call(rt, ctx, guest::strlen, {arg});
    tail_call(ctx, word(rt, word(rt, owner) + 0x108u), {owner, arg, length});
}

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

// (self, a1, a2, a3): dispatches virtual +0x24(self, a1), then tail-calls virtual +0x11C of the result with
// (result, a1, a2, a3).
void func_08A76E94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call_virtual(rt, ctx, self, 0x24u, {self});
    const u32 vtable = word(rt, result);
    const u32 next = word(rt, vtable + 0x11Cu);
    give(ctx, vtable);
    tail_call(ctx, next, {result, arg1, arg2, arg3});
}

// (self, -, a2, arg): returns 1. When a2 == 1, 0x08A76ABC(frame) yields the object at frame + 0 (checked through
// 0x08A5BB7C with 0x08CB0E38 when null), calls its virtual +0xE8(object, arg) and destroys the holder at frame.
void func_08A77BE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 arg = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x08A76ABCu, {frame.at(0u)});
    const u32 owner = word(rt, frame.at(0u));
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0E38u});
    call_virtual(rt, ctx, owner, 0xE8u, {owner, arg});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08A71844
} // namespace gt::game

GT_DECOMP(0x08A71844u, gt::game::st_08A71844::func_08A71844, gt::ReturnKind::Word);
GT_DECOMP(0x08A72364u, gt::game::st_08A71844::func_08A72364, gt::ReturnKind::Word);
GT_DECOMP(0x08A736A8u, gt::game::st_08A71844::func_08A736A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A7481Cu, gt::game::st_08A71844::func_08A7481C, gt::ReturnKind::Word);
GT_DECOMP(0x08A75738u, gt::game::st_08A71844::func_08A75738, gt::ReturnKind::Word);
GT_DECOMP(0x08A75B38u, gt::game::st_08A71844::func_08A75B38, gt::ReturnKind::Word);
GT_DECOMP(0x08A75D88u, gt::game::st_08A71844::func_08A75D88, gt::ReturnKind::Word);
GT_DECOMP(0x08A7677Cu, gt::game::st_08A71844::func_08A7677C, gt::ReturnKind::Word);
GT_DECOMP(0x08A767ECu, gt::game::st_08A71844::func_08A767EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A76E94u, gt::game::st_08A71844::func_08A76E94, gt::ReturnKind::Word);
GT_DECOMP(0x08A77BE4u, gt::game::st_08A71844::func_08A77BE4, gt::ReturnKind::Word);
