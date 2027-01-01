// Structured rewrites of functions from 089C121C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/089C.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The 4th argument points to a source object. Its virtual +0xC fills a temporary string, which 0x08B855E0 applies to the
// field at +0x230 of the holder built by 0x089BEE4C; then the string is released and the holder destroyed.
GT_FUNCTION(0x089C121Cu, MMovieFace_reserveName, Word, (Game &game, u32, u32 receiver, u32, Ptr<Object_089C121C_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    mMovieFace_holder_from(game, address_of(local_8), receiver);
    const Ptr<Object_089C121C_target> target = local_8;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {address_of(local_4), object});
    String_assign(game, address_of(target->name), &local_4);
    const u32 text = local_4;
    const u32 head = text - 0xCu;
    const u32 empty_head = &g_empty_string_sentinel;
    if (head != empty_head) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, head);
    }
    return gt_core_holder_destroy(game, &local_8);
}

} // namespace gt::game
