// Functions from 088DC000 on, in address order.
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Stores the 8-byte record a1, with its first byte set to 1, in slot slot_index and clears that byte again.
GT_FUNCTION(0x088DC128u, func_088DC128, Word, (Game &game, u32 slot_index, Ptr<u8> record, Ptr<Object_088DC128_2> owner)) {
    const u32 offset = slot_index * 8u;
    u32 bytes[8];
    for (u32 i = 0u; i < 8u; ++i) bytes[i] = record[i];
    bytes[0] = 1u;
    GT_FRAME(0x10u);
    const Ptr<u8> slot = address_of(owner->f598[offset]);
    for (u32 i = 0u; i < 8u; ++i) slot[i] = static_cast<u8>(bytes[i]);
    const Ptr<u8> table = owner->f598;
    table[offset] = 0u;
    return table;
}

// 0x088DC1B8 (a0 = this, a1 = a byte value): stores the value at this + 0x30 (unchanged when it is the same) and its low
// byte at this->0x130 + 1; when this->0x640 holds something, 0x088E649C(that, the byte at this + 0x30) finishes. v0 = the
// pointer at this + 0x130 on both paths.
GT_FUNCTION(0x088DC1B8u, func_088DC1B8, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_08898FF8> value)) {
    const Ptr<Object_08898FF8> current = word(game, self + 0x30u);
    if (current != value) put(game, self + 0x30u, value);
    const Ptr<Object_088DC180> status = word(game, self + 0x130u);
    status->f0[0u].f1 = value;
    const Ptr<Object_088DE24C_2> pending = self->f5E8.f28.f2C.f4;
    if (pending != 0u) func_088E649C(game, pending, u8_at(game, self + 0x30u));
}

// 0x088DC48C (a0 = a scene/race object): refreshes the object and its two entities, then notifies the
// members at +0x148 (slot 0x68 with the entity, a0[0x18] and the second entity), +0x14C (slot 0x14) and
// +0x5CC (slot 0xC), the effect at +0x154 (func_088F4A84), runs func_088DC1B8(self), func_088D1E14 /
// func_088D1E80 on a0[0x618], and lets +0x5C8 (slot 0x34) and +0x594 (func_088E7688) see the entities.
// With a0[0x640] set, func_088E5C88 opens it and every func_088D9F80(self) record i (func_088E4C08(writer, i))
// is filled: index at +0, 0xFFFF at +2, zero at +4, the block value 0x481907FF (or 0) at +8, +0x10..+0x4C
// and 0x00 at +0x50..+0x6E (16 halfwords), and a0[0x80] / a0[0x84] at +0x78 / +0x7C; without it, the
// halfword at +4 of a0[0x130] is copied to its +0xA. Then the object's flags are cleared (+0x1E = 1,
// +0xB0 = 0, +0x38..+0x44 of a0[0x130] = 0, +0xF of it = 0) and func_088D78D8(self, 1) runs, followed by
// a0[0x5BE] = 0. v0 is that last call's result.
GT_FUNCTION(0x088DC48Cu, func_088DC48C, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x20u);
    const u32 entity = func_088FE518(game, word(game, self + 0x14u));
    const u32 second = func_088D5EAC(game, self + 4u);
    if (self->f5D4 != 0u) {
        if (self->f5D0 != 0u) {
            func_088F9F00(game, self->f5D4);
            func_08B043D8(game, self->f5D0);
            self->f5DC = entity;  // both stores sit before the first 0x08B03A1C call (one in its delay slot)
            self->f5E4 = entity;
            func_08B03A1C(game, self->f5D0, self + 0x5D8u);
            func_08B03A1C(game, self->f5D0, self + 0x5E0u);
            func_08B03A2C(game, self->f5D0, 1u);
        }
    }
    {
        const Ptr<Object_08891080_2> member = word(game, self + 0x148u);
        call_pointer(game, member->f0->f68, {member, entity, second});
    }
    if (word(game, self + 0x14Cu) != 0u) {
        const Ptr<Object_08865F04_2> member = word(game, self + 0x14Cu);
        call_pointer(game, member->f0->f14.f0, {member, entity, word(game, self + 0x18u), second});
    }
    if (self->f5CC != 0u) {
        const Ptr<Object_088DB5CC_1> member = self->f5CC;
        call_pointer(game, member->f0->fC, {member, entity, word(game, self + 0x18u), second});
    }
    if (word(game, self + 0x154u) != 0u) {
        func_088F4A84(game, word(game, self + 0x154u), second);
    }
    // a1 = 3 on both paths of the +0x154 test (the delay slot sets it), and stays until the 0x5C8 block.
    func_088DC1B8(game, self, 3u);
    func_088D1E14(game, pointer_cast<Object_088D1858_2>(self->f5E8.f28.f8));
    func_088D1E80(game, pointer_cast<Object_088D1858_2>(self->f5E8.f28.f8));
    if (self->f5C8 != 0u) {
        const Ptr<Object_0888E77C_2> holder = self->f5C8;
        const u32 target = holder->f0->f34;
        const u32 first_answer = func_088FE6A0(game, word(game, self + 0x14u));
        const u32 argument_value = func_088FE3A4(game, word(game, self + 0x14u));
        // jalr s1 with a0 = s3 (holder), a1 = s0 (the 0x088FE6A0 answer) and a2 = the 0x088FE3A4 answer.
        call_pointer(game, target, {holder, first_answer, argument_value});
    }
    if (self->f594 != 0u) {
        const Ptr<Object_088DC48C_holder> holder = self->f594;
        const u32 argument_value = func_088FE6A0(game, word(game, self + 0x14u));
        func_088E7688(game);
    }
    if (self->f5E8.f28.f2C.f4 != 0u) {
        func_088E5C88(game, self->f5E8.f28.f2C.f4, self->f5BE);
        for (u32 i = 0u; signed_of(i) < signed_of(func_088D9F80(game, self)); ++i) {
            const Ptr<Object_088E5C88_entry> record = func_088E4C08(game, self->f5E8.f28.f2C.f4, i);
            const u32 value = u8_at(game, self + 0x27u) != 0u ? 0u : 0x48190000u | 0x7FFu;  // a2
            put(game, record + 8u, 0u);
            record->f0 = i;
            put16(game, record + 2u, 0xFFFFFFFFu);
            put8(game, record + 4u, 0u);
            put16(game, record + 0xCu, 0u);
            put16(game, record + 0xEu, 0u);
            put(game, record + 8u, value);
            put(game, record + 0x78u, self->f80);
            put(game, record + 0x7Cu, self->f84);
            for (u32 k = 0u; k < 16u; ++k) {
                // the byte at +0x27 is read again for every word
                put(game, record + 0x10u + 4u * k, u8_at(game, self + 0x27u) != 0u ? 0u : 0x48190000u | 0x7FFu);
                put16(game, record + 0x50u + 2u * k, 0u);
            }
        }
    } else {
        const Ptr<Object_088DC180> target = word(game, self + 0x130u);
        target->f0[0u].fA = target->f0[0u].f4;
    }
    const Ptr<Object_088DC180> target = word(game, self + 0x130u);
    put8(game, target + 0xFu, 0u);
    target->f38 = 0u;
    target->f3C = 0u;
    target->f40 = 0u;
    target->f44 = 0u;
    put8(game, self + 0x1Eu, 1u);
    self->fB0 = 0u;
    func_088D78D8(game, self, 1u);
    self->f5BE = 0u;
}

