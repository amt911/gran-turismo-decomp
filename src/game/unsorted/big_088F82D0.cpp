// Big function 0x088F82D0 (written by hand from the asm).
//
// a0 = a lens-flare style effect object, a1 = the camera / view object (its float triple at +0xE0 is the eye, its matrix
// at +0x40.. and +0x110.. feed the projection helpers 0x088F8688 / 0x088F8804). The VFPU block builds a colour from the
// distance between the object's position (+0, +4, +8) and the eye: the difference d (C010, lane 3 zero), |d|^2 (S100),
// the scale 500 * (half of the float at +0x2C)^2 from the object's brightness, 33479.3 / 39661.6 / 44100.2 over
// max(the float at +0x6C, 1) exponentiated (vexp2.t) and divided into 0x59682A88 / 0x5A0B8105 / 0x5A8115F2 scaled by that
// size; the resulting rgb triple (sp+0 .. sp+8) is clamped to 1 (0x088F64D4(f12 = 1)) with the blue channel capped at 0.7.
// The byte at +0xFD counts the entries of the 20-byte table at +0x74 (the first one is at the index in the byte at +0xFC,
// wrapping to 0 at 6): none returns at once. Otherwise (count + 1) * 16 bytes of vertex memory are taken from the display
// list's allocator (0x08B550E0, the block's address kept at frame +0x20): per entry its halfword at +0x10 / 4096 is clamped
// to [0, 1], projected with 0x088F8804 into a 3-float position (frame +0x10) and written as {colour | alpha << 24, x, y, z}
// (the alpha of the first one is 0, the others' clamped value * 255, with 0x80000000 handled for values of 2^31 and over).
// A last vertex {0xFF000000 | colour, +0x3C, +0x40, +0x44 projected by 0x088F8688} follows, the colour word 0x66000000 |
// colour goes to +0x48, and the display list gets 0x08B555F8(block), 0x08B556A0(0, 0, 0x103, 0, 3, 0) and
// 0x08B55588(2, count + 1). v0 is that last call's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088F82D0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// VFPU register ids as the disassembly names them: C<m><c>0 is m * 4 + c, S<m><c><r> is m * 4 + c + r * 0x20.
constexpr u32 kC000 = 0x00u, kC010 = 0x01u, kC020 = 0x02u, kC030 = 0x03u;
constexpr u32 kS000 = 0x00u, kS001 = 0x20u, kS002 = 0x40u, kS003 = 0x60u;
constexpr u32 kS010 = 0x01u, kS011 = 0x21u, kS012 = 0x41u, kS013 = 0x61u;
constexpr u32 kS020 = 0x02u, kS021 = 0x22u, kS022 = 0x42u, kS023 = 0x62u;
constexpr u32 kS030 = 0x03u, kS031 = 0x23u, kS032 = 0x43u, kS033 = 0x63u;
constexpr u32 kS100 = 0x04u;

constexpr u32 kClamp = 0x088F64D4u;      // (rgb *, f12 = limit)
constexpr u32 kProject = 0x088F8804u;    // (out position, entry, view)
constexpr u32 kTransform = 0x088F8688u;  // (out, point, view)
constexpr u32 kReserve = 0x08B550E0u;    // (bytes): the new vertex block
constexpr u32 kSetBlock = 0x08B555F8u;   // (block)
constexpr u32 kSetState = 0x08B556A0u;
constexpr u32 kFinish = 0x08B55588u;     // (2, vertices)

constexpr float kOne = 1.0f;

float bits_float(u32 bits) { return std::bit_cast<float>(bits); }
u32 float_bits(float value) { return std::bit_cast<u32>(value); }

