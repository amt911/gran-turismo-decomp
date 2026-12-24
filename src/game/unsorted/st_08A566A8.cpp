// Structured rewrites of functions from 08A566A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A566A8 {

using namespace gt::game::structured;

// Calls the virtual at +0x13C of the object held at self+0x14 with (object, self, value); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Arguments: a0 = self, a1 = value.
void func_08A566A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self + 0x14u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    call_virtual(rt, ctx, object, 0x13Cu, {object, self, value});
}

// Calls the virtual at +0x12C of the object held at self+0x14 with (object, self, second); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Arguments: a0 = self, a1 = second.
void func_08A56824(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, self + 0x14u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
        const u32 table = word(rt, object);
        const u32 target = word(rt, table + 0x12Cu);
        give(ctx, table);
        tail_call(ctx, target, {object, self, second});
    }
}

// Calls the virtual at +0x154 of the object held at self+0x14 with (object, self); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Argument: a0 = self.
void func_08A56974(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, self + 0x14u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
        const u32 table = word(rt, object);
        const u32 target = word(rt, table + 0x154u);
        give(ctx, table);
        tail_call(ctx, target, {object, self});
    }
}

// Calls the virtual at +0x150 of the object held at self+0x14 with (object, self, second); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Arguments: a0 = self, a1 = second.
void func_08A569C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, self + 0x14u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
        const u32 table = word(rt, object);
        const u32 target = word(rt, table + 0x150u);
        give(ctx, table);
        tail_call(ctx, target, {object, self, second});
    }
}

// Asks the helper at *holder (checked with 0x08A5BB7C(0x08CAF778)) through its virtual +0x5C into a stack holder, passes
// it with 0x08A565C0(self, &slot, value) and releases it with 0x08A69D68(&slot). Arguments: a0 = self, a1 = holder, a2 = value.
void func_08A56F08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 helper = word(rt, argument(ctx, 1));
    if (helper == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF778u});
    call_virtual(rt, ctx, helper, 0x5Cu, {frame.at(0u), helper});
    call(rt, ctx, 0x08A565C0u, {self, frame.at(0u), value});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
}

// Installs vtable 0x08CD2100, calls the release hook at +0x14 on the pointer at +0x0C when both are set, calls 0x08A5BB5C(self)
// and tail-calls 0x08A5BC54(self, 0x18, 4). Argument: a0 = self.
void func_08A57F78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 release = word(rt, self + 0x14u);
        put(rt, self, 0x08CD2100u);
        if (release != 0u) {
            const u32 pointer = word(rt, self + 0xCu);
            if (pointer != 0u) call_pointer(rt, ctx, release, {pointer});
        }
        call(rt, ctx, 0x08A5BB5Cu, {self});
        tail_call(ctx, 0x08A5BC54u, {self, 0x18u, 4u});
    }
}

// Installs vtable 0x08CB7730, calls 0x08A5B9EC on self+0x18 and self+0x14 and 0x08A780B0 on self, then tail-calls
// 0x08A5BC54(self, 0x20, 4). Argument: a0 = self.
void func_08A58054(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CB7730u);
        call(rt, ctx, 0x08A5B9ECu, {self + 0x18u});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x14u});
        call(rt, ctx, 0x08A780B0u, {self});
        tail_call(ctx, 0x08A5BC54u, {self, 0x20u, 4u});
    }
}

// Calls self's virtual +0xD8; if count < limit, returns the word at self+0x1C plus count when set, else the word at +0xC
// of the object at self+0x18 (checked with 0x08A5BB7C(0x08CAF7A0)) plus count; otherwise 0. Arguments: a0 = self, a1 = count.
void func_08A580A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 limit = call_virtual(rt, ctx, self, 0xD8u, {self});
        if (count < limit) {
            const u32 slot = word(rt, self + 0x1Cu);
            if (slot != 0u) {
                result = slot + count;
            } else {
                const u32 object = word(rt, self + 0x18u);
                if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF7A0u});
                result = word(rt, object + 0xCu) + count;
            }
        }
    }
    give(ctx, result);
}

