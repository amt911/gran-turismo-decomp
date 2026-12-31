// Functions that share the helpers of this file.
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Finishes the top entry of the stack on behalf of `owner`: its virtual +0xC, then its virtual +4.
static void retire_top_entry(Game &game, u32 stack, u32 owner) {
    const u32 entry = word(game, word(game, stack + 4u) - 4u);
    call_virtual(game, entry, 0xCu, {entry, owner});
    call_virtual(game, entry, 4u, {entry});
}

} // namespace

// Runs the script of `self` while its stack (at +0x24) is deeper than `limit`: executes items, pops finished entries or
// expands one, as the state at +0x50 selects through a jump table in memory. Returns that state.
GT_FUNCTION(0x08A63C5Cu, run_until_stack_depth, Word, (Game &game, Ptr<Object_08A61584> self, u32 limit)) {
    constexpr Ptr<Object_08A63C5C_state_table> state_table = &g_state_table;
    constexpr u32 run_item = 0x08A63CE8u;
    constexpr u32 pop_entry = 0x08A63D90u;
    constexpr u32 drain_entry = 0x08A63DE4u;
    constexpr u32 finish = 0x08A63EF4u;
    const Ptr<Object_08C22ED8> stack = address_of(self->stack);
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const auto deeper = [&] { return limit < static_cast<u32>(signed_of(stack->end - stack->begin) >> 2); };
    // Drops the top slot and tells whether the stack is still deeper than the limit.
    const auto drop_top = [&] {
        const Ptr<Object_08C1FC00_1> end = stack->end - 4u;
        const u32 depth = static_cast<u32>(signed_of(end - stack->begin) >> 2);
        stack->end = end;
        return limit < depth;
    };

    u32 step = finish;
    if (deeper()) {
        if (state_table->f0[0u] == 0u) {
            state_table->fC = run_item;
            state_table->f0[0u] = pop_entry;
            state_table->f0[1u] = drain_entry;
            state_table->f8 = finish;
        }
        func_08A615D4(game, self, 3u);
        step = run_item;
    }

    while (step != finish) {
        switch (step) {
        case run_item: {
            const u32 guard = self->guard;
            if (guard != 0u && call_virtual(game, guard, 0x18u, {guard}).v0 != 0u) {
                func_08A615D4(game, self, 2u);
                step = finish;
                break;
            }
            const Ptr<Object_08A61DD4_result> cursor = self->cursor;
            const Ptr<Object_08A63C5C_item> item = cursor->item;
            const u32 tag = item->f4 >> 8;
            if (tag != 0u) self->tag = tag;
            if (g_stack_depth_flag != 0u && self->f58 == 0u) self->f58 = 1u;
            self->cursor = cursor + 4u;
            call_virtual(game, item, 0x14u, {item, self, item});
            step = state_table->f0[self->state];
            break;
        }
        case pop_entry:
            retire_top_entry(game, stack, self);
            if (drop_top()) {
                func_08A615D4(game, self, 3u);
                step = run_item;
            } else {
                step = finish;
            }
            break;
        case drain_entry: {
            // Pop entries whose virtual +8 answers non-zero; the first that answers zero gets expanded.
            bool expand = false;
            step = finish;
            do {
                const u32 entry = word(game, self->stack.end - 4u);
                if (call_virtual(game, entry, 8u, {entry}).v0 == 0u) {
                    expand = true;
                    break;
                }
                retire_top_entry(game, stack, self);
            } while (drop_top());
            if (!expand) break;

            const Ptr<Object_08A61E3C_mine> child = address_of(self->pending_result);
            retire_top_entry(game, stack, self);
            stack->end = stack->end - 4u;
            func_08A61584(game, self, pointer_cast<Object_08A61584_1>(child));
            Holder_make_empty(game, address_of(local_0));
            const u32 held = local_0;
            if (child != address_of(local_0)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(child), held);
            gt_core_holder_destroy(game, &local_0);
            if (deeper()) {
                func_08A615D4(game, self, 3u);
                step = run_item;
            }
            break;
        }
        default:
            game.rt.unsupported(0x08A63D88u, 0x00600008u, "jr outside the state table");
            return 0u;
        }
    }
    return self->state;
}

} // namespace gt::game
