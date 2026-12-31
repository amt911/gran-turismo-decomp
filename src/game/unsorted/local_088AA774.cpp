// Functions that share the helpers of this file.
#include "gt/types/08BA.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}

} // namespace

GT_FUNCTION(0x088AA774u, func_088AA774, Void,
            (Game &game, Ptr<Object_0889C2C0_2> object, u32 origin, float scale_x, float scale_y, float scale_z, float scale_w)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08BAE7A0_3, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 position_slot = frame.at(0x10u);
    put(game, position_slot, origin);
    const Ptr<Object_088AA6D8_member> record = object->f4C;
    const Ptr<Object_088AA774_data> data = record != 0u ? Ptr<Object_088AA774_data>(record->f14) : nullptr;
    if (record == 0u || data == 0u) {
        return;
    }
    const Ptr<Object_088AA774_block> block = address_of(object->f5C);
    gt_libc_memset(game, pointer_cast<u8>(block), 0u, 0x280u);
    const Ptr<Object_088AA774_base> base = address_of(object->fDC);
    const Ptr<Vector3> position = word(game, position_slot);
    s32 count = data->f0[0u].f0;
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_088AA774_source> source = address_of(data->f0[index]);
        const Ptr<Vector4> into = address_of(base->f0[index]);
        into->x = source->f4 - position->x;
        into->y = source->f8 - position->y;
        into->w = 1.0f;
        into->z = source->fC - position->z;
        count = data->f0[0u].f0;
    }
    u32 flags = base->f1FC;
    flags = insert_bits(flags, static_cast<u32>(count), 0u, 4u);
    base->f1FC = flags;
    flags = insert_bits(flags, static_cast<u32>(data->f0[0u].f0), 4u, 4u);
    base->f1FC = flags;
    flags = insert_bits(flags, static_cast<u32>(data->f0[0u].f0), 8u, 4u);
    base->f1FC = flags;
    s32 rows = data->f0[0u].f1;
    flags = insert_bits(flags, static_cast<u32>(rows), 12u, 4u);
    if (rows > 0) {
        for (s32 index = 0; index < rows; ++index) {
            const u32 into = base + 0x10u * static_cast<u32>(index);
            bits(base->fE0[index].x) = data->f184[index].f0;
            bits(base->fE0[index].y) = data->f184[index].f4;
            bits(base->fE0[index].z) = data->f184[index].f8;
            const float extra = data->f184[index].fC;
            const float answer = compute_dot_product(game, into + 0xE0u, position_slot);
            put_float(game, into + 0xECu, extra + answer);
            rows = data->f0[0u].f1;
        }
        flags = insert_bits(base->f1FC, static_cast<u32>(rows), 12u, 4u);
    }
    base->f1FC = flags;
    flags = insert_bits(flags, static_cast<u32>(data->f0[0u].f1), 16u, 4u);
    base->f1FC = flags;
    s32 pairs = data->f0[0u].f2;
    if (pairs > 0) {
        for (s32 index = 0; index < pairs; ++index) {
            const u32 offset = 2u * static_cast<u32>(index);
            base->f1C0[offset] = data->f244[offset];
            base->f1C0[offset + 1u] = data->f244[offset + 1u];
            pairs = data->f0[0u].f2;
        }
        flags = base->f1FC;
    }
    flags = insert_bits(flags, static_cast<u32>(pairs), 20u, 5u);
    base->f1FC = flags;
    flags = insert_bits(flags, static_cast<u32>(data->f0[0u].f2), 25u, 5u);
    base->f1FC = flags;
    base->f1F8 = data->f294;
    base->f1A0 = data->f27C - position->x;
    base->f1A4 = data->f280 - position->y;
    base->f1AC = 1.0f;
    base->f1A8 = data->f284 - position->z;
    base->f1B0 = data->f288 - position->x;
    base->f1B4 = data->f28C - position->y;
    base->f1BC = 1.0f;
    base->f1B8 = data->f290 - position->z;
    copy_four_word_array(game, address_of(block->f0), base + 0x1A0u);
    copy_four_word_array(game, address_of(object->f6C), base + 0x1B0u);
    object->f7C = base->f1F8;
    local_8 = 0u;
    local_4 = 0u;
    local_0.f0 = 0u;
    convert_ints_to_vector3(game, address_of(object->f80), &local_8, &local_4, &local_0);
    const Ptr<Object_088AA774_vectors> vectors = word(game, position_slot);
    object->fC4 = 0.5f;
    object->fC8 = std::bit_cast<float>(0x3D4CCCCDu);  // 0.05
    object->fC0 = 0.5f;
    object->fDA = 1u;
    object->fB4 = 1.0f / scale_w;
    object->fBC = 1.0f / scale_x;
    object->f8C = 1.0f / scale_y;
    object->fA0 = 1.0f / scale_z;
    bits(object->f80.x) = vectors->f0;
    bits(object->f80.y) = vectors->f4;
    object->f2DC = 1u;
    bits(object->f80.z) = vectors->f8;
}

} // namespace gt::game
