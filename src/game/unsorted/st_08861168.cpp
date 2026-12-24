// Structured rewrites of functions from 08861168 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08861168 {

using namespace gt::game::structured;

// Creates an object of 0x120 bytes for entry `index` and hands it the controller data of the port of `name`, or none. With a
// non-zero `slot` that happens only if a record of the list at self+0x3F50 matches; without one, unless `exclusive` is 1.
void func_08861168(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 slot = argument(ctx, 3);
    const u32 exclusive = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    bool attach = (exclusive ^ 1u) != 0u;
    if (slot != 0u) {
        const u32 list = word(rt, self + 0x3F50u);
        const s32 count = s32_at(rt, list + 4u);
        const u32 wanted = static_cast<u32>(s8_at(rt, self + index * 0x50u + 0x4120u + slot + 4u));
        attach = false;
        if (count > 0) {
            u32 record = word(rt, list);
            for (s32 position = 0; position != count; ++position, record += 0x188u) {
                u32 key = word(rt, record + 0x2Cu);
                const u32 secondary = word(rt, record + 0x1Cu);
                if (key == 0xFFFFFFFFu) {
                    if (secondary == 0xFFFFFFFFu) continue;
                    key = secondary;
                }
                if (key == index && wanted == secondary) {
                    attach = true;
                    break;
                }
            }
        }
    }
    const u32 object = call(rt, ctx, 0x08B62344u, {0x120u});
    call(rt, ctx, 0x08896A08u, {object, word(rt, self + 0x5F4u), index});
    if (attach) {
        const u32 port = call(rt, ctx, guest::get_controller_port, {name});
        const u32 busy = call(rt, ctx, 0x0889717Cu, {name});
        u32 data = 0u;
        if (busy == 0u && exclusive == 0u) data = self + port * 0x268u + 0xD8u;
        call(rt, ctx, 0x08895E74u, {object, word(rt, self + 0x5B8u), data, port});
    } else {
        call(rt, ctx, 0x08895E74u, {object, 0u, 0u, 0xFFFFFFFFu});
    }
    give(ctx, object);
}

} // namespace st_08861168
} // namespace gt::game

GT_DECOMP(0x08861168u, gt::game::st_08861168::func_08861168, gt::ReturnKind::Word);
