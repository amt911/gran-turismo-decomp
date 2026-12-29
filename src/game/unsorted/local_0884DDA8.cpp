// Functions that share the helpers of this file.
#include "gt/globals/08C9D.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x0884DDA8 family (a0 = the output string, lookup_source unused, a2 = a count, a3 = pointer to the source object): a lookup into a
// stack temporary (asserted non-null), the conversion of it, then either the count is positive and the source object's
// virtual +0x3C is forwarded to the conversion's finish call, or the temporary is built from the fallback and assigned to
// the output. The temporary is always released; v0 is the last call's result.
u32 convert_from_source(Game &game, u32 out, u32 lookup_source, u32 count, u32 source, u32 lookup, u32 missing_handle_message, u32 convert, u32 missing_object_message, u32 finish, u32 fallback) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, handle, 4u);
    call_address(game, lookup, {address_of(handle), lookup_source});
    const u32 holder = handle;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 converted = call_address(game, convert, {holder}).v0;
    gt_core_holder_destroy(game, &handle);
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(game, source);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
        return call_address(game, finish, {converted, value}).v0;
    }
    const u32 text = call_address(game, fallback, {converted}).v0;
    adhoc_new_integer_object(game, address_of(local_0), text);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x0884DDA8u, MCarDriverParameter_type, Word, (Game &game, u32 out, u32 lookup_source, u32 count, u32 source)) {
    return convert_from_source(game, out, lookup_source, count, source, 0x0884D660u, text_08C9D198, 0x0884D3D8u, text_08C9D158, 0x08897574u, 0x088977D4u);
}

GT_FUNCTION(0x0884E8DCu, MCarDriverParameter_special_driver_model_identity, Word, (Game &game, u32 out, u32 lookup_source, u32 count, u32 source)) {
    return convert_from_source(game, out, lookup_source, count, source, 0x0884D660u, text_08C9D198, 0x0884D3D8u, text_08C9D158, 0x08897130u, 0x08897118u);
}

} // namespace gt::game
