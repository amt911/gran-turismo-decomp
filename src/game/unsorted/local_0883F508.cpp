// Functions that share the helpers of this file.
#include "gt/types/0883.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Fills the container `self` from `source` with `count` entries (asked from the source when <= 0): the source is split into
// 8-byte pairs and 4-byte values on the stack, and each becomes an element of the container's table (+0x14).
GT_FUNCTION(0x0883F508u, fill_with_random_cars, Void, (Game &game, Ptr<u32> self, Ptr<Object_08838DA8> source, u32 requested)) {
    u32 count = requested;
    Frame prologue(game, 0x50u);
    // The prologue stores the caller's registers and the epilogue reads them back, whatever a callee has written there.
    const SavedAndReloaded saved(game, prologue, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {21u, 0x34u}, {22u, 0x38u}, {30u, 0x3Cu},
                                  {31u, 0x40u}});
    VisibleRegisters visible(game);  // callees store the caller's saved registers, so they hold the original's values
    VariableFrame frame(game, 0u);   // the same frame, which the arrays below lower further
    visible.set(8u, frame.base());
    visible.set(5u, self);
    visible.set(3u, source);
    visible.set(2u, count);
    if (static_cast<s32>(count) <= 0) count = func_08931784(game, pointer_cast<Object_08931784>(source));
    visible.set(2u, count);
    ArrayObject_make(game, self, count);
    if (count == 0u) return;
    // Both arrays are stack allocations below the frame, sized by the count.
    const Ptr<Object_0884CC18_1> pairs = frame.alloca_bytes(count * 8u, 0x1Eu, 4u);
    const Ptr<Object_089304D0_2> values = frame.alloca_bytes(count * 4u, 0x1Eu, 4u);
    visible.set(1u, pairs);
    if (fill_random_entry_picks(game, source, pairs, values, static_cast<s32>(count), 0u) == 0u || static_cast<s32>(count) <= 0) return;
    const u32 temporary = frame.at(0u);
    u32 index = 0u;
    Ptr<Object_0884CC18_1> entry = pairs;
    Ptr<Object_089304D0_2> value = values;
    visible.set(6u, temporary);
    do {
        const u32 first = entry->f0;
        const u32 second = entry->f4;
        const u32 slot = word(game, *self + 0x14u) + index * 4u;
        visible.set(0u, slot);
        visible.set(1u, index);
        visible.set(4u, entry);
        visible.set(3u, value);
        func_0884CC18(game, temporary, entry, first, second, value->f0);
        visible.set(1u, ++index);
        if (slot != temporary) gt_core_holder_reset(game, slot, word(game, temporary));
        ++entry;
        ++value;
        visible.set(4u, entry);
        visible.set(3u, value);
        gt_core_holder_destroy(game, temporary);
    } while (count != index);
}

// Writes to `out` (four floats: x, y, z, w) the rotation made of the three angles; each is halved and turned into its sine and cosine.
// The products are plain host multiplies, as before: the bits of a NaN result may differ from the console's.
GT_FUNCTION(0x08B4C6BCu, set_from_euler_zyx, Word, (Game &game, Ptr<Vector4> out, float first, float second, float third)) {
    const float half = 0.5f;
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    compute_sine_cosine(game, address_of(local_0), &local_4, first * half);
    compute_sine_cosine(game, address_of(local_8), &local_C, second * half);
    const u32 left = compute_sine_cosine(game, address_of(local_10), &local_14, third * half);
    const float sin_x = local_0;
    const float cos_x = local_4;
    const float sin_y = local_8;
    const float cos_y = local_C;
    const float sin_z = local_10;
    const float cos_z = local_14;
    const float sx_cy = sin_x * cos_y;
    const float cy_cx = cos_y * cos_x;
    const float sx_sy = sin_x * sin_y;
    const float cx_sy = cos_x * sin_y;
    const float cz_cycx = cos_z * cy_cx;
    const float cz_cxsy = cos_z * cx_sy;
    const float sxcy_sz = sx_cy * sin_z;
    const float sz_sxsy = sin_z * sx_sy;
    const float sxcy_cz = sx_cy * cos_z;
    const float cxsy_sz = cx_sy * sin_z;
    const float cz_sxsy = cos_z * sx_sy;
    const float sz_cycx = sin_z * cy_cx;
    out->y = cz_cxsy + sxcy_sz;
    out->w = cz_cycx + sz_sxsy;
    out->x = sxcy_cz - cxsy_sz;
    out->z = sz_cycx - cz_sxsy;
    return left;
}

} // namespace gt::game
