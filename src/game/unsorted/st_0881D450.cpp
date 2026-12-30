// Structured rewrites of functions from 0881D450 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/types/0881.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a record at sp+8 from the object of the holder that 0x0881BD98 leaves at sp+4 (fetched via 0x0881B068), sets the
// record's colour when its pair at +0x10/+0x14 is not -1:-1, builds the holder out at sp and swaps it into *out.
GT_FUNCTION(0x0881D450u, MCarCollection_getRidingCar, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(Object_0881AFA0_1, record, 8u);
    GT_LOCAL(u32, local, 0u);
    mCarCollection_holder_from(game, &holder, source);
    const Ptr<Object_0881B068> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881A774> found = func_0881B068(game, object);
    gt_core_holder_destroy(game, &holder);
    create_car_parameter(game, &record, 0u);
    const u32 low = found->id_low;
    const u32 high = found->id_high;
    if (low != 0xFFFFFFFFu || high != 0xFFFFFFFFu) {
        set_car_code(game, address_of(record), 0xFFFFFFFFu, low, high);
        CarParameter_set_color(game, address_of(record), found->entry_header[0u].fC);
    }
    make_car_parameter_holder(game, address_of(local), pointer_cast<Object_08857B24_1>(&record), 0u);
    if (out != address_of(local)) gt_core_holder_reset(game, out, local);
    gt_core_holder_destroy(game, &local);
    return release_info_and_object(game, &record);
}

} // namespace gt::game
