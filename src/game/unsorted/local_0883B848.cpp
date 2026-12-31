// Functions that share the helpers of this file.
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls slot `slot` of the table of the member at source + 0x14 with (out, member, source, extra). A missing member is reported first.
void forward_member_call(Game &game, u32 out, u32 source, u32 extra, u32 slot) {
    GT_FRAME(0x20u);
    const u32 object = word(game, source + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, slot, {out, object, source, extra});
}

} // namespace

// A 64-bit id of the object held at `holder`: of its name (virtual +0xC, find_value_with_fallback) when the object is of the class
// hString_the_class names, else what its virtual +0x50 gives.
GT_FUNCTION(0x0883B848u, get_code_from_value, DoubleWord, (Game &game, Ptr<Object_0883B848> holder)) {
    GT_FRAME(0x20u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 wanted = hString_the_class(game);
    const bool named = gt_game_isInstanceOf(game, object, wanted) != 0u;
    const u32 held = holder->f0;
    if (held == 0u) gt_core_null_object_check(game);
    if (!named) {
        const GuestResult result = call_virtual(game, held, 0x50u, {held});
        return pair(result.v0, result.v1);
    }
    call_virtual(game, held, 0xCu, {frame.at(4u), held});
    const u64 id = find_value_with_fallback(game, word(game, frame.at(4u)));
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
    return id;
}

// Forwards to slot 0x138 of the member of `source` and returns `out`.
GT_FUNCTION(0x08A56504u, func_08A56504, Word, (Game &game, Ptr<Object_08A54104_1> out, Ptr<Object_08A56504_1> source, u32 extra)) {
    forward_member_call(game, out, source, extra, 0x138u);
    return out;
}

// Forwards to slot 0x130 of the member of `source` with (out, member, source, extra).
GT_FUNCTION(0x08A56784u, get_element, Void, (Game &game, Ptr<Object_08A54104_1> out, Ptr<Object_08A56504_1> source, u32 extra)) {
    forward_member_call(game, out, source, extra, 0x130u);
}

// Destructor of `self`: stores its table word, releases the members and the two shared texts at +0x48 and +0x44, then finishes
// with func_08A5BB5C and returns its result.
GT_FUNCTION(0x08A9DEE4u, Class_08CD48C0_destroy, Word, (Game &game, Ptr<Object_08A9CEFC> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD48C0;
    get_or_forget_instance(game, 1u);
    gt_core_holder_destroy(game, self + 0x78u);
    gt_core_holder_destroy(game, self + 0x74u);
    LightMutex_delete_mutex(game, self + 0x4Cu);
    for (const u32 offset : {0x48u, 0x44u}) {
        const u32 text = word(game, self + offset);
        const u32 header = text - 0xCu;
        if (header != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
    }
    gt_core_holder_destroy(game, self + 0x40u);
    gt_core_holder_destroy(game, self + 0x3Cu);
    gt_core_holder_destroy(game, self + 0x38u);
    gt_core_holder_destroy(game, address_of(self->core_holder));
    destroy_list_nodes(game, self + 0x2Cu);
    free_list_nodes_3(game, address_of(self->list_head));
    destroy_string_subtree(game, address_of(self->string_tree), self->string_tree.subtree);
    return func_08A5BB5C(game, address_of(self->method_table));
}

} // namespace gt::game
