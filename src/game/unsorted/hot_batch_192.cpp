// Hot batch 192: twenty-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_192 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
}

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Under the lock at `lock`: acquire `value` (0x08A5BA08 when set), release the previous holder of `slot` (0x08A5B930) and store it;
// the caller tail-calls the unlock (0x08B3457C). v0 is the previous holder (or its release result).
void replace_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 lock, u32 slot, u32 value) {
    call(rt, ctx, 0x08B344E0u, {lock});
    if (value != 0u) call(rt, ctx, 0x08A5BA08u, {value});
    const u32 old = word(rt, slot);
    ctx.gpr[2] = old;
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, slot, value);
}
// Under the lock at self + 0x2B0: 1 when the object at +0x264 exists and its virtual at `slot` answers non-zero.
void locked_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 lock = self + 0x2B0u;
    call(rt, ctx, 0x08B344E0u, {lock});
    const u32 object = word(rt, self + 0x264u);
    u32 result = 1u;
    if (object == 0u) result = 0u;
    else if (call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object}) == 0u) result = 0u;
    call(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[2] = result;
}
// Under the lock at a1 + `lock_offset`: read and clear the flag byte at a1 + `flag_offset`; true when it was set.
bool take_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 lock_offset, u32 flag_offset) {
    const u32 object = ctx.gpr[5];
    call(rt, ctx, 0x08B344E0u, {object + lock_offset});
    const u32 flag = rt.memory().load8(object + flag_offset);
    rt.memory().store8(object + flag_offset, 0u);
    call(rt, ctx, 0x08B3457Cu, {object + lock_offset});
    return flag != 0u;
}
// Destructor body: vtable, 0x08B6534C(self, 0), 0x08B653DC(self), the member at +0x68 released unless it is the inline one at +0x24.
void destroy_with_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CDC1B8u);
    call(rt, ctx, 0x08B6534Cu, {self, 0u});
    call(rt, ctx, 0x08B653DCu, {self});
    const u32 member = word(rt, self + 0x68u);
    ctx.gpr[2] = self + 0x24u;
    if (member != self + 0x24u) {
        if (member != 0u) call(rt, ctx, 0x08B61FC0u, {member});
        put(rt, self + 0x68u, 0u);
    }
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