// func_088DC7C0(this, n): for n < 2: the bits 1, 0, ... of the byte +0xE of the object +0x130 cleared while the bit
// index stays at or above n.
GT_FUNCTION(0x088DC7C0u, func_088DC7C0, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 lowest_bit)) {
    const auto limit = static_cast<s32>(lowest_bit);
    if (limit >= 2) return;
    s32 bit = 1;
    do {
        const Ptr<Object_088DC180> object = word(game, self + 304u);
        const u32 value = u8_at(game, object + 14u);
        put8(game, object + 14u, value & ~(1u << (static_cast<u32>(bit) & 31u)));
        --bit;
    } while (!(bit < limit));
}

GT_FUNCTION(0x088DC850u, func_088DC850, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 kind, u32 sixth, u32 first, u32 second, Ptr<u32> pointer)) {
    return func_088DC804(game, self, kind, sixth, first, second, pointer);
}

// func_088DC858(this, i) -> slot i's word at +0x1C, or 0 out of range.
GT_FUNCTION(0x088DC858u, func_088DC858, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    const auto i = static_cast<s32>(slot_index);
    u32 value = 0u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        if (i < static_cast<s32>(func_088D9F80(game, self)))
            value = self->fC0->f0[i].f1C;
    }
    return value;
}

GT_FUNCTION(0x088DC8C0u, func_088DC8C0, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 id)) {
    const Ptr<Object_088E7E94> record = address_of(self->fC0->f0[id]);
    u32 result = 1u;
    if (record->f1C != 0u && (record->f2E4 == 0u || self->f5BC == 0u)) result = 0u;
    return result;
}

// func_088DC90C(this, i) -> slot i's type (+4), or 3 when i is out of range.
GT_FUNCTION(0x088DC90Cu, func_088DC90C, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    u32 type = 3u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        if (i < static_cast<s32>(func_088D9F80(game, self)))
            type = self->fC0->f0[i].f4;
    }
    return type;
}

// func_088DCD28 / func_088DCD90(this, i) -> slot[i]'s word at +0xC, 0 when i is out of range (two copies).
GT_FUNCTION(0x088DCD28u, func_088DCD28, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    const auto i = static_cast<s32>(slot_index);
    u32 value = 0u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (i < count) value = self->fC0->f0[i].fC;
    }
    return value;
}

GT_FUNCTION(0x088DCD90u, func_088DCD90, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    const auto i = static_cast<s32>(slot_index);
    u32 value = 0u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (i < count) value = self->fC0->f0[i].fC;
    }
    return value;
}

// func_088DCDF8(this, x) -> how many live slots (760 bytes at +0xC0, state 1) hold an object whose virtual
// +0x4C returns x.
GT_FUNCTION(0x088DCDF8u, func_088DCDF8, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 x)) {
    GT_FRAME(0x20u);
    u32 count = 0u;
    u32 offset = 0u;
    for (s32 i = 0; i < static_cast<s32>(func_088D9F80(game, self)); ++i, offset += 760u) {
        const Ptr<Object_088DCDF8_slot> slot = self->fC0 + offset;
        if (slot->f4 != 1u) continue;
        const Ptr<Object_088DCDF8_object> object = slot->fC;
        if (object == 0u) continue;
        if (call_pointer(game, object->f0->f4C, {object}).v0 == x) ++count;
    }
    return count;
}

// func_088DCEAC(this, i) -> virtual +0x4C of slot i's object (760-byte slots at +0xC0), 0 without one.
GT_FUNCTION(0x088DCEACu, func_088DCEAC, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 id)) {
    const Ptr<Object_088DCEAC_object> object = pointer_cast<Object_088DCEAC_object>(self->fC0->f0[id].fC);
    if (object != 0u) return call_pointer(game, object->f0->f4C, {object}).v0;
    return 0u;
}

// func_088DD0E4(this, i) -> whether slot i's word at +0x1FC is below -1 (when there is any slot;
// i isn't range-checked).
GT_FUNCTION(0x088DD0E4u, func_088DD0E4, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 i)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (func_088D9F80(game, self) != 0u)
        result = static_cast<s32>(self->fC0->f0[i].f1FC) < -1 ? 1u : 0u;
    return result;
}

// func_088DD714(self, index, value): nothing when self->+0x5B0 is set, func_088DC90C(self, index, value) is not 1, or the
// byte self->+0x22 is set. Otherwise, when func_088E85E8 accepts the index-th 0x2F8-byte record of self->+0xC0,
// self->+0x148's virtual slot 0x38 runs with index; then a tail jump to func_088DD144(self, index, value, 1, 1).
GT_FUNCTION(0x088DD714u, func_088DD714, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index, u32 value)) {
    const u32 answer = self->f5B0;
    if (answer != 0u) return;
    GT_FRAME(0x10u);
    if (func_088DC90C(game, self, index) != 1u) return;
    const u32 answer_2 = u8_at(game, self + 0x22u);
    if (answer_2 != 0u) return;
    if (func_088E85E8(game, address_of(self->fC0->f0[index])) != 0u) {
        const Ptr<Object_08891080_2> object = word(game, self + 0x148u);
        call_virtual(game, object, 0x38u, {object, index});
    }
    frame.close();
    func_088DD144(game, self, index, value, 1u, 1u);
}

// Scans the 0x2F8-byte entries of the table *(self + 0xC0), reading each entry's slot +0x2E4, for the one whose byte +2 equals
// the byte at *(self + 0x130), counting down a1 matches before taking one: v0 is that entry's index, or -1 when the handle at
// self + 0x640 is absent or nothing matched.
GT_FUNCTION(0x088DD984u, func_088DD984, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 remaining)) {
    u32 index = 0xFFFFFFFFu;
    {
        GT_FRAME(0x10u);
        if (self->f5E8.f28.f2C.f4 != 0u) {
            const u32 count = func_088D9F80(game, self);
            u32 offset = 0u;
            index = 0u;
            bool found = false;
            while (static_cast<s32>(index) < static_cast<s32>(count)) {
                const Ptr<Object_088DD984_entry> entry = word(game, self->fC0 + offset + 0x2E4u);
                offset += 0x2F8u;
                if (entry != 0u && u32(entry->f2) == u8_at(game, word(game, self + 0x130u))) {
                    const bool last = remaining == 0u;
                    remaining -= 1u;
                    if (last) {
                        found = true;
                        break;
                    }
                }
                index += 1u;
            }
            if (!found) index = 0xFFFFFFFFu;
        }
        return index;
    }
}

