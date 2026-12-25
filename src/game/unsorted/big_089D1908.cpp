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
#include "gt/fpu.hpp"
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
    return gt::trunc_word(input);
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
void func_089D1908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    SavedRegs saved(ctx);
    SavedFpr saved_fpr(ctx);
    GuestFrame frame(ctx, 0xA0u);

    // 0x08969330(self, arg): s4 holds its answer until the row count replaces it (the loop below reads it as a flag).
    u32 s4 = call(rt, ctx, 0x08969330u, {self, arg});
    const u32 pending = word(rt, self + 0x1A4u);   // `lw a1, 0x1A4(s2)`: a1 reaches 0x089CE820 as it was loaded
    ctx.gpr[5] = pending;
    if (static_cast<s32>(pending) >= 0) {
        call(rt, ctx, 0x089CE820u, {self, pending});
        put(rt, self + 0x1A4u, 0xFFFFFFFFu);
    }
    // 0x089CE170(self, +0x198): a negative answer is the invalid-cursor return (v0 is its answer).
    if (static_cast<s32>(call(rt, ctx, 0x089CE170u, {self, word(rt, self + 0x198u)})) < 0) return;
    // A pending flag at +0x1C4: every row in +0x1B0..+0x1B4 is reset (0x089CEE00 with a2 = 0) and the window cleared.
    if (rt.memory().load8(self + 0x1C4u) != 0u) {
        u32 row = word(rt, self + 0x1B0u);
        rt.memory().store8(self + 0x1C4u, 0u);
        if (!(static_cast<s32>(word(rt, self + 0x1B4u)) < static_cast<s32>(row))) {
            do {
                call(rt, ctx, 0x089CEE00u, {self, row, 0u});
                ++row;
                ctx.gpr[5] = row;   // `addu a1, s0, zero` in the branch's delay slot
            } while (!(static_cast<s32>(word(rt, self + 0x1B4u)) < static_cast<s32>(row)));
        }
        put(rt, self + 0x1B4u, 0xFFFFFFFFu);
        put(rt, self + 0x1B0u, 0u);
    }

    // The three scales the rows are drawn with: 0x089CD180 + [+0x128] (per row), 0x089CD910 (the page), and
    // 0x089A8E94(arg) * [+0x134] (the row's own step). f25/f28/f22/f24 are the running sums of the first loop.
    const float f29 = call_f(rt, ctx, 0x089CD180u, {self});
    const float f27 = f29 + float_at(rt, self + 0x128u);
    const float f26 = call_f(rt, ctx, 0x089CD910u, {self});
    const float f30 = psp_mul(float_at(rt, self + 0x134u), call_f(rt, ctx, 0x089A8E94u, {arg}));

    u32 s0 = word(rt, self + 0x198u);  // the row count
    u32 s5 = 0u;                       // the rows the first loop fixed
    u32 s6 = 0u;                       // the row the first fix happened on
    u32 flags;                         // +0x14C, read where the asm reads it
    float f20 = 0.0f, f21 = 0.0f, f22 = 0.0f, f23 = 0.0f, f24 = 0.0f, f25 = 0.0f, f28 = 0.0f;
    float f31 = 0.0f;
    if (word(rt, self + 0x188u) != 0u) {
        // +0x188 set: no per-row pass, the sums start at 0x089CD9C0's two answers.
        const u32 rows = word(rt, self + 0x198u);
        f25 = psp_mul(f27, to_float(rows));
        const float first = call_f(rt, ctx, 0x089CD9C0u, {self});
        s4 = word(rt, self + 0x198u);
        f28 = first;
        f22 = call_f(rt, ctx, 0x089CD9C0u, {self});
        f24 = f25;
        s0 = word(rt, self + 0x198u);
        flags = word(rt, self + 0x14Cu);
        s6 = s4;
        s5 = 1u;
    } else {
        // The coefficient row: three words of 0x08C8CDEC copied into the frame, or 0x08C8CDE0 in place when bit 6 of
        // +0x14C is set (the copy is written in both cases, the pointer is what differs).
        put(rt, frame.at(0x2Cu), word(rt, kRowTable));
        put(rt, frame.at(0x30u), word(rt, kRowTable + 4u));
        put(rt, frame.at(0x34u), word(rt, kRowTable + 8u));
        flags = word(rt, self + 0x14Cu);
        u32 coefficients = ((flags >> 6u) & 1u) == 1u ? kRowTableAlt : frame.at(0x2Cu);
        f25 = 0.0f;
        u32 index = s0 - 1u;
        if (static_cast<s32>(s0 + 1u) < static_cast<s32>(index)) {
            // s0 + 1 wraps below s0 - 1 (0x198 = INT_MAX): the asm's never-taken tail, no row is visited.
            s5 = 0u;
            s6 = 0u;
            f28 = f25;
            f24 = f25;
            f22 = f25;
        } else {
            f28 = 0.0f;
            f24 = 0.0f;
            f22 = 0.0f;
            f31 = 1.0f;
            for (;;) {
                if (call(rt, ctx, 0x089CE03Cu, {self, index}) != 0u) {
                    const u32 node = call(rt, ctx, 0x089CE1F4u, {self, index});
                    u32 bits = word(rt, node + 0x20u);
                    float left = float_at(rt, self + 0x158u);
                    float top = float_at(rt, self + 0x15Cu);
                    bits &= ~(1u << 19u);
                    put(rt, node + 0x20u, bits);
                    if (static_cast<s32>(word(rt, self + 0x1A0u)) < 0 && (word(rt, self + 0x14Cu) & 1u) != 0u) {
                        // The head row is marked when the first call answered non-zero.
                        if (s4 != 0u && index == word(rt, self + 0x198u)) put(rt, node + 0x20u, bits | 0x80000u);
                        const float f0 = float_at(rt, self + 0x138u) - f31;
                        const float f2 = float_at(rt, self + 0x13Cu) - f31;
                        const float c = float_at(rt, coefficients);
                        left = psp_mul(left, psp_mul(f0, c) + f31);
                        top = psp_mul(top, psp_mul(c, f2) + f31);
                    }
                    f21 = float_at(rt, node + 0x18u);
                    f20 = float_at(rt, node + 0x1Cu);
                    if (f21 <= 0.0f) f21 = float_at(rt, self + 0x158u);   // `lwc1 f21, 0x158(s2)`: the unscaled margin
                    if (f20 <= 0.0f) f20 = float_at(rt, self + 0x15Cu);
                    if (!(left == f21)) {
                        f21 = call_f4(rt, ctx, 0x089CD7ECu, {self}, {left, f21, left - float_at(rt, self + 0x158u), f30}).f0;
                    }
                    if (!(top == f20)) {
                        f20 = call_f4(rt, ctx, 0x089CD7ECu, {self}, {top, f20, top - float_at(rt, self + 0x15Cu), f30}).f0;
                    }
                    ++s5;
                    put_float(rt, node + 0x1Cu, f20);
                    put_float(rt, node + 0x18u, f21);
                    if (s5 == 1u) {
                        s6 = index;
                        f25 = psp_mul(f27, to_float(index));
                    }
                    const float moved = call_f(rt, ctx, 0x089CFC94u, {self, index});
                    s0 = word(rt, self + 0x198u);
                    if (index == s0) {
                        f24 = f25 + f28;
                        f22 = moved;
                    }
                    f28 = f28 + (moved + float_at(rt, self + 0x128u));
                }
                ++index;
                coefficients += 4u;
                if (static_cast<s32>(s0 + 1u) < static_cast<s32>(index)) break;
            }
            if (s5 > 0u) f28 -= float_at(rt, self + 0x128u);
            flags = word(rt, self + 0x14Cu);
        }
    }
    // The base row index of the window: s5 + s6 - 1 (the same value the +0x188 path left in s4).
    s4 = s5 + s6 - 1u;

    // The scroll geometry: the total height, the page offset and the residual the rows are placed from.
    float f1 = psp_mul(f27, to_float(s0));
    const float amount = float_at(rt, self + 0x140u);
    f1 = f1 + psp_mul(f29, amount);
    f22 = f24 + psp_mul(f22, amount);
    f23 = psp_mul(f26, amount);
    f20 = f23 - f1;
    const u32 visible = call(rt, ctx, 0x089CE0F8u, {self});
    f21 = f22 - f1;
    f24 = f28 + psp_mul(f27, to_float(visible - s5));
    if ((flags & 0xCu) == 0u) {
        if (!(f26 <= f24)) {
            // The list is shorter than the page: 0x089CD1F0 scales the distance (the delay slot's f20 = f23 - f22 is overwritten).
            f20 = f26 - f24;
            const float scale = call_f(rt, ctx, 0x089CD1F0u, {self});
            f21 = 0.0f;
            f20 = psp_mul(f20, scale);
        } else {
            // One page at a time: the offset is clamped into [page - list, 0] (f21 = 0 sits in a delay slot).
            f20 = f23 - f22;
            if (0.0f < f20) f20 = 0.0f;
            f21 = 0.0f;
            if (f20 + f24 < f26) f20 = f26 - f24;
        }
    }

    // +0x190 is the animated offset, +0x18C where it is drawn and +0x194 the residual; -1 in +0x1A4 means "first pass".
    if (word(rt, self + 0x1A4u) == 0xFFFFFFFFu) {
        put(rt, self + 0x1A4u, 0xFFFFFFFEu);
        put_float(rt, self + 0x190u, f20);
        put_float(rt, self + 0x18Cu, f20);
        put_float(rt, self + 0x194u, f21);
    }
    float f13 = float_at(rt, self + 0x18Cu);
    if (!(f20 == float_at(rt, self + 0x190u))) {
        put_float(rt, self + 0x190u, f20);
        f13 = f13 - (float_at(rt, self + 0x194u) - f21);
        put_float(rt, self + 0x18Cu, f13);
    }
    put_float(rt, self + 0x194u, f21);
    if (!(f20 == f13)) {
        // Clamp the drawn offset to one page around the target, or let 0x089CD7EC ease it.
        const float delta = f13 - f20;
        if (f26 < delta) {
            f13 = f20 + f26;
        } else if (delta < -f26) {
            f13 = f20 - f26;
        } else {
            f13 = call_f4(rt, ctx, 0x089CD7ECu, {self}, {f20, f13, float_at(rt, self + 0x158u), f30}).f0;
            flags = word(rt, self + 0x14Cu);  // the asm reloads s3 here, after that call only
        }
        put_float(rt, self + 0x18Cu, f13);
    }
    f22 = f13 - f21;
    if ((flags & 4u) == 0u) {
        // 0x08995064 gets (residual, page, sum, 0x089CD180's answer).
        const float drawn = call_f(rt, ctx, 0x089CD180u, {self});
        call_f4(rt, ctx, 0x08995064u, {self}, {-f22, f26, f24, drawn});
    }

    // The row window +0x1B0..+0x1B4; the one it replaces goes to +0x1B8..+0x1BC.
    put(rt, self + 0x1B8u, word(rt, self + 0x1B0u));
    put(rt, self + 0x1BCu, word(rt, self + 0x1B4u));
    u32 last_row = 0u;
    const bool whole_list = f24 < f26;
    if (whole_list) {
        // The list is shorter than a page: the whole range, from the first row (the asm then jumps past the clamp below).
        put(rt, self + 0x1B0u, 0u);
        const u32 rows = call(rt, ctx, 0x089CE0F8u, {self});
        f21 = float_at(rt, self + 0x124u);
        s0 = 0u;
        last_row = rows - 1u;
        put(rt, self + 0x1B4u, last_row);
    } else {
        // The rows the scroll offset reaches, from the per-row step f27.
        const float span = f26 - f22;
        const float walked = f25 + f28;
        const float limit = -f22 - float_at(rt, self + 0x124u);
        const float reach = float_at(rt, self + 0x124u) + span;
        f21 = float_at(rt, self + 0x124u);
        if (f25 < limit) {
            if (walked < limit) {
                s0 = s4 + as_u32(trunc_word((limit - walked) / f27)) + 1u;
                put(rt, self + 0x1B0u, s0);
                put(rt, self + 0x1B4u, s4 + as_u32(trunc_word((reach - walked) / f27)) + 1u);
            } else {
                // `sub.s f0, f20, f13` sits in the delay slot of the branch: f0 is reach - walked here, not the span.
                put(rt, self + 0x1B0u, s6);
                put(rt, self + 0x1B4u, s4 + as_u32(trunc_word((reach - walked) / f27)) + 1u);
            }
        } else if (walked < reach) {
            s0 = s6 - as_u32(trunc_word((f25 - limit) / f27)) - 1u;
            put(rt, self + 0x1B0u, s0);
            put(rt, self + 0x1B4u, s4 + as_u32(trunc_word((reach - walked) / f27)) + 1u);
        } else if (!(reach < f25)) {
            // f0 = f25 - limit was computed in the delay slot of the walked test.
            put(rt, self + 0x1B4u, s4);
            s0 = s6 - as_u32(trunc_word((f25 - limit) / f27)) - 1u;
            put(rt, self + 0x1B0u, s0);
        } else {
            s0 = s6 - as_u32(trunc_word((f25 - limit) / f27)) - 1u;
            put(rt, self + 0x1B0u, s0);
            put(rt, self + 0x1B4u, s6 - as_u32(trunc_word((f25 - reach) / f27)) - 1u);
        }
    }
    // Keep the window inside the rows; bit 2 of +0x14C leaves it alone.
    if (whole_list) {
        // last_row is already rows - 1
    } else if (s0 = word(rt, self + 0x1B0u), (word(rt, self + 0x14Cu) & 4u) == 0u) {   // the delay slot's `lw s0, 0x1B0` runs either way
        if (static_cast<s32>(s0) < 0) {
            put(rt, self + 0x1B0u, 0u);
            s0 = 0u;
        }
        const u32 rows = call(rt, ctx, 0x089CE0F8u, {self});
        last_row = word(rt, self + 0x1B4u);
        if (!(static_cast<s32>(last_row) < static_cast<s32>(rows))) {
            last_row = rows - 1u;
            put(rt, self + 0x1B4u, last_row);
        }
    } else {
        last_row = word(rt, self + 0x1B4u);
    }

    // The rows the window covers: the running height starts at the page offset and +0x124.
    const float scroll = f22 + psp_mul(f27, to_float(s0));
    f23 = scroll + f21;
    if (!(static_cast<s32>(last_row) < static_cast<s32>(s0))) {
        u32 end = last_row;
        for (;;) {
            if (call(rt, ctx, 0x089CE03Cu, {self, s0}) == 0u) {
                // No object for this row: only the head row's own sum is refreshed.
                if (word(rt, self + 0x188u) != 0u && s0 == word(rt, self + 0x198u)) {
                    const float near = call_f(rt, ctx, 0x089CD978u, {self});
                    const float gap = near - call_f(rt, ctx, 0x089CD6ACu, {self});
                    const float step = call_f(rt, ctx, 0x089CD20Cu, {self});
                    call_f4(rt, ctx, 0x089CD738u, {self}, {f23, psp_mul(gap, step)});
                    end = word(rt, self + 0x1B4u);
                }
            } else {
                // The rows outside the three around the head get their left/top margins (the node is only asked for here).
                if (static_cast<s32>(s0) < static_cast<s32>(word(rt, self + 0x198u) - 1u) ||
                    static_cast<s32>(word(rt, self + 0x198u) + 1u) < static_cast<s32>(s0)) {
                    const u32 node = call(rt, ctx, 0x089CE1F4u, {self, s0});
                    const float left = float_at(rt, self + 0x158u);
                    const float top = float_at(rt, self + 0x15Cu);
                    float row_left = float_at(rt, node + 0x18u);
                    float row_top = float_at(rt, node + 0x1Cu);
                    if (row_left <= 0.0f) row_left = left;
                    if (row_top <= 0.0f) row_top = top;
                    if (!(row_left == left)) {
                        row_left = call_f4(rt, ctx, 0x089CD7ECu, {self}, {left, row_left, left - left, f30}).f0;
                    }
                    if (!(row_top == top)) {
                        row_top = call_f4(rt, ctx, 0x089CD7ECu, {self}, {top, row_top, top - float_at(rt, self + 0x15Cu), f30}).f0;
                    }
                    put_float(rt, node + 0x18u, row_left);
                    put(rt, node + 0x20u, word(rt, node + 0x20u) & ~(1u << 19u));
                    put_float(rt, node + 0x1Cu, row_top);
                }
                if (word(rt, self + 0x188u) != 0u && s0 == word(rt, self + 0x198u)) {
                    const float near = call_f(rt, ctx, 0x089CD978u, {self});
                    const float gap = near - call_f(rt, ctx, 0x089CD6ACu, {self});
                    const float step = call_f(rt, ctx, 0x089CD20Cu, {self});
                    call_f4(rt, ctx, 0x089CD738u, {self}, {f23, psp_mul(gap, step)});
                    f23 = f23 + call_f(rt, ctx, 0x089CD9C0u, {self});
                }
                // The drawn position of the row: 0x089CEF8C gets it, 0x089CFC94 the height it added.
                const float near = call_f(rt, ctx, 0x089CD978u, {self});
                const float gap = near - call_f(rt, ctx, 0x089CFC5Cu, {self, s0});
                const float step = call_f(rt, ctx, 0x089CD20Cu, {self});
                call_f4(rt, ctx, 0x089CEF8Cu, {self, s0}, {f23, psp_mul(gap, step)});
                const float added = call_f(rt, ctx, 0x089CFC94u, {self, s0}) + float_at(rt, self + 0x128u);
                end = word(rt, self + 0x1B4u);
                f23 = f23 + added;
            }
            ++s0;
            if (!(static_cast<s32>(end) < static_cast<s32>(s0))) continue;
            break;
        }
    }

    // The two lists of row indexes (holder constructors with 0x08CF6ED8).
    const u32 first_list = frame.at(0x20u);
    const u32 second_list = frame.at(0x24u);
    call(rt, ctx, 0x08A983D8u, {first_list, kEmptyValue});
    call(rt, ctx, 0x08A983D8u, {second_list, kEmptyValue});
    u32 row = word(rt, self + 0x1B0u);
    u32 limit = word(rt, self + 0x1B4u);
    u32 previous = word(rt, self + 0x1B8u);
    // Rows that were already in the previous window (+0x1B8..+0x1BC) keep their entry, the new ones get one.
    while (!(static_cast<s32>(limit) < static_cast<s32>(row))) {
        const bool inside = !(static_cast<s32>(row) < static_cast<s32>(previous)) &&
                            !(static_cast<s32>(word(rt, self + 0x1BCu)) < static_cast<s32>(row));
        if (inside) {
            const s32 count = static_cast<s32>(call(rt, ctx, 0x089CF7C8u, {self, row}));
            if (count > 0) {
                previous = as_u32(count - 1);
                if (previous == 0u) append_integer(rt, ctx, second_list, row, frame.at(0x18u), frame.at(0x1Cu));
                call(rt, ctx, 0x089CE964u, {self, row, previous});
                limit = word(rt, self + 0x1B4u);
                previous = word(rt, self + 0x1B8u);
            }
        } else if (call(rt, ctx, 0x089CFBACu, {self, row}) == 0u) {
            call(rt, ctx, 0x089CEE00u, {self, row, 1u});
            call(rt, ctx, 0x089CE964u, {self, row, 0u});
            if (call(rt, ctx, 0x089CF924u, {self, row}) == 0u || call(rt, ctx, 0x089CF874u, {self, row}) == 0u) {
                limit = word(rt, self + 0x1B4u);
                previous = word(rt, self + 0x1B8u);
            } else {
                append_integer(rt, ctx, first_list, row, frame.at(0x10u), frame.at(0x14u));
                limit = word(rt, self + 0x1B4u);
                previous = word(rt, self + 0x1B8u);
            }
        }
        ++row;
    }
    // Rows leaving the previous window that are not in the new one are reset and listed.
    if (!(static_cast<s32>(word(rt, self + 0x1BCu)) < static_cast<s32>(previous))) {
        const u32 object_slot = frame.at(8u);
        const u32 temporary_slot = frame.at(0xCu);
        u32 end = word(rt, self + 0x1BCu);
        row = previous;
        while (!(static_cast<s32>(end) < static_cast<s32>(row))) {
            const bool outside = static_cast<s32>(row) < static_cast<s32>(word(rt, self + 0x1B0u)) ||
                                 static_cast<s32>(word(rt, self + 0x1B4u)) < static_cast<s32>(row);
            if (outside && call(rt, ctx, 0x089CFBACu, {self, row}) != 0u) {
                call(rt, ctx, 0x089CEE00u, {self, row, 0u});
                call(rt, ctx, 0x089CE964u, {self, row, 0u});
                if (call(rt, ctx, 0x089CF924u, {self, row}) == 0u) {
                    end = word(rt, self + 0x1BCu);
                } else if (call(rt, ctx, 0x089CF874u, {self, row}) == 0u) {
                    end = word(rt, self + 0x1BCu);
                } else {
                    append_integer(rt, ctx, first_list, row, object_slot, temporary_slot);
                    end = word(rt, self + 0x1BCu);
                }
            }
            ++row;
        }
    }

    // One event per list that got entries (+0x180 and +0x17C gate them; the event's kind is +0x18).
    if (word(rt, self + 0x180u) != 0u && word(rt, first_list) != 0u) {
        const u32 array = frame.at(0x28u);
        call(rt, ctx, 0x08A98C1Cu, {array, 1u});
        const u32 element = word(rt, word(rt, array) + 0x14u);
        const u32 event = frame.at(0x2Cu);
        if (element != first_list) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, first_list)});
        call(rt, ctx, 0x0899C97Cu, {event, arg, self, self + 0x180u, array});
        const u32 object = word(rt, event);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {kReportEvent});
        put(rt, object + 0x18u, 0xAu);
        call(rt, ctx, 0x0897783Cu, {word(rt, arg + 0x14u), event});
        call(rt, ctx, 0x08A5B9ECu, {event});
        call(rt, ctx, 0x08A5B9ECu, {array});
    }
    if (word(rt, self + 0x17Cu) != 0u && word(rt, second_list) != 0u) {
        // This one builds its array at +0x2C and its event at +0x28 (the other block has them the other way round).
        const u32 array = frame.at(0x2Cu);
        call(rt, ctx, 0x08A98C1Cu, {array, 1u});
        const u32 element = word(rt, word(rt, array) + 0x14u);
        const u32 event = frame.at(0x28u);
        if (element != second_list) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, second_list)});
        call(rt, ctx, 0x0899C97Cu, {event, arg, self, self + 0x17Cu, array});
        const u32 object = word(rt, event);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {kReportEvent});
        put(rt, object + 0x18u, 0x14u);
        call(rt, ctx, 0x0897783Cu, {word(rt, arg + 0x14u), event});
        call(rt, ctx, 0x08A5B9ECu, {event});
        call(rt, ctx, 0x08A5B9ECu, {array});
    }
    // The cursor moved since 0x19C last saw it (+0x184 gates the event).
    if (word(rt, self + 0x184u) != 0u && word(rt, self + 0x198u) != word(rt, self + 0x19Cu)) {
        const u32 array = frame.at(0x28u);
        call(rt, ctx, 0x08A98C1Cu, {array, 2u});
        const u32 first = word(rt, word(rt, array) + 0x14u);
        const u32 first_value = frame.at(4u);
        call(rt, ctx, 0x08A85B1Cu, {first_value, word(rt, self + 0x198u)});
        if (first != first_value) call(rt, ctx, 0x08A5BAD8u, {first, word(rt, first_value)});
        call(rt, ctx, 0x08A5B9ECu, {first_value});
        const u32 second = word(rt, word(rt, array) + 0x14u) + 4u;
        const u32 second_value = frame.at(0u);
        call(rt, ctx, 0x08A85B1Cu, {second_value, word(rt, self + 0x19Cu)});
        if (second != second_value) call(rt, ctx, 0x08A5BAD8u, {second, word(rt, second_value)});
        call(rt, ctx, 0x08A5B9ECu, {second_value});
        put(rt, self + 0x19Cu, word(rt, self + 0x198u));
        const u32 event = frame.at(0x2Cu);
        call(rt, ctx, 0x0899C97Cu, {event, arg, self, self + 0x184u, array});
        call(rt, ctx, 0x0897783Cu, {word(rt, arg + 0x14u), event});
        call(rt, ctx, 0x08A5B9ECu, {event});
        call(rt, ctx, 0x08A5B9ECu, {array});
    }
    call(rt, ctx, 0x08A5B9ECu, {second_list});
    call(rt, ctx, 0x08A5B9ECu, {first_list});
}

} // namespace
} // namespace big_089D1908
} // namespace gt::game
GT_DECOMP(0x089D1908u, gt::game::big_089D1908::func_089D1908, gt::ReturnKind::Word);