u32 signed_byte(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_0886F9B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF8E0u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xCu, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_0886FB60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF840u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xCu, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_0886FD0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF868u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xCu, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_0886FEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF890u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xCu, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_08870064(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF8B8u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xCu, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_08871338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF9A0u; G[17] = G[4] + 0xCu; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xCu, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_0887C538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBFE88u; G[17] = G[4] + 0x4u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x4u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x4u, 0u); } G[2] = 0x08CBFEB0u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_08BBB070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC3F08u; G[17] = G[4] + 0x8u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x8u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x8u, 0u); } G[2] = 0x08CBF518u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_08993480(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = 0x08CF442Cu; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; if (G[16] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[17] + 0x144u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[17] + 0x144u, G[16]); G[4] = 0x08CF442Cu; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
void func_08999898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = 0x08CF45FCu; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; if (G[16] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[17] + 0x138u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[17] + 0x138u, G[16]); G[4] = 0x08CF45FCu; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
void func_089B0284(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        replace_holder(rt, ctx, 0x08CF4ACCu, self + 0x54u, ctx.gpr[5]);
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CF4ACCu});
}
void func_089B08E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        replace_holder(rt, ctx, 0x08CF4ACCu, self + 0x48u, ctx.gpr[5]);
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CF4ACCu});
}
void func_08820A54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        replace_holder(rt, ctx, 0x08CE2AE0u, 0x08CE2ADCu, ctx.gpr[4]);
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CE2AE0u});
}
void func_08820B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        replace_holder(rt, ctx, 0x08CE2AE0u, 0x08CE2AD8u, ctx.gpr[4]);
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CE2AE0u});
}
void func_08829598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        replace_holder(rt, ctx, 0x08CE2B64u, 0x08CE2B60u, ctx.gpr[4]);
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CE2B64u});
}
void func_08829604(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        replace_holder(rt, ctx, 0x08CE2B64u, 0x08CE2B5Cu, ctx.gpr[4]);
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CE2B64u});
}
void func_0880A048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CB9C78u; G[17] = G[4] + 0x118u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CB9ED0u; put(rt, G[4] + 0x38u, G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x118u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x118u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A0298Cu); }
void func_0880AEC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBA3A0u; G[17] = G[4] + 0xE8u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBA5D8u; put(rt, G[4] + 0x38u, G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xE8u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xE8u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0896BC0Cu); }
void func_0880BDC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBA148u; G[17] = G[4] + 0xE8u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBA380u; put(rt, G[4] + 0x38u, G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xE8u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xE8u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0896BC0Cu); }
void func_0880F5C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CB97A8u; G[17] = G[4] + 0xE8u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CB99E0u; put(rt, G[4] + 0x38u, G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xE8u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xE8u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0896BC0Cu); }
void func_0897E8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0897E844u); G[4] = 0x08CA3400u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x089833D0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08989764(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x089896CCu); G[4] = 0x08CA39F0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x08983A18u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08989824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x089896CCu); G[4] = 0x08CA39F0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x089833D0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C556D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = sext(G[5] % 0x100u, 8u); G[5] = 0x20u; G[17] = G[4]; G[2] = word(rt, G[4]); G[3] = word(rt, G[2] - 0xCu); G[16] = G[4] + G[3]; G[2] = load8(G[16] + 0x75u); G[4] = G[16]; if (G[2] == 0u) { call_here(rt, ctx, 0x08C5477Cu); G[3] = 1u; store8(G[16] + 0x75u, G[3]); store8(G[16] + 0x74u, G[2]); } store8(G[16] + 0x74u, G[18]); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C6FEE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = sext(G[5] % 0x100u, 8u); G[5] = 0x20u; G[17] = G[4]; G[2] = word(rt, G[4]); G[3] = word(rt, G[2] - 0xCu); G[16] = G[4] + G[3]; G[2] = load8(G[16] + 0x75u); G[4] = G[16]; if (G[2] == 0u) { call_here(rt, ctx, 0x08C5477Cu); G[3] = 1u; store8(G[16] + 0x75u, G[3]); store8(G[16] + 0x74u, G[2]); } store8(G[16] + 0x74u, G[18]); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BC1170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[6]); G[16] = G[5]; G[4] = G[3]; G[5] = 0u; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[5] = G[2]; } G[2] = word(rt, G[16]); put(rt, G[16], G[5]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 4u); target = G[25]; } } G[16] = s0; if (target != 0u) jump(ctx, target); }
// Replaces the holder at a1 with the value its virtual +0xC returns for the object at *a2 (0 when none). When the old holder is set, its virtual +4 is tail-called with a0 = the old holder.
void func_08BC1240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[6]); G[16] = G[5]; G[4] = G[3]; G[5] = 0u; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[5] = G[2]; } G[2] = word(rt, G[16]); put(rt, G[16], G[5]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 4u); target = G[25]; } } G[16] = s0; if (target != 0u) jump(ctx, target); }
// Copies the 8-word block at a2 into each of the a1 entries at a0 (0x20 apart); an entry at address 0 is skipped.
void func_08BBA854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 dest = ctx.gpr[4];
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            u32 block[8];
            for (u32 i = 0u; i < 8u; ++i) block[i] = word(rt, source + 4u * i);
            ctx.gpr[2] = block[0];
            ctx.gpr[3] = block[1];
            for (u32 i = 0u; i < 8u; ++i) put(rt, dest + 4u * i, block[i]);
        }
        dest += 0x20u;
    } while (count != done);
}
// Copies the 8-word block at a2 into each of the a1 entries at a0 (0x20 apart); an entry at address 0 is skipped.
void func_08BBAEA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 dest = ctx.gpr[4];
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            u32 block[8];
            for (u32 i = 0u; i < 8u; ++i) block[i] = word(rt, source + 4u * i);
            ctx.gpr[2] = block[0];
            ctx.gpr[3] = block[1];
            for (u32 i = 0u; i < 8u; ++i) put(rt, dest + 4u * i, block[i]);
        }
        dest += 0x20u;
    } while (count != done);
}
// Copies the 0x20-byte entry at a2 (7 words and a byte) into each of the a1 entries at a0 (0x20 apart); an entry at address 0 is skipped.
void func_08BAC5AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 dest = ctx.gpr[4];
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            u32 block[7];
            for (u32 i = 0u; i < 7u; ++i) block[i] = word(rt, source + 4u * i);
            ctx.gpr[2] = block[0];
            ctx.gpr[3] = block[1];
            for (u32 i = 0u; i < 7u; ++i) put(rt, dest + 4u * i, block[i]);
            ctx.gpr[2] = load8(source + 0x1Cu);
            store8(dest + 0x1Cu, ctx.gpr[2]);
        }
        dest += 0x20u;
    } while (count != done);
}
// Copies the 0x20-byte entry at a2 (7 words and a byte) into each of the a1 entries at a0 (0x20 apart); an entry at address 0 is skipped.
void func_08BAC688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 dest = ctx.gpr[4];
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            u32 block[7];
            for (u32 i = 0u; i < 7u; ++i) block[i] = word(rt, source + 4u * i);
            ctx.gpr[2] = block[0];
            ctx.gpr[3] = block[1];
            for (u32 i = 0u; i < 7u; ++i) put(rt, dest + 4u * i, block[i]);
            ctx.gpr[2] = load8(source + 0x1Cu);
            store8(dest + 0x1Cu, ctx.gpr[2]);
        }
        dest += 0x20u;
    } while (count != done);
}
// Clones the object at a0 into a new 0x20-byte block from 0x08B62344(0x20), with vtable 0x08CC05F8; fields +4..+0x1C are copied. v0 = the new block.
void func_08B9ED30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[16] = source;
        ctx.gpr[4] = 0x20u;
        call_here(rt, ctx, 0x08B62344u);
        const u32 copy = ctx.gpr[2];
        put(rt, copy, 0x08CC05F8u);
        for (u32 offset = 4u; offset <= 0x1Cu; offset += 4u) put(rt, copy + offset, word(rt, source + offset));
        ctx.gpr[3] = word(rt, source + 4u);
    }
}
// Clones the object at a0 into a new 0x20-byte block from 0x08B62344(0x20), with vtable 0x08CC0308; fields +4..+0x1C are copied. v0 = the new block.
void func_08B9ED9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[16] = source;
        ctx.gpr[4] = 0x20u;
        call_here(rt, ctx, 0x08B62344u);
        const u32 copy = ctx.gpr[2];
        put(rt, copy, 0x08CC0308u);
        for (u32 offset = 4u; offset <= 0x1Cu; offset += 4u) put(rt, copy + offset, word(rt, source + offset));
        ctx.gpr[3] = word(rt, source + 4u);
    }
}
void func_08B6543C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        destroy_with_member(rt, ctx);
    }
    tail_call(ctx, 0x08B5D34Cu, {self + 0x6Cu});
}
void func_08B654BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        destroy_with_member(rt, ctx);
    }
    tail_call(ctx, 0x08B5D34Cu, {self + 0x6Cu});
}
void func_08ACD4F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    bool again;
    {
        GuestFrame frame(ctx, 0x10u);
        again = take_flag(rt, ctx, 0x84u, 0xE2u);
    }
    if (again) tail_call(ctx, 0x08B28C74u, {object + 0x58u});
}
void func_08ACD8B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    bool again;
    {
        GuestFrame frame(ctx, 0x10u);
        again = take_flag(rt, ctx, 0x80u, 0xCAu);
    }
    if (again) tail_call(ctx, 0x08B28C74u, {object + 0x54u});
}
// Calls 0x08C1B954(a1 + 0x2C, a2); then 0x08A40C24(a0, v0 + 0x14) when v0 != a1 + 0x30, else 0x08A40C14(a0, 0x08CF6ED8). v0 = a0.
void func_08A40FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 list = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[17] = owner;
        ctx.gpr[16] = list + 0x30u;
        ctx.gpr[4] = list + 0x2Cu;
        ctx.gpr[5] = value;
        call_here(rt, ctx, 0x08C1B954u);
        const u32 end = ctx.gpr[2];
        ctx.gpr[5] = end + 0x14u;
        ctx.gpr[4] = owner;
        if (ctx.gpr[16] != end) {
            call_here(rt, ctx, 0x08A40C24u);
        } else {
            ctx.gpr[5] = 0x08CF6ED8u;
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08A40C14u);
        }
        ctx.gpr[2] = owner;
    }
}
// Calls 0x08C1BB98(a1 + 0x14, a2); then 0x08A40C44(a0, v0 + 0x14) when v0 != a1 + 0x18, else 0x08A40C34(a0, 0x08CF6ED8). v0 = a0.
void func_08A4101C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 list = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[17] = owner;
        ctx.gpr[16] = list + 0x18u;
        ctx.gpr[4] = list + 0x14u;
        ctx.gpr[5] = value;
        call_here(rt, ctx, 0x08C1BB98u);
        const u32 end = ctx.gpr[2];
        ctx.gpr[5] = end + 0x14u;
        ctx.gpr[4] = owner;
        if (ctx.gpr[16] != end) {
            call_here(rt, ctx, 0x08A40C44u);
        } else {
            ctx.gpr[5] = 0x08CF6ED8u;
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08A40C34u);
        }
        ctx.gpr[2] = owner;
    }
}
void func_089BF490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    locked_query(rt, ctx, 0x64u);
}
void func_089BF4FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    locked_query(rt, ctx, 0x68u);
}
// Calls 0x089312DC with a0 = bswap(word +0x2C of *a0) and a1 = bswap(word +0x28), then tail-calls 0x08B3767C(a1, a2, 0x08CA0AAC, v0).
void func_088D5FDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = first;
        ctx.gpr[17] = second;
        const u32 record = word(rt, ctx.gpr[4]);
        ctx.gpr[5] = __builtin_bswap32(word(rt, record + 0x28u));
        ctx.gpr[4] = __builtin_bswap32(word(rt, record + 0x2Cu));
        call_here(rt, ctx, 0x089312DCu);
        result = ctx.gpr[2];
    }
    tail_call(ctx, 0x08B3767Cu, {first, second, 0x08CA0AACu, result});
}
// Calls 0x089312DC with a0 = bswap(word +0x2C of *a0) and a1 = bswap(word +0x28), then tail-calls 0x08B3767C(a1, a2, 0x08CA0AB4, v0).
void func_088D6048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = first;
        ctx.gpr[17] = second;
        const u32 record = word(rt, ctx.gpr[4]);
        ctx.gpr[5] = __builtin_bswap32(word(rt, record + 0x28u));
        ctx.gpr[4] = __builtin_bswap32(word(rt, record + 0x2Cu));
        call_here(rt, ctx, 0x089312DCu);
        result = ctx.gpr[2];
    }
    tail_call(ctx, 0x08B3767Cu, {first, second, 0x08CA0AB4u, result});
}
// One-time setup of the entry at 0x08CE28D8 gated by the byte at 0x08CE28D0: while that byte is 0, 0x08B6441C(flag) decides and, when it answers nonzero, 0x08AA3034(entry), 0x08B64494(flag) and 0x08B77B1C(0x08805CEC) run. v0 = entry.
void func_08805CF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 flag = 0x08CE28D0u;
    const u32 entry = 0x08CE28D8u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = flag;
        if (sext(load8(flag), 8u) == 0u) {
            ctx.gpr[4] = flag;
            call_here(rt, ctx, 0x08B6441Cu);
            const bool go = ctx.gpr[2] != 0u;
            if (go) {
                ctx.gpr[4] = entry;
                call_here(rt, ctx, 0x08AA3034u);
                ctx.gpr[4] = flag;
                call_here(rt, ctx, 0x08B64494u);
                ctx.gpr[4] = 0x08805CECu;
                call_here(rt, ctx, 0x08B77B1Cu);
            }
        }
        ctx.gpr[2] = entry;
    }
}
// One-time setup of the entry at 0x08CF65B0 gated by the byte at 0x08CF65A8: while that byte is 0, 0x08B6441C(flag) decides and, when it answers nonzero, 0x08AA3034(entry), 0x08B64494(flag) and 0x08B77B1C(0x08A2C240) run. v0 = entry.
void func_08A2C248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 flag = 0x08CF65A8u;
    const u32 entry = 0x08CF65B0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = flag;
        if (sext(load8(flag), 8u) == 0u) {
            ctx.gpr[4] = flag;
            call_here(rt, ctx, 0x08B6441Cu);
            const bool go = ctx.gpr[2] != 0u;
            if (go) {
                ctx.gpr[4] = entry;
                call_here(rt, ctx, 0x08AA3034u);
                ctx.gpr[4] = flag;
                call_here(rt, ctx, 0x08B64494u);
                ctx.gpr[4] = 0x08A2C240u;
                call_here(rt, ctx, 0x08B77B1Cu);
            }
        }
        ctx.gpr[2] = entry;
    }
}
// Locks the word at a0 + 8 (0x08B344E0 / 0x08B3457C), calls 0x088619A8(a0 = word +4 of a0, a1 = record +0x7C, a2 = +0x80, a3 = +0x84, t0 = +0x88 when the byte at +0x19 is set) with the record at *a0, then unlocks. v0 = the call's result.
void func_0885BDA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[3] = word(rt, G[16]); G[2] = load8(G[3] + 0x19u); G[8] = 0u; if (G[2] != 0u) G[8] = word(rt, G[3] + 0x88u); G[4] = word(rt, G[16] + 4u); G[7] = word(rt, G[3] + 0x84u); G[5] = word(rt, G[3] + 0x7Cu); G[6] = word(rt, G[3] + 0x80u); call_here(rt, ctx, 0x088619A8u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// Bit a1 of the table at *(a0 + 4) + 0x32C (word a1 >> 5). a2 & 0xFF == 0 clears it and v0 = the stored word; otherwise it is set only for 0 <= a1 < 14, and v0 = the holder word when it is not.
void func_0886B47C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 bit_index = ctx.gpr[5];
    const u32 bit = 1u << (bit_index & 31u);
    const u32 holder = word(rt, ctx.gpr[4] + 4u);
    const u32 address = holder + 0x32Cu + (sra(bit_index, 5u) << 2u);
    if ((ctx.gpr[6] & 0xFFu) == 0u) {
        ctx.gpr[3] = address;
        ctx.gpr[2] = word(rt, address) & ~bit;
        put(rt, address, ctx.gpr[2]);
        return;
    }
    ctx.gpr[2] = holder;
    if (static_cast<s32>(bit_index) < 0) {
        ctx.gpr[3] = sra(bit_index, 5u);
        return;
    }
    ctx.gpr[3] = bit;
    if (bit_index >= 14u) return;
    ctx.gpr[2] = word(rt, address) | bit;
    put(rt, address, ctx.gpr[2]);
}
// While the count at +0x16F4 is positive, calls the virtual +0x20 of the object at +0x4C with that object; when it answers nonzero, zeroes the count and runs 0x0886BAF8(a1). Returns 1 in that case, else 0.
void func_0888244C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    bool done = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = self;
        ctx.gpr[17] = source;
        if (static_cast<s32>(word(rt, self + 0x16F4u)) > 0) {
            const u32 holder = word(rt, self + 0x4Cu);
            if (holder != 0u) {
                const u32 method = word(rt, word(rt, holder) + 0x20u);
                if (call_indirect(rt, ctx, method, {holder}) != 0u) {
                    put(rt, self + 0x16F4u, 0u);
                    ctx.gpr[4] = source;
                    call_here(rt, ctx, 0x0886BAF8u);
                    ctx.gpr[2] = 1u;
                    done = true;
                }
            }
        }
        if (!done) ctx.gpr[2] = 0u;
    }
}
// Calls 0x08890AC0(a0) and then 0x0888F548(a0). v0 is the byte-swapped word at +8 of the first result, plus the word at a0 when the byte-swapped word at +4 of the second result is 0.
void func_08890C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; call_here(rt, ctx, 0x08890AC0u); G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x0888F548u); G[3] = word(rt, G[2] + 4u); G[3] = __builtin_bswap32(G[3]); G[2] = word(rt, G[16] + 8u); if (G[3] != 0u) put(rt, frame.at(0u), G[2]); else { G[3] = word(rt, G[17]); G[2] = __builtin_bswap32(G[2]); G[2] += G[3]; G[2] = __builtin_bswap32(G[2]); put(rt, frame.at(0u), G[2]); } G[2] = word(rt, frame.at(0u)); G[2] = __builtin_bswap32(G[2]); } G[16] = s0; G[17] = s1; }
// For the three entries at a0 + 0x44, 0x48 and 0x4C: a non-null one goes through 0x0888F3E0 and then 0x08B64654.
void func_08891014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        for (u32 index = 0u; index < 3u; ++index) {
            const u32 entry = word(rt, self + 0x44u + 4u * index);
            if (entry != 0u) {
                ctx.gpr[4] = entry;
                call_here(rt, ctx, 0x0888F3E0u);
                ctx.gpr[4] = entry;
                call_here(rt, ctx, 0x08B64654u);
            }
        }
    }
}
// Stores a1 at +0x18 and, when it is set, calls 0x08AF6EA8 with a0 = a1 for the names 0x08CA0A7C, 0x08CA0A8C and 0x08CA0AA0, storing the results at +0x1C, +0x20 and +0x24. v0 = a1.
void func_088C9630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    ctx.gpr[2] = value;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[16] = self;
        put(rt, self + 0x18u, 0u);
        if (value != 0u) {
            put(rt, self + 0x18u, value);
            ctx.gpr[4] = value;
            ctx.gpr[5] = 0x08CA0A7Cu;
            call_here(rt, ctx, 0x08AF6EA8u);
            put(rt, self + 0x1Cu, ctx.gpr[2]);
            ctx.gpr[4] = word(rt, self + 0x18u);
            ctx.gpr[5] = 0x08CA0A8Cu;
            call_here(rt, ctx, 0x08AF6EA8u);
            put(rt, self + 0x20u, ctx.gpr[2]);
            ctx.gpr[4] = word(rt, self + 0x18u);
            ctx.gpr[5] = 0x08CA0AA0u;
            call_here(rt, ctx, 0x08AF6EA8u);
            put(rt, self + 0x24u, ctx.gpr[2]);
        }
    }
}
// 0x088D4768 (a0 = the object, a1 = the call's first argument, a2 = a code; v0 = 1): a code other than -1 is stored in the object's byte +0x7A
// and becomes the value; -1 reads that byte, adds 1, sign-extends it and stores it back, and a value of 3 or more wraps to 0 (also stored). The
// value (sign-extended again) times 40 indexes the object from +0, and 0x08B09298(a1, object + 40 * value) is called.
void func_088D4768(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], argument1 = ctx.gpr[5], code = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 value;
    if (code != 0xFFFFFFFFu) {
        store8(object + 0x7Au, code);
        value = code;
    } else {
        value = sext(load8(object + 0x7Au) + 0x1u, 8u);
        store8(object + 0x7Au, value);
        if (static_cast<s32>(value) >= 3) {
            value = 0u;
            store8(object + 0x7Au, 0u);
        }
    }
    const u32 entry = sext(value, 8u);
    call_set(rt, ctx, 0x08B09298u, {argument1, object + 0x28u * entry});
    ctx.gpr[2] = 0x1u;
}
// When a1 >= 0 and 0x088D9F80 returns a value above a1 (signed) and the word at a0 + 0x14C is nonzero, tail-calls 0x088F8D58(that word, a1). Otherwise v0 = 0.
void func_088DA5F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 limit = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = limit;
        ctx.gpr[17] = self;
        if (static_cast<s32>(limit) >= 0) {
            call_here(rt, ctx, 0x088D9F80u);
            const bool above = static_cast<s32>(limit) < static_cast<s32>(ctx.gpr[2]);
            ctx.gpr[2] = above ? 1u : 0u;
            if (above) {
                const u32 next = word(rt, self + 0x14Cu);
                ctx.gpr[2] = next;
                ctx.gpr[5] = limit;
                ctx.gpr[4] = next;
                tail = next != 0u;
            }
        }
        if (!tail) ctx.gpr[2] = 0u;
    }
    if (tail) jump(ctx, 0x088F8D58u);
}
void func_088DC718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4] + 0x640u); call_here(rt, ctx, 0x088E4AA8u); if (G[2] == 0u) { G[2] = word(rt, G[16] + 0x130u); store16(G[2] + 0xAu, 0u); } else { G[3] = word(rt, G[16] + 0x130u); G[2] = load16(G[3] + 0x10u); store16(G[3] + 0xAu, G[2]); } G[2] = word(rt, G[16] + 0x640u); G[5] = 0xBu; G[6] = 1u; G[7] = 0u; G[4] = G[2]; tail = G[2] != 0u; } G[16] = s0; if (tail) jump(ctx, 0x088E4360u); }
void func_088E0B78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4] + 0x5E8u; G[16] = G[4]; G[2] = word(rt, G[4] + 0x5D0u); G[4] = G[17]; bool skip = false; if (G[2] != 0u) { G[2] = word(rt, G[16] + 0x5D4u); G[5] = G[18]; skip = G[2] != 0u; } if (!skip) { call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = word(rt, G[16] + 0x5D4u); G[5] = G[18]; } G[4] = G[2]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x088F9E38u); }
void func_088E5C1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4]); G[16] = G[3] + 0x4C0u; G[2] = word(rt, G[16] + 0x10u); G[17] = G[6]; if (G[2] != G[6]) { G[2] = word(rt, G[16] + 0xCu); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B35254u); put(rt, G[16] + 0xCu, 0u); put(rt, G[16] + 0x10u, 0u); } G[4] = G[17]; if (G[17] != 0u) { call_here(rt, ctx, 0x08B2B5E0u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, G[17]); } } } G[16] = s0; G[17] = s1; }
void func_088E66C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]) + 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); G[3] = G[2]; if (G[2] != 0u) { G[2] = 1u; store8(G[3] + 7u, G[2]); } G[4] = word(rt, G[16]) + 0xECu; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16]; call_here(rt, ctx, 0x088E511Cu); G[2] = (G[2] ^ 1u) % 0x100u; } G[16] = s0; }
void func_088EABC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA0u); G[16] = G[5] % 0x100u; call_here(rt, ctx, G[2]); G[6] = G[16]; bool hit = G[2] != 0u; if (!hit) { G[4] = word(rt, G[17] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x38u); G[5] = word(rt, G[17] + 0xA8u); call_here(rt, ctx, G[2]); G[3] = 0u; hit = G[2] != 0u; } if (hit) { put(rt, G[17] + 0x560u, 0u); G[3] = 2u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_088EC13C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[3] = word(rt, G[2] + 0xA4u); G[16] = G[4]; call_here(rt, ctx, G[3]); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x44u); call_here(rt, ctx, G[2]); G[4] = G[16]; G[3] = 5u; if (G[2] != 0u) put(rt, G[16] + 0x56Cu, 0u); else { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x10u); call_here(rt, ctx, G[3]); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; }
void func_088F2078(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC3B48u; G[17] = G[4] + 8u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x088F1C98u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, G[2]); put(rt, G[16] + 8u, 0u); } put(rt, G[17] + 4u, 0u); G[2] = 0x08CBF518u; put(rt, G[16], G[2]); } G[16] = s0; G[17] = s1; }
void func_08906038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[5] = 1u; G[16] = G[4]; call_here(rt, ctx, 0x08905FD8u); G[4] = G[16]; G[1] = 0x42C80000u; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[5] = 1u; call_here(rt, ctx, 0x08905EB4u); G[4] = G[16]; G[5] = 1u; call_here(rt, ctx, 0x08905F54u); ctx.fpr[12] = -ctx.fpr[20]; G[4] = G[16]; G[5] = 1u; call_here(rt, ctx, 0x08905EB4u); G[4] = G[16]; G[5] = 1u; } G[16] = s0; ctx.fpr[20] = f20; jump(ctx, 0x08905F54u); }
void func_089176EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = word(rt, G[5] + 4u); G[5] = frame.at(0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x58u); call_here(rt, ctx, G[3]); ctx.fpr[1] = float_at(rt, frame.at(4u)); ctx.fpr[2] = float_at(rt, frame.at(8u)); ctx.fpr[0] = float_at(rt, frame.at(0u)); put_float(rt, G[16] + 4u, ctx.fpr[1]); put_float(rt, G[16], ctx.fpr[0]); put_float(rt, G[16] + 8u, ctx.fpr[2]); } else { put(rt, G[16], 0u); put(rt, G[16] + 4u, 0u); put(rt, G[16] + 8u, 0u); } G[2] = G[16]; } G[16] = s0; }
void func_08931E54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[5] = G[16]; G[6] = 0x23u; call_here(rt, ctx, 0x089364ACu); G[5] = 0xFFFFFFFFu; G[4] = G[17]; G[6] = G[2]; G[7] = G[3]; if (G[2] == G[5] && G[3] == G[5]) G[8] = 0u; else { call_here(rt, ctx, 0x08931D70u); G[8] = G[2]; } G[2] = G[8]; } G[16] = s0; G[17] = s1; }
void func_08931FF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = G[7]; G[16] = G[6]; call_here(rt, ctx, 0x08931B20u); call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[6] = G[16]; G[7] = G[17]; G[8] = frame.at(0u); call_here(rt, ctx, 0x08936748u); G[3] = 0u; if (G[2] != 0u) { put(rt, G[18] + 0x18u, G[2]); G[3] = 1u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08947AD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 8u); G[2] = sext(load16(G[3] + 0x58Eu), 16u); ctx.fpr[1] = float_at(rt, G[3] + 0x580u); ctx.fpr[0] = float_at(rt, G[3] + 0x57Cu); ctx.fpr[4] = std::bit_cast<float>(G[2]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(G[2])); G[2] = 0x08CF0000u; G[1] = 0x38DBC304u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[3] = float_at(rt, 0x08CF2EA4u); ctx.fpr[5] = float_at(rt, G[3] + 0x534u); ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[2]; G[1] = 0x3F800000u; ctx.fpr[4] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[1]; ctx.fpr[2] = ctx.fpr[0] + ctx.fpr[3]; ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[3]; ctx.fpr[0] = ctx.fpr[5] / ctx.fpr[0]; if (ctx.fpr[4] < ctx.fpr[0]) ctx.fpr[0] = ctx.fpr[4]; }
void func_0894F5D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[17] = word(rt, G[4] + 0xCu); G[18] = word(rt, G[4] + 8u); G[17] += 0x1430u; G[5] = G[17]; call_here(rt, ctx, 0x08945664u); ctx.fpr[1] = float_at(rt, G[18] + 0x53Cu); G[1] = 0x3DCCCCCDu; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[4] = G[16]; G[5] = G[17]; G[6] = ctx.fpr[1] < ctx.fpr[0] ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x0895FFBCu); }
void func_089B5D48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[3] = 0u; G[2] = word(rt, G[4] + 0x124u); G[17] = G[5]; if (G[2] != 0u) { G[3] = word(rt, G[2] + 0xF4u); G[16] = 0u; if (G[3] != 0u) for (;;) { G[2] = word(rt, G[3] + 0xE0u) % 0x2000u / 0x1000u * 0x1000u; G[4] = G[3]; if (G[2] == 0u) { const bool eq = G[16] == G[17]; G[16] += 1u; if (eq) break; } call_here(rt, ctx, 0x08968A38u); G[3] = G[2]; if (G[2] == 0u) break; } } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
// 0x089C1A1C (a0 = the object, a1 = a source box, f12 = a value): the object's word +0xCC is cleared; unless a1 is the object's box at +0xB0
// its four floats (0, 4, 8, 0xC) are copied there (the 0xC one first, the 0 one last). f12 goes to +0xC0, a four-word box at sp takes (0, 0, -1,
// -1) — the float with bits 0xBF800000 — and unless the object's box at +0xD0 is that sp box, the box gets -1 at +0xC, +0xD0 is cleared and
// +4 and +8 get 0 and -1.
void func_089C1A1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], source = ctx.gpr[5];
    const float amount = ctx.fpr[12];
    GuestFrame frame(ctx, 0x10u);
    const u32 rectangle = object + 0xB0u;
    const float empty = std::bit_cast<float>(0xBF800000u);
    put(rt, object + 0xCCu, 0u);
    if (rectangle != source) {
        const float w = float_at(rt, source + 0xCu);
        const float x = float_at(rt, source);
        const float y = float_at(rt, source + 0x4u);
        const float z = float_at(rt, source + 0x8u);
        put_float(rt, rectangle + 0xCu, w);
        put_float(rt, rectangle + 0x4u, y);
        put_float(rt, rectangle + 0x8u, z);
        put_float(rt, rectangle, x);
    }
    put_float(rt, object + 0xC0u, amount);
    const u32 scratch = frame.at(0u);
    put(rt, scratch, 0u);
    put(rt, scratch + 0x4u, 0u);
    put_float(rt, scratch + 0x8u, empty);
    put_float(rt, scratch + 0xCu, empty);
    const u32 default_box = object + 0xD0u;
    if (default_box != scratch) {
        put_float(rt, default_box + 0xCu, empty);
        put(rt, object + 0xD0u, 0u);
        put(rt, default_box + 0x4u, 0u);
        put_float(rt, default_box + 0x8u, empty);
    }
    // the asm's v0 still holds object + 0xB0
    ctx.gpr[2] = rectangle;
}
void func_089C66F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[7] = frame.at(4u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = frame.at(0u); call_here(rt, ctx, 0x089C6610u); G[5] = 0x08CF6ED8u; G[4] = G[16]; if (G[2] == 0u) call_here(rt, ctx, 0x08A44960u); else { G[6] = word(rt, frame.at(4u)); G[7] = load8(frame.at(0u)); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A44D9Cu); } G[2] = G[16]; } G[16] = s0; }
void func_089C6AB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCD338u; G[3] = G[4] + 0x240u; G[5] = G[4] + 0x4D0u; G[16] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[4] = G[3]; if (G[3] != G[5]) { G[2] = word(rt, G[16] + 0x240u); G[3] = word(rt, G[2]); call_here(rt, ctx, G[3]); } } G[4] = G[16] + 0x208u; call_here(rt, ctx, 0x08B22AF0u); G[4] = G[16]; call_here(rt, ctx, 0x08978B04u); G[4] = G[16]; G[5] = 0x4D0u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
void func_089E1674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[16] = G[5]; G[5] = 0x08C8D41Cu; G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B20920u); G[4] = G[17]; G[5] = word(rt, G[16] + 0x1B0u); G[5] = (G[5] >> 9) % 2u; call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B85EB8u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089E16E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[16] = G[5]; G[5] = 0x08C8D42Cu; G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B20920u); G[4] = G[17]; G[5] = word(rt, G[16] + 0x1B0u); G[5] = (G[5] >> 8) % 2u; call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B85EB8u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089E174C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[16] = G[5]; G[5] = 0x08C8D42Cu; G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B20920u); G[4] = G[17]; G[5] = word(rt, G[16] + 0x1B0u); G[5] = (G[5] >> 7) % 2u; call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B85EB8u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A08384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[16] = G[5]; G[5] = 0x08C8DDACu; G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B20920u); G[4] = G[17]; G[5] = word(rt, G[16] + 0x1A0u); G[5] = (G[5] >> 6) % 4u; call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B85EB8u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A0B114(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; for (std::uint32_t off = 0u; off < 0x10u; off += 4u) { ctx.fpr[1] = float_at(rt, G[4] + off); ctx.fpr[0] = float_at(rt, G[5] + off); if (off == 8u) G[2] = 1u; if (!(ctx.fpr[1] == ctx.fpr[0])) { G[2] = 0u; return; } } G[2] = 1u; }
void func_08A17698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = 0x08CF6278u; G[3] = sext(load8(0x08CF6278u), 8u); G[4] = G[16]; if (G[3] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[4] = G[16]; if (G[2] != 0u) { G[2] = 0x08CF6280u; put(rt, G[2] + 4u, G[2]); put(rt, 0x08CF6280u, G[2]); call_here(rt, ctx, 0x08B64494u); G[4] = 0x08A17704u; call_here(rt, ctx, 0x08B77B1Cu); } } G[2] = 0x08CF6280u; } G[16] = s0; G[17] = s1; }
void func_08A18874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B2E05Cu); G[7] = G[3]; G[3] = word(rt, G[16] + 0x284u); G[6] = G[2]; G[4] = G[16]; G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[5] = G[16] + 0x260u; bool st = G[2] != 0u; if (!st && G[3] == G[7]) { G[2] = word(rt, G[16] + 0x280u); G[2] = G[6] < G[2] ? 1u : 0u; st = G[2] != 0u; } if (st) { G[2] = word(rt, G[16] + 0x288u); G[3] = word(rt, G[16] + 0x28Cu); put(rt, G[16] + 0x6Cu, G[5]); store16(G[16] + 0x262u, G[2]); store16(G[16] + 0x264u, G[3]); } } G[16] = s0; jump(ctx, 0x08B21A4Cu); }
void func_08A2DED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBE590u; put(rt, G[16], G[2]); G[2] = word(rt, 0x08CF6648u); G[4] = 8u; if (G[2] == 0u) { call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B0ACDCu); G[3] = 1u; G[2] = 0x08CF0000u; put(rt, 0x08CF6648u, G[16]); store8(0x08CF664Cu, G[3]); } } G[16] = s0; G[17] = s1; }
void func_08A39BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x124u; G[18] = G[6]; G[17] = G[5]; G[16] = G[4] + 0x14u; G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x08C1B56Cu); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A501E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x80460007u; G[3] = G[5]; G[4] = G[5]; G[17] = G[9]; G[5] = frame.at(0u); G[16] = G[7]; put(rt, G[9], G[2]); G[2] = 0u; if (G[3] != 0u) { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[7])) * static_cast<std::int32_t>(G[8]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); put(rt, frame.at(0u), G[6]); G[2] = ctx.lo; put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08B0C650u); if (G[16] == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = G[2]; } else { ctx.lo = G[2] / G[16]; ctx.hi = G[2] % G[16]; } put(rt, G[17], 0u); G[2] = ctx.lo; } } G[16] = s0; G[17] = s1; }
void func_08A8A9DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[6] = 0u; G[7] = 0xBCB00000u; G[17] = word(rt, G[4] + 0x1Cu); G[16] = word(rt, G[4] + 0x18u); G[5] = G[17]; G[4] = G[16]; call_here(rt, ctx, 0x08B71C58u); G[4] = G[16]; G[5] = G[17]; G[6] = 0u; G[7] = 0x3CB00000u; G[3] = 1u; if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x08B71B30u); G[3] = static_cast<std::int32_t>(G[2]) < 0 ? 0u : 1u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_08A9C70C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x4Cu; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0xCu; G[5] = G[17]; call_here(rt, ctx, 0x08C2FA50u); G[16] += 0x10u; G[4] = G[18]; G[17] = 0u; if (G[16] != G[2]) G[17] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AA1C8C (a0 = the object, a2 = the low word, a3 = the high word): the eight bytes at sp hold the 64-bit pair (a3 << 32 | a2), most
// significant byte first (the bit index runs from 0x38 down to 0); the bytes beyond 32 bits come from a3 arithmetically shifted, the others from
// a2 (a logical shift; the ORed `a3 << 1` term shifted up by the complement only sets bits the byte store drops). The object's virtual +0x10C is
// then called with (object, sp, 8).
void func_08AA1C8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], low_word = ctx.gpr[6], high_word = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 bytes = frame.at(0u);
    const u32 doubled = high_word << 1;
    for (u32 index = 0; index < 8u; ++index) {
        const u32 bit = 0x38u - 0x8u * index;
        u32 packed = (doubled << (~bit & 31u)) | (low_word >> (bit & 31u));
        if ((bit & 0x20u) != 0u) packed = static_cast<u32>(static_cast<s32>(high_word) >> (bit & 31u));
        store8(bytes + index, packed);
    }
    const u32 handler = word(rt, word(rt, object) + 0x10Cu);
    call_set(rt, ctx, handler, {object, bytes, 0x8u});
}
void func_08AA5E24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[8] = G[6]; G[9] = G[7]; G[13] = G[4]; G[10] = 0u; G[11] = G[7] << 1; G[12] = 8u; do { G[5] = G[10] << 3; G[4] = ~G[5]; G[4] = G[11] << (G[4] % 32u); G[2] = G[8] >> (G[5] % 32u); G[6] = G[5] % 0x40u / 0x20u * 0x20u; G[2] |= G[4]; G[3] = G[9] >> (G[5] % 32u); G[7] = G[10] + frame.at(0u); if (G[6] != 0u) G[2] = G[3]; G[10] += 1u; store8(G[7], G[2]); } while (G[10] != G[12]); G[5] = frame.at(0u); G[4] = G[13]; G[6] = 8u; call_here(rt, ctx, 0x08AA5D2Cu); } }
void func_08AC41F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[1] = 0x40400000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[2] = 0xFFFFFFFFu; G[16] = G[4]; put_float(rt, G[4] + 0x10u, ctx.fpr[0]); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); store8(G[4] + 5u, 0u); put(rt, G[4], 0u); put(rt, G[4] + 8u, G[2]); store8(G[4] + 4u, 0u); put_float(rt, G[4] + 0xCu, ctx.fpr[0]); call_here(rt, ctx, 0x08B1ECC8u); G[5] = G[2]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1EDE0u); G[4] = G[16] + 0x9DCu; call_here(rt, ctx, 0x08AC2E7Cu); G[4] = G[16] + 0xC94u; } G[16] = s0; jump(ctx, 0x08AC30ACu); }
void func_08ACA30C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x80001000u; G[17] = G[5]; G[16] = G[6]; if (G[5] != 0u && G[6] != 0u) { call_here(rt, ctx, 0x08ABDD54u); G[4] = G[17]; G[5] = G[16]; G[6] = 0x08CB49A4u; G[7] = 0x08CB49ACu; G[8] = G[2]; call_here(rt, ctx, 0x08B3767Cu); G[2] = 0u; } } G[16] = s0; G[17] = s1; }
void func_08ACB548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x60u; G[16] = G[4]; G[4] = G[18]; G[17] = G[5]; call_here(rt, ctx, 0x08B34888u); G[4] = G[16]; call_here(rt, ctx, 0x08ACB484u); G[3] = word(rt, G[16]); put(rt, G[16] + 0x94u, G[17]); put(rt, G[16] + 0x90u, 0u); G[2] = word(rt, G[3] + 0x1Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = 1u; store8(G[16] + 0x8Cu, G[3]); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
void func_08AD2108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = G[4] + 0x2A4u; G[3] = sext(load16(G[9] + 6u), 16u); if (static_cast<std::int32_t>(G[3]) < 0) return; G[2] = G[3] << 7; G[3] <<= 2; G[2] -= G[3]; G[2] += G[9]; G[8] = G[2] + 0xCu; while (G[8] != 0u) { G[6] = sext(load16(G[8] + 0xEu), 16u); G[4] = load8(G[8] + 0x59u); G[5] = load8(G[8] + 0x58u); G[3] = G[6] << 7; G[2] = G[6] << 2; G[7] = G[4] % 2u; G[3] -= G[2]; G[4] <<= 1; G[3] += G[9]; G[4] |= G[7]; G[5] <<= 1; store8(G[8] + 0x58u, G[5]); store8(G[8] + 0x59u, G[4]); G[8] = G[3] + 0xCu; if (static_cast<std::int32_t>(G[6]) < 0) break; } }
void func_08AD34E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 4u); G[17] = G[4]; if (static_cast<std::int32_t>(G[2]) > 0) { G[18] = 0u; G[4] = word(rt, G[17]); for (;;) { G[16] = G[18] << 5; G[18] += 1u; G[4] += G[16]; call_here(rt, ctx, 0x08AB93B4u); G[2] = word(rt, G[17]) + G[16]; store8(G[2] + 0x10u, 0u); G[3] = word(rt, G[17] + 4u); G[3] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; if (G[3] == 0u) break; G[4] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AD8A84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = load8(G[4]); G[6] = sext(G[2], 8u); if (G[6] != 0u) { G[3] = sext(load8(G[5]), 8u); if (G[3] != 0u && G[6] == G[3]) { for (;;) { G[4] += 1u; G[2] = load8(G[4]); G[6] = sext(G[2], 8u); G[5] += 1u; if (G[6] == 0u) break; G[3] = sext(load8(G[5]), 8u); if (G[3] == 0u || G[6] != G[3]) break; } } } G[2] = sext(G[2] % 0x100u, 8u); G[3] = 0u; if (G[2] == 0u) { G[2] = sext(load8(G[5]), 8u); G[3] = G[2] < 1u ? 1u : 0u; } G[2] = G[3]; }
void func_08AE1F58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[3] = static_cast<std::int32_t>(G[4]) < -0x80 ? 1u : 0u; G[2] = 0x80u; G[4] = static_cast<std::int32_t>(G[4]) < 0x80 ? G[4] : 0x80u; G[6] = static_cast<std::int32_t>(G[5]) < -0x80 ? 1u : 0u; if (G[3] != 0u) { G[4] = 0xFFFFFF80u; G[2] = 0x80u; } G[17] = static_cast<std::int32_t>(G[5]) < 0x80 ? G[5] : 0x80u; if (G[6] != 0u) G[17] = 0xFFFFFF80u; call_here(rt, ctx, 0x08ADFC5Cu); G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08ADFC5Cu); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08AE1EE4u); } G[16] = s0; G[17] = s1; }
void func_08AE4A90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); G[19] = G[8]; G[18] = G[7]; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08AE4A7Cu); G[3] = sext(load16(G[17] + 0x18u), 16u); G[4] = G[16]; G[5] = frame.at(0u); put(rt, frame.at(0xCu), G[18]); put(rt, frame.at(0x10u), G[19]); put(rt, frame.at(4u), G[2]); put(rt, frame.at(8u), G[3]); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08AE3828u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AE4AFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[4]; G[16] = G[7]; call_here(rt, ctx, 0x08AE4A7Cu); G[3] = G[2]; if (G[16] != 0u) { G[2] = 2u; put(rt, frame.at(0u), G[2]); G[2] = 1u; put(rt, frame.at(4u), G[3]); put(rt, frame.at(8u), G[2]); } else { G[2] = 4u; put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); put(rt, frame.at(8u), 0u); } G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08AE39C4u); } G[16] = s0; G[17] = s1; }
void func_08AEC1A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = 0x08D41AD0u; G[3] = word(rt, G[16] + 0x494u); if (G[3] != 0u) { G[2] = word(rt, G[16] + 0x49Cu); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7A9E0u); G[3] = 0xFFFFFFFFu; put(rt, G[16] + 0x49Cu, G[3]); } call_here(rt, ctx, 0x08B84698u); G[3] = word(rt, G[16] + 0x4B0u); G[4] = G[3]; if (G[3] != 0u) { call_here(rt, ctx, 0x08AD85C8u); put(rt, G[16] + 0x4B0u, 0u); } } } G[16] = s0; }
void func_08B08754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD4u); G[16] = G[5]; call_here(rt, ctx, G[2]); G[4] = 0u; G[5] = 0x10u; G[3] = G[17] + 0x20u; do { G[2] = word(rt, G[3] + 0xCu); G[4] += 1u; if (G[2] == G[16]) { put(rt, G[3] + 0xCu, 0u); put(rt, G[3] + 0x10u, 0u); } G[3] += 8u; } while (G[4] != G[5]); G[2] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[2] + 0xD8u); } G[16] = s0; G[17] = s1; jump(ctx, G[25]); }
void func_08B09A10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x08D473C0u; call_here(rt, ctx, 0x08B344E0u); G[4] = 0x08D473C0u; G[3] = word(rt, G[16]); G[2] = G[3] + 0xD4u; put(rt, G[3] + 0xD4u, 0u); put(rt, G[2] + 0x28u, 0u); for (std::uint32_t off = 4u; off <= 0x24u; off += 4u) put(rt, G[2] + off, 0u); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
void func_08B0B2E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = G[4]; G[16] = G[6]; G[8] = 0x08B0B870u; G[2] = word(rt, G[4] + 0xCu); G[7] = 0x10u; G[4] = G[5]; G[6] = __builtin_bswap32(G[2]); G[5] = G[3] + 0x20u; call_here(rt, ctx, 0x08B77C14u); G[3] = G[2]; G[2] = 0u; if (G[3] != 0u) { if (G[16] != 0u) { G[2] = word(rt, G[3] + 8u); G[2] = __builtin_bswap32(G[2]); put(rt, G[16], G[2]); } G[2] = word(rt, G[3] + 4u); G[2] = __builtin_bswap32(G[2]); } } G[16] = s0; }
void func_08B10F7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x08D47468u; G[3] = load8(0x08D47494u); if (G[3] != 0u) { call_here(rt, ctx, 0x08B34888u); G[4] = 0x08D4745Cu; G[5] = G[16] + 4u; call_here(rt, ctx, 0x08B1FCD4u); G[4] = 0x08D47468u; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B34B24u); }
void func_08B1ABB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = load8(G[4]); G[6] = 0x08C90000u; if (G[3] == 0u) { G[5] = 0u; G[2] = G[5]; return; } G[2] = 0x08C9316Cu + G[3]; G[3] = sext(load8(G[2]), 8u); G[5] = 0u; G[2] = G[3]; if (G[3] == 0u) { G[2] = G[5]; return; } for (;;) { G[4] += G[2]; G[2] = load8(G[4]); G[3] = 0x08C9316Cu; G[5] += 1u; G[3] = G[2] + G[3]; if (G[2] == 0u) { G[2] = G[5]; return; } G[2] = sext(load8(G[3]), 8u); if (G[2] == 0u) { G[2] = G[5]; return; } } }
void func_08B1BC20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = word(rt, G[4]); G[9] = 0x55555556u; G[3] = G[6] + 1u; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[9]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[8] = G[4]; G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 31); G[7] = word(rt, G[8] + 4u); put(rt, G[8] + 8u, G[6]); G[5] = ctx.hi; G[5] -= G[4]; G[2] = G[5] << 1; G[2] += G[5]; G[5] = G[3] - G[2]; G[4] = G[5] + 1u; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[4]) >> 31); put(rt, G[8], G[5]); if (G[5] == G[7]) { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[4])) * static_cast<std::int32_t>(G[9]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); G[3] = ctx.hi; G[3] -= G[2]; G[2] = G[3] << 1; G[2] += G[3]; G[2] = G[4] - G[2]; put(rt, G[8], G[2]); } }
void func_08B21B8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD9538u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 4u; call_here(rt, ctx, 0x08B28DCCu); G[4] = G[16] + 0x34u; G[5] = G[16]; put(rt, G[16] + 0x2Cu, 0u); put(rt, G[16] + 0x30u, 0u); call_here(rt, ctx, 0x08C4FB18u); G[4] = G[16] + 0x40u; call_here(rt, ctx, 0x08C4FB30u); G[2] = 0x08D68B7Cu; put(rt, G[16] + 0x60u, G[2]); put(rt, G[16] + 0x6Cu, 0u); put(rt, G[16] + 0x5Cu, G[2]); put(rt, G[16] + 0x64u, 0u); put(rt, G[16] + 0x68u, 0u); } G[16] = s0; }
void func_08B2FF20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDA720u; G[16] = G[4]; put(rt, G[4], G[2]); put(rt, 0x08D69160u, 0u); call_here(rt, ctx, 0x08B35214u); G[4] = G[2]; G[17] = G[2]; call_here(rt, ctx, 0x08B344E0u); G[4] = 0x964Cu; G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08B2F1B4u); G[4] = 0u; call_here(rt, ctx, 0x08B35238u); G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16] + 0x8FCu; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B28DC4u); }
void func_08B32460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; put(rt, G[4] + 4u, 0u); G[3] = word(rt, 0x08CE0C84u); G[4] = G[3]; if (static_cast<std::int32_t>(G[3]) >= 0) call_here(rt, ctx, 0x08C7AEE8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08C7AEF0u); const bool neg = static_cast<std::int32_t>(G[2]) < 0; G[2] = word(rt, frame.at(0u)); if (!neg && G[2] != 0u) call_here(rt, ctx, 0x08C7AED8u); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08B323E4u); call_here(rt, ctx, 0x08C7AE40u); } G[16] = s0; }
void func_08B3252C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[3] = load8(0x08D6916Cu); G[16] = G[4]; if (G[3] != 0u) { call_here(rt, ctx, 0x08B324CCu); G[4] = G[16]; call_here(rt, ctx, 0x08B322A0u); G[4] = 0x08D690FCu; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08D69110u; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08D69124u; tail = true; } } G[16] = s0; if (tail) jump(ctx, 0x08B2EE2Cu); }
void func_08B3F7CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[5] + 0x10u; G[2] = load8(G[3]) | (load8(G[3] + 1u) << 8) | (load8(G[3] + 2u) << 16) | (load8(G[3] + 3u) << 24); G[6] = G[4] + 0x10u; G[12] = load16(G[5]); G[13] = load16(G[5] + 2u); G[10] = load16(G[5] + 4u); store8(G[6], G[2]); store8(G[6] + 1u, G[2] >> 8); store8(G[6] + 2u, G[2] >> 16); store8(G[6] + 3u, G[2] >> 24); G[7] = load8(G[3] + 4u); G[11] = load16(G[5] + 6u); G[8] = load16(G[5] + 0xCu); store8(G[6] + 4u, G[7]); G[9] = load16(G[5] + 0xEu); G[7] = load16(G[5] + 8u); G[2] = load8(G[3] + 5u); G[3] = load16(G[5] + 0xAu); store16(G[4], G[12]); store8(G[6] + 5u, G[2]); store16(G[4] + 2u, G[13]); store16(G[4] + 4u, G[10]); store16(G[4] + 6u, G[11]); store16(G[4] + 8u, G[7]); store16(G[4] + 0xAu, G[3]); store16(G[4] + 0xCu, G[8]); store16(G[4] + 0xEu, G[9]); }
void func_08B4043C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x12Cu; G[16] = G[4]; G[4] = G[18]; G[17] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0x8DCu; call_here(rt, ctx, 0x08B3F2B8u); G[5] = G[2]; G[4] = G[17]; G[16] = 0u; if (G[2] != 0u) { G[16] = 1u; call_here(rt, ctx, 0x08B3E7FCu); } G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B47C50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[17] = G[5]; put(rt, G[4] + 4u, 0u); G[4] += 0xCu; put(rt, G[16] + 8u, 0u); call_here(rt, ctx, 0x08B1FDA4u); G[2] = 0u; G[3] = 0u; put(rt, G[16] + 0x40u, G[2]); G[2] = 1u; put(rt, G[16] + 0x44u, G[3]); put(rt, G[16] + 0x28u, G[17]); put(rt, G[16] + 0x18u, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x20u, 0u); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x38u, 0u); store8(G[16] + 0x3Cu, 0u); } G[16] = s0; G[17] = s1; }
void func_08B59210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x5Cu); G[3] = G[5] << 24; G[5] += 1u; G[10] = G[4]; put(rt, G[2], G[3]); G[5] <<= 24; G[7] = G[2] + 4u; G[8] = 0u; G[9] = 4u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[2] >>= 8; G[3] >>= 8; G[4] >>= 8; G[2] |= G[5]; G[3] |= G[5]; G[4] |= G[5]; G[8] += 1u; put(rt, G[7], G[2]); G[6] += 0x10u; put(rt, G[7] + 4u, G[3]); put(rt, G[7] + 8u, G[4]); G[7] += 0xCu; } while (G[8] != G[9]); put(rt, G[10] + 0x5Cu, G[7]); }
void func_08B62E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[6]; G[3] = 0x10u; G[7] = word(rt, G[4]); G[6] = word(rt, G[6]); put(rt, frame.at(8u), G[3]); G[2] = word(rt, G[7] + 0x18u); put(rt, frame.at(0u), 0u); G[7] = frame.at(0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(0xCu), 0u); call_here(rt, ctx, G[2]); G[3] = 6u; G[2] = word(rt, frame.at(4u)) % 8u / 2u * 2u; G[4] = 0u; if (G[2] == G[3]) { G[2] = word(rt, frame.at(0u)); G[4] = 1u; put(rt, G[16], G[2]); } G[2] = G[4]; } G[16] = s0; }
void func_08B8509C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x78u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[4] = G[16]; G[3] = 1u; if (G[2] == 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x90u); call_here(rt, ctx, G[2]); G[4] = G[16]; G[3] = 1u; if (G[2] == 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xACu); call_here(rt, ctx, G[2]); G[3] = G[2] != 0u ? 1u : 0u; } } G[2] = G[3]; } G[16] = s0; }
void func_08BAA70C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[12] = G[5]; if (G[5] != G[4]) { G[9] = G[4]; G[11] = G[4]; do { G[10] = G[6] + 0xA0u; G[7] = G[6]; G[8] = G[9]; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[10]); G[2] = word(rt, G[7]); put(rt, G[8], G[2]); G[3] = word(rt, G[6] + 0xA8u); put(rt, G[9] + 0xA8u, G[3]); G[9] = G[11] + 0xACu; G[11] = G[9]; } while (G[12] != G[9]); } }
void func_08BAC354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[10] = G[4]; G[11] = G[5]; G[9] = G[6]; if (G[4] != G[5]) for (;;) { if (G[9] != 0u) { G[2] = word(rt, G[10]); G[3] = word(rt, G[10] + 4u); G[4] = word(rt, G[10] + 8u); G[5] = word(rt, G[10] + 0xCu); G[6] = word(rt, G[10] + 0x10u); G[7] = word(rt, G[10] + 0x14u); G[8] = word(rt, G[10] + 0x18u); put(rt, G[9], G[2]); put(rt, G[9] + 4u, G[3]); put(rt, G[9] + 8u, G[4]); put(rt, G[9] + 0xCu, G[5]); put(rt, G[9] + 0x10u, G[6]); put(rt, G[9] + 0x14u, G[7]); put(rt, G[9] + 0x18u, G[8]); G[2] = load8(G[10] + 0x1Cu); store8(G[9] + 0x1Cu, G[2]); } G[10] += 0x20u; if (G[11] == G[10]) { G[9] += 0x20u; break; } G[9] += 0x20u; } G[2] = G[9]; }
void func_08BBAE34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[11] = G[4]; G[12] = G[5]; G[10] = G[6]; if (G[4] != G[5]) for (;;) { if (G[10] != 0u) { G[2] = word(rt, G[11]); G[3] = word(rt, G[11] + 4u); G[4] = word(rt, G[11] + 8u); G[5] = word(rt, G[11] + 0xCu); G[6] = word(rt, G[11] + 0x10u); G[7] = word(rt, G[11] + 0x14u); G[8] = word(rt, G[11] + 0x18u); G[9] = word(rt, G[11] + 0x1Cu); put(rt, G[10], G[2]); put(rt, G[10] + 4u, G[3]); put(rt, G[10] + 8u, G[4]); put(rt, G[10] + 0xCu, G[5]); put(rt, G[10] + 0x10u, G[6]); put(rt, G[10] + 0x14u, G[7]); put(rt, G[10] + 0x18u, G[8]); put(rt, G[10] + 0x1Cu, G[9]); } G[11] += 0x20u; if (G[12] == G[11]) { G[10] += 0x20u; break; } G[10] += 0x20u; } G[2] = G[10]; }
void func_08BDB52C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = word(rt, G[4] - 4u); G[8] = word(rt, G[4] - 8u); G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u; G[3] = G[4] - 8u; bool shift = G[2] != 0u; if (!shift && G[7] == G[9]) { G[2] = G[6] < G[8] ? 1u : 0u; shift = G[2] != 0u; } if (shift) for (;;) { put(rt, G[4], G[8]); G[10] = G[3] - 8u; put(rt, G[4] + 4u, G[9]); G[4] = G[3]; G[9] = word(rt, G[3] - 4u); G[8] = word(rt, G[3] - 8u); G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u; G[5] = G[6] < G[8] ? 1u : 0u; const bool more = G[2] != 0u || (G[7] == G[9] && G[5] != 0u); if (!more) break; G[3] = G[10]; } put(rt, G[4], G[6]); put(rt, G[4] + 4u, G[7]); }
void func_08BDFB18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = G[6]; if (G[5] != G[4]) { G[3] = G[4]; G[16] = G[4]; G[17] = G[6] + 4u; do { G[2] = load16(G[18]); G[4] = G[3] + 4u; G[5] = G[17]; store16(G[3], G[2]); call_here(rt, ctx, 0x08BDF848u); G[3] = G[16] + 0x10u; G[16] = G[3]; } while (G[19] != G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BE95AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[8] = frame.at(0u); G[5] = 0u; G[6] = 0u; G[7] = 0u; G[16] = G[4]; put_float(rt, frame.at(0x10u), ctx.fpr[12]); call_here(rt, ctx, 0x0896A35Cu); G[1] = 0xBF000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = float_at(rt, frame.at(0u)); G[4] = G[16]; G[6] = frame.at(0x10u); ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[0]; ctx.fpr[0] = float_at(rt, frame.at(0x10u)); G[5] = 0u; G[7] = 0u; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; G[8] = 0u; put_float(rt, frame.at(0x10u), ctx.fpr[1]); call_here(rt, ctx, 0x0896A9C4u); } G[16] = s0; }
void func_08BE9618(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[7] = frame.at(0u); G[5] = 0u; G[6] = 0u; G[8] = 0u; G[16] = G[4]; put_float(rt, frame.at(0x10u), ctx.fpr[12]); call_here(rt, ctx, 0x0896A35Cu); G[1] = 0xBF000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = float_at(rt, frame.at(0u)); G[4] = G[16]; G[5] = frame.at(0x10u); ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[0]; ctx.fpr[0] = float_at(rt, frame.at(0x10u)); G[6] = 0u; G[7] = 0u; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; G[8] = 0u; put_float(rt, frame.at(0x10u), ctx.fpr[1]); call_here(rt, ctx, 0x0896A9C4u); } G[16] = s0; }
void func_08C4B0D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[11] = G[5]; G[9] = G[6]; if (G[4] != G[5]) { G[8] = G[4]; for (;;) { if (G[9] != 0u) { G[6] = G[4]; G[7] = G[9]; G[10] = G[4] + 0x70u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[10]); } G[8] += 0x70u; if (G[8] == G[11]) { G[9] += 0x70u; break; } G[9] += 0x70u; G[4] = G[8]; } } G[2] = G[9]; }
void func_08C512F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[16] = G[5]; while (G[16] != 0u) { G[5] = word(rt, G[16] + 0xCu); G[4] = G[18]; call_here(rt, ctx, 0x08C512F4u); G[2] = word(rt, G[16] + 0x14u); G[17] = word(rt, G[16] + 8u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[4] = G[16]; call_here(rt, ctx, 0x08B35254u); G[16] = G[17]; } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C55664(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 8u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B65660u); G[2] = 0x08CDB188u; put(rt, G[17] + 8u, G[2]); G[2] = 0x08CDB174u; store8(G[16] + 0x74u, 0u); put(rt, G[16] + 0x84u, 0u); put(rt, G[17], G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x70u, 0u); store8(G[16] + 0x75u, 0u); put(rt, G[16] + 0x78u, 0u); put(rt, G[16] + 0x7Cu, 0u); put(rt, G[16] + 0x80u, 0u); } G[16] = s0; G[17] = s1; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_192
} // namespace gt::game

