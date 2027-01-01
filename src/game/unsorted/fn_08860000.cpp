// Functions from 08860000 on, in address order.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08860048u, func_08860048, Word, (Game &game, Ptr<Object_08860048> self)) {
    return self->f0;
}

GT_FUNCTION(0x08860050u, func_08860050, Word, (Game &game, Ptr<Object_08860050> self)) {
    return self->created_object;
}

// 0x0886006C (self = a holder): the virtual at slot 0x20 of the object's vtable, called with the object.
GT_FUNCTION(0x0886006Cu, func_0886006C, Word, (Game &game, Ptr<Object_0886006C> self)) {
    const Ptr<Object_0886006C_object> object = self->f0;
    const Ptr<Object_0886006C_vtable> vtable = object->vtable;
    const u32 target = vtable->target;
    low_word_before(game, vtable);
    return call_address(game, target, {object}).v0;
}

// Rebuilds the halfword entry list at object + 0x3E7C. Bit 0 of the flags picks the record (word +0x3E78, complemented when set)
// and whether preferred entries go first, sorted by their 64-bit key (+0x20); bit 1 reverses the list.
GT_FUNCTION(0x08860080u, rebuild_entry_list, Void, (Game &game, Ptr<Object_08860080> object, u32 flags)) {
    const Frame fixed(game, 0x50u);
    const SavedAndReloaded saved(game, fixed, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                  {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    VariableFrame frame(game, 0u);  // the same base: only for the alloca below
    const bool primary = (flags & 1u) == 0u;
    const u32 reverse = bit_field(flags, 1u, 1u);
    const u32 side = primary ? u32(object->side) : object->side ^ 1u;
    const Ptr<Object_08860080_record> record = address_of(object->records[side]);
    put(game, frame.at(4u), reverse);
    const s32 entries = signed_of(func_088D9F80(game, object->handle));
    const s32 name_count = record->name_count;
    const Ptr<s16> names = address_of(record->names);
    const Ptr<s16> list = address_of(object->list);
    for (u32 i = 0u; i < 4u; ++i) list[i] = 0xFFFFu;
    u32 listed = 0u;

    if (record->f1C34 != 0u) {
        // One halfword per entry on the stack: set when the entry is already in the list.
        const Ptr<u16> used = frame.alloca_bytes(static_cast<u32>(entries) * 2u, 0x1Eu, 4u);
        put(game, frame.at(8u), used);
        for (s32 i = 0; i < entries; ++i) used[i] = 0u;

        if (!primary) {
            for (s32 i = 0; i < name_count; ++i) {
                const s32 name = names[i];
                const u32 answer = get_entry_type(game, object->handle, static_cast<u32>(name));
                if (answer == 1u) {
                    put16(game, word(game, frame.at(8u)) + static_cast<u32>(name) * 2u, answer);
                    list[listed] = static_cast<u32>(name);
                    ++listed;
                }
            }
        } else {
            const s32 preferred_count = record->preferred_count;
            put(game, frame.at(0u), static_cast<u32>(preferred_count));
            if (preferred_count > 0) {
                // The count and the block of marks are read back from the frame after the calls.
                for (s32 i = 0; i != s32_at(game, frame.at(0u)); ++i) {
                    const s32 index = record->indices[i];
                    const u32 answer = get_entry_type(game, object->handle, static_cast<u32>(index));
                    if (answer == 1u && record->candidate_entries[index].f12 != 0u) {
                        put16(game, word(game, frame.at(8u)) + static_cast<u32>(index) * 2u, answer);
                        list[i] = static_cast<u32>(index);  // at the preference's own position
                        ++listed;
                    }
                }
            }
            // Exchange sort by the key at +0x20 of each entry; the byte at +0x1C35 picks the direction.
            const s32 length = signed_of(listed);
            for (s32 outer = 0; outer < length - 1; ++outer) {
                const Ptr<s16> outer_slot = address_of(list[outer]);
                s32 chosen = *outer_slot;
                Ptr<Object_08860080_candidate_entry> chosen_entry = address_of(record->candidate_entries[chosen]);
                for (s32 inner = outer + 1; inner < length; ++inner) {
                    const Ptr<s16> inner_slot = address_of(list[inner]);
                    const s32 candidate = *inner_slot;
                    const u64 chosen_key = pair(chosen_entry->key_first, chosen_entry->key_second);
                    const Ptr<Object_08860080_candidate_entry> candidate_entry = address_of(record->candidate_entries[candidate]);
                    const u64 candidate_key = pair(candidate_entry->key_first, candidate_entry->key_second);
                    const u32 direction = record->direction;
                    if (candidate_key != chosen_key && direction != (candidate_key < chosen_key ? 1u : 0u)) {
                        *inner_slot = static_cast<u32>(chosen);
                        chosen_entry = candidate_entry;
                        chosen = candidate;
                        *outer_slot = static_cast<u32>(candidate);
                    }
                }
            }
        }

        // Then every other entry that answers.
        if (entries > 0) {
            const Ptr<s16> marks = word(game, frame.at(8u));
            Ptr<s16> slot = address_of(list[listed]);
            for (s32 i = 0; i < entries; ++i) {
                const u32 answer = get_entry_type(game, object->handle, static_cast<u32>(i));
                if (answer == 1u && marks[i] == 0) {
                    *slot = static_cast<u32>(i);
                    ++listed;
                    ++slot;
                }
            }
        }
    } else if (entries > 0) {
        Ptr<s16> slot = list;
        for (s32 i = 0; i < entries; ++i) {
            const u32 answer = get_entry_type(game, object->handle, static_cast<u32>(i));
            if (answer == 1u) {
                *slot = static_cast<u32>(i);
                ++listed;
                ++slot;
            }
        }
    }

    if (word(game, frame.at(4u)) == 0u) return;
    const s32 half = (static_cast<s32>(listed) + static_cast<s32>(listed >> 31)) >> 1;
    Ptr<s16> front = list;
    u32 back = list + listed * 2u - 2u;
    for (s32 i = 0; i < half; ++i) {
        const u32 back_value = *Ptr<u16>{back};
        const u32 front_value = u16(*front);
        *Ptr<u16>{back} = front_value;
        back -= 2u;
        *front = back_value;
        ++front;
    }
}

// Sets the busy byte at object +0x3FDB, calls 0x08860080, then 0x088D7DFC with the object's field at +0x5AC and the address of its +0x3E7C,
// and clears the busy byte again.
GT_FUNCTION(0x08860484u, rebuild_list_and_apply_table, Word, (Game &game, Ptr<Object_08860484> holder, u32 source, u32 given)) {
    const u32 low_byte = given & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08860080> object = holder->f0;
    object->f3FDB = static_cast<u8>(1);
    const Ptr<Object_08865F04_2> field = object->handle;
    // The holder is read again after the busy-byte store, so a store that lands on the holder word is seen by the first callee.
    rebuild_entry_list(game, holder->f0, 0u);
    const Ptr<s16> table = address_of(holder->f0->list);
    const u32 result = apply_slot_table_2(game, field, source, low_byte, table);
    const Ptr<Object_08860080> current = holder->f0;
    current->f3FDB = static_cast<u8>(0);
    return result;
}

// 0x0886057C (a0 = self, a1 = a, a2 = 80-byte stride index, source = a): the entry at word(self) + 0x4120 + 80 * a2, when its
// +0x18 byte is clear, takes `a1` at +0x2C (before the call) and is handed to 0x088975C8(56 * its +0x1E half), whose
// answer sizes a stack buffer that 0x088975D0(source, buffer) fills; 0x088D7658(word(word(self)+0x5AC), a1, a2, buffer, that
// answer) then runs.
GT_FUNCTION(0x0886057Cu, forward_entry_record_to_slot, Word, (Game &game, Ptr<Object_0886057C> self, u32 a1, u32 stride, u32 source)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0886057C_owner> owner = self->owner;
    const Ptr<Object_0886057C_entry> entry = address_of(owner->entries[stride]);
    if (entry->f18 != 0u) {
        return entry;
    }
    const s32 index = entry->index;
    const Ptr<Object_0886057C_record> record = owner->record_table->f0 + 392u * static_cast<u32>(index);
    record->f2C = a1;
    const u32 made = func_088975C8(game);
    Frame scratch(game, (made + 0x1Eu) & ~0xFu);
    copy_record_out(game, source, scratch.at(0u));
    const Ptr<Object_08865F04_2> holder = self->owner->f5AC;
    return forward_slot_call_to_listener(game, holder, a1, stride, scratch.at(0u), made);
}

// Records of 80 bytes at object + 0x4120 + 0x50 * index: a link offset at +0x24, a busy byte at +0x18 and a signed half at +0x1E
// that names a 392-byte node of the table at word(word(object + 0x3F50)). Stores the offset a2 as the link of record a1. A record
// that the old link points to (a1 when that record's index is -1) gets -1 at +0x30 of its node when it is not busy; the record
// the new link points to gets a1 at +0x30 of its node when it is not busy. v0 is that node, or the record itself when busy.
GT_FUNCTION(0x08860664u, set_record_link, Void, (Game &game, Ptr<Object_0885DD70> object, u32 index, u32 link)) {
    const auto record = [&](u32 i) { return object + (i << 4) + (i << 6) + 0x4120u; };
    const auto node_of = [&](Ptr<Object_08860664_rec_node_of> rec) {
        const Ptr<Object_0885D478> table = object->table->record_base;
        const s32 k = rec->f1E;
        return table + 392u * static_cast<u32>(k);
    };

    const Ptr<Object_08860664_entry> entry = record(index);
    const Ptr<Object_08860664_neighbour> neighbour = entry + entry->neighbour_offset;
    const s32 neighbour_index = neighbour->neighbour_index;
    const u32 first = neighbour_index == -1 ? index : static_cast<u32>(neighbour_index);
    if (u8_at(game, record(first) + 0x18u) == 0u) put(game, node_of(record(first)) + 0x30u, 0xFFFFFFFFu);

    const Ptr<Object_08860664_linked> linked = entry + link;
    const s32 target_index = linked->target_index;
    const u32 second = target_index == -1 ? index : static_cast<u32>(target_index);
    const Ptr<Object_08860664_rec_node_of> second_record = record(second);
    Ptr<Object_08860664_rec_node_of> result = second_record;
    if (second_record->f18 == 0u) {
        result = node_of(second_record);
        result->f30 = index;
    }
    entry->neighbour_offset = link;
}

// 0x08860890 (a0 = the 0x4260-byte session): for each of four 0x50-byte slots at self+0x4120, either asks
// 088F8A14(self+0x5B4, slot) for an id and re-announces it (08860664), or (byte +0x18 clear) indexes the table at
// self+0x3F50 (count at +0x1E, 0x188-byte records) and, for each of the record's two ids at +0x44, asks
// 088DC90C(self+0x5AC, id): mode 3 builds a 0x40-byte temp plus two 0x30-byte records, folds them through 08866510 /
// 088661B8 (the second id's byte +0x20 set to -1 first) and destroys them. Then the slot's pending id at self+0x3E84 is
// flushed through 088D69D0 and the +0x3E8C flag through 088DA550.
GT_FUNCTION(0x08860890u, refresh_session_entry_slots, Void, (Game &game, Ptr<Object_0885DD70> self)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(Object_0881AFA0_1, local_0, 0u);
    GT_LOCAL(Object_08866510_4, local_40, 0x40u);
    GT_LOCAL(Object_08866510_4, local_70, 0x70u);
    if (self->table == 0u) {
        return;
    }
    for (u32 slot = 0u; slot != 4u; ++slot) {
        const Ptr<Object_08860740_entry> entry = address_of(self->session_entry_slots[slot]);
        if (entry->f18 != 0u) {
            const u32 found = func_088F8A14(game, self->f5B4, slot);
            if (found != 0xFFFFFFFFu && found != entry->slot_index)
                set_record_link(game, self, slot, found);
        } else {
            const Ptr<Object_08860890_table> table = self->table;
            const Ptr<Object_0885D478> record = table->record_base + static_cast<u32>(entry->record_index) * 0x188u;
            if (entry->f1A != 0u) {
                for (u32 which = 0u; which != 2u; ++which) {
                    const u32 id = record->slot_ids[which];
                    if (id == 0xFFFFFFFFu || id == slot) continue;
                    if (get_entry_type(game, self->f5AC, id) != 3u) continue;
                    if (entry->slot_index == which) set_entry_value_and_rebuild(game, self, slot, 0u);
                    clear_entry(game, record, which);
                    create_car_parameter(game, &local_0, 0u);
                    Class_08CC1FF0_construct(game, &local_40);
                    Class_08CC1FF0_construct(game, &local_70);
                    load_parameters_from_record_2(game, entry->f44, entry->f48, frame.at(0x8u), pointer_cast<Object_08866510_3>(&local_0), &local_40);
                    put8(game, frame.at(0x8u) + which + 0x20u, 0xFFu);
                    build_driver_parameters_from_record(game, address_of(entry->f44->driver_parameters), entry->f48, frame.at(0x8u), pointer_cast<Object_088661B8_3>(&local_0), static_cast<u32>(s8_at(game, frame.at(0x12u))), pointer_cast<Object_088661B8_5>(&local_40));
                    release_held_object_2(game, &local_70);
                    release_held_object_2(game, &local_40);
                    release_info_and_object(game, &local_0);
                }
            }
            const u32 pending = static_cast<u32>(self->pending_counts[slot]);
            if (pending != 0xFFFFFFFFu) {
                forward_or_set_up_race_entry(game, self->f5AC, slot, pending, 1u);
                self->pending_counts[slot] = 0xFFFFu;
            }
            if (self->slot_flags[slot] != 0u) {
                const u32 pick = entry->slot_index;
                set_slot_mirrored_byte_pair(game, self->f5AC, slot, record->slot_ids[pick], pick);
                self->slot_flags[slot] = 0u;
            }
        }
    }
}

GT_FUNCTION(0x08860AD0u, func_08860AD0, Void, (Game &game, Ptr<Object_08860AD0> self, u32 index, u32 value)) {
    set_entry_value_and_rebuild(game, self->owner, index, value);
}

// When the flag is clear, marks the slot picked by entry a1 as free (-1).
GT_FUNCTION(0x08860C2Cu, mark_entry_slot_free, Word, (Game &game, u32, u32 index, u32 flag_word, Ptr<Object_08860C2C_3> object)) {
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08860C2C_base> base = object->base;
    const Ptr<Object_08860C2C_result> entry = address_of(base->entries[index]);
    if (flag != 0u) {
        return entry;
    }
    const s32 slot = entry->slot;
    const Ptr<Object_08860C2C_table> table = base->table;
    const Ptr<Object_08860C2C_record> record = static_cast<u32>(slot) * 392u + table->record_base;
    record->f2C = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

// 0x08861168
GT_FUNCTION(0x08861168u, construct_class_08_3, Word, (Game &game, Ptr<Object_08861168> self, u32 name, u32 index, u32 slot, u32 exclusive_word)) {
    GT_FRAME(0x20u);
    const u32 exclusive = exclusive_word & 0xFFu;
    u32 flag = exclusive ^ 1u;
    if (slot != 0u) {
        const Ptr<Object_08861168_list> list = self->list;
        const s32 wanted = static_cast<s8>(u8_at(game, self + index * 0x50u + 0x4120u + slot + 4u));
        const s32 count = static_cast<s32>(list->count);
        flag = 0u;
        Ptr<Object_08861168_record> record = list->records;
        for (s32 position = 1; position <= count; ++position, ++record) {
            const u32 primary = record->primary;
            const u32 secondary = record->secondary;
            const u32 chosen = primary != 0xFFFFFFFFu ? primary : secondary;
            if ((primary != 0xFFFFFFFFu || secondary != 0xFFFFFFFFu) && chosen == index && static_cast<u32>(wanted) == secondary) {
                flag = 1u;
                break;
            }
        }
    }
    const Ptr<Object_08895E74> object = static_cast<u32>(operator_new(game, 0x120u));
    Class_08CC1F60_construct_2(game, object, self->f5F4, index);
    if (flag != 0u) {
        const u32 first = CarDriverParameter_get_controller_port(game, name);
        const u32 second = func_0889717C(game, name);
        Ptr<Object_08895E74_2> base = 0u;
        if (second == 0u && exclusive == 0u) base = address_of(self->bases[first]);
        set_sources_and_reset(game, object, self->sources, base, first);
    } else {
        set_sources_and_reset(game, object, 0u, 0u, 0xFFFFFFFFu);
    }
    return object;
}

// Releases slot `index` of a race: stops its two sounds and views, frees its car entry, resets the HUD state and
// clears every entry that referred to the slot.
GT_FUNCTION(0x088612C0u, release_race_slot, Word, (Game &game, Ptr<Object_088612C0> self, u32 index, Ptr<Object_088612C0_2> options)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088612C0_slot> slot = address_of(self->slots[index]);
    if (options->fC != 0u) {
        for (u32 view = 0u; view != 2u; ++view) {
            const Ptr<Object_088F89FC_result> object = func_088F89FC(game, self->member, index, view);
            if (object == 0u) continue;
            set_slot_object(game, self->member, 0u, index, view);
            call_pointer(game, object->method_table->fC, {object});
            call_pointer(game, object->method_table->f4, {object});
        }
        release_mapped_record(game, self->mapped_records, index);
        if (slot->f18 == 0u) {
            const s32 entry = slot->entry;
            const Ptr<Object_088612C0_cars> table = self->cars;
            const Ptr<Object_0885D478> car = table->cars + static_cast<u32>(entry) * 0x188u;
            car->f15 = 1u;
            func_0885D478(game, car, 0u);
            clear_flagged_entries(game, car);
            car->f2C = 0xFFFFFFFFu;
        }
        if (func_088DA0BC(game, self->child) != 0u) {
            const u32 screen = self->screen;
            put8(game, self + screen * 0x1C38u + 0x600u + index * 0xA8u + 0xD91u, 0u);
        }
    } else {
        const s32 entry = slot->entry;
        clear_slot(game, self + 0x401Cu, static_cast<u32>(entry));
        slot->f17 = 0u;
        if (func_088DA0BC(game, self->child) != 0u) {
            const u32 screen = self->screen;
            const Ptr<Object_088612C0_panel> panel = self + screen * 0x1C38u + 0x608u + index * 0xA8u;
            panel->f12CA = 0u;
            panel->fD89 = 0u;
            panel->f1029 = 0u;
            panel->f102A = 0u;
            panel->f12C9 = 0u;
        }
    }
    Ptr<Object_088612C0_cars> cars = self->cars;
    s32 total = static_cast<s32>(cars->total);
    if (total > 0) {
        s32 position = 0;
        u32 offset = 0u;
        do {
            const Ptr<Object_088612C0_car> car = cars->cars + offset;
            ++position;
            u32 owner = car->f2C;
            offset += 0x188u;
            if (owner == 0xFFFFFFFFu) owner = car->f1C;
            if (owner == index) {
                car->f30 = 0xFFFFFFFFu;
                car->f2C = 0xFFFFFFFFu;
                cars = self->cars;
            }
            total = static_cast<s32>(cars->total);
        } while (position < total);
    }
    for (u32 byte = 0u; byte != 2u; ++byte) slot->f4[byte] = 0xFFu;
    slot->f24 = 0u;
    slot->f19 = 0u;
    slot->f1A = 0u;
    return slot + 2u;
}

// Calls 088612C0 with (a1's word at +8, a0, a1).
GT_FUNCTION(0x08861528u, func_08861528, Word, (Game &game, u32 first, Ptr<Object_088612C0_2> second)) {
    return release_race_slot(game, second->race_slot, first, second);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088616A8: the table update
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// self (a0). Nothing happens when 0x088DAA84(self[0x5AC]) answers zero. R = self + 0x608 + 7224 * self[0x3E78] (56 * 129) is a
// record of 0x1C38 bytes; u = 0x088D9C50(self[0x5AC], 0, R), and a non-zero u runs 0x08861538(self, R, u). Nothing more happens
// when the byte R[0x1C34] is zero. c = the signed halfword 0x088DA160(self[0x5AC]) is stored at R[0x1C32] and, when positive,
// R[0x1C2A + 2 * k] = 0x088DA170(self[0x5AC], k) for k below the re-read R[0x1C32].
// R[0x1C28] = 0, then for the n = 0x088D9F80(self[0x5AC]) slots j (entry j of 0xA8 bytes from R): when
// 0x088DC90C(self[0x5AC], j) is below 2 and the byte at R + 0xA8 * j + 0x102A is set, j is appended as a halfword at
// R[0x1C20 + 2 * R[0x1C28]] and R[0x1C28] += 1.
// The halfword list R[0x1C20, 0x1C20 + 2 * n) is then selection-sorted by the 64-bit key (high word at +0x24, low at +0x20) of the
// record R + 0x1018 + 168 * index: for i, with the pivot the entry i, every later entry whose key is below the pivot's is swapped
// in unless the byte R[0x1C35] equals that "below" answer (an equal key is never swapped).
// v0 = 0 on every exit (the `lbu` of the guard, and the sort's own `slt` on the way out).
GT_FUNCTION(0x088616A8u, update_sorted_entry_list, Void, (Game &game, Ptr<Object_0885DD70> self)) {
    GT_FRAME(0x20u);
    if (func_088DAA84(game, self->f5AC) == 0u) return;  // v0 = 0
    const u32 index = self->area_index;
    const Ptr<Object_08861538_1> record = self + (index * 56u + (index * 56u << 7u)) + 0x608u;
    const Ptr<Object_08861538_2> found = query_attached_object_result(game, self->f5AC);
    if (found != 0u) (void)merge_record_tables(game, self, record, found);
    if (record->f1C34 == 0u) {
          // the `lbu` of the test
        return;
    }
    const u32 raw_count = func_088DA160(game, self->f5AC);
    const u32 stored = static_cast<u32>(static_cast<s32>(static_cast<s16>(raw_count)));            // `seh v0, v0` right after the call
    record->placement = stored;             // the store sits in the delay slot of the test below
                                 // the `seh` leaves it in v0 for the path that skips the loop
    if (signed_of(stored) > 0) {
        u32 k = 0u;
        do {
            const u32 value = get_id_at_position(game, self->f5AC, k);
            const s32 count = record->placement;  // read before the store, which reaches this halfword at k = 4
            record->f1C2A[k] = value;
            ++k;
            if (signed_of(k) >= count) break;
        } while (true);
    }
    record->f1C28 = 0u;
    const s32 slots = signed_of(func_088D9F80(game, self->f5AC));
    if (slots > 0) {
        for (s32 j = 0; j != slots; ++j) {
            const u32 kind = get_entry_type(game, self->f5AC, static_cast<u32>(j));
            if (kind < 2u && record->rows[j + 4u].flagged != 0u) {
                const u32 used = static_cast<u32>(static_cast<s32>(static_cast<s16>(record->f1C28)));
                record->sorted_indices[used] = static_cast<u32>(j);
                record->f1C28 = used + 1u;
            }
        }
    }
    const s32 n = s16(record->f1C28);
    for (s32 i = 0; i < n - 1; ++i) {  // the loop test's `slt` leaves 0 in v0 when it ends
        u32 pivot = static_cast<u32>(static_cast<s32>(static_cast<s16>((record->sorted_indices[i]))));
        Ptr<Object_0888A878> pivot_record = address_of(record->rows[pivot + 4u]);
        const u32 descending = record->descending;
        for (s32 j = i + 1; j < n; ++j) {
            const Ptr<u16> slot = address_of(record->sorted_indices[j]);
            const u32 other = static_cast<u32>(static_cast<s32>(static_cast<s16>(*slot)));
            const Ptr<Object_0888A878> other_record = address_of(record->rows[other + 4u]);
            const u32 pivot_high = pivot_record->key_high;
            const u32 pivot_low = pivot_record->key_low;
            const u32 other_high = other_record->key_high;
            const u32 other_low = other_record->key_low;
            u32 below = 1u;
            if (other_high != pivot_high) below = other_high < pivot_high ? 1u : 0u;
            else if (other_low == pivot_low) continue;  // an equal key is never swapped
            else below = other_low < pivot_low ? 1u : 0u;
            if (descending == below) continue;
            *slot = pivot;
            record->sorted_indices[i] = other;
            pivot = other;
            pivot_record = other_record;
        }
    }
}

// 0x088618E8: resets the state block at a0 (mode_word & 0xFF is the mode: 1 runs one extra setup call first).
GT_FUNCTION(0x088618E8u, reset_race_session_state, Void, (Game &game, Ptr<Object_088618E8> self, u32 mode_word)) {
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x20u);
    clear_six_words(game, self->f5B8);
    set_and_attach_listener(game, self->session, self->f5B8);
    if (mode == 1u) (void)func_08891534(game, address_of(self->f3F80));
    Ptr<Object_0888A9B8> cell = address_of(self->f608);
    for (u32 i = 0u; i != 2u; ++i) {
        initialize_entry_table_2(game, cell, 0u);
        ++cell;
    }
    for (u32 i = 0u; i != 4u; ++i) {
        self->f3E84[i] = 0xFFFFu;
        self->f3E8C[i] = 0u;
    }
    self->f3E78 = 0u;
    self->f3FD4 = 0u;
    self->f3FDB = 0u;
}

// Fills a wall record from a request, optionally mirrors it to a partner slot, and registers it through the engine.
// Arguments are the object base, the slot index and the request record.
GT_FUNCTION(0x08862438u, set_up_entry_from_request, Word, (Game &game, Ptr<Object_0885DDD8> self, u32 slot, Ptr<Object_08862438_2> request)) {
    GT_FRAME(0xE0u);
    GT_LOCAL(u8, local_2C, 0x2Cu);
    GT_LOCAL(u8, local_32, 0x32u);
    const u32 base = frame.at(0u);
    const u32 elements = frame.at(0x48u);
    const u32 info = frame.at(0x10u);
    create_car_parameter(game, base, 0u);
    Class_08CC1FF0_construct(game, elements);
    Class_08CC1FF0_construct(game, elements + 0x30u);
    load_parameters_from_record_2(game, request->f8, request->fC, info, base, elements);

    auto destroy = [&]() -> u32 {
        release_held_object_2(game, elements + 0x30u);
        release_held_object_2(game, elements);
        return call_address(game, 0x088A7548u, {base}).v0;
    };
    if (static_cast<s32>(slot) < 0) {
        return destroy();
    }
    const Ptr<Object_0885F938_entry> record = address_of(self->entries[slot]);
    record->is_active = 1u;
    const Ptr<u8> name = address_of(record->name);
    const u32 kind = request->kind;
    record->f19 = 0u;
    record->f18 = kind != 0u ? 1u : 0u;
    record->f1A = 0u;
    record->parameters = request->f8;
    const u32 number = word(game, frame.at(0x10u));
    const u32 sign = static_cast<u32>(s8_at(game, frame.at(0x1Bu)));
    record->f48 = request->fC;
    const u32 value_a = word(game, frame.at(0x20u));
    const u32 value_b = word(game, frame.at(0x24u));
    const u32 value_c = word(game, frame.at(0x28u));
    const u32 extra = request->extra;
    record->number = number;
    record->limit = sign;
    record->f38 = value_a;
    record->f3C = value_b;
    record->f40 = value_c;
    record->extra = extra;
    record->is_usable = 0u;
    record->f1C = 0u;
    libc_strncpy(game, name, &local_32, 0x10u);
    libc_strncpy(game, address_of(record->f0[0u]), &local_2C, 4u);
    record->f16 = 0u;
    record->f4[0u] = static_cast<u32>(-1);
    record->f5 = static_cast<u32>(-1);

    if (record->f18 == 0u) {
        const s32 which = record->number;
        const Ptr<Object_08862438_table> table = self->slot_tables[7u].f10;
        const u32 units = (static_cast<u32>(which) << 6) - (static_cast<u32>(which) << 3);
        const Ptr<Object_0885D508> target = table->entries + (units << 3) - units;  // 0x188-byte entries
        set_slot(game, target, slot);
        target->f15 = word(game, frame.at(0x14u)) != 0u ? 1u : 0u;
    }
    set_slot_mirrored_word(game, self->race_parameters, slot, record->f40);
    const Ptr<Object_0885DDD8_result> entry = find_or_reuse_entry(game, self, slot, record->f38, record->f3C);
    entry->fC = record->f40;

    if (word(game, frame.at(0x14u)) != 0u) {
        const u32 bank = self->bank;
        const u32 units = (bank << 6) - (bank << 3);
        const Ptr<Object_0888A9B8> target = units + (units << 7) + self + 0x608u;  // 7224-byte banks
        initialize_entry(game, target, slot, name, record->f3C, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u);
        return destroy();
    }
    if (request->f18 != 0u) {
        build_entry_car(game, self, slot, 0u, 0xFFFFFFFFu);
        return destroy();
    }
    const s32 partner = static_cast<s32>(request->partner);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    s32 slots = 1;
    put(game, frame.at(8u), slot);
    if (partner >= 0) {
        const Ptr<Object_0885F938_entry> twin = address_of(self->entries[partner]);
        const Ptr<u8> twin_name = address_of(twin->name);
        u8 text[16];
        for (u32 k = 0u; k < 16u; ++k) text[k] = static_cast<u8>(name[k]);
        const u32 flag18 = record->f18;
        const u32 half1e = u16(record->number);
        const u32 word24 = record->limit;
        const u32 word28 = record->extra;
        const Ptr<Object_08866510> word44 = record->parameters;
        const u32 word48 = record->f48;
        const u32 half20 = record->f20;
        put(game, frame.at(0xCu), static_cast<u32>(partner));
        slots = 2;
        twin->f18 = flag18;
        twin->number = half1e;
        twin->limit = word24;
        twin->extra = word28;
        twin->parameters = word44;
        twin->f48 = word48;
        twin->f20 = half20;
        twin->f19 = 0u;
        twin->f1A = 0u;
        twin->is_usable = 0u;
        for (u32 k = 0u; k < 16u; ++k) twin_name[k] = text[k];
        const u32 last = name[16u];
        u8 head[4];
        for (u32 k = 0u; k < 4u; ++k) head[k] = static_cast<u8>(record->f0[k]);
        twin_name[16u] = last;
        for (u32 k = 0u; k < 4u; ++k) twin->f0[k] = head[k];
    }
    if (RaceParameter_with_ghost(game, self->race_parameters + 4u) != 0u) {
        set_low_flag_bits(game, self->race_parameters, 1u);
    }
    for (s32 i = 0; i < slots; ++i) {
        const u32 value = word(game, frame.at(8u + 4u * static_cast<u32>(i)));
        build_entry_car(game, self, value, base, i != 0 ? slot : 0xFFFFFFFFu);
    }
    return destroy();
}

// func_08861528 with other constants:
GT_FUNCTION(0x088627E4u, func_088627E4, Word, (Game &game, u32 first, Ptr<Object_08862438_2> second)) {
    return set_up_entry_from_request(game, second->f4, first, second);
}

// --- 0x088627F4 ---
// a0 = owner. state = word(owner) + 0x3F80; two probes (0x08891608, 0x08891544) must answer non-zero. 0x088915C8
// and 0x088915D4 answer two objects, three 8-byte temporaries are built at sp+0/8/0x10 and handed to 0x08861B20;
// the record count is the byte-reversed word at state+0xD8 (also written to the state's +4) and the walk over it runs
// 0x188-byte records: the two 0x30-byte temporaries at sp+0x28/0x58 are built, filled from slots 0..1 when the index
// is below 0x0888FE78's answer, copied out through 0x0885DBF4, and destroyed. When 0x08862150 answers 0 for an index
// the walk stops with v0 = 0; otherwise v0 = 0x088622CC(owner).
GT_FUNCTION(0x088627F4u, set_up_race_from_replay, Void, (Game &game, Ptr<Object_0885E430> self)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(Object_08890448_1, local_8, 8u);
    GT_LOCAL(Object_08890418_1, local_10, 0x10u);
    u32 state = self->owner + 0x3F80u;
    if (has_valid_replay_header_2(game, pointer_cast<Object_08891608>(Ptr<Object_08891534>(state))) == 0u) {
        return;
    }
    if (attach_held_replay_buffer(game, state) == 0u) {
        return;
    }
    const u32 list = func_088915C8(game, pointer_cast<Object_088915C8>(Ptr<Object_08891534>(state)));
    state = func_088915D4(game, state);
    Class_08CC36F8_construct(game, frame.at(0x0u));
    read_header_front_part(game, list, frame.at(0x0u));
    Class_08CC1DD8_construct(game, &local_8);
    read_header_block(game, list, &local_8);
    Class_08CC1DA8_construct_2(game, &local_10);
    read_header_array(game, list, &local_10);
    set_up_race_session(game, self, frame.at(0x0u), address_of(local_8), address_of(local_10), 0u);
    const Ptr<Object_08862150_holder> table = self->owner->request_table;
    const s32 count = static_cast<s32>(__builtin_bswap32(Ptr<Object_088627F4_state>(state)->fD8));
    put(game, frame.at(0x94u), static_cast<u32>(count));
    table->count = static_cast<u32>(count);
    GT_LOCAL(Object_0881AFA0_1, temp, 0x18u);
    u32 result = 0u;
    bool stopped = false;
    if (count > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        put(game, frame.at(0x90u), 0u);
        for (;;) {
            create_car_parameter(game, &temp, 0u);
            send_entry_value_by_id(game, list, index, &temp);
            const u32 elements = get_entry_item_count(game, list, index);
            for (u32 i = 0u; i != 2u; ++i) Class_08CC1FF0_construct(game, frame.at(0x28u + i * 0x30u));
            for (u32 i = 0u; i != 2u; ++i) {
                const u32 slot = frame.at(0x28u + i * 0x30u);
                if (static_cast<s32>(i) < static_cast<s32>(elements)) {
                    assign_record_item(game, list, index, i, slot);
                    put(game, frame.at(0x20u + i * 0x4u), slot);
                } else {
                    put(game, frame.at(0x20u + i * 0x4u), 0u);
                }
            }
            const Ptr<Object_08862150_holder> block = self->owner->request_table;
            const Ptr<Object_0885D480> destination = block->cars + offset;
            const u32 source = CarParameter_target(game, pointer_cast<Object_088A5928>(&temp));
            fill_entry_record(game, destination, source, &temp, frame.at(0x20u));
            const bool accepted = submit_driver_request(game, self, index) != 0u;
            // The two temporaries are destroyed from the top down: sp+0x88 - 0x30, then sp+0x28.
            release_held_object_2(game, frame.at(0x88u - 0x30u));
            release_held_object_2(game, frame.at(0x28u));
            release_info_and_object(game, &temp);
            if (!accepted) {
                stopped = true;
                result = 0u;
                break;
            }
            offset += 0x188u;
            ++index;
            put(game, frame.at(0x90u), offset);
            if (index == static_cast<u32>(count)) {
                result = wait_until_cars_ready(game, self);
                break;
            }
        }
    }
    if (!stopped && count <= 0) result = wait_until_cars_ready(game, self);
    release_object_and_payload(game, &local_10);
    release_handle_2(game, &local_8);
    release_owned_object(game, frame.at(0x0u));
}

// 0x08862BF8 (a0 = an object): when 0x08862A90(a0) is not zero, the word at +0x3F80 of *a0 goes to 0x088915D4 and
// its word at +0xE0 (its bytes reversed by `wsbw`) is the second argument of 0x088DADAC, whose first is the word at
// +0x5AC of *a0. v0 = v1 = 1 when that ran, 0 otherwise.
GT_FUNCTION(0x08862BF8u, start_matching_replay, Word, (Game &game, Ptr<Object_08862A90> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (is_replay_matching_entries(game, self) != 0u) {
        const Ptr<Object_08862BF8_found> found = func_088915D4(game, address_of(self->base->group));
        const Ptr<Object_0889867C_1> reversed = __builtin_bswap32(found->fE0);
        func_088DADAC(game, self->base->table, reversed);
        result = 1u;
    }
    return result;
}

// ---- 0x08862C4C: when this->+4 exists, call its vtable word 0 with (object, *this) and clear both words; v0 is the
// callee's (untouched when there is no +4). ----
GT_FUNCTION(0x08862C4Cu, release_held_object, Void, (Game &game, Ptr<Object_08862C4C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08862C4C_inner> inner = self->inner;
    if (inner == 0u) return;
    const Ptr<Object_08862C4C_vtable> vtable = inner->method_table;
    const u32 target = vtable->target;
    call_pointer(game, target, {inner, self->f0});
    self->f0 = 0u;
    self->inner = 0u;
}

// Creates the sub-objects of a screen (a0) and connects them to each other.
GT_FUNCTION(0x08862C90u, create_and_connect_components, Word, (Game &game, Ptr<Object_08862C90> self)) {
    GT_FRAME(0x60u);
    func_08866908(game);
    Ptr<Object_08869CCC_1> resource = create_instance(game, text_08C9F5AC, 8u);
    self->f90 = resource;
    u32 method = resource->method_table->fC;
    put(game, frame.at(0x20u), self + 0x3F80u);
    call_pointer(game, method, {resource});
    resource = create_instance(game, text_08C9F5C8, 8u);
    self->second_resource = resource;
    call_pointer(game, resource->method_table->fC, {resource});
    resource = self->second_resource;
    call_pointer(game, resource->method_table->target, {resource, 0u});
    resource = self->f90;
    call_pointer(game, resource->method_table->target, {resource, 0u});

    u32 created = static_cast<u32>(operator_new(game, 0x110u));
    construct_screen_component(game, created);
    self->extra = created;
    self->f9C = 0u;
    self->f58 = self + 0xA0u;
    const u32 shared = func_0885DDC8(game);
    set_up_and_attach(game, address_of(self->attachment), self + 0xA0u, shared, 0u);
    const Ptr<u8> handle = func_0892B71C(game, 0u);
    self->found_value = find_value_in_chain(game, handle);
    self->f5BC.f0 = self;
    func_08896CC8(game, address_of(self->f5BC), 0u, 0x088612B8u);
    func_08896CC8(game, address_of(self->f5BC), 1u, 0x0885DEE8u);
    func_08896CC8(game, address_of(self->f5BC), 2u, 0x0885DEF0u);

    created = static_cast<u32>(operator_new(game, 0x788u));
    construct_screen_scene(game, created, self->f90);
    self->child = created;
    resize_member_record_buffer(game, created, 0u, 0x1C38u);
    created = static_cast<u32>(operator_new(game, 0x64u));
    construct_slot_array_holder(game, created, 4u);
    self->mapped_records = created;
    created = static_cast<u32>(operator_new(game, 0x44u));
    construct_screen_subobject_pair(game, created);
    const Ptr<Object_08891080_2> pool = self->mapped_records;
    self->f5B4 = created;
    func_08898664(game, created, pool->world);
    set_values_on_both_members(game, word(game, frame.at(0x20u)), self->child, self->mapped_records, self->f5B4, self + 0x3F88u, address_of(self->member_values));
    func_0889364C(game, address_of(self->f600));
    set_members_and_reset_flags(game, address_of(self->member_state), address_of(self->attachment), self->child, self->f5B4, address_of(self->f600));
    Ptr<Object_08865F04_2> view = self->child;
    const u32 mode = get_total_buffer_size(game);
    func_088DA0AC(game, view, mode);
    attach_device(game, self->child, self->mapped_records);
    func_088DAF70(game, self->child, self->f5B4);
    func_088DA770(game, self->child, 0x088627E4u, self);
    func_088DA77C(game, self->child, 0x08861528u, self);
    func_08896CB8(game);
    initialize_entries_and_record_lists(game, address_of(self->record_lists));
    func_08917E44(game, address_of(self->record_lists), address_of(self->attachment));
    set_attached_object_2(game, self->child, address_of(self->record_lists));

    const Ptr<Object_0889867C_1> first = create_object(game);
    Ptr<Object_08865F04_2> list = self->f5B4;
    self->f5F0 = first;
    func_0889867C(game, list, first);
    view = self->child;
    const u32 provider = func_088B1340(game);
    const Ptr<Object_088984E4> second = construct_08cc30d0_pair_object(game, frame.at(1u), provider, view);
    list = self->f5B4;
    self->f5F4 = second;
    func_08898684(game, list, second);
    const Ptr<Object_088DB5CC_1> third = create_236_byte_object(game);
    self->f5F8 = third;
    if (third != 0u) {
        const Ptr<Object_08865F04_2> owner_view = self->child;
        const Ptr<Object_0889867C_1> owner_first = self->f5F0;
        const Ptr<Object_088984E4> owner_second = self->f5F4;
        put(game, frame.at(0xCu), owner_view);
        put(game, frame.at(0x10u), owner_first);
        put(game, frame.at(0x14u), owner_second);
        method = third->method_table->f8;
        call_pointer(game, method, {third, frame.at(0xCu), owner_second, third});
    }
    const Ptr<Object_088DB5CC_1> attached = self->f5F8;
    func_088DB5CC(game, self->child, attached);

    created = static_cast<u32>(operator_new(game, 8u));
    create_callback_list(game, created, 4u);
    const Ptr<Object_088984E4> entry = self->f5F4;
    self->worker = created;
    append_callback_pair(game, created, entry, 0x088B1550u);
    const Ptr<Object_088DB5CC_1> extra = self->f5F8;
    if (extra != 0u) append_callback_pair(game, self->worker, extra, 0x08B8E500u);
    func_088A1408(game, self->mapped_records, 0x0889D738u, self->worker);
    func_088DAF80(game, self->child, address_of(self->f3FDC));
    func_088DAF78(game, self->child, address_of(self->f3FE4));
    allocate_buffer_and_reset_indices(game, address_of(self->buffer));

    const Ptr<Object_08865F04_2> final_view = self->child;
    self->final_view = final_view;
    put(game, frame.at(8u), final_view);
    put(game, frame.at(4u), methods_08CBF368);
    created = static_cast<u32>(operator_new(game, 0x38u));
    const u32 result = Class_08CC1B78_construct_2(game, created, self->child, address_of(self->record_lists), self + 0x3F88u, address_of(self->member_values), word(game, frame.at(0x20u)), address_of(self->f600));
    self->listener = created;
    return result;
}

// Forwards with the object +0x0: func_08863094 (create_and_connect_components), Organizer::set_no_input_limit_second-style ones (tail calls);
// CarParameter::begin_parts_change / end_parts_change do the same in src/game/car/car_parameter.cpp.
GT_FUNCTION(0x08863094u, func_08863094, Word, (Game &game, Ptr<Object_08863094> self)) {
    return create_and_connect_components(game, self->f0);
}

// Tears down a screen: releases its owned objects and the four cached slots at self+0x3FE0, then resets its two views.
GT_FUNCTION(0x0886309Cu, release_screen_resources, Void, (Game &game, Ptr<Object_0886309C> self)) {
    GT_FRAME(0x40);
    const u32 sp = frame.at(0);
    const auto virtual_call = [&](Ptr<Object_0886309C_object_virtual_call> object, u32 slot) {
        call_pointer(game, word(game, object->f0 + slot), {object});
    };
    const u32 listener = self->listener;
    if (listener != 0) virtual_call(listener, 4);
    free_buffer_and_clear_slots(game, address_of(self->buffer));
    const u32 worker = self->worker;
    if (worker != 0) {
        release_owner_3(game, worker);
        operator_delete(game, worker);
    }
    u32 resource = self->third_resource;
    self->worker = 0;
    call_virtual_if_present(game, sp + 2, resource);
    resource = self->second_resource;
    self->third_resource = 0;
    call_object_virtual(game, sp + 1, resource);
    resource = self->first_resource;
    self->second_resource = 0;
    call_object_handler(game, sp, resource);
    const Ptr<Object_08865F04_2> child = self->child;
    self->first_resource = 0;
    set_attached_object_2(game, child, 0);
    func_08917E54(game, address_of(self->f5CC));
    func_08917F44(game, address_of(self->f5CC));
    func_08896CC0(game);
    func_08865F30(game, address_of(self->f3F58));
    func_08891708(game, address_of(self->f3F80));
    func_08893654(game);
    const u32 owned = self->owned_value;
    if (owned != 0) {
        self->owned_value = 0;
        virtual_call(owned, 4);
    }
    const Ptr<Object_08865F04_2> scene = self->child;
    if (scene != 0) {
        self->child = 0;
        destroy_scene_object(game, scene);
        operator_delete(game, scene);
    }
    detach_and_clear_slot(game, address_of(self->attachment), address_of(self->slot));
    const Ptr<Object_0886309C_second> second = self->f94;
    self->f58 = 0;
    self->f9C = 0;
    call_pointer(game, second->method_table->f30, {second, 0, second});
    const Ptr<Object_0886309C_first> first = self->f90;
    call_pointer(game, first->method_table->f30, {first, 0});
    const Ptr<Object_0890B3D0> extra = self->extra;
    if (extra != 0) {
        release_all_references(game, extra);
        operator_delete(game, extra);
    }
    self->extra = 0;
    for (u32 i = 0; i != 4; ++i) {
        const u32 size = self->resource_entries[i].f0;
        if (size == 0) continue;
        const Ptr<Object_0886309C_cached> cached = self->resource_entries[i].f4;
        if (cached != 0) {
            call_pointer(game, *cached->target_pointer, {cached, size});
            self->resource_entries[i].f4 = 0;
            self->resource_entries[i].f0 = 0;
        }
        self->resource_entries[i].f0 = 0;
        // The shared empty object, made on first use.
        if (g_screen_resources_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_screen_resources_is_ready)) != 0) {
            g_screen_resources_methods = methods_08CBF338;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_screen_resources_is_ready));
        }
        self->resource_entries[i].f4 = &g_screen_resources_methods;
    }
    virtual_call(pointer_cast<Object_0886309C_object_virtual_call>(self->f94), 0x10);
    virtual_call(pointer_cast<Object_0886309C_object_virtual_call>(self->f94), 0);
    virtual_call(pointer_cast<Object_0886309C_object_virtual_call>(self->f90), 0x10);
    virtual_call(pointer_cast<Object_0886309C_object_virtual_call>(self->f90), 0);
    func_08866910(game);
}

// 0x08863340 (a0 = object): the whole body is `j 0x0886309C` with `lw $a0, 0x0($a0)` in the delay slot, so the word at
// +0 of the object becomes the callee's a0. v0 is left alone.
GT_FUNCTION(0x08863340u, func_08863340, Void, (Game &game, Ptr<Object_08863340> self)) {
    release_screen_resources(game, self->screen_resources);
}

// 0x08863348 (self, a1, a2): 0x089624FC(self + 0x44BC) non-zero answers at once; otherwise 0x08963418 builds two
// reference-counted pairs on the frame and they are assigned to self + 0x44BC/+0x44C0 and self + 0x44C4/+0x44C8. An
// assignment increments the new count (+4), decrements the old one and, on the last use, runs the old object's virtual
// +8 then its +0xC. The two temporaries at frame +0xC and +0x14 are released the same way.
GT_FUNCTION(0x08863348u, create_shared_objects_once, Word, (Game &game, Ptr<Object_08863348> self, u32 arg1, u32 arg2)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08963418_1, local_0, 0u);
    const Ptr<Object_088D8B20_1> first = address_of(self->shared_fields);
    const Ptr<Object_08863348_second> second = self + 0x44C0u;
    const Ptr<Object_08863348_third> third = self + 0x44C4u;
    const Ptr<Object_08863348_fourth> fourth = self + 0x44C8u;
    const u32 check = has_first_or_third_word(game, first);
    if (check != 0u) {
        return check;
    }
    local_0.first_id = arg1;
    local_0.second_id = arg2;
    construct_shared_object_pair(game, frame.at(8u), &local_0);
    const Ptr<Object_08863348_first_data> first_data = word(game, frame.at(8u));
    const Ptr<Object_08863348_first_ctrl> first_ctrl = word(game, frame.at(0xCu));
    first->f0 = first_data;
    // The first assignment (its result is overwritten by the second block's 0x10 load below).
    if (first_ctrl != second->first_ctrl) {
        if (first_ctrl != 0u) first_ctrl->reference_count += 1u;
        const Ptr<Object_08863348_first_ctrl> old = second->first_ctrl;
        if (old != 0u && old->reference_count == 1u) {
            old->reference_count = 0u;
            call_pointer(game, old->method_table->f8, {old});
            if (old->f8 == 1u) {
                old->f8 = 0u;
                call_pointer(game, old->method_table->fC, {old});
            } else {
                old->f8 -= 1u;
            }
        } else if (old != 0u) {
            old->reference_count -= 1u;
        }
        second->first_ctrl = first_ctrl;
    }
    const u32 second_data = word(game, frame.at(0x10u));
    const Ptr<Object_08863348_old> second_ctrl = word(game, frame.at(0x14u));
    third->f0 = second_data;
    u32 result = second_data;
    if (second_ctrl != fourth->f0) {
        if (second_ctrl != 0u) {
            second_ctrl->reference_count += 1u;
            result = 1u;  // the sc of the increment
        }
        const Ptr<Object_08863348_old> old = fourth->f0;
        if (old != 0u) {
            result = 1u;
            if (old->reference_count == 1u) {
                old->reference_count = 0u;
                result = call_pointer(game, old->method_table->f8, {old}).v0;
                if (old->f8 == 1u) {
                    old->f8 = 0u;
                    result = call_pointer(game, old->method_table->fC, {old}).v0;
                } else {
                    old->f8 -= 1u;
                    result = 1u;
                }
            } else {
                old->reference_count -= 1u;
            }
        }
        fourth->f0 = second_ctrl;
    }
    // Release the pair's second control block, then its first.
    if (second_ctrl != 0u) {
        result = 1u;
        if (second_ctrl->reference_count == 1u) {
            second_ctrl->reference_count = 0u;
            result = call_pointer(game, second_ctrl->method_table->f8, {second_ctrl}).v0;
            if (second_ctrl->f8 == 1u) {
                second_ctrl->f8 = 0u;
                result = call_pointer(game, second_ctrl->method_table->fC, {second_ctrl}).v0;
            } else {
                second_ctrl->f8 -= 1u;
                result = 1u;
            }
        } else {
            second_ctrl->reference_count -= 1u;
        }
    }
    if (first_ctrl != 0u) {
        result = 1u;
        if (first_ctrl->reference_count == 1u) {
            first_ctrl->reference_count = 0u;
            result = call_pointer(game, first_ctrl->method_table->f8, {first_ctrl}).v0;
            if (first_ctrl->f8 == 1u) {
                first_ctrl->f8 = 0u;
                result = call_pointer(game, first_ctrl->method_table->fC, {first_ctrl}).v0;
            } else {
                first_ctrl->f8 -= 1u;
                result = 1u;
            }
        } else {
            first_ctrl->reference_count -= 1u;
        }
    }
    return result;
}

