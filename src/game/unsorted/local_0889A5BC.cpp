// Functions that share the helpers of this file.
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

inline bool fpu_nan_operand_89A5BC(float a, float b, float &out) {
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u); return true; }
    return false;
}
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r; return fpu_nan_operand_89A5BC(a, b, r) ? r : a * b;
}
inline float fsub_o(float a, float b) { float r; return fpu_nan_operand_89A5BC(a, b, r) ? r : a - b; }
inline float fadd_o(float a, float b) { float r; return fpu_nan_operand_89A5BC(a, b, r) ? r : a + b; }
void quaternion_product(Game &game, u32 destination, u32 left, u32 right) {
    const float left_x = float_at(game, left);
    const float left_y = float_at(game, left + 4u);
    const float left_z = float_at(game, left + 8u);
    const float left_w = float_at(game, left + 0xCu);
    const float right_x = float_at(game, right);
    const float right_y = float_at(game, right + 4u);
    const float right_z = float_at(game, right + 8u);
    const float right_w = float_at(game, right + 0xCu);

    const float w0 = fmul_o(left_w, right_w);
    const float x0 = fmul_o(left_x, right_x);
    const float y0 = fmul_o(left_z, right_y);
    float x1 = fmul_o(left_z, right_x);
    const float x2 = fmul_o(left_x, right_z);
    float z1 = fmul_o(left_x, right_y);
    const float z2 = fmul_o(left_y, right_x);
    float y1 = fmul_o(left_y, right_z);
    x1 = fsub_o(x1, x2);
    const float x3 = fmul_o(left_x, right_w);
    const float y2 = fmul_o(left_y, right_y);
    y1 = fsub_o(y1, y0);
    const float y3 = fmul_o(left_y, right_w);
    const float w1 = fsub_o(w0, x0);
    const float z3 = fmul_o(left_z, right_w);
    z1 = fsub_o(z1, z2);
    const float x4 = fmul_o(left_w, right_x);
    const float y4 = fmul_o(left_w, right_y);
    const float w = fsub_o(w1, y2);
    const float y = fadd_o(fadd_o(y1, x3), x4);
    const float x = fadd_o(fadd_o(x1, y3), y4);
    const float z0 = fadd_o(z1, z3);
    const float z5 = fmul_o(left_z, right_z);
    const float z6 = fmul_o(left_w, right_z);
    const float z = fadd_o(z0, z6);
    const float result_w = fsub_o(w, z5);
    put_float(game, destination + 0u, y);
    put_float(game, destination + 0xCu, result_w);
    put_float(game, destination + 4u, x);
    put_float(game, destination + 8u, z);
}

} // namespace

