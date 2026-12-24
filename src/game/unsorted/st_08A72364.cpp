// Structured rewrites of functions from 08A72364 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A72364 {

using namespace gt::game::structured;

// Fills a result (a0, a1, output at a2) with 0x08A77148 into sp+4; when it holds an object, 0x08A76AAC copies it to sp+8,
// its virtual slot 0x20 is called with (a2, sp+8), and both temporaries are destroyed. Returns 1 when the body ran, else 0.
void func_08A772E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    const u32 output = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x08A5D438u, {first});
    call(rt, ctx, 0x08A77148u, {self, first, input});
    u32 result = 0u;
    if (word(rt, first) != 0u) {
        put(rt, frame.at(0u), self);
        call(rt, ctx, 0x08A76AACu, {second, frame.at(0u)});
        const u32 object = word(rt, first);
        result = 1u;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E6Cu});
        call_virtual(rt, ctx, object, 0x20u, {object, second, output});
        call(rt, ctx, 0x08A5B9ECu, {second});
    }
    call(rt, ctx, 0x08A5B9ECu, {first});
    give(ctx, result);
}

// Like 0x08A772E4 but the output is a1 and the object's virtual slot 0x1C is called with (a1, sp+8).
void func_08A776F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x08A5D438u, {first});
    call(rt, ctx, 0x08A77148u, {self, first, input});
    u32 result = 0u;
    if (word(rt, first) != 0u) {
        put(rt, frame.at(0u), self);
        call(rt, ctx, 0x08A76AACu, {second, frame.at(0u)});
        const u32 object = word(rt, first);
        result = 1u;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E6Cu});
        call_virtual(rt, ctx, object, 0x1Cu, {object, output, second});
        call(rt, ctx, 0x08A5B9ECu, {second});
    }
    call(rt, ctx, 0x08A5B9ECu, {first});
    give(ctx, result);
}

} // namespace st_08A72364
} // namespace gt::game

GT_DECOMP(0x08A772E4u, gt::game::st_08A72364::func_08A772E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A776F8u, gt::game::st_08A72364::func_08A776F8, gt::ReturnKind::Word);
