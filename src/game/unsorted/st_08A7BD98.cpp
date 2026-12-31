// Structured rewrites of functions from 08A7BD98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7BD98 {

using namespace gt::game::structured;

namespace {

// True when the words at +0x14 and +0x18 of `self` match those of the object `*slot` points to; a null object is reported first.
static bool same_key_words_815(Runtime &rt, AllegrexContext &ctx, u32 self, u32 slot) {
    const u32 first = word(rt, slot);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {text_08CB1538});
    if (word(rt, self + 0x14u) != word(rt, first + 0x14u)) return false;
    const u32 second = word(rt, slot);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {text_08CB1538});
    return word(rt, self + 0x18u) == word(rt, second + 0x18u);
}

} // namespace

} // namespace st_08A7BD98
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A7BD98;

// Forwards to 0x08A7BD0C with the arguments (1, 0xFFFF).
GT_FUNCTION(0x08A7BD98u, hModule_enlist_at_start, Word, (Game &game)) {
    return hModule_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x08A7BD0C with the arguments (0, 0xFFFF).
GT_FUNCTION(0x08A7BDA4u, hModule_enlist_at_end, Word, (Game &game)) {
    return hModule_enlist_class(game, 0u, 0xFFFFu);
}

// Builds a temporary value from `first`, hands the object of a second temporary, `second` and that value to 0x08A9D890,
// destroys both temporaries and returns its result.
GT_FUNCTION(0x08A7C194u, require_script_in_object, Word, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, outer, 4u);
    GT_LOCAL(Object_08A9C1C0_3, inner, 8u);
    acquire_initialized_instance(game, address_of(outer));
    local_0 = first;
    func_08A7C0E0(game, &inner.f0, address_of(local_0));
    const Ptr<Object_08A9BED4> object = outer;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = require_script(game, object, second, &inner);
    gt_core_holder_destroy(game, &inner.f0);
    gt_core_holder_destroy(game, &outer);
    return result;
}

// Forwards to 0x08A7EF54 with the global object at 0x08CFF448.
GT_FUNCTION(0x08A7F134u, hModule_fill_class, Word, (Game &game)) {
    return hModule_register_members(game, g_module_class_handle);
}

// Forwards to 0x08A8040C with the arguments (1, 0xFFFF).
GT_FUNCTION(0x08A8045Cu, hMethodObject_enlist_at_start, Word, (Game &game)) {
    return hMethodObject_enlist_class(game, 1u, 0xFFFFu);
}

// Returns 1 when `self` and the object `*slot` have equal words at +0x14 and +0x18, else 0.
GT_FUNCTION(0x08A8091Cu, is_equal_to, Word, (Game &game, u32 self, u32 slot)) {
    GT_FRAME(0x10u);
    const bool same = same_key_words_815(game.rt, game.ctx, self, slot);
    return same ? 1u : 0u;
}

// The inverse of 0x08A8091C: returns 1 when the words at +0x14 or +0x18 of `self` and `*slot` differ, else 0.
GT_FUNCTION(0x08A809A8u, is_not_equal_to, Word, (Game &game, u32 self, u32 slot)) {
    GT_FRAME(0x10u);
    const bool same = same_key_words_815(game.rt, game.ctx, self, slot);
    return same ? 0u : 1u;
}

// Forwards to 0x08A80D88 with the global object at 0x08CFF490.
GT_FUNCTION(0x08A80EC4u, hMethodObject_fill_class, Word, (Game &game)) {
    return hMethodObject_register_members(game, g_method_object_class_handle);
}

// Forwards to 0x08A80F28 with the arguments (1, 0xFFFF).
GT_FUNCTION(0x08A80F78u, hMap_enlist_at_start, Word, (Game &game)) {
    return hMap_enlist_class(game, 1u, 0xFFFFu);
}

// Only when `mode` (a2) is 1: gets a temporary object, passes it with `extra` (a3) to 0x08A816C4 and destroys it.
GT_FUNCTION(0x08A81838u, adhoc_init_27E3E4_each, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_08A816C4_1> extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode != 1u) return 1u;
    hMap_holder_from(game, &local_0, source);
    const Ptr<Object_08A816C4> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    call_for_each_entry(game, object, extra);
    return gt_core_holder_destroy(game, &local_0);
}

// Only when `mode` (a2) is 1: gets a temporary object, passes it with `extra` (a3) to 0x08A81C60 and destroys it.
GT_FUNCTION(0x08A81E4Cu, adhoc_init_27E3E4_insert, Word, (Game &game, u32, u32 source, u32 mode, u32 extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode != 1u) return 1u;
    hMap_holder_from(game, &local_0, source);
    const Ptr<Object_08A80F84> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    insert_entries_from_collection(game, object, extra);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
