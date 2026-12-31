// Structured rewrites of functions from 0885F66C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Replaces self by self->[0] and tail-calls the method at vtable slot 0x1C (v0 holds the vtable, as the asm leaves it).
GT_FUNCTION(0x08860058u, Organizer_start_game_object_loop, Void, (Game &game, Ptr<Object_08860058> self)) {
    const Ptr<Object_08860058_object> object = self->f0;
    const Ptr<Object_08860058_table> table = object->table;
    const u32 target = table->target;
    call_address(game, target, {object});
}

// If block (a2) exists and its signed byte +3 is not -1, calls 0x08860AD0(self, a1, code); then tail-calls
// 0x088D7560(self->[0]->[0x5AC], a1, block).
GT_FUNCTION(0x08860AD8u, set_slot_entry_from_block, Void, (Game &game, Ptr<Object_08860AD0> self, u32 arg, Ptr<Object_08860AD8_2> block)) {
    {
        GT_FRAME(0x10u);
        if (block != 0u) {
            const s32 code = s8_at(game, block + 3u);
            if (code != -1) func_08860AD0(game, self, arg, static_cast<u32>(code));
        }
        frame.close();
        set_entry_if_mode_matches(game, self->owner->f5AC, arg, block);
    }
}

// Tail-calls 0x08861168 with the last argument cut to a byte.
GT_FUNCTION(0x088612B8u, func_088612B8, Word, (Game &game, Ptr<Object_08861168> self, u32 name, u32 index, u32 slot, u32 last)) {
    return construct_class_08_3(game, self, name, index, slot, last & 0xFFu);
}

// Copies the derived table of `base` into `out` (returns 0): if base+0x1C34 is set, marks out+0x1C34, runs 0x0888AF70 for
// each of the base+0xD70 words at base+0xD20, then for each of 0x088D9F80(self->[0x5AC]) rows: 0x0888A878 when the
// base row has byte +0x11 and the out row not, 0x0888AD94(out, row, base+0x12B8+0xA8*row), adds the two halfwords at
// base/out+0x1560+0x1B0*row and copies the 100 words at +0x1C.
GT_FUNCTION(0x08861538u, merge_record_tables, Void, (Game &game, Ptr<Object_0885DD70> self, Ptr<Object_08861538_1> out, Ptr<Object_08861538_2> base)) {
    GT_FRAME(0x30u);
    if (base->f1C34 == 0u) {
        return;
    }
    out->f1C34 = 1u;
    if (base->count > 0) {
        u32 index = 0u;
        do {
            const u32 value = base->fD20[index];
            insert_into_ranked_list(game, out, address_of(base->ranked_entries[value]));
            index += 1u;
        } while (static_cast<s32>(index) < base->count);
    }
    u32 row = 0u;
    Ptr<Object_0888A878> src_row = address_of(base->source_row);
    Ptr<Object_0888A878> dst_row = address_of(out->rows[4u]);
    Ptr<Object_0888A878> aux = address_of(base->aux_row);
    u32 offset = 0x1560u;
    for (;;) {
        const u32 rows = func_088D9F80(game, self->f5AC);
        if (static_cast<s32>(row) >= static_cast<s32>(rows)) {
            return;
        }
        if (src_row->f11 != 0u && dst_row->f11 == 0u) {
            copy_record_2(game, dst_row, src_row);
        }
        merge_record_into_slot(game, out, row, aux);
        const Ptr<Object_08861538_dst> dst = out + offset;
        const Ptr<Object_08861538_src> src = base + offset;
        dst->f0 += src->f0;
        dst->f2 += src->f2;
        for (u32 i = 0u; i < 100u; ++i) dst->f1C[i] = src->f1C[i];
        row += 1u;
        ++src_row;
        ++dst_row;
        ++aux;
        offset += 0x1B0u;
    }
}

