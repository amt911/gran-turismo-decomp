// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08A63C5Cu, func_08A63C5C, Word, (Game &game, u32 self, u32 limit)) {
    constexpr u32 state_table = 0x08CFF278u;
    constexpr u32 run_item = 0x08A63CE8u;
    constexpr u32 pop_entry = 0x08A63D90u;
    constexpr u32 drain_entry = 0x08A63DE4u;
    constexpr u32 finish = 0x08A63EF4u;
    const u32 stack = self + 0x24u;
    Frame frame(game, 0x30u);
    const auto deeper = [&] { return limit < static_cast<u32>(signed_of(word(game, stack + 4u) - word(game, stack)) >> 2); };
    // Drops the top slot and tells whether the stack is still deeper than the limit.
    const auto drop_top = [&] {
        const u32 end = word(game, stack + 4u) - 4u;
        const u32 depth = static_cast<u32>(signed_of(end - word(game, stack)) >> 2);
        put(game, stack + 4u, end);
        return limit < depth;
    };

    u32 step = finish;
    if (deeper()) {
        if (word(game, state_table) == 0u) {
            put(game, state_table + 0xCu, run_item);
            put(game, state_table, pop_entry);
            put(game, state_table + 4u, drain_entry);
            put(game, state_table + 8u, finish);
        }
        func_08A615D4(game, self, 3u);
        step = run_item;
    }

    while (step != finish) {
        switch (step) {
        case run_item: {
            const u32 guard = word(game, self + 0x54u);
            if (guard != 0u && call_virtual(game, guard, 0x18u, {guard}).v0 != 0u) {
                func_08A615D4(game, self, 2u);
                step = finish;
                break;
            }
            const u32 cursor = word(game, self + 0x38u);
            const u32 item = word(game, cursor);
            const u32 tag = word(game, item + 4u) >> 8;
            if (tag != 0u) put(game, self + 0x18u, tag);
            if (u8_at(game, 0x08CFF20Cu) != 0u && u8_at(game, self + 0x58u) == 0u) put8(game, self + 0x58u, 1u);
            put(game, self + 0x38u, cursor + 4u);
            call_virtual(game, item, 0x14u, {item, self, item});
            step = word(game, state_table + word(game, self + 0x50u) * 4u);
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
                const u32 entry = word(game, word(game, self + 0x28u) - 4u);
                if (call_virtual(game, entry, 8u, {entry}).v0 == 0u) {
                    expand = true;
                    break;
                }
                retire_top_entry(game, stack, self);
            } while (drop_top());
            if (!expand) break;

            const u32 child = self + 0x4Cu;
            retire_top_entry(game, stack, self);
            put(game, stack + 4u, word(game, stack + 4u) - 4u);
            func_08A61584(game, self, child);
            func_08A76AA0(game, frame.at(0u));
            const u32 held = word(game, frame.at(0u));
            if (child != frame.at(0u)) gt_core_holder_reset(game, child, held);
            gt_core_holder_destroy(game, frame.at(0u));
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
    return word(game, self + 0x50u);
}

} // namespace gt::game
