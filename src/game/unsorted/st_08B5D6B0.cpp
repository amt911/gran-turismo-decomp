// Structured rewrites of functions from 08B5D6B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5D6B0 {

using namespace gt::game::structured;

// Looks up `value` (index 0x08B5C2B0(value)) in the table at *(state + 4), bounded by the count at state + 8 minus one, and
// tail-calls 0x08B5D3DC(out, value, entry). A zero or out-of-range entry goes to the report 0x08B5AFDC(0x08CB57AC); the code
// has no epilogue there, so if the report returns it runs on into the next function (0x08B5D72C) and the frame stays open.
void func_08B5D6B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), state = argument(ctx, 1), value = argument(ctx, 2);
    u32 entry = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 index = call(rt, ctx, 0x08B5C2B0u, {value});
        const u32 last = word(rt, state + 8u) - 1u;
        give(ctx, index * 4u);
        if (index <= last) {
            const u32 slot = word(rt, state + 4u) + index * 4u;
            give(ctx, slot);
            entry = word(rt, slot);
        }
        if (entry == 0u) {
            call(rt, ctx, 0x08B5AFDCu, {0x08CB57ACu});
            call(rt, ctx, 0x08B5D72Cu);  // no epilogue: falls into the next function
            frame.release();
            return;
        }
    }
    tail_call(ctx, 0x08B5D3DCu, {out, value, entry});
}

} // namespace st_08B5D6B0
} // namespace gt::game

GT_DECOMP(0x08B5D6B0u, gt::game::st_08B5D6B0::func_08B5D6B0, gt::ReturnKind::Word);