// Ends a race: clears the race counters and car flags, notifies the world and listeners, records results into the
// session at race+0x640 and clears a 0x400-byte frame block. race is the race object.
GT_FUNCTION(0x088DDB6Cu, func_088DDB6C, Void, (Game &game, Ptr<Object_08865F04_2> race)) {
    GT_FRAME(0x440u);
    GT_LOCAL(u8, local_0, 0u);
    const auto session = [&]() { return u32(race->f5E8.f28.f2C.f4); };
    const auto record_session = [&](Ptr<Object_088DE24C_2> session_value, u32 key, u32 value) {
        (void)key;
        (void)value;
        func_088E4360(game, session_value);
    };
    const auto record = [&](u32 key, u32 value) { record_session(session(), key, value); };
    const Ptr<Object_088DC180> counters = word(game, race + 0x130u);
    counters->f38 = 0u;
    counters->f3C = 0u;
    put(game, word(game, race + 0x130u) + 0x40u, 0u);
    put(game, word(game, race + 0x130u) + 0x44u, 0u);
    func_088D1F60(game);
    if (race->f5E8.f28.f18 != 0u) func_088CF0E0(game, pointer_cast<Object_088CEA34>(race->f5E8.f28.f18));
    if (race->f5E8.f28.f20 != 0u) func_088E77C0(game);
    for (u32 index = 0u; signed_of(index) < signed_of(func_088D9F80(game, race)); ++index) {
        race->f598[index].f0 = 1u;
        const Ptr<Object_088E7E94> car = address_of(race->fC0->f0[index]);
        if (car->f4 != 1u) continue;
        const Ptr<Object_08891080_2> world = word(game, race + 0x148u);
        const u32 player = car->f1C == 1u ? 1u : 0u;
        const u32 method = world->f0->f40;
        const u32 view = func_088F8D58(game, word(game, race + 0x14Cu), index);
        (void)call_pointer(game, method, {world, index, player, view});
    }
    if (session() != 0u) {
        const Ptr<Object_08861CB0_1> rules = address_of(race->f4[0u]);
        func_088E4360(game, session());
        record(7u, u8_at(game, word(game, race + 0x130u) + 0xFu));
        const Ptr<Object_088DE24C_2> over_entry_session = session();
        record_session(over_entry_session, 0xDu, RaceParameter_over_entry_max(game, rules));
        const Ptr<Object_088DE24C_2> race_type_session = session();
        record_session(race_type_session, 0x12u, RaceParameter_race_type(game, rules));
        const Ptr<Object_088DE24C_2> collision_session = session();
        record_session(collision_session, 0x14u, RaceParameter_disable_collision(game, rules));
        const Ptr<Object_088DE24C_2> time_session = session();
        record_session(time_session, 0x16u, func_088DA160(game, race));
        const Ptr<Object_088DE24C_2> lap_session = session();
        record_session(lap_session, 0xCu, func_088DA168(game, race));
        const Ptr<Object_088DE24C_2> best_session = session();
        record_session(best_session, 0x13u, func_088DA170(game, race, 0u));
        const u64 total = func_088E43A8(game, session(), 0u);
        const u64 used = func_088E6D90(game, session(), 0xFFFFFFFFu);
        const u32 low = static_cast<u32>(total) - static_cast<u32>(used);
        record(0x19u, low);
        const u32 cars = func_088D9F80(game, race);
        for (u32 index = 0u; signed_of(index) < signed_of(cars); ++index) {
            if (func_088DC858(game, race, index) != 0u) continue;
            const Ptr<Object_088E7E94> car = address_of(race->fC0->f0[index]);
            const Ptr<Object_088DE24C_2> car_session = session();
            record_session(car_session, 0xEu, func_088DA1C8(game, race, index));
            const Ptr<Object_088DE24C_2> position_session = session();
            record_session(position_session, 0xFu, func_088D636C(game, rules, index));
            record(0x10u, index);
            const Ptr<Object_088DE24C_2> slot0_session = session();
            record_session(slot0_session, 0x27u, func_088E82E4(game, car, 0xFFFFFFFFu));
            const Ptr<Object_088DE24C_2> slot1_session = session();
            record_session(slot1_session, 0x28u, func_088E82E4(game, car, 0u));
            const Ptr<Object_088DE24C_2> slot2_session = session();
            record_session(slot2_session, 0x29u, func_088E82E4(game, car, 1u));
            const Ptr<Object_088DE24C_2> slot3_session = session();
            record_session(slot3_session, 0x2Au, func_088E82E4(game, car, 2u));
            break;
        }
        const u32 chosen = func_088DD984(game, race, 0u);
        if (signed_of(chosen) >= 0) {
            const Ptr<Object_088DDA18_entry> entry = race->f5E8.f28.f2C.f8.f0 + chosen * 0xD0u;
            static constexpr u32 kKeys[] = {0x1Au, 0x1Bu, 0x1Cu, 0x1Du, 0x1Eu, 0x1Fu, 0x21u, 0x22u, 0x23u, 0x24u, 0x25u, 0x26u};
            for (u32 index = 0u; index < 12u; ++index) record(kKeys[index], entry->f0[index]);
            record(0x20u, chosen);
            const Ptr<Object_08891080_2> world = word(game, race + 0x148u);
            if (call_virtual(game, world, 0x7Cu, {world, chosen, entry}).v0 != 0u) {
                record(0x2Fu, truncated_word(psp_mul(entry->f34, float_of(0x447A0000u))));
                const u32 entries = func_088E444C(game, session());
                if (signed_of(entries) > 0) {
                    const s32 laps = quotient(signed_of(entry->f38), signed_of(entries + 0xCu));
                    float first = 0.0f;
                    float second = 0.0f;
                    if (laps != 0) {
                        const float count = static_cast<float>(laps);
                        const s32 extra = signed_of(entry->f40);
                        const float scale = float_of(0x461C4000u);
                        const s32 covered = signed_of(entry->f3C);
                        const s32 difference =
                            static_cast<s32>(static_cast<u32>(laps) - static_cast<u32>(covered) + static_cast<u32>(extra));
                        first = psp_mul(static_cast<float>(difference) / count, scale);
                        second = psp_mul(static_cast<float>(extra) / count, scale);
                    }
                    record(0x30u, truncated_word(first));
                    record(0x31u, truncated_word(second));
                }
                func_088E436C(game, session());
            }
        }
        if (race->f5B0 != 0u) record(0x39u, race->f5B0);
        (void)gt_libc_memset(game, &local_0, 0u, 0x400u);
        func_088E4168(game, session(), address_of(local_0), 0x400u);
        if (func_088D9D50(game, race) == 0u) func_088E6E14(game, session(), 6u);
    }
    func_088D776C(game, race, 1u);
    func_088DC1B8(game, race, 3u);
    put8(game, race + 0x1Fu, 0u);
    put8(game, race + 0x23u, 0u);
    race->f5C1 = 1u;
    const Ptr<Object_0888B208> listener = word(game, race + 0x134u);
    if (listener != 0u) (void)call_virtual(game, listener, 0x34u, {listener});
    func_088DC784(game, race, 1u);
    if (race->f5BA != 0u) put8(game, race + 0x22u, 1u);
}

