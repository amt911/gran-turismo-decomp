// New batch main-303 (draft, unverified): two large functions (541 and 554 instructions) the earlier synthetic runs had no
// useful inputs for — main-146 left 0x088AFBA4 recompiled as "500+ instructions". Written by hand from `tools.disasm` as
// structured C. A `jal`'s delay slot runs before the callee and every value the asm stores in one is stored here first;
// callee-saved s0-s7/fp are put back at the end; `v0` ends as the asm leaves it (a status code for 0x088AFBA4).
// Input shapes for the synthetic generator (one line per address): /tmp/claude-1000/shapes_main303.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_303 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 half(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// `seh`: the low half as a signed value.
s32 sign_extended_half(u32 value) { return static_cast<std::int16_t>(static_cast<std::uint16_t>(value)); }

// s0-s7 and fp are callee-saved: the caller's values come back when the body ends.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30u];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30u] = saved_fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// The reference-counted handle: [object + 4] is the count, and a decrement that finds 1 runs the two-step destroy
// (vtable slots +8 and +0xC, the second only when the count at [object + 8] also reaches 1). The asm does it inline with
// ll/sc, which on the guest's single thread is a plain read-modify-write.
void retain(Runtime &rt, u32 object) {
    if (object == 0u) return;
    put(rt, object + 4u, word(rt, object + 4u) + 1u);
}
void release(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 count = word(rt, object + 4u);
    put(rt, object + 4u, count - 1u);
    if (count != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    const u32 second = word(rt, object + 8u);
    put(rt, object + 8u, second - 1u);
    if (second != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// 0x088AFBA4 (a0 = object): three phases of virtual calls on the interface at +0x38 — each one reloads the interface, which a
// callee may replace. The status code ends in a0 (and v0): 1 ok, 2 the holder at +8 is busy, 3/4 a build step failed.
// The interface words the phases read are the vtable slots +0x14..+0x2C; the container at +0x48 gets four handles at +0x1C,
// +0x20, +0x24, +0x28 and +8, +0xC, +0x10, +0x14.

// The 0x1CC-byte entry record, copied field by field by the original: the two alignment bytes at +0x198's tail are padding
// and stay untouched, so a plain copy of 0x1CC bytes would change stack words the original leaves alone.
void copy_record(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x198u; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
    rt.memory().store8(destination + 0x198u, rt.memory().load8(source + 0x198u));
    rt.memory().store8(destination + 0x199u, rt.memory().load8(source + 0x199u));
    for (u32 i = 0u; i < 12u; ++i) put(rt, destination + 0x19Cu + 4u * i, word(rt, source + 0x19Cu + 4u * i));
}

// trunc.w.s: rounds toward zero, and out of range leaves the PSP's indefinite value (0x80000000).
s32 truncated_to_word(float value) {
    if (!(value > -2147483648.0f && value < 2147483648.0f)) return static_cast<std::int32_t>(0x80000000u);
    return static_cast<s32>(std::trunc(value));
}

// 0x0888DD84 (a0 = owner, a1 = the course object the lookups take, a2 = u16 entry ids, a3 = count): for every id, snapshot
// the entry record into the frame, fix up that entry's tables, then run the per-entry checks; a second pass hands one
// descriptor per id to the list at +0x18. v0 is the list's answer of the last id (the asm leaves it), or the scene word / 0
// on the two early exits.
void func_0888DD84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 course = ctx.gpr[5];
    const u32 ids = ctx.gpr[6];
    const s32 count = static_cast<s32>(ctx.gpr[7]);
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x2E0u);

    const u32 world = word(rt, self + 4u);
    const u32 scene = word(rt, world + 0x618u);
    put(rt, frame.at(0x294u), ids);
    put(rt, frame.at(0x290u), scene);
    if (count <= 0) {
        ctx.gpr[2] = scene;
        return;
    }
    const auto world_now = [&] { return word(rt, self + 4u); };
    const auto manager = [&] { return word(rt, self + 8u); };

    u32 entry = ids;
    u32 index = 0u;
    bool stopped = false;
    while (!stopped) {
        const u32 id = half(rt, entry);
        const u32 record = call(rt, ctx, 0x088DA788u, {world_now(), id});
        copy_record(rt, frame.at(0xB8u), record);
        u32 element = record + 0xC0u;  // s2: the 0xC0-strided entry block the 0x0888CAFC results are compared at
        // Both of these only skip the entry's own setup: the checks at the bottom of the loop still run.
        const bool early = call(rt, ctx, 0x088DD0E4u, {world_now(), id}) != 0u ||
                           call(rt, ctx, 0x088DC858u, {world_now(), id}) != 0u;
        if (!early) {
            // The scene's own lookup takes (id, word at +0x14) in a three-word block; the answer becomes the entry's +0x38
            // unless the owner is in state 1 (then the scene keeps that lookup itself).
            put(rt, frame.at(4u), word(rt, frame.at(0x128u)));
            put(rt, frame.at(0u), id);
            put(rt, frame.at(8u), word(rt, frame.at(0xCCu)));
            const u32 lookup = call(rt, ctx, 0x088D2774u, {scene, frame.at(0u)});
            if (word(rt, self + 0x1Cu) == 1u) {
                call(rt, ctx, 0x088D2808u, {scene, world_now(), frame.at(0u), word(rt, frame.at(0x134u))});
            } else {
                put(rt, frame.at(0xF0u), lookup);
            }

            // The entry's three tables (stride 168 at +0xD78, a 0x2A0-strided block, and a 432-stride block at +0x1560) are
            // only touched for the newer record variant (signed `slti 2`) and while the owner's +0x34 is set.
            if (word(rt, self + 0x34u) != 0u && static_cast<s32>(word(rt, frame.at(0xCCu))) >= 2) {
                // The entry's driver object answers the float the tables are quantised with (kept in f20).
                const u32 driver = call(rt, ctx, 0x088DCD28u, {world_now(), id});
                const float f20 = call_indirect(rt, ctx, word(rt, word(rt, driver) + 0x1Cu), {driver}, {}).f0;
                const u32 base = word(rt, self + 0x34u);
                const u32 stride = 168u * id;
                const u32 slot = base + stride + 0xD78u;
                element = base + stride + 0x1018u;  // s2
                rt.memory().store8(slot + 0x12u, 1u);
                rt.memory().store8(slot + 0x11u, 1u);
                rt.memory().store8(slot + 0x13u, 0u);
                put16(rt, slot + 0x14u, word(rt, frame.at(0xC8u)));
                put(rt, slot + 0x24u, 0u);
                put(rt, slot + 0x20u, word(rt, frame.at(0x130u)));
                const u32 position = word(rt, frame.at(0xE8u));  // s0 / a1, kept across the sample call
                const GuestResult sample = call_guest(rt, ctx, 0x088D09A8u, {frame.at(0xB8u), position}, {});
                ctx.gpr[2] = sample.v0;
                const u32 quantised = static_cast<u32>(sign_extended_half(static_cast<u32>(
                    truncated_to_word(psp_mul(f20, std::bit_cast<float>(0x40666666u))))));
                const u32 at = slot + 4u * position;
                put(rt, at + 0x28u, sample.v0);
                const u32 compare_byte = rt.memory().load8(element + 0x11u);  // read before the 0x68 store, as the asm
                put(rt, at + 0x68u, quantised);
                // The two 8-byte keys (slot +0x20/+0x24 against element +0x20/+0x24) and the flag at base +0x1C35 pick
                // whether the block is copied over first; the sample call left a1 = `position` and the unset paths of the
                // comparison compare the flag against that register, as the asm does.
                if (compare_byte != 0u) {
                    const u32 first_low = word(rt, slot + 0x20u);
                    const u32 first_high = word(rt, slot + 0x24u);
                    const u32 second_low = word(rt, element + 0x20u);
                    const u32 second_high = word(rt, element + 0x24u);
                    const u32 flag_byte = rt.memory().load8(base + 0x1C35u);
                    if (first_low != second_low || first_high != second_high) {
                        u32 selected = sample.a1;
                        if (first_high < second_high || (first_high == second_high && first_low < second_low)) selected = 1u;
                        if (flag_byte != selected) call(rt, ctx, 0x0888A878u, {element, slot});
                    }
                }
                call(rt, ctx, 0x0888AF70u, {word(rt, self + 0x34u), slot});
                call(rt, ctx, 0x0888AD94u, {word(rt, self + 0x34u), id, slot});

                // The 432-stride block's halfword at +4 is (record +0x14 + its own +2) as a half, and the word at
                // +0x1C + 4 * ((that value - 1) % 100) gets the slot's +0x20.
                const u32 third = base + 432u * id + 0x1560u;
                const u32 summed = word(rt, frame.at(0xCCu)) + half(rt, third + 2u) - 1u;
                const s32 value = sign_extended_half(summed);
                put16(rt, third + 4u, static_cast<u32>(value));
                const s32 remainder = (value - 1) % 100;
                put(rt, third + 0x1Cu + static_cast<u32>(remainder * 4), word(rt, slot + 0x20u));

                const u32 target = call(rt, ctx, 0x088DA7F0u, {world_now(), id});
                ctx.gpr[2] = call_guest(rt, ctx, 0x088D0580u, {target, position}, {f20}).v0;
                if (call(rt, ctx, 0x088D09E8u, {frame.at(0xB8u)}) != 0u) call(rt, ctx, 0x088D0590u, {target});
                call(rt, ctx, 0x088D0674u, {target});
            }
        }

        // The end-of-entry checks: the world's answer must equal the course's, and the id must still resolve.
        if (call(rt, ctx, 0x088DCEACu, {world_now(), id}) == call(rt, ctx, 0x088D4FC0u, {course, id}) &&
            call(rt, ctx, 0x088DC858u, {world_now(), id}) == 0u) {
            // The two 16-byte result blocks (s1 = sp+0xC, its second half sp+0x14) start zeroed; the loop that clears them is
            // unrolled by two words and its `bnel` leaves the word at +0x1C alone.
            put(rt, frame.at(0xCu), 0u);
            put(rt, frame.at(0x10u), 0u);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            // The scene's flag (read after two lookups) arms on the first entry that gets here and ends the call.
            const u32 enabled = call(rt, ctx, 0x088D62FCu, {course});
            const bool checked = enabled == 1u && call(rt, ctx, 0x088DB2C8u, {world_now(), id}) != 0u;
            const u32 flag = rt.memory().load8(scene);
            if (checked && flag == 0u) {
                rt.memory().store8(scene, 1u);
                ctx.gpr[2] = 0u;
                return;
            }
            if (checked || flag != 0u) {
                // The per-entry view: the record must be at least the second variant, and the entry's slot in the world's
                // table decides which of the two fixes runs.
                if (static_cast<s32>(word(rt, frame.at(0xCCu))) >= 2) {
                    element = call(rt, ctx, 0x088DF160u, {world_now(), id});
                    if (call(rt, ctx, 0x088D62FCu, {course}) != 0u) {
                        if (call(rt, ctx, 0x088DF324u, {world_now(), id, 0u}) != 0x481907FFu) {
                            const u32 value = call(rt, ctx, 0x088DF160u, {world_now(), id});
                            const u32 difference = value - call(rt, ctx, 0x088DF324u, {world_now(), id, 0u});
                            if (difference != 0u) {
                                put(rt, frame.at(0xCu), difference);
                            } else if (id == word(rt, scene + 0x22Cu) &&
                                       static_cast<s32>(word(rt, scene + 0x300u)) >= 0) {
                                const u32 again = call(rt, ctx, 0x088DF160u, {world_now(), id});
                                put(rt, frame.at(0xCu), again - word(rt, scene + 0x2FCu));
                            }
                        }
                    } else {
                        if (word(rt, frame.at(0xF0u)) != 0u) {
                            const GuestResult result = call_guest(rt, ctx, 0x0888CAFCu, {self, id, 1u, 0u}, {});
                            ctx.gpr[2] = result.v0;
                            put(rt, frame.at(0xCu), result.v0);
                            put(rt, frame.at(0x10u), result.v1);
                        }
                        if (call(rt, ctx, 0x088DA1C8u, {world_now(), id}) == 1u) {
                            const GuestResult result = call_guest(rt, ctx, 0x0888CAFCu, {self, id, 1u, 1u}, {});
                            ctx.gpr[2] = result.v0;
                            put(rt, frame.at(0x14u), result.v0);
                            put(rt, frame.at(0x18u), result.v1);
                        }
                    }
                } else {
                    element = 0x481907FFu;  // the placeholder the asm loads into s2 in the branch's delay slot
                }
                if (word(rt, self + 0x1Cu) != 2u && call(rt, ctx, 0x08917898u, {manager()}) != 1u) {
                    // The manager's object loop: each object gets the two block writes when its two lookups answer. Both
                    // lookups take the index in a2 (the asm leaves a2 = s0 in the loop test's path).
                    u32 index2 = 0u;
                    while (static_cast<s32>(index2) < static_cast<s32>(call(rt, ctx, 0x08917840u, {manager()}))) {
                        if (call(rt, ctx, 0x08918438u, {manager(), id, index2}) != 0u)
                            call(rt, ctx, 0x0888B24Cu, {self, index2, element, frame.at(0xCu)});
                        if (call(rt, ctx, 0x08918438u, {manager(), word(rt, scene + 0x20Cu), index2}) != 0u)
                            call(rt, ctx, 0x0888B24Cu, {self, index2, 0u, frame.at(0x14u)});
                        index2 += 1u;
                    }
                }
            }
        }
        entry += 2u;
        index += 1u;
        stopped = index == static_cast<u32>(count);
    }

    // Second pass: one 5-word descriptor per id for the list at +0x18 (0xC tag, the id, two record words, a byte flag).
    u32 cursor = word(rt, frame.at(0x294u));
    u32 done = 0u;
    const u32 descriptor = frame.at(0x20u);
    u32 result = 0u;
    do {
        const u32 id = half(rt, cursor);
        put(rt, frame.at(0x20u), 0xCu);
        put(rt, frame.at(0x28u), id);
        done += 1u;
        const u32 first = call(rt, ctx, 0x088DA788u, {world_now(), id});
        put(rt, frame.at(0x2Cu), word(rt, first + 0x74u));
        const u32 second = call(rt, ctx, 0x088DA788u, {world_now(), id});
        put(rt, frame.at(0x30u), word(rt, second + 0x14u));
        cursor += 2u;
        const u32 third = call(rt, ctx, 0x088DA788u, {world_now(), id});
        rt.memory().store8(frame.at(0x34u), rt.memory().load8(third + 0x199u) != 0u ? 1u : 0u);
        result = call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), descriptor});
    } while (static_cast<u32>(count) != done);
    ctx.gpr[2] = result;
}
} // namespace
} // namespace new_batch_main_303
} // namespace gt::game

GT_DECOMP(0x0888DD84u, gt::game::new_batch_main_303::func_0888DD84, gt::ReturnKind::Word);
