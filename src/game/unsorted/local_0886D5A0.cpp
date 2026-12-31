// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Destroys the object at self: resets its vtable, releases its subobject members and fields, and optionally frees the subobject.
u32 destroy_body(Game &game, u32 self, bool delete_inner) {
    GT_FRAME(0x20u);
    put(game, self, methods_08CBF748);
    remove_objects_by_name(game, self, 0u);
    for (u32 round = 0u; round != 4u; ++round) flush_next_deferred_queue(game);
    const u32 inner = word(game, self + 4u);
    if (inner == 0u) return 0u;
    for (u32 slot = 0u; slot != 3u; ++slot) {
        const u32 member = word(game, inner + 0x1Cu + 4u * slot);
        if (member == 0u) continue;
        call_virtual(game, member, 0x2Cu, {member});
        put(game, inner + 0x1Cu + 4u * slot, 0u);
    }
    const u32 part = inner + 0xF8u;
    release_string_tree(game, inner + 0x1F4u, word(game, inner + 0x1F4u + 8u));
    free_tree_nodes_recursively(game, inner + 0x1DCu, word(game, inner + 0x1DCu + 8u));
    release_holder_tree(game, inner + 0x1C4u, word(game, inner + 0x1C4u + 8u));
    const u32 first_block = word(game, inner + 0x13Cu);
    put(game, inner + 0xF8u, methods_08CC6850);
    if (first_block != 0u) release_block(game, first_block);
    put(game, part, methods_08CC6838);
    LightMutex_delete_mutex(game, part + 0x18u);
    const u32 second_block = word(game, part + 0x10u);
    if (second_block != 0u) release_block(game, second_block);
    const u32 third_block = word(game, part + 8u);
    if (third_block != 0u) release_block(game, third_block);
    const u32 fourth_block = word(game, inner + 0xF4u);
    if (fourth_block != 0u) release_block(game, fourth_block);
    func_0887D4EC(game, inner + 0x88u);
    release_holder_via_vtable(game, inner + 0x60u);
    put(game, inner + 0x38u, methods_08CBFF08);
    func_0887C8E8(game, inner + 0x3Cu);
    put(game, inner + 0x38u, methods_08CD7118);
    put(game, inner, methods_08CBF758);
    func_08B1FD74(game, inner);
    if (delete_inner) operator_delete(game, inner);
    return inner;
}

} // namespace

// Destroys the object at self and, when it has a subobject, frees that subobject too.
GT_FUNCTION(0x0886D5A0u, destroy_and_free_subobject, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    const Ptr<Object_08B93A2C> inner = destroy_body(game, self, false);
    if (inner != 0u) return operator_delete(game, inner);
}

// Destroys the object at self and, when it has a subobject, frees that subobject too.
GT_FUNCTION(0x0886D88Cu, Class_08CBF748_destroy, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    const Ptr<Object_08B93A2C> inner = destroy_body(game, self, false);
    if (inner != 0u) return operator_delete(game, inner);
}

} // namespace gt::game
