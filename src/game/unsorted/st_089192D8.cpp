// Structured rewrites of functions from 089192D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089192D8 {

using namespace gt::game::structured;

// (a0 = object, arg1, arg3 = value): 0x089261BC picks between the 3 and 0xC data blocks of 0x089277A4(word(object+0x1E0), kind);
// copies the 0x1D0 bytes at source+0x10 to object+0x10, then the four floats at object+0x50 to object+0x1E4. v0 = object+0x50.
void func_089192D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg3 = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 choice = call(rt, ctx, 0x089261BCu, {object, arg1, arg3});
    u32 source;
    if (choice != 0u) {
        source = call(rt, ctx, 0x089277A4u, {word(rt, object + 0x1E0u), 0x3u});
    } else {
        source = call(rt, ctx, 0x089277A4u, {word(rt, object + 0x1E0u), 0xCu});
    }
    for (u32 offset = 0x10u; offset != 0x1E0u; offset += 0x10u) {
        const u32 first = word(rt, source + offset);
        const u32 second = word(rt, source + offset + 0x4u);
        const u32 third = word(rt, source + offset + 0x8u);
        const u32 fourth = word(rt, source + offset + 0xCu);
        put(rt, object + offset, first);
        put(rt, object + offset + 0x4u, second);
        put(rt, object + offset + 0x8u, third);
        put(rt, object + offset + 0xCu, fourth);
    }
    const u32 floats = object + 0x50u;
    const u32 copy = object + 0x1E4u;
    put_float(rt, copy, float_at(rt, floats));
    put_float(rt, copy + 0x4u, float_at(rt, floats + 0x4u));
    put_float(rt, copy + 0x8u, float_at(rt, floats + 0x8u));
    put_float(rt, copy + 0xCu, float_at(rt, floats + 0xCu));
    give(ctx, floats);
}

// (a0 = object): runs 0x08926C2C(object), then stores 10.0f at object+0xA8; v0 is the call's result.
void func_0891A508(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08926C2Cu, {self});
    put_float(rt, self + 0xA8u, 10.0f);
    give_float(ctx, 10.0f);
}

// (a0 = object): virtual call slot 0x44 of the object with (object), then tail-calls 0x089262EC with word(object+0x1F8).
void func_0891A660(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call_virtual(rt, ctx, self, 0x44u, {self});
    tail_call(ctx, 0x089262ECu, {word(rt, self + 0x1F8u)});
}

// (a0 = owner): tail-calls virtual slot 0x14 on the member pointer at owner+0x1FC with the same arguments.
void func_0891C64C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 0x1FCu);
    const u32 table = word(rt, member);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x14u), {member, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// (a0 = owner): tail-calls virtual slot 0x1C on the member pointer at owner+0x1FC with the same arguments.
void func_0891C660(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 0x1FCu);
    const u32 table = word(rt, member);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x1Cu), {member, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// (a0 = owner): if the member pointer at owner+0x1FC is null, returns it (v0 = 0); else tail-calls its virtual slot 0x38.
void func_0891C67C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x1FCu);
    if (object == 0u) {
        give(ctx, object);
        return;
    }
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x38u), {object});
}

// (a0 = this): 0x08926C2C(this), then this+0x224 = -1, byte +0x22C = 0, +0x218 = +0x21C = +0x228 = 0; v0 = -1.
void func_0891C724(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08926C2Cu, {self});
    put(rt, self + 0x224u, 0xFFFFFFFFu);
    put8(rt, self + 0x22Cu, 0u);
    put(rt, self + 0x218u, 0u);
    put(rt, self + 0x21Cu, 0u);
    put(rt, self + 0x228u, 0u);
    give(ctx, 0xFFFFFFFFu);
}

// (a0 = object): 0x08926C2C(object), then clears three records at +0x1F8, +0x204, +0x210 (third +8 = 1.0f) and +0x238, +0x23C; v0 = object+0x1F8.
void func_0891C840(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08926C2Cu, {self});
    const u32 first = self + 0x1F8u;
    const u32 second = self + 0x204u;
    const u32 third = self + 0x210u;
    put(rt, first + 8u, 0u);
    put(rt, first + 4u, 0u);
    put(rt, second + 8u, 0u);
    put(rt, second + 4u, 0u);
    put_float(rt, third + 8u, 1.0f);
    put(rt, third + 4u, 0u);
    put(rt, first, 0u);
    put(rt, second, 0u);
    put(rt, self + 0x23Cu, 0u);
    put(rt, third, 0u);
    put(rt, self + 0x238u, 0u);
    give(ctx, first);
    give_float(ctx, 1.0f);
}

