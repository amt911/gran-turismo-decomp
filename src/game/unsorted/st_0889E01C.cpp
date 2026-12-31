// Structured rewrites of functions from 0889E01C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889E01C {

using namespace gt::game::structured;

namespace {

// Holds the callee-saved registers the original keeps across its calls: callees spill them, and later stale stack reads carry those
// values into memory. The caller's values come back at the end of the scope.
struct HeldRegisters_zr442 {
    AllegrexContext &context;
    u32 saved[8];
    u32 frame_pointer;
    explicit HeldRegisters_zr442(AllegrexContext &ctx) : context(ctx), saved{}, frame_pointer(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = ctx.gpr[16u + i];
    }
    ~HeldRegisters_zr442() {
        for (unsigned i = 0u; i < 8u; ++i) context.gpr[16u + i] = saved[i];
        context.gpr[30] = frame_pointer;
    }
    void s(unsigned n, u32 value) { context.gpr[16u + n] = value; }
    void fp(u32 value) { context.gpr[30] = value; }
};

} // namespace

} // namespace st_0889E01C
} // namespace gt::game

namespace gt::game {

using namespace structured;

// `object` (a0) and `record` (a1): calls 0x088A6608(object, record) for the target and copies the non-negative words of
// record (+0, +4, +8, +0x10 as bytes at +0x161/+0x162/+0x163/+0x126) and the count at +0xC as a byte at +0x14E.
GT_FUNCTION(0x088A6628u, set_selected_block_values, Void, (Game &game, u32 object, Ptr<Object_088A6628_1> record)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0892C9F0> target = CarParameter_selected_block_address(game, object);
    const s32 w0 = record->f0;
    if (w0 >= 0) put8(game, target + 0x161u, static_cast<u32>(w0));
    const s32 w1 = record->f4;
    if (w1 >= 0) put8(game, target + 0x162u, static_cast<u32>(w1));
    const s32 w2 = record->f8;
    if (w2 >= 0) put8(game, target + 0x163u, static_cast<u32>(w2));
    const s32 count = record->count;
    if (count >= 0) put8(game, target + 0x14Eu, count == 0 ? 0u : (0xBu - static_cast<u32>(count)) & 0xFFu);
    const s32 extra = record->extra;
    if (extra >= 0) put8(game, target + 0x126u, static_cast<u32>(extra));
}

} // namespace gt::game

