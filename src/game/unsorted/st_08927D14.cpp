// Structured rewrites of functions from 08927D14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (a0 = this, a1 = cursor): 0x089273D8(this) answers a holder whose virtual +0x0C is tested with 1 and, when that is
// zero, with 0x40; a non-negative word at this + 0x1FB0 then lets the cursor counter at +8 move by one (down for a
// nonzero answer, up for zero), clamped to [0, cursor + 4 - 1]. 0x08927BE4(this, cursor, 0, answer) runs and, when it
// answers nonzero, 0x089274C8(this, cursor); three flags are cleared, cursor + 0xC receives cursor + 8 and v0 is that word.
GT_FUNCTION(0x08927D14u, step_cursor_on_input, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08927148_1> cursor)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const auto query = [&](u32 flag) {
        const u32 holder = func_089273D8(game, self);
        return call_virtual(game, holder, 0xCu, {holder, flag}).v0;
    };
    if (query(1u) == 0u && query(0x40u) == 0u) return;
    const u32 state = self->f1FB0;
    if (signed_of(state) < 0) return;
    const u32 answer = query(0x40u);
    const u32 counter = cursor->current_index;
    u32 moved = answer != 0u ? counter - 1u : counter + 1u;
    cursor->current_index = moved;
    const u32 limit = cursor->count;
    if (signed_of(moved) >= signed_of(limit)) {
        cursor->current_index = 0u;
    } else if (signed_of(moved) < 0) {
        cursor->current_index = limit - 1u;
    }
    const u32 passed = query(0x40u);
    const u32 advanced = skip_to_usable_entry(game, self, cursor, 0u, passed);
    if (advanced != 0u) select_entry_from_record(game, self, cursor);
    self->f1FCD = 0u;
    self->counter = 0u;
    self->selector = 0u;
    const u32 value = cursor->current_index;
    cursor->next_index = value;
}

// (a0 = this, a1 = argument): 0x0892A604(this + 4), then tail-calls 0x0892A58C(this, argument).
GT_FUNCTION(0x0892A614u, func_0892A614, Word, (Game &game, Ptr<Object_0892A58C> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        func_0892A604(game, address_of(self->records));
    }
    return func_0892A58C(game, self, value);
}

// Same as 0x0892A614: 0x0892A604(this + 4), then tail-calls 0x0892A58C(this, argument).
GT_FUNCTION(0x0892A650u, func_0892A650, Word, (Game &game, Ptr<Object_0892A58C> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        func_0892A604(game, address_of(self->records));
    }
    return func_0892A58C(game, self, value);
}

// (a0 = flag word, a1 = table of two words, a2 = parameter block, a3 = command, t0 = amount, t1 = flag byte): the
// jump-table dispatcher of the parameter block's commands; each command returns at once or ends in a tail call. The
// block is written at +2 / +7 / +0x14 (bytes), +0x2C (float) and +0x34 (word). Commands 9, 10, 14 and 15 share the
// gate `flag != 0 ? amount != 0 : amount >= 0x4000`; v0 is left as the last scratch value (void).
GT_FUNCTION(0x0892AE14u, apply_parameter_command, Void, (Game &game, u32 flags_word, Ptr<Object_0892AE14_1> table, Ptr<Object_0892A7F0_3> parameters, u32 command, u32 amount, u32 gate_flag)) {
    const u32 flags = gate_flag & 0xFFu;
    GT_FRAME(0x10u);  // the frame itself is never addressed (the tail callees get the caller's stack)
    const auto passes = [&] { return flags == 0u ? signed_of(amount) >= 0x4000 : amount != 0u; };
    if (command >= 0x14u) return;
    switch (command) {
    case 0u:
        break;
    case 1u:
    case 2u:
        frame.close();
        set_handle_with_kind(game, parameters, amount, table->f0);
        return;
    case 3u:
        frame.close();
        set_handle_with_kind(game, parameters, 0u - amount, table->f0);
        return;
    case 4u:
        frame.close();
        set_first_capped_value(game, parameters, amount, table->capped_value);
        return;
    case 5u:
        frame.close();
        set_second_capped_value(game, parameters, amount);
        return;
    case 6u:
        frame.close();
        set_fifth_capped_value(game, parameters, amount, (flags_word >> 1) & 1u);
        return;
    case 7u:
        frame.close();
        set_fourth_capped_value(game, parameters, amount);
        return;
    case 8u:
        frame.close();
        set_third_capped_value(game, parameters, amount);
        return;
    case 9u:
        if (!passes()) return;
        parameters->count += 1u;
        return;
    case 10u:
        if (!passes()) return;
        parameters->count -= 1u;
        return;
    case 11u:
        if ((flags_word & 4u) == 0u) return;
        func_0892AB4C(game, parameters, amount);
        if ((flags_word & 8u) != 0u) return;
        parameters->parameter_flags |= 4u;
        return;
    case 12u:
        if ((flags_word & 4u) == 0u) return;
        frame.close();
        func_0892AB60(game, parameters, amount);
        return;
    case 13u:
        if ((flags_word & 4u) == 0u) return;
        frame.close();
        func_0892AB6C(game, parameters, amount);
        return;
    case 14u:
        if (!passes()) return;
        parameters->f7 |= 2u;
        return;
    case 15u:
        if (!passes()) return;
        parameters->f7 |= 4u;
        return;
    case 16u: {
        const float step = static_cast<float>(signed_of(amount - 0x4000u)) * float_of(0x38800000u);
        if (std::fabs(float(parameters->extra.f0)) < std::fabs(step)) parameters->extra.f0 = step;
        return;
    }
    case 17u: {
        const float step = static_cast<float>(signed_of(0u - amount)) / float_of(0x46FFFE00u);
        if (std::fabs(float(parameters->extra.f0)) < std::fabs(step)) parameters->extra.f0 = step;
        return;
    }
    case 18u: {
        const float step = static_cast<float>(signed_of(amount)) / float_of(0x46FFFE00u);
        if (std::fabs(float(parameters->extra.f0)) < std::fabs(step)) parameters->extra.f0 = step;
        return;
    }
    case 19u:
        parameters->amount = amount;
        return;
    default:
        break;
    }
}