// func_088DE24C(self, wait, value) -> 1 with the lock self + 0xC8 held, or 0. While self->+0x640 is set the caller must
// pass func_088E412C(wait) (0 otherwise), and func_088E4160() runs when it cleared meanwhile. The lock is taken
// (gt_libc_page_heap_heap_lock) when wait, else tried (func_08B3453C; on failure func_088E4160 runs again when needed and the result
// is 0). Taken with +0x640 set again after a clear: released, and retried when wait (0 otherwise). On success the byte
// +0x5B4 records whether +0x640 was set, and +0x640 = value when value is nonzero.
GT_FUNCTION(0x088DE24Cu, func_088DE24C, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 wait_word, Ptr<Object_088DE24C_2> value)) {
    u32 result = 0u;
    const u32 wait = wait_word & 0xFFu;
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->fC8);
    GT_FRAME(0x20u);
    for (;;) {
        bool busy = false;
        if (self->f5E8.f28.f2C.f4 != 0u) {
            if (func_088E412C(game, wait) == 0u) {
                return 0u;
            }
            if (self->f5E8.f28.f2C.f4 != 0u) busy = true;
            else func_088E4160(game);
        }
        if (wait != 0u) {
            gt_libc_page_heap_heap_lock(game, lock);
        } else if ((result = func_08B3453C(game, lock)) == 0u) {
            if (busy) {
                func_088E4160(game);
                return 0u;
            }
            return result;
        }
        if (!busy && self->f5E8.f28.f2C.f4 != 0u) {
            gt_libc_page_heap_heap_unlock(game, lock);
            if (wait != 0u) continue;
            return 0u;
        }
        self->f5B4 = busy ? 1u : 0u;
        if (value != 0u) self->f5E8.f28.f2C.f4 = value;
        return 1u;
    }
}

// 0x088DE348 (a0 = object): 0x088E4AA8(*+0x640) gates a 0x088E59A0; 0x088DA168(object) > 0 returns it. Otherwise the
// vtable slot 0x70 of the object at +0x148 is asked for a value, 0x088E49D0(*+0x640, value), 0x088DE24C(object, 1, 0) and
// 0x088E57CC(*+0x640) run, and the epilogue's sp pop feeds a tail call to 0x088D9BBC(object, 1, 0).
GT_FUNCTION(0x088DE348u, func_088DE348, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    {
        GT_FRAME(0x10u);
        if (func_088E4AA8(game, self->f5E8.f28.f2C.f4) != 0u)
            func_088E59A0(game, self->f5E8.f28.f2C.f4);
        const s32 status = static_cast<s32>(func_088DA168(game, self));
        if (status > 0) {
            return;
        }
        const Ptr<Object_08891080_2> owner = word(game, self + 0x148u);
        const Ptr<Object_0887B1F4_table_v2> vtable = owner->f0;
        const u32 slot = vtable->f70;
        const Ptr<Object_088DE24C_2> object = self->f5E8.f28.f2C.f4;  // read in the jalr's delay slot, before the virtual call
        const u32 value = call_pointer(game, slot, {owner}).v0;
        func_088E49D0(game, object, value);
        const Ptr<Object_088DE24C_2> released = self->f5E8.f28.f2C.f4;
        func_088DE24C(game, self, 1u, 0u);
        func_088E57CC(game, pointer_cast<u32>(released));
    }
    func_088D9BBC(game, self, 1u, 0u);
}

GT_FUNCTION(0x088DE6F8u, func_088DE6F8, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return func_088DE5F4(game, self);
}

// func_088DE700(self, second): func_088DE24C(self, 1, 0), then a tail jump to func_088DCD28(self, second).
GT_FUNCTION(0x088DE700u, func_088DE700, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 second)) {
    GT_FRAME(0x10u);
    func_088DE24C(game, self, 1u, 0u);
    frame.close();
    return func_088DCD28(game, self, second);
}

// func_088DE9CC(this) -> race_parameter::online_on(this + 4) and the byte at +0x5BC and the word at +0x640.
GT_FUNCTION(0x088DE9CCu, func_088DE9CC, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    u32 found;
    {
        GT_FRAME(0x10u);
        found = RaceParameter_online_on(game, self + 0x4u);
    }
    u32 result = 0u;
    if (found != 0u) {
        const u32 answer = self->f5BC;
        if (answer != 0u) {
            const Ptr<Object_088DE24C_2> answer_2 = self->f5E8.f28.f2C.f4;
            if (answer_2 != 0u) result = 1u;
        }
    }
    return result;
}

