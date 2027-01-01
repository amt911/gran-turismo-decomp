// Structured rewrites of functions from 088DDB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DDB6C {

using namespace gt::game::structured;

namespace {

// Writes one (key, 64-bit value) result to the race session through 0x088E4360, the value sign-extended from 32 bits.
static void record_result_737(Runtime &rt, AllegrexContext &ctx, u32 session, u32 key, u32 value) {
    call(rt, ctx, 0x088E4360u, {session, key, value, static_cast<u32>(signed_of(value) >> 31)});
}

// Stores the state's +0x14 word at object+0x51C, then sets +0x526 of the held object to whether its +0x11C is set (also v0).
static void finish_state_737(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 state_out, u32 object) {
    put(rt, object + 0x51Cu, word(rt, state_out + 0x14u));
    const u32 current = word(rt, holder);
    const u32 present = word(rt, current + 0x11Cu) != 0u ? 1u : 0u;
    put8(rt, current + 0x526u, present);
    give(ctx, present);
}

} // namespace

} // namespace st_088DDB6C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088DDB6C;

// Releases car slot `index` (argument 1) of the race object (argument 0); with the flag (argument 2, low byte) the world
// and the session are told too. Returns 1 when done, 0 when the object or the slot refuses.
GT_FUNCTION(0x088DEDE0u, release_car_slot, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 index, u32 notify_word)) {
    const u32 notify = notify_word & 0xFFu;
    GT_FRAME(0x30u);
    if (acquire_lock_and_set_object(game, object, 0u, 0u) == 0u) {
        return 0u;
    }
    const Ptr<Object_088E7E94> slot = address_of(object->slot_table->entries[index]);
    u32 state = slot->entry_type;
    if (state == 1u) {
        if (remove_running_entry(game, object, index) == 0u) {
            stop_race_session_and_unlock(game, object, 0u, 0u);
            return 0u;
        }
        state = slot->entry_type;
    }
    if (state != 3u) {
        const u32 callback = object->lock.channel.node.f0;
        if (callback != 0u) {
            const u32 first = slot->slot_id;
            const Ptr<Object_08862C90> context_word = object->lock.channel.node.f8.interrupt_state;
            put(game, frame.at(0u), first);
            const u32 field_1C = slot->is_player;
            put(game, frame.at(8u), context_word);
            put(game, frame.at(4u), field_1C);
            put(game, frame.at(0xCu), 0u);
            call_address(game, callback, {index, frame.at(0u), callback});
        }
        if (notify != 0u && object->race_session.channel.node.f4 != 0u) {
            const Ptr<Object_08891080_2> world = word(game, object + 0x148u);
            call_virtual(game, world, 0x2Cu, {world, index});
            queue_byte_record(game, object->race_session.channel.node.f4, address_of(slot->attached_vector->driver_index));
        }
        reset_and_release_owner(game, pointer_cast<Object_088E8184>(slot));
    }
    stop_race_session_and_unlock(game, object, 0u, 0u);
    return 1u;
}

// Clears the four bytes at +0x4AC and the byte at +0x52B of the object held by argument 0; returns that object.
GT_FUNCTION(0x088E4380u, clear_slot_present_flags, Void, (Game &game, Ptr<Object_088DE24C_2> holder)) {
    for (u32 index = 0u; index != 4u; ++index) holder->f0->f4AC[index] = 0u;
    const Ptr<Object_088EB410> object = holder->f0;
    object->has_present_slots = 0u;
}

