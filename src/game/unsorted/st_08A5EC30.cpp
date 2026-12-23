// Structured rewrites of functions from 08A5EC30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A5EC30 {

using namespace gt::game::structured;

// Increments the 64-bit counter at self+0x18/+0x1C, passes the old counter (lo, hi) and the carry to 0x08A5DEE8 into the
// holder slot on the frame, resets the holder `target` to the new value when it is not the frame slot, and destroys the frame slot.
void func_08A5EC30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    const u32 new_low = low + 1u;
    const u32 carry = new_low < low ? 1u : 0u;
    const u32 new_high = carry + high;
    put(rt, self + 0x18u, new_low);
    put(rt, self + 0x1Cu, new_high);
    give_pair(ctx, new_low, new_high);
    call(rt, ctx, guest::new_long_object, {frame.at(0u), carry, low, high});
    if (target != frame.at(0u)) call(rt, ctx, guest::holder_reset, {target, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Converts the word at self+0x14 through 0x08B71CE0 and, when that word is negative, passes the 64-bit result and the
// double 2^31 (0x41F00000:0) to 0x08B71328. Returns the last call's result.
void func_08A5F5A0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, argument(ctx, 0) + 0x14u);
    call(rt, ctx, 0x08B71CE0u, {value});
    const u32 low = given(ctx), high = given_high(ctx);
    if (signed_of(value) >= 0) return;
    call(rt, ctx, 0x08B71328u, {low, high, 0u, 0x41F00000u});
}

// Object initialiser for self: builds the new object through its virtual +0x108, releases the old handle at self+0x38
// (replaced by 0x08A76A94's result) and registers the callbacks on self.
void func_08A61310(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {slot, 0x08CB01F0u, frame.at(1u)});
    call_virtual(rt, ctx, self, 0x108u, {self, slot});
    const u32 value = word(rt, slot);
    const u32 object = value - 0xCu;
    give(ctx, object);
    if (object != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {object, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A60F70u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB01FCu, 0x08A60FB0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0208u, 0x08A614A8u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0210u, 0x08A611C0u});
}

// Callback (a1 = destination, a2 = kind, a3 = value): only kind 1 acts; it builds the value into the frame slot, converts
// it into the holder at frame 0, hands the holder and the slot to 0x08A61444 and destroys both. Returns 1.
void func_08A614A8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 1u);
    if (argument(ctx, 2) != 1u) return;
    const u32 destination = argument(ctx, 1);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(4u);
    call(rt, ctx, 0x08A61C18u, {scratch, value});
    call(rt, ctx, 0x08A60D90u, {frame.at(0u), destination});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB01D8u});
    call(rt, ctx, 0x08A61444u, {object, scratch});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {scratch});
}

// Object initialiser for self: formats 0x08CB033C into a text on the frame, passes it to self's virtual +0x108, releases
// the text, replaces the handle at self+0x38 with 0x08A76A94's result and registers the callbacks on self.
void func_08A62010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB033Cu, frame.at(1u)});
    call_virtual(rt, ctx, self, 0x108u, {self, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, header);
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A62B08u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x08A64340u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F34u, 0x08A64198u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CB0344u, 0x08A61E58u, 0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0350u, 0x08A64198u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0358u, 0x08A642C8u});
}

// Constructor of self: vtable 0x08CCB980, zeroed fields, sub-objects built at +0x20, +0x24, +0x3C, +0x4C and +0x54 and
// the byte at +0x58 copied from 0x08CFF20C; ends with a tail call 0x08C22DDC(self+0x24, 0xA).
void func_08A629FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 sub = self + 0x24u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76ACCu);
        put(rt, self, 0x08CCB980u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x1Cu, 0u);
        call(rt, ctx, 0x08A5CB28u);
        put(rt, self + 0x20u, given(ctx));
        put(rt, sub + 4u, 0u);
        put(rt, sub + 8u, 0u);
        put(rt, sub, 0u);
        put(rt, self + 0x30u, 0u);
        put(rt, self + 0x34u, 0u);
        put(rt, self + 0x38u, 0u);
        call(rt, ctx, 0x08A72818u, {0u, 0u, 0u, 1u});
        put(rt, self + 0x3Cu, given(ctx));
        put(rt, self + 0x40u, 0u);
        put(rt, self + 0x44u, 0u);
        put(rt, self + 0x48u, 0u);
        call(rt, ctx, 0x08A76AA0u, {self + 0x4Cu});
        put(rt, self + 0x50u, 0u);
        call(rt, ctx, guest::holder_copy_2, {self + 0x54u, 0x08CF6ED8u});
        give_pair(ctx, 0x08D00000u, u8_at(rt, 0x08CFF20Cu));
        put8(rt, self + 0x58u, given_high(ctx));
    }
    tail_call(ctx, 0x08C22DDCu, {sub, 0xAu});
}

// Takes over the ring slot at this[0x20]: retains its old content, releases this[0x1C], stores the old content and puts
// this in the slot; then while limit < (this[0x28] - this[0x24]) / 4 calls 0x08A63C5C(this, limit) into this[0x50]
// (answer 2 ends the loop and is returned). Otherwise returns this[0x50]. Finally restores the slot and releases and
// clears this[0x1C].
void func_08A63F1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 limit = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = word(rt, self + 0x20u);
    const u32 previous = word(rt, slot);
    if (previous != 0u) call(rt, ctx, guest::object_retain_weak, {previous});
    const u32 old = word(rt, self + 0x1Cu);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x1Cu, previous);
    put(rt, slot, self);
    u32 current = self;
    for (;;) {
        const u32 count = static_cast<u32>(signed_of(word(rt, self + 0x28u) - word(rt, current + 0x24u)) >> 2);
        give(ctx, count);
        if (!(limit < count)) {
            current = word(rt, current + 0x50u);
            break;
        }
        const u32 answer = call(rt, ctx, 0x08A63C5Cu, {current, limit});
        put(rt, current + 0x50u, answer);
        if (answer == 2u) {
            current = 2u;
            break;
        }
    }
    put(rt, slot, previous);
    const u32 leftover = word(rt, self + 0x1Cu);
    if (leftover != 0u) call(rt, ctx, guest::object_release_weak, {leftover});
    put(rt, self + 0x1Cu, 0u);
    give(ctx, current);
}

// Constructor of self: calls 0x08A644FC(self, 0x1C, other) and sets the vtable to 0x08CD2CF0.
void func_08A645EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A644FCu, {self, 0x1Cu, other});
        put(rt, self, 0x08CD2CF0u);
    }
    give(ctx, 0x08CD2CF0u);
}

} // namespace st_08A5EC30
} // namespace gt::game

GT_DECOMP(0x08A5EC30u, gt::game::st_08A5EC30::func_08A5EC30, gt::ReturnKind::Word);
GT_DECOMP(0x08A5F5A0u, gt::game::st_08A5EC30::func_08A5F5A0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08A61310u, gt::game::st_08A5EC30::func_08A61310, gt::ReturnKind::Word);
GT_DECOMP(0x08A614A8u, gt::game::st_08A5EC30::func_08A614A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A62010u, gt::game::st_08A5EC30::func_08A62010, gt::ReturnKind::Word);
GT_DECOMP(0x08A629FCu, gt::game::st_08A5EC30::func_08A629FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A63F1Cu, gt::game::st_08A5EC30::func_08A63F1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A645ECu, gt::game::st_08A5EC30::func_08A645EC, gt::ReturnKind::Word);
