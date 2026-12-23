// Structured rewrites of functions from 08C34358 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C34358 {

using namespace gt::game::structured;

// Fills the container out (a1) from the source args (a2): the source's first object is asked for its kind through
// virtual slot 0x94 (recorded with 0x08C31A00), and an iterator holder is built by virtual slot 0xA8; each item of
// the holder yields a pair of objects (flag 0 in sp+4, flag 1 in sp+0) appended through 0x08C34248.
void func_08C34358(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1), args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 flag1_slot = frame.at(0u), flag0_slot = frame.at(4u), iterator_slot = frame.at(8u), holder_slot = frame.at(0xCu);
    constexpr u32 kNull = 0x08CB30B8u, kIterNull = 0x08CB3150u;

    u32 source = word(rt, args);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNull});
    const u32 kind = call_virtual(rt, ctx, source, 0x94u, {source});
    call(rt, ctx, 0x08C31A00u, {out, kind});

    source = word(rt, args);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNull});
    call_virtual(rt, ctx, source, 0xA8u, {iterator_slot, source});

    for (;;) {
        u32 holder = word(rt, iterator_slot);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {kIterNull});
        const u32 cursor = word(rt, holder + 0x14u);
        if (call_virtual(rt, ctx, cursor, 8u, {cursor}) == 0u) break;
        holder = word(rt, iterator_slot);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {kIterNull});
        const u32 next_cursor = word(rt, holder + 0x14u);
        call_virtual(rt, ctx, next_cursor, 0xCu, {next_cursor});
        holder = word(rt, iterator_slot);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {kIterNull});
        const u32 item = word(rt, holder + 0x14u);
        call(rt, ctx, 0x08A76ABCu, {holder_slot, item + 4u});

        const u32 pair[2] = {flag0_slot, flag1_slot};
        for (u32 flag = 0u; flag < 2u; ++flag) {
            const u32 target = pair[flag];
            const u32 object = word(rt, holder_slot);
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNull});
            call_virtual(rt, ctx, object, 0x84u, {target, object, flag});
            call(rt, ctx, 0x08C34248u, {out, target});
            call(rt, ctx, 0x08A5B9ECu, {target});
        }
        call(rt, ctx, 0x08A5B9ECu, {holder_slot});
    }
    call(rt, ctx, 0x08A5B9ECu, {iterator_slot});
}

} // namespace st_08C34358
} // namespace gt::game

GT_DECOMP(0x08C34358u, gt::game::st_08C34358::func_08C34358, gt::ReturnKind::Word);
