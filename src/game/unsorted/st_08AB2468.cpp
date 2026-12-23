// Structured rewrites of functions from 08AB2468 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB2468 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text` (its header is 0xC bytes before
// it); the shared empty string 0x08D74FD0 is never counted. Leaves v0 = 0x08D74FD0, or the last call's result.
static void release_string_385(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Counts one more use of the object at `self` (byte at +0x14), then stores an integer object holding the old count into the
// holder at `target` through a local slot; v0 is the destructor's result.
void func_08AB2468(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 old = u8_at(rt, self + 0x14u);
    put8(rt, self + 0x14u, old + 1u);
    call(rt, ctx, guest::new_integer_object, {slot, old});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Drops one use of the object at `self` (byte at +0x14), then stores an integer object holding the old count into the holder
// at `target` through a local slot; v0 is the destructor's result.
void func_08AB24BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 old = u8_at(rt, self + 0x14u);
    put8(rt, self + 0x14u, old - 1u);
    call(rt, ctx, guest::new_integer_object, {slot, old});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Callback for the object at `out`: builds a text from a freshly created handle (0x08AB2D80), turns the handle's value
// (0x08AB2BCC) into a byte, converts the record at frame+4 into a text, assigns it to `out`, releases the texts and then
// drops the record's string reference; returns 0x08D74FD0 or 0x08B8542C's result.
void func_08AB3168(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 handle_slot = frame.at(0xCu);
    const u32 record = frame.at(4u);
    const u32 text_slot = frame.at(8u);
    call(rt, ctx, 0x08AB2D80u, {handle_slot});
    const u32 handle = word(rt, handle_slot);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3BA0u});
    const u32 value = call(rt, ctx, 0x08AB2BCCu, {handle});
    put8(rt, frame.at(2u), value);
    call(rt, ctx, guest::holder_destroy, {handle_slot});
    call(rt, ctx, 0x08C00AD4u, {record, frame.at(2u), 1u, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {text_slot, record});
    if (out != text_slot) call(rt, ctx, guest::holder_reset, {out, word(rt, text_slot)});
    call(rt, ctx, guest::holder_destroy, {text_slot});
    release_string_385(rt, ctx, word(rt, record), frame.at(0u));
}

// Sets the vtable 0x08CD5768 on the object at `object` after 0x08A9E820, and stores the three arguments at +0x20, +0x24,
// +0x28 and zero at +0x2C; v0 is 0x08CD5768.
void func_08AB3560(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A9E820u, {object});
    put(rt, object, 0x08CD5768u);
    put(rt, object + 0x20u, arg1);
    put(rt, object + 0x24u, arg2);
    put(rt, object + 0x28u, arg3);
    put(rt, object + 0x2Cu, 0u);
    give(ctx, 0x08CD5768u);
}

// Callback (owner = a0, -, flag = a2): with a non-zero flag it does nothing. Otherwise it reads a handle through
// 0x08AB3FC0 into a frame slot, takes the object's value (0x08AB3DF0), stores it in the holder at `owner`, releases the
// frame slots and ends with the second slot's destructor.
void func_08AB4000(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 flag = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 handle_slot = frame.at(4u);
    if (flag != 0u) return;
    call(rt, ctx, 0x08AB3FC0u, {handle_slot});
    const u32 handle = word(rt, handle_slot);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3D40u});
    const u32 value = call(rt, ctx, 0x08AB3DF0u, {handle});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
    if (owner != frame.at(0u)) call(rt, ctx, guest::holder_reset, {owner, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {handle_slot});
}

// Initialiser for the object at `object`: formats 0x08CB3DA8 into a text, passes it to the object's virtual +0x108,
// releases the text, stores a fresh handle at +0x38 and registers the six callbacks.
void func_08AB4248(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3DA8u, frame.at(1u)});
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x108u), {object, text});
    release_string_385(rt, ctx, word(rt, text), frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08AB4910u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08AB45B4u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB3DB0u, 0x08AB44C0u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F34u, 0x08AB44C0u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB3DB8u, 0x08AB43B4u});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CB3DC0u, 0x08AB4000u, 0u});
}

