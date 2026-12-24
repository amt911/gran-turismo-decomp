// Structured rewrites of functions from 08A954B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A954B8_r3061 {

using namespace gt::game::structured;

// Compares the value of `self` with the one of args[0]: stores a new bool object in the holder `out`, true when the virtual
// slot 0xD8 answers differ or when the bytes (slot 0xDC, length from slot 0xD8 of `self`) are not equal.
void func_08A954B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 size = call_virtual(rt, ctx, self, 0xD8u, {self});
    u32 other = word(rt, args);
    if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08CB211Cu});
    const u32 other_size = call_virtual(rt, ctx, other, 0xD8u, {other});
    if (size != other_size) {
        const u32 holder = frame.at(0u);
        call(rt, ctx, guest::new_bool_object, {holder, 1u});
        const u32 object = word(rt, holder);
        if (out != holder) call(rt, ctx, guest::holder_reset, {out, object});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    const u32 data = call_virtual(rt, ctx, self, 0xDCu, {self, 0u});
    other = word(rt, args);
    if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08CB211Cu});
    const u32 other_data = call_virtual(rt, ctx, other, 0xDCu, {other, 0u});
    const u32 length = call_virtual(rt, ctx, self, 0xD8u, {self});
    const u32 order = call(rt, ctx, guest::memcmp, {data, other_data, length});
    const u32 holder = frame.at(4u);
    call(rt, ctx, guest::new_bool_object, {holder, order != 0u ? 1u : 0u});
    const u32 object = word(rt, holder);
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, object});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace st_08A954B8_r3061
} // namespace gt::game

GT_DECOMP(0x08A954B8u, gt::game::st_08A954B8_r3061::func_08A954B8, gt::ReturnKind::Word);
