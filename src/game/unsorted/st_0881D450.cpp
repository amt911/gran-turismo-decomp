// Structured rewrites of functions from 0881D450 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881D450 {

using namespace gt::game::structured;

// Builds a record at sp+8 from the object of the holder that 0x0881BD98 leaves at sp+4 (fetched via 0x0881B068), sets the
// record's colour when its pair at +0x10/+0x14 is not -1:-1, builds the holder out at sp and swaps it into *out.
void func_0881D450(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    const u32 holder = frame.at(4u);
    const u32 record = frame.at(8u);
    const u32 local = frame.at(0u);
    call(rt, ctx, 0x0881BD98u, {holder});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    const u32 found = call(rt, ctx, 0x0881B068u, {object});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    call(rt, ctx, 0x088A79ACu, {record, 0u});
    const u32 low = word(rt, found + 0x10u);
    const u32 high = word(rt, found + 0x14u);
    give_pair(ctx, low, high);
    if (low != 0xFFFFFFFFu || high != 0xFFFFFFFFu) {
        call(rt, ctx, 0x088A58A4u, {record, 0xFFFFFFFFu, low, high});
        call(rt, ctx, 0x088A599Cu, {record, word(rt, found + 0xCu)});
    }
    call(rt, ctx, 0x08857EE4u, {local, record, 0u});
    if (out != local) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, local)});
    call(rt, ctx, 0x08A5B9ECu, {local});
    call(rt, ctx, 0x088A7548u, {record});
}

} // namespace st_0881D450
} // namespace gt::game

GT_DECOMP(0x0881D450u, gt::game::st_0881D450::func_0881D450, gt::ReturnKind::Word);
