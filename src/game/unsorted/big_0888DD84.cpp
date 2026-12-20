// Big function 0x0888DD84 (a0 = owner, a1 = the course object the lookups take, a2 = u16 entry ids, a3 = count).
// Rewritten from the asm after the real-route fast gate dropped the first reading (RAM at 0x09419A69). The first reading
// skipped 0x0888A878 when the entry's flag byte (+0x11) is clear (the asm's `beqz` goes straight to the call), stored
// the lookup at +0xF0 only when the owner is not in state 1 (the store sits in a delay slot, so it always runs), took
// the flag's compare value from the sample call's $a1 (the delay slot clears it) and word-copied the entry record over
// its padding (the original copies bytes and words field by field).
//
// For every id: the entry record (0x088DA788) is snapshot into the frame at +0xB8, the entry's tables are fixed up,
// then the per-entry checks run; a second pass hands one descriptor per id to the list at owner + 0x18. v0 is the
// list's answer of the last id, the scene word when the count is not positive, or 0 on the early exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0888DD84 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct `jal`: v0 / v1 / f0 of the callee stay in the context, as the instruction after the delay slot sees them.
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 half(Runtime &rt, u32 address) { return rt.memory().load16(address); }
u32 byte(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The entry record (a0 + 0xB8 in the frame): every word and the byte fields the original copies, and only those. The
// padding after the byte fields at +0x34, +0x3C, +0x48 and +0x198 (and the two bytes after +0x199) stays untouched.
void copy_record(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x1CCu; offset += 4u) {
        if (offset == 0x34u || offset == 0x3Cu || offset == 0x48u || offset == 0x198u) {
            put8(rt, destination + offset, byte(rt, source + offset));
            if (offset == 0x198u) put8(rt, destination + offset + 1u, byte(rt, source + offset + 1u));
            continue;
        }
        put(rt, destination + offset, word(rt, source + offset));
    }
}

