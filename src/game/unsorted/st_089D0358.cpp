// Structured rewrites of functions from 089D0358 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089D0358 {

using namespace gt::game::structured;

// Asks 0x08C03524 for an object and, while its field_14 is zero, hands self on to 0x089959D4.
void func_089D0358(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08C03524u, {self});
        if (word(rt, object + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089959D4u, {self});
}

// (destination, unused, mode, source handle): mode 0 assigns destination a new float object made from the float at +0x138 of the
// object from 0x089CD62C; mode 1 stores two virtual +0x54 results of the source object at +0x138 and +0x13C of that object.
void func_089D15E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 temporary = frame.at(0u);
    const u32 holder = frame.at(4u);
    if (mode == 0u) {
        call(rt, ctx, 0x089CD62Cu, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
        call(rt, ctx, guest::new_float_object, {temporary}, {float_at(rt, object + 0x138u)});
        const u32 created = word(rt, temporary);
        if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, created});
        call(rt, ctx, guest::holder_destroy, {temporary});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x089CD62Cu, {holder});
    for (u32 offset = 0x138u; offset <= 0x13Cu; offset += 4u) {
        const u32 owner = word(rt, holder);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA697Cu});
        const u32 method = word(rt, word(rt, object) + 0x54u);
        give(ctx, method);
        const float value = call_float(rt, ctx, method, {object});
        put_float(rt, owner + offset, value);
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Calls 0x089D31C0 on the global object pointer at 0x08CF4F8C.
void func_089D3CB0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089D31C0u, {word(rt, 0x08CF4F8Cu)});
}

// Calls 0x089D4D10 with (1, 0xFFFF).
void func_089D4D60(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089D4D10u, {1u, 0xFFFFu});
}

// Calls 0x089D4D6C on the global object pointer at 0x08CF5170.
void func_089D4E34(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089D4D6Cu, {word(rt, 0x08CF5170u)});
}

// Calls 0x089D50BC with (1, 0xFFFF).
void func_089D510C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089D50BCu, {1u, 0xFFFFu});
}

// Calls 0x089D52D0 on the global object pointer at 0x08CF518C.
void func_089D53B0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089D52D0u, {word(rt, 0x08CF518Cu)});
}

// Calls 0x089D551C with (1, 0xFFFF).
void func_089D556C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089D551Cu, {1u, 0xFFFFu});
}

// Calls 0x089D5970 on the global object pointer at 0x08CF51A8.
void func_089D5A84(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089D5970u, {word(rt, 0x08CF51A8u)});
}

// Calls 0x089D5C34 with (1, 0xFFFF).
void func_089D5C84(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089D5C34u, {1u, 0xFFFFu});
}

// (target, key): 0x089D5DF4 makes a value object for the key; its node at +0x24, if the node's +4 is set, is turned by
// 0x08A76AAC into a second object, which is assigned to target.
void func_089D60F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 first = frame.at(0u);
    const u32 node_slot = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x089D5DF4u, {first, key});
    const u32 value = word(rt, first);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6E2Cu});
    u32 node = word(rt, value + 0x24u);
    if (node != 0u) {
        const u32 field_4 = word(rt, node + 4u);
        give(ctx, field_4);
        if (field_4 == 0u) node = 0u;
    }
    put(rt, node_slot, node);
    call(rt, ctx, 0x08A76AACu, {second, node_slot});
    if (target != second) call(rt, ctx, guest::holder_reset, {target, word(rt, second)});
    call(rt, ctx, guest::holder_destroy, {second});
    call(rt, ctx, guest::holder_destroy, {first});
}

// Calls 0x089D64B8 on the global object pointer at 0x08CF51C4.
void func_089D6608(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089D64B8u, {word(rt, 0x08CF51C4u)});
}

} // namespace st_089D0358
} // namespace gt::game

GT_DECOMP(0x089D0358u, gt::game::st_089D0358::func_089D0358, gt::ReturnKind::Word);
GT_DECOMP(0x089D15E0u, gt::game::st_089D0358::func_089D15E0, gt::ReturnKind::Word);
GT_DECOMP(0x089D3CB0u, gt::game::st_089D0358::func_089D3CB0, gt::ReturnKind::Word);
GT_DECOMP(0x089D4D60u, gt::game::st_089D0358::func_089D4D60, gt::ReturnKind::Word);
GT_DECOMP(0x089D4E34u, gt::game::st_089D0358::func_089D4E34, gt::ReturnKind::Word);
GT_DECOMP(0x089D510Cu, gt::game::st_089D0358::func_089D510C, gt::ReturnKind::Word);
GT_DECOMP(0x089D53B0u, gt::game::st_089D0358::func_089D53B0, gt::ReturnKind::Word);
GT_DECOMP(0x089D556Cu, gt::game::st_089D0358::func_089D556C, gt::ReturnKind::Word);
GT_DECOMP(0x089D5A84u, gt::game::st_089D0358::func_089D5A84, gt::ReturnKind::Word);
GT_DECOMP(0x089D5C84u, gt::game::st_089D0358::func_089D5C84, gt::ReturnKind::Word);
GT_DECOMP(0x089D60F4u, gt::game::st_089D0358::func_089D60F4, gt::ReturnKind::Word);
GT_DECOMP(0x089D6608u, gt::game::st_089D0358::func_089D6608, gt::ReturnKind::Word);
