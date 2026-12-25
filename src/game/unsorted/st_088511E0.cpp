// Structured rewrites of functions from 088511E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088511E0 {

using namespace gt::game::structured;

// Builds an array (a0) from a temporary smart pointer to a fresh object (a1 is the caller's argument to 0x088547C4); fills five
// floats in the frame with 0x088A5CC0 and each float becomes a string object (0x08A87EEC) stored in array->data[i].
void func_088511E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {temporary, argument(ctx, 1)});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 converted = call(rt, ctx, 0x08854678u, {object});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 values = frame.at(0xCu);
    const u32 array = frame.at(8u);
    call(rt, ctx, 0x088A5CC0u,
         {converted, values, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu)});
    call(rt, ctx, 0x08A98C1Cu, {array, 5u});
    for (u32 index = 0u; index != 0x14u; index += 4u) {
        const u32 base = word(rt, word(rt, array) + 0x14u);
        const float value = float_at(rt, values + index);
        call(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {value});
        const u32 element = base + index;
        if (element != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, frame.at(0u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    if (output != array) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, array)});
    call(rt, ctx, 0x08A5B9ECu, {array});
}

} // namespace st_088511E0
} // namespace gt::game

GT_DECOMP(0x088511E0u, gt::game::st_088511E0::func_088511E0, gt::ReturnKind::Word);