void func_088F82D0(Runtime &rt, AllegrexContext &ctx) {
    namespace v = gt::vfpu;
    const u32 self = ctx.gpr[4];
    const u32 view = ctx.gpr[5];
    GuestFrame frame(ctx, 0x70u);

    v::move_to(ctx, 0u, kS013);                      // mtv zero, S013
    v::unary(ctx, 0u, kS003, kS013, 1u);             // vmov.s S003, S013
    v::load_scalar(rt, ctx, kS000, view + 0xE0u);
    v::load_scalar(rt, ctx, kS010, self);
    v::load_scalar(rt, ctx, kS001, view + 0xE4u);
    v::load_scalar(rt, ctx, kS002, view + 0xE8u);
    v::load_scalar(rt, ctx, kS011, self + 4u);
    v::load_scalar(rt, ctx, kS012, self + 8u);
    float half = float_at(rt, self + 0x2Cu);
    float near_scale = float_at(rt, self + 0x6Cu);
    v::binary(ctx, v::Binary::Sub, kC010, kC010, kC000, 4u);  // vsub.q C010, C010, C000
    half = psp_mul(half, 0.5f);
    v::unary(ctx, 0u, kC000, kC010, 4u);                      // vmov.q C000, C010
    const float half_squared = psp_mul(half, half);
    v::dot(ctx, kS000, kC010, kC010, 3u);                     // vdot.t S000, C010, C010
    v::unary(ctx, 0u, kS100, kS000, 1u);                      // vmov.s S100, S000
    if (near_scale < kOne) near_scale = kOne;
    v::move_to(ctx, 0x4702C753u, kS020);
    v::move_to(ctx, float_bits(near_scale), kS010);
    v::move_to(ctx, float_bits(kOne), kS023);
    v::move_to(ctx, 0x471BEDA4u, kS021);
    v::move_to(ctx, 0x4730442Eu, kS022);
    v::binary(ctx, v::Binary::Div, kS000, kS020, kS010, 1u);  // vdiv.s S000..S003 = S02x / S010
    v::binary(ctx, v::Binary::Div, kS001, kS021, kS010, 1u);
    v::binary(ctx, v::Binary::Div, kS002, kS022, kS010, 1u);
    v::binary(ctx, v::Binary::Div, kS003, kS023, kS010, 1u);
    const float size = psp_mul(half_squared, 500.0f);
    v::unary(ctx, 0u, kC020, kC000, 4u);                      // vmov.q C020, C000
    v::move_to(ctx, float_bits(kOne), kS033);
    v::move_to(ctx, 0x59682A88u, kS030);
    v::unary(ctx, 20u, kC020, kC000, 3u);                     // vexp2.t C020, C000
    v::move_to(ctx, 0x5A0B8105u, kS031);
    v::move_to(ctx, float_bits(size), kS010);
    v::move_to(ctx, 0x5A8115F2u, kS032);
    v::scale(ctx, kC030, kC030, kS010, 4u);                   // vscl.q C030, C030, S010
    v::vector_init(ctx, kC010, 4u, true);                     // vone.q C010
    v::binary(ctx, v::Binary::Sub, kC020, kC020, kC010, 4u);  // vsub.q C020, C020, C010
    v::unary(ctx, 0u, kC000, kC020, 4u);                      // vmov.q C000, C020
    v::binary(ctx, v::Binary::Div, kS000, kS030, kS020, 1u);  // vdiv.s
    v::binary(ctx, v::Binary::Div, kS001, kS031, kS021, 1u);
    v::binary(ctx, v::Binary::Div, kS002, kS032, kS022, 1u);
    v::binary(ctx, v::Binary::Div, kS000, kS000, kS100, 1u);
    v::binary(ctx, v::Binary::Div, kS001, kS001, kS100, 1u);
    v::binary(ctx, v::Binary::Div, kS002, kS002, kS100, 1u);
    v::binary(ctx, v::Binary::Div, kS003, kS003, kS100, 1u);
    v::store_scalar(rt, ctx, kS002, frame.at(8u));
    v::store_scalar(rt, ctx, kS000, frame.at(0u));
    v::store_scalar(rt, ctx, kS001, frame.at(4u));
    // The clamp helper leaves v0 as the caller had it: the bits of the size.
    ctx.gpr[2] = float_bits(size);
    {
        const GuestResult clamped = call_guest(rt, ctx, kClamp, {frame.at(0u)}, {kOne});
        ctx.gpr[2] = clamped.v0;
        ctx.gpr[3] = clamped.v1;
        ctx.fpr[0] = clamped.f0;
    }
    constexpr float kBlueLimit = 0.7f;
    if (kBlueLimit < float_at(rt, frame.at(8u))) put_float(rt, frame.at(8u), kBlueLimit);
    const u32 count = rt.memory().load8(self + 0xFDu);
    put_float(rt, frame.at(0xCu), 0.5f);
    if (static_cast<s32>(count) <= 0) return;
    u32 index = rt.memory().load8(self + 0xFCu);

    put(rt, frame.at(0x24u), count + 1u);
    const u32 block = call_guest(rt, ctx, kReserve, {(count + 1u) << 4u});
    ctx.gpr[2] = block;
    put(rt, frame.at(0x20u), block);
    const float blue = psp_mul(float_at(rt, frame.at(8u)), 255.0f);
    const float green = psp_mul(float_at(rt, frame.at(4u)), 255.0f);
    const float red = psp_mul(float_at(rt, frame.at(0u)), 255.0f);
    const u32 blue_bits = ctx.fpu_float_to_word(blue, 1u);
    const u32 green_bits = ctx.fpu_float_to_word(green, 1u);
    const u32 red_bits = ctx.fpu_float_to_word(red, 1u);
    const u32 colour = ((blue_bits << 16u) + (green_bits << 8u)) + red_bits;
    u32 vertex = word(rt, frame.at(0x20u));
    bool first = true;
    float alpha = 0.0f;
    const u32 entries = self + 0x74u;
    for (u32 done = 0u; done != count; ++done) {
        const u32 entry = entries + index * 20u;
        float level = static_cast<float>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(entry + 0x10u))));
        level = psp_mul(level, bits_float(0x39800000u));
        if (kOne < level) {
            level = kOne;
        } else if (level < 0.0f) {
            level = 0.0f;
        }
        ++index;
        alpha = first ? 0.0f : psp_mul(level, 255.0f);
        (void)call_guest(rt, ctx, kProject, {frame.at(0x10u), entry, view});
        const float limit = bits_float(0x4F000000u);
        const float shifted = alpha - limit;
        const bool wide = limit <= alpha;
        u32 alpha_bits = ctx.fpu_float_to_word(alpha, 1u);
        if (static_cast<s32>(index) >= 6) index = 0u;
        if (wide) alpha_bits = ctx.fpu_float_to_word(shifted, 1u) | 0x80000000u;
        put(rt, vertex, colour | (alpha_bits << 24u));
        first = false;
        put(rt, vertex + 4u, word(rt, frame.at(0x10u)));
        put(rt, vertex + 8u, word(rt, frame.at(0x14u)));
        put(rt, vertex + 0xCu, word(rt, frame.at(0x18u)));
        vertex += 0x10u;
    }
    const u32 anchor = self + 0x3Cu;
    ctx.gpr[2] = call_guest(rt, ctx, kTransform, {anchor, self, view});
    put(rt, anchor + 0xCu, 0x66000000u | colour);
    put(rt, vertex, 0xFF000000u | colour);
    put(rt, vertex + 4u, word(rt, self + 0x3Cu));
    put(rt, vertex + 8u, word(rt, anchor + 4u));
    put(rt, vertex + 0xCu, word(rt, anchor + 8u));
    ctx.gpr[2] = call_guest(rt, ctx, kSetBlock, {word(rt, frame.at(0x20u))});
    ctx.gpr[2] = call_guest(rt, ctx, kSetState, {0u, 0u, 0x103u, 0u, 3u, 0u});
    ctx.gpr[2] = call_guest(rt, ctx, kFinish, {2u, word(rt, frame.at(0x24u))});
}

} // namespace
} // namespace big_088F82D0
} // namespace gt::game

GT_DECOMP(0x088F82D0u, gt::game::big_088F82D0::func_088F82D0, gt::ReturnKind::Word);
