// 0x088676F0 (a0 = the sound mixer object `self`, a2 = the item list {begin, end} of 8-byte items {float, voice index}, a3 = the
// voice counter, t0 = the processed-items counter, t1 = a voice index to skip): the per-item voice weights of a mixer update.
// With `base` = the mixer state block 0x08893788(self + 0x600): [self+0x600] + signed byte 1 of it * 0x26D0 + 0xFD8.
// For every item, with `remaining` = the item count minus the items already handled:
//   weight = clamp((|item[0]| - 100) * -0.01 + 1, 0, 1), * 0.4 when remaining >= 2, 0 when remaining >= 4; the object's voice
//   level (float at self + 4 * index + 0x4260) moves 8 % toward the weight, then (*t0)++ and the new level is read: when it is
//   above 0, the counter is below 6 and remaining < 5, the item starts a voice: 0x088DA588(word(self + 0x5AC), index) gives a
//   voice object (null ends the item) whose virtual slots 0x50 / 0x54 answer two strings stored by 0x08892F74 / 0x08892FE4 at
//   base + counter * 0x80 + 0x230C / counter * 8 + 0x260C; 0x088DCD28(word(self + 0x5AC), index) finds a record that
//   0x088A3BD0(record, sp, sp + 0x40) fills: the floats at sp+0x18, +0x1C, +0x14 go to base + 0x2644 / 0x265C / 0x2674 +
//   4 * counter and the counter grows; a missing record (or the skipped index) zeroes those three slots instead. The level and
//   the index go to base + 0x22C4 / + 0x22F4 + 4 * counter. v0 is path-dependent in the original, so the registration is Void.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088676F0 {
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

