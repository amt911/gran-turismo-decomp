// Structured rewrites of functions from 08867DE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08867DE8 {

using namespace gt::game::structured;

namespace {

// A call to the float-returning virtual function `slot` of the object.
static float float_method_r2004(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    return call_float(rt, ctx, word(rt, word(rt, object) + slot), {object});
}

// Makes the {float, word} vector hold `count` elements; `fill` is a zeroed 8-byte stack element for the new ones.
static void resize_pairs_r2004(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 count, u32 fill) {
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    put(rt, fill, 0u);
    put(rt, fill + 4u, 0u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
    if (count < size) {
        call(rt, ctx, 0x08B90DB0u, {vector, begin + count * 8u, end});
    } else {
        call(rt, ctx, 0x08B931BCu, {vector, end, count - size, fill});
    }
}

// Sorts the vector (introsort with a depth limit of 2*log2(n), then the insertion pass).
static void sort_pairs_r2004(Runtime &rt, AllegrexContext &ctx, u32 vector) {
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    if (begin == end) return;
    s32 size = signed_of(end - begin) >> 3;
    u32 depth = 0u;
    if (size != 1) {
        do {
            size >>= 1;
            ++depth;
        } while (size != 1);
        depth *= 2u;
    }
    call(rt, ctx, 0x08B92F48u, {begin, end, depth});
    call(rt, ctx, 0x08B92D1Cu, {begin, end});
}

// Copies the settings of the setup object into the record.
static void copy_setup_r2004(Runtime &rt, AllegrexContext &ctx, u32 record, u32 setup) {
    put(rt, record + 0x8Cu, call(rt, ctx, 0x088CFA54u, {setup}));
    put(rt, record + 0x94u, call(rt, ctx, 0x088CEF68u, {setup}));
    put(rt, record + 0x98u, call(rt, ctx, 0x088CEF70u, {setup}));
    put(rt, record + 0x9Cu, call(rt, ctx, 0x088CEF78u, {setup}));
    put8(rt, record + 0x108u, call(rt, ctx, 0x088CEF48u, {setup}));
    put(rt, record + 0x90u, call(rt, ctx, 0x088CEF60u, {setup}));
    put(rt, record + 0xA0u, call(rt, ctx, 0x088CFA8Cu, {setup}));
    if (call(rt, ctx, 0x088CFA94u, {setup}) == 1u) {
        put(rt, record + 0xA4u, call(rt, ctx, 0x088CF6D0u, {setup}) + 1u);
    } else {
        put(rt, record + 0xA4u, call(rt, ctx, 0x088CF6D0u, {setup}));
    }
    put(rt, record + 0xA8u, call(rt, ctx, 0x088CFA94u, {setup}));
    put(rt, record + 0xACu, call(rt, ctx, 0x088CEF80u, {setup}));
    put(rt, record + 0xB4u, call(rt, ctx, 0x088CF00Cu, {setup}));
    if (signed_of(call(rt, ctx, 0x088CFA94u, {setup})) >= 2) {
        const u32 first = call(rt, ctx, 0x088CF6D0u, {setup});
        put(rt, record + first * 4u + 0xB4u, call(rt, ctx, 0x088CFA54u, {setup}));
        const u32 second = call(rt, ctx, 0x088CF6D0u, {setup});
        put(rt, record + second * 4u + 0xDCu, call(rt, ctx, 0x088CEF80u, {setup}));
    }
    put_float(rt, record + 0xB0u, call_float(rt, ctx, 0x088CEFE8u, {setup}));
}

} // namespace

} // namespace st_08867DE8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08867DE8;

