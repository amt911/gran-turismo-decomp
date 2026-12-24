// Structured rewrites of functions from 0888BD14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888BD14 {

using namespace gt::game::structured;

// self, index, key, limit, wanted: fetches the limits entry 0x0889410C(self->0xC), tests the limit by its kind (1: unsigned word; 2:
// 0x088DA1C8(self->4, key)+1 signed; 4: 0x088CEF68 of self->4->0x628 signed) and calls the virtual +0x70 (t1 = 0) or +0x6C (t1 = wanted) of
// self with (index, &key, 1, 0, t1).
void func_0888D088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 limit = argument(ctx, 3);
    const u32 wanted = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 entry = call(rt, ctx, 0x0889410Cu, {word(rt, self + 0xCu)});
    put16(rt, frame.at(0u), key);
    const u32 kind = word(rt, entry);
    bool use_seventieth = false;
    if (kind == 1u) {
        u32 bound = word(rt, entry + 0xCu);
        if (bound == 0u) bound = word(rt, entry + 8u);
        if (bound == 0u) bound = word(rt, entry + 4u);
        use_seventieth = bound != 0u && bound < limit;
    } else if (kind == 2u) {
        const u32 count = call(rt, ctx, 0x088DA1C8u, {word(rt, self + 4u), key}) + 1u;
        u32 bound = word(rt, entry + 0xCu);
        if (bound == 0u) bound = word(rt, entry + 8u);
        if (bound == 0u) bound = word(rt, entry + 4u);
        use_seventieth = static_cast<s32>(bound) > 0 && static_cast<s32>(bound) < static_cast<s32>(count);
    } else if (kind == 4u) {
        const u32 inner = word(rt, word(rt, self + 4u) + 0x628u);
        u32 count = 0u;
        if (inner != 0u) count = call(rt, ctx, 0x088CEF68u, {inner});
        u32 bound = word(rt, entry + 0xCu);
        if (bound == 0u) bound = word(rt, entry + 8u);
        if (bound == 0u) bound = word(rt, entry + 4u);
        use_seventieth = static_cast<s32>(bound) > 0 && static_cast<s32>(count) < static_cast<s32>(bound);
    }
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + (use_seventieth ? 0x70u : 0x6Cu));
    const u32 last = use_seventieth ? 0u : wanted;
    give(ctx, table);
    call(rt, ctx, method, {self, index, frame.at(0u), 1u, 0u, last});
}

} // namespace st_0888BD14
} // namespace gt::game

GT_DECOMP(0x0888D088u, gt::game::st_0888BD14::func_0888D088, gt::ReturnKind::Word);
