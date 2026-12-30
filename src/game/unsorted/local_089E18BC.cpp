// Functions that share the helpers of this file.
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared by mImageFace_from_disk (bit 3) and mImageFace_block (bit 2): reads or writes one flag bit of the object reached through ref.
template <unsigned Bit>
void flag_accessor(Game &game, u32 out, u32 source, u32 mode, u32 ref) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (mode == 0u) {
        mImageFace_holder_from(game, address_of(local_4), source);
        const u32 object = local_4;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 flags = word(game, object + 0x1B0u);
        const u32 flag = (flags >> Bit) & 1u;
        adhoc_new_bool_object(game, address_of(local_8), flag);
        if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
        gt_core_holder_destroy(game, &local_8);
        gt_core_holder_destroy(game, &local_4);
        return;
    }
    if (signed_of(mode) <= 0) return;
    mImageFace_holder_from(game, address_of(local_0), source);
    const u32 target = local_0;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, ref);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x30u, {object}).v0 & 0xFFu;
    const u32 flags = word(game, target + 0x1B0u);
    put(game, target + 0x1B0u, (flags & ~(1u << Bit)) | ((answer & 1u) << Bit));
    gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Gets or sets flag bit 3 of the holder object; out is the destination holder, source feeds mImageFace_holder_from, mode selects the route.
GT_FUNCTION(0x089E18BCu, mImageFace_from_disk, Void, (Game &game, u32 out, u32 source, u32 mode, u32 ref)) {
    flag_accessor<3u>(game, out, source, mode, ref);
}

// Gets or sets flag bit 2 of the holder object; out is the destination holder, source feeds mImageFace_holder_from, mode selects the route.
GT_FUNCTION(0x089E19BCu, mImageFace_block, Void, (Game &game, u32 out, u32 source, u32 mode, u32 ref)) {
    flag_accessor<2u>(game, out, source, mode, ref);
}

} // namespace gt::game
