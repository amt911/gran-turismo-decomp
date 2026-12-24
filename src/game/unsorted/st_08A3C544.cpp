// Structured rewrites of functions from 08A3C544 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3C544 {

using namespace gt::game::structured;

// Builds a list at frame.at(0x10) with one new string object for each item of the source in the current object
// (word(frame.at(0xC)) + 0x14), then moves that list into `out` (a0) and destroys the temporary list.
void func_08A3C544(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), out);
    const u32 current = frame.at(0xCu);
    const u32 list = frame.at(0x10u);
    call(rt, ctx, 0x08A3A9D0u, {current});
    const u32 object = word(rt, current);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
    const u32 source = word(rt, object + 0x14u);
    call(rt, ctx, guest::holder_destroy, {current});
    const s32 count = signed_of(call(rt, ctx, 0x08ABCA48u, {source}));
    call(rt, ctx, 0x08A98C1Cu, {list, static_cast<u32>(count)});
    if (count > 0) {
        const u32 text = frame.at(4u);
        const u32 entry = frame.at(8u);
        const u32 flag = frame.at(1u);
        u32 index = 0u;
        do {
            const u32 element = word(rt, word(rt, list) + 0x14u) + index * 4u;
            const u32 item = call(rt, ctx, 0x08ABCA74u, {source, index});
            ++index;
            call(rt, ctx, 0x08B85EB8u, {text, item, flag});
            call(rt, ctx, 0x08A6D2D4u, {entry, text});
            if (element != entry) call(rt, ctx, guest::holder_reset, {element, word(rt, entry)});
            call(rt, ctx, guest::holder_destroy, {entry});
            const u32 data = word(rt, text);
            const u32 rep = data - 0xCu;
            if (rep != 0x08D74FD0u) {
                if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
                    call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
                }
            }
        } while (static_cast<s32>(index) != count);
    }
    const u32 result = word(rt, frame.at(0x20u));
    if (result != list) call(rt, ctx, guest::holder_reset, {result, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
}

} // namespace st_08A3C544
} // namespace gt::game

GT_DECOMP(0x08A3C544u, gt::game::st_08A3C544::func_08A3C544, gt::ReturnKind::Word);
