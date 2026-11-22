// New batch, main session 563: functions the extra seeds made emittable, written by hand as structured C from
// `tools.disasm`. Draft only: not through the differential gate yet.
//
//  0x0895DEC8  the gear / assist state machine of a car (word(a0+8)) with its state block (word(a0+0xC)): the countdown
//              at +0x512, the speed bands, the angle the next gear needs, the score of the current gear (three global
//              percentages on top), the boundary at +0x58E, and the four-slot counter search. The result is always what
//              the original leaves in a0 (the epilogue does `addu $v0, $a0, $zero`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_563 {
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
// A call with $f12 = `speed` (0x0895DD80 takes the speed in f12 and answers a gear index in v0).
u32 call_speed(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float speed) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {speed});
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }

// --- 0x0895DEC8: a0 = the object, a1 = a flag. s0 = word(a0+8) is the car, s3 = word(a0+0xC) the state whose +0x270 is
// the tuned block. Three screens before the work: a running countdown at +0x512 (decremented, and restarted when the
// step left it at 0, the kind is 2 and +0x511 is set), a latched state at +0x510, and the bit-2 test of +0x74B that
// 0x089557BC answers.
void func_0895DEC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 car = word(rt, self + 8u);
    const u32 state = word(rt, self + 0xCu);
    const u32 tuned = state + 0x270u;
    const u32 countdown = byte_at(rt, car + 0x512u);
    u32 index = byte_at(rt, car + 0x5F8u);
    if (countdown != 0u) {  // -1, and one step left starts it again when +0x511 is set
        index = (countdown - 1u) & 0xFFu;
        rt.memory().store8(car + 0x512u, static_cast<std::uint8_t>(index));
        if (call(rt, ctx, 0x0895DC6Cu, {car}) == 2u && index == 0u && signed_byte(rt, car + 0x511u) != 0)
            rt.memory().store8(car + 0x512u, 1u);
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    if (signed_byte(rt, car + 0x510u) != 0) {  // a latched state
        ctx.gpr[2] = index != 0u ? 0u : 0xFFFFFFFFu;
        return;
    }
    if (call(rt, ctx, 0x089557BCu, {self}) != 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const float speed = float_at(rt, car + 0x6C4u);
    const float slow = std::bit_cast<float>(0x3E8E38E4u);  // 1/3.6: km/h to m/s
    const float pitch = float_at(rt, car + 0x530u);
    if (slow < speed && index == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    bool skip_angle = false;
    if (0.0f < pitch) {
        if (speed < slow) {
            ctx.gpr[2] = index != 1u ? 1u : 0xFFFFFFFFu;
            return;
        }
    } else if (speed < -slow) {
        if (index != 0u) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
        skip_angle = true;
    }
    if (!skip_angle && static_cast<s32>(index) > 0) {
        const u32 limit = byte_at(rt, tuned + 0x10u);
        if (index < limit) {
            // The angle the next gear would need: (0x1F4 + halfword at state+0x23C) * (pi/60) over the per-gear rate.
            const float needed = static_cast<float>(static_cast<s32>(rt.memory().load16(state + 0x23Cu) + 0x1F4u)) *
                                 std::bit_cast<float>(0x3DD67750u);
            if (needed / float_at(rt, tuned + 0x80u + index * 4u) < speed) {
                ctx.gpr[2] = index + 1u;
                return;
            }
        }
    }
    const u32 kind = call(rt, ctx, 0x0895DC6Cu, {car});
    const s32 gate = signed_byte(rt, car + 0x511u);
    if (kind == 1u) {
        if (gate != 0) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
    } else if (kind == 2u) {
        if (gate > 0) {
            if (index < byte_at(rt, state + 0x280u)) {
                rt.memory().store8(car + 0x512u, 1u);
                ctx.gpr[2] = index + 1u;
                return;
            }
        } else if (gate < 0 && index >= 2u) {
            rt.memory().store8(car + 0x512u, 1u);
            ctx.gpr[2] = index - 1u;
            return;
        }
    }
    if (byte_at(rt, car + 0x5F9u) != 1u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    if (argument != 0u) {  // 0x0895DD80 answers the gear the speed asks for, capped at the state's count
        if (index == 0u) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
        const s32 answer = static_cast<s32>(call_speed(rt, ctx, 0x0895DD80u, {self, 0u}, speed));
        const s32 upper = static_cast<s32>(byte_at(rt, state + 0x280u));
        const s32 clamped = answer < upper ? answer : upper;  // `min $a0, $v0, $v1`
        ctx.gpr[2] = clamped == static_cast<s32>(index) ? 0xFFFFFFFFu : static_cast<u32>(clamped);
        return;
    }
    if (index == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    s32 delta;
    s32 score;
    if (index == 1u) {
        if (byte_at(rt, tuned + 0x10u) == index) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
        delta = static_cast<s32>(call(rt, ctx, 0x0895DD1Cu, {self, 1u}));
        score = -20000;  // this path jumps straight to the state byte: the three percentages below do not apply
    } else {
        delta = index < byte_at(rt, tuned + 0x10u)
                    ? static_cast<s32>(call(rt, ctx, 0x0895DD1Cu, {self, index}))
                    : 20000;
        score = static_cast<s32>(call(rt, ctx, 0x0895DCB8u, {self, index}));
        // Three global percentages scale the score by 100 and add or subtract it.
        if (pitch < std::bit_cast<float>(0x3D4CCCCDu))
            score += static_cast<s32>(byte_at(rt, 0x08CDE236u) * 100u);
        if (std::bit_cast<float>(0x3F4CCCCDu) < float_at(rt, car + 0x538u))
            score += static_cast<s32>(byte_at(rt, 0x08CDE237u) * 100u);
        if (!(std::bit_cast<float>(0x3E80u) < pitch))
            score -= static_cast<s32>(byte_at(rt, 0x08CDE235u) * 100u);
    }
    // Bit 0xA06 selects neither counter band, 0x508 both, 0xF1 the upper one only (index 0..1 is the lower band).
    bool accept_low = false;
    bool accept_high = false;
    const u32 state_kind = byte_at(rt, tuned);
    if (state_kind < 0xCu) {
        const u32 bits = 1u << state_kind;
        if ((bits & 0xA06u) != 0u) {
            accept_low = true;
        } else if ((bits & 0x508u) != 0u) {
            accept_low = true;
            accept_high = true;
        } else if ((bits & 0xF1u) != 0u) {
            accept_high = true;
        }
    }
    const s32 boundary = static_cast<std::int16_t>(rt.memory().load16(car + 0x58Eu));
    if (boundary < score) {
        // Downshift candidate: the previous gear, gated by the sub-state, 0x0895BBB4 and the pedal.
        const u32 previous = byte_at(rt, car + 0x5F8u) - 1u;
        if (byte_at(rt, tuned + 2u) != 1u) {
            ctx.gpr[2] = previous;
            return;
        }
        if (call(rt, ctx, 0x0895BBB4u, {tuned}) == 0u) {
            ctx.gpr[2] = previous;
            return;
        }
        if (float_at(rt, car + 0x53Cu) <= std::bit_cast<float>(0x3F4CCCCDu)) {
            ctx.gpr[2] = previous;
            return;
        }
        const u32 answer = call_speed(rt, ctx, 0x0895DD80u, {self, 0u}, float_at(rt, car + 0x6C4u));
        ctx.gpr[2] = static_cast<s32>(answer) < static_cast<s32>(previous) ? answer : 0xFFFFFFFFu;
        return;
    }
    if (delta >= boundary) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    // Search the four counters for a band the flags accept; none of them selects the next counter value.
    const u32 counter_limit = byte_at(rt, car + 0x5F8u) + 1u;
    for (u32 slot = 0u;;) {
        const bool low = slot < 2u;
        if ((accept_low && low) || (accept_high && !low)) {
            const u32 sample = call(rt, ctx, 0x08955300u, {self, slot});
            if (float_at(rt, sample + 0x54u) == 0.0f) {
                ctx.gpr[2] = 0xFFFFFFFFu;
                return;
            }
            const u32 scaled = call(rt, ctx, 0x0894268Cu, {state, slot, byte_at(rt, sample + 0xE9u)});
            if (float_at(rt, sample + 0x3Cu) <
                float_at(rt, scaled + 0x164u) * float_at(rt, sample + 0x38u)) {
                ctx.gpr[2] = 0xFFFFFFFFu;
                return;
            }
        }
        slot += 1u;
        if (slot == 4u) {
            ctx.gpr[2] = counter_limit;
            return;
        }
    }
}

} // namespace
} // namespace new_batch_main_563
} // namespace gt::game

#define NEW563(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_563::name, gt::ReturnKind::kind)
NEW563(0x0895DEC8u, func_0895DEC8, Word);
