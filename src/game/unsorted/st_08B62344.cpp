// Structured rewrites of functions from 08B62344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B62344 {

using namespace gt::game::structured;

// Copies up to `count` bytes from `offset` of the object in *slot: 0x08C76750 gets the range's two ends and `extra`, its
// answer goes to *out. An offset past the object's size (at -0xC) throws 0x08B5AEDC.
void func_08C769D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    u32 count = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame *frame = new GuestFrame(ctx, 0x10u);
    bool throwing = false;
    {
        const SavedAndReloaded callers(rt, ctx, *frame, {{16u, 0x0u}, {31u, 0x4u}});
        VisibleRegisters registers(ctx);
        registers.set(0, out);
        const u32 data = word(rt, slot);
        const u32 size = word(rt, data - 0xCu);
        if (size < offset) {
            call(rt, ctx, 0x08B5AEDCu, {text_08CB594C, slot, offset, count, extra});
            call(rt, ctx, 0x08C76A38u, {});
            put(rt, frame->at(0u), out);
            put(rt, frame->at(4u), 0x08C76A38u);
            throwing = true;
        } else {
            const u32 remaining = size - offset;
            if (count > remaining) count = remaining;
            put(rt, out, call(rt, ctx, 0x08C76750u, {data + offset, offset + (data + count), extra, count}));
        }
    }
    if (!throwing) delete frame;
}

} // namespace st_08B62344
} // namespace gt::game

GT_DECOMP(0x08C769D8u, gt::game::st_08B62344::func_08C769D8, gt::ReturnKind::Word);