// Takes the try-lock at self->[0]->[0x3FD4] (returns 1 when already held) and rebuilds the view state: stores three of the
// four byte flags at +0x3FD8..+0x3FDA, updates the region/panel, redraws through the helpers, notifies and
// releases the lock. Returns 0x088D78EC's answer (1 when skipped).
GT_FUNCTION(0x08861CB0u, start_session, Word, (Game &game, Ptr<Object_0885E41C> self, Ptr<Object_08861CB0_1> rect, u32 first_flag, u32 second_flag, u32 third_flag, u32 fourth_flag)) {
    GT_FRAME(0x40u);
    const u32 flag_a = first_flag & 0xFFu;
    const u32 flag_b = second_flag & 0xFFu;
    u32 flag_c = third_flag & 0xFFu;
    const u32 flag_d = fourth_flag & 0xFFu;
    u32 result = 1u;
    {
        const Ptr<Object_08861CB0_lock> lock = address_of(self->owner->lock);
        const u32 held = lock->held_value;
        if (held != 0u) {
            return result;
        }
        lock->held_value = 1u;
    }
    const Ptr<Object_08865F04_2> view = self->owner->race_parameters;
    Class_08CC36F8_construct(game, frame.at(0u));
    u32 region;
    if (flag_a != 0u) {
        const u32 first = func_0885EE70(game, self);
        const u32 second = func_088915C8(game, first);
        read_header_front_part(game, second, frame.at(0u));
        region = frame.at(0u);
    } else {
        region = rect != 0u ? rect.address : view + 0xCu;
    }
    if (flag_d == 0u) {
        set_second_busy_flag(game, view, 1u);
        func_08B1C3E4(game, 0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    func_0889365C(game, self->owner + 0x600u);
    self->owner->f3FD8 = flag_a;
    self->owner->f3FD9 = flag_b;
    self->owner->f3FDA = flag_c;
    u32 object;
    if (flag_c != 0u) {
        set_flags_and_record_list(game, address_of(self->owner->f5CC), 0u, 1u, 1u);
        func_08917AB0(game, address_of(self->owner->f5CC));
        object = self->owner;
    } else {
        object = self->owner;
        if (Ptr<Object_0885DDD8>(object)->f5A9 != 0u || Ptr<Object_0885DDD8>(object)->f5AA == 0u) {
            set_flags_and_record_list(game, address_of(Ptr<Object_0885DDD8>(object)->f5CC), flag_a, flag_b, 0u);
            object = self->owner;
        }
    }
    const u32 start_type = RaceParameter_start_type(game, region);
    const Ptr<Object_0888E77C_2> panel = address_of(Ptr<Object_0885DDD8>(object)->f5CC);
    const u32 online = RaceParameter_online_on(game, region);
    apply_mode_for_index(game, panel, start_type, online);
    if (RaceParameter_online_on(game, region) != 0u) {
        self->owner->table->f1C = 0u;
    } else {
        const Ptr<Object_0885DDD8> owner = self->owner;
        const Ptr<Object_08861CB0_table> table = owner->table;
        const u32 value = flag_a == 0u ? (flag_c == 0u ? 1u : 0u) : 2u;
        table->f1C = value;
    }
    const u32 shown = RaceParameter_online_on(game, region);
    put8(game, view + 0x624u, shown);
    const u32 mode = (flag_c != 0u || flag_a != 0u || flag_b != 0u) ? 1u : 0u;
    const Ptr<Object_0885DDD8> owner = self->owner;
    flag_c = 1u;
    result = 1u;
    if (owner->f5A9 != 0u || owner->f5AA == 0u) {
        const u32 answer = start_race_once(game, view, region, mode);
        result = answer;
        flag_c = answer;
    }
    set_second_busy_flag(game, view, 0u);
    set_first_busy_flag(game, view, 0u);
    func_088D6910(game);
    const Ptr<Object_0890F878> hook = self->owner->hook;
    if (hook != 0u) init_record_defaults(game, hook);
    const Ptr<Object_088CB414> result_cbfd4 = get_driving_line_disp_flags(game);
    const u32 result_edbc = func_0885EDBC(game, self);
    const u32 result_edd4 = func_0885EDD4(game, self);
    set_value_and_update_records(game, result_cbfd4, result_edbc, result_edd4);
    const u32 result_ca548 = get_forwarded_static_instance(game);
    const u32 result_da4b0 = func_088DA4B0(game, view);
    const u32 result_edbc_2 = func_0885EDBC(game, self);
    func_088CA2B0(game, result_ca548, result_da4b0, result_edbc_2);
    const u32 camera = get_static_zero_flag_instance(game);
    func_08916188(game, camera, pointer_cast<Object_088C9544_1>(view->race_session.channel.tail));
    const u32 sky = func_088C7F64(game);
    func_088C95C4(game, sky, pointer_cast<Object_088C9544_1>(view->race_session.channel.tail), region);
    if (flag_c != 0u) self->owner->f5A9 = 0u;
    release_owned_object(game, frame.at(0u));
    return result;
}

// Computes the two remaining extents (a0+0x68 - a0+0x6C*a1, a0+0x78 - a1*a0+0x7C) and tail-calls 0x08863348 with
// (self, first, second, a0+0x68) and t0 = a0+0x7C, t1 = a0+0x6C.
GT_FUNCTION(0x08863600u, create_shared_objects_with_remainder, Word, (Game &game, Ptr<Object_08863348> self, u32 count)) {
    const u32 extent_a = self->extent_a;
    const u32 step_a = self->step_a;
    const u32 extent_b = self->extent_b;
    const u32 step_b = self->step_b;
    return create_shared_objects_once(game, self, extent_a - step_a * count, extent_b - count * step_b);
}

} // namespace gt::game
