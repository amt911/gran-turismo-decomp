// Big function 0x08909038 (a0 = a convex mesh: u16 face count at +4, the plane table at +0x1C (16-byte entries: a normal
// x, y, z and the offset w) and the face table at +0x24 (16-byte entries whose first half is the plane index); a1 = the
// query point (3 floats); a2 = the side flag, 0 flips the plane sign): finds the face of the mesh whose plane the point
// lies in front of with the smallest squared distance to its outline (0x08908DD0(face, point), the minimum over the face's
// points), and returns that face's plane entry (0 when no plane has the point in front of it).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08909038 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kFaceDistance = 0x08908DD0u;  // (face, point): the face outline's smallest squared distance, in $f0
constexpr float kFloatMax = 3.4028234663852886e38f;  // 0x7F7FFFFF

void func_08909038(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x40u);
    const u32 mesh = ctx.gpr[4];
    const u32 point = ctx.gpr[5];
    const float sign = (ctx.gpr[6] & 0xFFu) != 0u ? 1.0f : -1.0f;

    u32 best = 0u;
    float best_distance = kFloatMax;
    const u32 count = rt.memory().load16(mesh + 4u);
    for (u32 i = 0u; i < count; ++i) {
        const u32 face = word(rt, mesh + 0x24u) + i * 16u;
        const u32 plane = word(rt, mesh + 0x1Cu) + rt.memory().load16(face) * 16u;
        float side = psp_mul(float_at(rt, plane), float_at(rt, point));
        side = side + psp_mul(float_at(rt, plane + 4u), float_at(rt, point + 4u));
        side = side + psp_mul(float_at(rt, plane + 8u), float_at(rt, point + 8u));
        side = side + float_at(rt, plane + 0xCu);
        side = psp_mul(sign, side);
        if (!(0.0f < side)) continue;
        const float distance = call_guest(rt, ctx, kFaceDistance, {face, point}, {}).f0;
        if (distance < best_distance) {
            best_distance = distance;
            best = plane;
        }
    }
    ctx.gpr[2] = best;
}

} // namespace
} // namespace big_08909038
} // namespace gt::game

GT_DECOMP(0x08909038u, gt::game::big_08909038::func_08909038, gt::ReturnKind::Word);
