// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// When count is 1: makes a holder from source, passes its handle and `list` to receive, then calls 089DB14C with three flags
// and destroys the holder. Gives the destroyer's result, or 1 when count is not 1.
u32 handle_two_steps(Game &game, u32 receive, u32 source, u32 count, u32 list, u32 flag_a, u32 flag_b, u32 flag_c) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count != 1u) return 1u;
    mImageShape_holder_from(game, address_of(local_0), source);
    u32 handle = local_0;
    if (handle == 0u) gt_core_null_object_check(game);
    if (receive == 0x089DCE68u) {
        load_vector4_list(game, handle, list);
    } else {
        set_vertices_from_list(game, handle, list);
    }
    handle = local_0;
    if (handle == 0u) gt_core_null_object_check(game);
    mImageShape_update(game, handle, flag_a, flag_b, flag_c);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Image shape update "C": two-step handling through 089DCE68 with flags 0, 0, 1.
GT_FUNCTION(0x089DD4ECu, MImageShape_updateC, Word, (Game &game, u32, u32 source, u32 count, Ptr<Object_089DCE68_1> list)) {
    return handle_two_steps(game, 0x089DCE68u, source, count, list, 0u, 0u, 1u);
}

// Image shape update "T": two-step handling through 089DEBD4 with flags 0, 1, 0.
GT_FUNCTION(0x089DEF28u, MImageShape_updateT, Word, (Game &game, u32, u32 source, u32 count, Ptr<Object_089DCE68_1> list)) {
    return handle_two_steps(game, 0x089DEBD4u, source, count, list, 0u, 1u, 0u);
}

// Image shape update "V": two-step handling through 089DEBD4 with flags 1, 0, 0.
GT_FUNCTION(0x089DEFBCu, MImageShape_updateV, Word, (Game &game, u32, u32 source, u32 count, Ptr<Object_089DCE68_1> list)) {
    return handle_two_steps(game, 0x089DEBD4u, source, count, list, 1u, 0u, 0u);
}

} // namespace gt::game
