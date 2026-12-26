// Functions from 0888C000 on, in address order.
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x0888C2B8 (a0 = object, a1 = key): copies the placement entries of the list at +0x10 to the object at +4, resets the mode at +0x1C,
// then sets up the per-slot state; v0 = the result of the last call (0x088936A4).
GT_FUNCTION(0x0888C2B8u, func_0888C2B8, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0xD0u);
    const u32 count = func_08893D14(game, word(game, self + 0x10u));
    for (u32 index = 0; static_cast<s32>(count) > 0 && index != count;) {
        const u32 entry = func_08893D38(game, word(game, self + 0x10u), index);
        index++;
        put(game, frame.at(0), 0u);
        put(game, frame.at(4), 0u);
        put(game, frame.at(8), 0u);
        put(game, frame.at(0), word(game, entry));
        put(game, frame.at(4), word(game, entry + 4u));
        put(game, frame.at(8), word(game, entry + 8u));
        const u32 handle = func_08893B80(game, word(game, self + 0x10u), static_cast<u32>(s8_at(game, entry + 0xCu)));
        const u32 slot = func_088DAF90(game, word(game, self + 4u), handle);
        if (static_cast<s32>(slot) >= 0) func_088E0984(game, word(game, self + 4u), slot, frame.at(0), entry + 0x10u, 0u, 0u);
    }
    const u32 mode = word(game, self + 0x1Cu);
    if (mode == 2u) {
        func_088928F4(game, word(game, self + 0x14u));
    } else if (mode == 1u) {
        func_08892084(game, word(game, self + 0x14u));
    }
    if (func_088D4DB8(game, key) != 0u) {
        const u32 owner = word(game, self + 4u);
        put8(game, word(game, owner + 0x618u), 1u);
        RaceParameter_set_complete_type(game, word(game, self + 4u) + 4u, 0u);
        RaceParameter_set_race_limit_laps(game, word(game, self + 4u) + 4u, 1u);
    }
    const u32 total = func_088D9F80(game, word(game, self + 4u));
    u32 index = 0;
    const u32 extra = word(game, self + 0x34u);
    if (extra != 0u) {
        put8(game, extra + 0x1C34u, 1u);
        const u32 target = word(game, self + 0x34u);
        const u32 half = func_088DA160(game, word(game, self + 4u));
        put16(game, target + 0x1C32u, static_cast<u16>(half));
        if (static_cast<s32>(total) > 0) {
            for (index = 0; index != total;) {
                const u32 result = RaceParameter_race_type(game, key);
                if (result != 0u) {
                    put16(game, word(game, self + 0x34u) + index * 2u + 0x1558u, 0u);
                } else {
                    const u32 value = func_088DA1C8(game, word(game, self + 4u), index);
                    put16(game, word(game, self + 0x34u) + index * 2u + 0x1558u, static_cast<u16>(value));
                }
                index++;
            }
        }
        index = 0;
    }
    if (static_cast<s32>(total) > 0) {
        for (index = 0; index != total; ++index) {
            u32 state = RaceParameter_start_type(game, key);
            if (state == 2u) {
                if (RaceParameter_race_type(game, key) == 1u) {
                    state = func_088DB2C8(game, word(game, self + 4u), index) != 0u ? 2u : 1u;
                } else {
                    state = 2u;
                }
            }
            const u32 locked = func_088D4DB8(game, key);
            const u32 owner = word(game, self + 4u);
            if (locked != 0u) state = 0xCu;
            func_088D31B0(game, word(game, owner + 0x620u), index, state);
            func_088D3020(game, word(game, word(game, self + 4u) + 0x620u), index, state);
        }
    }
    func_089178D0(game, word(game, self + 8u));
    put(game, frame.at(0x10), 4u);
    return func_088936A4(game, word(game, self + 0x18u), frame.at(0x10));
}