// 0x088DEA1C (self = a manager, word1/word2/word3 = an event's words): with a callback at +0x118, the event is first tried on the
// manager's pending slot (0x088E5E60 on the object at +0x640, when 0x088DE9CC says so) or placed in a free 760-byte slot of the
// table at +0xC0 (found by 0x088DE5F4, with the previous slot -1/-2/-3 marked and the callback called with the slot and event);
// otherwise the callback is called with -1 and the event block. Returns 1 when handled, else 0.
GT_FUNCTION(0x088DEA1Cu, func_088DEA1C, Word, (Game &game, Ptr<Object_08865F04_2> self, Ptr<u8> word1, u32 word2, Ptr<Object_088DEA1C_3> word3)) {
    GT_FRAME(0x50u);
    const u32 callback = word(game, self + 0x118u);
    auto fill_event = [&](Ptr<Object_08862C90> saved_word, u32 slot) {
        put(game, frame.at(0x4), saved_word);
        put(game, frame.at(0x0), 0u);
        put(game, frame.at(0x8), word1);
        put(game, frame.at(0xC), word2);
        put(game, frame.at(0x14), 0u);
        put(game, frame.at(0x10), slot);
        put8(game, frame.at(0x18), 0u);
    };
    auto fallback = [&](u32 target) -> u32 {
        put(game, frame.at(0x8), word1);
        put(game, frame.at(0x4), self->fC8.f28.f2C.f8.f0);
        put(game, frame.at(0xC), word2);
        put(game, frame.at(0x10), 0xFFFFFFFFu);
        put(game, frame.at(0x0), 0u);
        put(game, frame.at(0x14), 0u);
        put8(game, frame.at(0x18), 0u);
        call_pointer(game, target, {0xFFFFFFFFu, frame.at(0x0)});
        return 0u;
    };
    if (callback == 0u) return 0u;
    if (func_088DA4C8(game, self, 0u) == 0u) return fallback(callback);
    const u32 limit = func_088D9F80(game, self);
    const u32 current = func_088DA168(game, self);
    if (!(static_cast<s32>(current) < static_cast<s32>(limit))) return fallback(callback);
    const Ptr<Object_08861CB0_1> inner = address_of(self->f4[0u]);
    if (func_088DE9CC(game, self) != 0u) {
        if (func_088E5E60(game, self->f5E8.f28.f2C.f4, word1, word2, word3) != 0u) return 1u;
        return fallback(word(game, self + 0x118u));
    }
    if (RaceParameter_online_on(game, inner) != 0u) return fallback(word(game, self + 0x118u));
    const u32 slot = func_088DE5F4(game, self);
    if (slot == 0xFFFFFFFFu) return fallback(word(game, self + 0x118u));
    u32 previous = 0xFFFFFFFFu;
    if (RaceParameter_with_ghost(game, inner) != 0u && slot == 0u) previous = func_088DE5F4(game, self);
    const u32 offset = slot * 760u;
    const Ptr<Object_088D9B9C_table> table = self->fC0;
    fill_event(self->fC8.f28.f2C.f8.f0, previous);
    func_088E7E94(game, table + offset, word1, word2);
    const Ptr<Object_088DEA1C_entry> entry = self->fC0 + offset;
    entry->f13 = 0u;
    entry->f1FC = previous;
    if (word3 != 0u) func_088E8A24(game, self->fC0 + offset, word3->f10);
    if (previous != 0xFFFFFFFFu) {
        const Ptr<Object_088E7E94> other = address_of(self->fC0->f0[previous]);
        other->f1FC = 0xFFFFFFFEu;
        other->f13 = 0u;
    }
    u32 target;
    if (RaceParameter_with_ghost(game, inner) == 0u) {
        target = word(game, self + 0x118u);
    } else if (slot != 2u) {
        target = word(game, self + 0x118u);
    } else {
        const Ptr<Object_088DEA1C_mark> mark = self->fC0 + offset;
        mark->f1FC = 0xFFFFFFFDu;
        mark->f13 = 0u;
        target = word(game, self + 0x118u);
    }
    call_pointer(game, target, {slot, frame.at(0x0)});
    return 1u;
}

// 0x088DECFC (a0 = self, a1 = a, a2 = count (signed), a3 = mode, f12 = scale): 0x088DA588(self, a1, a2, a3) makes an
// object; if one comes back its +0x10 takes the count and its handler (self+0x134), when non-zero, runs its virtual
// +0x90 with (handler, a1, a2, count, mode) and the scale * 100 truncated as the third word. With a positive count the
// table at word(self+0xC0) + 760 * a1 gets 0x088E8A0C(entry, 0 below mode 3, 1 below 5, 2 at 5).
GT_FUNCTION(0x088DECFCu, func_088DECFC, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 count_bits, u32 mode, float scale)) {
    GT_FRAME(0x30u);
    const Ptr<Object_088DECFC_object> object = func_088DA588(game, self, first);
    if (object != 0u) {
        const u32 scaled = truncated_word(hot::psp_mul(scale, 1000.0f));
        object->f10 = count_bits;
        const Ptr<Object_0888B208> handler = word(game, self + 0x134u);
        if (handler != 0u) {
            call_pointer(game, handler->f0->f90, {handler, first, count_bits, scaled, mode});
        }
    }
    if (static_cast<s32>(count_bits) > 0) {
        u32 selection = 0u;
        if (static_cast<s32>(mode) >= 3) selection = static_cast<s32>(mode) < 5 ? 1u : (mode == 5u ? 2u : 0u);
        const Ptr<Object_088E7E94> entry = address_of(self->fC0->f0[first]);
        func_088E8A0C(game, entry, selection);
    }
    return 1u;
}

// Steps every 0x2F8-byte slot of the object: accepted slots advance by their state (+0x2C8: 1 starts, 3 and others step),
// rejected ones may get an answer recorded while the object is online. Ends in 0x088DD8E0(object).
// The a1 given to 0x088E88C4 and 0x088D9C24 is never set here: it is what the register holds at that call.
GT_FUNCTION(0x088DEF1Cu, func_088DEF1C, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x30u);
    const bool waiting = RaceParameter_online_on(game, object + 4u) != 0u && object->f5BC == 0u;
    for (s32 index = 0; index < signed_of(func_088D9F80(game, object)); ++index) {
        const u32 number = static_cast<u32>(index);
        const Ptr<Object_088E7E94> slot = address_of(object->fC0->f0[number]);
        const u32 field_90 = object->f90;
        const u32 field_94 = object->f94;
        const bool unused = slot->f1C < 1u;
        if (func_088E88C4(game, slot, later_argument(game, 1u), field_90, field_94) != 0u) {
            const u32 state = slot->f2C8;
            if (state == 1u) {
                if (func_088DE24C(game, object, 0u, 0u) == 0u) continue;
                const Ptr<Object_088DB5CC_1> listener = object->f5CC;
                if (listener != 0u) call_virtual(game, listener, 0x18u, {listener, number});
                const bool accepted = func_088E85E8(game, slot) != 0u;
                Ptr<Object_08891080_2> handler = word(game, object + 0x148u);
                if (accepted) {
                    call_virtual(game, handler, 0x38u, {handler, number});
                    handler = word(game, object + 0x148u);
                }
                call_virtual(game, handler, 0x28u, {handler, number});
                const Ptr<Object_08865F04_2> observer = word(game, object + 0x14Cu);
                call_virtual(game, observer, 0xCu, {observer, number});
                func_088E82AC(game, slot);
                func_088D9BBC(game, object, 0u, 0u);
            } else if (state == 3u) {
                if (func_088DEDE0(game, object, number, unused ? 1u : 0u) == 0u) continue;
            } else {
                if (func_088DE3F0(game, object, number) == 0u) continue;
            }
            slot->f2D0 = 0u;
            slot->f2D4 = 0u;
            slot->f2B4 = 1u;
        } else if (waiting && func_088D9E58(game, object) == 0u && slot->f4 != 3u) {
            gt_libc_page_heap_heap_lock(game, object + 0xC8u);
            if (slot->f2B4 != 0u) {
                slot->f2C8 = 3u;
                const u64 answer =
                    func_088D9C24(game, object, later_argument(game, 1u), object->f90, object->f94);
                slot->f2D0 = static_cast<u32>(answer);
                slot->f2D4 = static_cast<u32>(answer >> 32);
                slot->f2B4 = 0u;
            }
            gt_libc_page_heap_heap_unlock(game, object + 0xC8u);
        }
    }
    frame.close();
    low_word_before(game, 0u);  // the failed `index < count` test
    func_088DD8E0(game, object);
}

GT_FUNCTION(0x088DF13Cu, func_088DF13C, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    return (self->fC0 + slot_index * 0x2F8u) + 0x30u;
}

