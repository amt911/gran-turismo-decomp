// Functions from 088E8000 on, in address order.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// set_first_slot_routine_flag(this, on): as set_second_slot_routine_flag with the flag +0x17, the display's +0x35 and the virtuals
// +0x5C / +0x60.
GT_FUNCTION(0x088E8078u, set_first_slot_routine_flag, Word, (Game &game, Ptr<Object_088E7E94> self, u32 on_word)) {
    const u32 on = on_word & 0xFFu;
    const Ptr<Object_088DB990> display = self->attached_vector;
    self->first_shown_state = static_cast<u8>(static_cast<u8>(on));
    if (display != 0u && self->is_player == 0u) display->f35 = static_cast<u8>(static_cast<u8>(on));
    const Ptr<Object_088A3710> object = self->linked_object;
    return call_slot(game, object, self->first_shown_state != 0u ? 92u : 96u, {object}).v0;
}

// set_second_slot_routine_flag(this, on): sets the flag +0x16 (and the attached display's +0x34 when there is no
// override +0x1C), then the object +0xC's virtual +0x68 (on) or +0x6C (off).
GT_FUNCTION(0x088E80C0u, set_second_slot_routine_flag, Word, (Game &game, Ptr<Object_088E7E94> self, u32 on_word)) {
    const u32 on = on_word & 0xFFu;
    const Ptr<Object_088DB990> display = self->attached_vector;
    self->second_shown_state = static_cast<u8>(static_cast<u8>(on));
    if (display != 0u && self->is_player == 0u) display->f34 = static_cast<u8>(static_cast<u8>(on));
    const Ptr<Object_088A3710> object = self->linked_object;
    return call_slot(game, object, self->second_shown_state != 0u ? 104u : 108u, {object}).v0;
}

// start_pending_busy_state(this) -> whether it switched to busy: only when query_exit_game_flag says no, with an object
// (+0xC), not busy (+0x10), pending (+0x11) and the display's (+0x2B0) +0x2C clear — then +0x10 = 1 and
// +0x11 = 0; an already busy one also answers 1.
GT_FUNCTION(0x088E8108u, start_pending_busy_state, Void, (Game &game, Ptr<Object_088E7E94> self)) {
    {
        GT_FRAME(0x10u);
        if (query_exit_game_flag(game) != 0u) return;
    }
    if (self->linked_object == 0u) return;
    if (self->is_loaded != 0u) {
        return;
    }
    if (self->busy_flag == 0u || self->f2B0->f2C != 0u) return;
    self->is_loaded = 1u;
    self->busy_flag = 0u;
}

GT_FUNCTION(0x088E82E4u, get_entry_or_total, Word, (Game &game, Ptr<Object_088E7E94> table, u32 index)) {
    if (index != 0xFFFFFFFFu) {
        return table->counts[index];
    }
    u32 sum = 0u;
    for (u32 slot = 0u; slot < 3u; ++slot) sum += table->counts[slot];
    return sum;
}

// Copies a byte of the attached object, when there is one.
GT_FUNCTION(0x088E832Cu, latch_attached_byte, Word, (Game &game, Ptr<Object_088E832C> self)) {
    u32 value = self->f2E4;
    if (value != 0u) {
        value = Ptr<Object_088E832C_result>(value)->f36;
        self->attached_byte = static_cast<u8>(value);
    }
    return value;
}

