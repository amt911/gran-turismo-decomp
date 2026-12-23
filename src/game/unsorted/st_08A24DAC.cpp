// Structured rewrites of functions from 08A24DAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A24DAC {

using namespace gt::game::structured;

namespace {

// Wraps `value` in a new boolean object held in the temporary holder `slot`, assigns it to the holder `target` and
// destroys the temporary.
static void assign_bool_582(Runtime &rt, AllegrexContext &ctx, u32 target, u32 slot, u32 value) {
    call(rt, ctx, guest::new_bool_object, {slot, value});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Stores the base vtable in the object, releases the singleton at 0x08CF6648 when it exists and its flag byte at
// 0x08CF664C is set, and goes on in 0x08A780B0(object).
static void destroy_with_singleton_582(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        give(ctx, 0x08CBE590u);
        put(rt, object, 0x08CBE590u);
        const u32 singleton = word(rt, 0x08CF6648u);
        if (singleton != 0u) {
            const u32 flag = u8_at(rt, 0x08CF664Cu);
            give(ctx, flag);
            if (flag != 0u) {
                call(rt, ctx, 0x08B097ACu, {singleton});
                call(rt, ctx, 0x08B64654u, {singleton});
                put(rt, 0x08CF6648u, 0u);
                put8(rt, 0x08CF664Cu, 0u);
            }
        }
    }
    tail_call(ctx, 0x08A780B0u, {object});
}

} // namespace

// Constructor of the object: builds the members at +0, +0x10 and +0x34, sets the defaults, puts the result of
// 0x08ABB9E8(0) at +0x58 and points both list members back at the object.
void func_08A24DAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AB9270u, {object});
    call(rt, ctx, 0x08AB9284u, {object + 0x10u});
    call(rt, ctx, 0x08AB9284u, {object + 0x34u});
    put(rt, object + 0x68u, 0x08D74FDCu);
    put_float(rt, object + 0x88u, 1.0f);
    put(rt, object + 0x58u, 0u);
    put(rt, object + 0x5Cu, 0u);
    put(rt, object + 0x60u, 0u);
    put(rt, object + 0x64u, 0x08D74FDCu);
    put(rt, object + 0x6Cu, 0u);
    put(rt, object + 0x70u, 0u);
    put_float(rt, object + 0x74u, 1.0f);
    put(rt, object + 0x78u, 0u);
    put_float(rt, object + 0x7Cu, 1.0f);
    put_float(rt, object + 0x80u, 1.0f);
    put(rt, object + 0x84u, 0u);
    give(ctx, 0x08D74FDCu);
    const u32 member = call(rt, ctx, 0x08ABB9E8u, {0u});
    put(rt, object + 0x58u, member);
    put(rt, object + 0x20u, object);
    put(rt, object + 0x44u, object);
}

// Constructor: runs the base 0x08B28DCC(object) and clears the fields from +0x28 to +0x34.
void func_08A26D30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B28DCCu, {object});
    put(rt, object + 0x34u, 0u);
    put(rt, object + 0x28u, 0u);
    put8(rt, object + 0x2Cu, 0u);
    put8(rt, object + 0x2Du, 0u);
    put(rt, object + 0x30u, 0u);
}

// Runs the callback at object+0x30 (if any), then under the object's lock records its answer at +0x2D, arms the
// time at +0x34 when the answer is nonzero and marks +0x2C.
void func_08A2703C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 callback = word(rt, object + 0x30u);
        give(ctx, callback);
        u32 answer = 0u;
        if (callback != 0u) answer = call_pointer(rt, ctx, callback, {object, argument(ctx, 1)});
        call(rt, ctx, guest::heap_lock, {object});
        put8(rt, object + 0x2Du, answer);
        if (answer != 0u) put(rt, object + 0x34u, 0x000F4240u);
        give(ctx, 1u);
        put8(rt, object + 0x2Cu, 1u);
    }
    tail_call(ctx, guest::heap_unlock, {object});
}

// Takes the settings record reached from the object, refreshes it when its byte +4 is set, and stores the value of
// 0x08B327AC(0x08D69170, 0) as a boolean object in the holder `object`.
void func_08A2B5DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = call(rt, ctx, 0x08B0979Cu, {object});
    const u32 record = call(rt, ctx, 0x08B09A04u, {owner});
    if (u8_at(rt, record + 4u) != 0u) call(rt, ctx, 0x08B3027Cu, {record});
    const u32 value = call(rt, ctx, 0x08B327ACu, {0x08D69170u, 0u});
    assign_bool_582(rt, ctx, object, frame.at(0u), value);
}

