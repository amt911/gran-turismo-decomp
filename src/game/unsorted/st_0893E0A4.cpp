// Structured rewrites of functions from 0893E0A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0893E0A4 {

using namespace gt::game::structured;

// Fills a 12-byte transform from 0x0893C780(self, 0): the record's +0x10, +0x18 + 0.5 and -(+0x14) (record = word(self + 8)).
void func_0893E0A4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 record = word(rt, argument(ctx, 0) + 8u);
    const u32 buffer = call(rt, ctx, 0x0893C780u, {argument(ctx, 0), 0u});
    put_float(rt, buffer, float_at(rt, record + 0x10u));
    put_float(rt, buffer + 4u, float_at(rt, record + 0x18u) + float_of(0x3F000000u));
    put_float(rt, buffer + 8u, -float_at(rt, record + 0x14u));
}

} // namespace st_0893E0A4
} // namespace gt::game

GT_DECOMP(0x0893E0A4u, gt::game::st_0893E0A4::func_0893E0A4, gt::ReturnKind::Word);