// func_0888C534(self, car, time (64-bit in a2/a3)): every slot func_088DA588(self+4, i) the car belongs to
// (func_088D2B10((self+4)+0x620, RaceParameter_start_type(car))) gets its slot 0x20 with time - func_088D9C70(self+4). When
// func_088D2AEC passes and RaceParameter_time_to_start(car) is at least 3000, func_0889369C(self+0x18, time/1000, now/1000) unsigned.
GT_FUNCTION(0x0888C534u, func_0888C534, Word, (Game &game, u32 self, u32 car, u32 time_low, u32 time_high)) {
    Frame frame(game, 0xE0u);
    const u32 count = func_088D9F80(game, word(game, self + 4u));
    for (u32 i = 0u; signed_of(count) > 0 && i != count; ++i) {
        const u32 slot = func_088DA588(game, word(game, self + 4u), i);
        if (slot == 0u) continue;
        const u32 group = word(game, word(game, self + 4u) + 0x620u);
        if (func_088D2B10(game, group, RaceParameter_start_type(game, car)) == 0u) continue;
        const u32 handler = word(game, word(game, slot) + 0x20u);
        const GuestResult now = call_address(game, 0x088D9C70u, {word(game, self + 4u)});
        const u32 low = time_low - now.v0;
        const u32 high = time_high - now.v1 - (time_low < low ? 1u : 0u);
        call_pointer(game, handler, {slot, now.a1, low, high});
    }
    const u32 group = word(game, word(game, self + 4u) + 0x620u);
    if (func_088D2AEC(game, group, RaceParameter_start_type(game, car)) != 0u &&
        !(RaceParameter_time_to_start(game, car) < 3000u)) {
        const u64 now = func_088D9C70(game, word(game, self + 4u));
        const u32 now_low = static_cast<u32>(now);
        const u32 now_high = static_cast<u32>(now >> 32);
        const u32 target = word(game, self + 0x18u);
        const auto to_float = [&](u32 low, u32 high) {
            if (signed_of(func_08B6EE4C(game, low, high, 0u, 0u)) > 0) {
                return func_08B6EF68(game, low, high);
            }
            const float half = func_08B6EF68(game, (low & 1u) | (high << 31) | (low >> 1), high >> 1);
            return half + half;
        };
        const float elapsed = to_float(time_low, time_high) / 1000.0f;
        const float current = to_float(now_low, now_high) / 1000.0f;
        func_0889369C(game, target, elapsed, current);
    }
    put(game, frame.at(8u), time_low);
    put(game, frame.at(0u), 6u);
    return func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
}

