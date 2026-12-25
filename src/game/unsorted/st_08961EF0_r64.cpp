// Structured rewrites of functions from 08961EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961EF0_r64 {

using namespace gt::game::structured;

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

GT_DECOMP(0x089A3FECu, gt::game::st_08961EF0_r64::func_089A3FEC, gt::ReturnKind::Word);
