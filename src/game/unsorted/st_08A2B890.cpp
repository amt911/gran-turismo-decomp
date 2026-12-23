// Structured rewrites of functions from 08A2B890 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A2B890 {

using namespace gt::game::structured;

namespace {

// The value of a script object: virtual +0x3C, after the release build's null check (class name at 0x08CAC378).
static u32 value_of_361(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC378u});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

} // namespace

// Stores in the holder a new integer object made from the global at 0x08D69174. a0 = the holder.
void func_08A2B890(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {temporary, word(rt, 0x08D69174u)});
    if (holder != temporary) call(rt, ctx, guest::holder_reset, {holder, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// Builds a 0x38-byte block and hands it to 0x08A76AB4 for the object at a0, then registers what that holds with 0x08B86FB0.
// Returns a0.
void func_08A2D068(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 name = frame.at(0u);
    call(rt, ctx, 0x08A69B3Cu, {name, 0x08CAC248u});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {block, name});
    put(rt, frame.at(4u), block);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(4u)});
    call(rt, ctx, 0x08A69D68u, {name});
    // The pointer read here is passed on even when it is null, as the original does.
    const u32 object = word(rt, self);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC258u});
    call(rt, ctx, 0x08B86FB0u, {object, 0x08CAC260u, 0x08A4C9A4u});
    give(ctx, self);
}

// Destructor of the object at a0: releases its member (+0x14, owner at +0x18), runs 0x08A780B0 and frees the 0x1C bytes.
void func_08A2D5A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBE6A0u);
        give(ctx, 0x08CBE6A0u);
        const u32 owner = word(rt, self + 0x18u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, self + 0x14u)});
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}

// Set-up of the object at a0: passes a formatted text to its virtual +0x108, keeps a weak reference to what 0x08A76A94
// returns at +0x38 and registers its script members and methods.
void func_08A2D610(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAC2A8u, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A2DAE8u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A2D154u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAC2E8u, 0x08A2D378u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAC2F4u, 0x08A2D434u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CAC2FCu, 0x08A2D840u, 0x08A2D764u});
}

// Formats a text from the object that 0x08A2D338 looks up and stores it in the string holder at a0.
void func_08A2D840(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 found = frame.at(4u);
    const u32 text = frame.at(8u);
    const u32 converted = frame.at(0xCu);
    call(rt, ctx, 0x08A2D338u, {found});
    const u32 object = word(rt, found);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC2A8u});
    const u32 field = call(rt, ctx, 0x08A2D1B8u, {object});
    const u32 value = call(rt, ctx, 0x08B09658u, {field});
    call(rt, ctx, 0x08B85EB8u, {text, value, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {converted, text});
    if (output != converted) call(rt, ctx, guest::holder_reset, {output, word(rt, converted)});
    call(rt, ctx, guest::holder_destroy, {converted});
    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, guest::holder_destroy, {found});
}

// With at least 4 arguments (a2 = count, a3 = array of objects), passes the values of the first four to 0x08B0997C with
// their indices 0-3.
void func_08A2E128(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    if (count < 4) return;
    u32 target = 0u, last_value = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        for (u32 index = 0u; index < 3u; ++index) {
            const u32 object = word(rt, arguments + index * 4u);
            const u32 receiver = word(rt, 0x08CF6648u);
            const u32 value = value_of_361(rt, ctx, object);
            call(rt, ctx, 0x08B0997Cu, {receiver, index, value});
        }
        const u32 object = word(rt, arguments + 0xCu);
        target = word(rt, 0x08CF6648u);
        last_value = value_of_361(rt, ctx, object);
    }
    tail_call(ctx, 0x08B0997Cu, {target, 3u, last_value});
}

// With at least 2 arguments (a2 = count, a3 = array of objects), passes the values of the first two to 0x08B0997C.
void func_08A2E264(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    if (count < 2) return;
    u32 receiver = 0u, first = 0u, second = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 object = word(rt, arguments);
        receiver = word(rt, 0x08CF6648u);
        first = value_of_361(rt, ctx, object);
        second = value_of_361(rt, ctx, word(rt, arguments + 4u));
    }
    tail_call(ctx, 0x08B0997Cu, {receiver, first, second});
}

// Calls 0x08B093C8 with the value of the object at *a3 when the count in a2 is exactly 1, else with 0.
void func_08A2E328(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (count == 1u) {
            value = value_of_361(rt, ctx, word(rt, arguments));
        } else {
            give(ctx, 0x08CF0000u);
        }
    }
    tail_call(ctx, 0x08B093C8u, {word(rt, 0x08CF6648u), value});
}

// Calls 0x08B0A79C with the value of the object at *a3 when the count in a2 is exactly 1, else with 0.
void func_08A2E39C(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (count == 1u) {
            value = value_of_361(rt, ctx, word(rt, arguments));
        } else {
            give(ctx, 0x08CF0000u);
        }
    }
    tail_call(ctx, 0x08B0A79Cu, {word(rt, 0x08CF6648u), value});
}

// With arguments (a2 = count, a3 = array of objects), passes the first value to 0x08B092E4; with exactly 2, also the second
// value to 0x08B092FC.
void func_08A2E410(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    if (count <= 0) return;
    u32 second = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = value_of_361(rt, ctx, word(rt, arguments));
        call(rt, ctx, 0x08B092E4u, {first});
        give(ctx, 2u);
        if (count != 2) return;
        second = value_of_361(rt, ctx, word(rt, arguments + 4u));
    }
    tail_call(ctx, 0x08B092FCu, {second});
}

// With a2 > 0, converts the argument list at a3 into a temporary holder and passes its object's field +0x14 to 0x08B08D30.
void func_08A2E660(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    if (count <= 0) return;
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08A449B8u, {temporary, arguments});
    const u32 receiver = call(rt, ctx, 0x08B0980Cu, {word(rt, 0x08CF6648u)});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC380u});
    call(rt, ctx, 0x08B08D30u, {receiver, word(rt, object + 0x14u)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// With a2 > 0, converts the argument list at a3 into a temporary holder and passes its object's field +0x14 to 0x08B089BC.
void func_08A2E6D4(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    if (count <= 0) return;
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08A449B8u, {temporary, arguments});
    const u32 receiver = call(rt, ctx, 0x08B0980Cu, {word(rt, 0x08CF6648u)});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC380u});
    call(rt, ctx, 0x08B089BCu, {receiver, word(rt, object + 0x14u)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace st_08A2B890
} // namespace gt::game

GT_DECOMP(0x08A2B890u, gt::game::st_08A2B890::func_08A2B890, gt::ReturnKind::Word);
GT_DECOMP(0x08A2D068u, gt::game::st_08A2B890::func_08A2D068, gt::ReturnKind::Word);
GT_DECOMP(0x08A2D5A0u, gt::game::st_08A2B890::func_08A2D5A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A2D610u, gt::game::st_08A2B890::func_08A2D610, gt::ReturnKind::Word);
GT_DECOMP(0x08A2D840u, gt::game::st_08A2B890::func_08A2D840, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E128u, gt::game::st_08A2B890::func_08A2E128, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E264u, gt::game::st_08A2B890::func_08A2E264, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E328u, gt::game::st_08A2B890::func_08A2E328, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E39Cu, gt::game::st_08A2B890::func_08A2E39C, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E410u, gt::game::st_08A2B890::func_08A2E410, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E660u, gt::game::st_08A2B890::func_08A2E660, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E6D4u, gt::game::st_08A2B890::func_08A2E6D4, gt::ReturnKind::Word);
