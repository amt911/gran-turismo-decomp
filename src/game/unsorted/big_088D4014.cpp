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

}  // namespace
}  // namespace big_088D4014
}  // namespace gt::game