// ---------------------------------------------------------------------------------------------------------------------
// 0x088676F0 (self, unused, list, counter, voices, skip): the per-item voice weights of a sound mixer update.
//
// `list` holds {begin, end} of 8-byte items (a float at +0 and a payload word at +4). The mixer state `base` is
// 0x08893788(self + 0x600): (word(self + 0x600)) + sign-extended byte 1 of that word * 0x26D0 + 0xFD8. For every item,
// with `remaining` = the item count minus the items already processed:
//   weight = (|item[0]| - 100) * -0.01 + 1, clamped to [0, 1]; * 0.4 when remaining >= 2; 0 when remaining >= 4;
// the object's voice float at self + 4 * payload + 0x4260 is moved 8 % toward the weight, then (*voices)++ and the new
// value read: not above 0 ends the item there. When it is above 0, the counter is below 6 and remaining < 5, the item
// starts a voice: 0x088DA588(word(self + 0x5AC), payload) gives a voice object (null ends the item) whose virtual slot
// 0x50 opens it, 0x08892F74(base, counter, its answer) stores it, virtual slot 0x54 and 0x08892FE4(base, counter, its
// answer) store its second half, and 0x088DCD28(word(self + 0x5AC), payload) finds a record that
// 0x088A3BD0(record, sp, sp + 0x40) fills: the floats at sp+0x18, +0x1C, +0x14 go to base + 0x2644/0x265C/0x2674 +
// 4 * counter and the counter grows; a missing record (or the skipped payload equal to it) zeroes those three slots
// instead. The stored weight and the payload word go to base + 0x22C4 / + 0x22F4 + 4 * counter. The caller reads no
// return value (v0 is path-dependent in the original, so the registration is Void).
void func_088676F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0xD0u);
    const u32 self = ctx.gpr[4];
    const u32 list = ctx.gpr[6];
    const u32 counter = ctx.gpr[7];
    const u32 voices = ctx.gpr[8];
    const u32 skip = ctx.gpr[9];
    put(rt, frame.at(0x84u), voices);  // the spilled a4/a5, re-read from the frame in the loop
    put(rt, frame.at(0x88u), skip);
    const u32 base = call(rt, ctx, 0x08893788u, {self + 0x600u});
    u32 begin = word(rt, list);
    u32 end = word(rt, list + 4u);
    put(rt, frame.at(0x80u), end);  // the copy at sp+0x80 the loop bound is compared with
    if (end == begin) return;
    u32 item = begin;
    u32 processed = 0u;
    for (;;) {
        const s32 remaining = (static_cast<s32>(end - begin) >> 3) - static_cast<s32>(processed);
        const float value = float_at(rt, item);
        const u32 payload = word(rt, item + 4u);
        float weight = (std::fabs(value) - 100.0f) * -0.01f;
        weight = weight + 1.0f;
        if (weight < 0.0f) {
            weight = 0.0f;
        } else if (1.0f < weight) {
            weight = 1.0f;
        }
        if (!(remaining < 2)) weight = weight * 0.4f;
        if (!(remaining < 4)) weight = 0.0f;  // the beql's delay slot sets the zero
        const u32 voice = self + (payload << 2);  // the weight lives in the object, not in `base`
        const float current = float_at(rt, voice + 0x4260u);
        put_float(rt, voice + 0x4260u, current + (weight - current) * 0.08f);
        {
            const u32 voices_now = word(rt, frame.at(0x84u));
            put(rt, voices_now, word(rt, voices_now) + 1u);
        }
        const float level = float_at(rt, voice + 0x4260u);
        ++processed;
        if (0.0f < level && static_cast<s32>(word(rt, counter)) < 6 && remaining < 5) {
            const u32 object = call(rt, ctx, 0x088DA588u, {word(rt, self + 0x5ACu), payload});
            if (object != 0u) {
                const u32 slot = word(rt, counter);
                put_float(rt, base + 0x22C4u + slot * 4u, float_at(rt, voice + 0x4260u));
                put(rt, base + 0x22F4u + slot * 4u, payload);
                const u32 vtable = word(rt, object);
                ctx.gpr[3] = vtable;
                const u32 opening = call_indirect(rt, ctx, word(rt, vtable + 0x50u), {object});
                (void)call(rt, ctx, 0x08892F74u, {base, word(rt, counter), opening});
                const u32 slot_second = word(rt, counter);
                const u32 second_vtable = word(rt, object);
                ctx.gpr[3] = second_vtable;
                const u32 closing = call_indirect(rt, ctx, word(rt, second_vtable + 0x54u), {object});
                (void)call(rt, ctx, 0x08892FE4u, {base, slot_second, closing});
                const u32 record = call(rt, ctx, 0x088DCD28u, {word(rt, self + 0x5ACu), payload});
                if (record != 0u && payload != word(rt, frame.at(0x88u))) {
                    (void)call(rt, ctx, 0x088A3BD0u, {record, frame.at(0u), frame.at(0x40u)});
                    const u32 slot_third = word(rt, counter);
                    put_float(rt, base + 0x2644u + slot_third * 4u, float_at(rt, frame.at(0x18u)));
                    put_float(rt, base + 0x265Cu + slot_third * 4u, float_at(rt, frame.at(0x1Cu)));
                    put_float(rt, base + 0x2674u + slot_third * 4u, float_at(rt, frame.at(0x14u)));
                    put(rt, counter, slot_third + 1u);
                } else {
                    const u32 slot_third = word(rt, counter);
                    put(rt, base + 0x2644u + slot_third * 4u, 0u);
                    put(rt, base + 0x265Cu + slot_third * 4u, 0u);
                    put(rt, base + 0x2674u + slot_third * 4u, 0u);
                }
            }
        }
        const u32 next = item + 8u;
        if (word(rt, frame.at(0x80u)) == next) break;
        item = next;
        end = word(rt, list + 4u);
        begin = word(rt, list);
    }
}

} // namespace
} // namespace big_088676F0
} // namespace gt::game

#define BIG088676F0(address, name, kind) GT_DECOMP(address, gt::game::big_088676F0::name, gt::ReturnKind::kind)
BIG088676F0(0x088676F0u, func_088676F0, Void);
