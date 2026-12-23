// Structured rewrites of functions from 0881FD90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881FD90 {

using namespace gt::game::structured;

// With a1 > 0 (signed), calls the vtable slot +0x3C of the object at *a2 (null check 0x08A5BB7C first) and passes its result
// as a0 to a tail call of 0x0881FAF8; with a1 <= 0 it returns at once (v0 untouched).
void func_0881FD90(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        if (count <= 0) return;
        const u32 object = word(rt, slot);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99294u});
        const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
        give(ctx, result);
    }
    tail_call(ctx, 0x0881FAF8u, {given(ctx)});
}

// Registers five natives of a script class: 0x08B86FB0(this[0], name, function) for each of the five name/function pairs,
// re-reading this[0] each time and running the null check 0x08A5BB7C on it; the fifth registration is the tail call.
void func_088213BC(Runtime &rt, AllegrexContext &ctx) {
    static constexpr u32 kName[5] = {0x08C995FCu, 0x08C9960Cu, 0x08C99620u, 0x08C99638u, 0x08C99650u};
    static constexpr u32 kFunction[5] = {0x088214CCu, 0x08821514u, 0x088216C0u, 0x08821C4Cu, 0x0882160Cu};
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        for (unsigned i = 0u; i < 5u; ++i) {
            const u32 object = word(rt, self);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C995F4u});
            if (i == 4u) break;
            call(rt, ctx, 0x08B86FB0u, {object, kName[i], kFunction[i]});
        }
    }
    tail_call(ctx, 0x08B86FB0u, {word(rt, self), kName[4], kFunction[4]});
}

// Advances the cursor at object+0x18 by 8: when that is not the slot at a1, resets the cursor from the slot's word
// (guest::holder_reset); then passes 0x088294D0(object) and (word(slot) ? word(slot)+0x14 : 0) to a tail call of 0x0885EFE0,
// with v1 = word(slot).
void func_088294D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 cursor = word(rt, object + 0x18u) + 0x8u;
        if (cursor != slot) call(rt, ctx, guest::holder_reset, {cursor, word(rt, slot)});
        const u32 node = call(rt, ctx, 0x088294D0u, {object});
        const u32 value = word(rt, slot);
        tail_call(ctx, 0x0885EFE0u, {node, value != 0u ? value + 0x14u : 0u});
    }
}

// Like 0x088294D8 with the cursor advanced by 0xC, the offset 0x18 for the non-zero slot and the tail call 0x0885EFEC.
void func_08829538(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 cursor = word(rt, object + 0x18u) + 0xCu;
        if (cursor != slot) call(rt, ctx, guest::holder_reset, {cursor, word(rt, slot)});
        const u32 node = call(rt, ctx, 0x088294D0u, {object});
        const u32 value = word(rt, slot);
        tail_call(ctx, 0x0885EFECu, {node, value != 0u ? value + 0x18u : 0u});
    }
}

// When a2 > 0 (signed): fills a stack holder with 0x088297A8(holder), takes its object (null check 0x08A5BB7C), gets
// 0x088294D0(object), destroys the holder (guest::holder_destroy) and passes the result with a1 = 0 to 0x0885E18C.
void func_088298E8(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0u);
    if (count <= 0) return;
    call(rt, ctx, 0x088297A8u, {holder});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 item = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    call(rt, ctx, 0x0885E18Cu, {item, 0u});
}

// If a2 < 2 (signed) returns at once. Otherwise: takes an item from a stack holder via 0x088297A8/0x088294D0 (null checks
// with 0x08A5BB7C), and if *a3 is set, a second item via 0x08847008/0x08846E50; then calls vtable+0x3C of the object at a3+4
// and finally 0x0885F844(item, second item or 0, that result).
void func_0882B5AC(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count < 2) return;
    const u32 probe = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {probe});
    const u32 object = word(rt, probe);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 item = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, guest::holder_destroy, {probe});
    u32 second = 0u;
    if (word(rt, pair) != 0u) {
        const u32 inner_slot = frame.at(0u);
        call(rt, ctx, 0x08847008u, {inner_slot, pair});
        const u32 inner = word(rt, inner_slot);
        if (inner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A30Cu});
        second = call(rt, ctx, 0x08846E50u, {inner});
        call(rt, ctx, guest::holder_destroy, {inner_slot});
    }
    const u32 target = word(rt, pair + 4u);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2B4u});
    const u32 result = call_virtual(rt, ctx, target, 0x3Cu, {target});
    call(rt, ctx, 0x0885F844u, {item, second, result});
}