// create_shared_objects_and_copy(this): create_shared_objects_once(the object +0x0), then copy_four_fields(the member +0x5AC, the object + 0x44BC) (tail call).
GT_FUNCTION(0x088635CCu, create_shared_objects_and_copy, Void, (Game &game, Ptr<Object_0885E498> self, u32 top, u32 rest)) {
    {
        GT_FRAME(0x10u);
        (void)create_shared_objects_once(game, self->shared_objects, top, rest);
    }
    const Ptr<Object_08863348> object = self->shared_objects;
    copy_four_fields(game, object->shared_object, address_of(object->shared_fields));
}

// 0x088638A8 (self = object): the whole body is `lw self, 0x0(self); j 0x08863630` — the member at +0 goes on to 0x08863630.
GT_FUNCTION(0x088638A8u, func_088638A8, Void, (Game &game, Ptr<Object_0885E498> self, u32 key)) {
    refresh_cached_shared_objects(game, self->shared_objects, key);
}

GT_FUNCTION(0x08863D58u, reset_and_share_held_members, Void, (Game &game, Ptr<Object_0885E4AC> self)) {
    {
        GT_FRAME(0x10u);
        reset_held_members(game, self->state);
    }
    const Ptr<Object_0885F3C0> child = self->state;
    copy_shared_members(game, child->f5AC, address_of(child->shared_members));
}

} // namespace gt::game