// Updates a painter's node caches from the self transform and paints the entries of the list at self+0x8E0.
// self is the scene object, painter the active painter passed in a1.
GT_FUNCTION(0x0889A5BCu, update_and_paint_entries, Void, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_08899D84> painter)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u32[4], local_18, 0x18u);
    GT_LOCAL(Vector3, local_40, 0x40u);
    const Ptr<Object_0889A5BC_list> list = address_of(self->list);
    self->painter = painter;
    (void)call_virtual(game, painter, 0x10u, {painter, frame.at(0x28u)});
    (void)call_virtual(game, painter, 0x14u, {painter, frame.at(0x4Cu)});
    build_matrix4_from_quaternion_translation(game, frame.at(0x4Cu), address_of(self->transform), float_at(game, frame.at(0x28u)), float_at(game, frame.at(0x2Cu)), float_at(game, frame.at(0x30u)));
    self->fB08 = 0u;
    const u32 limit = call_virtual(game, painter, 0x100u, {painter}).v0;
    const Ptr<Object_0889A5BC_nested> nested = self->nested_owner;
    if (nested != 0u) {
        const Ptr<Object_0889A5BC_inner> inner = nested->inner;
        if (inner != 0u) set_frame_if_changed(game, inner->target, limit);
    }
    const Ptr<Object_08AF8590> first_node = self->f28.f8[0u];
    if (first_node != 0u) {
        if (signed_of(limit) < signed_of(get_larger_count(game, first_node))) {
            const Ptr<Object_08AF8590> inner = self->f28.f8[0u];
            set_frame_if_changed(game, inner != 0u ? Ptr<Object_08AF7FF8_1>(inner->target) : nullptr, limit);
        }
    }
    const Ptr<Object_08AF8590> second_node = self->second_node.f8[0u];
    if (second_node != 0u) {
        if (signed_of(limit) < signed_of(get_larger_count(game, second_node))) {
            const Ptr<Object_08AF8590> inner = self->second_node.f8[0u];
            set_frame_if_changed(game, inner != 0u ? Ptr<Object_08AF7FF8_1>(inner->target) : nullptr, limit);
        }
    }
    const u32 entries = call_virtual(game, painter, 0xF4u, {painter}).v0;
    const Ptr<Object_08AF5D60_4> begin = list->begin;
    const s32 count = (signed_of(list->end - begin)) >> 5;
    // std::min through pointers: both values are stored in the frame (sp+0xC, sp+8) and the smaller one read back.
    put(game, frame.at(0xCu), entries);
    put(game, frame.at(8u), static_cast<u32>(count));
    const u32 take = word(game, count < signed_of(entries) ? frame.at(8u) : frame.at(0xCu));
    if (take == 0u) return;
    // The reference transform: func_08BAC1D0(frame + 0) answers a matrix, func_08BAC230 its first quaternion, whose x / y
    // / z are negated into frame +0x5C..0x64 (w is kept) and whose source floats are copied to frame +0x34..0x3C.
    put(game, frame.at(0u), frame.at(0x4Cu));
    const u32 matrix = func_08BAC1D0(game, frame.at(0u));
    const Ptr<Vector4> source = func_08BAC230(game, matrix);
    put(game, frame.at(4u), source);
    put_float(game, frame.at(0x5Cu), -source->x);
    put_float(game, frame.at(0x60u), -source->y);
    put_float(game, frame.at(0x64u), -source->z);
    put_float(game, frame.at(0x68u), source->w);
    put_float(game, frame.at(0x34u), float_at(game, frame.at(0x28u)));
    put_float(game, frame.at(0x3Cu), float_at(game, frame.at(0x30u)));
    put_float(game, frame.at(0x38u), float_at(game, frame.at(0x2Cu)));
    for (u32 index = 0u; index != take && signed_of(take) > 0; ++index) {
        const Ptr<Object_08AF5D60_4> entry = list->begin + index * 32u;
        const GuestResult accepted = call_virtual(game, painter, 0xF8u, {painter, index, entry, entry + 0x10u});
        entry->accepted = accepted.v0;
        if (accepted.v0 == 0u) continue;
        const Ptr<Object_08AF5D60_4> destination = func_08BAC1D8(game, entry);
        const Ptr<Vector3> handle = func_08BAC1E0(game, address_of(entry->vector));
        const u64 oriented = func_08BAC270(game, handle, frame.at(0x34u));
        const u32 oriented_low = static_cast<u32>(oriented);
        const u32 oriented_high = static_cast<u32>(oriented >> 32);
        local_18[0] = oriented_low;
        local_18[1] = oriented_high;
        put(game, frame.at(0x70u), oriented_low);
        put(game, frame.at(0x74u), oriented_high);  // the asm's `jal` delay slot
        const u64 placed = func_08BAC25C(game, frame.at(0x5Cu), address_of(local_18[0]));
        const u32 placed_low = static_cast<u32>(placed);
        const Ptr<Object_0889A5BC_placed_high> placed_high = static_cast<u32>(placed >> 32);
        local_18[2] = placed_low;
        put(game, frame.at(0x70u), placed_low);
        put(game, frame.at(0x74u), placed_high);
        local_18[3] = placed_high;
        const Ptr<float> high = placed_high->high;  // the asm loads a2 before a1 (the delay slot)
        const Ptr<float> low = placed_high->low;
        subtract_vectors(game, &local_40.x, low, high);
        rotate_vector_by_quaternion(game, handle, local_18[2], &local_40);
        const u64 product = func_08BAC248(game, frame.at(0x5Cu), destination);
        const Ptr<Vector4> product_low = static_cast<u32>(product);
        const Ptr<Vector4> product_high = static_cast<u32>(product >> 32);
        put(game, frame.at(0x70u), product_low);
        put(game, frame.at(0x74u), product_high);
        put(game, frame.at(0x10u), product_low);
        put(game, frame.at(0x14u), product_high);
        quaternion_product(game, destination, product_low, product_high);
    }
    const Ptr<Object_0889A5BC_nested> world = self->nested_owner;
    const Ptr<Object_08AF5D60_4> closed = list->begin;
    compose_tree_from_optional_vectors(game, world != 0u ? pointer_cast<Object_08AF5D60>(world->inner) : nullptr, closed, closed, 0u, 0u);
}

} // namespace gt::game