// Assigns the holder *source to destination when they differ (0x08A5BAD8(destination, *source)); returns destination.
// Arguments: a0 = destination, a1 = source.
void func_08A5BB2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (destination != source) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, source)});
    }
    give(ctx, destination);
}

// Stores the word argument into the slot returned by 0x08A5CB28(); returns the slot. Argument: a0 = value.
void func_08A5CC60(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = call(rt, ctx, 0x08A5CB28u);
    put(rt, slot, value);
}

// Builds a set of temporary holders and strings on the stack, reads the entry from 0x08A5CB28(), fills in a name and a
// message (0x08B7C830, 0x08A767EC, 0x08A62908), passes the result to 0x08B88F44(object, ...), releases the holders and returns object.
// Arguments: a0 = object, t1 = source pointer (a2-a3 and t0-t3 hold caller's values passed through to callees).
void func_08A5CD48(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 5);
    GuestFrame frame(ctx, 0xC0u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), 0x08C8EA6Cu, frame.at(0x1u)});
    call(rt, ctx, 0x08A6B5E0u, {frame.at(0x8u), frame.at(0x4u)});
    const u32 name = word(rt, frame.at(0x4u));
    if (name - 0xCu != 0x08D74FD0u) {
        const u32 test = call(rt, ctx, 0x08B60804u, {name - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(test) <= 0) call(rt, ctx, 0x08B8542Cu, {name - 0xCu, frame.at(0u)});
    }
    call(rt, ctx, 0x08A690E4u, {frame.at(0xCu), frame.at(0x8u)});
    call(rt, ctx, 0x08A76764u, {frame.at(0x10u), frame.at(0xCu)});
    call(rt, ctx, 0x08A5CB28u, {});
    const u32 entry = word(rt, given(ctx));
    u32 number = 0u;
    if (entry != 0u) {
        const u32 label = word(rt, entry + 0x14u);
        call(rt, ctx, 0x08B7C830u, {frame.at(0x1Cu), label != 0u ? label : 0x08CAFFC4u, 0x80u, argument(ctx, 4), 0u});
        put8(rt, frame.at(0x9Bu), 0u);
        number = word(rt, entry + 0x18u);
    }
    call(rt, ctx, 0x08A767ECu,
         {frame.at(0x10u), 0x08CAFFD0u, word(rt, source), frame.at(0x1Cu), number, source, argument(ctx, 6), argument(ctx, 7)});
    if (entry != 0u) call(rt, ctx, 0x08A62908u, {entry, frame.at(0x10u)});
    call(rt, ctx, 0x08B88F44u, {object, word(rt, frame.at(0x8u)) + 0x1Cu});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
    give(ctx, object);
}

} // namespace st_08A566A8
} // namespace gt::game

GT_DECOMP(0x08A566A8u, gt::game::st_08A566A8::func_08A566A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A56824u, gt::game::st_08A566A8::func_08A56824, gt::ReturnKind::Word);
GT_DECOMP(0x08A56974u, gt::game::st_08A566A8::func_08A56974, gt::ReturnKind::Word);
GT_DECOMP(0x08A569C4u, gt::game::st_08A566A8::func_08A569C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A56F08u, gt::game::st_08A566A8::func_08A56F08, gt::ReturnKind::Word);
GT_DECOMP(0x08A57F78u, gt::game::st_08A566A8::func_08A57F78, gt::ReturnKind::Word);
GT_DECOMP(0x08A58054u, gt::game::st_08A566A8::func_08A58054, gt::ReturnKind::Word);
GT_DECOMP(0x08A580A4u, gt::game::st_08A566A8::func_08A580A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A5BB2Cu, gt::game::st_08A566A8::func_08A5BB2C, gt::ReturnKind::Word);
GT_DECOMP(0x08A5CC60u, gt::game::st_08A566A8::func_08A5CC60, gt::ReturnKind::Word);
GT_DECOMP(0x08A5CD48u, gt::game::st_08A566A8::func_08A5CD48, gt::ReturnKind::Word);
