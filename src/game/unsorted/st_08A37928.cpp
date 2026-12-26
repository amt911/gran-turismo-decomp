// Structured rewrites of functions from 08A37928 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A37928 {

using namespace gt::game::structured;

namespace {

// Drops the reference to the temporary string whose characters are at `data` (its header is 0xC bytes before them).
static void release_text_364(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;  // the shared empty string
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// The common start of a screen's set-up: virtual +0x108 with the text built from `name`, then a new object at self+0x38.
static void open_screen_364(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 name) {
    const u32 handler = word(rt, word(rt, self) + 0x108u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, name, frame.at(1u)});
    call_pointer(rt, ctx, handler, {self, text});
    release_text_364(rt, ctx, word(rt, text), frame.at(0u));
    const u32 object = call(rt, ctx, 0x08A76A94u);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 previous = word(rt, self + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, object);
}

} // namespace

} // namespace st_08A37928
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A37928;

// Destructor: deletes the member at +0x18 through its vtable slot 0 (with the word at +0x14), runs the base destructor
// 0x08A780B0 and tail-calls 0x08A5BC54(self, 0x1C, 4).
GT_FUNCTION(0x08A37928u, func_08A37928, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD17F0u);
        const u32 member = word(game, self + 0x18u);
        if (member != 0u) {
            const u32 table = word(game, member);
            call_pointer(game, word(game, table), {member, word(game, self + 0x14u)});
            put(game, self + 0x18u, 0u);
            put(game, self + 0x14u, 0u);
        }
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

// Sets up the screen `self`: opens it with the name at 0x08CAD1C4, then registers its handlers.
GT_FUNCTION(0x08A37998u, func_08A37998, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    open_screen_364(game.rt, game.ctx, frame, self, 0x08CAD1C4u);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A37C7Cu);
    func_08B87108(game, self, 0x08CAD1D0u, 0x08A37634u);
    func_08B87108(game, self, 0x08CAD1D8u, 0x08A3763Cu);
    func_08B87108(game, self, 0x08CAD1E0u, 0x08A37644u);
    return func_08B87108(game, self, 0x08CAD1E8u, 0x08A3764Cu);
}

// Passes the result of 0x08A37DD0(0), by address, to 0x08A76AB4 on `self`.
GT_FUNCTION(0x08A37E90u, func_08A37E90, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), func_08A37DD0(game, 0u));
    func_08A76AB4(game, self, frame.at(0u));
}

// Passes the result of 0x08A37DD0(0), by address, to 0x08A76AB4 on `self`.
GT_FUNCTION(0x08A37EE8u, func_08A37EE8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), func_08A37DD0(game, 0u));
    return func_08A76AB4(game, self, frame.at(0u));
}

// Destructor: sets the vtable 0x08CD16E0, calls 0x08A37DD0(1) and tail-calls the base destructor 0x08A780B0.
GT_FUNCTION(0x08A380F0u, func_08A380F0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD16E0u);
        func_08A37DD0(game, 1u);
    }
    return func_08A780B0(game, self);
}

// Deleting destructor: as 0x08A380F0, then tail-calls 0x08A5BC54(self, 0x9DC, 4).
GT_FUNCTION(0x08A38128u, func_08A38128, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD16E0u);
        func_08A37DD0(game, 1u);
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

// Stores two floats at +0x14 / +0x18, runs 0x08A38D28(self, 0) and keeps the float of 0x08A38BE0(self) at +0x2C.
GT_FUNCTION(0x08A38F98u, func_08A38F98, Void, (Game &game, u32 self, float f0, float second)) {
    Frame frame(game, 0x10u);
    put_float(game, self + 0x14u, f0);
    put_float(game, self + 0x18u, second);
    func_08A38D28(game, self, 0.0f);
    put_float(game, self + 0x2Cu, func_08A38BE0(game, self));
}

