// Structured rewrites of functions from 08B826A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B826A0 {

using namespace gt::game::structured;

// When the word at 0x08D72E4C is 1, frees the handle at 0x08D740D8 and the three at 0x08D740EC with 0x08C7ABB8(handle, 1),
// then clears three words; answers 0x80440002 unless it ran, then 0.
void func_08B82FFC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0x80440002u;
    if (word(rt, 0x08D72E4Cu) == 1u) {
        call(rt, ctx, 0x08C7ABB8u, {word(rt, 0x08D740D8u), 1u});
        const u32 table = 0x08D740ECu;
        call(rt, ctx, 0x08C7ABB8u, {word(rt, table), 1u});
        call(rt, ctx, 0x08C7ABB8u, {word(rt, table + 4u), 1u});
        call(rt, ctx, 0x08C7ABB8u, {word(rt, table + 8u), 1u});
        put(rt, 0x08D740E4u, 0u);
        put(rt, 0x08D72E4Cu, 0u);
        put(rt, 0x08D740E0u, 0u);
        result = 0u;
    }
    give(ctx, result);
}

// Answers 0x80420100 while 0x08D740F8 is 0, 0x80420005 when `address` is 0 or not 64-aligned, else the result of
// 0x08C7B058(0x08D74100, address, size, flags).
void func_08B83C84(Runtime &rt, AllegrexContext &ctx) {
    const u32 address = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    const u32 flags = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, 0x08D740F8u) == 0u) {
        give(ctx, 0x80420100u);
        return;
    }
    if (address == 0u || (address & 0x3Fu) != 0u) {
        give(ctx, 0x80420005u);
        return;
    }
    call(rt, ctx, 0x08C7B058u, {0x08D74100u, address, size, flags});
}

// Deleting destructor of `object`: installs the vtable 0x08CB6FE0, releases the 26 pointers object+0xA0..+0x3C and the one at
// +0x38 with 0x08A5B930 when non-zero, calls 0x08A7D4E4(object), then tail-calls 0x08A5BC54(object, 0xA4, 4).
void func_08B85D54(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CB6FE0u);
        if (object + 0x3Cu != 0u && object + 0x3Cu != object + 0xA4u) {
            for (u32 i = 0u, cursor = object + 0xA0u; i < 0x1Au; ++i, cursor -= 4u) {
                const u32 pointer = word(rt, cursor);
                if (pointer != 0u) call(rt, ctx, guest::object_release_weak, {pointer});
            }
        }
        const u32 last = word(rt, object + 0x38u);
        if (last != 0u) call(rt, ctx, guest::object_release_weak, {last});
        call(rt, ctx, 0x08A7D4E4u, {object});
    }
    tail_call(ctx, 0x08A5BC54u, {object, 0xA4u, 4u});
}

// Resizes the string embedded at self+0x14 to `size` with fill byte 0 (tail call to 0x08B86674).
void func_08B866FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 1);
    tail_call(ctx, 0x08B86674u, {argument(ctx, 0) + 0x14u, size, 0u});
}

// Calls virtual slot 0x160 of the object at holder+0x14 (checking it with 0x08A5BB7C(0x08C97DC4)).
void func_08B86CEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DC4u});
    call_virtual(rt, ctx, object, 0x160u, {object});
}

// Calls virtual slot 0x164 of the object at holder+0x14 (checking it with 0x08A5BB7C(0x08C97DC4)).
void func_08B86D30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DC4u});
    call_virtual(rt, ctx, object, 0x164u, {object});
}

} // namespace st_08B826A0
} // namespace gt::game

GT_DECOMP(0x08B82FFCu, gt::game::st_08B826A0::func_08B82FFC, gt::ReturnKind::Word);
GT_DECOMP(0x08B83C84u, gt::game::st_08B826A0::func_08B83C84, gt::ReturnKind::Word);
GT_DECOMP(0x08B85D54u, gt::game::st_08B826A0::func_08B85D54, gt::ReturnKind::Word);
GT_DECOMP(0x08B866FCu, gt::game::st_08B826A0::func_08B866FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B86CECu, gt::game::st_08B826A0::func_08B86CEC, gt::ReturnKind::Word);
GT_DECOMP(0x08B86D30u, gt::game::st_08B826A0::func_08B86D30, gt::ReturnKind::Word);
