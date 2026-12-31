// Structured rewrites of functions from 0885FAA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885FAA4 {

using namespace gt::game::structured;

namespace {

// The two 0x30-byte records several functions keep on their stack: built in order, destroyed in reverse.
static void construct_entries_020(Runtime &rt, AllegrexContext &ctx, u32 entries) {
    for (u32 i = 0u; i < 2u; ++i) call(rt, ctx, 0x08897B8Cu, {entries + i * 0x30u});
}
static void destroy_entries_020(Runtime &rt, AllegrexContext &ctx, u32 entries) {
    for (u32 i = 2u; i-- > 0u;) call(rt, ctx, 0x088978B4u, {entries + i * 0x30u});
}

// Marks the owner's byte +0x5A9, puts `self` and its four callbacks into the object at +0x5B8, then runs 0x0885E7DC.
static void install_callbacks_020(Runtime &rt, AllegrexContext &ctx, u32 self) {
    // The owner and its object are reloaded between the stores, as a store may alias them.
    put8(rt, word(rt, self) + 0x5A9u, 1u);
    put(rt, word(rt, word(rt, self) + 0x5B8u) + 0x30u, self);
    put(rt, word(rt, word(rt, self) + 0x5B8u) + 0x2Cu, 0x08860B3Cu);
    const u32 menu = word(rt, word(rt, self) + 0x5B8u);
    put(rt, menu + 0x24u, 0x0885F550u);
    put(rt, menu + 0x20u, 0x08861FD0u);
    const u32 owner = word(rt, self);
    put(rt, word(rt, owner + 0x5B8u) + 0x28u, 0x08860C2Cu);
    call(rt, ctx, 0x0885E7DCu, {self, owner, menu});
}

} // namespace

} // namespace st_0885FAA4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0885FAA4;

// Applies record `index` of `self` if 0x08866510 flags it; `selection` -1 also uses the record's word +0x24.
// Returns 1 when it was applied, else 0.
GT_FUNCTION(0x0885FAA4u, set_up_entry_from_record, Word, (Game &game, Ptr<Object_0885DDD8> self, u32 index, u32 selection)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(Object_08866510_2, local_8, 8u);
    GT_LOCAL(Object_0881AFA0_1, header, 0u);
    GT_LOCAL(Object_0885C1D0_3, entries, 0x40u);
    const Ptr<Object_0885F938_entry> record = address_of(self->entries[index]);
    create_car_parameter(game, &header, 0u);
    construct_entries_020(game.rt, game.ctx, address_of(entries));
    load_parameters_from_record_2(game, record->parameters, record->f48, &local_8, pointer_cast<Object_08866510_3>(&header), pointer_cast<Object_08866510_4>(&entries));
    u32 applied = 0u;
    if (local_8.f9 != 0) {
        const u32 found = get_entry_vehicle(game, self->race_parameters, index);
        const u32 limit = selection == 0xFFFFFFFFu ? u32(record->limit) : 0xFFFFFFFFu;
        create_slot_drivers(game, self, index, &entries, found, limit, record->is_usable, record->f18);
        if (selection == 0xFFFFFFFFu) {
            const u32 value = record->limit;
            const Ptr<Object_0885FAA4_object> object = get_slot_object(game, self->slot_objects, index, value);
            call_virtual(game, object, 0x10u, {object, 0u});
            call_virtual(game, object, 0x1Cu, {object, 0u});
            object->fB = 0u;
        }
        record->f19 = 1u;
        applied = 1u;
        const Ptr<Object_08865F04_2> list = self->slot_objects;
        func_088F8A84(game, list, index, record->limit);
    }
    destroy_entries_020(game.rt, game.ctx, address_of(entries));
    release_info_and_object(game, &header);
    return applied;
}

// Looks up car `index` of the owner at *self, deep-copies it into `source` when given, then rebuilds record `index`
// with its word +0x24 cleared.
GT_FUNCTION(0x0885FF1Cu, rebuild_entry_from_record, Void, (Game &game, Ptr<Object_0885FF1C> self, u32 index, Ptr<Object_0881AFA0_1> source)) {
    GT_FRAME(0xC0u);
    const Ptr<Object_0885FF1C_found> found = get_entry_vehicle(game, self->f0->f5AC, index);
    if (found == 0u) return;
    if (source != 0u) CarParameter_deep_copy(game, source, address_of(found->car_parameter));
    GT_LOCAL(Object_0881AFA0_1, header, 0u);
    GT_LOCAL(Object_088661B8_5, entries, 0x40u);
    stamp_entry_end_time(game, self->f0->f5AC, index);
    const Ptr<Object_0885FF1C_record> record = address_of(self->f0->f4120[index]);
    record->f24 = 0u;
    create_car_parameter(game, &header, 0u);
    construct_entries_020(game.rt, game.ctx, address_of(entries));
    const u32 request = frame.at(8u);
    load_parameters_from_record_2(game, record->f44, record->key_high, request, pointer_cast<Object_08866510_3>(&header), pointer_cast<Object_08866510_4>(&entries));
    put(game, frame.at(0xCu), 1u);
    put8(game, frame.at(0x12u), 0u);
    put8(game, frame.at(0x13u), 0u);
    const u32 key_high = record->key_high;
    build_driver_parameters_from_record(game, address_of(record->f44->driver_parameters), key_high, request, pointer_cast<Object_088661B8_3>(&header), 0u, &entries);
    destroy_entries_020(game.rt, game.ctx, address_of(entries));
    release_info_and_object(game, &header);
}