// For each of the `count` halfword entry ids at `ids`: sets up the entry's record and, for entries of the group of
// `query`, builds two pairs of differences and offers them to every item of self+8. `self` is the owner object.
GT_FUNCTION(0x0888CBACu, func_0888CBAC, Word, (Game &game, u32 self, u32 query, u32 ids, u32 count)) {
    Frame frame(game, 0x70u);
    const u32 table = word(game, word(game, self + 4u) + 0x618u);
    put(game, frame.at(0x24u), table);
    const u32 enabled = u8_at(game, table);
    if (enabled == 0u || signed_of(count) <= 0) return enabled;
    u32 left = enabled;
    for (u32 done = 0u; done != count; ++done, ids += 2u) {
        const u32 id = u16_at(game, ids);
        const u32 entity = func_088DA788(game, word(game, self + 4u), id);
        if (func_088DD0E4(game, word(game, self + 4u), id) == 0u &&
            func_088DC858(game, word(game, self + 4u), id) == 0u) {
            const u32 second = word(game, entity + 0x140u);
            const u32 third = word(game, entity + 0x14u);
            put(game, frame.at(0u), id);
            put(game, frame.at(4u), second);
            put(game, frame.at(8u), third);
            const u32 key = func_088D26B4(game, word(game, frame.at(0x24u)), frame.at(0u), word(game, entity + 0x30u));
            put(game, entity + 0x38u, key);
            const u32 records = word(game, self + 0x34u);
            if (records != 0u && s32_at(game, entity + 0x14u) > 0) {
                const u32 object = func_088DCD28(game, word(game, self + 4u), id);
                const float speed = call_virtual(game, object, 0x1Cu, {object}).f0;
                const u32 base = word(game, self + 0x34u);
                const u32 level = word(game, entity + 0x2Cu);
                const u32 entry = base + id * 168u + 0xD78u;
                put8(game, entry + 0x13u, level);
                put8(game, entry + 0x11u, 1u);
                put8(game, entry + 0x12u, 0u);
                const u32 row = entry + (level - 1u) * 4u;
                const u32 position = word(game, entity + 0x14u);
                put16(game, entry + 0x14u, position);
                const u32 built = func_088D09A8(game, entity, level - 1u);
                const s32 scaled = gt::trunc_word(speed * float_of(0x40666666u));
                put(game, row + 0x28u, built);
                put(game, row + 0x68u, static_cast<u32>(static_cast<s32>(static_cast<s16>(scaled))));
                func_0888AD94(game, word(game, self + 0x34u), id, entry);
                const u32 target = func_088DA7F0(game, word(game, self + 4u), id);
                func_088D0580(game, target, word(game, entity + 0x30u), speed);
            }
        }
        const u32 group = func_088DCEAC(game, word(game, self + 4u), id);
        const u32 query_group = func_088D4FC0(game, query);
        if (group != query_group) {
            left = query_group;
            continue;
        }
        const u32 skip = func_088DC858(game, word(game, self + 4u), id);
        if (skip != 0u) {
            left = skip;
            continue;
        }
        for (u32 offset = 0xCu; offset != 0x1Cu; offset += 4u) put(game, frame.at(offset), 0u);
        const u32 other = func_088DA788(game, word(game, self + 4u), id);
        if (s32_at(game, other + 0x14u) <= 0) {
            left = other;
            continue;
        }
        const u32 reference = word(game, entity + word(game, entity + 0x30u) * 4u + 0xC0u);
        put(game, frame.at(0x20u), reference);
        if (RaceParameter_race_type(game, query) == 0u) {
            if (word(game, entity + 0x38u) != 0u) {
                const u64 gap = func_0888CAFC(game, self, id, 0u, 0u);
                const u32 low = static_cast<u32>(gap), high = static_cast<u32>(gap >> 32);
                put(game, frame.at(0xCu), low);
                put(game, frame.at(0x10u), high);
                if (signed_of(high) > 0) {
                    put(game, frame.at(0xCu), 0u);
                    put(game, frame.at(0x10u), 0u);
                }
            }
            if (func_088DA1C8(game, word(game, self + 4u), id) == 1u) {
                const u64 gap = func_0888CAFC(game, self, id, 0u, 1u);
                put(game, frame.at(0x14u), static_cast<u32>(gap));
                put(game, frame.at(0x18u), static_cast<u32>(gap >> 32));
            }
        } else if (func_088DF324(game, word(game, self + 4u), id, 0u) != 0x481907FFu) {
            const u32 world = word(game, self + 4u);
            const u32 kind = word(game, entity + 0x30u);
            const u32 row = word(game, world + 0x618u) + kind * 12u;
            const u32 time = word(game, entity + kind * 4u + 0xC0u);
            put(game, frame.at(0xCu), time - word(game, row + 0x23Cu));
        }
        u32 mode = word(game, self + 0x1Cu);
        bool idle = false;
        u32 status = 0u;
        if (mode != 2u) {
            status = func_08917898(game, word(game, self + 8u));
            mode = word(game, self + 0x1Cu);
            idle = status == 0u;
        }
        if (mode == 2u) {
            const u32 available = func_088D4DB8(game, query);
            if (available == 1u) {
                put(game, frame.at(0xCu), 0u);
                put(game, frame.at(0x14u), 0u);
                put(game, frame.at(0x10u), 0u);
                put(game, frame.at(0x18u), 0u);
            } else {
                left = available;
                continue;
            }
        } else if (!idle) {
            left = status;
            continue;
        }
        for (s32 item = 0; item < signed_of(func_08917840(game, word(game, self + 8u))); ++item) {
            const u32 slot = static_cast<u32>(item);
            if (func_08918438(game, word(game, self + 8u), id, slot) != 0u)
                func_0888B24C(game, self, slot, word(game, frame.at(0x20u)), frame.at(0xCu));
            const u32 level = word(game, entity + 0x2Cu);
            const u32 world = word(game, self + 4u);
            const u32 leader = word(game, word(game, world + 0x618u) + level * 12u);
            if (func_08918438(game, word(game, self + 8u), leader, slot) != 0u &&
                word(game, frame.at(0x18u)) == 0u)
                func_0888B24C(game, self, slot, 0u, frame.at(0x14u));
        }
        left = 0u;
    }
    return left;
}

