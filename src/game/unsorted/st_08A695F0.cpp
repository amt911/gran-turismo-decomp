// Structured rewrites of functions from 08A695F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A695F0 {

using namespace gt::game::structured;

// Forwards the constants 1 and 0xFFFF to 0x08A695A0.
void func_08A695F0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A695A0u, {1u, 0xFFFFu});
}

// Loads the field at +0x14 of the object, then the word at +4 of that field, and forwards it to 0x08B77BF4.
void func_08A695FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 field = word(rt, argument(ctx, 0) + 0x14u);
    const u32 inner = word(rt, field + 4u);
    give(ctx, field);
    tail_call(ctx, 0x08B77BF4u, {inner});
}

// Creates a value through 0x08AACAF8(table 0x08CFF060), stores it at self, and when non-null hands it to 0x08A69638.
void func_08A69654(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = call(rt, ctx, 0x08AACAF8u, {0x08CFF060u});
    put(rt, self, value);
    give(ctx, value);
    if (value != 0u) tail_call(ctx, 0x08A69638u, {value});
}

// Stores the node into the slot and takes a reference on it (0x08A69638) when it is not null.
void func_08A69798(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = argument(ctx, 1);
    put(rt, argument(ctx, 0), node);
    if (node != 0u) tail_call(ctx, 0x08A69638u, {node});
}

// Stores the node into the slot and takes a reference on it (0x08A69638) when it is not null.
void func_08A697B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = argument(ctx, 1);
    put(rt, argument(ctx, 0), node);
    if (node != 0u) tail_call(ctx, 0x08A69638u, {node});
}

// Builds a value from holder->+0 (via its virtual +0x5C into frame +4), wraps a 0x18-byte block constructed with it (vtable
// 0x08CB6B88, 0x08A6972C at +0x14) in a temporary holder (0x08A76AB4 / 0x08A76ABC), destroys the temporary and the frame
// value, and returns result.
void func_08A69D84(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = frame.at(4u);
    const u32 temporary = frame.at(8u);
    u32 object = word(rt, holder);
    if (object == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CB044Cu});
        object = word(rt, holder);
    }
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x5Cu);
    give(ctx, method);
    call_pointer(rt, ctx, method, {value, object});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A76ACCu, {block});
    put(rt, block, 0x08CB6B88u);
    call(rt, ctx, 0x08A6972Cu, {block + 0x14u, value});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {temporary, frame.at(0u)});
    call(rt, ctx, 0x08A76ABCu, {result, temporary});
    call(rt, ctx, guest::holder_destroy, {temporary});
    call(rt, ctx, 0x08A69D68u, {value});
    give(ctx, result);
}

// Returns *slot when null; otherwise tail-calls 0x08A69D3C with it (v0 holds the loaded pointer).
void func_08A6A220(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x08A69D3Cu, {object});
}

// Loads the object at 0x08CFF320 into a0 and tail-calls 0x08A6A94C; v0 holds 0x08D00000.
void func_08A6AB5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, 0x08CFF320u);
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A6A94Cu, {object});
}

// Forwards the constants 1 and 0xFFFF to 0x08A6ACFC.
void func_08A6AD4C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A6ACFCu, {1u, 0xFFFFu});
}

// Loads the object at 0x08CFF33C into a0 and tail-calls 0x08A6B044; v0 holds 0x08D00000.
void func_08A6B154(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, 0x08CFF33Cu);
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A6B044u, {object});
}

// Calls 0x08A9FB90(object->+0x14, frame_zero) with a zeroed stack word and returns its result.
void func_08A6C004(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    put(rt, frame.at(0u), 0u);
    call(rt, ctx, 0x08A9FB90u, {object, frame.at(0u)});
}

// Calls 0x08A9FCD8(object->+0x14, frame_zero) with a zeroed stack word and returns its result.
void func_08A6C110(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    put(rt, frame.at(0u), 0u);
    call(rt, ctx, 0x08A9FCD8u, {object, frame.at(0u)});
}

} // namespace st_08A695F0
} // namespace gt::game

GT_DECOMP(0x08A695F0u, gt::game::st_08A695F0::func_08A695F0, gt::ReturnKind::Word);
GT_DECOMP(0x08A695FCu, gt::game::st_08A695F0::func_08A695FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A69654u, gt::game::st_08A695F0::func_08A69654, gt::ReturnKind::Word);
GT_DECOMP(0x08A69798u, gt::game::st_08A695F0::func_08A69798, gt::ReturnKind::Void);
GT_DECOMP(0x08A697B4u, gt::game::st_08A695F0::func_08A697B4, gt::ReturnKind::Void);
GT_DECOMP(0x08A69D84u, gt::game::st_08A695F0::func_08A69D84, gt::ReturnKind::Word);
GT_DECOMP(0x08A6A220u, gt::game::st_08A695F0::func_08A6A220, gt::ReturnKind::Word);
GT_DECOMP(0x08A6AB5Cu, gt::game::st_08A695F0::func_08A6AB5C, gt::ReturnKind::Word);
GT_DECOMP(0x08A6AD4Cu, gt::game::st_08A695F0::func_08A6AD4C, gt::ReturnKind::Word);
GT_DECOMP(0x08A6B154u, gt::game::st_08A695F0::func_08A6B154, gt::ReturnKind::Word);
GT_DECOMP(0x08A6C004u, gt::game::st_08A695F0::func_08A6C004, gt::ReturnKind::Word);
GT_DECOMP(0x08A6C110u, gt::game::st_08A695F0::func_08A6C110, gt::ReturnKind::Word);
