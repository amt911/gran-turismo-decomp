// Structured rewrites of functions from 088F3304 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self = owner, a1 = output (five floats), a2 = index i: interpolates the 12-byte point record i toward record (i+1) & 3
// using the coefficients at owner+0x1AC and the 8-byte scale records at owner+0x1A4, writing (x, y, z, scale x, scale y).
// v0 = scale record i, v1 = scale record (i+1) & 3, f0 = the parameter q.
GT_FUNCTION(0x088F3304u, interpolate_edge_plane_crossing, Float, (Game &game, Ptr<Object_088F2BA8> self, Ptr<Object_088F3304_1> out, u32 i)) {
    const Ptr<Vector3> table = self->corners;
    const Ptr<Vector4> coeff = self->plane;
    const Ptr<Object_088F3304_scale> scale = self->scale;
    const u32 j = (i + 1u) & 3u;
    const Ptr<Vector3> cur = table + 12u * i;
    const Ptr<Vector3> next = table + 12u * j;
    const Ptr<Object_088F3304_scale> scale_cur = scale + 8u * i;
    const Ptr<Object_088F3304_scale> scale_next = scale + 8u * j;

    const float p0 = cur->x;
    const float p4 = cur->y;
    const float p8 = cur->z;
    const float b0 = coeff->x;
    const float b4 = coeff->y;
    const float b8 = coeff->z;
    const float b12 = coeff->w;

    const float sum = -(((p0 * b0 + p4 * b4) + p8 * b8) + b12);
    const float dx = next->x - p0;
    const float dy = next->y - p4;
    const float q = sum / (dx * b0 + dy * b4);

    const float sx = scale_cur->x_scale;
    const float sy = scale_cur->f4;
    const float ex = scale_next->x_scale - sx;
    const float ey = scale_next->f4 - sy;

    out->x_coord = p0 + dx * q;
    out->y_coord = cur->y + dy * q;
    out->z_coord = cur->z;
    out->x_scale = sx + ex * q;
    out->y_scale = sy + ey * q;

    return q;
}

} // namespace gt::game
