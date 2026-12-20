// Big function 0x089823F8 (a0 = self, a1 = context, f12 / f13 / f14 = floats): one frame of a 21-state driver.
// Rewritten from the asm (tools.disasm) after the real-route fast gate dropped the first reading: that draft scaled
// the frame clock by 96.0 (the asm loads 0x41600000 = 14.0) and negated the limit as -(x + 0.0) where the states 4
// and 10 negate the difference itself.
//
// self +0x206 (signed byte) indexes the jump table at 0x08C8BF38: 0 -> 0x08982468, 1 -> 0x089825E0, 2 -> 0x08982624,
// 3 -> 0x089826A8, 4 -> 0x08982718, 5 -> 0x08982790, 6 -> 0x089827CC, 10 -> 0x08982854, 11 -> 0x089828C8,
// 12 -> 0x08982928, 20 -> 0x08982A38, the rest (7-9, 13-19 and a state above 20) -> the tail 0x08982B44. The tail
// moves the two sub-timers at +0x21C / +0x228 towards +0x214 / +0x218 (0x08B29034 answers its `this`, so v0 is
// the second sub-timer). f20 = f14 (the step), f21 = f12 (the hold value), f23 = f13 (the reset value).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089823F8 {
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

constexpr u32 kFrameClock = 0x08CF68E8u;   // word holding the clock object; its +0x20 is the frame length
constexpr u32 kEmptyHandle = 0x08D74FD0u;  // the empty handle object the release compares with

float flt(Runtime &rt, u32 self, u32 offset) { return float_at(rt, self + offset); }
void set(Runtime &rt, u32 self, u32 offset, float value) { put_float(rt, self + offset, value); }
void set8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 get8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
// `lb v0, 0x206(s0); addiu v0, v0, 1; sb v0, 0x206(s0)`
void next_state(Runtime &rt, u32 self) {
    set8(rt, self + 0x206u, static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(get8(rt, self + 0x206u))) + 1));
}

// The handle 0x0897F134 left in the frame: dropped with 0x08B60804(handle - 4, -1); when that answers <= 0 the object
// (handle - 0xC) is destroyed with 0x08B8542C(object, scratch). The empty handle is never released.
void release_handle(Runtime &rt, AllegrexContext &ctx, u32 handle, u32 scratch) {
    const u32 object = handle - 0xCu;
    if (object == kEmptyHandle) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {handle - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    (void)call(rt, ctx, 0x08B8542Cu, {object, scratch});
}

// 0x089825EC and its copies (states 0, 1, 3, 5, 12): the timer +0x23C less 0x089A8E8C(context), stored back;
// true when it fell below zero.
bool count_timer(Runtime &rt, AllegrexContext &ctx, u32 self, u32 context) {
    float timer = flt(rt, self, 0x23Cu);
    timer -= call(rt, ctx, 0x089A8E8Cu, {context}).f0;
    set(rt, self, 0x23Cu, timer);
    return timer < 0.0f;
}

// The sub-timers at +0x21C and +0x228 (word, float, float each) are reset to rest at +0x214 / +0x218.
void rest_timers(Runtime &rt, u32 self, float leg, float target) {
    set(rt, self, 0x214u, leg);
    set(rt, self, 0x21Cu + 8u, leg);
    set(rt, self, 0x21Cu + 4u, 0.0f);
    put(rt, self + 0x21Cu, 0u);
    set(rt, self, 0x228u + 8u, target);
    set(rt, self, 0x228u + 4u, 0.0f);
    put(rt, self + 0x228u, 0u);
}

// States 0 and 20 start the same way: the speed from the frame clock, then the values the layout call writes.
void measure(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 self) {
    (void)call(rt, ctx, 0x08983E84u, {self + 0xF0u});
    const float speed = float_at(rt, word(rt, kFrameClock) + 0x20u) * 14.0f;
    set(rt, self, 0x234u, speed);
    if (speed <= 0.0f) set(rt, self, 0x234u, 8.0f);
    (void)call(rt, ctx, 0x0897F134u, {frame.at(4u), self});
    const float now = call(rt, ctx, 0x08A4DA48u, {word(rt, kFrameClock), word(rt, frame.at(4u))}).f0;
    set(rt, self, 0x208u, now);
    (void)call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, self + 0x20Cu, self + 0x210u});
}

