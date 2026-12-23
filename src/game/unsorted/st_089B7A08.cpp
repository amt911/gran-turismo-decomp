// Structured rewrites of functions from 089B7A08 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B7A08 {

using namespace gt::game::structured;

// (out, a1, count, holder, source, offset): opens a block from 0x08ABC2B8(source) filled by 0x08ABC608; with count > 0
// stores virtual +0x54 of *holder's object into block+offset (and notifies 0x08ABBE30 when it changed), else makes a float
// object from that slot and assigns it to `out`.
void func_08A22CF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    const u32 source = argument(ctx, 4);
    const u32 offset = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    const u32 handle = call(rt, ctx, 0x08ABC2B8u, {source});
    if (handle == 0u) return;
    const u32 block = frame.at(4u);
    if (call(rt, ctx, 0x08ABC608u, {handle, block}) == 0u) return;
    const u32 slot = block + offset;
    if (count > 0) {
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAA48u});
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x54u);
        give(ctx, table);
        const float answer = call_float(rt, ctx, method, {object});
        if (answer == float_at(rt, slot)) return;
        call(rt, ctx, 0x08ABBE30u, {handle, block});
        put_float(rt, slot, answer);
        return;
    }
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_float_object, {result}, {float_at(rt, slot)});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace st_089B7A08
} // namespace gt::game

GT_DECOMP(0x08A22CF0u, gt::game::st_089B7A08::func_08A22CF0, gt::ReturnKind::Word);