// Loads record `index` of the table at *table_pointer and passes its entry `slot` to 0x08898570.
GT_FUNCTION(0x08860B3Cu, apply_entry_driver_parameter, Word, (Game &game, u32 index, u32 slot, Ptr<Object_08860B3C_2> table_pointer)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(Object_08866510_2, local_8, 8u);
    GT_LOCAL(Object_0881AFA0_1, header, 0u);
    const u32 entries = frame.at(0x40u);
    const Ptr<Object_08860B3C_table> table = table_pointer->table;
    const Ptr<Object_08860B3C_record> record = address_of(table->records[index]);
    create_car_parameter(game, &header, 0u);
    construct_entries_020(game.rt, game.ctx, entries);
    const u32 key_high = record->key_high;
    load_parameters_from_record_2(game, record->f44, key_high, &local_8, pointer_cast<Object_08866510_3>(&header), entries);
    set_slot_driver_parameter(game, table->handle, index, slot, entries + slot * 0x30u);
    destroy_entries_020(game.rt, game.ctx, entries);
    return release_info_and_object(game, &header);
}

// Stores `value` in an entry of record `index`: entry `slot`, or a new one when `slot` is not below the entry count.
// Unless the record's byte +0x18 is set, its car also goes through 0x0885D868.
GT_FUNCTION(0x08860FF8u, set_entry_driver_parameter_2, Void, (Game &game, Ptr<Object_08860FF8> self, u32 index, s32 slot, Ptr<Object_0885C1D0_3> value)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(Object_0881AFA0_1, header, 0u);
    const u32 request = frame.at(8u);
    const u32 entries = frame.at(0x40u);
    const Ptr<Object_08860FF8_record> record = address_of(self->owner->f4120[index]);
    create_car_parameter(game, &header, 0u);
    construct_entries_020(game.rt, game.ctx, entries);
    load_parameters_from_record_2(game, record->parameters, record->f48, request, pointer_cast<Object_08866510_3>(&header), entries);
    const s32 count = s8_at(game, frame.at(0x12u));
    if (slot >= count) {
        put8(game, frame.at(0x12u), static_cast<u32>(count + 1));
        slot = count;
    }
    assign_from(game, entries + static_cast<u32>(slot) * 0x30u, value);
    if (record->f18 == 0u) {
        const Ptr<Object_08860FF8_owner> owner = self->owner;
        const s32 car_index = record->car_index;
        const Ptr<Object_08860FF8_holder> holder = owner->holder;
        const Ptr<Object_0885D868> car = holder->cars + static_cast<u32>(car_index) * 392u;
        set_row_cell(game, car, static_cast<u32>(slot), value);
    }
    put8(game, frame.at(0x11u), 1u);
    const u32 key_high = record->f48;
    const Ptr<Object_08866510> key_low = record->parameters;
    const u32 entry_count = static_cast<u32>(s8_at(game, frame.at(0x12u)));
    build_driver_parameters_from_record(game, address_of(key_low->driver_parameters), key_high, request, pointer_cast<Object_088661B8_3>(&header), entry_count, entries);
    destroy_entries_020(game.rt, game.ctx, entries);
    release_info_and_object(game, &header);
}

// Sets the owner's two names, opens a state (with `options` if given), records the manager's count and byte, and opens
// a session; on success installs the callbacks. Returns the session.
GT_FUNCTION(0x088619A8u, join_race_session, Word, (Game &game, Ptr<Object_088619A8> self, Ptr<Object_0885BE70_1> title, u32 first_name, u32 second_name, Ptr<Object_08844478_1> options)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(Object_088D43A8, state, 0u);
    copy_block_contents(game, address_of(self->f0->first_name), first_name);
    copy_array_contents(game, address_of(self->f0->second_name), second_name);
    reset_records_and_fields(game, &state);
    if (options != 0u) copy_record_block(game, address_of(state), options);
    const Ptr<Object_08B0980C> instance = func_08B0979C(game);
    const Ptr<Object_08B08A0C> manager = func_08B0980C(game, instance);
    if (signed_of(func_08B08A0C(game, manager, 0u)) > 0) {
        state.session_id = func_08B08A0C(game, manager, 0u);
    }
    const u32 flag = func_08B08A58(game, pointer_cast<Object_08B08A58>(manager));
    const Ptr<Object_088618E8> owner = self->f0;
    state.f80 = flag;
    reset_race_session_state(game, owner, 0u);
    if (title != 0u) copy_race_parameter(game, address_of(self->f0->session->course_codes[0u]), title);
    const u32 session = join_race_with_key(game, self->f0->session, pointer_cast<Object_088D46B8>(&state), 1u);
    if (session != 0u) install_callbacks_020(game.rt, game.ctx, self);
    destroy_element_array(game, address_of(state));
    return session;
}