// func_088DF160(owner, i) -> the word at +0x78 of slot i's body.
GT_FUNCTION(0x088DF160u, func_088DF160, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    GT_FRAME(0x10u);
    return Ptr<Object_088DF160_given_v2>(func_088DF13C(game, self, slot_index))->f78;
}

// 0x088DF180: index = 0; loop: count = 0x088D9F80(this); if !(index < count) return 0x481907FF; if 0x088DB2C8(this) == 0 then
// index++ and repeat; else e = 0x088DF13C(this, index); return word(e + 0x7C).
GT_FUNCTION(0x088DF180u, func_088DF180, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 index = 0u;
    for (;;) {
        const u32 count = func_088D9F80(game, self);
        if (!(static_cast<s32>(index) < static_cast<s32>(count))) {
            return 0x481907FFu;
        }
        if (func_088DB2C8(game, self, index) == 0u) {
            index += 1u;
            continue;
        }
        const Ptr<Object_088DF180_entry> entry = func_088DF13C(game, self, index);
        return entry->f7C;
    }
}

// func_088DF324(this, a, flag) -> the word at +0x230 of +0x618 when race_parameter::race_type(this + 4) is 1 and flag
// isn't 1, else the word at +0x7C of func_088DF13C(this, a).
GT_FUNCTION(0x088DF324u, func_088DF324, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 a, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    const u32 state = RaceParameter_race_type(game, self + 0x4u);
    if (state == 1u && flag != 1u) return word(game, self->f5E8.f28.f8 + 0x230u);
    else return Ptr<Object_088DF324_given_v2>(func_088DF13C(game, self, a))->f7C;
}

// 0x08B30284 (a0 = object, a1 = a 0x48-byte configuration block): under the object's +0x8FC lock, brings the object's stream
// up to date and loads one 0x44-described resource. The two byte counters at +0x4 / +0xC gate an early return; the type at
// config+0 selects one of three per-type tables (1 -> 0x08B315F4, 2 -> 0x08B30DA0, 0 -> 0x08B30F78), 08C7AEA8 opens it with
// the config's words, the 0x64 field sizes a 1000-byte-per-unit buffer past a 64-bit base from 08B2E05C, and 08C7AE98 writes
// config's +0x28 / +0x30 / +0x38 / +0x3C block. Returns 1 when 08B2F550 accepted config+0x8, else 0. The a0 that the two Sony
// import thunks (+0x08B2E05C, +0x08B2E0B0) see is whatever 08C7AEA8 leaves behind, as in the original.
// 0x08B30284 (a0 = object, a1 = a 0x48-byte configuration block): under the object's +0x8FC lock, brings the object's stream
// up to date and loads one 0x44-described resource. The two byte counters at +0x4 / +0xC gate an early return; the type at
// config+0 selects one of three per-type tables (1 -> 0x08B315F4, 2 -> 0x08B30DA0, 0 -> 0x08B30F78), 08C7AEA8 opens it with
// the config's words, the 0x64 field sizes a 1000-byte-per-unit buffer past a 64-bit base from 08B2E05C, and 08C7AE98 writes
// config's +0x28 / +0x30 / +0x38 / +0x3C block. Returns 1 when 08B2F550 accepted config+0x8, else 0. The a0 that the two Sony
// import thunks (+0x08B2E05C, +0x08B2E0B0) see is whatever 08C7AEA8 leaves behind, as in the original.
// 0x088DF790 (a0 = object): resets the object's state — clears the byte and word flags, calls 088D5DF8(self+4) and stores its
// result at +0x59C, fills the 4-entry table at +0x77C (+0x20 each) and +0x780 (+0 each) with -1, calls 088DC1B8(self, 3), then
// per entry of 088D9F80(self): 088E8184 and 088E8CC0 on *(self+0xC0)+0x2F8*i, clears +0x2D0/+0x2D4 and stamps the index. Finally
// 088F89AC(*(self+0x14C)) when set, 088D9BBC(self, 0, 0), and a memset of *(self+0x644) with 0x340 zeros as a tail call.
GT_FUNCTION(0x088DF790u, func_088DF790, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_08861CB0_1> sub = address_of(self->f4[0u]);
    GT_FRAME(0x30u);

    self->f5BD = 0u;
    self->fC4 = 0u;
    self->f5BE = 0u;
    self->f5BF = 0u;
    self->f5C4 = 0u;  // the call's delay slot: stored before 088D5DF8 runs
    const u32 created = RaceParameter_over_entry_max(game, sub);
    self->f59C = created;
    self->fA8 = 0u;
    self->fAC = 0u;
    self->fA4 = 0u;
    self->fA0 = 0x1Eu;
    put8(game, self + 0x27u, 1u);
    self->f5A0 = 0u;
    self->f5C0 = 0u;
    self->f5A4 = 0u;
    self->f5A8 = 0u;
    self->f5AC = 0u;
    put8(game, self + 0x1Cu, 0u);
    put8(game, self + 0x1Du, 0u);
    put8(game, self + 0x22u, 0u);
    put8(game, self + 0x23u, 0u);
    self->f98 = 0u;
    self->f5C1 = 0u;
    self->f5BA = 0u;
    put(game, self + 0x144u, 0u);
    put8(game, self + 0x1Fu, 0u);
    self->f5B9 = 0u;
    self->f5B6 = 0u;
    self->f5BB = 0u;
    self->f5B0 = 0u;
    put8(game, self + 0x24u, 1u);
    put8(game, self + 0x25u, 1u);
    put8(game, self + 0x28u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        put(game, word(game, self + 0x77Cu) + index * 0x38u + 0x20u, 0xFFFFFFFFu);
        put(game, word(game, self + 0x780u) + index * 8u, 0xFFFFFFFFu);
    }
    func_088DC1B8(game, self, 3u);

    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    put8(game, self + 0x44u, 0u);
    put8(game, self + 0x45u, 0u);
    put8(game, self + 0x50u, 0u);
    func_088D1F30(game, pointer_cast<Object_088D1858_2>(self->f5E8.f28.f8));

    Ptr<Object_088DC180> table = word(game, self + 0x130u);
    table->f2C = 0u;
    table->f28 = 0u;
    table = word(game, self + 0x130u);
    table->f3C = 0u;
    table->f38 = 0u;
    table = word(game, self + 0x130u);
    table->f44 = 0u;
    table->f40 = 0u;
    put16(game, word(game, self + 0x130u) + 0x8u, 1u);
    put16(game, word(game, self + 0x130u) + 0xAu, 5u);
    table = word(game, self + 0x130u);
    table->f48 = 0u;
    table->f4C = 0u;
    put(game, word(game, self + 0x130u) + 0x14u, 0u);
    put8(game, word(game, self + 0x130u) + 0xFu, 0u);
    put8(game, word(game, self + 0x130u) + 0x18u, 0u);
    put8(game, word(game, self + 0x130u) + 0x19u, 0u);

    const Ptr<Object_088DC180> holder = word(game, self + 0x130u);  // loaded in the call's delay slot: before 088D5E80 runs
    const u64 made = func_088D5E80(game, sub);
    holder->f20 = static_cast<u32>(made);
    holder->f24 = static_cast<u32>(made >> 32);
    put8(game, self + 0x624u, 0u);
    func_088DE24C(game, self, 1u, 0u);

    u32 index = 0u;
    u32 slot = self + 8u;  // s3: the first count test's bnez delay slot already advanced it by 8
    u32 offset = 0u;
    for (;;) {
        const s32 count = signed_of(func_088D9F80(game, self));
        if (!(signed_of(index) < count)) break;
        const Ptr<Object_088E7E94> entry = self->fC0 + offset;
        func_088E8184(game, pointer_cast<Object_088E8184>(entry));
        entry->f2D0 = 0u;
        entry->f2D4 = 0u;
        entry->f2B4 = 1u;
        func_088E8CC0(game, entry);
        put(game, slot + 0x50u, 0u);
        put(game, slot + 0x54u, 0u);
        put8(game, word(game, self + 0x130u) + index + 0x50u, 0xFFFFFFFFu);
        put8(game, word(game, self + 0x130u) + index + 0x54u, index);
        put8(game, word(game, self + 0x130u) + index + 0x58u, 0u);
        put(game, word(game, self + 0x12Cu) + index * 4u, 0xFFFFFFFFu);
        offset += 0x2F8u;
        index += 1u;
        slot += 8u;
    }

    if (word(game, self + 0x14Cu) != 0u) func_088F89AC(game, word(game, self + 0x14Cu));
    func_088D9BBC(game, self, 0u, 0u);
    const Ptr<Object_088DDA18_entry> buffer = self->f5E8.f28.f2C.f8.f0;
    put(game, self + 0x638u, 0u);
    frame.close();
    gt_libc_memset(game, pointer_cast<u8>(buffer), 0u, 0x340u);
}