// Sets the object's vtable to 0x08CBBBC0 and clears +0x14; if the entry at +0x1C is set, calls its vtable slot 0 with
// (entry, word(object+0x18)) and clears both words; then tail-calls 0x08A2A4B0(object).
void func_0882C16C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CBBBC0u);
        give(ctx, 0x08CBBBC0u);
        put(rt, object + 0x14u, 0u);
        const u32 entry = word(rt, object + 0x1Cu);
        if (entry != 0u) {
            call_virtual(rt, ctx, entry, 0u, {entry, word(rt, object + 0x18u)});
            put(rt, object + 0x1Cu, 0u);
            put(rt, object + 0x18u, 0u);
        }
        give(ctx, 0x08CBBBC0u);
    }
    tail_call(ctx, 0x08A2A4B0u, {object});
}

// Same initialisation as 0x0882C16C (vtable 0x08CBBBC0, +0x14 cleared, entry at +0x1C released through its vtable slot 0),
// then tail-calls 0x08A2A4B0(object).
void func_0882C1D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CBBBC0u);
        give(ctx, 0x08CBBBC0u);
        put(rt, object + 0x14u, 0u);
        const u32 entry = word(rt, object + 0x1Cu);
        if (entry != 0u) {
            call_virtual(rt, ctx, entry, 0u, {entry, word(rt, object + 0x18u)});
            put(rt, object + 0x1Cu, 0u);
            put(rt, object + 0x18u, 0u);
        }
        give(ctx, 0x08CBBBC0u);
    }
    tail_call(ctx, 0x08A2A4B0u, {object});
}

// Calls 0x08A0F560(target, source); when source is not null, copies its float +0x84 and bytes +0x80, +0x81 into the target
// and clears the target's word +0x78.
void func_08835168(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A0F560u, {target, source});
    if (source == 0u) return;
    const float value = float_at(rt, source + 0x84u);
    const u32 byte_80 = u8_at(rt, source + 0x80u);
    const u32 byte_81 = u8_at(rt, source + 0x81u);
    put_float(rt, target + 0x84u, value);
    put8(rt, target + 0x80u, byte_80);
    put8(rt, target + 0x81u, byte_81);
    put(rt, target + 0x78u, 0u);
}

// Calls 0x08A0FD20(out, 0x08CF6ED8), then tail-calls 0x08835334(out, source).
void func_088354AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A0FD20u, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08835334u, {out, source});
}

// Initialises the object at a0: 0x08A0FDD8(object), vtable 0x08CBDDE8, +0x38 = 0x08CBDFB4, +0x78 = 0, 0x08829680(object+0x7C,
// 0x08CF6ED8), float +0x84 = 4.0, bytes +0x80 and +0x81 = 0.
void func_08835550(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A0FDD8u, {object});
    put(rt, object, 0x08CBDDE8u);
    put(rt, object + 0x38u, 0x08CBDFB4u);
    put(rt, object + 0x78u, 0u);
    call(rt, ctx, 0x08829680u, {object + 0x7Cu, 0x08CF6ED8u});
    put_float(rt, object + 0x84u, 4.0f);
    put8(rt, object + 0x80u, 0u);
    put8(rt, object + 0x81u, 0u);
}

} // namespace st_0881FD90
} // namespace gt::game

GT_DECOMP(0x0881FD90u, gt::game::st_0881FD90::func_0881FD90, gt::ReturnKind::Word);
GT_DECOMP(0x088213BCu, gt::game::st_0881FD90::func_088213BC, gt::ReturnKind::Word);
GT_DECOMP(0x088294D8u, gt::game::st_0881FD90::func_088294D8, gt::ReturnKind::Word);
GT_DECOMP(0x08829538u, gt::game::st_0881FD90::func_08829538, gt::ReturnKind::Word);
GT_DECOMP(0x088298E8u, gt::game::st_0881FD90::func_088298E8, gt::ReturnKind::Word);
GT_DECOMP(0x0882B5ACu, gt::game::st_0881FD90::func_0882B5AC, gt::ReturnKind::Word);
GT_DECOMP(0x0882C16Cu, gt::game::st_0881FD90::func_0882C16C, gt::ReturnKind::Word);
GT_DECOMP(0x0882C1D0u, gt::game::st_0881FD90::func_0882C1D0, gt::ReturnKind::Word);
GT_DECOMP(0x08835168u, gt::game::st_0881FD90::func_08835168, gt::ReturnKind::Word);
GT_DECOMP(0x088354ACu, gt::game::st_0881FD90::func_088354AC, gt::ReturnKind::Void);
GT_DECOMP(0x08835550u, gt::game::st_0881FD90::func_08835550, gt::ReturnKind::Word);