// 0x0888D3D0 (a0 = object, a1 = a word passed on, a2 = array of halfword ids, a3 = count): for every id looks the entry up through
// 0x088DA788 (two floats at +0/+4) and, by the mode word of the 0x088DB5C4 record, probes 0x088FB0C8 / 0x088FB144 and dispatches the
// object's +0x70 (mode 1) / +0x6C (mode 2) virtual or 0x0888D088.
GT_FUNCTION(0x0888D3D0u, func_0888D3D0, Word, (Game &game, u32 object, u32 argument_value, u32 ids, s32 count)) {
    u32 result = 0u;
    Frame frame(game, 0x60u);
    put(game, frame.at(0x14u), argument_value);
    // s6 = the result of 0x0889414C (its move sits in the delay slot of the next call); the 0x088DB5C4 result only goes to sp+0x10.
    const u32 record = func_0889414C(game, word(game, object + 0xCu));
    const u32 probe_record = func_088DB5C4(game, word(game, object + 4u)); result = probe_record;
    put(game, frame.at(0x10u), probe_record);
    if (count <= 0) return probe_record;
    const u32 probe = frame.at(0x10u);
    for (s32 index = 0; index != count; ++index) {
        const u32 id = u16_at(game, ids + 2u * static_cast<u32>(index));
        const u32 entry = func_088DA788(game, word(game, object + 4u), id);
        const float first = float_at(game, entry);
        const float second = float_at(game, entry + 4u);
        u32 kind = word(game, record);
        if (kind == 1u) {
            if (func_088DB2C8(game, word(game, object + 4u), id) != 0u) {
                const u32 steps = func_088D6218(game, word(game, frame.at(0x14u)), 1u);
                const float step = func_088FB0C8(game, word(game, probe), static_cast<float>(static_cast<s32>(steps)));
                const u32 hit = func_088FB144(game, word(game, probe), step, second, first);
                if (static_cast<s32>(hit) > 0) {
                    put16(game, frame.at(0u), static_cast<u16>(id));
                    put8(game, word(game, word(game, object + 4u) + 0x618u), 0u);
                    call_pointer(game, word(game, word(game, object) + 0x70u), {object, word(game, frame.at(0x14u)), frame.at(0u), 1u, 0u, 0u});
                }
            }
            kind = word(game, record);
        }
        result = 2u;
        if (kind == 2u) {
            const u32 steps = func_088D6218(game, word(game, frame.at(0x14u)), 0u);
            const float step = func_088FB0C8(game, word(game, probe), static_cast<float>(static_cast<s32>(steps)));
            const u32 hit = func_088FB144(game, word(game, probe), step, second, first); result = hit;
            if (static_cast<s32>(hit) > 0) {
                put16(game, frame.at(0u), static_cast<u16>(id));
                const u32 flags = word(game, entry + 0x184u);
                const u32 found = func_088DB2C8(game, word(game, object + 4u), id);
                func_0888C228(game, object, entry, flags, found);
                if (found != 0u) {
                    result = func_0888D088(game, object, word(game, frame.at(0x14u)), id, flags, 1u);
                } else {
                    result = call_pointer(game, word(game, word(game, object) + 0x6Cu), {object, word(game, frame.at(0x14u)), frame.at(0u), 1u, 0u, 1u}).v0;
                }
            }
        }
    }
    return result;
}

GT_FUNCTION(0x0888E7FCu, func_0888E7FC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1C48u);
    return 0x08CC1C48u;
}

// func_0880BEE8 with other constants:
GT_FUNCTION(0x0888E80Cu, func_0888E80C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC1C48u);
    return 0x08CC1C48u;
}