void func_089823F8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 context = ctx.gpr[5];
    const float step = ctx.fpr[14];
    const float hold = ctx.fpr[12];
    const float reset = ctx.fpr[13];
    const s32 state = static_cast<std::int8_t>(get8(rt, self + 0x206u));
    switch (static_cast<u32>(state) < 0x15u ? state : -1) {
    case 0: {
        measure(rt, ctx, frame, self);
        const float width = flt(rt, self, 0x20Cu);
        const float value = flt(rt, self, 0x208u);
        const u32 mode = word(rt, self + 0x1ECu);
        if (value <= width * 0.9f) {
            set8(rt, self + 0x204u, 1u);
            const float leg = (width - value) * 0.5f;
            set(rt, self, 0x214u, leg);
            set(rt, self, 0x218u, mode == 5u ? 0.0f : flt(rt, self, 0x210u));
            rest_timers(rt, self, flt(rt, self, 0x214u), flt(rt, self, 0x218u));
        } else {
            set8(rt, self + 0x204u, 0u);
            set(rt, self, 0x214u, width * 0.05f);
            set(rt, self, 0x218u, mode == 5u ? 0.0f : flt(rt, self, 0x210u));
            rest_timers(rt, self, flt(rt, self, 0x214u), flt(rt, self, 0x218u));
        }
        set(rt, self, 0x23Cu, hold);
        next_state(rt, self);
        release_handle(rt, ctx, word(rt, frame.at(4u)), frame.at(1u));
        if (count_timer(rt, ctx, self, context)) {
            set8(rt, self + 0x205u, 1u);
            next_state(rt, self);
        }
        break;
    }
    case 1:
        if (count_timer(rt, ctx, self, context)) {
            set8(rt, self + 0x205u, 1u);
            next_state(rt, self);
        }
        break;
    case 2: {
        float target = flt(rt, self, 0x218u);
        if (0.0f < target) {
            target -= step * call(rt, ctx, 0x089A8E8Cu, {context}).f0;
            set(rt, self, 0x218u, target);
        }
        if (target <= 0.0f) {
            set(rt, self, 0x218u, 0.0f);
            if (get8(rt, self + 0x204u) != 0u && word(rt, self + 0x1ECu) != 4u) {
                set8(rt, self + 0x206u, 0x64u);
            } else {
                set(rt, self, 0x23Cu, 1.0f);
                next_state(rt, self);
            }
        }
        break;
    }
    case 3:
        if (count_timer(rt, ctx, self, context)) {
            const u32 mode = word(rt, self + 0x1ECu);
            set8(rt, self + 0x206u, mode == 2u ? 4u : mode == 0x64u ? 0x64u : 0xAu);
        }
        break;
    case 4: {
        const float before = flt(rt, self, 0x214u);
        float speed = flt(rt, self, 0x234u) * flt(rt, self, 0x238u);
        speed *= call(rt, ctx, 0x089A8E8Cu, {context}).f0;
        const float limit = -(flt(rt, self, 0x208u) - flt(rt, self, 0x20Cu));
        const float moved = before - speed;
        set(rt, self, 0x214u, moved);
        if (moved < limit) {
            next_state(rt, self);
            const float width = flt(rt, self, 0x20Cu);
            set(rt, self, 0x23Cu, width * 0.75f / flt(rt, self, 0x234u) / flt(rt, self, 0x238u));
        }
        break;
    }
    case 5:
        if (count_timer(rt, ctx, self, context)) next_state(rt, self);
        break;
    case 6: {
        float value = flt(rt, self, 0x218u);
        float target = flt(rt, self, 0x210u);
        if (value < target) {
            value += call(rt, ctx, 0x089A8E8Cu, {context}).f0 * step;
            set(rt, self, 0x218u, value);
            target = flt(rt, self, 0x210u);
        }
        if (target <= value) {
            set(rt, self, 0x218u, target);
            const float leg = flt(rt, self, 0x20Cu) * 0.05f;
            set(rt, self, 0x214u, leg);
            set(rt, self, 0x21Cu + 8u, leg);
            set(rt, self, 0x21Cu + 4u, 0.0f);
            put(rt, self + 0x21Cu, 0u);
            set(rt, self, 0x228u + 8u, flt(rt, self, 0x218u));
            set(rt, self, 0x228u + 4u, 0.0f);
            put(rt, self + 0x228u, 0u);
            set(rt, self, 0x23Cu, reset);
            set8(rt, self + 0x206u, 1u);
        }
        break;
    }
    case 10:
    case 11: {
        const float before = flt(rt, self, 0x214u);
        float speed = flt(rt, self, 0x234u) * flt(rt, self, 0x238u);
        speed *= call(rt, ctx, 0x089A8E8Cu, {context}).f0;
        float limit = flt(rt, self, 0x208u);
        if (state == 10) limit -= flt(rt, self, 0x20Cu);
        limit = -(limit + 20.0f);
        const float moved = before - speed;
        set(rt, self, 0x214u, moved);
        if (moved < limit) {
            next_state(rt, self);
            if (state == 10) {
                (void)call(rt, ctx, 0x08982268u, {self, context});
            } else {
                set(rt, self, 0x23Cu, reset);
            }
        }
        break;
    }
    case 12:
        if (count_timer(rt, ctx, self, context)) {
            if (get8(rt, self + 0x204u) != 0u) {
                const float eased = (flt(rt, self, 0x20Cu) - flt(rt, self, 0x208u)) * 0.5f;
                set(rt, self, 0x218u, flt(rt, self, 0x210u));
                set(rt, self, 0x21Cu, 0.0f);
                set(rt, self, 0x228u, 0.0f);
                set(rt, self, 0x214u, eased);
                set(rt, self, 0x21Cu + 8u, eased);
                set(rt, self, 0x21Cu + 4u, 0.0f);
                set(rt, self, 0x228u + 4u, 0.0f);
                set(rt, self, 0x228u + 8u, flt(rt, self, 0x218u));
            } else {
                const float eased = flt(rt, self, 0x20Cu) * 0.05f;
                set(rt, self, 0x218u, flt(rt, self, 0x210u));
                set(rt, self, 0x214u, eased);
                set(rt, self, 0x21Cu + 8u, eased);
                set(rt, self, 0x21Cu + 4u, 0.0f);
                set(rt, self, 0x21Cu, 0.0f);
                set(rt, self, 0x228u + 4u, 0.0f);
                set(rt, self, 0x228u + 8u, flt(rt, self, 0x218u));
                set(rt, self, 0x228u, 0.0f);
                set(rt, self, 0x23Cu, reset);
            }
            if (get8(rt, self + 0x1FCu) != 0u) {
                set8(rt, self + 0x206u, 0x64u);
            } else {
                const u32 mode = word(rt, self + 0x1ECu);
                set8(rt, self + 0x206u, mode == 3u || mode == 5u ? 0x14u : 1u);
            }
            (void)call(rt, ctx, 0x08982330u, {self, context});
        }
        break;
    case 20: {
        measure(rt, ctx, frame, self);
        const float leg = flt(rt, self, 0x20Cu) + 20.0f;
        set(rt, self, 0x218u, 0.0f);
        set(rt, self, 0x214u, leg);
        set(rt, self, 0x21Cu + 8u, leg);
        set(rt, self, 0x21Cu + 4u, 0.0f);
        set(rt, self, 0x228u + 4u, 0.0f);
        set(rt, self, 0x228u + 8u, flt(rt, self, 0x218u));
        set8(rt, self + 0x204u, 0u);
        set8(rt, self + 0x206u, 0xAu);
        set(rt, self, 0x21Cu, 0.0f);
        set(rt, self, 0x23Cu, 0.0f);
        set8(rt, self + 0x205u, 1u);
        set(rt, self, 0x228u, 0.0f);
        release_handle(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
        break;
    }
    default:
        break;
    }
    (void)call(rt, ctx, 0x08B29034u, {self + 0x21Cu}, {flt(rt, self, 0x214u), 0.1f});
    (void)call(rt, ctx, 0x08B29034u, {self + 0x228u}, {flt(rt, self, 0x218u), 0.3f});
}

} // namespace
} // namespace big_089823F8
} // namespace gt::game

GT_DECOMP(0x089823F8u, gt::game::big_089823F8::func_089823F8, gt::ReturnKind::Word);
