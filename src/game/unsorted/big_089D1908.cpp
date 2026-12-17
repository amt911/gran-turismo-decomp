// New batch main-330 (draft, unverified): one function, 0x089D1908 (3744 bytes, 936 instructions), written by hand from
// `tools.disasm`. Role words in the comments describe access shapes, none is a game name.
//
// 0x089D1908(this = the screen that owns the list, arg = its event target): the refresh pass of the visible list. Its caller
// (0x089D27A8) has already taken the heap lock and checked the cursor (0x089CE170). Here: the list's scroll state is
// validated, the three rows around the cursor (0x198 - 1 .. 0x198 + 1) get their left/top margins fixed through
// 0x089CE1F4 / 0x089CD7EC, the scroll geometry turns into the row window 0x1B0..0x1B4 (keeping the previous window in
// 0x1B8..0x1BC), the rows leaving/entering the window get their flags updated (0x089CEE00 / 0x089CE964 / 0x089CF7C8 /
// 0x089CFBAC / 0x089CF924 / 0x089CF874), and two lists of row indexes are built in the frame (0x08A98C1C arrays of
// 0x08A85B1C integers) and pushed as events (0x0899C97C builds the event, 0x0897783C queues it): 0x0A for the rows that
// entered, 0x14 for the ones that left, and one for the cursor move when 0x198 changed (0x19C remembers it).
//
// v0 at every exit: the answer of the last call the asm makes (0x08A5B9EC of the second list at the end, 0x089CE170's on
// the cursor early return). The early return at the end of the cursor check branches to an epilogue *past* the `lw ra,
// 0x64(sp)`: the original leaves ra as the last `jal` set it, where the recompiler's `jr ra` sends the pc into the function
// again (no function starts there), so that path cannot compare; this body returns normally there.
//
// Every call passes the argument registers the asm sets before the jal (a0-a3, t0-t3 and f12-f15); the ones it leaves alone
// keep the caller's value in ctx, as in the original. The delay slots were read before each call / branch: `jal` delay slots
// run before the call (that is where the asm moves the *previous* call's answer), and the `beql`/`bnel`/`bgezl`/`blezl`/
// `bc1tl`/`bc1fl` delay slots run only when the branch is taken. Callee-saved s0-s7/fp/ra and f20-f31 are restored by the
// Saved helpers, so no value is kept in ctx.gpr for the caller.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089D1908 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kRowTable = 0x08C8CDECu;      // three words copied into the frame, used as the per-row coefficients
constexpr u32 kRowTableAlt = 0x08C8CDE0u;   // the other row, used in place when bit 6 of +0x14C is set
constexpr u32 kEmptyValue = 0x08CF6ED8u;    // the second argument of the holder constructors (0x08A983D8)
constexpr u32 kReportList = 0x08CA6A44u;    // what the null reports of the two lists name
constexpr u32 kReportEvent = 0x08CA6A4Cu;   // and of the events

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3, f12-f15); v0, v1, a1
// and f0 stay in the context as the callee left them (the next call of the original reads an a1 it does not set).
GuestResult call_f4(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                    std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_f4(rt, ctx, target, arguments, {}).v0;
}
float call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_f4(rt, ctx, target, arguments, {}).f0;
}
// `mtc1 rX, fN` + `cvt.s.w`: the signed word as a float.
float to_float(u32 value) { return static_cast<float>(static_cast<s32>(value)); }
// Allegrex trunc.w.s: toward zero, saturating; NaN and +inf give INT32_MAX, -inf INT32_MIN.
s32 trunc_word(float value) {
    constexpr s32 kMin = -2147483647 - 1, kMax = 2147483647;
    if (!std::isfinite(value)) return std::isinf(value) && std::signbit(value) ? kMin : kMax;
    const double input = value;
    if (input <= -2147483648.0) return kMin;
    if (input >= 2147483647.0) return kMax;
    return static_cast<s32>(input);
}
inline u32 as_u32(s32 value) { return static_cast<u32>(value); }

// s0-s7, fp and ra are callee-saved: the body reads them where the asm does and the caller's values come back.
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};
class SavedFpr {
public:
    explicit SavedFpr(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFpr() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFpr(const SavedFpr &) = delete;
    SavedFpr &operator=(const SavedFpr &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// The append idiom of the two lists (spelled out three times in the asm): with the holder at `slot` empty, 0x08A98A70 makes
// a temporary one and the holder takes it (0x08A5BAD8); 0x08A85B1C then builds an integer object for `value` in
// `object_slot` and it is pushed into the vector at holder + 0x14 (its end is +4, its capacity +8; full goes through
// 0x08B8A03C, otherwise 0x08A76ABC copies into the end slot), then the temporary is destroyed.
void append_integer(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value, u32 object_slot, u32 temporary_slot) {
    u32 holder = word(rt, slot);
    if (holder == 0u) {
        call(rt, ctx, 0x08A98A70u, {temporary_slot});
        call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary_slot)});
        call(rt, ctx, 0x08A5B9ECu, {temporary_slot});
        holder = word(rt, slot);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {kReportList});
    }
    const u32 vector = holder + 0x14u;
    call(rt, ctx, 0x08A85B1Cu, {object_slot, value});
    const u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    if (end == capacity) {
        call(rt, ctx, 0x08B8A03Cu, {vector, end, object_slot});
    } else {
        if (end != 0u) call(rt, ctx, 0x08A76ABC, {end, object_slot});
        const u32 next = word(rt, vector + 4u) + 4u;   // `lw a1, 4(s1)` after the copy, then `addiu a1, a1, 4; sw a1, 4(s1)`
        ctx.gpr[5] = next;
        put(rt, vector + 4u, next);
    }
    call(rt, ctx, 0x08A5B9ECu, {object_slot});
}

// 0x089D1908 (a0 = this, a1 = the event target).
} // namespace
} // namespace big_089D1908
} // namespace gt::game