// func_0889DD94 with other constants:
GT_FUNCTION(0x0888EB6Cu, func_0888EB6C, Word, (Game &game, u32 a0)) {
    return func_0888FC14(game, a0 + 0x8u);
}

GT_FUNCTION(0x0888EB74u, func_0888EB74, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 464u);
}

GT_FUNCTION(0x0888EB80u, func_0888EB80, Void, (Game &game, u32 self)) {
    func_0888EA68(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x0888EB88u, func_0888EB88, Word, (Game &game, u32 self)) {
    return func_0888EB6C(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x0888EB90u, func_0888EB90, Word, (Game &game, u32 self)) {
    return word(game, word(game, self));
}

GT_FUNCTION(0x0888EB9Cu, func_0888EB9C, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(8);
}

GT_FUNCTION(0x0888EBA8u, func_0888EBA8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 inner = word(game, a0);
    return word(game, inner + 0x184u) + a1 * 32u;
}

GT_FUNCTION(0x0888EBBCu, func_0888EBBC, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(392);
}

GT_FUNCTION(0x0888EBC8u, func_0888EBC8, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(400);
}

GT_FUNCTION(0x0888EBD4u, func_0888EBD4, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(408);
}

GT_FUNCTION(0x0888EBE0u, func_0888EBE0, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0u);
    const u32 next_a1 = (a1 << 2) + answer;
    return word(game, next_a1 + 0x1A0u);
}

// 0x0888EC10 (a0 = a pair of output words): allocates and initialises a 0x1D8-byte object (output word 0), and hands out
// the shared singleton at 0x08D75E90, built once behind the guard byte at 0x08D75E88 (output word 1). v0 is 0x08D70000 when the
// singleton already exists, else the guard's last call.
GT_FUNCTION(0x0888EC10u, func_0888EC10, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x1D8u));
    func_088D65DC(game, object + 0x188u);
    func_08894444(game, object + 0x190u);
    func_08893F7C(game, object + 0x198u);
    put(game, object, 0u);
    gt_libc_memset(game, object + 8u, 0u, 0x178u);
    put(game, object + 0x180u, 0u);
    put(game, object + 0x184u, 0u);
    for (u32 index = 0u; index != 4u; ++index) put(game, object + 0x1A0u + index * 4u, 0u);
    for (u32 row = 0u; row != 4u; ++row) {
        for (u32 column = 0u; column != 2u; ++column) put(game, object + 0x1B0u + row * 8u + column * 4u, 0u);
    }
    put(game, object + 0x1D0u, 0xFFFFFFFFu);
    put8(game, object + 0x1D4u, 0u);
    put(game, out, object);
    constexpr u32 kGuard = 0x08D75E88u;
    constexpr u32 kSingleton = 0x08D75E90u;
    const bool build = u8_at(game, kGuard) == 0u && static_cast<u32>(func_08B6441C(game, kGuard)) != 0u;
    if (build) {
        put(game, kSingleton, 0x08CC1D18u);
        func_08B64494(game, kGuard);
    }
    put(game, out + 4u, kSingleton);
}

// func_0888F374(holder) -> func_0888EE48(holder->+0).
GT_FUNCTION(0x0888F374u, func_0888F374, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    return func_0888EE48(game, word(game, a0), a1, a2);
}

