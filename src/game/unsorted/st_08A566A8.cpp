// Structured rewrites of functions from 08A566A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A566A8 {

using namespace gt::game::structured;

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

namespace gt::game {

using namespace structured;
using namespace st_08A566A8;

// Calls the virtual at +0x13C of the object held at self+0x14 with (object, self, value); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Arguments: a0 = self, a1 = value.
GT_FUNCTION(0x08A566A8u, func_08A566A8, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    return call_virtual(game, object, 0x13Cu, {object, self, value}).v0;
}

// Calls the virtual at +0x12C of the object held at self+0x14 with (object, self, second); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Arguments: a0 = self, a1 = second.
GT_FUNCTION(0x08A56824u, func_08A56824, Void, (Game &game, u32 self, u32 second)) {
    {
        Frame frame(game, 0x10u);
        const u32 object = word(game, self + 0x14u);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, object);
        const u32 target = word(game, table + 0x12Cu);
        frame.close();
        call_address(game, target, {object, self, second});
    }
}

// Calls the virtual at +0x154 of the object held at self+0x14 with (object, self); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Argument: a0 = self.
GT_FUNCTION(0x08A56974u, func_08A56974, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 object = word(game, self + 0x14u);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, object);
        const u32 target = word(game, table + 0x154u);
        frame.close();
        call_address(game, target, {object, self});
    }
}

// Calls the virtual at +0x150 of the object held at self+0x14 with (object, self, second); the object is created
// (0x08A5BB7C with 0x08CAF798) when null. Arguments: a0 = self, a1 = second.
GT_FUNCTION(0x08A569C4u, func_08A569C4, Word, (Game &game, u32 self, u32 second)) {
    {
        Frame frame(game, 0x10u);
        const u32 object = word(game, self + 0x14u);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, object);
        const u32 target = word(game, table + 0x150u);
        frame.close();
        low_word_before(game, table);
        return call_address(game, target, {object, self, second}).v0;
    }
}

// Asks the helper at *holder (checked with 0x08A5BB7C(0x08CAF778)) through its virtual +0x5C into a stack holder, passes
// it with 0x08A565C0(self, &slot, value) and releases it with 0x08A69D68(&slot). Arguments: a0 = self, a1 = holder, a2 = value.
GT_FUNCTION(0x08A56F08u, func_08A56F08, Void, (Game &game, u32 self, u32 a1, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 helper = word(game, a1);
    if (helper == 0u) gt_core_null_object_check(game);
    call_virtual(game, helper, 0x5Cu, {frame.at(0u), helper});
    func_08A565C0(game, self, frame.at(0u), value);
    func_08A69D68(game, frame.at(0u));
}

// Installs vtable 0x08CD2100, calls the release hook at +0x14 on the pointer at +0x0C when both are set, calls 0x08A5BB5C(self)
// and tail-calls 0x08A5BC54(self, 0x18, 4). Argument: a0 = self.
GT_FUNCTION(0x08A57F78u, func_08A57F78, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 release = word(game, self + 0x14u);
        put(game, self, 0x08CD2100u);
        if (release != 0u) {
            const u32 pointer = word(game, self + 0xCu);
            if (pointer != 0u) call_pointer(game, release, {pointer});
        }
        func_08A5BB5C(game, self);
        frame.close();
        func_08A5BC54(game, self);
    }
}

// Installs vtable 0x08CB7730, calls 0x08A5B9EC on self+0x18 and self+0x14 and 0x08A780B0 on self, then tail-calls
// 0x08A5BC54(self, 0x20, 4). Argument: a0 = self.
GT_FUNCTION(0x08A58054u, func_08A58054, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CB7730u);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, self + 0x14u);
        func_08A780B0(game, self);
        frame.close();
        func_08A5BC54(game, self);
    }
}

// Calls self's virtual +0xD8; if count < limit, returns the word at self+0x1C plus count when set, else the word at +0xC
// of the object at self+0x18 (checked with 0x08A5BB7C(0x08CAF7A0)) plus count; otherwise 0. Arguments: a0 = self, a1 = count.
GT_FUNCTION(0x08A580A4u, func_08A580A4, Word, (Game &game, u32 self, u32 count)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 limit = call_virtual(game, self, 0xD8u, {self}).v0;
        if (count < limit) {
            const u32 slot = word(game, self + 0x1Cu);
            if (slot != 0u) {
                result = slot + count;
            } else {
                const u32 object = word(game, self + 0x18u);
                if (object == 0u) gt_core_null_object_check(game);
                result = word(game, object + 0xCu) + count;
            }
        }
    }
    return result;
}

// Assigns the holder *source to destination when they differ (0x08A5BAD8(destination, *source)); returns destination.
// Arguments: a0 = destination, a1 = source.
GT_FUNCTION(0x08A5BB2Cu, func_08A5BB2C, Word, (Game &game, u32 destination, u32 source)) {
    {
        Frame frame(game, 0x10u);
        if (destination != source) gt_core_holder_reset(game, destination, word(game, source));
    }
    return destination;
}

// Stores the word argument into the slot returned by 0x08A5CB28(); returns the slot. Argument: a0 = value.
GT_FUNCTION(0x08A5CC60u, func_08A5CC60, Word, (Game &game, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 slot = func_08A5CB28(game);
    put(game, slot, value);
    return slot;
}

} // namespace gt::game

GT_DECOMP(0x08A5CD48u, gt::game::st_08A566A8::func_08A5CD48, gt::ReturnKind::Word);