// Per-frame race update (self = race, now_low/now_high = 64-bit "now", duration = frame time): recounts the entries into the
// state halfwords, normalises the marks, then runs the running update or starts/advances the run; every path ends in
// the callback slot-0x54 release and 0x088D9CCC(self).
GT_FUNCTION(0x088DFF0Cu, func_088DFF0C, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0889867C_1> second, u32 now_low, u32 now_high, u32 duration)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    local_0 = now_low;
    local_4 = now_high;
    // The frame time lives in the frame and is read again at every use.
    const auto now_lo = [&]() { return static_cast<u32>(local_0); };
    const auto now_hi = [&]() { return static_cast<u32>(local_4); };

    u32 alive = 0u;
    u32 other_type = 0u;
    u32 flagged = 0u;
    u32 offset = 0u;
    for (s32 index = 0; index < static_cast<s32>(func_088D9F80(game, self)); ++index) {
        const Ptr<Object_088E7E94> entry = self->fC0 + offset;
        alive += func_088E85E8(game, entry) != 0u ? 1u : 0u;
        other_type += entry->f4 != 3u ? 1u : 0u;
        flagged += entry->f30.f25 != 0u ? 1u : 0u;
        offset += 0x2F8u;
    }
    put16(game, word(game, self + 0x130u) + 4u, alive);
    put16(game, word(game, self + 0x130u) + 2u, other_type);
    put16(game, word(game, self + 0x130u) + 6u, flagged);

    if (self->f5E8.f28.f2C.f4 == 0u) {
        put8(game, word(game, self + 0x130u) + 0x12u, 0u);
    } else if (func_088E4AA8(game, self->f5E8.f28.f2C.f4) == 0u) {
        put8(game, word(game, self + 0x130u) + 0x12u, 0u);
    } else {
        const Ptr<Object_088DC180> state = word(game, self + 0x130u);
        const u32 value = func_088E6F94(game, self->f5E8.f28.f2C.f4, 0xFFFFFFFFu);
        state->f12 = value;
    }

    {
        const Ptr<Object_088DC180> state = word(game, self + 0x130u);
        const u32 stored_hi = state->f3C;
        const u32 next_hi = state->f44;
        if (next_hi < stored_hi || (next_hi == stored_hi && state->f40 < state->f38)) {
            state->f40 = 0u;
            state->f44 = 0u;
        }
    }

    // What the second argument register holds when the slot-0x54 method is called: after the start-time comparisons below
    // it is the high word they used, which the method is handed if +0x640 has been cleared by then.
    u32 compared_high = 0u;

    // The last steps: release the pending callback and, unless 0x088D9CCC says otherwise, add the frame to +0x98.
    // `with_now`: the frame time is still in the third and fourth argument registers (after the entry loop).
    const auto finish_tail = [&](bool with_now) {
        if (u8_at(game, self + 0x28u) != 0u) {
            const Ptr<Object_0888B208> callback = word(game, self + 0x134u);
            if (callback != 0u) {
                if (with_now) {
                    call_virtual(game, callback, 0x54u, {callback, second, now_lo(), now_hi()});
                } else {
                    call_virtual(game, callback, 0x54u, {callback, compared_high});
                }
            }
            put8(game, self + 0x28u, 0u);
        }
        if (func_088D9CCC(game, self) == 0u) self->f98 += duration;
    };
    const auto finish = [&](bool with_now) {
        if (self->f5E8.f28.f2C.f4 == 0u) {
            finish_tail(with_now);
            return;
        }
        if (static_cast<s32>(flagged) > 0) {
            const u32 busy = func_088DA0BC(game, self);
            func_088DFDA0(game, self, busy != 0u ? 1u : 0u);
        } else {
            func_088DFDA0(game, self, 0u);
        }
        finish_tail(false);
    };
    const auto after_reset = [&]() {
        if (u8_at(game, self + 0x1Fu) != 0u) {
            func_088DDB6C(game, self);
        } else if (func_088DA0BC(game, self) != 0u && RaceParameter_auto_end_session_with_finish(game, address_of(self->f4[0u])) != 0u) {
            func_088DDB6C(game, self);
        } else if (func_088DA0BC(game, self) != 0u) {
            func_088DC1B8(game, self, 2u);
        }
        finish(false);
    };
    const auto invoke_callback = [&](u32 mode) {
        const Ptr<Object_0888B208> callback = word(game, self + 0x134u);
        call_virtual(game, callback, 0x4Cu, {callback, mode, self->f2C[0u].f0[0u]});
        after_reset();
    };
    const auto resume = [&]() {
        put(game, self + 0x144u, func_088DA160(game, self));
        for (u32 slot = 0u; slot != 4u; ++slot) {
            const u32 value = static_cast<s32>(slot) < s32_at(game, self + 0x144u)
                                  ? u16_at(game, word(game, self + 0x138u) + slot * 2u)
                                  : 0xFFFFu;
            put16(game, word(game, self + 0x140u) + slot * 2u, value);
        }
        func_088D4D24(game, address_of(self->f4[0u]));
        u32 mode = word(game, self + 0x144u) != 0u ? 1u : 0u;
        if (RaceParameter_online_on(game, self + 4u) != 0u && self->f5BC == 0u) mode = 0u;
        invoke_callback(mode);
    };
    const auto reset = [&]() {
        func_088EA900(game, self);
        const Ptr<Object_088DC180> state = word(game, self + 0x130u);
        put8(game, self + 0x1Cu, 0u);
        put8(game, self + 0x1Du, 0u);
        state->f38 = 0u;
        state->f3C = 0u;
        const Ptr<Object_088DC180> state_next = word(game, self + 0x130u);
        state_next->f40 = 0u;
        state_next->f44 = 0u;
        const Ptr<Object_088DC180> state_last = word(game, self + 0x130u);
        put8(game, state_last + 0xFu, state_last->f13 == 0u ? 1u : 0u);
        if (word(game, self + 0x134u) == 0u || u8_at(game, word(game, self + 0x130u) + 0x13u) != 0u) {
            after_reset();
            return;
        }
        if (self->f5E8.f28.f2C.f4 != 0u && self->f5BB == 0u) {
            resume();
            return;
        }
        if (u8_at(game, self + 0x26u) == 0u) {
            invoke_callback(0u);
            return;
        }
        resume();
    };

    if (func_088DAA84(game, self) != 0u) {
        const Ptr<Object_088D2A74> watcher = pointer_cast<Object_088D2A74>(self->f5E8.f28.f10);
        const u32 stamp = RaceParameter_start_type(game, self + 4u);
        if (func_088D2AB0(game, watcher, stamp) != 0u) func_088DBB10(game, self, second, now_lo(), now_hi());
        const Ptr<Object_088DC180> state = word(game, self + 0x130u);
        const u32 done_lo = state->f40;
        const u32 done_hi = state->f44;
        const bool has_mark = (done_lo | done_hi) != 0u;
        const bool mark_ahead = now_hi() < done_hi || (now_hi() == done_hi && now_lo() < done_lo);
        if ((has_mark && !mark_ahead) || self->f5B9 != 0u) {
            reset();
            return;
        }
        if (static_cast<s32>(func_088DA168(game, self)) < static_cast<s32>(state->f0[0u].f8)) {
            reset();
            return;
        }
        u32 current_lo = state->f0[0u].f4;
        u32 current_hi = 0u;
        if (current_lo != 0u) {
            current_hi = state->f0[0u].f6;
        } else {
            if (RaceParameter_race_type(game, self + 4u) == 0u) {
                reset();
                return;
            }
            const Ptr<Object_088DC180> reloaded = word(game, self + 0x130u);
            current_lo = reloaded->f0[0u].f4;
            current_hi = reloaded->f0[0u].f6;
        }
        if (current_hi < current_lo || current_hi == 0u) {
            finish(false);
            return;
        }
        if (!has_mark) {
            reset();
            return;
        }
        if (self->f5E8.f28.f2C.f4 == 0u) {
            finish_tail(false);
            return;
        }
        if (func_088E511C(game, self->f5E8.f28.f2C.f4) != 0u) {
            func_088D6FD4(game, self, self->f5E8.f28.f2C.f8.f4, 1u, 0xFFFFFFFFu);
        }
        finish(false);
        return;
    }

    if (func_088DA0BC(game, self) == 0u) {
        finish(false);
        return;
    }
    const Ptr<Object_088DC180> start_state = word(game, self + 0x130u);
    const u32 mark_lo = start_state->f38;
    const u32 mark_hi = start_state->f3C;

    const auto start_run = [&]() {
        if (mark_lo == 0u && mark_hi == 0u) {
            finish(false);
            return;
        }
        func_088DC1B8(game, self, 1u);
        const Ptr<Object_0888B208> callback = word(game, self + 0x134u);
        if (callback != 0u && u8_at(game, self + 0x1Du) == 0u) {
            put8(game, self + 0x1Du, 1u);
            call_virtual(game, callback, 0x40u, {callback, self + 4u, mark_lo, mark_hi});
        }
        if (now_hi() < mark_hi || (now_hi() == mark_hi && now_lo() < mark_lo)) {
            finish(false);
            return;
        }
        const Ptr<Object_088DC180> state = word(game, self + 0x130u);
        put8(game, self + 0x1Cu, 1u);
        self->f88 = mark_lo;
        self->f8C = mark_hi;
        state->f30 = 0u;
        state->f34 = 0u;
        const Ptr<Object_0888B208> listener = word(game, self + 0x134u);
        if (listener != 0u) call_slot(game, listener, 0x48u, {listener, self + 4u, mark_lo, mark_hi});
        const Ptr<Object_088D2A74> watcher = pointer_cast<Object_088D2A74>(self->f5E8.f28.f10);
        const u32 stamp = RaceParameter_start_type(game, self + 4u);
        if (func_088D2AB0(game, watcher, stamp) != 0u) func_088DBB10(game, self, second, now_lo(), now_hi());
        if (func_088D5D34(game, address_of(self->f4[0u])) == 0xFFFFFFFFu) {
            finish(false);
            return;
        }
        u32 step_offset = 0u;
        for (s32 index = 0; index < static_cast<s32>(func_088D9F80(game, self)); ++index) {
            func_088E84B8(game, self->fC0 + step_offset, second, now_lo(), now_hi());
            step_offset += 0x2F8u;
        }
        finish(true);
    };

    if (self->f5E8.f28.f2C.f4 == 0u) {
        start_run();
        return;
    }
    if (word(game, self + 0x30u) == 2u) {
        finish(false);
        return;
    }
    if (start_state->f0[0u].fA < 2u) {
        start_run();
        return;
    }
    if (func_088E5218(game, self->f5E8.f28.f2C.f4) == 0u) {
        finish(false);
        return;
    }
    const u32 step = RaceParameter_time_to_start(game, self + 4u);
    const u32 advance = func_088E672C(game, self->f5E8.f28.f2C.f4, 1u);
    const u32 delta = mark_lo - step;
    const u32 target_hi = mark_hi - (mark_lo < delta ? 1u : 0u);
    compared_high = advance != 0u ? target_hi : mark_hi;
    if (advance != 0u) {
        if (now_hi() < target_hi || (now_hi() == target_hi && now_lo() < delta)) {
            const Ptr<Object_088DC180> state = word(game, self + 0x130u);
            const u32 new_lo = now_lo() + step;
            const u32 new_hi = now_hi() + (new_lo < now_lo() ? 1u : 0u);
            state->f38 = new_lo;
            state->f3C = new_hi;
            if (RaceParameter_start_type(game, self + 4u) != 2u) func_088DC7C0(game, self, 1u);
        }
        put16(game, word(game, self + 0x130u) + 0xAu, 1u);
    } else if (target_hi < now_hi() || (target_hi == now_hi() && delta < now_lo())) {
        put16(game, word(game, self + 0x130u) + 0xAu, 1u);
    }
    finish(false);
}

} // namespace gt::game