// func_0888F3CC with other constants:
GT_FUNCTION(0x0888F3C0u, func_0888F3C0, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

GT_FUNCTION(0x0888F3CCu, func_0888F3CC, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

GT_FUNCTION(0x0888F3D8u, func_0888F3D8, Void, (Game &)) {
}

GT_FUNCTION(0x0888F3E0u, func_0888F3E0, Void, (Game &)) {
}

// 0x0888F3E8: a size computed from a series of getters. In the original each result is moved into its register in the delay
// slot of the *next* call, so the names below follow the call order (`result_n` is the n-th call's result).
GT_FUNCTION(0x0888F3E8u, func_0888F3E8, Word, (Game &game, u32, u32 argument_1, u32 argument_2, u32 argument_3)) {
    Frame frame(game, 0x40u);
    const u32 result_0 = func_088DA160(game, argument_1);
    const u32 result_1 = func_088DAAA4(game, argument_1);
    const u32 result_2 = func_088D4800(game);
    const u32 result_3 = func_0888F390(game);
    const u32 result_4 = func_08894020(game);
    const u32 result_5 = func_08893DBC(game, argument_2);
    const u32 result_6 = func_088A1978(game);
    const u32 result_7 = func_088A6C78(game);
    const u32 result_8 = func_088A1954(game);
    const u32 result_9 = func_088D06A4(game);
    const u32 result_10 = func_08898874(game);
    const u32 result_11 = func_088975C8(game);
    const u32 result_12 = func_08898230(game);
    const u32 linear = (((result_0 + argument_3) << 1) + result_1) << 4;
    const u32 base = linear + (result_2 + result_3) + result_4 + result_5 + result_6;
    const u32 scaled = base + result_0 * (result_9 + (result_7 + result_8)) + result_10;
    return (scaled + result_1 * (result_11 + result_12) + 0x1A7u) & ~0xFu;
}

GT_FUNCTION(0x0888F530u, func_0888F530, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

GT_FUNCTION(0x0888F53Cu, func_0888F53C, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 4u, first);
    put(game, self, second);
}

GT_FUNCTION(0x0888F548u, func_0888F548, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x0888F550u, func_0888F550, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x0888FC14u, func_0888FC14, Word, (Game &game, u32 a0)) {
    return (__builtin_bswap32(word(game, a0 + 8u)) ^ 0x64u) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x0888FDE4u, func_0888FDE4, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    {
      Frame frame(game, 0x10u);
      {
          const u32 result = func_0888F550(game, a0);
          answer = result;
      }
  }
    return __builtin_bswap32(word(game, answer + 0xD8u));
}

GT_FUNCTION(0x0888FE08u, func_0888FE08, Word, (Game &game, u32 self, u32 out)) {
    const u32 aligned = (__builtin_bswap32(word(game, self + 0xCu)) + 0xFu) & ~0xFu;
    put(game, out, __builtin_bswap32(word(game, self)) - aligned);
    const u32 next = word(game, self + 8u);
    put(game, self, __builtin_bswap32(aligned));
    return aligned + __builtin_bswap32(next);
}

GT_FUNCTION(0x0888FE40u, func_0888FE40, Word, (Game &game, u32 self, u32 out)) {
    const u32 aligned = (__builtin_bswap32(word(game, self + 0xCu)) + 0xFu) & ~0xFu;
    put(game, out, __builtin_bswap32(word(game, self)) - aligned);
    const u32 next = word(game, self + 8u);
    put(game, self, __builtin_bswap32(aligned));
    return aligned + __builtin_bswap32(next);
}

// a0 = self, a1 = key: 0x0888F550 gives the header in v0 (its +0xD8 count and +0xDC table are big-endian words); the entry at
// table + key*32 is tested first when key < count, else the table is scanned in order for a big-endian word equal to key. v0 = the entry
// found (its address) or 0.
GT_FUNCTION(0x0888FEF0u, func_0888FEF0, Word, (Game &game, u32 a0, u32 key)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 result = func_0888F550(game, a0);
        answer = result;
    }
    const u32 header = answer;
    const u32 count = __builtin_bswap32(word(game, header + 0xD8u));
    const u32 table = __builtin_bswap32(word(game, header + 0xDCu));
    if (static_cast<s32>(key) < static_cast<s32>(count)) {
        const u32 entry = table + (key << 5);
        if (key == __builtin_bswap32(word(game, entry))) {
            return entry;
        }
    }
    u32 result = 0u;
    u32 cursor = table;
    u32 visited = 0u;
    while (static_cast<s32>(visited) < static_cast<s32>(count)) {
        const u32 current = cursor;
        ++visited;
        cursor += 0x20u;
        if (key == __builtin_bswap32(word(game, current))) {
            result = current;
            break;
        }
    }
    return result;
}

} // namespace gt::game
