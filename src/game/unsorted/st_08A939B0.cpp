// Structured rewrites of functions from 08A939B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A939B0 {

using namespace gt::game::structured;

// Dispatches the virtual at +0x11C of self's vtable with (self, other), then sets the member
// at self+0x1C to other's pointer with 0x08A5BAD8 when it differs, marks +0x14 = 0 and +0x18 = 1.
void func_08A93CC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    call(rt, ctx, word(rt, word(rt, self) + 0x11Cu), {self, other});
    const u32 member = self + 0x1Cu;
    if (member != other) call(rt, ctx, 0x08A5BAD8u, {member, word(rt, other)});
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 1u);
    give(ctx, 1u);
}

// Runs the base constructor 0x08A76ACC(self, value), stores the low byte of value at
// self+0x14, sets the vtable at self to 0x08CD21A8; returns the vtable address.
void func_08A95A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    call(rt, ctx, 0x08A76ACCu, {self, value});
    put8(rt, self + 0x14u, value);
    put(rt, self, 0x08CD21A8u);
    give(ctx, 0x08CD21A8u);
}

// Reads the signed byte at self+0x14, increments it in place, builds an integer holder on the
// stack with 0x08A85B1C(holder, count), copies it into `out` with 0x08A5BAD8 unless `out` is
// the holder, and destroys the holder with 0x08A5B9EC.
void func_08A96B50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 count = static_cast<u32>(s8_at(rt, self + 0x14u));
    put8(rt, self + 0x14u, count + 1u);
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), count});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Calls the callback stored at self+0x14 with (a1, a2, a3, t0) if it is set; tail call.
void func_08A9718C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 callback = word(rt, self + 0x14u);
    if (callback != 0u) tail_call(ctx, callback, {argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4)});
}

// Calls the callback stored at self+0x14 with (a1, a2, a3) if it is set; tail call.
void func_08A97260(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 callback = word(rt, self + 0x14u);
    if (callback != 0u) tail_call(ctx, callback, {argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// Runs the base constructor 0x08A76ACC(self, value), stores the low byte of value at
// self+0x14, sets the vtable at self to 0x08CBCC00; returns the vtable address.
void func_08A9737C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    call(rt, ctx, 0x08A76ACCu, {self, value});
    put8(rt, self + 0x14u, value);
    put(rt, self, 0x08CBCC00u);
    give(ctx, 0x08CBCC00u);
}

// Calls 0x08A5D5A0(self, a1), then sets the vtable at self to 0x08CD4730; returns the vtable address.
void func_08A98250(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    call(rt, ctx, 0x08A5D5A0u, {self, argument(ctx, 1)});
    put(rt, self, 0x08CD4730u);
    give(ctx, 0x08CD4730u);
}

// Container (a0) and an object (a1) holding a range at +0x14: an empty range builds an empty
// value with 0x08A76AA0(container); otherwise builds the last element with 0x08A76ABC(temp, end-4),
// steps the range end back, drops it with 0x08A5B9EC, assigns it with 0x08A76ABC(container, temp)
// and drops the temporary. Returns the container.
void func_08A983F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 range = argument(ctx, 1) + 0x14u;
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    if (word(rt, range) == word(rt, range + 4u)) {
        call(rt, ctx, 0x08A76AA0u, {self});
    } else {
        call(rt, ctx, 0x08A76ABCu, {frame.at(0u), word(rt, range + 4u) - 4u});
        const u32 last = word(rt, range + 4u) - 4u;
        put(rt, range + 4u, last);
        call(rt, ctx, 0x08A5B9ECu, {last});
        call(rt, ctx, 0x08A76ABCu, {self, frame.at(0u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    give(ctx, self);
}

// Builds a slot with 0x08A76AAC(&slot, a1) on the stack, calls 0x08AA7464(self, last, &slot), drops the slot with 0x08A5B9EC and returns self.
void func_08A984F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 slot = frame.at(0x4u);
    put(rt, frame.at(0u), argument(ctx, 1));
    call(rt, ctx, 0x08A76AACu, {slot, frame.at(0u)});
    call(rt, ctx, 0x08AA7464u, {self, last, slot});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    give(ctx, self);
}

// Installs the vtable 0x08CB7108, prepares the vector at self+0x14 with 0x08B856B0(base, size, sp),
// releases its buffer with 0x08A5BC54(base, byte size, 4) when the base is nonzero, then 0x08A780B0(self).
void func_08A9893C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const u32 range = self + 0x14u;
    put(rt, self, 0x08CB7108u);
    call(rt, ctx, 0x08B856B0u, {word(rt, range), word(rt, range + 4u), frame.at(0u)});
    const u32 base = word(rt, self + 0x14u);
    const u32 bytes = static_cast<u32>(static_cast<s32>(word(rt, range + 8u) - base) >> 2) << 2u;
    if (base != 0u) call(rt, ctx, 0x08A5BC54u, {base, bytes, 4u});
    call(rt, ctx, 0x08A780B0u, {self});
}

// Installs the vtable 0x08CB7108, prepares the vector at self+0x14 with 0x08B856B0(base, size, sp),
// releases its buffer with 0x08A5BC54(base, byte size, 4) when the base is nonzero, then 0x08A780B0(self).
void func_08A989B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const u32 range = self + 0x14u;
    put(rt, self, 0x08CB7108u);
    call(rt, ctx, 0x08B856B0u, {word(rt, range), word(rt, range + 4u), frame.at(0u)});
    const u32 base = word(rt, self + 0x14u);
    const u32 bytes = static_cast<u32>(static_cast<s32>(word(rt, range + 8u) - base) >> 2) << 2u;
    if (base != 0u) call(rt, ctx, 0x08A5BC54u, {base, bytes, 4u});
    call(rt, ctx, 0x08A780B0u, {self});
}

} // namespace st_08A939B0
} // namespace gt::game

GT_DECOMP(0x08A93CC8u, gt::game::st_08A939B0::func_08A93CC8, gt::ReturnKind::Word);
GT_DECOMP(0x08A95A6Cu, gt::game::st_08A939B0::func_08A95A6C, gt::ReturnKind::Word);
GT_DECOMP(0x08A96B50u, gt::game::st_08A939B0::func_08A96B50, gt::ReturnKind::Word);
GT_DECOMP(0x08A9718Cu, gt::game::st_08A939B0::func_08A9718C, gt::ReturnKind::Void);
GT_DECOMP(0x08A97260u, gt::game::st_08A939B0::func_08A97260, gt::ReturnKind::Void);
GT_DECOMP(0x08A9737Cu, gt::game::st_08A939B0::func_08A9737C, gt::ReturnKind::Word);
GT_DECOMP(0x08A98250u, gt::game::st_08A939B0::func_08A98250, gt::ReturnKind::Word);
GT_DECOMP(0x08A983F0u, gt::game::st_08A939B0::func_08A983F0, gt::ReturnKind::Word);
GT_DECOMP(0x08A984F8u, gt::game::st_08A939B0::func_08A984F8, gt::ReturnKind::Word);
GT_DECOMP(0x08A9893Cu, gt::game::st_08A939B0::func_08A9893C, gt::ReturnKind::Word);
GT_DECOMP(0x08A989B4u, gt::game::st_08A939B0::func_08A989B4, gt::ReturnKind::Word);
