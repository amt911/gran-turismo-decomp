// Structured rewrites of functions from 08C76930 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C76930_r3003 {

using namespace gt::game::structured;

namespace {

// The caller's s0: the original keeps the result there at its calls and the unwinder reads that slot when the throw leaves the
// frame; the vocabulary has no access to it, hence ctx.gpr. Restored on a normal return.
struct HeldResult_r3003 {
    AllegrexContext &ctx;
    const u32 before;
    bool throwing = false;
    explicit HeldResult_r3003(AllegrexContext &context) : ctx(context), before(context.gpr[16]) {}
    ~HeldResult_r3003() {
        if (!throwing) ctx.gpr[16] = before;
    }
    HeldResult_r3003(const HeldResult_r3003 &) = delete;
    HeldResult_r3003 &operator=(const HeldResult_r3003 &) = delete;
    void hold(u32 value) { ctx.gpr[16] = value; }
    void leave_to_throw() { throwing = true; }
};

} // namespace

// Copies (result, pointer to the string data, position, count): if position is within the string 0x08C768C8 fills the
// result and the result is returned; otherwise 0x08B5AEDC throws out_of_range with the message 0x08CB5968.
void func_08C76930(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 data = word(rt, slot);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    HeldResult_r3003 held(ctx);
    held.hold(result);
    if (word(rt, data - 0xCu) < position) {
        give(ctx, data);
        held.leave_to_throw();
        gt::throw_call(frame, ctx, 0x08B5AEDCu, 0x08C76978u, {text_08CB5968});
        return;
    }
    call(rt, ctx, 0x08C768C8u, {result, slot, position, argument(ctx, 3), 0u});
    give(ctx, result);
}

} // namespace st_08C76930_r3003
} // namespace gt::game

GT_DECOMP(0x08C76930u, gt::game::st_08C76930_r3003::func_08C76930, gt::ReturnKind::Word);