// Builds the race session data (header table and one record per entry) of the session block at self + 0x600.
// a0 = self, a1 = event object, a2 = entry source; without a usable event and source only the records' flags are cleared.
GT_FUNCTION(0x08867DE8u, build_race_session_data, Void, (Game &game, Ptr<Object_0885DD70> self, Ptr<u32> event, Ptr<Object_08867DE8_2> source, u32 a3)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(Object_088676F0_4, local_0, 0u);
    GT_LOCAL(Object_088676F0_3, local_4, 4u);
    const Ptr<Object_08889BB4> session = address_of(self->session);
    // The frame slots where the original keeps its arguments and locals; callees see them.
    put(game, frame.at(0x64u), self);
    put(game, frame.at(0x68u), event);
    put(game, frame.at(0x6Cu), source);

    if (event == 0u || source == 0u || call_virtual(game, source, 8u, {source, event, source, a3}).v0 == 0u ||
        call_virtual(game, event, 0x6Cu, {event}).v0 == 0u) {
        s32 i = 0;
        for (; i < signed_of(func_08893674(game, pointer_cast<Object_08893674>(session))); ++i) {
            const Ptr<Object_08867DE8_record> record = get_race_session_record(game, session, static_cast<u32>(i));
            record->f3 = 0u;
            record->f143 = 0u;
        }
          // the failed `i < count` test
        func_0889387C(game, session);
        return;
    }

    if (call_virtual(game, event, 0x7Cu, {event}).v0 == 0u) {
        const GuestResult both = call_virtual(game, event, 0x80u, {event, event});
        const u32 low = both.v0;
        const u32 high = both.v1;
        func_08893694(game, session, event, low, high);
    }

    const u32 count = call_virtual(game, event, 8u, {event, event}).v0;
    put(game, frame.at(0x58u), count);
    const u32 entry_count = call_virtual(game, event, 0x14u, {event}).v0;
    const Ptr<Object_08892BE0> table = get_voice_table_record(game, session);
    put(game, frame.at(0x34u), table);
    const Ptr<Object_0888A9B8> area = address_of(self->areas[self->area_index]);
    const u32 setting_count = call_virtual(game, event, 0x3Cu, {event, self, *event}).v0;
    put(game, frame.at(0x54u), setting_count);

    table->entry_count = entry_count;
    table->f6 = static_cast<u32>(area->f1C28);
    table->fA = call_virtual(game, event, 0x54u, {event, event}).v0;

    if (signed_of(count) > 0) {
        u32 i = 0u;
        do {
            if (signed_of(i) < signed_of(entry_count)) {
                put16(game, table + i * 2u + 0x558u, get_id_at_position(game, self->f5AC, i));
            } else {
                table->f558[i] = 0xFFFFFFFFu;
            }
            if (signed_of(i) < area->f1C28) {
                table->f560[i] = static_cast<u32>(area->f1C20[i]);
            } else {
                table->f560[i] = 0xFFFFFFFFu;
            }
            ++i;
        } while (i != count);
    }

    // The per-layout data of the area.
    if (area->entry_count > 0) {
        s32 layout = 0;
        put(game, frame.at(0x38u), area);
        put(game, frame.at(0x50u), 0u);
        do {
            const u32 index = static_cast<u32>(area->layout_indices[layout]);
            const u32 holder = call_virtual(game, event, 0x18u, {event, index}).v0;
            const Ptr<Object_0888A878> first_node = address_of(area->nodes[index]);
            const Ptr<Object_0888A878> second_node = address_of(area->nodes[index + 4u]);
            const Ptr<Object_0888A878> third_node = address_of(area->nodes[index + 8u]);
            const Ptr<Object_08867DE8_extra> extra = address_of(area->extras[index]);
            put(game, frame.at(0x74u), index << 6);
            put(game, frame.at(0x70u), index << 5);
            put(game, frame.at(0x30u), third_node);
            put(game, table + index * 4u + 0x18u, call_virtual(game, holder, 0x24u, {holder}).v0);
            table->f4F8[index] = static_cast<u32>(first_node->position);
            table->f48[index] = first_node->key_low;
            table->f510[index] = first_node->level;
            table->f518[index].f0 = first_node->link;
            table->f518[index].f4 = first_node->link2;
            table->f500[index] = static_cast<u32>(second_node->position);
            table->f538[index].f0 = second_node->link;
            table->f538[index].f4 = second_node->link2;
            table->f28[index] = second_node->key_low;
            u32 marker = 0x481907FFu;
            if (third_node->flagged != 0u) marker = third_node->key_low;
            table->markers[index] = marker;
            table->f4F0[index] = static_cast<u32>(extra->f4);
            table->f4E8[index] = static_cast<u32>(extra->f0);
            func_08892BF8(game, table, index, address_of(extra->f18));
            put(game, table + index * 4u + 0x568u, get_slot_mode(game, self->f5AC, index));
            table->f508[index] = static_cast<u32>(area->f1558[index]);

            if (signed_of(setting_count) > 0) {
                const Ptr<u16> halves = table + index * 32u + 0x368u;
                const Ptr<u32> words = table + index * 64u + 0x58u;
                u32 i = 0u;
                do {
                    halves[i] = static_cast<u32>(s16_at(game, first_node + i * 4u + 0x68u));
                    words[i + 64u] = first_node->time_gaps[i];
                    halves[i + 64u] = static_cast<u32>(s16_at(game, second_node + i * 4u + 0x68u));
                    words[i] = second_node->time_gaps[i];
                    halves[i + 128u] = static_cast<u32>(s16_at(game, third_node + i * 4u + 0x68u));
                    words[i + 128u] = third_node->time_gaps[i];
                    ++i;
                } while (i != setting_count);
            }
            ++layout;
            put(game, frame.at(0x50u), static_cast<u32>(layout));
            put(game, frame.at(0x38u), area + static_cast<u32>(layout) * 2u);
        } while (layout < area->entry_count);
    }

    // Per entry: its position, its class byte and its bit in the mask at +0x14.
    if (signed_of(count) > 0) {
        u32 i = 0u;
        do {
            const u32 placed = call_virtual(game, event, 0x1Cu, {event, i}).v0;
            if (placed != 0u) {
                call_virtual(game, placed, 0x10u, {placed, frame.at(0x18u)});
                table->f2288[i].f0 = word(game, frame.at(0x18u));
                table->f2288[i].f4 = word(game, frame.at(0x20u));
            }
            const u32 holder = call_virtual(game, event, 0x18u, {event, i}).v0;
            if (holder != 0u && call_virtual(game, holder, 0x14u, {holder}).v0 != 0u) {
                put8(game, table + i, call_virtual(game, holder, 0x44u, {holder}).v0);
                const u32 item = get_slot_selected_object(game, self->f5AC, i);
                if (item != 0u) {
                    const Ptr<u8> name = call_virtual(game, item, 0x50u, {item}).v0;
                    func_08892BE0(game, table, i, name);
                    const u32 bit = 1u << (i & 31u);
                    if (call_virtual(game, item, 0x58u, {item}).v0 != 0u) {
                        table->flags |= bit;
                    } else {
                        table->flags &= ~bit;
                    }
                }
            } else {
                table->f0[i] = 0u;
            }
            ++i;
        } while (i != count);
    }

    // The header of the table.
    const Ptr<Object_08865F04_2> admin = self->f5AC;
    const GuestResult both_2 = call_virtual(game, event, 0x38u, {event, admin});
    const u32 pair_low = both_2.v0;
    const u32 pair_high = both_2.v1;
    const Ptr<Object_08861CB0_1> rules = address_of(admin->course_codes[0u]);
    table->pair_high = pair_high;
    table->pair_low = pair_low;
    table->race_type = RaceParameter_race_type(game, rules);
    table->start_type = RaceParameter_start_type(game, rules);
    table->online_on = RaceParameter_online_on(game, rules);
    table->fE = call_virtual(game, event, 0x44u, {event}).v0;
    u32 enabled = 0u;
    if (call_virtual(game, event, 0x48u, {event}).v0 == 1u && call_virtual(game, event, 0x4Cu, {event}).v0 != 0u) {
        enabled = 1u;
    }
    table->enabled = enabled;
    table->is_type_two = RaceParameter_race_type(game, rules) == 2u ? 1u : 0u;
    table->lucky_slot_id = RaceParameter_lucky_slot_id(game, rules);

    // Optionally, the gaps of the other entries to the player's one, split into those behind and ahead.
    const u32 measured = u8_at(game, self->f5AC + 0x624u);
    table->measured = measured;
    if (measured != 0u) {
        const u32 group = call_virtual(game, source, 0xCu, {source, 0u, 0u}).v0;
        const u32 member = call_virtual(game, group, 0xCu, {group, 0u}).v0;
        const u32 player = call_virtual(game, member, 0x64u, {member}).v0;
        if (player != 0xFFFFFFFFu) {
            const u32 player_entry = call_virtual(game, event, 0x18u, {event, player}).v0;
            const float player_value = float_method_r2004(game.rt, game.ctx, player_entry, 0x50u);
            const float scale = get_course_length(game, self->f5AC);
            const Ptr<Object_088676F0_2> behind = address_of(self->behind);
            const Ptr<Object_088676F0_2> ahead = address_of(self->ahead);
            u32 behind_count = 0u;
            u32 ahead_count = 0u;
            if (signed_of(count) > 0) {
                u32 i = 0u;
                do {
                    const u32 entry = call_virtual(game, event, 0x18u, {event, i}).v0;
                    const float value = float_method_r2004(game.rt, game.ctx, entry, 0x50u);
                    const float gap = wrap_difference_by_period(game, player_value, value, scale);
                    if (i != player) {
                        const u32 other = call_virtual(game, event, 0x18u, {event, i}).v0;
                        if (call_virtual(game, other, 0x54u, {other}).v0 == 0u) {
                            if (gap < 0.0f) {
                                behind->begin[behind_count].f0 = gap;
                                behind->begin[behind_count].payload = i;
                                ++behind_count;
                            } else {
                                ahead->begin[ahead_count].f0 = -gap;
                                ahead->begin[ahead_count].payload = i;
                                ++ahead_count;
                            }
                        }
                    }
                    ++i;
                } while (i != count);
            }

            resize_pairs_r2004(game.rt, game.ctx, behind, behind_count, frame.at(0x10u));
            resize_pairs_r2004(game.rt, game.ctx, ahead, ahead_count, frame.at(0x8u));
            sort_pairs_r2004(game.rt, game.ctx, behind);
            sort_pairs_r2004(game.rt, game.ctx, ahead);
            local_4.f0 = 0u;
            local_0.voice_count = 0u;
            update_voice_weights(game, self, event, behind, &local_4, &local_0, player);
            update_voice_weights(game, self, event, ahead, &local_4, &local_0, player);
            table->f263C = local_4.f0;
        }
    } else {
        table->f263C = 0u;
    }

    // The camera block of the table.
    get_driving_line_disp_flags(game);
    table->f26A4 = 1u;
    const u32 position = get_first_record_first_block(game);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, table + 0x26A8u + offset, word(game, position + offset));
    const Ptr<Object_08890448_1> section = address_of(self->section);
    put(game, frame.at(0x60u), section);
    const u32 direction = get_first_record_second_block(game);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, table + 0x26B4u + offset, word(game, direction + offset));
    table->f26C4 = get_first_record_float(game);
    const bool valid = *Ptr<u32>{func_0889414C(game, pointer_cast<Object_0889414C>(section))} == 1u ||
                       *Ptr<u32>{func_0889414C(game, pointer_cast<Object_0889414C>(section))} == 2u;
    table->is_valid = valid ? 1u : 0u;

    // One record per entry of the session block.
    put(game, frame.at(0x4Cu), 0u);
    s32 slot = 0;
    for (; slot < signed_of(func_08893674(game, pointer_cast<Object_08893674>(session))); ++slot, put(game, frame.at(0x4Cu), static_cast<u32>(slot))) {
        const u32 number = static_cast<u32>(slot);
        const Ptr<Object_08867DE8_record_v2> record = get_race_session_record(game, session, number);
        const u32 group = call_virtual(game, source, 0xCu, {source, number, 0u}).v0;
        const u32 member = call_virtual(game, group, 0xCu, {group, 0u}).v0;
        put(game, frame.at(0x48u), member);
        u32 chosen = call_virtual(game, member, 0x64u, {member}).v0;
        u32 entry = call_virtual(game, event, 0x18u, {event, chosen}).v0;
        if (entry != 0u) {
            if (signed_of(chosen) < 0) {
                chosen = func_08893684(game, pointer_cast<Object_08893684>(session), number);
            } else {
                func_0889368C(game, session, number, chosen);
            }
        } else {
            chosen = 0u;
            entry = call_virtual(game, event, 0x18u, {event, 0u}).v0;
            if (entry == 0u) continue;
            func_0889368C(game, session, number, chosen);
        }

        record->f147 = call_virtual(game, entry, 0x60u, {entry}).v0;
        record->f142 = call_virtual(game, entry, 0x48u, {entry}).v0;
        record->f38 = with_bit_field(record->f38, 0u, 0u, 9u);
        record->f3C = 0u;
        record->f40 = 0u;
        record->f44 = 0u;
        record->f48 = 0u;

        const u32 placed = call_virtual(game, event, 0x1Cu, {event, chosen}).v0;
        if (placed == 0u) {
            record->f3 = 0u;
            continue;
        }
        const u32 car = cast_to_static_type(game, placed);
        if (car == 0u) continue;
        record->f3 = 1u;

        const Ptr<Object_08865F04_2> record_admin = self->f5AC;
        if (record_admin != 0u && func_088D9E58(game, record_admin) != 0u) {
            const Ptr<Object_088A3B8C> detail = get_entry_vehicle(game, self->f5AC, chosen);
            const u32 item = get_slot_selected_object(game, self->f5AC, chosen);
            if (item != 0u) {
                const Ptr<Object_0892B758> marked = call_virtual(game, item, 0x7Cu, {item}).v0;
                put(game, frame.at(0x44u), marked);
                if (marked != 0u) {
                    const u32 total = func_0892B7E0(game, marked);
                    put(game, frame.at(0x40u), total);
                    if (signed_of(total) > 0 &&
                        signed_of(is_action_allowed_2(game, detail, 0xFFFFFFFFu)) >= signed_of(total)) {
                        const u32 picked = get_balance_and_limits_2(game, detail, total, &local_0.voice_count, &local_4.f0);
                        const u32 picked_index = is_action_allowed_2(game, detail, total);
                        const u32 flag_14 = marked->toggle_flag;
                        const u32 flag_15 = marked->pressed_bit5;
                        const u32 flag_16 = marked->pressed_bit6;
                        const u32 flag_17 = marked->moved;
                        put(game, frame.at(0x5Cu), flag_17);
                        const u32 kind = func_0892B768(game, marked) & 0xFFu;
                        u32 bits = record->f38;
                        bits = with_bit_field(bits, flag_14, 4u, 1u);
                        bits = with_bit_field(bits, flag_15, 5u, 1u);
                        bits = with_bit_field(bits, flag_16, 6u, 1u);
                        bits = with_bit_field(bits, flag_17, 7u, 1u);
                        bits = with_bit_field(bits, kind, 0u, 4u);
                        bits = with_bit_field(bits, picked_index, 8u, 1u);
                        record->f38 = bits;
                        record->f40 = picked;
                        record->f3C = total;
                        record->f44 = local_0.voice_count;
                        record->f48 = local_4.f0;
                    }
                }
            }
        }

        // The specification of the car.
        const float field_7C = float_method_r2004(game.rt, game.ctx, car, 0x7Cu);
        const u32 field_80 = call_virtual(game, car, 0x80u, {car}).v0;
        const u32 field_84 = call_virtual(game, car, 0x84u, {car}).v0;
        record->f8 = field_7C;
        record->fE = gt::trunc_word(static_cast<float>(signed_of(field_84)));
        record->fC = gt::trunc_word(static_cast<float>(signed_of(field_80)));
        const u32 converted = call_virtual(game, car, 0x94u, {car}).v0;
        float field_90 = float_method_r2004(game.rt, game.ctx, car, 0x90u);
        const float field_98 = static_cast<float>(signed_of(call_virtual(game, car, 0x98u, {car}).v0));
        if (converted != 0u) field_90 /= float_of(0x3FCDFEFCu);
        const float scaled = field_90 * float_of(0x40666666u);
        record->f13A = converted;
        put(game, frame.at(0x3Cu), 1u);
        record->f10 = scaled;
        record->f14 = gt::trunc_word(field_98);

        const float field_68 = float_method_r2004(game.rt, game.ctx, car, 0x68u);
        const float field_6C = float_method_r2004(game.rt, game.ctx, car, 0x6Cu);
        record->f20 = float_method_r2004(game.rt, game.ctx, car, 0x70u);
        record->f1C = field_6C;
        record->f18 = field_68;
        const float field_58 = float_method_r2004(game.rt, game.ctx, car, 0x58u);
        record->f28 = float_method_r2004(game.rt, game.ctx, car, 0x5Cu);
        record->f24 = field_58;
        record->f2C = float_method_r2004(game.rt, game.ctx, car, 0xE0u);
        record->f30 = float_method_r2004(game.rt, game.ctx, car, 0xE4u);

        const u32 field_B4 = call_virtual(game, car, 0xB4u, {car}).v0;
        const u32 field_BC = call_virtual(game, car, 0xBCu, {car}).v0;
        const u32 field_B8 = call_virtual(game, car, 0xB8u, {car}).v0;
        record->f137 = call_virtual(game, car, 0xCCu, {car}).v0;
        record->f134 = field_B4;
        record->f135 = field_BC;
        record->f138 = field_B8;
        const u32 field_C0 = call_virtual(game, car, 0xC0u, {car}).v0;
        const u32 field_C8 = call_virtual(game, car, 0xC8u, {car}).v0;
        const u32 field_D0 = call_virtual(game, car, 0xD0u, {car}).v0;
        const u32 field_D4 = call_virtual(game, car, 0xD4u, {car}).v0;
        const u32 field_D8 = call_virtual(game, car, 0xD8u, {car}).v0;
        record->f140 = call_virtual(game, car, 0xDCu, {car}).v0;
        record->f13B = field_C0;
        record->f13C = field_C8;
        record->f13D = field_D0;
        record->f13E = field_D4;
        record->f13F = field_D8;
        record->f141 = call_virtual(game, entry, 0x4Cu, {entry}).v0;

        // The member's state and flags.
        const u32 state = call_virtual(game, member, 0x60u, {member}).v0;
        u32 state_code = 3u;
        if (state == 1u) {
            state_code = 1u;
        } else if (state == 0u) {
            state_code = 0u;
        } else if (state - 3u < 2u) {
            state_code = 2u;
        }
        put(game, frame.at(0x3Cu), state_code);
        record->f0 = call_virtual(game, member, 0x5Cu, {member, member}).v0;
        record->f3 = 1u;
        record->f2 = state_code;
        if ((call_virtual(game, member, 0x5Cu, {member, member}).v0 & 0x100u) != 0u) {
            record->f144 = 1u;
            record->f145 = 0u;
        } else {
            record->f145 = 1u;
            record->f144 = 0u;
        }
        record->f143 = 1u;
        if (call_virtual(game, event, 0x40u, {event}).v0 != 0u && call_virtual(game, event, 0x44u, {event}).v0 == 0u) {
            record->f143 = 0u;
        }

        if (RaceParameter_race_type(game, self->f5AC + 4u) == 2u) {
            record->f146 = 1u;
            const Ptr<Object_088CEA34> setup = pointer_cast<Object_088CEA34>(self->f5AC->race_session.channel.owner_thread);
            if (setup != 0u) copy_setup_r2004(game.rt, game.ctx, record, setup);
        } else {
            record->f146 = 0u;
            record->fA0 = 0u;
        }

        record->f110 = call_virtual(game, entry, 0x1Cu, {entry}).v0;
        const u32 field_20 = call_virtual(game, entry, 0x20u, {entry}).v0;
        const u32 negate_20 = call_virtual(game, entry, 0x3Cu, {entry}).v0;
        record->f114 = negate_20 != 0u ? 0u - field_20 : field_20;
        const u32 field_2C = call_virtual(game, entry, 0x2Cu, {entry}).v0;
        const u32 negate_2C = call_virtual(game, entry, 0x40u, {entry}).v0;
        record->f118 = negate_2C != 0u ? 0u - field_2C : field_2C;
        if (Ptr<Object_088940EC_result>(func_088940EC(game, section))->f0 == 8u) {
            record->f11C = call_virtual(game, event, 0x64u, {event, event}).v0;
        } else {
            record->f11C = call_virtual(game, entry, 0x30u, {entry}).v0;
        }
        if (call_virtual(game, event, 0x58u, {event}).v0 != 0u) {
            record->f120 = call_virtual(game, event, 0x5Cu, {event, event}).v0;
        } else {
            record->f120 = call_virtual(game, event, 0x60u, {event, event}).v0;
        }
        const Ptr<Object_08867DE8_condition> condition = func_0889410C(game, pointer_cast<Object_0889410C>(section));
        const u32 condition_kind = condition->condition_kind;
        if (condition_kind == 1u || condition_kind == 2u || condition_kind == 4u) {
            const u32 value_C = condition->value_c;
            const u32 value_4 = condition->value_4;
            const u32 value_8 = condition->value_8;
            record->f124 = condition_kind;
            record->f128 = value_4;
            record->f12C = value_8;
            record->f130 = value_C;
        }
        record->f10C = call_virtual(game, entry, 0x18u, {entry}).v0 + 1u;
    }

      // the failed `slot < count` test
    func_0889387C(game, session);
}

} // namespace gt::game
