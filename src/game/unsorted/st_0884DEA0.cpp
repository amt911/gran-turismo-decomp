// Structured rewrites of functions from 0884DEA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0884DEA0 {

using namespace gt::game::structured;

// Looks up an object through a temporary holder; a positive count stores the value of source's object (virtual +0x3C) at
// +0x88 of it, otherwise the value stored there is copied as a new integer object into the holder `out`.
void func_0884DEA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 found = frame.at(4u);
    call(rt, ctx, 0x0884D660u, {found, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    const u32 holder = word(rt, found);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D198u});
    const u32 converted = call(rt, ctx, 0x0884D3D8u, {holder});
    call(rt, ctx, guest::holder_destroy, {found});
    if (count > 0) {
        const u32 target = call(rt, ctx, 0x08896FB0u, {converted});
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D158u});
        const u32 value = call_virtual(rt, ctx, object, 0x3Cu, {object});
        put(rt, target + 0x88u, value);
        return;
    }
    const u32 target = call(rt, ctx, 0x08896FB0u, {converted});
    const u32 integer = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {integer, word(rt, target + 0x88u)});
    if (out != integer) call(rt, ctx, guest::holder_reset, {out, word(rt, integer)});
    call(rt, ctx, guest::holder_destroy, {integer});
}

} // namespace st_0884DEA0
} // namespace gt::game

GT_DECOMP(0x0884DEA0u, gt::game::st_0884DEA0::func_0884DEA0, gt::ReturnKind::Word);
