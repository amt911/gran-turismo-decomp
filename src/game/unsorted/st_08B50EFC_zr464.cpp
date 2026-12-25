// Structured rewrites of functions from 08B50EFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B50EFC_zr464 {

using namespace gt::game::structured;

// Compares two string records (each starting with a data pointer): 1 when equal, 0 when not. Equal data pointers answer 1
// at once; otherwise the blocks behind them (+0x10) are compared (a null one answering 0), then the temporaries at sp+8 / sp+4
// take both strings (0x08B5C4B0), are compared over the shorter length (0x08B36170) and released.
void func_08B5C7D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = argument(ctx, 0), right = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    u32 equal;
    {
        Saved saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                     {21u, 0x34u}, {22u, 0x38u}, {31u, 0x3Cu}});
        const u32 left_data = word(rt, left);
        const u32 right_data = word(rt, right);
        if (left_data == right_data) {
            give(ctx, 1u);
            return;
        }
        const u32 left_rep = word(rt, left_data + 0x10u);
        const u32 left_string = word(rt, left_rep);
        if (left_string == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 right_rep = word(rt, right_data + 0x10u);
        const u32 right_string = word(rt, right_rep);
        if (right_string == 0u) {
            give(ctx, 0u);
            return;
        }
        if (call(rt, ctx, 0x08B35FD8u, {left_string, right_string}) != 0u) {
            give(ctx, 0u);
            return;
        }
        if (word(rt, left_rep + 4u) == 0u && word(rt, right_rep + 4u) == 0u) {
            give(ctx, 1u);
            return;
        }
        call(rt, ctx, 0x08B5C4B0u, {frame.at(0x8u), left});
        call(rt, ctx, 0x08B5C4B0u, {frame.at(0x4u), right});
        const u32 second = word(rt, frame.at(0x4u));
        u32 first = word(rt, frame.at(0x8u));
        const u32 second_length = word(rt, second - 0xCu);
        const u32 first_length = word(rt, first - 0xCu);
        put(rt, frame.at(0x10u), second_length);
        put(rt, frame.at(0xCu), first_length);
        const u32 shorter = second_length < first_length ? frame.at(0x10u) : frame.at(0xCu);
        const u32 compared = call(rt, ctx, 0x08B36170u, {first, second, word(rt, shorter), shorter});
        u32 difference = first_length - second_length;
        if (compared != 0u) difference = compared;
        equal = difference < 1u ? 1u : 0u;
        // Release the two temporaries, except the shared representation at 0x08D77498.
        if (second - 0xCu != 0x08D77498u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08C74884u, {second - 0xCu, frame.at(0x1u)});
            first = word(rt, frame.at(0x8u));
        }
        if (first - 0xCu != 0x08D77498u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08C74884u, {first - 0xCu, frame.at(0x0u)});
        }
    }
    give(ctx, equal);
}

// Builds the two-word object at 0x08D726DC through 0x08B5D788(object, 2), stores it in the globals 0x08D6E120 and
// 0x08D6E124 and tail-calls 0x08B5C14C(0x08D726D8, object).
void func_08B5DDFC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kObject = 0x08D726DCu;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, 0x08B5D788u, {kObject, 2u});
        put(rt, 0x08D6E124u, kObject);
        put(rt, 0x08D6E120u, kObject);
    }
    give(ctx, 0x08D70000u);  // the upper half of the global's address, still in v0
    tail_call(ctx, 0x08B5C14Cu, {0x08D726D8u, kObject});
}

} // namespace st_08B50EFC_zr464
} // namespace gt::game

GT_DECOMP(0x08B5C7D0u, gt::game::st_08B50EFC_zr464::func_08B5C7D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B5DDFCu, gt::game::st_08B50EFC_zr464::func_08B5DDFC, gt::ReturnKind::Word);
