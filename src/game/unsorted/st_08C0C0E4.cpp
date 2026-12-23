// Structured rewrites of functions from 08C0C0E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C0C0E4 {

using namespace gt::game::structured;

// Appends the float at *a2 to the vector at a0 (begin +0, end +4, capacity +8) when the element at a1 is the end
// and there is room, otherwise 0x08C13880 grows it. Returns the element at index (a1 - begin) / 4 of the begin.
void func_08C139E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 begin = word(rt, self);
    u32 end = word(rt, self + 4u);
    const u32 capacity = word(rt, self + 8u);
    const u32 offset = position - begin;
    const s32 index = signed_of(offset) >> 2;
    if (end == capacity || end != position) {
        call(rt, ctx, 0x08C13880u, {self, position, source});
        begin = word(rt, self);
    } else if (end == 0u) {
        put(rt, self + 4u, 4u);
    } else {
        put_float(rt, end, float_at(rt, source));
        end = word(rt, self + 4u);
        begin = word(rt, self);
        put(rt, self + 4u, end + 4u);
    }
    give(ctx, begin + static_cast<u32>(index << 2));
}

} // namespace st_08C0C0E4
} // namespace gt::game

GT_DECOMP(0x08C139E8u, gt::game::st_08C0C0E4::func_08C139E8, gt::ReturnKind::Word);
