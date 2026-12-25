// Structured rewrites of functions from 088E8A0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E8A0C {

using namespace gt::game::structured;

// Increments the counter at +0x2A4 of the table entry `index` (a1) of `table` (a0); returns the new count.
void func_088E8A0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 entry = table + index * 4u;
    const u32 count = word(rt, entry + 0x2A4u) + 1u;
    put(rt, entry + 0x2A4u, count);
    give(ctx, count);
}

// Sets the bytes at +0x2B7 and +0x12 of `self` (a0) and, when +0x1C is clear and the record at +0x2E4 exists with
// +4 == 1, the record's byte +3; then tail-jumps to 0x088E7F1C(self).
void func_088E8C88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put8(rt, self + 0x2B7u, 1u);
    put8(rt, self + 0x12u, 1u);
    if (word(rt, self + 0x1Cu) == 0u) {
        const u32 record = word(rt, self + 0x2E4u);
        if (record != 0u && word(rt, self + 4u) == 1u) put8(rt, record + 3u, 1u);
    }
    tail_call(ctx, 0x088E7F1Cu, {self});
}

// Calls the virtual +0x44 of the component at self+0x538; returns 1.
void func_088EB35C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 component = word(rt, self + 0x538u);
    call_virtual(rt, ctx, component, 0x44u, {component});
    give(ctx, 1u);
}

// Under the lock at block+0xEC: clears `count` (a2) bytes at `first` (a1) and, when the object at block+index*4+0x5A8
// exists, copies min(count-1, 0x10) bytes of object+0xB there; then tail-jumps to the unlock.
void func_088EC28C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 block = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 region = block + 0xECu;
    call(rt, ctx, 0x08B344E0u, {region});
    const u32 object = word(rt, block + index * 4u + 0x5A8u);
    if (object != 0u) {
        call(rt, ctx, 0x08B36018u, {first, 0u, count});
        call(rt, ctx, 0x08B7C830u, {first, object + 0xBu, count < 0x11u ? count - 1u : 0x10u});
    }
    tail_call(ctx, 0x08B3457Cu, {region});
}

// True when the signed half at table (self+0x11C) + index*2 is not -1; false when the table is null.
void func_088ECB1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 table = word(rt, self + 0x11Cu);
    if (table == 0u) {
        give(ctx, 1u);
        return;
    }
    const u32 value = static_cast<u32>(s16_at(rt, table + index * 2u)) + 1u;
    give(ctx, value != 0u ? 1u : 0u);
}

// Packs `second` (a2), `third` (a3) and the 4 bytes at self+0x4AC into a frame block and passes it to the virtual
// +0xF4 of the component at self+0x538 as (component, 0, -1, 0xC, block, 0x10).
void func_088ECC74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), second);
    put(rt, frame.at(4u), third);
    for (u32 i = 0u; i != 4u; ++i) put8(rt, frame.at(8u) + i, u8_at(rt, self + 0x4ACu + i));
    const u32 component = word(rt, self + 0x538u);
    call_virtual(rt, ctx, component, 0xF4u, {component, 0u, 0xFFFFFFFFu, 0xCu, frame.at(0u), 0x10u});
}

// Destructor: sets the vtable at self to 0x08CC3970, frees the objects at +0x120 and +0x544, releases +0x118 and +0xAC,
// calls the virtual +4 of +0x114, then resets the holders at +0x1C8 and +0xEC and tail-jumps to reset +0xC4.
void func_088ED12C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 0x120u);
        put(rt, self, 0x08CC3970u);
        if (first != 0u) call(rt, ctx, 0x08B61FC0u, {first});
        const u32 second = word(rt, self + 0x544u);
        if (second != 0u) call(rt, ctx, 0x08B61FC0u, {second});
        const u32 first_owned = word(rt, self + 0x118u);
        if (first_owned != 0u) {
            call(rt, ctx, 0x088EF034u, {first_owned});
            call(rt, ctx, 0x08B64654u, {first_owned});
        }
        const u32 listener = word(rt, self + 0x114u);
        if (listener != 0u) call_virtual(rt, ctx, listener, 4u, {listener});
        const u32 second_owned = word(rt, self + 0xACu);
        if (second_owned != 0u) {
            call(rt, ctx, 0x088EF428u, {second_owned});
            call(rt, ctx, 0x08B64654u, {second_owned});
        }
        call(rt, ctx, 0x08B28DC4u, {self + 0x1C8u});
        call(rt, ctx, 0x08B28DC4u, {self + 0xECu});
    }
    tail_call(ctx, 0x08B28DC4u, {self + 0xC4u});
}

} // namespace st_088E8A0C
} // namespace gt::game

GT_DECOMP(0x088E8A0Cu, gt::game::st_088E8A0C::func_088E8A0C, gt::ReturnKind::Word);
GT_DECOMP(0x088E8C88u, gt::game::st_088E8A0C::func_088E8C88, gt::ReturnKind::Word);
GT_DECOMP(0x088EB35Cu, gt::game::st_088E8A0C::func_088EB35C, gt::ReturnKind::Word);
GT_DECOMP(0x088EC28Cu, gt::game::st_088E8A0C::func_088EC28C, gt::ReturnKind::Word);
GT_DECOMP(0x088ECB1Cu, gt::game::st_088E8A0C::func_088ECB1C, gt::ReturnKind::Word);
GT_DECOMP(0x088ECC74u, gt::game::st_088E8A0C::func_088ECC74, gt::ReturnKind::Word);
GT_DECOMP(0x088ED12Cu, gt::game::st_088E8A0C::func_088ED12C, gt::ReturnKind::Word);