// 1 when the virtual at +0x34 of the object held by argument 0 answers nonzero and its byte +0x525 is set, else 0.
GT_FUNCTION(0x088E494Cu, is_query_true_and_flagged, Word, (Game &game, Ptr<Object_088E494C> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088E494C_object> object = holder->f0;
    const bool answered = call_virtual(game, object, 0x34u, {object}).v0 != 0u;
    const bool result = answered && holder->f0->f525 != 0u;
    return result ? 1u : 0u;
}

// 0 only when the object held by argument 0 has byte +0x554 clear and byte +0x525 set, else 1.
GT_FUNCTION(0x088E4A30u, is_override_set_or_unflagged, Word, (Game &game, Ptr<Object_088DE24C_2> self)) {
    const Ptr<Object_088EB410> object = self->f0;
    const bool result = object->is_override != 0u || object->is_flagged == 0u;
    return result ? 1u : 0u;
}

// Address of record `index` (argument 1, 0x90 bytes each) in the table at +0x218 of the object held by argument 0.
GT_FUNCTION(0x088E4C08u, get_table_record, Word, (Game &game, Ptr<Object_088DE24C_2> self, u32 index)) {
    const Ptr<Object_088EB410> object = self->f0;
    return object + index * 0x90u + 0x218u;
}

// Copies the state held by the +0x114 block of the object (holder in argument 0) into argument 1 (may be null), as its
// +0x548 / +0x54C line allows; argument 2 is the byte written when the two agree.
GT_FUNCTION(0x088E5454u, copy_shared_state, Void, (Game &game, Ptr<Object_088E5454> holder, Ptr<Object_088DC180> out, Ptr<Object_08898FF8> mode)) {
    GT_FRAME(0x20u);
    if (out == 0u) return;
    const Ptr<Object_088E5454_object> owner = holder->owner;
    const u32 line = owner->line;
    if (line == 0xFFFFFFFFu) {
        finish_state_737(game.rt, game.ctx, holder, out, owner);
        return;
    }
    const u32 other_line = owner->other_line;
    if (line == other_line) {
        const u32 moved = out->state_records[0u].f2;
        out->state_records[0u].f0 = line;
        out->target_count = moved;
        out->state_records[0u].f1 = mode;
        stage_pending_entries(game, holder->owner->heap, out);
        holder->owner->f514 = 1u;
        finish_state_737(game.rt, game.ctx, holder, out, holder->owner);
        return;
    }
    if (other_line == 0xFFFFFFFFu) {
        finish_state_737(game.rt, game.ctx, holder, out, owner);
        return;
    }

    gt_libc_page_heap_heap_lock(game, owner->heap + 4u);
    const Ptr<Object_088EF2C4> block = holder->owner->heap;
    const Ptr<Object_088E5454_state> state = block->use_alternate_state != 0u ? address_of(block->alternate_state) : address_of(block->primary_state);
    const u32 low_40 = state->f40;
    const u32 high_44 = state->f44;
    const u32 field_38 = state->f38;
    const u32 field_3C = state->f3C;
    out->start_deadline_low = field_38;
    out->start_deadline_high = field_3C;
    if ((low_40 | high_44) != 0u) {
        out->delayed_deadline_low = low_40;
        out->delayed_deadline_high = high_44;
    }
    const u32 field_48 = state->f48;
    const u32 field_4C = state->f4C;
    const u32 field_20 = state->f20;
    const u32 field_24 = state->f24;
    const u32 byte_01 = u8_at(game, state + 0x01u);
    const u32 byte_1A = state->f1A;
    const u32 half_0C = u16_at(game, state + 0x0Cu);
    const u32 byte_0E = u8_at(game, state + 0x0Eu);
    const u32 half_0A = u16_at(game, state + 0x0Au);
    const u32 half_10 = state->f10;
    const u32 byte_00 = u8_at(game, state);
    const u32 field_14 = state->f14;
    const u32 byte_18 = state->f18;
    const u32 byte_19 = state->f19;
    const u32 byte_1B = state->f1B;
    const u32 field_2C = state->f2C;
    const u32 field_28 = state->f28;
    const u32 byte_13 = state->f13;
    out->state_records[0u].f1 = byte_01;
    out->session_result = byte_1A;
    put16(game, out + 0x0Cu, half_0C);
    put8(game, out + 0x0Eu, byte_0E);
    out->state_records[0u].fA = half_0A;
    out->target_count = half_10;
    out->state_records[0u].f0 = byte_00;
    out->done_time_low = field_48;
    out->done_time_high = field_4C;
    out->counter = field_14;
    out->f18 = byte_18;
    out->match_confirmed_flag = byte_19;
    out->f1B = byte_1B;
    out->course_code_low = field_20;
    out->course_code_high = field_24;
    out->f28 = field_28;
    out->f2C = field_2C;
    if (byte_13 != 0u) out->finish_flag = 1u;

    // The +0x30 / +0x34 pair is taken when +0x34 is positive, or zero with a nonzero +0x30.
    const s32 count = state->f34;
    const u32 first = state->f30;
    if (count > 0 || (count == 0 && first != 0u)) {
        out->timeout_deadline_low = first;
        out->timeout_deadline_high = static_cast<u32>(count);
    }
    for (u32 offset = 0x5Cu; offset != 0x11Cu; offset += 0x10u) {
        u32 words[4];
        for (u32 i = 0u; i < 4u; ++i) words[i] = unaligned_word(game, state + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put_unaligned(game, out + offset + i * 4u, words[i]);
    }
    const u32 field_50 = unaligned_word(game, state + 0x50u);
    const u32 field_54 = unaligned_word(game, state + 0x54u);
    const u32 field_58 = unaligned_word(game, state + 0x58u);
    put_unaligned(game, out + 0x54u, field_54);
    put_unaligned(game, out + 0x50u, field_50);
    put_unaligned(game, out + 0x58u, field_58);
    gt_libc_page_heap_heap_unlock(game, holder->owner->heap + 4u);

    const Ptr<Object_088E5454_object> object = holder->owner;
    const u32 selected = object->f510;
    if (selected == 0xFFFFFFFFu) {
        object->f514 = 0u;
    } else {
        object->f514 = selected == out->f1B ? 1u : 0u;
    }
    finish_state_737(game.rt, game.ctx, holder, out, holder->owner);
}

// Whether the object held by argument 0 is busy: from its +0x534, the +0x548 / +0x54C line, the count at +0x550,
// then 0x08B08A58 on +0xA8 and, failing that, the byte at +0x524.
GT_FUNCTION(0x088E5B9Cu, is_busy_2, Word, (Game &game, Ptr<Object_088DE24C_2> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088EB410> object = holder->f0;
    u32 result = 0u;
    if (object->is_busy == 1u) {
        result = 1u;
    } else {
        const u32 line = object->line_id;
        if (line != 0xFFFFFFFFu) {
            if (line != object->current_line) {
                result = 1u;
            } else if (signed_of(object->required_count) >= 2) {
                if (func_08B08A58(game, object->children[3u].f8) != 0u) {
                    result = 1u;
                } else {
                    result = holder->f0->f524;
                }
            }
        }
    }
    return result;
}

} // namespace gt::game
