// Structured rewrites of functions from 08821A98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If the first byte of the text at a1 is not NUL, copies at most 0x80 bytes of it into a stack buffer (0x08B1AEAC) and passes
// the buffer to 0x088219F8(this, buffer). The text is 16-bit: 0x80 units fill 0x100 bytes, and without a NUL the callee
// reads on into the saved registers above the buffer.
GT_FUNCTION(0x08821A98u, assign_from_utf8, Void, (Game &game, Ptr<Object_088219F8> self, Ptr<s8> text)) {
    GT_FRAME(0x110u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x100u}, {31u, 0x104u}});
    GT_LOCAL(Object_088219F8_1, buffer, 0u);
    const s32 first = *text;
    if (first == 0) return;
    convert_utf8_to_utf16_bounded(game, &buffer.wide_string, text, 0x80u);
    assign_wide_string(game, self, &buffer);
}

// slot (a0) is a holder slot, count (a1) a count, holder (a2) a pointer to an object pointer; only when count > 0: builds
// a temporary (0x08931B74), fills it with a virtual call on *holder, 0x08931E54 decides whether 0x0883F508 converts it
// into the slot, the holder is released, 0x08B60804 / 0x08B8542C run on the object taken from sp+8, and 0x08931C38 closes.
GT_FUNCTION(0x0883F654u, MSpecDB_getCarsInRaceSet, Void, (Game &game, u32 slot, s32 count, Ptr<Object_0883F654_2> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    if (count <= 0) return;
    GT_LOCAL(Object_08838DA8, buffer, 0x10u);
    Class_08CC67A8_construct(game, &buffer);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {frame.at(8u), object});
    const u32 converted = apply_id_found_by_name(game, &buffer, word(game, frame.at(8u)));
    u32 arg = word(game, frame.at(8u));
    if (converted != 0u) {
        GT_LOCAL(u32, buf, 4u);
        fill_with_random_cars(game, &buf, &buffer, 0u);
        const u32 released = buf;
        if (slot != address_of(buf)) gt_core_holder_reset(game, slot, released);
        gt_core_holder_destroy(game, &buf);
        arg = local_8;
    }
    const u32 base = arg - 0xCu;
      // the compared constant, still in the result register at the next call
    if (base != &g_empty_string_sentinel) {
        const u32 result = exchange_and_add(game, arg - 4u, 0xFFFFFFFFu);
        if (signed_of(result) <= 0) String_free_block(game, base);
    }
    Class_08CC67A8_destroy(game, &buffer);
}

// Picks one of the sub-structures of word(self) by the flag bytes at +0x14..+0x18 (offsets 0x90, 0x100, 0xE4, 0xC8 or 0xAC),
// then submits its fields to 0x08865A04 when flag +0x17 is set, or clamps the racers_max count over +0x7C to the structure's
// first word and submits it to 0x08865B98. Returns 0.
GT_FUNCTION(0x0885BFE0u, lay_out_selected_screen, Word, (Game &game, Ptr<Object_0885BFE0> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0885BFE0_object> object = self->f0;
    const u32 flag_14 = object->f14;
    const u32 flag_15 = object->f15;
    const u32 flag_17 = object->f17;
    Ptr<Object_0885BFE0_selected> selected = object->f18 != 0u ? address_of(object->f100) : address_of(object->f90);
    if (flag_14 != 0u) {
        if (flag_17 != 0u) selected = address_of(object->fE4);
        else selected = flag_15 != 0u ? address_of(object->fC8) : address_of(object->fAC);
    }
    const u32 limit = flag_15 != 0u ? 0xFFFFFFFFu : u32(selected->limit);
    if (flag_17 != 0u) {
        lay_out_replay_menu(game, self->replay_menu, selected->f4, selected->f8, selected->fC, selected->f10, selected->f18);
    } else {
        const u32 count = RaceParameter_racers_max(game, object->race_parameter);
        const u32 structure_limit = selected->structure_limit;
        const u32 next_word = selected->f18;
        const u32 smaller = signed_of(count) < signed_of(structure_limit) ? count : structure_limit;
        const u32 chosen = structure_limit != 0u ? smaller : count;
        lay_out_list_screen(game, self->replay_menu, chosen, selected->f4, selected->f8, selected->fC, selected->f10, next_word, limit);
    }
    return 0u;
}

// Registers the slot at table + 0x1C + 4*index under a mutex, creates a record if the slot is free, waits for the pending
// record to finish, submits a new one built from (source, third) and waits for it to finish. t0 is the extra finish
// argument. Returns 1 on success, 0 on failure or timeout.
GT_FUNCTION(0x0885CCDCu, load_ghost_replay, Word, (Game &game, Ptr<Object_0885CCDC> owner, u32 index, Ptr<Object_0885CCDC_2> source, u32 third, u32 value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = value;  // sw t0, 0(sp): the last call reads it back
    const u32 lock = owner + 8u;
    const u32 slot_offset = index * 4u;
    gt_libc_page_heap_heap_lock(game, lock);
    Ptr<Object_0885CCDC_table> table = owner->reservation_table;
    u32 number = word(game, table + slot_offset + 0x1Cu);
    if (number == 0xFFFFFFFFu) {
        const u32 used = table->used_count;
        if (signed_of(used) < 4) {
            const Ptr<Object_0885D480> record = table->records + used * 0x188u;
            set_string_or_clear(game, record, text_08C9F574);
            reset_entries_and_set_flags(game, record);
            owner->reservation_table->used_count = used + 1u;
            number = used;
            table = owner->reservation_table;
        }
    }
    put(game, table + slot_offset + 0x1Cu, number);
    gt_libc_page_heap_heap_unlock(game, lock);
    if (number == 0xFFFFFFFFu) {
        return 0u;
    }
    const Ptr<Object_0885D480> record = owner->reservation_table->records + number * 0x188u;
    const u32 pending = record->pending;
    if (pending != 0xFFFFFFFFu) {
        withdraw_entry_and_copy_car(game, owner->f4, pending, 0u);
        u32 tries = 0u;
        while (func_0885E4C4(game, owner->f4, pending) != 3u) {
            sleep_microseconds(game, 0x2710u);
            if (tries == 0x15u) {
                return 0u;
            }
            ++tries;
        }
    }
    const Ptr<Object_0881AFA0_1> first = func_0888EBE0(game, source, 0u);
    const Ptr<Object_0885C1D0_3> made = get_table_entry(game, source, 0u, 0u);
    if (first == 0u) {
        return 0u;
    }
    if (made == 0u) {
        return 0u;
    }
    reset_record_with_parameters(game, record, first, made);
    if (submit_driver_request(game, owner->f4, number) == 0u) {
        return 0u;
    }
    u32 tries = 0u;
    u32 current;
    for (;;) {
        current = record->pending;
        if (current != 0xFFFFFFFFu && func_0885E4C4(game, owner->f4, current) != 3u) break;
        sleep_microseconds(game, 0x2710u);
        if (tries == 0x3E9u) {
            return 0u;
        }
        ++tries;
    }
    load_replay_from_buffer(game, owner->f4, current, third, local_0);
    return 1u;
}

} // namespace gt::game