// (out string, -, count, source pointer): for a positive count hands the source's virtual +0x54 float to 0x08A38D28 on
// the looked-up object; otherwise formats that object's float at +0x20 into `out`.
GT_FUNCTION(0x08A395B4u, func_08A395B4, Word, (Game &game, u32 out, u32 a1, s32 count, u32 source)) {
    Frame frame(game, 0x20u);
    if (count > 0) {
        const u32 holder = frame.at(8u);
        func_08A391F0(game, holder, a1);
        const u32 target = word(game, holder);
        if (target == 0u) gt_core_null_object_check(game);
        const u32 object = word(game, source);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 getter = word(game, word(game, object) + 0x54u);
        low_word_before(game, getter);
        const float value = call_pointer(game, getter, {object}).f0;
        func_08A38D28(game, target, value);
        return gt_core_holder_destroy(game, holder);
    }
    const u32 holder = frame.at(0u);
    func_08A391F0(game, holder, a1);
    const u32 target = word(game, holder);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 text = frame.at(4u);
    adhoc_new_float_object(game, text, float_at(game, target + 0x20u));
    const u32 formatted = word(game, text);
    if (out != text) gt_core_holder_reset(game, out, formatted);
    gt_core_holder_destroy(game, text);
    return gt_core_holder_destroy(game, holder);
}

// Sets up the screen `self`: opens it with the name at 0x08CAD378, then registers its handlers.
GT_FUNCTION(0x08A3972Cu, func_08A3972C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    open_screen_364(game.rt, game.ctx, frame, self, 0x08CAD378u);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A3948Cu);
    func_08B87108(game, self, 0x08CAD3C8u, 0x08A392C8u);
    func_08B878E8(game, self, 0x08CAD3D4u, 0x08A394CCu, 0x08A394CCu);
    func_08B878E8(game, self, 0x08CAD3DCu, 0x08A395B4u, 0x08A395B4u);
    func_08B87108(game, self, 0x08CAD3E4u, 0x08A3927Cu);
    func_08B87108(game, self, 0x08CAD3F0u, 0x08A396A4u);
    return func_08B87108(game, self, 0x08CAD400u, 0x08A39230u);
}

// Sets up the screen `self`: opens it with the name at 0x08CAD480, then registers its handlers.
GT_FUNCTION(0x08A39FA4u, func_08A39FA4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    open_screen_364(game.rt, game.ctx, frame, self, 0x08CAD480u);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A39D6Cu);
    func_08B87108(game, self, 0x08CAD4B4u, 0x08A39C4Cu);
    func_08B87108(game, self, 0x08CAD4BCu, 0x08A3A1F8u);
    func_08B87108(game, self, 0x08CAD4C0u, 0x08A3A0F0u);
    return func_08B87108(game, self, 0x08CAD4C4u, 0x08A39B70u);
}

// (self, flag): stores the flag byte at +0x2C and, if there is an object at +0x18, passes the flag on to it.
GT_FUNCTION(0x08A3A4A0u, func_08A3A4A0, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    const u32 object = word(game, self + 0x18u);
    put8(game, self + 0x2Cu, flag);
    if (object != 0u) func_08ABCBEC(game, object, flag);
}

// (self, a, b, flag byte, scale): if +0x14 is set, updates the float at +0x28 through 0x08A3A4CC, then starts with it
// (0x08ABC9D0, when above zero) or without it (0x08ABC990); the result goes to +0x18 and is returned.
GT_FUNCTION(0x08A3A5BCu, func_08A3A5BC, Void, (Game &game, u32 self, u32 first, u32 second, u32 raw_flag, float scale)) {
    const u32 flag = raw_flag & 0xFFu;
    Frame frame(game, 0x30u);
    const u32 source = word(game, self + 0x14u);
    if (source == 0u) return;
    func_08A3A4CC(game, self, float_at(game, self + 0x28u));
    const float value = float_at(game, self + 0x28u);
    u32 result;
    if (0.0f < value) {
        result = func_08ABC9D0(game, word(game, self + 0x14u), first, second, flag, value, scale);
    } else {
        result = func_08ABC990(game, word(game, self + 0x14u), first, second, flag, scale);
    }
    put(game, self + 0x18u, result);
}

} // namespace gt::game
