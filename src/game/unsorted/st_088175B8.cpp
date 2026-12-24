// Structured rewrites of functions from 088175B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088175B8 {

using namespace gt::game::structured;

// Host set-up (argument 0 points at the host object): builds the 17-entry table at 0x08CE2A38 once, hands every entry to the
// object, then runs each subsystem's set-up with the host and stores two integer settings (4 and 2) in the object.
void func_088175B8(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kGuard = 0x08CE2A30u;
    constexpr u32 kTable = 0x08CE2A38u;
    constexpr u32 kBuilders[] = {0x0884D394u, 0x088586B4u, 0x08854634u, 0x0884C458u, 0x088292D0u, 0x0882462Cu,
                                 0x088350A0u, 0x08846E0Cu, 0x08845754u, 0x088445F0u, 0x088433C0u, 0x08841738u,
                                 0x08835934u, 0x088373F4u, 0x08838D64u, 0x0881A768u, 0x08817918u};
    constexpr u32 kSetups[] = {
        0x0882222Cu, 0x08822920u, 0x08823BBCu, 0x088541F0u, 0x08828D74u, 0x08834670u, 0x08834A8Cu, 0x0885B4CCu, 0x0885B5F8u,
        0x0885B724u, 0x0885B850u, 0x0885B3A0u, 0x088592D0u, 0x088593FCu, 0x088591A4u, 0x0885A7E8u, 0x0885A914u, 0x0885AA40u,
        0x0885AB6Cu, 0x0885AC98u, 0x0885ADC4u, 0x0885B01Cu, 0x0885B274u, 0x0885B148u, 0x0885A590u, 0x0885A464u, 0x0885A338u,
        0x08859D5Cu, 0x08859E88u, 0x0885A20Cu, 0x08859FB4u, 0x0885A0E0u, 0x08859C30u, 0x088598ACu, 0x088599D8u, 0x08859B04u,
        0x08859780u, 0x08859654u, 0x08859528u, 0x08859078u, 0x08858F4Cu, 0x08858E20u};
    constexpr u32 kHostClass = 0x08C98C78u;

    const u32 host = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame,
                        {{19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x24u}, {20u, 0x20u}, {16u, 0x10u}});

    if (s8_at(rt, kGuard) == 0 && call(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
        u32 slot = kTable;
        for (const u32 builder : kBuilders) {
            put(rt, slot, call(rt, ctx, builder));
            slot += 4u;
        }
        call(rt, ctx, 0x08B64494u, {kGuard});
    }

    if (word(rt, kTable) != 0u) {
        u32 cursor = kTable;
        do {
            const u32 object = word(rt, host);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {kHostClass});
            call(rt, ctx, 0x08A7CC30u, {object, word(rt, cursor)});
            cursor += 4u;
        } while (word(rt, cursor) != 0u);
    }

    {
        const u32 object = word(rt, host);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {kHostClass});
        call(rt, ctx, 0x0883A4D8u, {frame.at(8u)});
        call(rt, ctx, 0x08A7CE50u, {object, frame.at(8u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    }

    for (const u32 setup : kSetups) call(rt, ctx, setup, {host});

    {
        const u32 object = word(rt, host);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {kHostClass});
        call(rt, ctx, guest::new_integer_object, {frame.at(4u), 4u});
        call(rt, ctx, 0x08B86E98u, {object, 0x08C98C80u, frame.at(4u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    }
    {
        const u32 object = word(rt, host);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {kHostClass});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), 2u});
        call(rt, ctx, 0x08B86E98u, {object, 0x08C98C8Cu, frame.at(0u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
    call(rt, ctx, 0x088213BCu, {host});
    call(rt, ctx, 0x0881FDECu, {host});
    call(rt, ctx, 0x08820C98u, {host});
}

} // namespace st_088175B8
} // namespace gt::game

GT_DECOMP(0x088175B8u, gt::game::st_088175B8::func_088175B8, gt::ReturnKind::Word);
