// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

void copy_record(Game &game, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x1CCu; offset += 4u) {
        if (offset == 0x34u || offset == 0x3Cu || offset == 0x48u || offset == 0x198u) {
            put8(game, destination + offset, u8_at(game, source + offset));
            if (offset == 0x198u) put8(game, destination + offset + 1u, u8_at(game, source + offset + 1u));
            continue;
        }
        put(game, destination + offset, word(game, source + offset));
    }
}

} // namespace

// Builds the per-id race state, event records and list descriptors for a course; arguments are the owner, course, id list and count.
GT_FUNCTION(0x0888DD84u, func_0888DD84, Word, (Game &game, u32 self, u32 course, u32 ids, u32 count_argument)) {
    Frame frame(game, 0x2E0u);
    const s32 count = static_cast<s32>(count_argument);
    const u32 scene = word(game, word(game, self + 4u) + 0x618u);
    put(game, frame.at(0x290u), scene);
    put(game, frame.at(0x294u), ids);
    const u32 record_copy = frame.at(0xB8u);
    // the frame words the original reads back, by their offsets in the record copy (+0xB8)
    const auto copy_word = [&](u32 record_offset) { return word(game, record_copy + record_offset); };
    if (count <= 0) return scene;

    const auto world = [&] { return word(game, self + 4u); };
    const auto manager = [&] { return word(game, self + 8u); };

    u32 cursor = ids;
    for (s32 done = 0; done != count; ++done, cursor += 2u) {
        const u32 id = u16_at(game, cursor);
        const u32 record = func_088DA788(game, world(), id);
        copy_record(game, record_copy, record);
        u32 element = 0u;   // s2

        const bool early = func_088DD0E4(game, world(), id) != 0u ||
                           func_088DC858(game, world(), id) != 0u;
        if (!early) {
            put(game, frame.at(4u), copy_word(0x70u));
            put(game, frame.at(8u), copy_word(0x14u));
            put(game, frame.at(0u), id);
            const u32 lookup = func_088D2774(game, word(game, frame.at(0x290u)), frame.at(0u));
            put(game, frame.at(0xF0u), lookup);   // the delay slot of the state test: always stored
            if (word(game, self + 0x1Cu) == 1u)
                func_088D2808(game, word(game, frame.at(0x290u)), world(), frame.at(0u), copy_word(0x7Cu));

            if (word(game, self + 0x34u) != 0u && static_cast<s32>(copy_word(0x14u)) >= 2) {
                const u32 driver = func_088DCD28(game, world(), id);
                const float scale = call_virtual(game, driver, 0x1Cu, {driver}).f0;
                const u32 base = word(game, self + 0x34u);
                const u32 slot = base + id * 168u + 0xD78u;
                element = base + id * 168u + 0x1018u;
                put8(game, slot + 0x12u, 1u);
                put8(game, slot + 0x11u, 1u);
                put8(game, slot + 0x13u, 0u);
                put16(game, slot + 0x14u, copy_word(0x10u));
                put(game, slot + 0x24u, 0u);
                put(game, slot + 0x20u, copy_word(0x78u));
                const u32 position = copy_word(0x30u);
                const u32 sample = func_088D09A8(game, record_copy, position);
                const float scaled = psp_mul(scale, float_of(0x40666666u));
                const u32 quantised = static_cast<u32>(static_cast<s32>(static_cast<s16>(truncated_word(scaled))));
                const u32 entry_slot = slot + position * 4u;
                const u32 flag = u8_at(game, element + 0x11u);
                put(game, entry_slot + 0x28u, sample);
                put(game, entry_slot + 0x68u, quantised);
                bool write_back = true;   // the flag byte clear goes straight to the call
                if (flag != 0u) {
                    const u32 low = word(game, slot + 0x20u);
                    const u32 high = word(game, slot + 0x24u);
                    const u32 other_low = word(game, element + 0x20u);
                    const u32 other_high = word(game, element + 0x24u);
                    const u32 stored = u8_at(game, word(game, self + 0x34u) + 0x1C35u);
                    if (low == other_low && high == other_high) {
                        write_back = false;
                    } else {
                        const bool below = high < other_high || (high == other_high && low < other_low);
                        write_back = stored != (below ? 1u : 0u);
                    }
                }
                if (write_back) func_0888A878(game, element, slot);
                func_0888AF70(game, word(game, self + 0x34u), slot);
                func_0888AD94(game, word(game, self + 0x34u), id, slot);

                const u32 third = word(game, self + 0x34u) + id * 432u + 0x1560u;
                const s32 value = static_cast<s16>(copy_word(0x14u) + u16_at(game, third + 2u) - 1u);
                put16(game, third + 4u, static_cast<u32>(value));
                const s32 remainder = (value - 1) % 100;
                put(game, third + 0x1Cu + static_cast<u32>(remainder) * 4u, word(game, slot + 0x20u));

                const u32 target = func_088DA7F0(game, world(), id);
                func_088D0580(game, target, copy_word(0x30u), scale);
                if (func_088D09E8(game, record_copy) != 0u) func_088D0590(game, target);
                func_088D0674(game, target);
            }
        }

        // the end-of-entry checks
        const u32 answer = func_088DCEAC(game, world(), id);
        if (answer != func_088D4FC0(game, course)) continue;
        if (func_088DC858(game, world(), id) != 0u) continue;
        put(game, frame.at(0xCu), 0u);
        put(game, frame.at(0x10u), 0u);
        put(game, frame.at(0x14u), 0u);
        put(game, frame.at(0x18u), 0u);
        const u32 enabled = RaceParameter_race_type(game, course);
        bool checked = false;
        u32 armed = 0u;
        if (enabled == 1u) {
            checked = func_088DB2C8(game, world(), id) != 0u;
            const u32 current_scene = word(game, frame.at(0x290u));
            armed = u8_at(game, current_scene);
            if (checked && armed == 0u) {
                put8(game, current_scene, enabled);
                return 0u;
            }
        } else {
            armed = u8_at(game, word(game, frame.at(0x290u)));
        }
        if (armed == 0u) continue;

        if (static_cast<s32>(copy_word(0x14u)) < 2) {
            element = 0x481907FFu;
        } else {
            element = func_088DF160(game, world(), id);
            if (RaceParameter_race_type(game, course) != 0u) {
                if (func_088DF324(game, world(), id, 0u) != 0x481907FFu) {
                    const u32 first = func_088DF160(game, world(), id);
                    const u32 difference = first - func_088DF324(game, world(), id, 0u);
                    put(game, frame.at(0xCu), difference);
                    if (difference == 0u) {
                        const u32 current_scene = word(game, frame.at(0x290u));
                        if (id == word(game, current_scene + 0x22Cu) && static_cast<s32>(word(game, current_scene + 0x300u)) >= 0) {
                            const u32 again = func_088DF160(game, world(), id);
                            put(game, frame.at(0xCu), again - word(game, word(game, frame.at(0x290u)) + 0x2FCu));
                        }
                    }
                }
            } else {
                if (word(game, frame.at(0xF0u)) != 0u) {
                    const u64 result = func_0888CAFC(game, self, id, 1u, 0u);
                    put(game, frame.at(0xCu), static_cast<u32>(result));
                    put(game, frame.at(0x10u), static_cast<u32>(result >> 32));
                }
                if (func_088DA1C8(game, world(), id) == 1u) {
                    const u64 result = func_0888CAFC(game, self, id, 1u, 1u);
                    put(game, frame.at(0x14u), static_cast<u32>(result));
                    put(game, frame.at(0x18u), static_cast<u32>(result >> 32));
                }
            }
        }
        if (word(game, self + 0x1Cu) == 2u) continue;
        if (func_08917898(game, manager()) == 1u) continue;
        for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(func_08917840(game, manager())); ++index) {
            if (func_08918438(game, manager(), id, static_cast<s32>(index)) != 0u)
                func_0888B24C(game, self, index, element, frame.at(0xCu));
            if (func_08918438(game, manager(), word(game, word(game, frame.at(0x290u)) + 0x20Cu), static_cast<s32>(index)) != 0u)
                func_0888B24C(game, self, index, 0u, frame.at(0x14u));
        }
    }

    // second pass: one 5-word descriptor per id for the list at +0x18 (0xC tag, the id, two record words, a flag byte)
    cursor = word(game, frame.at(0x294u));
    u32 last = 0u;
    for (s32 done = 0; done != count; ++done) {
        const u32 id = u16_at(game, cursor);
        put(game, frame.at(0x20u), 0xCu);
        put(game, frame.at(0x28u), id);
        const u32 first = func_088DA788(game, world(), id);
        put(game, frame.at(0x2Cu), word(game, first + 0x74u));
        const u32 second = func_088DA788(game, world(), id);
        put(game, frame.at(0x30u), word(game, second + 0x14u));
        cursor += 2u;
        const u32 third = func_088DA788(game, world(), id);
        put8(game, frame.at(0x34u), u8_at(game, third + 0x199u) != 0u ? 1u : 0u);
        last = func_088936A4(game, word(game, self + 0x18u), frame.at(0x20u));
    }
    return last;
}

} // namespace gt::game
