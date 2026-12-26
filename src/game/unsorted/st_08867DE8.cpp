// Structured rewrites of functions from 08867DE8 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08867DE8u, func_08867DE8, Void, (Game &game, u32 self, u32 event, u32 source, u32 a3)) {
    Frame frame(game, 0xC0u);
    const u32 session = self + 0x600u;
    // The frame slots where the original keeps its arguments and locals; callees see them.
    put(game, frame.at(0x64u), self);
    put(game, frame.at(0x68u), event);
    put(game, frame.at(0x6Cu), source);

    if (event == 0u || source == 0u || call_virtual(game, source, 8u, {source, event, source, a3}).v0 == 0u ||
        call_virtual(game, event, 0x6Cu, {event}).v0 == 0u) {
        s32 i = 0;
        for (; i < signed_of(func_08893674(game, session)); ++i) {
            const u32 record = func_088937A8(game, session, static_cast<u32>(i));
            put8(game, record + 3u, 0u);
            put8(game, record + 0x143u, 0u);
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
    const u32 table = func_08893788(game, session);
    put(game, frame.at(0x34u), table);
    const u32 area = self + word(game, self + 0x3E78u) * 7224u + 0x608u;
    const u32 setting_count = call_virtual(game, event, 0x3Cu, {event, self, word(game, event)}).v0;
    put(game, frame.at(0x54u), setting_count);

    put16(game, table + 4u, entry_count);
    put16(game, table + 6u, static_cast<u32>(s16_at(game, area + 0x1C28u)));
    put16(game, table + 0xAu, call_virtual(game, event, 0x54u, {event, event}).v0);

    if (signed_of(count) > 0) {
        u32 i = 0u;
        do {
            if (signed_of(i) < signed_of(entry_count)) {
                put16(game, table + i * 2u + 0x558u, func_088DA170(game, word(game, self + 0x5ACu), i));
            } else {
                put16(game, table + i * 2u + 0x558u, 0xFFFFFFFFu);
            }
            if (signed_of(i) < s16_at(game, area + 0x1C28u)) {
                put16(game, table + i * 2u + 0x560u, static_cast<u32>(s16_at(game, area + i * 2u + 0x1C20u)));
            } else {
                put16(game, table + i * 2u + 0x560u, 0xFFFFFFFFu);
            }
            ++i;
        } while (i != count);
    }

    // The per-layout data of the area.
    if (s16_at(game, area + 0x1C32u) > 0) {
        s32 layout = 0;
        put(game, frame.at(0x38u), area);
        put(game, frame.at(0x50u), 0u);
        do {
            const u32 index = static_cast<u32>(s16_at(game, area + static_cast<u32>(layout) * 2u + 0x1C2Au));
            const u32 holder = call_virtual(game, event, 0x18u, {event, index}).v0;
            const u32 first_node = area + index * 168u + 0xD78u;
            const u32 second_node = area + index * 168u + 0x1018u;
            const u32 third_node = area + index * 168u + 0x12B8u;
            const u32 extra = area + index * 432u + 0x1560u;
            put(game, frame.at(0x74u), index << 6);
            put(game, frame.at(0x70u), index << 5);
            put(game, frame.at(0x30u), third_node);
            put(game, table + index * 4u + 0x18u, call_virtual(game, holder, 0x24u, {holder}).v0);
            put16(game, table + index * 2u + 0x4F8u, static_cast<u32>(s16_at(game, first_node + 0x14u)));
            put(game, table + index * 4u + 0x48u, word(game, first_node + 0x20u));
            put16(game, table + index * 2u + 0x510u, u8_at(game, first_node + 0x13u));
            put(game, table + index * 8u + 0x518u, word(game, first_node + 0x18u));
            put(game, table + index * 8u + 0x51Cu, word(game, first_node + 0x1Cu));
            put16(game, table + index * 2u + 0x500u, static_cast<u32>(s16_at(game, second_node + 0x14u)));
            put(game, table + index * 8u + 0x538u, word(game, second_node + 0x18u));
            put(game, table + index * 8u + 0x53Cu, word(game, second_node + 0x1Cu));
            put(game, table + index * 4u + 0x28u, word(game, second_node + 0x20u));
            u32 marker = 0x481907FFu;
            if (u8_at(game, third_node + 0x12u) != 0u) marker = word(game, third_node + 0x20u);
            put(game, table + index * 4u + 0x38u, marker);
            put16(game, table + index * 2u + 0x4F0u, static_cast<u32>(s16_at(game, extra + 4u)));
            put16(game, table + index * 2u + 0x4E8u, static_cast<u32>(s16_at(game, extra)));
            func_08892BF8(game, table, index, extra + 0x18u);
            put(game, table + index * 4u + 0x568u, func_088DA4DC(game, word(game, self + 0x5ACu), index));
            put16(game, table + index * 2u + 0x508u, static_cast<u32>(s16_at(game, area + index * 2u + 0x1558u)));

            if (signed_of(setting_count) > 0) {
                const u32 halves = table + index * 32u + 0x368u;
                const u32 words = table + index * 64u + 0x58u;
                u32 i = 0u;
                do {
                    put16(game, halves + i * 2u, static_cast<u32>(s16_at(game, first_node + i * 4u + 0x68u)));
                    put(game, words + i * 4u + 0x100u, word(game, first_node + i * 4u + 0x28u));
                    put16(game, halves + i * 2u + 0x80u, static_cast<u32>(s16_at(game, second_node + i * 4u + 0x68u)));
                    put(game, words + i * 4u, word(game, second_node + i * 4u + 0x28u));
                    put16(game, halves + i * 2u + 0x100u, static_cast<u32>(s16_at(game, third_node + i * 4u + 0x68u)));
                    put(game, words + i * 4u + 0x200u, word(game, third_node + i * 4u + 0x28u));
                    ++i;
                } while (i != setting_count);
            }
            ++layout;
            put(game, frame.at(0x50u), static_cast<u32>(layout));
            put(game, frame.at(0x38u), area + static_cast<u32>(layout) * 2u);
        } while (layout < s16_at(game, area + 0x1C32u));
    }

    // Per entry: its position, its class byte and its bit in the mask at +0x14.
    if (signed_of(count) > 0) {
        u32 i = 0u;
        do {
            const u32 placed = call_virtual(game, event, 0x1Cu, {event, i}).v0;
            if (placed != 0u) {
                call_virtual(game, placed, 0x10u, {placed, frame.at(0x18u)});
                put(game, table + i * 8u + 0x2288u, word(game, frame.at(0x18u)));
                put(game, table + i * 8u + 0x228Cu, word(game, frame.at(0x20u)));
            }
            const u32 holder = call_virtual(game, event, 0x18u, {event, i}).v0;
            if (holder != 0u && call_virtual(game, holder, 0x14u, {holder}).v0 != 0u) {
                put8(game, table + i, call_virtual(game, holder, 0x44u, {holder}).v0);
                const u32 item = func_088DA588(game, word(game, self + 0x5ACu), i);
                if (item != 0u) {
                    const u32 name = call_virtual(game, item, 0x50u, {item}).v0;
                    func_08892BE0(game, table, i, name);
                    const u32 bit = 1u << (i & 31u);
                    if (call_virtual(game, item, 0x58u, {item}).v0 != 0u) {
                        put(game, table + 0x14u, word(game, table + 0x14u) | bit);
                    } else {
                        put(game, table + 0x14u, word(game, table + 0x14u) & ~bit);
                    }
                }
            } else {
                put8(game, table + i, 0u);
            }
            ++i;
        } while (i != count);
    }

    // The header of the table.
    const u32 admin = word(game, self + 0x5ACu);
    const GuestResult both_2 = call_virtual(game, event, 0x38u, {event, admin});
    const u32 pair_low = both_2.v0;
    const u32 pair_high = both_2.v1;
    const u32 rules = admin + 4u;
    put(game, table + 0x22ACu, pair_high);
    put(game, table + 0x22A8u, pair_low);
    put8(game, table + 0xCu, RaceParameter_race_type(game, rules));
    put8(game, table + 0xDu, RaceParameter_start_type(game, rules));
    put8(game, table + 0xFu, RaceParameter_online_on(game, rules));
    put8(game, table + 0xEu, call_virtual(game, event, 0x44u, {event}).v0);
    u32 enabled = 0u;
    if (call_virtual(game, event, 0x48u, {event}).v0 == 1u && call_virtual(game, event, 0x4Cu, {event}).v0 != 0u) {
        enabled = 1u;
    }
    put8(game, table + 0x10u, enabled);
    put8(game, table + 0x11u, RaceParameter_race_type(game, rules) == 2u ? 1u : 0u);
    put8(game, table + 0x12u, RaceParameter_lucky_slot_id(game, rules));

    // Optionally, the gaps of the other entries to the player's one, split into those behind and ahead.
    const u32 measured = u8_at(game, word(game, self + 0x5ACu) + 0x624u);
    put8(game, table + 0x22B0u, measured);
    if (measured != 0u) {
        const u32 group = call_virtual(game, source, 0xCu, {source, 0u, 0u}).v0;
        const u32 member = call_virtual(game, group, 0xCu, {group, 0u}).v0;
        const u32 player = call_virtual(game, member, 0x64u, {member}).v0;
        if (player != 0xFFFFFFFFu) {
            const u32 player_entry = call_virtual(game, event, 0x18u, {event, player}).v0;
            const float player_value = float_method_r2004(game.rt, game.ctx, player_entry, 0x50u);
            const float scale = func_088DA460(game, word(game, self + 0x5ACu));
            const u32 behind = self + 0x4270u;
            const u32 ahead = self + 0x427Cu;
            u32 behind_count = 0u;
            u32 ahead_count = 0u;
            if (signed_of(count) > 0) {
                u32 i = 0u;
                do {
                    const u32 entry = call_virtual(game, event, 0x18u, {event, i}).v0;
                    const float value = float_method_r2004(game.rt, game.ctx, entry, 0x50u);
                    const float gap = func_088676B0(game, player_value, value, scale);
                    if (i != player) {
                        const u32 other = call_virtual(game, event, 0x18u, {event, i}).v0;
                        if (call_virtual(game, other, 0x54u, {other}).v0 == 0u) {
                            if (gap < 0.0f) {
                                put_float(game, word(game, behind) + behind_count * 8u, gap);
                                put(game, word(game, behind) + behind_count * 8u + 4u, i);
                                ++behind_count;
                            } else {
                                put_float(game, word(game, ahead) + ahead_count * 8u, -gap);
                                put(game, word(game, ahead) + ahead_count * 8u + 4u, i);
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
            put(game, frame.at(4u), 0u);
            put(game, frame.at(0u), 0u);
            func_088676F0(game, self, event, behind, frame.at(4u), frame.at(0u), player);
            func_088676F0(game, self, event, ahead, frame.at(4u), frame.at(0u), player);
            put(game, table + 0x263Cu, word(game, frame.at(4u)));
        }
    } else {
        put(game, table + 0x263Cu, 0u);
    }

    // The camera block of the table.
    func_088CBFD4(game);
    put8(game, table + 0x26A4u, 1u);
    const u32 position = func_088CB938(game);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, table + 0x26A8u + offset, word(game, position + offset));
    const u32 section = self + 0x3F88u;
    put(game, frame.at(0x60u), section);
    const u32 direction = func_088CB51C(game);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, table + 0x26B4u + offset, word(game, direction + offset));
    put_float(game, table + 0x26C4u, func_088CB4FC(game));
    const bool valid = word(game, func_0889414C(game, section)) == 1u ||
                       word(game, func_0889414C(game, section)) == 2u;
    put8(game, table + 0x26C8u, valid ? 1u : 0u);

    // One record per entry of the session block.
    put(game, frame.at(0x4Cu), 0u);
    s32 slot = 0;
    for (; slot < signed_of(func_08893674(game, session)); ++slot, put(game, frame.at(0x4Cu), static_cast<u32>(slot))) {
        const u32 number = static_cast<u32>(slot);
        const u32 record = func_088937A8(game, session, number);
        const u32 group = call_virtual(game, source, 0xCu, {source, number, 0u}).v0;
        const u32 member = call_virtual(game, group, 0xCu, {group, 0u}).v0;
        put(game, frame.at(0x48u), member);
        u32 chosen = call_virtual(game, member, 0x64u, {member}).v0;
        u32 entry = call_virtual(game, event, 0x18u, {event, chosen}).v0;
        if (entry != 0u) {
            if (signed_of(chosen) < 0) {
                chosen = func_08893684(game, session, number);
            } else {
                func_0889368C(game, session, number, chosen);
            }
        } else {
            chosen = 0u;
            entry = call_virtual(game, event, 0x18u, {event, 0u}).v0;
            if (entry == 0u) continue;
            func_0889368C(game, session, number, chosen);
        }

        put8(game, record + 0x147u, call_virtual(game, entry, 0x60u, {entry}).v0);
        put8(game, record + 0x142u, call_virtual(game, entry, 0x48u, {entry}).v0);
        put(game, record + 0x38u, with_bit_field(word(game, record + 0x38u), 0u, 0u, 9u));
        put(game, record + 0x3Cu, 0u);
        put(game, record + 0x40u, 0u);
        put(game, record + 0x44u, 0u);
        put(game, record + 0x48u, 0u);

        const u32 placed = call_virtual(game, event, 0x1Cu, {event, chosen}).v0;
        if (placed == 0u) {
            put8(game, record + 3u, 0u);
            continue;
        }
        const u32 car = func_08B8F080(game, placed);
        if (car == 0u) continue;
        put8(game, record + 3u, 1u);

        const u32 record_admin = word(game, self + 0x5ACu);
        if (record_admin != 0u && func_088D9E58(game, record_admin) != 0u) {
            const u32 detail = func_088DCD28(game, word(game, self + 0x5ACu), chosen);
            const u32 item = func_088DA588(game, word(game, self + 0x5ACu), chosen);
            if (item != 0u) {
                const u32 marked = call_virtual(game, item, 0x7Cu, {item}).v0;
                put(game, frame.at(0x44u), marked);
                if (marked != 0u) {
                    const u32 total = func_0892B7E0(game, marked);
                    put(game, frame.at(0x40u), total);
                    if (signed_of(total) > 0 &&
                        signed_of(func_088A3B8C(game, detail, 0xFFFFFFFFu)) >= signed_of(total)) {
                        const u32 picked = func_088A3BAC(game, detail, total, frame.at(0u), frame.at(4u));
                        const u32 picked_index = func_088A3B8C(game, detail, total);
                        const u32 flag_14 = u8_at(game, marked + 0x14u);
                        const u32 flag_15 = u8_at(game, marked + 0x15u);
                        const u32 flag_16 = u8_at(game, marked + 0x16u);
                        const u32 flag_17 = u8_at(game, marked + 0x17u);
                        put(game, frame.at(0x5Cu), flag_17);
                        const u32 kind = func_0892B768(game, marked) & 0xFFu;
                        u32 bits = word(game, record + 0x38u);
                        bits = with_bit_field(bits, flag_14, 4u, 1u);
                        bits = with_bit_field(bits, flag_15, 5u, 1u);
                        bits = with_bit_field(bits, flag_16, 6u, 1u);
                        bits = with_bit_field(bits, flag_17, 7u, 1u);
                        bits = with_bit_field(bits, kind, 0u, 4u);
                        bits = with_bit_field(bits, picked_index, 8u, 1u);
                        put(game, record + 0x38u, bits);
                        put(game, record + 0x40u, picked);
                        put(game, record + 0x3Cu, total);
                        put(game, record + 0x44u, word(game, frame.at(0u)));
                        put(game, record + 0x48u, word(game, frame.at(4u)));
                    }
                }
            }
        }

        // The specification of the car.
        const float field_7C = float_method_r2004(game.rt, game.ctx, car, 0x7Cu);
        const u32 field_80 = call_virtual(game, car, 0x80u, {car}).v0;
        const u32 field_84 = call_virtual(game, car, 0x84u, {car}).v0;
        put_float(game, record + 8u, field_7C);
        put16(game, record + 0xEu, gt::trunc_word(static_cast<float>(signed_of(field_84))));
        put16(game, record + 0xCu, gt::trunc_word(static_cast<float>(signed_of(field_80))));
        const u32 converted = call_virtual(game, car, 0x94u, {car}).v0;
        float field_90 = float_method_r2004(game.rt, game.ctx, car, 0x90u);
        const float field_98 = static_cast<float>(signed_of(call_virtual(game, car, 0x98u, {car}).v0));
        if (converted != 0u) field_90 /= float_of(0x3FCDFEFCu);
        const float scaled = field_90 * float_of(0x40666666u);
        put8(game, record + 0x13Au, converted);
        put(game, frame.at(0x3Cu), 1u);
        put_float(game, record + 0x10u, scaled);
        put16(game, record + 0x14u, gt::trunc_word(field_98));

        const float field_68 = float_method_r2004(game.rt, game.ctx, car, 0x68u);
        const float field_6C = float_method_r2004(game.rt, game.ctx, car, 0x6Cu);
        put_float(game, record + 0x20u, float_method_r2004(game.rt, game.ctx, car, 0x70u));
        put_float(game, record + 0x1Cu, field_6C);
        put_float(game, record + 0x18u, field_68);
        const float field_58 = float_method_r2004(game.rt, game.ctx, car, 0x58u);
        put_float(game, record + 0x28u, float_method_r2004(game.rt, game.ctx, car, 0x5Cu));
        put_float(game, record + 0x24u, field_58);
        put_float(game, record + 0x2Cu, float_method_r2004(game.rt, game.ctx, car, 0xE0u));
        put_float(game, record + 0x30u, float_method_r2004(game.rt, game.ctx, car, 0xE4u));

        const u32 field_B4 = call_virtual(game, car, 0xB4u, {car}).v0;
        const u32 field_BC = call_virtual(game, car, 0xBCu, {car}).v0;
        const u32 field_B8 = call_virtual(game, car, 0xB8u, {car}).v0;
        put8(game, record + 0x137u, call_virtual(game, car, 0xCCu, {car}).v0);
        put8(game, record + 0x134u, field_B4);
        put8(game, record + 0x135u, field_BC);
        put8(game, record + 0x138u, field_B8);
        const u32 field_C0 = call_virtual(game, car, 0xC0u, {car}).v0;
        const u32 field_C8 = call_virtual(game, car, 0xC8u, {car}).v0;
        const u32 field_D0 = call_virtual(game, car, 0xD0u, {car}).v0;
        const u32 field_D4 = call_virtual(game, car, 0xD4u, {car}).v0;
        const u32 field_D8 = call_virtual(game, car, 0xD8u, {car}).v0;
        put8(game, record + 0x140u, call_virtual(game, car, 0xDCu, {car}).v0);
        put8(game, record + 0x13Bu, field_C0);
        put8(game, record + 0x13Cu, field_C8);
        put8(game, record + 0x13Du, field_D0);
        put8(game, record + 0x13Eu, field_D4);
        put8(game, record + 0x13Fu, field_D8);
        put8(game, record + 0x141u, call_virtual(game, entry, 0x4Cu, {entry}).v0);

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
        put16(game, record, call_virtual(game, member, 0x5Cu, {member, member}).v0);
        put8(game, record + 3u, 1u);
        put8(game, record + 2u, state_code);
        if ((call_virtual(game, member, 0x5Cu, {member, member}).v0 & 0x100u) != 0u) {
            put8(game, record + 0x144u, 1u);
            put8(game, record + 0x145u, 0u);
        } else {
            put8(game, record + 0x145u, 1u);
            put8(game, record + 0x144u, 0u);
        }
        put8(game, record + 0x143u, 1u);
        if (call_virtual(game, event, 0x40u, {event}).v0 != 0u && call_virtual(game, event, 0x44u, {event}).v0 == 0u) {
            put8(game, record + 0x143u, 0u);
        }

        if (RaceParameter_race_type(game, word(game, self + 0x5ACu) + 4u) == 2u) {
            put8(game, record + 0x146u, 1u);
            const u32 setup = word(game, word(game, self + 0x5ACu) + 0x628u);
            if (setup != 0u) copy_setup_r2004(game.rt, game.ctx, record, setup);
        } else {
            put8(game, record + 0x146u, 0u);
            put(game, record + 0xA0u, 0u);
        }

        put(game, record + 0x110u, call_virtual(game, entry, 0x1Cu, {entry}).v0);
        const u32 field_20 = call_virtual(game, entry, 0x20u, {entry}).v0;
        const u32 negate_20 = call_virtual(game, entry, 0x3Cu, {entry}).v0;
        put(game, record + 0x114u, negate_20 != 0u ? 0u - field_20 : field_20);
        const u32 field_2C = call_virtual(game, entry, 0x2Cu, {entry}).v0;
        const u32 negate_2C = call_virtual(game, entry, 0x40u, {entry}).v0;
        put(game, record + 0x118u, negate_2C != 0u ? 0u - field_2C : field_2C);
        if (word(game, func_088940EC(game, section)) == 8u) {
            put(game, record + 0x11Cu, call_virtual(game, event, 0x64u, {event, event}).v0);
        } else {
            put(game, record + 0x11Cu, call_virtual(game, entry, 0x30u, {entry}).v0);
        }
        if (call_virtual(game, event, 0x58u, {event}).v0 != 0u) {
            put(game, record + 0x120u, call_virtual(game, event, 0x5Cu, {event, event}).v0);
        } else {
            put(game, record + 0x120u, call_virtual(game, event, 0x60u, {event, event}).v0);
        }
        const u32 condition = func_0889410C(game, section);
        const u32 condition_kind = word(game, condition);
        if (condition_kind == 1u || condition_kind == 2u || condition_kind == 4u) {
            const u32 value_C = word(game, condition + 0xCu);
            const u32 value_4 = word(game, condition + 4u);
            const u32 value_8 = word(game, condition + 8u);
            put8(game, record + 0x124u, condition_kind);
            put(game, record + 0x128u, value_4);
            put(game, record + 0x12Cu, value_8);
            put(game, record + 0x130u, value_C);
        }
        put(game, record + 0x10Cu, call_virtual(game, entry, 0x18u, {entry}).v0 + 1u);
    }

      // the failed `slot < count` test
    func_0889387C(game, session);
}

} // namespace gt::game