#define HOT192(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_192::name, gt::ReturnKind::kind)
HOT192(0x0886F9B4u, func_0886F9B4, Word);
HOT192(0x0886FB60u, func_0886FB60, Word);
HOT192(0x0886FD0Cu, func_0886FD0C, Word);
HOT192(0x0886FEB8u, func_0886FEB8, Word);
HOT192(0x08870064u, func_08870064, Word);
HOT192(0x08871338u, func_08871338, Word);
HOT192(0x0887C538u, func_0887C538, Word);
HOT192(0x08BBB070u, func_08BBB070, Word);
HOT192(0x08993480u, func_08993480, Word);
HOT192(0x08999898u, func_08999898, Word);
HOT192(0x089B0284u, func_089B0284, Word);
HOT192(0x089B08E4u, func_089B08E4, Word);
HOT192(0x08820A54u, func_08820A54, Word);
HOT192(0x08820B68u, func_08820B68, Word);
HOT192(0x08829598u, func_08829598, Word);
HOT192(0x08829604u, func_08829604, Word);
// HOT192(0x0880A048u, func_0880A048, Word);  // no comparable synthetic case yet
// HOT192(0x0880AEC4u, func_0880AEC4, Word);  // no comparable synthetic case yet
// HOT192(0x0880BDC8u, func_0880BDC8, Word);  // no comparable synthetic case yet
HOT192(0x0880F5C8u, func_0880F5C8, Word);
// HOT192(0x0897E8DCu, func_0897E8DC, Word);  // no comparable synthetic case yet
// HOT192(0x08989764u, func_08989764, Word);  // no comparable synthetic case yet
// HOT192(0x08989824u, func_08989824, Word);  // no comparable synthetic case yet
HOT192(0x08C556D0u, func_08C556D0, Word);
HOT192(0x08C6FEE4u, func_08C6FEE4, Word);
// HOT192(0x08BC1170u, func_08BC1170, Word);  // no comparable synthetic case yet
// HOT192(0x08BC1240u, func_08BC1240, Word);  // no comparable synthetic case yet
HOT192(0x08BBA854u, func_08BBA854, Word);
HOT192(0x08BBAEA0u, func_08BBAEA0, Word);
HOT192(0x08BAC5ACu, func_08BAC5AC, Word);
HOT192(0x08BAC688u, func_08BAC688, Word);
HOT192(0x08B9ED30u, func_08B9ED30, Word);
HOT192(0x08B9ED9Cu, func_08B9ED9C, Word);
HOT192(0x08B6543Cu, func_08B6543C, Word);
HOT192(0x08B654BCu, func_08B654BC, Word);
HOT192(0x08ACD4F0u, func_08ACD4F0, Word);
HOT192(0x08ACD8B4u, func_08ACD8B4, Word);
HOT192(0x08A40FB0u, func_08A40FB0, Word);
HOT192(0x08A4101Cu, func_08A4101C, Word);
HOT192(0x089BF490u, func_089BF490, Word);
HOT192(0x089BF4FCu, func_089BF4FC, Word);
HOT192(0x088D5FDCu, func_088D5FDC, Word);
HOT192(0x088D6048u, func_088D6048, Word);
HOT192(0x08805CF4u, func_08805CF4, Word);
HOT192(0x08A2C248u, func_08A2C248, Word);
// HOT192(0x0885BDA8u, func_0885BDA8, Word);  // no comparable synthetic case yet
HOT192(0x0886B47Cu, func_0886B47C, Word);
HOT192(0x0888244Cu, func_0888244C, Word);
// HOT192(0x08890C5Cu, func_08890C5C, Word);  // no comparable synthetic case yet
HOT192(0x08891014u, func_08891014, Word);
HOT192(0x088C9630u, func_088C9630, Word);
HOT192(0x088D4768u, func_088D4768, Word);
HOT192(0x088DA5F4u, func_088DA5F4, Word);
// HOT192(0x088DC718u, func_088DC718, Word);  // no comparable synthetic case yet
// HOT192(0x088E0B78u, func_088E0B78, Word);  // no comparable synthetic case yet
HOT192(0x088E5C1Cu, func_088E5C1C, Word);
// HOT192(0x088E66C0u, func_088E66C0, Word);  // no comparable synthetic case yet
// HOT192(0x088EABC8u, func_088EABC8, Word);  // no comparable synthetic case yet
// HOT192(0x088EC13Cu, func_088EC13C, Word);  // no comparable synthetic case yet
HOT192(0x088F2078u, func_088F2078, Word);
HOT192(0x08906038u, func_08906038, Word);
// HOT192(0x089176ECu, func_089176EC, Word);  // no comparable synthetic case yet
HOT192(0x08931E54u, func_08931E54, Word);
HOT192(0x08931FF0u, func_08931FF0, Word);
HOT192(0x08947AD8u, func_08947AD8, Float);
HOT192(0x0894F5D0u, func_0894F5D0, Word);
HOT192(0x089B5D48u, func_089B5D48, Word);
HOT192(0x089C1A1Cu, func_089C1A1C, Word);
// HOT192(0x089C66F4u, func_089C66F4, Word);  // no comparable synthetic case yet
// HOT192(0x089C6AB4u, func_089C6AB4, Word);  // no comparable synthetic case yet
HOT192(0x089E1674u, func_089E1674, Word);
HOT192(0x089E16E0u, func_089E16E0, Word);
HOT192(0x089E174Cu, func_089E174C, Word);
HOT192(0x08A08384u, func_08A08384, Word);
HOT192(0x08A0B114u, func_08A0B114, Word);
HOT192(0x08A17698u, func_08A17698, Word);
HOT192(0x08A18874u, func_08A18874, Word);
HOT192(0x08A2DED0u, func_08A2DED0, Word);
HOT192(0x08A39BE0u, func_08A39BE0, Word);
HOT192(0x08A501E4u, func_08A501E4, Word);
HOT192(0x08A8A9DCu, func_08A8A9DC, Word);
// HOT192(0x08A9C70Cu, func_08A9C70C, Word);  // no comparable synthetic case yet
HOT192(0x08AA1C8Cu, func_08AA1C8C, Word);
// HOT192(0x08AA5E24u, func_08AA5E24, Word);  // no comparable synthetic case yet
HOT192(0x08AC41F4u, func_08AC41F4, Word);
HOT192(0x08ACA30Cu, func_08ACA30C, Word);
// HOT192(0x08ACB548u, func_08ACB548, Word);  // no comparable synthetic case yet
// HOT192(0x08AD2108u, func_08AD2108, Word);  // no comparable synthetic case yet
HOT192(0x08AD34E0u, func_08AD34E0, Word);
HOT192(0x08AD8A84u, func_08AD8A84, Word);
HOT192(0x08AE1F58u, func_08AE1F58, Word);
HOT192(0x08AE4A90u, func_08AE4A90, Word);
HOT192(0x08AE4AFCu, func_08AE4AFC, Word);
// HOT192(0x08AEC1A4u, func_08AEC1A4, Word);  // no comparable synthetic case yet
HOT192(0x08B08754u, func_08B08754, Word);
HOT192(0x08B09A10u, func_08B09A10, Word);
HOT192(0x08B0B2E0u, func_08B0B2E0, Word);
HOT192(0x08B10F7Cu, func_08B10F7C, Word);
HOT192(0x08B1ABB0u, func_08B1ABB0, Word);
HOT192(0x08B1BC20u, func_08B1BC20, Word);
HOT192(0x08B21B8Cu, func_08B21B8C, Word);
HOT192(0x08B2FF20u, func_08B2FF20, Word);
// HOT192(0x08B32460u, func_08B32460, Word);  // no comparable synthetic case yet
// HOT192(0x08B3252Cu, func_08B3252C, Word);  // no comparable synthetic case yet
HOT192(0x08B3F7CCu, func_08B3F7CC, Word);
HOT192(0x08B4043Cu, func_08B4043C, Word);
HOT192(0x08B47C50u, func_08B47C50, Word);
HOT192(0x08B59210u, func_08B59210, Word);
HOT192(0x08B62E34u, func_08B62E34, Word);
HOT192(0x08B8509Cu, func_08B8509C, Word);
HOT192(0x08BAA70Cu, func_08BAA70C, Word);
// HOT192(0x08BAC354u, func_08BAC354, Word);  // no comparable synthetic case yet
HOT192(0x08BBAE34u, func_08BBAE34, Word);
HOT192(0x08BDB52Cu, func_08BDB52C, Word);
HOT192(0x08BDFB18u, func_08BDFB18, Word);
HOT192(0x08BE95ACu, func_08BE95AC, Word);
HOT192(0x08BE9618u, func_08BE9618, Word);
// HOT192(0x08C4B0D0u, func_08C4B0D0, Word);  // no comparable synthetic case yet
HOT192(0x08C512F4u, func_08C512F4, Word);
HOT192(0x08C55664u, func_08C55664, Word);