// Callback (a1, a2 = mode, a3 = holder whose word is the source): v0 is 1. Only mode 1 acts: reads a handle through
// 0x08AB3FC0, calls the source's virtual +0xC into a text slot, runs 0x08AB3DF8(handle, slot), releases the text and the
// handle; v0 is the text release's result (0x08D74FD0 or 0x08B8542C's).
void func_08AB45B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 handle_slot = frame.at(8u);
    const u32 text_slot = frame.at(4u);
    call(rt, ctx, 0x08AB3FC0u, {handle_slot, second});
    const u32 handle = word(rt, handle_slot);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3D40u});
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3D0Cu});
    call_virtual(rt, ctx, source, 0xCu, {text_slot, source});
    call(rt, ctx, 0x08AB3DF8u, {handle, text_slot});
    release_string_385(rt, ctx, word(rt, text_slot), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {handle_slot});
}

// Destructor for the object at `self`: sets the vtable 0x08CD4A58, drops the reference of the record at (+0x24) - 0xC,
// then runs 0x08B1E9F0 on +0x14, 0x08A780B0 on the object and 0x08A5BC54(self, 0x28, 4); v0 is the last call's result.
void func_08AB4698(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD4A58u);
    release_string_385(rt, ctx, word(rt, self + 0x24u), frame.at(0u));
    call(rt, ctx, 0x08B1E9F0u, {self + 0x14u});
    call(rt, ctx, 0x08A780B0u, {self});
    call(rt, ctx, 0x08A5BC54u, {self, 0x28u, 4u});
}

// Builds a 0x28-byte node from the text 0x08C902BC (0x08AB481C fills it), attaches it to `self` with 0x08A76AB4, then
// releases the temporary text; v0 is 0x08D74FD0 or the text release's last call.
void func_08AB4864(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 name_slot = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {name_slot, 0x08C902BCu, frame.at(1u)});
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x28u, 4u});
    call(rt, ctx, 0x08AB481Cu, {node, name_slot});
    put(rt, frame.at(8u), node);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(8u)});
    release_string_385(rt, ctx, word(rt, name_slot), frame.at(0u));
}

// Initialiser for the object at `self`: formats 0x08CB3E70 into a text, passes it to the object's virtual +0x108,
// releases the text, stores a fresh handle at +0x38 and registers the two callbacks.
void func_08AB4EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3E70u, frame.at(1u)});
    call_pointer(rt, ctx, word(rt, word(rt, self) + 0x108u), {self, text});
    release_string_385(rt, ctx, word(rt, text), frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E78u, 0x08AB4E18u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E80u, 0x08AB4CECu});
}

// Destructor for the object at `self`: sets the vtable 0x08CD5798, releases the two reference-counted strings at +0x2C and
// +0x28, then clears the vector at +0x1C and frees its storage before 0x08A5BB5C(self).
void func_08AB5174(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 vector = self + 0x1Cu;
    put(rt, self, 0x08CD5798u);
    give(ctx, 0x08CD5798u);
    release_string_385(rt, ctx, word(rt, self + 0x2Cu), frame.at(2u));
    release_string_385(rt, ctx, word(rt, self + 0x28u), frame.at(1u));
    call(rt, ctx, 0x08C2BF24u, {word(rt, self + 0x1Cu), word(rt, vector + 4u), frame.at(0u)});
    const u32 begin = word(rt, self + 0x1Cu);
    const u32 limit = word(rt, vector + 8u);
    const u32 bytes = static_cast<u32>(static_cast<s32>(limit - begin) >> 2) << 2;
    give(ctx, begin);
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    // else: the asm still leaves a1 = bytes and a2 = 4 for the callee below (it reads a1)
    call(rt, ctx, 0x08A5BB5Cu, {self});
}

} // namespace st_08AB2468
} // namespace gt::game

GT_DECOMP(0x08AB2468u, gt::game::st_08AB2468::func_08AB2468, gt::ReturnKind::Word);
GT_DECOMP(0x08AB24BCu, gt::game::st_08AB2468::func_08AB24BC, gt::ReturnKind::Word);
GT_DECOMP(0x08AB3168u, gt::game::st_08AB2468::func_08AB3168, gt::ReturnKind::Word);
GT_DECOMP(0x08AB3560u, gt::game::st_08AB2468::func_08AB3560, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4000u, gt::game::st_08AB2468::func_08AB4000, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4248u, gt::game::st_08AB2468::func_08AB4248, gt::ReturnKind::Word);
GT_DECOMP(0x08AB45B4u, gt::game::st_08AB2468::func_08AB45B4, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4698u, gt::game::st_08AB2468::func_08AB4698, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4864u, gt::game::st_08AB2468::func_08AB4864, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4EE8u, gt::game::st_08AB2468::func_08AB4EE8, gt::ReturnKind::Word);
GT_DECOMP(0x08AB5174u, gt::game::st_08AB2468::func_08AB5174, gt::ReturnKind::Word);
