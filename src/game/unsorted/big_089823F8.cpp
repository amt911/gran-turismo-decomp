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

} // namespace
} // namespace big_089823F8
} // namespace gt::game

