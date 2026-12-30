// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void own_release_block(Game &game, u32 block) {
    if (block == 0u) return;
    if (!own_count_down(game, block + 4u)) return;
    call_virtual(game, block, 8u, {block});
    if (!own_count_down(game, block + 8u)) return;
    call_virtual(game, block, 0xCu, {block});
}

void assign_block(Game &game, u32 slot, u32 value) {
    if (word(game, slot) == value) return;
    if (value != 0u) {
                         const u32 count = word(game, value + 4u);
                         put(game, value + 4u, count + 1u);
                     }
    const u32 previous = word(game, slot);
    if (previous != 0u) own_release_block(game, previous);
    put(game, slot, value);
}

} // namespace

// take_entries_after_deadline(object = a0, flag = a1): when the object's deadline word pair (+0x708 low, +0x70C high) is zero, the
// byte at +0x10 of the four 0x2F8-byte cells hanging off +0xC0 is cleared, the deadline becomes func_088D9C24(+0x90,
// +0x94) — that helper answers a2 + 5 with the carry added to a3 — and a zero flag returns 0 right away. The current
// time (+0x90 / +0x94) is then compared with the deadline (signed high word first): behind it the function either
// waits (fresh deadline) or answers 0 (deadline that was already there). The wait polls query_exit_game_flag (its result
// never read as an argument) and yields through sleep_microseconds(0x2710) until the deadline is reached.
// The collection: the three words at +0x65C, +0x660, +0x664 are cleared and given to destroy_shared_entry_range_2, the emptied list
// head assign_shared_entry_vector(object + 0x65C, stack + 0x10) is drained into the seven-word temporary at stack + 0x10, whose
// words +0x1C / +0x20 / +0x24 / +0x28 are then swapped into the object: +0x668 (plain store), the shared pointer at
// +0x66C, +0x670 (plain store) and the shared pointer at +0x674. The temporary's two blocks are released, the list at
// stack + 0x10 is given back to destroy_shared_entry_range_2 / gt_libc_free, the deadline pair is cleared and v0 = 1.
// The path where the list head is the stack temporary itself (object + 0x65C == stack + 0x10) skips the collection.
GT_FUNCTION(0x088D9178u, take_entries_after_deadline, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 argument1)) {
    const u32 flag = argument1 & 0xFFu;
    GT_FRAME(0x50u);
    u32 deadline_lo = word(game, object + 0x708u);
    u32 deadline_hi = word(game, object + 0x70Cu);
    bool wait = false;
    if ((deadline_lo | deadline_hi) == 0u) {
        for (u32 offset = 0u;;) {
            const Ptr<Object_088D9178_cell> cell = object->slot_table + offset;
            offset += 0x2F8u;
            cell->f10 = 0u;
            if (offset == 0xBE0u) break;
        }
        const u64 deadline = func_088D9C24(game, object, argument1, object->timestamp_low, object->timestamp_high);
        deadline_lo = static_cast<u32>(deadline);
        deadline_hi = static_cast<u32>(deadline >> 32);
        put(game, object + 0x708u, deadline_lo);
        put(game, object + 0x70Cu, deadline_hi);
        if (flag == 0u) {
            return 0u;
        }
        const u32 current_hi = object->timestamp_high;
        if (static_cast<s32>(current_hi) < static_cast<s32>(deadline_hi)) {
            wait = true;
        } else if (current_hi == deadline_hi && object->timestamp_low < deadline_lo) {
            wait = true;
        }
    } else {
        const u32 current_hi = object->timestamp_high;
        if (static_cast<s32>(current_hi) < static_cast<s32>(deadline_hi)) {
            high_word_before(game, deadline_hi);
            return 0u;
        }
        if (current_hi == deadline_hi && object->timestamp_low < deadline_lo) {
            high_word_before(game, deadline_hi);
            return 0u;
        }
    }
    if (wait) {
        for (;;) {
            const u32 ready = query_exit_game_flag(game);
            if (ready != 0u) break;
            sleep_microseconds(game, 0x2710u);
            deadline_hi = word(game, object + 0x70Cu);
            const u32 current_hi = object->timestamp_high;
            deadline_lo = word(game, object + 0x708u);
            const u32 current_lo = object->timestamp_low;
            if (static_cast<s32>(current_hi) < static_cast<s32>(deadline_hi)) continue;
            if (current_hi != deadline_hi) break;
            if (current_lo < deadline_lo) continue;
            break;
        }
    }
    const Ptr<Object_08B9A958> head = object + 0x65Cu;
    for (u32 offset = 0x10u; offset <= 0x28u; offset += 4u) put(game, frame.at(offset), 0u);
    u32 temporary_block = 0u;
    if (head != frame.at(0x10u)) {
        const Ptr<Object_088E884C_1> first = word(game, object + 0x65Cu);
        const u32 second = word(game, object + 0x660u);
        const u32 third = word(game, object + 0x664u);
        put(game, object + 0x65Cu, 0u);
        put(game, object + 0x660u, 0u);
        put(game, object + 0x664u, 0u);
        put(game, frame.at(0xCu), third);
        put(game, frame.at(4u), first);
        put(game, frame.at(8u), second);
        destroy_shared_entry_range_2(game, first, second, frame.at(1u));
        const u32 previous = word(game, frame.at(4u));
        if (previous != 0u) (void)gt_libc_free(game, previous);
        assign_shared_entry_vector(game, pointer_cast<Object_088D8F8C_1>(head), frame.at(0x10u));
        put(game, object + 0x668u, word(game, frame.at(0x1Cu)));
        assign_block(game, object + 0x66Cu, word(game, frame.at(0x20u)));
        put(game, object + 0x668u + 8u, word(game, frame.at(0x24u)));
        assign_block(game, object + 0x66Cu + 8u, word(game, frame.at(0x28u)));
        temporary_block = word(game, frame.at(0x28u));
    }
    own_release_block(game, temporary_block);
    own_release_block(game, word(game, frame.at(0x20u)));
    destroy_shared_entry_range_2(game, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)), frame.at(0u));
    const u32 temporary = word(game, frame.at(0x10u));
    if (temporary != 0u) (void)gt_libc_free(game, temporary);
    put(game, object + 0x708u, 0u);
    put(game, object + 0x70Cu, 0u);
    return 1u;
}

} // namespace gt::game
