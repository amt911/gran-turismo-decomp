// Structured rewrites of functions from 08A37928 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Destructor: deletes the member at +0x18 through its vtable slot 0 (with the word at +0x14), runs the base destructor
// 0x08A780B0 and tail-calls 0x08A5BC54(self, 0x1C, 4).
void func_08A37928(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08CD17F0u);
        put(rt, self, 0x08CD17F0u);
        const u32 member = word(rt, self + 0x18u);
        if (member != 0u) {
            const u32 table = word(rt, member);
            call_pointer(rt, ctx, word(rt, table), {member, word(rt, self + 0x14u)});
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}

// Sets up the screen `self`: opens it with the name at 0x08CAD1C4, then registers its handlers.
void func_08A37998(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    open_screen_364(rt, ctx, frame, self, 0x08CAD1C4u);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A37C7Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD1D0u, 0x08A37634u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD1D8u, 0x08A3763Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD1E0u, 0x08A37644u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD1E8u, 0x08A3764Cu});
}

// Passes the result of 0x08A37DD0(0), by address, to 0x08A76AB4 on `self`.
void func_08A37E90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), call(rt, ctx, 0x08A37DD0u, {0u}));
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

// Passes the result of 0x08A37DD0(0), by address, to 0x08A76AB4 on `self`.
void func_08A37EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), call(rt, ctx, 0x08A37DD0u, {0u}));
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

// Destructor: sets the vtable 0x08CD16E0, calls 0x08A37DD0(1) and tail-calls the base destructor 0x08A780B0.
void func_08A380F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08CD16E0u);
        put(rt, self, 0x08CD16E0u);
        call(rt, ctx, 0x08A37DD0u, {1u});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// Deleting destructor: as 0x08A380F0, then tail-calls 0x08A5BC54(self, 0x9DC, 4).
void func_08A38128(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08CD16E0u);
        put(rt, self, 0x08CD16E0u);
        call(rt, ctx, 0x08A37DD0u, {1u});
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x9DCu, 4u});
}

// Stores two floats at +0x14 / +0x18, runs 0x08A38D28(self, 0) and keeps the float of 0x08A38BE0(self) at +0x2C.
void func_08A38F98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    put_float(rt, self + 0x14u, float_argument(ctx, 0));
    put_float(rt, self + 0x18u, second);
    call(rt, ctx, 0x08A38D28u, {self}, {0.0f, second});
    put_float(rt, self + 0x2Cu, call_float(rt, ctx, 0x08A38BE0u, {self}));
}

// (out string, -, count, source pointer): for a positive count hands the source's virtual +0x54 float to 0x08A38D28 on
// the looked-up object; otherwise formats that object's float at +0x20 into `out`.
void func_08A395B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) {
        const u32 holder = frame.at(8u);
        call(rt, ctx, 0x08A391F0u, {holder});
        const u32 target = word(rt, holder);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD378u});
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD34Cu});
        const u32 getter = word(rt, word(rt, object) + 0x54u);
        give(ctx, getter);
        const float value = call_float(rt, ctx, getter, {object});
        call(rt, ctx, 0x08A38D28u, {target}, {value});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A391F0u, {holder});
    const u32 target = word(rt, holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD378u});
    const u32 text = frame.at(4u);
    call(rt, ctx, guest::new_float_object, {text}, {float_at(rt, target + 0x20u)});
    const u32 formatted = word(rt, text);
    if (out != text) call(rt, ctx, guest::holder_reset, {out, formatted});
    call(rt, ctx, guest::holder_destroy, {text});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Sets up the screen `self`: opens it with the name at 0x08CAD378, then registers its handlers.
void func_08A3972C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    open_screen_364(rt, ctx, frame, self, 0x08CAD378u);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A3948Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD3C8u, 0x08A392C8u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CAD3D4u, 0x08A394CCu, 0x08A394CCu});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CAD3DCu, 0x08A395B4u, 0x08A395B4u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD3E4u, 0x08A3927Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD3F0u, 0x08A396A4u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD400u, 0x08A39230u});
}

// Sets up the screen `self`: opens it with the name at 0x08CAD480, then registers its handlers.
void func_08A39FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    open_screen_364(rt, ctx, frame, self, 0x08CAD480u);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A39D6Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD4B4u, 0x08A39C4Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD4BCu, 0x08A3A1F8u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD4C0u, 0x08A3A0F0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAD4C4u, 0x08A39B70u});
}

// (self, flag): stores the flag byte at +0x2C and, if there is an object at +0x18, passes the flag on to it.
void func_08A3A4A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const u32 object = word(rt, self + 0x18u);
    give(ctx, self);
    put8(rt, self + 0x2Cu, flag);
    if (object != 0u) tail_call(ctx, 0x08ABCBECu, {object, flag, object});
}

// (self, a, b, flag byte, scale): if +0x14 is set, updates the float at +0x28 through 0x08A3A4CC, then starts with it
// (0x08ABC9D0, when above zero) or without it (0x08ABC990); the result goes to +0x18 and is returned.
void func_08A3A5BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 raw_flag = argument(ctx, 3);
    const u32 flag = raw_flag & 0xFFu;
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 source = word(rt, self + 0x14u);
    give(ctx, source);
    if (source == 0u) return;
    call(rt, ctx, 0x08A3A4CCu, {self, first, second, raw_flag}, {float_at(rt, self + 0x28u)});
    const float value = float_at(rt, self + 0x28u);
    u32 result;
    if (0.0f < value) {
        result = call(rt, ctx, 0x08ABC9D0u, {word(rt, self + 0x14u), first, second, flag}, {value, scale});
    } else {
        result = call(rt, ctx, 0x08ABC990u, {word(rt, self + 0x14u), first, second, flag}, {scale, scale});
    }
    put(rt, self + 0x18u, result);
}

} // namespace st_08A37928
} // namespace gt::game

GT_DECOMP(0x08A37928u, gt::game::st_08A37928::func_08A37928, gt::ReturnKind::Word);
GT_DECOMP(0x08A37998u, gt::game::st_08A37928::func_08A37998, gt::ReturnKind::Word);
GT_DECOMP(0x08A37E90u, gt::game::st_08A37928::func_08A37E90, gt::ReturnKind::Word);
GT_DECOMP(0x08A37EE8u, gt::game::st_08A37928::func_08A37EE8, gt::ReturnKind::Word);
GT_DECOMP(0x08A380F0u, gt::game::st_08A37928::func_08A380F0, gt::ReturnKind::Word);
GT_DECOMP(0x08A38128u, gt::game::st_08A37928::func_08A38128, gt::ReturnKind::Word);
GT_DECOMP(0x08A38F98u, gt::game::st_08A37928::func_08A38F98, gt::ReturnKind::Word);
GT_DECOMP(0x08A395B4u, gt::game::st_08A37928::func_08A395B4, gt::ReturnKind::Word);
GT_DECOMP(0x08A3972Cu, gt::game::st_08A37928::func_08A3972C, gt::ReturnKind::Word);
GT_DECOMP(0x08A39FA4u, gt::game::st_08A37928::func_08A39FA4, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A4A0u, gt::game::st_08A37928::func_08A3A4A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A5BCu, gt::game::st_08A37928::func_08A3A5BC, gt::ReturnKind::Word);
