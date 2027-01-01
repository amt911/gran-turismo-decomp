// Functions that share the helpers of this file.
#include "gt/globals/08CFF.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops a use of a shared pointer's control block. `left` is what v0 holds before; returns what it holds afterwards.
u32 release_keeping_result(Game &game, u32 block, u32 left) {
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    return call_virtual(game, block, 0xCu, {block}).v0;
}

} // namespace

// (self, a, b, c): virtual 0x38 of self fills a {target, block} pair; if the target accepts (a, b, c) through 0x089064D8,
// a copy of the pair goes to virtual 0x1C of the object at 0x08CFFAAC. The pair's block is released at the end.
GT_FUNCTION(0x088FC45Cu, submit_record_parts_to_receiver, Word, (Game &game, Ptr<Object_088FC45C> self, Ptr<Object_088FC45C_1> a, u32 b, u32 c)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], copy, 0u);
    const u32 result = frame.at(8u);
    const Ptr<Object_088FC45C_table> table = self->f0;
    low_word_before(game, table);
    Ptr<Object_088FC45C_result> left = call_address(game, table->method, {result, self}).v0;
    const Ptr<Object_088FC45C_target> target = word(game, result);
    if (target != 0u) {
        const Ptr<Object_088FC45C_result> info = target->f4;
        left = info;
        if (info->f2C == 0u) {
            left = submit_record_parts(game, address_of(target->f34), a, b, c, target + 0x6Cu, target->f30);
            if (left != 0u) {
                const Ptr<Object_088FC45C_receiver> receiver = g_global_manager;
                const u32 block = word(game, result + 4u);
                const u32 value = word(game, result);
                const Ptr<Object_088FC45C_receiver_table> receiver_table = receiver->receiver_table;
                const u32 method = receiver_table->method;
                copy[0] = value;
                copy[1] = block;
                retain_block(game, block);
                low_word_before(game, block != 0u ? 1u : receiver_table.address);
                left = call_address(game, method, {receiver, address_of(copy[0]), method}).v0;
                left = release_keeping_result(game, copy[1], left);
            }
        }
    }
    return release_keeping_result(game, word(game, result + 4u), left);
}

// Picks the pair of record indices (bytes +9 and +0x19) of the object for the value at +0x2C (at least 200),
// from its +0x28 records of 16 bytes at +0x24, then applies the changes pending in the two 16-byte entries at +4.
GT_FUNCTION(0x08AD8094u, update_active_record_pair, Word, (Game &game, Ptr<Object_08AD7E28> self)) {
    GT_FRAME(0x20u);
    s32 level = self->level;
    const s32 count = self->record_count;
    Ptr<Object_08AD7E28_record> record = self->record_table;
    if (level < 200) level = 200;

    if (count > 0) {
        Ptr<Object_08AD7E28_record> previous = 0u;
        s32 index = 0;
        do {
            const bool below = level < s16(record->start_level);
            if (!below && s16(record->end_level) >= level) {
                put8(game, self + 9u, static_cast<u32>(index));
                self->f19 = 0xFFFFFFFFu;
                break;
            }
            if (previous != 0u && s16(previous->end_level) < level && below) {
                const s32 upper = static_cast<s8>(index);
                put8(game, self + 9u, static_cast<u32>(upper - 1));
                self->f19 = static_cast<u32>(upper);
                break;
            }
            ++index;
            previous = record;
            ++record;
        } while (index != count);
    }

    const s32 chosen = s8_at(game, self + 9u);
    const s32 active = self->active_index;
    const u32 other = self->f19;
    if (active == chosen || static_cast<s8>(other) == s8_at(game, self + 8u)) {
        put8(game, self + 9u, other);
        self->f19 = static_cast<u32>(chosen);
    }

    u32 left = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        const Ptr<Object_08AD7E28_entry> entry = self + 4u + i * 0x10u;
        const s32 next = entry->next_index;
        const s32 old = entry->old_index;
        left = static_cast<u32>(old);
        entry->old_index = static_cast<u32>(next);
        if (next >= 0) {
            low_word_before(game, left);
            const u32 known = call_virtual(game, self, 0x18u, {self, static_cast<u32>(old), static_cast<u32>(next)}).v0;
            if (known != 0u) {
                update_entry_level_and_crossfade(game, self, i, static_cast<u32>(level), 1u);
                left = call_virtual(game, self, 0x20u, {self, i}).v0;
            } else {
                // v0 holds the table, not the method, during this call.
                const Ptr<Object_08AD8094_table> table = word(game, self);
                low_word_before(game, table);
                call_pointer(game, table->callback, {self, i, static_cast<u32>(level), 1u});
                update_entry_level_and_crossfade(game, self, i, static_cast<u32>(level), 0u);
                call_virtual(game, self, 0x1Cu, {self, entry, static_cast<u32>(next)});
                left = call_virtual(game, self, 0x24u, {self, i}).v0;
            }
        } else if (old >= 0) {
            const Ptr<Object_08AD8094_table> table = word(game, self);
            low_word_before(game, table);
            left = call_pointer(game, table->callback, {self, i, static_cast<u32>(next)}).v0;
        }
    }
    return left;
}

} // namespace gt::game