// (a0 = this): stores the vtable 0x08CC6740, releases the object held at this + 0x264 through the first virtual of its
// vtable with the word at this + 0x260 (clearing both), runs 0x08B22550(this) and tail-calls 0x08B64654(this).
GT_FUNCTION(0x0892B974u, Class_08CC6740_destroy_and_free, Void, (Game &game, Ptr<Object_0892B974> self)) {
    const Ptr<Object_0892B974_member> member = address_of(self->member);
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        self->method_table = methods_08CC6740;
        const u32 held = member->held;
        if (held != 0u) {
            call_virtual(game, held, 0u, {held, member->f0});
            member->held = 0u;
            member->f0 = 0u;
        }
        func_08B22550(game, pointer_cast<Object_08B21A98>(self));
    }
    operator_delete(game, self);
}

// (a0 = this): stores the vtable 0x08CC6740, releases the object held at this + 0x264 through the first virtual of its
// vtable with the word at this + 0x260 (clearing both) and tail-calls 0x08B22550(this).
GT_FUNCTION(0x0892BC00u, destroy_object_with_held_child, Word, (Game &game, Ptr<Object_0892B974> self)) {
    const Ptr<Object_0892B974_member> member = address_of(self->member);
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        self->method_table = methods_08CC6740;
        const u32 held = member->held;
        if (held != 0u) {
            call_virtual(game, held, 0u, {held, member->f0});
            member->held = 0u;
            member->f0 = 0u;
        }
    }
    return func_08B22550(game, pointer_cast<Object_08B21A98>(self));
}

// (a0 = self): walks the 0x72 eight-byte entries of the table at 0x08C8AB10 (the word at +0 passed as a0, self as a1),
// calls guest::strcmp on each and returns the index of the first that returns 0, or -1 when every call returns nonzero.
GT_FUNCTION(0x0892C8DCu, find_name_index, Word, (Game &game, Ptr<u8> self)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    Ptr<Object_0892C8DC_entry> entry = &g_name_index_entry;
    for (u32 index = 0u; index != 0x72u; ++index, ++entry) {
        if (gt_libc_strcmp(game, entry->name, self) == 0u) {
            return index;
        }
    }
    return 0xFFFFFFFFu;
}

// (a0 = self): 0x08936DBC(self), then 0x089378D4(0x089363FC(), word(0x08D69524), self); clears the two register arrays
// at 0x08CF296C and 0x08CF297C and returns the end address 0x08CF2984.
GT_FUNCTION(0x0892EE54u, init_display_text_and_clear_registers, Void, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    create_instance_2(game);
    const Ptr<Object_089364AC> answer = SpecDB_instance(game);
    set_display_text_by_key(game, answer, g_language_setting->language_index, self);
    Ptr<u32> first = &g_ring_slot_table;
    Ptr<u32> second = table_ring_slots;
    do {
        *first = 0u;
        ++first;
        *second = 0u;
        ++second;
    } while (first != data_display_text_end_marker);
}