// One-time setup of the static entry at 0x08CF65B0, guarded by the byte at 0x08CF65A8; returns the entry.
void func_08A2C248(Runtime &rt, AllegrexContext &ctx) {
    const u32 guard = 0x08CF65A8u;
    const u32 entry = 0x08CF65B0u;
    GuestFrame frame(ctx, 0x10u);
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        call(rt, ctx, 0x08AA3034u, {entry});
        call(rt, ctx, 0x08B64494u, {guard});
        call(rt, ctx, 0x08B77B1Cu, {0x08A2C240u});
    }
    give(ctx, entry);
}

// Copies the static data at 0x08CF6ED8 into `out` with 0x08A76AB4, then goes on in 0x08A2D22C(out, source).
void func_08A2D338(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A2D22Cu, {out, source});
}

// Constructor of the object (vtable 0x08CBE590) that also creates the singleton at 0x08CF6648 the first time.
void func_08A2DE64(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, 0x08CBE590u);
    const u32 existing = word(rt, 0x08CF6648u);
    give(ctx, existing);
    if (existing == 0u) {
        const u32 singleton = call(rt, ctx, 0x08B62344u, {8u});
        call(rt, ctx, 0x08B0ACDCu, {singleton});
        put(rt, 0x08CF6648u, singleton);
        put8(rt, 0x08CF664Cu, 1u);
        give(ctx, 0x08CF0000u);
    }
}

// Destructor of the object: drops the singleton if it was created, then 0x08A780B0(object).
void func_08A2E748(Runtime &rt, AllegrexContext &ctx) {
    destroy_with_singleton_582(rt, ctx);
}

// Destructor of the object, the same code as 0x08A2E748: drops the singleton, then 0x08A780B0(object).
void func_08A2E7C4(Runtime &rt, AllegrexContext &ctx) {
    destroy_with_singleton_582(rt, ctx);
}

// Stores a boolean object in the holder a0. With mode (a2) 1 the value is looked up by the key that the object in the
// holder a3 gives (virtual +0x3C), otherwise by key 0.
void func_08A2F1C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    u32 key = 0u;
    u32 slot = frame.at(0u);
    give(ctx, 1u);
    if (mode == 1u) {
        const u32 source = word(rt, holder);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC378u, 0u});
        key = call_virtual(rt, ctx, source, 0x3Cu, {source, 0u});
        slot = frame.at(4u);
    }
    const u32 value = call(rt, ctx, 0x08B0A83Cu, {word(rt, 0x08CF6648u), key});
    assign_bool_582(rt, ctx, target, slot, value);
}

// Stores byte +6 of the singleton's settings record as a boolean object in the holder a0.
void func_08A30918(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 0x08CF0000u);
    const u32 record = call(rt, ctx, 0x08B09A04u, {word(rt, 0x08CF6648u)});
    assign_bool_582(rt, ctx, target, frame.at(0u), u8_at(rt, record + 6u));
}

// Stores the value of 0x08B31AB4(0x08D69170) as a boolean object in the holder a0.
void func_08A30D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 value = call(rt, ctx, 0x08B31AB4u, {0x08D69170u});
    assign_bool_582(rt, ctx, target, frame.at(0u), value);
}

} // namespace st_08A24DAC
} // namespace gt::game

GT_DECOMP(0x08A24DACu, gt::game::st_08A24DAC::func_08A24DAC, gt::ReturnKind::Word);
GT_DECOMP(0x08A26D30u, gt::game::st_08A24DAC::func_08A26D30, gt::ReturnKind::Word);
GT_DECOMP(0x08A2703Cu, gt::game::st_08A24DAC::func_08A2703C, gt::ReturnKind::Word);
GT_DECOMP(0x08A2B5DCu, gt::game::st_08A24DAC::func_08A2B5DC, gt::ReturnKind::Word);
GT_DECOMP(0x08A2C248u, gt::game::st_08A24DAC::func_08A2C248, gt::ReturnKind::Word);
GT_DECOMP(0x08A2D338u, gt::game::st_08A24DAC::func_08A2D338, gt::ReturnKind::Void);
GT_DECOMP(0x08A2DE64u, gt::game::st_08A24DAC::func_08A2DE64, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E748u, gt::game::st_08A24DAC::func_08A2E748, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E7C4u, gt::game::st_08A24DAC::func_08A2E7C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A2F1C8u, gt::game::st_08A24DAC::func_08A2F1C8, gt::ReturnKind::Word);
GT_DECOMP(0x08A30918u, gt::game::st_08A24DAC::func_08A30918, gt::ReturnKind::Word);
GT_DECOMP(0x08A30D5Cu, gt::game::st_08A24DAC::func_08A30D5C, gt::ReturnKind::Word);