GT_FUNCTION(0x088E8348u, check_state_ready_for_queue, Word, (Game &game, Ptr<Object_088E7E94> self)) {
    GT_FRAME(0x10u);
    u32 result = 1u;
    if (self->is_player != 0u) {
        result = 0u;
        if (self->attached_vector != 0u && self->linked_entry_id != 0u)
            result = Ptr<Object_088E8348_given>(get_sum_if_set(game, self))->f5 != 0u ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x088E845Cu, func_088E845C, Word, (Game &game, Ptr<Object_088E845C> self)) {
    const u32 value = self->f2E4;
    const u32 result = self->f2E0;
    if (value != 0u) return word(game, value + 0x30u);
    return result;
}

// check_entry_active_conditions(this) -> 0 when the byte at +0x2B4 is clear; else 1 when the word at +0x1FC is -1 or
// more; else whether the bytes at +0x14 and +0x15 are both set.
GT_FUNCTION(0x088E8474u, check_entry_active_conditions, Word, (Game &game, Ptr<Object_088E7E94> self)) {
    u32 result = 0u;
    if (self->pending_flag != 0u) {
        if (static_cast<s32>(self->f1FC) >= -1) result = 1u;
        else if (self->first_ready_flag != 0u && self->second_ready_flag != 0u) result = 1u;
    }
    return result;
}

GT_FUNCTION(0x088E84B0u, func_088E84B0, Void, (Game &)) {
}

// 0x088E84B8: store time_low/time_high at self + 0x2D8/+0x2DC; when the object at self + 0x2E4 exists and self + 0x1C is
// clear, store them there too (at +0x18/+0x1C).
GT_FUNCTION(0x088E84B8u, set_timestamp, Void, (Game &game, Ptr<Object_088E84B8> self, u32, u32 time_low, u32 time_high)) {
    const Ptr<Object_088E84B8_target> target = self->f2E4;
    self->time_low = time_low;
    self->time_high = time_high;
    if (target == 0u) return;
    const u32 link = self->link;
    if (link != 0u) return;
    target->time_low = time_low;
    target->time_high = time_high;
}

// 0x088E84E4 (a0 = object, a1 kept): 0x088D0918(a0 + 0x30), then a tail call of 0x088E84B8(a0, a1, -1, -1).
GT_FUNCTION(0x088E84E4u, reset_timestamp_sentinels, Void, (Game &game, Ptr<Object_088E84E4> self)) {
    GT_FRAME(0x10u);
    func_088D0918(game, address_of(self->timestamp_sentinels));
    frame.close();
    set_timestamp(game, pointer_cast<Object_088E84B8>(self), 0u, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

GT_FUNCTION(0x088E8518u, set_state_timestamp, Void, (Game &game, Ptr<Object_088E7E94> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        const u32 ready = u8_at(game, self + 0x30u + 0x26u);
        if (ready == 0u) initialize_timestamp_flags(game, address_of(self->track_progress), flag);
    }
    set_timestamp(game, pointer_cast<Object_088E84B8>(self), flag, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// 0x088E855C (a0 = the object, a2 = x, a3 = y): a leaf that returns the pair (v0, v1) of the range it computes: the bounds are the object's
// words at +0x2D8 (lo) and +0x2DC (hi), or the bounds of the node at +0x2E4 (its words at +0x18 and +0x1C) when that node exists and the
// word at +0x1C is 1. A lo of -1 is "unset": both unset gives (-1, -1). Otherwise v0 = x - lo, and v1 = y - hi - (x < v0), with
// (v0, v1) = (0, 0) when v1 is negative.
GT_FUNCTION(0x088E855Cu, get_elapsed_since_stamp, DoubleWord, (Game &game, Ptr<Object_088E7E94> object, u32, u32 x, u32 y)) {
    u64 result = 0u;
    const u32 unset = 0xFFFFFFFFu;
    const Ptr<Object_088E82AC_mirror> node = pointer_cast<Object_088E82AC_mirror>(object->attached_vector);
    u32 lo = object->stamp_low;
    u32 hi = object->stamp_high;
    if (node != 0u && object->is_player == 1u) {
        lo = node->stamp_low;
        hi = node->stamp_high;
    }
    const u32 span = x - lo;
    if (lo == unset) {
        result = pair(unset, unset);
        if (hi == unset) return result;
    }
    const u32 borrow = x < span ? 1u : 0u;
    const u32 rest = y - hi - borrow;
    result = pair(span, rest);
    if (static_cast<s32>(rest) >= 0) return result;
    return pair(0u, 0u);
}

// get_effective_mode(this) -> the word at +0x38 of the object at +0x2E4 when it is set and +0x1C is 1,
// the word at +0x8 otherwise.
GT_FUNCTION(0x088E85C4u, get_effective_mode, Word, (Game &game, Ptr<Object_088E7E94> self)) {
    const Ptr<Object_088E82AC_mirror> object = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
    u32 value = self->mode;
    if (object != 0u && self->is_player == 1u) value = object->mode;
    return value;
}

// is_effective_flag_set(this) -> the flag byte at +0x2B7, except when the object at +0x2E4 exists and the
// mode at +0x1C is 1: then whether both the flag and that object's byte at +3 are set.
GT_FUNCTION(0x088E85E8u, is_effective_flag_set, Word, (Game &game, Ptr<Object_088E7E94> self)) {
    const u32 flag = self->effective_flag;
    const Ptr<Object_088E82AC_mirror> other = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
    u32 result = flag;
    if (other != 0u && self->is_player == 1u) {
        result = (flag != 0u && other->f3 != 0u) ? 1u : 0u;
    }
    return result;
}

// 0x088E862C (a0 = object, flag = a byte): when the object at +0x2E4 exists and the word at +0x1C is 0, stores the byte at +0x36 of it.
GT_FUNCTION(0x088E862Cu, set_attached_pending_kind, Void, (Game &game, Ptr<Object_088E862C> object, u32 flag)) {
    const Ptr<Object_088E862C_inner> inner = object->inner;
    const u32 flag_byte = flag & 0xFFu;
    if (inner == 0u) return;
    const u32 answer = object->answer;
    if (answer == 0u) inner->pending_kind = static_cast<u8>(flag_byte);
}

// The pending kind of the attached record, or 0 when there is nothing new.
GT_FUNCTION(0x088E864Cu, get_new_pending_kind, Word, (Game &game, Ptr<Object_088E864C> self)) {
    const Ptr<Object_088E864C_record> record = self->f2E4;
    u32 result = 0u;
    if (record != 0u) {
        const u32 kind = record->kind;
        if (kind != 0u && self->f1C == 0u && u32(self->pending_kind) != kind) result = kind;
    }
    return result;
}

GT_FUNCTION(0x088E8688u, mark_linked_entry_flag, Word, (Game &game, Ptr<Object_088E7E94> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088E82AC_mirror> ready = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
    if (ready == 0u) return ready;
    const u32 target = self->linked_entry_id;
    if (target == 0u) return target;
    const u32 busy = self->is_player;
    if (busy != 0u) return busy;
    const Ptr<Object_088E8688_entry> entry = get_sum_if_set(game, self);
    entry->linked_entry_flag = 1u;
    return entry;
}

// get_known_value_pair(this, int *a, int *b) -> whether a pair is known (+0x2B4): the slot +0x2E4's signed bytes
// +0x3E / +0x3D when its entry (get_sum_if_set(this, 1)) is live (+0x5), or this's +0x2A1 / +0x2A0
// without a slot.
GT_FUNCTION(0x088E86D0u, get_known_value_pair, Word, (Game &game, Ptr<Object_088E7E94> self, Ptr<u32> a, Ptr<u32> b)) {
    auto signed_byte = [&](Ptr<s8> at) {
        return static_cast<u32>(*at);
    };
    u32 result = 0u;
    if (self->pending_flag != 0u) {
        const Ptr<Object_088E82AC_mirror> slot = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
        if (slot == 0u) {
            *a = signed_byte(address_of(self->value_a));
            *b = signed_byte(address_of(self->value_b));
            result = 1u;
        } else {
            GT_FRAME(0x20u);
            const Ptr<Object_088E86D0_entry> entry = get_sum_if_set(game, self);
            if (entry != 0u && signed_byte(address_of(entry->f5)) != 0u) {
                *a = signed_byte(address_of(slot->value_a));
                *b = signed_byte(self->attached_vector + 0x3Du);
                result = 1u;
            }
        }
    }
    return result;
}

// set_value_pair(this, a, b) -> whether the pair (a, b) was taken (+0x2C0 / +0x2BC, bytes +0x2A1 / +0x2A0, and
// the slot +0x2E4's +0x3E / +0x3D unless +0x1C is set): only when known (+0x2B4), the slot's entry is live,
// the state (get_effective_mode) is not 3 and a changed.
GT_FUNCTION(0x088E8778u, set_value_pair, Word, (Game &game, Ptr<Object_088E7E94> self, u32 a, u32 b)) {
    if (self->pending_flag == 0u) return 0u;
    GT_FRAME(0x20u);
    const Ptr<Object_088E82AC_mirror> slot = pointer_cast<Object_088E82AC_mirror>(self->attached_vector);
    if (slot != 0u) {
        const Ptr<Object_088E8778_entry> entry = get_sum_if_set(game, self);
        if (entry == 0u || entry->f5 == 0u) {
            return 0u;
        }
    }
    if (get_effective_mode(game, self) == 3u || self->f2C0 == a) {
        return 0u;
    }
    self->f2C0 = a;
    self->f2BC = b;
    self->value_b = static_cast<u8>(b);
    self->value_a = static_cast<u8>(a);
    if (slot != 0u && self->is_player == 0u) {
        slot->value_b = static_cast<u8>(b);
        put8(game, self->attached_vector + 62u, static_cast<u8>(a));
    }
    return 1u;
}

// With the object (+0xC), not busy (+0x10) and shown (+0x2B4): the object's virtual +0xCC(this + 0x2B0, slot, key, list),
// kept in +0x11 and returned; else 0.
GT_FUNCTION(0x088E884Cu, query_object_and_keep_result, Word, (Game &game, Ptr<Object_088E7E94> self, Ptr<Object_088E884C_1> slot, u32 key, u32 list)) {
    const Ptr<Object_088A3710> object = self->linked_object;
    if (object == 0u || self->is_loaded != 0u || self->pending_flag == 0u) return 0u;
    GT_FRAME(0x10u);
    const u32 result = call_pointer(game, object->table->fCC, {object, self + 688u, slot, key, list}).v0;
    self->busy_flag = result;
    return self->busy_flag;
}

// 0x088E89CC: sets the two flag bytes at +0x13 and +0x14 of the object, then jumps into 0x088D08B0 with the
// sub-object at +0x30 as a0 (tail call; v0 = the object, v1 = 1 as the asm leaves them).
GT_FUNCTION(0x088E89CCu, func_088E89CC, Void, (Game &game, Ptr<Object_088E89CC> object)) {
    object->f14 = 1u;
    object->f13 = 1u;
    func_088D08B0(game, address_of(object->f30));
}

GT_FUNCTION(0x088E89E4u, clear_flag_pair_if_set, Void, (Game &game, Ptr<Object_088E7E94> self)) {
    const u32 answer = self->f13;
    if (answer == 0u) return;
    const u32 answer_2 = self->first_ready_flag;
    if (answer_2 == 0u) return;
    self->first_ready_flag = 0u;
    self->f13 = 0u;
}

// reset_car_entry_state(this): resets the race state +0x30 (reset_race_times_and_state, fill_values_with_sentinel) and the table +0x200
// (reset_arrays_and_records); flags +0x13..+0x17 = 0, 0, 1, 0, 1.
GT_FUNCTION(0x088E8CC0u, reset_car_entry_state, Void, (Game &game, Ptr<Object_088E7E94> self)) {
    {
        GT_FRAME(0x10u);
        (void)reset_race_times_and_state(game, address_of(self->track_progress));
        (void)fill_values_with_sentinel(game, address_of(self->track_progress));
        reset_arrays_and_records(game, address_of(self->max_records));
    }
    self->first_shown_state = 1u;
    self->f13 = 0u;
    self->first_ready_flag = 0u;
    self->second_ready_flag = 1u;
    self->second_shown_state = 0u;
}

// 0x088E8D1C: 0x088E85C4 on the record at +0x30 gives a kind (v1); when the record's +0x54 is zero, kind 3 runs 0x088E8A44 (a1 = 7),
// a kind other than 0 that is below the +0x14 limit runs it with a1 = 0, and the byte at +0x2A2 is cleared; otherwise kind 0 or 7
// stores word +0x14 as a halfword at +0x20 and tail-jumps to 0x088E8A44 (a1 = 3).
GT_FUNCTION(0x088E8D1Cu, update_mode_from_progress, Void, (Game &game, Ptr<Object_088E7E94> object)) {
    const Ptr<Object_0888C228_1> record = address_of(object->track_progress);
    GT_FRAME(0x10u);
    const u32 state = get_effective_mode(game, object);
    const u32 flag = record->passage_state;
    if (flag != 0u) {
        if (state == 0u || state == 7u) {
            object->f20 = record->current_lap;
            set_mode(game, object, 3u);
        }
        return;
    }
    if (state == 3u) {
        set_mode(game, object, 7u);
    } else if (state == 0u) {
    } else {
        const s32 level = object->f20;
        if (level + 1 < static_cast<s32>(record->current_lap)) set_mode(game, object, 0u);
    }
    object->mode_flag = 0u;
}

// init_progress_from_object(this, a, b, flag, x): init_track_progress_state on the race state (+0x30) with the colour the
// object +0xC gives (virtual +0x38), a, b, flag and x.
GT_FUNCTION(0x088E9054u, init_progress_from_object, Word, (Game &game, Ptr<Object_088E7E94> self, u32 a, Ptr<Object_08898918_1> b, u32 flag_word, float x)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x40u);
    const Ptr<Object_088A3710> object = self->linked_object;
    const u32 colour = call_pointer(game, object->table->f38, {object, a, b, flag_word}).v0;
    for (u32 k = 0u; k < 16u; k += 4u) put(game, frame.at(k), word(game, colour + k));
    return init_track_progress_state(game, address_of(self->track_progress), frame.at(0u), a, b, flag, x);
}

// 0x088E9258 (a0 / a2 = the two records, context = the selector 0..5): the two are compared field by field - 0: the flag
// pair (word(+0xC) != 0 and word(+4) == 1 and 0x088E85E8) of each, signed; 1: word(+0x48), signed; 2: float(+0x30);
// 3: word(+0xAC), unsigned; 4: 0x088D09CC(+0x30) of each, unsigned; 5: 0x088A595C(word(+0xC) + 8) of each, signed.
// Selectors above 5 answer 0.
GT_FUNCTION(0x088E9258u, compare_by_sort_key, Word, (Game &game, Ptr<Object_088E7E94> first, u32 context, Ptr<Object_088E7E94> second)) {
    GT_FRAME(0x10u);
    u32 answer = 0u;
    switch (context) {
    case 0u: {
        u32 left = 0u;
        if (first->linked_object != 0u && first->entry_type == 1u)
            left = is_effective_flag_set(game, first) != 0u ? 1u : 0u;
        const u32 masked = left & 0xFFu;
        u32 right = 0u;
        if (second->linked_object != 0u && second->entry_type == 1u)
            right = is_effective_flag_set(game, second) != 0u ? 1u : 0u;
        answer = static_cast<s32>(right) < static_cast<s32>(masked) ? 1u : 0u;
        break;
    }
    case 1u:
        answer = static_cast<s32>(second->track_progress.f18) < static_cast<s32>(first->track_progress.f18) ? 1u : 0u;
        break;
    case 2u:
        answer = second->track_progress.current_position < first->track_progress.current_position ? 1u : 0u;
        break;
    case 3u:
        answer = first->track_progress.lowest_value < second->track_progress.lowest_value ? 1u : 0u;
        break;
    case 4u: {
        const u32 left = get_time_if_flagged(game, address_of(first->track_progress));
        const u32 right = get_time_if_flagged(game, address_of(second->track_progress));
        answer = left < right ? 1u : 0u;
        break;
    }
    case 5u: {
        const Ptr<Object_088A3710> left = first->linked_object;
        if (left != 0u) {
            const Ptr<Object_088A3710> right = second->linked_object;
            if (right != 0u) {
                const u32 left_key = CarParameter_race_class_id(game, left + 8u);
                const u32 right_key = CarParameter_race_class_id(game, right + 8u);
                answer = static_cast<s32>(left_key) < static_cast<s32>(right_key) ? 1u : 0u;
            }
        }
        break;
    }
    default:
        break;
    }
    return answer;
}

GT_FUNCTION(0x088E939Cu, Class_08CC3778_construct_2, Word, (Game &game, Ptr<Object_088E939C> self)) {
    GT_FRAME(0x20u);
    self->f8 = 9u;
    self->f0 = 0xFFFFFFFFu;
    self->f4 = 3u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f11 = 0u;
    self->f12 = 0u;
    self->f13 = 0u;
    self->f14 = 0u;
    self->f15 = 1u;
    self->f16 = 0u;
    self->f17 = 1u;
    self->f18 = 0u;
    self->f19 = 0u;
    self->f1C = 0u;
    self->f20 = 0xFFFFu;
    self->f22 = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    self->f1FC = 0xFFFFFFFFu;
    func_088D0578(game, self + 0x200u);
    self->f2A0 = 0xFFu;
    self->f2A1 = 0u;
    self->f2A2 = 0u;
    const Ptr<Object_088E939C_s1> record = static_cast<u32>(operator_new(game, 0x3Cu));
    RecursiveLock_reset(game, address_of(record->lock));
    record->lock.node.f0 = 0u;
    put8(game, record + 0x30u, 0u);
    record->lock.node.f8.count = 0u;
    record->lock.node.f8.interrupt_state = 0u;
    self->f2D0 = 0u;
    self->f2D4 = 0u;
    self->f2B4 = 1u;
    self->f2B0 = record;
    self->f2BC = 0xFFFFFFFFu;
    self->f2C8 = 3u;
    self->f2D8 = 0xFFFFFFFFu;
    self->f2DC = 0xFFFFFFFFu;
    self->f2B5 = 0u;
    self->f2B6 = 0u;
    self->f2B7 = 0u;
    self->f2B8 = 0xFFFFFFFFu;
    self->f2C0 = 0u;
    self->f2C4 = 3u;
    self->f2E0 = 0u;
    self->f2E4 = 0u;
    self->f2E8 = methods_08CC3778;
    self->f2F4 = 0u;
    self->f2EC = 0u;
    self->f2F0 = 0u;
    for (u32 i = 0; i < 3u; ++i) self->f2A4[i] = 0u;
    return 0xFFFFFFFFu;
}

// Initialises a float and four words of 8.
GT_FUNCTION(0x088E9504u, init_value_and_slots, Word, (Game &game, Ptr<Object_088E9504> self, float initial_value)) {
    self->f10 = 8u;
    self->f0 = initial_value;
    self->f4 = 8u;
    self->f8 = 8u;
    self->fC = 8u;
    return 8u;
}

// Forwards to the inner object's vtable slot 0x8C, when there is one.
GT_FUNCTION(0x088E9804u, forward_to_listener_2, Void, (Game &game, u32 first, u32 second, Ptr<Object_088E9804_2> owner)) {
    if (owner == 0u) return;
    const Ptr<Object_088E9804_inner> inner = owner->inner;
    if (inner == 0u) return;
    const Ptr<Object_088E9804_table> table = inner->table;
    call_address(game, table->callback, {inner, first, second});
}

GT_FUNCTION(0x088E9838u, update_boost_ratio, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 from, u32 to)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(Object_088D0F98, local_8, 8u);
    local_8.wrapped_steps = 0u;
    bits(local_8.fraction) = 0u;
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    float value;
    if (from == to) {
        value = 1.0f;
    } else {
        const Ptr<Object_088E9838_first> first = get_slot_subobject(game, self, from);
        local_8.wrapped_steps = first->f14;
        const Ptr<float> second = get_slot_subobject(game, self, from);
        local_8.fraction = *second;
        const Ptr<Object_088E9838_third> third = get_slot_subobject(game, self, to);
        put(game, frame.at(0x10u), third->f14);
        const Ptr<float> fourth = get_slot_subobject(game, self, to);
        put_float(game, frame.at(0x14u), *fourth);
        if (RaceParameter_online_on(game, self + 4u) != 0u) {
            const Ptr<Object_088E9838_from_record> from_record = get_slot_subobject(game, self, from);
            local_8.wrapped_steps = from_record->f18;
            const Ptr<Object_088E9838_to_record> to_record = get_slot_subobject(game, self, to);
            put(game, frame.at(0x10u), to_record->f18);
        }
        const u64 pair = subtract_wrapped_positions(game, &local_8, frame.at(0x10u), get_first_header_float(game, func_088DB5C4(game, self)));
        bits(local_4) = static_cast<u32>(pair >> 32);
        put(game, frame.at(0x20u), static_cast<u32>(pair));
        put(game, frame.at(0x24u), static_cast<u32>(pair >> 32));
        local_0 = static_cast<u32>(pair);
        float magnitude = local_4;
        u32 count = static_cast<u32>(pair);
        u32 sign;
        if (signed_of(count) < 0) {
            magnitude = -magnitude;
            count = 0u - count;
            sign = 1u;
        } else if (magnitude < 0.0f) {
            magnitude = -magnitude;
            count = 0u - count;
            sign = 1u;
        } else {
            sign = 0u;
        }
        if (signed_of(count) > 0) {
            value = get_first_boost_ratio(game, address_of(self->course_codes[0u]), sign) + 1.0f;
        } else {
            const float limit = get_third_boost_value(game, address_of(self->course_codes[0u]), sign);
            if (limit <= magnitude) {
                value = get_first_boost_ratio(game, address_of(self->course_codes[0u]), sign) + 1.0f;
            } else {
                const float second_limit = get_second_boost_value(game, address_of(self->course_codes[0u]), sign);
                if (second_limit < magnitude) {
                    const float a = get_second_boost_value(game, address_of(self->course_codes[0u]), sign);
                    const float b = get_third_boost_value(game, address_of(self->course_codes[0u]), sign);
                    const float c = get_second_boost_value(game, address_of(self->course_codes[0u]), sign);
                    const float d = get_first_boost_ratio(game, address_of(self->course_codes[0u]), sign);
                    value = ((magnitude - a) / (b - c)) * d + 1.0f;
                } else {
                    value = 1.0f;
                }
            }
        }
    }
    const Ptr<Object_088E9838_record> record = get_slot_subobject(game, self, to);
    record->boost_ratio = value;
    const GuestResult result = call_virtual(game, word(game, self + 0x148u), 0x74u, {word(game, self + 0x148u), to}, {value});
}

// The race's per-frame notices: collects car keys (halfwords at race+0x13C) for each kind of event, tells the listener (race+0x134) through its
// virtual slots, records cars for the session (race+0x640), advances car states and finishes the cars past the time limit.
// Arguments: the race and the 64-bit time (low, high). Nothing is done without a world (race+0x148).
GT_FUNCTION(0x088E9B90u, update_race_events, Void, (Game &game, Ptr<Object_08865F04_2> race, u32, u32 time_lo, u32 time_hi)) {
    GT_FRAME(0x70u);
    put(game, frame.at(0x28u), time_lo);
    put(game, frame.at(0x2Cu), time_hi);
    if (word(game, race + 0x148u) == 0u) return;
    const Ptr<Object_08861CB0_1> rules = address_of(race->course_codes[0u]);
    // Counters and results that the original keeps in its frame and reads back after the calls.
    const auto kept = [&](u32 offset) { return word(game, frame.at(offset)); };
    const auto keep = [&](u32 offset, u32 value) { put(game, frame.at(offset), value); };
    const auto key_at = [&](u32 index) { return u16_at(game, word(game, race + 0x138u) + index * 2u); };
    const auto car_of = [&](u32 key) { return race->slot_table + key * 0x2F8u; };
    const auto keys = [&]() { return word(game, race + 0x13Cu); };
    const auto listener = [&]() { return word(game, race + 0x134u); };
    const auto skipped = [&](Ptr<Object_088E7E94> car) {
        return car->track_progress.f25 != 0u || car->track_progress.is_flagged != 0u || u8_at(game, car + 0x56u) != 0u;
    };
    const auto notify = [&](u32 slot, u32 collected) {
        const Ptr<Object_0888B208> object = listener();
        if (object != 0u && collected != 0u) call_virtual(game, object, slot, {object, rules, keys(), collected});
    };
    // A record per collected car for the session (`started`: the byte +5).
    const auto record_cars = [&](u32 bound, bool started) {
        if (s32_at(game, frame.at(bound)) <= 0) return;
        for (u32 index = 0u; index != kept(bound); ++index) {
            const u32 key = Ptr<u16>{keys()}[index];
            const Ptr<Object_088E7E94> car = car_of(key);
            if (car->is_player != 0u) continue;
            const Ptr<Object_0888C228_1> state = address_of(car->track_progress);
            const Ptr<Object_088E5C88_entry> record = get_table_record(game, race->race_session.channel.node.f4, key);
            const u32 slot = state->f30;
            record->key = key;
            put16(game, record + 2u, state->f10);
            put8(game, record + 4u, slot);
            put8(game, record + 5u, started ? 1u : 0u);
            put(game, record + slot * 4u + 0x10u, get_entry_difference(game, state, slot));
            const u32 body = race->slot_table->entries[key].linked_object;
            const float velocity = call_virtual(game, body, 0x1Cu, {body}).f0;
            const u32 speed = truncated_word(psp_mul(velocity, float_of(0x40666666u)));
            if (started) {
                put16(game, record + 0xCu, 0u);
                put16(game, record + 0xEu, 0u);
            }
            put16(game, record + slot * 2u + 0x50u, speed);
            if (started) {
                put(game, record + 8u, state->time);
                put(game, record + 0x70u, state->position);
            } else {
                put(game, record + 0x70u, state->last_row_crossing_time);
            }
            put(game, record + 0x78u, race->f80);
            put(game, record + 0x7Cu, race->f84);
            mark_table_entry(game, race->race_session.channel.node.f4, key);
        }
    };

    if (RaceParameter_with_ghost(game, rules) == 0u) update_boost_ratios(game, race);
    const u32 count = func_088DA160(game, race);
    const bool any = signed_of(count) > 0;
    sort_and_assign_entry_order(game, race);
    const u64 clock = get_elapsed_time_2(game, race);
    const u32 mode_a = static_cast<u32>(divide_unsigned_int64(game, static_cast<u32>(clock), static_cast<u32>(clock >> 32), 0xEA60u, 0u));
    keep(0x1Cu, mode_a);
    keep(0x18u, RaceParameter_complete_type(game, rules));

    u32 collected = 0u;
    for (u32 index = 0u; any && index != count; ++index) {
        const u32 key = key_at(index);
        const Ptr<Object_088E7E94> car = car_of(key);
        if (skipped(car) || car->track_progress.f5B == 0u) continue;
        Ptr<u16>{keys()}[collected] = key;
        ++collected;
    }
    notify(0x60u, collected);
    collected = 0u;
    for (u32 index = 0u; any && index != count; ++index) {
        const u32 key = key_at(index);
        const Ptr<Object_088E7E94> car = car_of(key);
        if (skipped(car) || u8_at(game, race->race_session.channel.head) == 0u) continue;
        if (car->is_player != 0u || car->track_progress.current_value == 0u || car->track_progress.previous_value != 0u) continue;
        Ptr<u16>{keys()}[collected] = key;
        ++collected;
    }
    notify(0x64u, collected);
    if (any) {
        collected = 0u;
        for (u32 index = 0u; index != count; ++index) {
            const u32 key = key_at(index);
            const Ptr<Object_088E7E94> car = car_of(key);
            if (skipped(car) || car->is_player != 0u || car->track_progress.f5A == 0u) continue;
            Ptr<u16>{keys()}[collected] = key;
            ++collected;
        }
        notify(0x68u, collected);
        keep(0x4u, 0u);
        for (u32 index = 0u; index != count; ++index) {
            const u32 key = key_at(index);
            const Ptr<Object_088E7E94> car = car_of(key);
            if (skipped(car) || car->track_progress.mode == 0u || signed_of(car->track_progress.slot_index) <= 0) continue;
            if (signed_of(car->f1FC) < -1) continue;
            const u32 at = kept(0x4u) * 2u;
            keep(0x4u, kept(0x4u) + 1u);
            put16(game, keys() + at, key);
        }
        if (kept(0x4u) != 0u) {
            notify(0x5Cu, kept(0x4u));
            if (race->race_session.channel.node.f4 != 0u && u8_at(game, race + 0x27u) != 0u) record_cars(0x4u, false);
        }
    }

    // the state pass
    keep(0xCu, RaceParameter_race_limit_laps(game, rules));
    keep(0x8u, RaceParameter_race_limit_minute(game, rules));
    keep(0x0u, 0u);      // cars collected
    keep(0x24u, 0u);     // cars done
    keep(0x20u, ~0u);    // the first one done
    keep(0x14u, ~0u);    // the first one past
    keep(0x10u, 0u);     // cars past
    for (u32 index = 0u; any && index != count; ++index) {
        const u32 key = key_at(index);
        const Ptr<Object_088E7E94> car = car_of(key);
        if (skipped(car)) continue;
        const Ptr<Object_0888C228_1> state = address_of(car->track_progress);
        u32 next = kept(0x0u);
        if (state->f24 != 0u) {
            Ptr<u16>{keys()}[next] = key;
            const u32 type = RaceParameter_start_type(game, rules);
            next = kept(0x0u) + 1u;
            const bool starting = type == 1u || RaceParameter_start_type(game, rules) == 6u;
            if (starting && state->current_lap == 1u) {
                if (signed_of(find_first_masked_index(game, race)) < 0 || signed_of(RaceParameter_rolling_player_grid(game, rules)) < 0) {
                    if (kept(0x14u) == ~0u) keep(0x14u, kept(0x0u));
                    keep(0x10u, kept(0x10u) + 1u);
                } else if (find_first_masked_index(game, race) == key && listener() != 0u) {
                    const Ptr<Object_0888B208> object = listener();
                    call_virtual(game, object, 0x44u, {object, rules, word(game, race + 0x138u), count});
                }
            }
            bool finished = false;
            if (kept(0x18u) == 1u) {
                finished = kept(0x8u) != 0u && s32_at(game, frame.at(0x1Cu)) >= s32_at(game, frame.at(0x8u));
            } else if (kept(0x18u) == 0u && kept(0xCu) != 0u) {
                finished = state->current_lap == kept(0xCu) + 1u;
            }
            if (finished) {
                keep(0x20u, kept(0x20u) != ~0u ? kept(0x20u) : kept(0x0u));
                keep(0x24u, kept(0x24u) + 1u);
                set_state_timestamp(game, car, 1u);
            }
            if (listener() != 0u && has_ghost_or_race_type_two(game, rules) == 1u) {
                if (RaceParameter_with_ghost(game, rules) == 0u) {
                    const Ptr<Object_0888B208> object = listener();
                    call_virtual(game, object, 0xBCu, {object, key, key});
                } else {
                    const u32 target = car->f1FC;
                    if (signed_of(target) >= 0) {
                        const Ptr<Object_0888B208> object = listener();
                        call_virtual(game, object, 0xBCu, {object, key, target});
                        const Ptr<Object_08891080_2> world = word(game, race + 0x148u);
                        call_virtual(game, world, 0x48u, {world, target});
                    } else if (signed_of(target) < -1) {
                        const Ptr<Object_0888B208> object = listener();
                        call_virtual(game, object, 0xBCu, {object, key, 0xFFFFFFFFu});
                    }
                }
            }
        }
        if (func_088DAA84(game, race) != 0u && listener() != 0u && state->f44 != state->f40) {
            const Ptr<Object_088E7790> viewer = pointer_cast<Object_088E7790>(race->race_session.channel.depth);
            const u32 behind = car->track_progress.f40;
            const u32 ahead = car->track_progress.f44;
            if (viewer != 0u && signed_of(behind) < signed_of(ahead)) record_delta_at_key(game, viewer, key, key_at(ahead));
            const Ptr<Object_0888B208> reporter = listener();
            call_virtual(game, reporter, 0x74u, {reporter, rules, key, car->track_progress.f44, car->track_progress.f40});
        }
        keep(0x0u, next);
    }
    if (listener() != 0u) {
        if (kept(0x0u) != 0u) {
            notify(0x50u, kept(0x0u));
            if (race->race_session.channel.node.f4 != 0u && u8_at(game, race + 0x27u) != 0u) record_cars(0x0u, true);
        }
        if (kept(0x10u) != 0u) {
            const Ptr<Object_0888B208> object = listener();
            call_virtual(game, object, 0x44u, {object, rules, keys() + kept(0x14u) * 2u, kept(0x10u)});
        }
        // the car states
        for (u32 index = 0u; any && index != count; ++index) {
            const u32 key = key_at(index);
            const Ptr<Object_088E7E94> car = car_of(key);
            const u32 status = car->track_progress.passage_state;
            u32 slot = 0u;
            if (status == 1u) {
                set_mode(game, car, 3u);
                slot = 0x9Cu;
            } else if (status == 3u) {
                set_mode(game, car, 4u);
                slot = 0xA0u;
            } else if (status - 5u < 2u && car->track_progress.is_flagged == 0u) {
                set_mode(game, car, 7u);
                slot = 0xA4u;
            }
            if (slot == 0u) continue;
            const Ptr<Object_0888B208> object = listener();
            call_virtual(game, object, slot, {object, key});
        }
    }
    // the mode's closing report
    const u32 mode = kept(0x18u);
    if (mode == 0u) {
        if (kept(0x24u) != 0u) {
            const Ptr<Object_0888B208> object = listener();
            call_virtual(game, object, 0xA8u, {object, rules, keys() + kept(0x20u) * 2u, kept(0x24u), 0u, 1u});
        }
    } else if (mode == 1u) {
        if (kept(0x8u) != 0u && listener() != 0u && s32_at(game, frame.at(0x1Cu)) >= s32_at(game, frame.at(0x8u))) {
            if (RaceParameter_immediate_finish(game, rules) != 0u) {
                keep(0x24u, 0u);
                for (u32 index = 0u; any && index != count; ++index) {
                    const u32 key = key_at(index);
                    const Ptr<Object_088E7E94> car = car_of(key);
                    const u32 at = kept(0x24u) * 2u;
                    if (car->track_progress.f25 != 0u) continue;
                    put16(game, keys() + at, key);
                    keep(0x24u, kept(0x24u) + 1u);
                    set_state_timestamp(game, car, 0u);
                }
                if (any) keep(0x20u, 0u);
            }
            if (kept(0x24u) != 0u) {
                const Ptr<Object_0888B208> object = listener();
                call_virtual(game, object, 0x6Cu, {object, rules, keys() + kept(0x20u) * 2u, kept(0x24u), 0u, 1u});
            }
        }
    } else if (mode == 3u) {
        const Ptr<Object_0888B208> object = listener();
        if (object != 0u) call_virtual(game, object, 0xA8u, {object, rules, word(game, race + 0x138u), count, 0u, 1u});
    }
    // the cars past the time limit
    const u32 limit_minutes = func_088D5D34(game, rules);
    if (signed_of(limit_minutes) < 0) return;
    const u64 limit = static_cast<u64>(static_cast<s64>(signed_of(limit_minutes)) * 60000);
    collected = 0u;
    for (u32 index = 0u; any && index != count; ++index) {
        const u32 key = key_at(index);
        const Ptr<Object_088E7E94> car = car_of(key);
        if (car->track_progress.f25 != 0u) continue;
        const u64 taken = get_elapsed_since_stamp(game, car, 0u, kept(0x28u), kept(0x2Cu));
        if (static_cast<s64>(limit - taken) > 0) continue;
        Ptr<u16>{keys()}[collected] = key;
        ++collected;
        set_state_timestamp(game, car, 0u);
    }
    const Ptr<Object_0888B208> object = listener();
    if (object == 0u || collected == 0u) return;
    frame.close();
    call_virtual(game, object, 0x6Cu, {object, rules, keys(), collected, 0u, 1u});
}

GT_FUNCTION(0x088EAA7Cu, Class_08CC3800_construct_2, Void, (Game &game, Ptr<Object_088EAA34> self)) {
    GT_FRAME(0x10u);
    initialize_slot_object_base(game, self, 0u);
    self->method_table = methods_08CC3800;
    const Ptr<Object_08B0980C> handle = func_08B0979C(game);
    self->manager = get_object_for_kind(game, handle, 5u);
}

GT_FUNCTION(0x088EAAC4u, func_088EAAC4, Word, (Game &game, Ptr<Object_088EAA34> self)) {
    self->method_table = methods_08CC3800;
    return func_088EB168(game, pointer_cast<Object_088EB088>(self));
}

GT_FUNCTION(0x088EAAD4u, Class_08CC3800_destroy, Word, (Game &game, Ptr<Object_088EAA34> self)) {
    self->method_table = methods_08CC3800;
    return func_088EB168(game, pointer_cast<Object_088EB088>(self));
}

GT_FUNCTION(0x088EAAE4u, Class_08CC3800_destroy_and_free, Void, (Game &game, Ptr<Object_088EAA34> self)) {
    self->method_table = methods_08CC3800;
    {
        GT_FRAME(0x10u);
        func_088EB168(game, pointer_cast<Object_088EB088>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x088EAB18u, func_088EAB18, Word, (Game &)) {
    return 1u;
}

// Sets state 4 and calls virtual slot +0x40 of the member at +0x538.
GT_FUNCTION(0x088EAB7Cu, Class_08CC3800_enter_state_four, Word, (Game &game, Ptr<Object_088EAA34> self)) {
    self->state = 0x4u;
    const Ptr<Object_08B08450> member = self->manager;
    const Ptr<Object_088EAB7C_vtable> vtable = member->method_table;
    low_word_before(game, vtable);
    return call_address(game, vtable->update_state, {member}).v0;
}

GT_FUNCTION(0x088EAB98u, func_088EAB98, Word, (Game &)) {
    return 1u;
}

// 0x088EABA0: a virtual call (slot 0xA4) on the object at self + 0x538.
GT_FUNCTION(0x088EABA0u, Class_08CC3800_call_member_virtual, Word, (Game &game, Ptr<Object_088EAA34> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B08450> object = self->manager;
    return call_virtual(game, object, 0xA4u, {object}).v0;
}

GT_FUNCTION(0x088EB168u, func_088EB168, Word, (Game &game, Ptr<Object_088EB088> self)) {
    self->method_table = methods_08CC38B8;
    return release_object_buffers_and_mutexes(game, pointer_cast<Object_088ED078>(self));
}

GT_FUNCTION(0x088EB178u, Class_08CC38B8_destroy, Word, (Game &game, Ptr<Object_088EB088> self)) {
    self->method_table = methods_08CC38B8;
    return release_object_buffers_and_mutexes(game, pointer_cast<Object_088ED078>(self));
}

GT_FUNCTION(0x088EB188u, Class_08CC38B8_destroy_and_free, Void, (Game &game, Ptr<Object_088EB088> self)) {
    self->method_table = methods_08CC38B8;
    {
        GT_FRAME(0x10u);
        release_object_buffers_and_mutexes(game, pointer_cast<Object_088ED078>(self));
    }
    operator_delete(game, self);
}

// Sets the value and its duration; a duration of 0 or less becomes 100.
GT_FUNCTION(0x088EB1D4u, set_value_and_duration, Void, (Game &game, Ptr<Object_088EB1D4> self, u32 value, s32 duration)) {
    self->f590 = value;
    if (duration > 0) {
        self->duration = static_cast<u32>(duration);
        return;
    }
    self->duration = 0x64u;
}

GT_FUNCTION(0x088EB1F0u, func_088EB1F0, Word, (Game &game, Ptr<Object_088EB1F0> self)) {
    return self->f594;
}

// Increments the counter at a1+0x570.
GT_FUNCTION(0x088EB1F8u, func_088EB1F8, Word, (Game &game, u32, Ptr<Object_088EB1F8_1> object)) {
    const u32 count = object->f570 + 1u;
    object->f570 = count;
    return count;
}

// func_088EB1F8 with other constants:
GT_FUNCTION(0x088EB208u, func_088EB208, Word, (Game &game, u32, Ptr<Object_088EB208_1> object)) {
    const u32 count = object->count + 1u;
    object->count = count;
    return count;
}

// Class_08CC3800_enter_state_four with other constants:
GT_FUNCTION(0x088EB218u, Class_08CC38B8_enter_state_four, Word, (Game &game, Ptr<Object_088EB088> self)) {
    self->state = 0x4u;
    const Ptr<Object_08B08450> member = self->manager;
    const Ptr<Object_088EAB7C_vtable> vtable = member->method_table;
    low_word_before(game, vtable);
    return call_address(game, vtable->enter_state_four, {member}).v0;
}

GT_FUNCTION(0x088EB300u, func_088EB300, Word, (Game &game, Ptr<Object_088EB300> self)) {
    return self->f530 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088EB30Cu, check_attached_helper_fa4, Word, (Game &game, Ptr<Object_088EB300> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (func_088EB300(game, self) != 0u) {
        const Ptr<Object_088EB30C_object> object = self->attached_object;
        result = call_pointer(game, object->method_table->fA4, {object}).v0 != 0u ? 1u : 0u;
    }
    return result;
}

// 0x088EB388: the word at +0x538 is the object, its vtable's slot 0xB4 answers.
GT_FUNCTION(0x088EB388u, query_member_3, Word, (Game &game, Ptr<Object_088EB388> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088EB388_self> self = holder->member;
    const Ptr<Object_088EB388_vtable> vtable = self->method_table;
    return call_pointer(game, vtable->fB4, {self}).v0;
}

// 0x088EB410 (a0 = this): a 0x1B-byte descriptor on the stack (twelve 0xFFFF halfwords and three zero bytes) and a
// 0x120-byte buffer at stack + 0x20. The host at +0x538 is asked through +0x68 with the signed half at +0x57C,
// 0x08CA0AD8, the descriptor and 1, then through +0x70 with the answer; the results land at +0x55C and +0x11C. The
// buffer is cleared (0x08B36018, 0x120) and the same two calls run with the half at +0x580, 0x08CA0B14 and the buffer;
// the answers land at +0x558 and feed 0x088ED6F4(this, second answer) and the +0x84 virtual with the sign-extended
// halfword of the first one.
GT_FUNCTION(0x088EB410u, initialize_host_descriptor_data, Word, (Game &game, Ptr<Object_088EB410> self)) {
    GT_FRAME(0x150u);
    const u32 descriptor = frame.at(0u);
    GT_LOCAL(u8, buffer, 0x20u);
    for (u32 offset = 0u; offset < 0x18u; offset += 2u) put16(game, descriptor + offset, 0xFFFFu);
    put8(game, descriptor + 0x18u, 0u);
    put8(game, descriptor + 0x19u, 0u);
    put8(game, descriptor + 0x1Au, 0u);
    const Ptr<Object_088EB410_host> host = self->host;
    const u32 first = call_pointer(game, host->method_table->f68, {host, static_cast<u32>(self->f57C), text_08CA0AD8, 0u, descriptor, 1u}).v0;
    self->f55C = first;
    const Ptr<Object_088EB410_host> host2 = self->host;
    const Ptr<s16> second = call_pointer(game, host2->method_table->f70, {host2, first}).v0;
    self->entry_table = second;
    gt_libc_memset(game, &buffer, 0u, 0x120u);
    const Ptr<Object_088EB410_host> host3 = self->host;
    const u32 third = call_pointer(game, host3->method_table->f68, {host3, static_cast<u32>(self->f580), text_08CA0B14, 0u, address_of(buffer), 1u}).v0;
    self->f558 = third;
    const Ptr<Object_088EB410_host> host4 = self->host;
    const u32 fourth = call_pointer(game, host4->method_table->f70, {host4, third}).v0;
    set_child_value(game, self, fourth);
    const Ptr<Object_088EB410_host> host5 = self->host;
    return call_pointer(game, host5->method_table->f84, {host5, static_cast<u32>(static_cast<s32>(static_cast<s16>(third)))}).v0;
}

GT_FUNCTION(0x088EB644u, forward_values_to_member, Word, (Game &game, Ptr<Object_088EB644> self, Ptr<Object_088EB644_1> other)) {
    u32 result = 0u;
    bool tail = false;
    Ptr<Object_088EB644_first> object = 0u;
    u32 target = 0u;
    u32 tail_arg = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088EB644_first> first = self->f538;
        call_pointer(game, first->f0->f80, {first, other->f4});
        const Ptr<Object_088EB644_first> second = self->f538;
        result = call_pointer(game, second->f0->f80, {second, other->f8}).v0;
        if (other->f10 != 0u) {
            object = self->f538;
            const Ptr<Object_088EB644_vtable> vtable = object->f0;
            target = vtable->f80;
            tail_arg = other->fC;
            tail = true;
        }
    }
    if (tail) {
        low_word_before(game, target);
        return call_pointer(game, target, {object, tail_arg}).v0;
    }
    return result;
}

GT_FUNCTION(0x088EB6C4u, func_088EB6C4, Word, (Game &game, Ptr<Object_088EB088> self)) {
    GT_FRAME(0x10u);
    {
        Ptr<Object_08B08450> object = self->manager;
        return call_pointer(game, object->method_table->fE0, {object}).v0;
    }
}

GT_FUNCTION(0x088EB6ECu, query_attached_helper_fe4, Word, (Game &game, Ptr<Object_088EB6EC> self)) {
    GT_FRAME(0x10u);
    {
        Ptr<Object_088EB6EC_object> object = self->f538;
        return call_pointer(game, object->f0->fE4, {object}).v0;
    }
}

// func_088EB6C4 with other constants:
GT_FUNCTION(0x088EB72Cu, func_088EB72C, Word, (Game &game, Ptr<Object_088EB088> self)) {
    GT_FRAME(0x10u);
    {
        Ptr<Object_08B08450> object = self->manager;
        return call_pointer(game, object->method_table->fB0, {object}).v0;
    }
}

GT_FUNCTION(0x088EB7B4u, func_088EB7B4, Word, (Game &game, Ptr<Object_088EB7B4> self)) {
    return self->f5B8;
}

GT_FUNCTION(0x088EB7BCu, func_088EB7BC, Word, (Game &game, Ptr<Object_088EB7BC> self)) {
    return self->f5B9;
}

// 0x088EB7C4 (a0 = object): store the four vtable results at +0x548/+0x54C/+0x550, return 6 when the
// +0xBC virtual reports, else run the +0x10 virtual and return 0.
GT_FUNCTION(0x088EB7C4u, refresh_cached_host_values, Word, (Game &game, Ptr<Object_088EB530> self)) {
    GT_FRAME(0x10u);
    update_record_ready_flags(game, self);
    const Ptr<Object_088EB530_manager> object1 = self->manager;
    self->f548 = call_pointer(game, object1->method_table->f94, {object1}).v0;
    const Ptr<Object_088EB530_manager> object2 = self->manager;
    self->f54C = call_pointer(game, object2->method_table->f90, {object2}).v0;
    const Ptr<Object_088EB530_manager> object3 = self->manager;
    self->f550 = call_pointer(game, object3->method_table->f98, {object3}).v0;
    const Ptr<Object_088EB530_manager> object4 = self->manager;
    const u32 report = call_pointer(game, object4->method_table->fBC, {object4}).v0;
    if (report != 0u) { low_word_before(game, 6u); return 6u;  }
    const Ptr<Object_088EB7C4_table> table = self->table;
    call_address(game, table->f10, {self});
    return 0u;
}

// func_088F0F9C with other constants:
GT_FUNCTION(0x088EB954u, func_088EB954, Word, (Game &game, u32 a0, Ptr<Object_088EB868> object)) {
    return apply_helper_id(game, object, (a0));
}

// Sets up the screen: resets its four slots, registers the handlers and the widget callbacks; 0 if the widget is not ready.
GT_FUNCTION(0x088EB964u, set_up_screen, Word, (Game &game, Ptr<Object_088EB964> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B08544> widget = self->f538;
    if (call_pointer(game, widget->method_table->f9C, {widget}).v0 == 0u) {
        func_08B0A998(game, 0x25u);
        return 0u;
    }
    self->f588 = 0u;
    u32 slot = self;
    for (u32 i = 0; i != 4u; ++i) {
        put(game, slot + 0x598u, 0xFFFFFFFFu);
        put(game, slot + 0x5A8u, 0u);
        slot += 0x4u;
    }
    g_08CDD580 = 0x088EC61Cu;
    g_08CDD400 = 0x088EBCBCu;
    g_08CDD3C8 = 0x088EC3C4u;
    g_08CDD3E0 = 0x088EBCFCu;
    g_08CDD57C = 0x088EC56Cu;
    g_08CDD3C4 = 0x088EC328u;
    set_first_callback(game, self->f538, 0x088EB1F8u, self);
    set_second_callback(game, self->f538, 0x088EB208u, self);
    const Ptr<Object_08B08544> third = self->f538;
    self->f570 = 0u;
    self->f574 = 0u;
    set_third_callback(game, third, 0x088EB954u, self);
    const Ptr<Object_08B08544> fourth = self->f538;
    call_pointer(game, fourth->method_table->fF8, {fourth, 0x088EC28Cu, self});
    const Ptr<Object_08B08544> fifth = self->f538;
    self->f5B8 = 0u;
    self->f5B9 = 0u;
    add_handler(game, fifth, 0x088EE14Cu, self);
    set_fifth_callback(game, self->f538, 0x088ED758u, self);
    return 1u;
}

// Both virtual checks (+0x9C, then +0x4C with the argument) of the member at +0x538.
GT_FUNCTION(0x088EBB90u, Class_08CC38B8_can_member_accept, Word, (Game &game, Ptr<Object_088EB088> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B08450> member = self->manager;
    u32 accepted = 0u;
    if (call_pointer(game, member->method_table->f9C, {member}).v0 != 0u) {
        const Ptr<Object_08B08450> again = self->manager;
        if (call_pointer(game, again->method_table->f4C, {again, argument_value}).v0 != 0u) accepted = 1u;
    }
    return accepted;
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x088EBBF8 (a0 = self, flag_word = a flag byte): the virtual at +0x9C of the device at +0x538 must answer non-zero. Then
// 0x08B08AC0(word(self + 0xA8)) is the third argument, 0x088D4808() the fourth (and its v0 is what the context holds when
// the device's virtual at +0x2C starts), and the call is (device, argument, third, fourth, flag). A non-zero answer clears
// self's +0x574 and +0x560..+0x570 and gives 1; anything else 0.
GT_FUNCTION(0x088EBBF8u, Class_08CC38B8_submit_pending_object, Word, (Game &game, Ptr<Object_088EB088> self, u32 flag_word)) {
    GT_FRAME(0x20u);
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08B08450> device = self->manager;
    if (call_virtual(game, device, 0x9Cu, {device}).v0 == 0u) {
        return 0u;
    }
    const Ptr<Object_08B08450> owner = self->manager;
    const Ptr<Object_08B089DC> argument_value = self->pending_object;
    const u32 function = owner->method_table->f2C;
    const u32 produced = func_08B08AC0(game, argument_value);
    const u32 extra = func_088D4808(game);
    if (call_address(game, function, {owner, argument_value, produced, extra, flag}).v0 == 0u) {
        return 0u;
    }
    self->f574 = 0u;
    self->poll_count = 0u;
    self->f564 = 0u;
    self->f568 = 0u;
    self->f570 = 0u;
    return 1u;
}

} // namespace gt::game
