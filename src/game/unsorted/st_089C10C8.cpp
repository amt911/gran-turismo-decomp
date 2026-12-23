// Structured rewrites of functions from 089C10C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C10C8 {

using namespace gt::game::structured;

// Under the lock at object+0x2B0: refreshes the smart pointer at object+0x264 from the constant at 0x08CF6ED8 and assigns the
// string built from 0x08C8CAE8 to object+0x230. Returns the unlock's result.
void func_089C10C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 lock = object + 0x2B0u;
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 holder = frame.at(8u);
    call(rt, ctx, 0x089C15FCu, {holder, 0x08CF6ED8u});
    const u32 member = object + 0x264u;
    if (member != holder) call(rt, ctx, guest::holder_reset, {member, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08C8CAE8u, frame.at(1u)});
    call(rt, ctx, 0x08B855E0u, {object + 0x230u, text});
    // Drop the temporary string: its header sits 0xC bytes before the characters; the empty one is static.
    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    constexpr u32 empty_header = 0x08D74FD0u;
    give(ctx, empty_header);
    if (header != empty_header) {
        const s32 previous_count = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (previous_count <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, guest::heap_unlock, {lock});
}

// When count (a2) is 2 or more, builds three smart pointers (one by itself, one from source (a3), one from source+4), checks
// the first and third for null, passes them to 0x089C1440 and destroys them.
void func_089C151C(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    if (count < 2) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 first_holder = frame.at(0u);
    const u32 second_holder = frame.at(4u);
    const u32 third_holder = frame.at(8u);
    call(rt, ctx, 0x089BEE4Cu, {first_holder});
    call(rt, ctx, 0x089AB370u, {second_holder, source});
    call(rt, ctx, 0x08A6C410u, {third_holder, source + 4u});
    const u32 first = word(rt, first_holder);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 third = word(rt, third_holder);
    const u32 second = word(rt, second_holder);
    if (third == 0u) call(rt, ctx, guest::null_object_check, {0x08CA60DCu});
    const u32 converted = call(rt, ctx, 0x08A6BFFCu, {third});
    call(rt, ctx, 0x089C1440u, {first, second, converted});
    call(rt, ctx, guest::holder_destroy, {third_holder});
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, guest::holder_destroy, {first_holder});
}

// Jumps to 0x089C17B4 with (1, 0xFFFF).
void func_089C19DC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089C17B4u, {1u, 0xFFFFu});
}

// Calls 0x089C1A1C on the object (a0) with its field at +0x90 and the float at +0xA0.
void func_089C1AD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    call(rt, ctx, 0x089C1A1Cu, {object, object + 0x90u}, {float_at(rt, object + 0xA0u)});
}

// Moves the float at a0 toward the float at a1 by the fraction f12, and snaps it to the target when closer than 0.01.
void func_089C1EAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value_address = argument(ctx, 0);
    const u32 target_address = argument(ctx, 1);
    const float fraction = float_argument(ctx, 0);
    const float target = float_at(rt, target_address);
    const float current = float_at(rt, value_address);
    if (current == target) return;
    const float moved = current + psp_mul(target - current, fraction);
    put_float(rt, value_address, moved);
    const float target_again = float_at(rt, target_address);
    if (std::fabs(moved - target_again) < float_of(0x3C23D70Au)) put_float(rt, value_address, target_again);
}

// Asks 0x08C00754 for its record; when the record's word at +0x14 is zero, jumps to 0x08A10154 with the object (a0).
void func_089C2CA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 record = call(rt, ctx, 0x08C00754u, {object});
        if (word(rt, record + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A10154u, {object});
}

// Jumps to 0x089C2D2C with the global object at 0x08CF4DA4.
void func_089C2FA0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089C2D2Cu, {word(rt, 0x08CF4DA4u)});
}

// Jumps to 0x089C3754 with (1, 0xFFFF).
void func_089C37A4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089C3754u, {1u, 0xFFFFu});
}

// Jumps to 0x089C37B0 with the global object at 0x08CF4E40.
void func_089C38B0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089C37B0u, {word(rt, 0x08CF4E40u)});
}

// Runs the call sequence for mode (a1): 0 and 1 use 0x08B58874 / 0x08B584D0 / 0x08B58744, 2 uses 0x08B54FB8; both finish by
// jumping with 0x6F. Any other mode returns 2.
void func_089C4810(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 1);
    u32 last_function = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (mode == 1u) {
            give(ctx, 1u);
        } else {
            give(ctx, 2u);
            if (mode != 2u && mode != 0u) return;
        }
        if (mode == 2u) {
            call(rt, ctx, 0x08B54FB8u, {0x8002u});
            last_function = 0x08B54FB8u;
        } else {
            call(rt, ctx, 0x08B58874u, {0x8002u});
            call(rt, ctx, 0x08B584D0u, {0x400u, 0x302u, mode == 1u ? 1u : 0x303u});
            call(rt, ctx, 0x08B58744u, {6u, 0u, 0xFFu});
            last_function = 0x08B58874u;
        }
    }
    tail_call(ctx, last_function, {0x6Fu});
}

// Recurses into every item of every group in the object's list at +0x44 (groups link at +0x18, items start at group+0xC and
// link at +0x54), then jumps to 0x08A7D24C with the object (a0).
void func_089C4BB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        for (u32 group = word(rt, object + 0x44u); group != 0u; group = word(rt, group + 0x18u)) {
            for (u32 item = word(rt, group + 0xCu); item != 0u; item = word(rt, item + 0x54u)) {
                call(rt, ctx, 0x089C4BB0u, {item});
            }
        }
    }
    tail_call(ctx, 0x08A7D24Cu, {object});
}

// Jumps to 0x089C4CD0 with (1, 0xFFFF).
void func_089C4DC0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089C4CD0u, {1u, 0xFFFFu});
}

} // namespace st_089C10C8
} // namespace gt::game

GT_DECOMP(0x089C10C8u, gt::game::st_089C10C8::func_089C10C8, gt::ReturnKind::Word);
GT_DECOMP(0x089C151Cu, gt::game::st_089C10C8::func_089C151C, gt::ReturnKind::Word);
GT_DECOMP(0x089C19DCu, gt::game::st_089C10C8::func_089C19DC, gt::ReturnKind::Word);
GT_DECOMP(0x089C1AD4u, gt::game::st_089C10C8::func_089C1AD4, gt::ReturnKind::Word);
GT_DECOMP(0x089C1EACu, gt::game::st_089C10C8::func_089C1EAC, gt::ReturnKind::Word);
GT_DECOMP(0x089C2CA8u, gt::game::st_089C10C8::func_089C2CA8, gt::ReturnKind::Word);
GT_DECOMP(0x089C2FA0u, gt::game::st_089C10C8::func_089C2FA0, gt::ReturnKind::Word);
GT_DECOMP(0x089C37A4u, gt::game::st_089C10C8::func_089C37A4, gt::ReturnKind::Word);
GT_DECOMP(0x089C38B0u, gt::game::st_089C10C8::func_089C38B0, gt::ReturnKind::Word);
GT_DECOMP(0x089C4810u, gt::game::st_089C10C8::func_089C4810, gt::ReturnKind::Word);
GT_DECOMP(0x089C4BB0u, gt::game::st_089C10C8::func_089C4BB0, gt::ReturnKind::Word);
GT_DECOMP(0x089C4DC0u, gt::game::st_089C10C8::func_089C4DC0, gt::ReturnKind::Word);