void func_0888DD84(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x2E0u);
    const u32 self = ctx.gpr[4];
    const u32 course = ctx.gpr[5];
    const u32 ids = ctx.gpr[6];
    const s32 count = static_cast<s32>(ctx.gpr[7]);
    const u32 scene = word(rt, word(rt, self + 4u) + 0x618u);
    const u32 record_copy = frame.at(0xB8u);
    // the frame words the original reads back, by their offsets in the record copy (+0xB8)
    const auto copy_word = [&](u32 record_offset) { return word(rt, record_copy + record_offset); };
    ctx.gpr[2] = scene;
    if (count <= 0) return;

    const auto world = [&] { return word(rt, self + 4u); };
    const auto manager = [&] { return word(rt, self + 8u); };

    u32 cursor = ids;
    for (s32 done = 0; done != count; ++done, cursor += 2u) {
        const u32 id = half(rt, cursor);
        const u32 record = call(rt, ctx, 0x088DA788u, {world(), id}).v0;
        copy_record(rt, record_copy, record);
        u32 element = 0u;   // s2

        const bool early = call(rt, ctx, 0x088DD0E4u, {world(), id}).v0 != 0u ||
                           call(rt, ctx, 0x088DC858u, {world(), id}).v0 != 0u;
        if (!early) {
            put(rt, frame.at(4u), copy_word(0x70u));
            put(rt, frame.at(8u), copy_word(0x14u));
            put(rt, frame.at(0u), id);
            const u32 lookup = call(rt, ctx, 0x088D2774u, {scene, frame.at(0u)}).v0;
            put(rt, frame.at(0xF0u), lookup);   // the delay slot of the state test: always stored
            if (word(rt, self + 0x1Cu) == 1u)
                (void)call(rt, ctx, 0x088D2808u, {scene, world(), frame.at(0u), copy_word(0x7Cu)});

            if (word(rt, self + 0x34u) != 0u && static_cast<s32>(copy_word(0x14u)) >= 2) {
                const u32 driver = call(rt, ctx, 0x088DCD28u, {world(), id}).v0;
                const float scale = call_indirect(rt, ctx, word(rt, word(rt, driver) + 0x1Cu), {driver}, {}).f0;
                const u32 base = word(rt, self + 0x34u);
                const u32 slot = base + id * 168u + 0xD78u;
                element = base + id * 168u + 0x1018u;
                put8(rt, slot + 0x12u, 1u);
                put8(rt, slot + 0x11u, 1u);
                put8(rt, slot + 0x13u, 0u);
                put16(rt, slot + 0x14u, copy_word(0x10u));
                put(rt, slot + 0x24u, 0u);
                put(rt, slot + 0x20u, copy_word(0x78u));
                const u32 position = copy_word(0x30u);
                const u32 sample = call(rt, ctx, 0x088D09A8u, {record_copy, position}).v0;
                const float scaled = psp_mul(scale, std::bit_cast<float>(0x40666666u));
                const u32 quantised = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(ctx.fpu_float_to_word(scaled, 1u))));
                const u32 entry_slot = slot + position * 4u;
                const u32 flag = byte(rt, element + 0x11u);
                put(rt, entry_slot + 0x28u, sample);
                put(rt, entry_slot + 0x68u, quantised);
                bool write_back = true;   // the flag byte clear goes straight to the call
                if (flag != 0u) {
                    const u32 low = word(rt, slot + 0x20u);
                    const u32 high = word(rt, slot + 0x24u);
                    const u32 other_low = word(rt, element + 0x20u);
                    const u32 other_high = word(rt, element + 0x24u);
                    const u32 stored = byte(rt, word(rt, self + 0x34u) + 0x1C35u);
                    if (low == other_low && high == other_high) {
                        write_back = false;
                    } else {
                        const bool below = high < other_high || (high == other_high && low < other_low);
                        write_back = stored != (below ? 1u : 0u);
                    }
                }
                if (write_back) (void)call(rt, ctx, 0x0888A878u, {element, slot});
                (void)call(rt, ctx, 0x0888AF70u, {word(rt, self + 0x34u), slot});
                (void)call(rt, ctx, 0x0888AD94u, {word(rt, self + 0x34u), id, slot});

                const u32 third = word(rt, self + 0x34u) + id * 432u + 0x1560u;
                const s32 value = static_cast<std::int16_t>(copy_word(0x14u) + half(rt, third + 2u) - 1u);
                put16(rt, third + 4u, static_cast<u32>(value));
                const s32 remainder = (value - 1) % 100;
                put(rt, third + 0x1Cu + static_cast<u32>(remainder) * 4u, word(rt, slot + 0x20u));

                const u32 target = call(rt, ctx, 0x088DA7F0u, {world(), id}).v0;
                (void)call(rt, ctx, 0x088D0580u, {target, copy_word(0x30u)}, {scale});
                if (call(rt, ctx, 0x088D09E8u, {record_copy}).v0 != 0u) (void)call(rt, ctx, 0x088D0590u, {target});
                (void)call(rt, ctx, 0x088D0674u, {target});
            }
        }

        // the end-of-entry checks
        const u32 answer = call(rt, ctx, 0x088DCEACu, {world(), id}).v0;
        if (answer != call(rt, ctx, 0x088D4FC0u, {course, id}).v0) continue;
        if (call(rt, ctx, 0x088DC858u, {world(), id}).v0 != 0u) continue;
        put(rt, frame.at(0xCu), 0u);
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x18u), 0u);
        const u32 enabled = call(rt, ctx, 0x088D62FCu, {course}).v0;
        bool checked = false;
        u32 armed = 0u;
        if (enabled == 1u) {
            checked = call(rt, ctx, 0x088DB2C8u, {world(), id}).v0 != 0u;
            armed = byte(rt, scene);
            if (checked && armed == 0u) {
                put8(rt, scene, enabled);
                ctx.gpr[2] = 0u;   // v0 is the byte just read
                return;
            }
        } else {
            armed = byte(rt, scene);
        }
        ctx.gpr[2] = armed;
        if (armed == 0u) continue;

        if (static_cast<s32>(copy_word(0x14u)) < 2) {
            element = 0x481907FFu;
        } else {
            element = call(rt, ctx, 0x088DF160u, {world(), id}).v0;
            if (call(rt, ctx, 0x088D62FCu, {course}).v0 != 0u) {
                if (call(rt, ctx, 0x088DF324u, {world(), id, 0u}).v0 != 0x481907FFu) {
                    const u32 first = call(rt, ctx, 0x088DF160u, {world(), id}).v0;
                    const u32 difference = first - call(rt, ctx, 0x088DF324u, {world(), id, 0u}).v0;
                    put(rt, frame.at(0xCu), difference);
                    if (difference == 0u && id == word(rt, scene + 0x22Cu) && static_cast<s32>(word(rt, scene + 0x300u)) >= 0) {
                        const u32 again = call(rt, ctx, 0x088DF160u, {world(), id}).v0;
                        put(rt, frame.at(0xCu), again - word(rt, scene + 0x2FCu));
                    }
                }
            } else {
                if (word(rt, frame.at(0xF0u)) != 0u) {
                    const GuestResult result = call(rt, ctx, 0x0888CAFCu, {self, id, 1u, 0u});
                    put(rt, frame.at(0xCu), result.v0);
                    put(rt, frame.at(0x10u), result.v1);
                }
                if (call(rt, ctx, 0x088DA1C8u, {world(), id}).v0 == 1u) {
                    const GuestResult result = call(rt, ctx, 0x0888CAFCu, {self, id, 1u, 1u});
                    put(rt, frame.at(0x14u), result.v0);
                    put(rt, frame.at(0x18u), result.v1);
                }
            }
        }
        if (word(rt, self + 0x1Cu) == 2u) continue;
        if (call(rt, ctx, 0x08917898u, {manager()}).v0 == 1u) continue;
        for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(call(rt, ctx, 0x08917840u, {manager()}).v0); ++index) {
            if (call(rt, ctx, 0x08918438u, {manager(), id, index}).v0 != 0u)
                (void)call(rt, ctx, 0x0888B24Cu, {self, index, element, frame.at(0xCu)});
            if (call(rt, ctx, 0x08918438u, {manager(), word(rt, scene + 0x20Cu), index}).v0 != 0u)
                (void)call(rt, ctx, 0x0888B24Cu, {self, index, 0u, frame.at(0x14u)});
        }
    }

    // second pass: one 5-word descriptor per id for the list at +0x18 (0xC tag, the id, two record words, a flag byte)
    cursor = ids;
    for (s32 done = 0; done != count; ++done) {
        const u32 id = half(rt, cursor);
        put(rt, frame.at(0x20u), 0xCu);
        put(rt, frame.at(0x28u), id);
        const u32 first = call(rt, ctx, 0x088DA788u, {world(), id}).v0;
        put(rt, frame.at(0x2Cu), word(rt, first + 0x74u));
        const u32 second = call(rt, ctx, 0x088DA788u, {world(), id}).v0;
        put(rt, frame.at(0x30u), word(rt, second + 0x14u));
        cursor += 2u;
        const u32 third = call(rt, ctx, 0x088DA788u, {world(), id}).v0;
        put8(rt, frame.at(0x34u), byte(rt, third + 0x199u) != 0u ? 1u : 0u);
        (void)call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0x20u)});
    }
}

} // namespace
} // namespace big_0888DD84
} // namespace gt::game

GT_DECOMP(0x0888DD84u, gt::game::big_0888DD84::func_0888DD84, gt::ReturnKind::Word);