// (a0 = object): 0x08926D60(object), vtable 0x08CC5D70 at +0, fields zeroed, 46.0f at +0x210, -1 at +0x224; v0 = -1.
void func_0891E198(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08926D60u, {self});
    put(rt, self, 0x08CC5D70u);
    put(rt, self + 0x1F8u, 0u);
    put(rt, self + 0x200u, 0u);
    put(rt, self + 0x1FCu, 0u);
    put(rt, self + 0x204u, 0u);
    put(rt, self + 0x20Cu, 0u);
    put(rt, self + 0x208u, 0u);
    put_float(rt, self + 0x210u, 46.0f);
    put(rt, self + 0x224u, 0xFFFFFFFFu);
    put(rt, self + 0x230u, 0u);
    put(rt, self + 0x214u, 0u);
    put(rt, self + 0x218u, 0u);
    put(rt, self + 0x21Cu, 0u);
    put(rt, self + 0x220u, 0u);
    put(rt, self + 0x228u, 0u);
    put8(rt, self + 0x22Cu, 0u);
    put(rt, self + 0x234u, 0u);
    put(rt, self + 0x238u, 0u);
    give_float(ctx, 46.0f);
    give(ctx, 0xFFFFFFFFu);
}

// (a0 = this, arg1, arg2 = b, arg3 = c, arg4 = d): base constructor 0x08925FE4(this, arg1), vtable 0x08CC5E80 at +0, +0xC = d, +0x8 = c, +0x10 = b.
void func_0891FC34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    const u32 c = argument(ctx, 3);
    const u32 d = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08925FE4u, {self, arg1, b, c, d});
    put(rt, self + 0xCu, d);
    put(rt, self, 0x08CC5E80u);
    put(rt, self + 0x8u, c);
    put(rt, self + 0x10u, b);
    give(ctx, 0x08CC5E80u);
}

// (a0 = self, arg1..arg3, arg4): 0x08925FE4(self, arg1, arg2, arg3), vtable 0x08CC5E80 at +0,
// +0xC = arg4, +0x8 = arg3, +0x10 = arg2; v0 = 0x08CC5E80.
void func_08920154(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08925FE4u, {self, arg1, arg2, arg3});
    put(rt, self + 0xCu, arg4);
    put(rt, self, 0x08CC5E80u);
    put(rt, self + 0x8u, arg3);
    put(rt, self + 0x10u, arg2);
    give(ctx, 0x08CC5E80u);
}

// (a0 = self, arg1, arg2 = value): base constructor 0x08925FE4(self, arg1), then +8 = value and vtable 0x08CC5FA0 at +0; v0 = 0x08CC5FA0.
void func_089203D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    call(rt, ctx, 0x08925FE4u, {self, arg1});
    put(rt, self + 0x8u, value);
    put(rt, self, 0x08CC5FA0u);
    give(ctx, 0x08CC5FA0u);
}

} // namespace st_089192D8
} // namespace gt::game

GT_DECOMP(0x089192D8u, gt::game::st_089192D8::func_089192D8, gt::ReturnKind::Word);
GT_DECOMP(0x0891A508u, gt::game::st_089192D8::func_0891A508, gt::ReturnKind::Word);
GT_DECOMP(0x0891A660u, gt::game::st_089192D8::func_0891A660, gt::ReturnKind::Word);
GT_DECOMP(0x0891C64Cu, gt::game::st_089192D8::func_0891C64C, gt::ReturnKind::Word);
GT_DECOMP(0x0891C660u, gt::game::st_089192D8::func_0891C660, gt::ReturnKind::Word);
GT_DECOMP(0x0891C67Cu, gt::game::st_089192D8::func_0891C67C, gt::ReturnKind::Word);
GT_DECOMP(0x0891C724u, gt::game::st_089192D8::func_0891C724, gt::ReturnKind::Word);
GT_DECOMP(0x0891C840u, gt::game::st_089192D8::func_0891C840, gt::ReturnKind::Word);
GT_DECOMP(0x0891E198u, gt::game::st_089192D8::func_0891E198, gt::ReturnKind::Word);
GT_DECOMP(0x0891FC34u, gt::game::st_089192D8::func_0891FC34, gt::ReturnKind::Void);
GT_DECOMP(0x08920154u, gt::game::st_089192D8::func_08920154, gt::ReturnKind::Word);
GT_DECOMP(0x089203D8u, gt::game::st_089192D8::func_089203D8, gt::ReturnKind::Word);
