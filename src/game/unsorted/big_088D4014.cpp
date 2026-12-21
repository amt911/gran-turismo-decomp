// Big function 0x088D4014 (a0 = the output record, a1 = the object whose first word is the holder, a2 = a step index): fills the
// 0x24-byte record at a0 with the sample for that step. A frame record is initialised by 0x088D2F9C; the holder is the
// word at a1+0; 0x088DB5C4(holder) gives the track part s0 (null: 0x088D3E98(a0, a1, a2, -1) fills the record instead and a0 is
// returned). Otherwise the count is word(holder + 0x59C) (read through 0x088D9F80); its float (1.0 when not positive) is the divisor f20, the
// step is clamped to count - 1, and 0x088FB028(s0) (the part's float at +0x14 of its pointer at +4, else of the one at +0)
// scaled by step / f20 is the distance handed to 0x088D390C(word(word(a1) + 0x61C), frame, frame + 0xC, 6, f12 = distance,
// f13 = 0.0f). The four words at +0 .. +0xC of the frame record, its +0x10 / +0x14 / +0x18 / +0x1C words and the flag byte
// 1 at +0x20 are copied to a0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088D4014 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_088D4014(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    s32 step = static_cast<s32>(ctx.gpr[6]);
    GuestFrame frame(ctx, 0x60u);
    const u32 record = frame.at(0u);

    (void)call_full(rt, ctx, 0x088D2F9Cu, {record});
    const u32 part = call_full(rt, ctx, 0x088DB5C4u, {word(rt, object)}).v0;
    const u32 count = call_full(rt, ctx, 0x088D9F80u, {word(rt, object)}).v0;
    if (part == 0u) {
        (void)call_full(rt, ctx, 0x088D3E98u, {output, object, static_cast<u32>(step), 0xFFFFFFFFu});
        ctx.gpr[2] = output;
        return;
    }
    // v0 stays the count's value for the clamp below (a non-positive count answers 1).
    float divisor = static_cast<float>(static_cast<s32>(count));
    u32 limit = count;
    if (static_cast<s32>(count) <= 0) {
        limit = 1u;
        divisor = 1.0f;
    }
    const s32 clamped = (step < static_cast<s32>(limit)) ? step : static_cast<s32>(limit) - 1;
    const float base = call_full(rt, ctx, 0x088FB028u, {part, object, static_cast<u32>(step), 0xFFFFFFFFu}).f0;
    step = clamped;
    const float distance = psp_mul(base / divisor, static_cast<float>(step));
    put_float(rt, record + 0x18u, distance);
    const u32 holder = word(rt, word(rt, object) + 0x61Cu);
    (void)call_full(rt, ctx, 0x088D390Cu, {holder, record, record + 0xCu, 6u}, {distance, 0.0f});

    const u32 w0 = word(rt, record), w1 = word(rt, record + 4u), w2 = word(rt, record + 8u), w3 = word(rt, record + 0xCu);
    const u32 w4 = word(rt, record + 0x10u), w5 = word(rt, record + 0x14u), w6 = word(rt, record + 0x18u);
    const u32 w7 = word(rt, record + 0x1Cu);
    put(rt, output, w0);
    put(rt, output + 4u, w1);
    put(rt, output + 8u, w2);
    put(rt, output + 0xCu, w3);
    put(rt, output + 0x14u, w5);
    put(rt, output + 0x10u, w4);
    rt.memory().store8(output + 0x20u, 1u);
    put(rt, output + 0x18u, w6);
    put(rt, output + 0x1Cu, w7);
    rt.memory().store8(record + 0x20u, 1u);
    ctx.gpr[2] = output;
}

}  // namespace
}  // namespace big_088D4014
}  // namespace gt::game

GT_DECOMP(0x088D4014u, gt::game::big_088D4014::func_088D4014, gt::ReturnKind::Word);
