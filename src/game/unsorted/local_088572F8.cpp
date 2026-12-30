// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// a0 = the text, a2 = 0 for the read shape and nonzero for the write one, a3 = a pointer to the holder: read forms the text
// with `read_fn`, write stores the holder's virtual +0x3C result with `write_fn`. Both builders start at 0x088547C4 (the
// string 0x08C9E188 reports a missing handle, 0x08C9E14C a missing object).
// `a1_reloaded`: the read shape's `lw source, 8($sp)` sits in the delay slot of `beq text, appended`, so the asm runs it on both
// paths and the release of `appended` sees source = word(appended) even when the store is skipped (set for 0x088572F8 only).
u32 text_pair(Game &game, u32 text, u32 source, u32 a2, u32 holder, u32 read_fn, u32 write_fn, bool a1_reloaded = false) {
    GT_FRAME(0x20u);
    if (a2 != 0u) {
        GT_LOCAL(u32, handle, 0u);
        mCarParameter_holder_from(game, &handle, source);
        const u32 owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 object = func_08854678(game, owner);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, word(game, word(game, subject) + 0x3Cu), {subject}).v0;
        call_address(game, write_fn, {object, value});
        return gt_core_holder_destroy(game, &handle);
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const u32 owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = func_08854678(game, owner);
    const u32 value = call_address(game, read_fn, {object}).v0;
    GT_LOCAL(u32, appended, 8u);
    adhoc_new_integer_object(game, address_of(appended), value);
    const u32 appended_word = appended;
    if (text != address_of(appended)) gt_core_holder_reset(game, text, appended_word);
    gt_core_holder_destroy(game, &appended);
    return gt_core_holder_destroy(game, &handle);
}

} // namespace

GT_FUNCTION(0x088572F8u, MCarParameter_quicktune_chassis_performance, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 write_mode, Ptr<Object_088572F8_3> holder)) {
    return text_pair(game, text, source, write_mode, holder, 0x088A63D4u, 0x088A63F4u, true);
}

} // namespace gt::game
