// Structured rewrites of functions from 08969B98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08969B98 {

using namespace gt::game::structured;

// Writes the layout's screen box (+0x70..+0x7C, interpreted by the mode from 0x08965BD4) into the non-null outputs
// (x, y, w, h): mode 3 copies it; 2 adds the parent's (0x08965BE0) position; 1 scales by the parent's size and adds its
// position; any other mode writes nothing. v0: 1 for mode 3 and others, else what the parent calls leave.
void func_08969B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 layout = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    const u32 w = argument(ctx, 3);
    const u32 h = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}});
    const u32 mode = call(rt, ctx, 0x08965BD4u, {layout});
    if (mode == 2u) {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(12u), 0u);
        const u32 parent = call(rt, ctx, 0x08965BE0u, {layout});
        if (parent != 0u) call(rt, ctx, 0x08969B98u, {parent, frame.at(8u), frame.at(12u), 0u, 0u});
        if (x != 0u) put_float(rt, x, float_at(rt, layout + 0x70u) + float_at(rt, frame.at(8u)));
        if (y != 0u) put_float(rt, y, float_at(rt, layout + 0x74u) + float_at(rt, frame.at(12u)));
    } else if (mode == 3u) {
        if (x != 0u) put_float(rt, x, float_at(rt, layout + 0x70u));
        if (y != 0u) put_float(rt, y, float_at(rt, layout + 0x74u));
        give(ctx, 1u);
    } else if (mode == 1u) {
        const u32 parent = call(rt, ctx, 0x08965BE0u, {layout});
        if (parent == 0u) return;
        call(rt, ctx, 0x08969B98u, {parent, frame.at(0u), frame.at(4u), frame.at(12u), frame.at(8u)});
        const float px = float_at(rt, frame.at(0u));
        const float py = float_at(rt, frame.at(4u));
        const float pw = float_at(rt, frame.at(12u));
        const float ph = float_at(rt, frame.at(8u));
        if (x != 0u) put_float(rt, x, psp_mul(float_at(rt, layout + 0x70u), pw) + px);
        if (y != 0u) put_float(rt, y, psp_mul(float_at(rt, layout + 0x74u), ph) + py);
        if (w != 0u) put_float(rt, w, psp_mul(float_at(rt, layout + 0x78u), pw));
        if (h != 0u) put_float(rt, h, psp_mul(float_at(rt, layout + 0x7Cu), ph));
        return;
    } else {
        give(ctx, 1u);
        return;
    }
    if (w != 0u) put_float(rt, w, float_at(rt, layout + 0x78u));
    if (h != 0u) put_float(rt, h, float_at(rt, layout + 0x7Cu));
}

} // namespace st_08969B98
} // namespace gt::game

GT_DECOMP(0x08969B98u, gt::game::st_08969B98::func_08969B98, gt::ReturnKind::Word);
