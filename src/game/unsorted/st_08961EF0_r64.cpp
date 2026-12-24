// Structured rewrites of functions from 08961EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961EF0_r64 {

using namespace gt::game::structured;

// Script method (a2 = argument count, a3 = arguments): with an argument, hands a value made from 0x089788A8 of the found object
// to virtual +0xC4 of the argument's object; then always runs 0x0897BC08 on the found object.
void func_0897BFEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 lookup = frame.at(8u);
    call(rt, ctx, 0x08978000u, {lookup});

    if (signed_of(count) > 0) {
        const u32 argument_lookup = frame.at(4u);
        call(rt, ctx, 0x08A5D2D4u, {argument_lookup, arguments});
        const u32 receiver = word(rt, argument_lookup);
        if (receiver == 0u) call(rt, ctx, guest::null_object_check, {0x08CA32CCu});
        const u32 table = word(rt, receiver);
        const u32 object = word(rt, lookup);
        const u32 method = word(rt, table + 0xC4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});

        const u32 number = call(rt, ctx, 0x089788A8u, {object});
        const u32 holder = frame.at(0u);
        call(rt, ctx, guest::new_integer_object, {holder, number});
        call(rt, ctx, method, {receiver, holder});
        call(rt, ctx, guest::holder_destroy, {holder});
        call(rt, ctx, guest::holder_destroy, {argument_lookup});
    }

    const u32 object = word(rt, lookup);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    call(rt, ctx, 0x0897BC08u, {object});
    call(rt, ctx, guest::holder_destroy, {lookup});
}

// Object holder (argument 0): replaces it with a new Adhoc integer holding bit 9 of the word at +0x138 of the object that
// 0x089A354C fetches.
void func_089A3FEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 value = frame.at(0u);
    const u32 source = frame.at(4u);
    call(rt, ctx, 0x089A354Cu, {source});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4D28u});
    const u32 flag = bit_field(word(rt, object + 0x138u), 9u, 1u);
    call(rt, ctx, guest::new_integer_object, {value, flag});
    if (self != value) call(rt, ctx, guest::holder_reset, {self, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, guest::holder_destroy, {source});
}

} // namespace st_08961EF0_r64
} // namespace gt::game

GT_DECOMP(0x0897BFECu, gt::game::st_08961EF0_r64::func_0897BFEC, gt::ReturnKind::Word);
GT_DECOMP(0x089A3FECu, gt::game::st_08961EF0_r64::func_089A3FEC, gt::ReturnKind::Word);
