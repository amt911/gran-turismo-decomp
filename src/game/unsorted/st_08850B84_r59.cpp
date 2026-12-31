// Structured rewrites of functions from 08850B84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Converts the script value made from `source` (a1) through a stack holder, lists its float pairs with 0x088A5B3C
// into a 0x804-byte buffer, formats them with 0x08A44D9C and assigns the result to the output string (a0).
GT_FUNCTION(0x08850B84u, adhoc_init_04B808_buildGearRatioData, Word, (Game &game, u32 output, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x430u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x410u}, {17u, 0x414u}, {18u, 0x418u}, {19u, 0x41Cu}, {31u, 0x420u}});
    GT_LOCAL(u32, holder_slot, 4u);
    const Ptr<Object_08850B84_buffer> buffer = allocate_with_retry(game, 0x804u);
    mCarParameter_holder_from(game, &holder_slot, source);
    const Ptr<Object_0881B068> holder = holder_slot;
    if (holder == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A5B3C> converted = func_08854678(game, holder);
    gt_core_holder_destroy(game, &holder_slot);
    build_gear_ratio_data(game, converted, address_of(local_8));
    const u32 count = local_8;
    buffer->count = count;
    if (signed_of(count) > 0) {
        u32 from = frame.at(0xCu);
        u32 to = buffer;
        u32 done = 0u;
        do {
            const float first = float_at(game, from);
            ++done;
            put_float(game, to + 4u, first);
            const float second = float_at(game, from + 4u);
            from += 8u;
            put_float(game, to + 8u, second);
            to += 8u;
        } while (count != done);
    }
    create_blob_holder_2(game, &local_0, pointer_cast<Object_0880D054_2>(buffer), 0x804u, 1u);
    const u32 text = local_0;
    if (output != address_of(local_0)) gt_core_holder_reset(game, output, text);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
