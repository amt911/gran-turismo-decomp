// Structured rewrites of functions from 08C06104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C06104 {

using namespace gt::game::structured;

namespace {

// The member function stored at function when adjust is even, otherwise the virtual slot at (object + (adjust >> 1))[0] + function.
static u32 member_function_r423(Runtime &rt, u32 receiver, u32 adjust, u32 function) {
    if ((adjust & 1u) == 0u) return function;
    return word(rt, word(rt, receiver) + function);
}
// Releases the temporary string word at `block`: unless block == 0x08D74FD0, calls 0x08B60804(block - 4, -1) and, when that
// returns nothing positive, 0x08B8542C(block - 0xC, base).
static void release_string_r423(Runtime &rt, AllegrexContext &ctx, u32 block, u32 base) {
    if (block == 0x08D74FD0u) return;
    const u32 owner = block - 0xCu;
    if (signed_of(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {owner, base});
}

} // namespace

// Calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1) with (receiver, function), then the member at
// self+0x1C/+0x20 on its answer + (adjust >> 1) with (receiver, adjust), builds a string from the result at sp+4,
// assigns it to `out` and releases the temporary at sp+4. a0 = self, a1 = out, a2 = holder.
void func_08C06104(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 function = word(rt, self + 0x14u);
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(rt, ctx, member_function_r423(rt, receiver, adjust, function), {receiver, function});
    const u32 second_adjust = word(rt, self + 0x20u);
    const u32 second_function = word(rt, self + 0x1Cu);
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    const u32 result = call_pointer(rt, ctx, member_function_r423(rt, second_receiver, second_adjust, second_function),
                                    {second_receiver, second_adjust});
    call(rt, ctx, 0x08B88F44u, {frame.at(4u), result});
    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call(rt, ctx, guest::holder_reset, {output, word(rt, frame.at(8u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    release_string_r423(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

// Calls the member at self+0x14/+0x18 on object + (adjust >> 1) with (receiver, object, function), then tail-calls the
// member at self+0x24/+0x28 on its answer + (adjust >> 1) with (receiver, extra). a0 = self, a1 = object, a2 = extra.
void func_08C064C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    u32 target;
    u32 receiver;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 adjust = word(rt, self + 0x18u);
        const u32 function = word(rt, self + 0x14u);
        const u32 first_receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 callee = member_function_r423(rt, first_receiver, adjust, function);
        const u32 answer = call_pointer(rt, ctx, callee, {first_receiver, object, function});
        const u32 second_adjust = word(rt, self + 0x28u);
        const u32 second_function = word(rt, self + 0x24u);
        receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
        if ((second_adjust & 1u) != 0u) {
            target = word(rt, word(rt, receiver) + second_function);
        } else {
            target = second_function;
        }
    }
    give(ctx, target);
    tail_call(ctx, target, {receiver, extra});
}

// Allocates a 0x14-byte object (0x08B62344) and initialises it (0x08C1A5EC) from the word at a0+0xC and the float at
// a0+0x18; returns the new object.
void func_08C1A760(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 0xCu);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    const float value = float_at(rt, self + 0x18u);
    call(rt, ctx, 0x08C1A5ECu, {object, owner}, {value});
    give(ctx, object);
}

} // namespace st_08C06104
} // namespace gt::game

GT_DECOMP(0x08C06104u, gt::game::st_08C06104::func_08C06104, gt::ReturnKind::Word);
GT_DECOMP(0x08C064C8u, gt::game::st_08C06104::func_08C064C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A760u, gt::game::st_08C06104::func_08C1A760, gt::ReturnKind::Word);