// Sets the owner's two names, then asks 0x088DFB68 for a state; when non-zero installs the callbacks. Returns it.
GT_FUNCTION(0x08861B20u, set_up_race_session, Word, (Game &game, Ptr<Object_0885E430> self, Ptr<Object_0885BE70_1> title, u32 first_name, u32 second_name, u32 options)) {
    GT_FRAME(0x20u);
    copy_block_contents(game, address_of(self->owner->first_name), first_name);
    copy_array_contents(game, address_of(self->owner->second_name), second_name);
    const Ptr<Object_088618E8> owner = self->owner;
    const u32 found = has_ghost_or_race_type_two(game, title);
    reset_race_session_state(game, owner, found);
    const u32 session = set_up_race_from_parameter(game, self->owner->session, title, options, 0u, 1u);
    if (session != 0u) install_callbacks_020(game.rt, game.ctx, self);
    return session;
}

// Builds the request for car `slot` of the owner at *self and submits it; the car's word +0x4C becomes 2, or 3 when the
// submission fails.
GT_FUNCTION(0x08862150u, submit_driver_request, Word, (Game &game, Ptr<Object_0885E430> self, u32 slot)) {
    GT_FRAME(0x60u);
    const u32 request = frame.at(0u);
    const Ptr<Object_088618E8> owner = self->owner;
    const Ptr<Object_08862150_holder> holder = owner->request_table;
    const Ptr<Object_0885D4CC> cars = holder->cars;
    const Ptr<Object_0885D4CC> car = cars + slot * 392u;
    const Ptr<u8> found = claim_buffer_slot(game, address_of(owner->slot_buffer), slot);
    const u32 kind = count_flagged_entries(game, car);
    put(game, request, slot);
    const u32 flag = car->f15;
    put8(game, frame.at(0xAu), kind);
    put(game, frame.at(4u), flag != 0u ? 1u : 0u);
    set_name_2(game, request, address_of(car->name));
    set_four_char_code(game, request, address_of(car->four_char_code));
    put8(game, frame.at(0xBu), car->f28);
    const u32 key_low = car->key_low;
    const u32 key_high = car->key_high;
    put(game, frame.at(0x10u), key_low);
    put(game, frame.at(0x14u), key_high);
    put(game, frame.at(0x18u), car->f18);
    for (u32 i = 0u; i < 2u; ++i) put8(game, frame.at(0x20u) + i, 0xFFu);
    if (car->f15 != 0u) {
        put8(game, frame.at(8u), 0u);
        put8(game, frame.at(9u), 0u);
    } else {
        put8(game, frame.at(9u), 1u);
        put8(game, frame.at(8u), 1u);
    }
    const Ptr<Object_088661B8_3> extent = func_0885D54C(game, car);
    car->state = 2u;
    const u32 queue = get_total_buffer_size(game);
    build_driver_parameters_from_record(game, found, queue, request, extent, kind, address_of(car->row_parameters[0u]));
    const Ptr<Object_08865F04_2> settings = self->owner->session;
    const u32 sender = get_total_buffer_size(game);
    const u32 sent = queue_race_event(game, settings, found, sender, 0u);
    if (sent == 0u) car->state = 3u;
    return sent;
}

// Waits, up to 900 times, until no car of the owner at *self is pending. Returns 1 then, and 0 on a car in state 3,
// on a timeout, when 0x08B1A844 answers non-zero, or when online with the settings' byte +0x5BC clear.
GT_FUNCTION(0x088622CCu, wait_until_cars_ready, Word, (Game &game, Ptr<Object_0885E430> self)) {
    GT_FRAME(0x30u);
    for (u32 retries = 900u; retries != 0u; --retries) {
        if (query_exit_game_flag(game) != 0u) break;
        const u32 online = RaceParameter_online_on(game, self->owner->session + 4u);
        Ptr<Object_088618E8> owner = self->owner;
        if (online != 0u && owner->session->online_link_ready == 0u) break;
        Ptr<Object_08862150_holder> table = owner->request_table;
        if (signed_of(table->count) <= 0) {
            return 1u;
        }
        bool pending = false;
        s32 index = 0;
        u32 offset = 0u;
        do {
            const Ptr<Object_0885D4CC> car = table->cars + offset;
            const u32 state = car->state;
            if (state == 1u) {
                if (table->f10 == 0xFFFFFFFFu) {
                    if (get_target_parameter(game, car) != 0u) {
                        const Ptr<Object_08862150_holder> target = self->owner->request_table;
                        target->f10 = car->id;
                    }
                    owner = self->owner;
                }
            } else {
                pending = true;
                if (state == 3u) {
                    return 0u;
                }
            }
            table = owner->request_table;
            ++index;
            offset += 0x188u;
        } while (index < signed_of(table->count));
        if (!pending) {
            return 1u;
        }
        sleep_microseconds(game, 100000u);
    }
    return 0u;
}

} // namespace gt::game