// (a0 = owner, a1 = pairs, a2 = values, a3 = count, t0 = flag): n = 0x0893205C(); for n > 0 and count > 0, for each
// i < count the pair (first, second) = 0x08932100(owner, i % n) is stored at pairs + 8i, k = 0x08930458(first, second)
// is its divisor, and values + 4i is (0x08B1ED60 or 0x08B1ECC8, by flag)(sp, second) % k for k > 0 (else 0). Returns 0
// when n <= 0 and 1 otherwise.
GT_FUNCTION(0x089304D0u, fill_random_entry_picks, Word, (Game &game, Ptr<Object_08838DA8> owner, Ptr<Object_0884CC18_1> pairs, Ptr<Object_089304D0_2> values, s32 count, u32 flag)) {
    GT_FRAME(0x40u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {31u, 0x30u}});
    const s32 n = signed_of(get_file_data_first_word(game, owner));
    if (n <= 0) {
        return 0u;
    }
    GT_LOCAL(Object_08B1ED60, scratch, 0u);
    scratch.random_state = flag;
    if (count <= 0) {
        return 1u;
    }
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_0884CC18_1> pair = pairs + 8u * static_cast<u32>(i);
        const Ptr<Object_089304D0_2> slot = values + 4u * static_cast<u32>(i);
        const u64 made = get_entry_first_pair(game, owner, static_cast<u32>(i % n));
        const u32 first = static_cast<u32>(made);
        const u32 second = static_cast<u32>(made >> 32);
        pair->f0 = first;
        pair->f4 = second;
        const u32 divisor = get_car_entry_count(game, first, second);
        u32 result = 0u;
        if (signed_of(divisor) > 0) {
            const u32 value = flag != 0u ? step_random_state(game, &scratch)
                                         : get_time_mixed_random(game);
            result = value % divisor;
        }
        slot->f0 = result;
    }
    return 1u;
}

// (a0 = self, a2 = out): 0x089363FC(a0), then 0x08936544(its result, self, 0x27, frame); when that answers nonzero the
// three words of the frame are stored at out (+0 = first, +4 = second, +8 = third) and 1 is returned, else 0.
GT_FUNCTION(0x08930A28u, get_record_three_words, Word, (Game &game, u32 self, u32, Ptr<Object_08930A28_2> out)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const Ptr<Object_089364AC> handle = SpecDB_instance(game);
    if (load_resource_from_indexed_table(game, handle, self, 0x27u, frame.at(0u)) == 0u) {
        return 0u;
    }
    const u32 first = word(game, frame.at(0u));
    const u32 second = word(game, frame.at(4u));
    const u32 third = word(game, frame.at(8u));
    out->short_name_index = third;
    out->name_index = first;
    out->f4 = second;
    return 1u;
}

// (a0 = table, a1 = modulus, a2 = first_out, a3 = second_out, t0 = rounds, t1 = mode): with modulus <= 0 returns 0;
// otherwise stores mode at sp and, for each of `rounds` (if any) entries, picks table[(random % modulus) * 8] where
// random is 0x08B1ECC8(sp) for mode 0 else 0x08B1ED60(sp), stores its pair at first_out + 8i, and second_out + 4i gets
// (random % 0x08930458(pair)) when that divisor is positive (else 0); returns 1.
GT_FUNCTION(0x0893156Cu, pick_random_table_entries, Word, (Game &game, Ptr<Object_0893156C> table, u32 modulus, Ptr<Object_0893156C_2> first_out, Ptr<u32> second_out, u32 rounds, u32 mode)) {
    GT_FRAME(0x40u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {31u, 0x30u}});
    if (signed_of(modulus) <= 0) {
        return 0u;
    }
    const u32 state = frame.at(0u);
    put(game, state, mode);
    if (signed_of(rounds) <= 0) return 1u;
    const auto next_random = [&]() {
        return call_address(game, mode == 0u ? 0x08B1ECC8u : 0x08B1ED60u, {state}).v0;
    };
    for (u32 round = 0u; round != rounds; ++round, ++first_out, ++second_out) {
        const Ptr<Object_0893156C> entry = table + (next_random() % modulus) * 8u;
        const u32 low = entry->low;
        const u32 high = entry->f4;
        first_out->low = low;
        first_out->high = high;
        const u32 bound = get_car_entry_count(game, low, high);
        u32 value = 0u;
        if (signed_of(bound) > 0) value = next_random() % bound;
        *second_out = value;
    }
    return 1u;
}

// (a0 = self): stores the vtable 0x08CC67A8 at self, stores the result of 0x08937AF4(0xA0) at self + 4, calls
// 0x0893168C(self) and tail-calls 0x08931B58(self).
GT_FUNCTION(0x08931B74u, Class_08CC67A8_construct, Void, (Game &game, Ptr<Object_08838DA8> self)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        self->method_table = methods_08CC67A8;
        self->block = func_08937AF4(game, 0xA0u);
        func_0893168C(game, self);
    }
    reset_ids_and_release(game, self);
}

} // namespace gt::game
