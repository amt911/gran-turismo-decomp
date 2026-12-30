// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- the convert-and-assign family (0x0884A07C .. 0x0884B8C0) -------------------------------------------------
// a0 = the output text/object, source = a second argument the builder takes, a2 > 0 to assign and <= 0 to read, a3 = a pointer
// to the holder. Both paths build a temporary at sp+8 (assign) or sp+4 (read) with 0x08847008, convert its object with
// 0x08846E50 and release the temporary with 0x08A5B9EC.
//  Assign: the holder's object runs its virtual +0x3C and its answer goes to `set` with the converted value; `flag`
//  selects the answer itself or its truth (source = v0, or sltu source, zero, v0).
//  Read: the converted value goes to `get`, the text at sp is built with 0x08A85B1C, 0x08A5BAD8 assigns it over a0 when
//  a0 is not sp, and the text is released. v0 = the last call's result on that path.
// `text_in_a1`: the read path's `lw source, 0(sp)` sits in the beq's delay slot, so source holds the built text on both branches
// and reaches the release call at the end (MRaceParameter_auto_end_session_with_finish only; the other users keep their own register state).
u32 convert_and_assign(Game &game, u32 output, u32 source, s32 mode, u32 holder, u32 set, u32 get, bool flag, bool text_in_a1 = false) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode > 0) {
        GT_LOCAL(u32, temporary, 8u);
        mRaceParameter_holder_from(game, &temporary, source);
        const u32 object = temporary;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 converted = func_08846E50(game, object);
        gt_core_holder_destroy(game, &temporary);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 vtable = word(game, subject);
        const u32 result = call_pointer(game, word(game, vtable + 0x3Cu), {subject}).v0;
        const u32 answer = flag ? (result != 0u ? 1u : 0u) : result;
        return call_address(game, set, {converted, answer}).v0;
    }
    GT_LOCAL(u32, temporary, 4u);
    mRaceParameter_holder_from(game, &temporary, source);
    const u32 object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08846E50(game, object);
    gt_core_holder_destroy(game, &temporary);
    const u32 text = call_address(game, get, {converted}).v0;
    adhoc_new_integer_object(game, address_of(local_0), text);
    const u32 assigned = local_0;
    if (output != address_of(local_0)) gt_core_holder_reset(game, output, assigned);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x0884A07Cu, MRaceParameter_auto_end_session_with_finish, Word, (Game &game, u32 output, u32 source, s32 mode, Ptr<Object_0884A07C_3> holder)) {
    return convert_and_assign(game, output, source, mode, holder, 0x088D4C28u, 0x088D4C18u, true, true);
}

} // namespace gt::game
