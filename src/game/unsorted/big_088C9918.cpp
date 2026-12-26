// 0x088C9918 (a0 ignored, a1 = four vertices, a2 = flag): a screen-space sprite quad, the sibling of 0x088C7948 with the alpha
// from raw / 12 (limit 12) and the whole a2 word as the variant flag, inverted (nonzero takes the first variant). Written from tools.disasm. The
// vertices (a1, 0x10 bytes each, w forced to 1.0) go through 0x08B5A668 twice into the frame (the second result's word
// +0x18 is the alpha source), 0x60 bytes of display-list space come from 0x08B550E0, 0x08B5A7F0 projects the four
// points into the frame at +0x20, and four 0x18-byte vertices (u, v, colour, x, y, z) are written there before the list
// is submitted through 0x08B569A0, 0x08B56510, 0x08B555F8, 0x08B556A0, 0x08B55588 and 0x08B56940.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088C9918 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// The vertex colour: alpha from the frame's raw value (raw / 12 clamped to 0..1, times 255; a raw value at or over 12,
// or NaN, gives 255), in the top byte of 0x00FFFFFF; a value that does not fit a byte gives 0xFFFFFFFF.
u32 sprite_colour(float raw, float limit) {
    float value = 255.0f;
    if (raw < limit) {
        const float unit = raw / limit;
        if (unit < 0.0f) {
            value = 0.0f;
        } else if (!(1.0f < unit)) {
            value = psp_mul(unit, 255.0f);
        }
    }
    u32 bits;
    if (value >= 2147483648.0f) {
        bits = static_cast<u32>(trunc_w_s(value - 2147483648.0f)) | 0x80000000u;
    } else {
        bits = static_cast<u32>(trunc_w_s(value));
    }
    return bits < 0x100u ? (bits << 24) | 0x00FFFFFFu : 0xFFFFFFFFu;
}

} // namespace
} // namespace big_088C9918
} // namespace gt::game

