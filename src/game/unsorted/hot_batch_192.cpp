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
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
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

// Destructor step of a node whose vtable is 0x08CBF8E0 (link member at +0xC): destroys the next node (its destructor,
// a1 = this link member), clears the link, sets the base vtable 0x08CBF428 and tail-jumps to 0x08B64654.
// v0 = the base vtable on the jump; v1 = 0 without a next node, else the callee's v1.
void func_0886F9B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0xCu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CBF8E0u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0xCu);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        ctx.gpr[2] = 0x08CBF428u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// func_0886F9B4 with other constants:
void func_0887AC44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x4u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CBFDA8u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0x4u);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0x4u, 0u);
        }
        ctx.gpr[2] = 0x08CBFDE8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
void func_08880808(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0xCu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CC12A0u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0xCu);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        ctx.gpr[2] = 0x08CBF428u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
void func_08BB922C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x8u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CC3BF8u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0x8u);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0x8u, 0u);
        }
        ctx.gpr[2] = 0x08CBF518u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
void func_08BBA5F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x8u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CC3F38u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0x8u);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0x8u, 0u);
        }
        ctx.gpr[2] = 0x08CBF518u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Destructor step of a node whose vtable is 0x08CBF840 (link member at +0xC): destroys the next node (its destructor,
// a1 = this link member), clears the link, sets the base vtable 0x08CBF428 and tail-jumps to 0x08B64654.
// v0 = the base vtable on the jump; v1 = 0 without a next node, else the callee's v1.
void func_0886FB60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0xCu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CBF840u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0xCu);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        ctx.gpr[2] = 0x08CBF428u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Destructor step of a node whose vtable is 0x08CBF868 (link member at +0xC): destroys the next node (its destructor,
// a1 = this link member), clears the link, sets the base vtable 0x08CBF428 and tail-jumps to 0x08B64654.
// v0 = the base vtable on the jump; v1 = 0 without a next node, else the callee's v1.
void func_0886FD0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0xCu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CBF868u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0xCu);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        ctx.gpr[2] = 0x08CBF428u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Destructor step of a node whose vtable is 0x08CBF890 (link member at +0xC): destroys the next node (its destructor,
// a1 = this link member), clears the link, sets the base vtable 0x08CBF428 and tail-jumps to 0x08B64654.
// v0 = the base vtable on the jump; v1 = 0 without a next node, else the callee's v1.
void func_0886FEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0xCu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CBF890u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0xCu);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        ctx.gpr[2] = 0x08CBF428u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Destructor step of a node whose vtable is 0x08CBF8B8 (link member at +0xC): destroys the next node (its destructor,
// a1 = this link member), clears the link, sets the base vtable 0x08CBF428 and tail-jumps to 0x08B64654.
// v0 = the base vtable on the jump; v1 = 0 without a next node, else the callee's v1.
void func_08870064(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0xCu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CBF8B8u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0xCu);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        ctx.gpr[2] = 0x08CBF428u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Destructor step of a node whose vtable is 0x08CBF9A0 (link member at +0xC): destroys the next node (its destructor,
// a1 = this link member), clears the link, sets the base vtable 0x08CBF428 and tail-jumps to 0x08B64654.
// v0 = the base vtable on the jump; v1 = 0 without a next node, else the callee's v1.
void func_08871338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0xCu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CBF9A0u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0xCu);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        ctx.gpr[2] = 0x08CBF428u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Destructor step of a node whose vtable is 0x08CBFE88 (link member at +0x4): destroys the next node (its destructor,
// a1 = this link member), clears the link, sets the base vtable 0x08CBFEB0 and tail-jumps to 0x08B64654.
// v0 = the base vtable on the jump; v1 = 0 without a next node, else the callee's v1.
void func_0887C538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x4u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CBFE88u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0x4u);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0x4u, 0u);
        }
        ctx.gpr[2] = 0x08CBFEB0u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Destructor step of a node whose vtable is 0x08CC3F08 (link member at +0x8): destroys the next node (its destructor,
// a1 = this link member), clears the link, sets the base vtable 0x08CBF518 and tail-jumps to 0x08B64654.
// v0 = the base vtable on the jump; v1 = 0 without a next node, else the callee's v1.
void func_08BBB070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x8u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CC3F08u);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0x8u);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0x8u, 0u);
        }
        ctx.gpr[2] = 0x08CBF518u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Holder swap under the lock 0x08CF442C: replace_holder on the object's +0x144 with a1, then tail-call the unlock 0x08B3457C.
void func_08993480(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        replace_holder(rt, ctx, 0x08CF442Cu, self + 0x144u, value);
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CF442Cu});
}
// Holder swap under the lock 0x08CF45FC: replace_holder on the object's +0x138 with a1, then tail-call the unlock 0x08B3457C.
void func_08999898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        replace_holder(rt, ctx, 0x08CF45FCu, self + 0x138u, value);
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CF45FCu});
}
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
// Destructor step of a node (vtable 0x08CB97A8, second vtable 0x08CB99E0 at +0x38, link member at +0xE8): destroys the next node,
// clears the link and tail-jumps to 0x0896BC0C (no base vtable is stored). v0 = 0x08CB99E0 without a next node, else the callee's v0.
void func_0880F5C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0xE8u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        put(rt, self, 0x08CB97A8u);
        ctx.gpr[2] = 0x08CB99E0u;
        put(rt, self + 0x38u, ctx.gpr[2]);
        const u32 next = word(rt, link + 4u);
        ctx.gpr[3] = next;
        ctx.gpr[4] = next;
        if (next != 0u) {
            const u32 vtable = word(rt, next);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable);
            ctx.gpr[5] = word(rt, self + 0xE8u);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, link + 4u, 0u);
            put(rt, self + 0xE8u, 0u);
        }
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x0896BC0Cu);
}
void func_0897E8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0897E844u); G[4] = 0x08CA3400u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x089833D0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08989764(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x089896CCu); G[4] = 0x08CA39F0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x08983A18u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08989824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x089896CCu); G[4] = 0x08CA39F0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x089833D0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Sets the byte at +0x74 of the sub-object (this + the offset word at vtable - 0xC) to the low byte of a1. The first time
// (flag byte +0x75 = 0) it calls 0x08C5477C with a1 = 0x20 and sets the flag to 1. v0 = this on every path.
void func_08C556D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = sext(ctx.gpr[5] % 0x100u, 8u);
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[5] = 0x20u;
        const u32 vtable = word(rt, self);
        ctx.gpr[3] = word(rt, vtable - 0xCu);
        const u32 object = self + ctx.gpr[3];
        ctx.gpr[4] = object;
        const u32 flag = load8(object + 0x75u);
        ctx.gpr[2] = flag;
        if (flag == 0u) {
            call_here(rt, ctx, 0x08C5477Cu);
            ctx.gpr[3] = 1u;
            store8(object + 0x75u, ctx.gpr[3]);
            store8(object + 0x74u, ctx.gpr[2]);
        }
        store8(object + 0x74u, value);
        ctx.gpr[2] = self;
    }
}
// Sets the byte at +0x74 of the sub-object (this + the offset word at vtable - 0xC) to the low byte of a1. The first time
// (flag byte +0x75 = 0) it calls 0x08C5477C with a1 = 0x20 and sets the flag to 1. v0 = this on every path.
void func_08C6FEE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = sext(ctx.gpr[5] % 0x100u, 8u);
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[5] = 0x20u;
        const u32 vtable = word(rt, self);
        ctx.gpr[3] = word(rt, vtable - 0xCu);
        const u32 object = self + ctx.gpr[3];
        ctx.gpr[4] = object;
        const u32 flag = load8(object + 0x75u);
        ctx.gpr[2] = flag;
        if (flag == 0u) {
            call_here(rt, ctx, 0x08C5477Cu);
            ctx.gpr[3] = 1u;
            store8(object + 0x75u, ctx.gpr[3]);
            store8(object + 0x74u, ctx.gpr[2]);
        }
        store8(object + 0x74u, value);
        ctx.gpr[2] = self;
    }
}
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
// 0x088DC718 (a0 = the object): through 0x088E4AA8 on the object's word +0x640; then the 16-bit field at +0xA of the record at +0x130
// is cleared, or takes the 16-bit field at +0x10 when that call returned non-zero. A non-zero +0x640 is tail-called through
// 0x088E4360 with a1 = 0xB, a2 = 1, a3 = 0; a zero one returns with v0 = 0.
void func_088DC718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4] + 0x640u); call_here(rt, ctx, 0x088E4AA8u); if (G[2] == 0u) { G[2] = word(rt, G[16] + 0x130u); store16(G[2] + 0xAu, 0u); } else { G[3] = word(rt, G[16] + 0x130u); G[2] = load16(G[3] + 0x10u); store16(G[3] + 0xAu, G[2]); } G[2] = word(rt, G[16] + 0x640u); G[5] = 0xBu; G[6] = 1u; G[7] = 0u; G[4] = G[2]; tail = G[2] != 0u; } G[16] = s0; if (tail) jump(ctx, 0x088E4360u); }
// 0x088E0B78 (a0 = the object, a1 = a value kept as is): unless the object's word +0x5D0 is zero and +0x5D4 is zero, the record at
// +0x5E8 is released through 0x08B344E0 and 0x08B3457C. Then the object's +0x5D4 word is the result, tail-called through 0x088F9E38 as a0.
void func_088E0B78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4] + 0x5E8u; G[16] = G[4]; G[2] = word(rt, G[4] + 0x5D0u); G[4] = G[17]; bool skip = false; if (G[2] != 0u) { G[2] = word(rt, G[16] + 0x5D4u); G[5] = G[18]; skip = G[2] != 0u; } if (!skip) { call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = word(rt, G[16] + 0x5D4u); G[5] = G[18]; } G[4] = G[2]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x088F9E38u); }
// 0x088E5C1C (a0 = a pointer to the object's part, a2 = a value): the pair at +0xC and +0x10 of the record at +0x4C0 (of the
// object's part) is left alone when +0x10 already equals a2. Otherwise a non-zero +0xC is released through 0x08B35254 and the pair
// cleared; then a non-zero a2 is stored with the result of 0x08B2B5E0(a2) at +0xC.
void func_088E5C1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[3] = word(rt, ctx.gpr[4]);
        const u32 record = ctx.gpr[3] + 0x4C0u;
        ctx.gpr[2] = word(rt, record + 0x10u);
        if (ctx.gpr[2] != value) {
            ctx.gpr[2] = word(rt, record + 0xCu);
            ctx.gpr[4] = ctx.gpr[2];
            if (ctx.gpr[2] != 0u) {
                call_here(rt, ctx, 0x08B35254u);
                put(rt, record + 0xCu, 0u);
                put(rt, record + 0x10u, 0u);
            }
            ctx.gpr[4] = value;
            if (value != 0u) {
                call_here(rt, ctx, 0x08B2B5E0u);
                put(rt, record + 0xCu, ctx.gpr[2]);
                put(rt, record + 0x10u, value);
            }
        }
    }
}
// 0x088E66C0 (a0 = a pointer to the object's part): under the lock at the part's +0xEC (0x08B344E0, released by 0x08B3457C), the
// object's virtual +0x50 is called with -1; a non-zero answer gets its byte +7 set to 1. Then 0x088E511C(self) gives the result,
// returned as 0 or 1 (inverted).
void func_088E66C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]) + 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); G[3] = G[2]; if (G[2] != 0u) { G[2] = 1u; store8(G[3] + 7u, G[2]); } G[4] = word(rt, G[16]) + 0xECu; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16]; call_here(rt, ctx, 0x088E511Cu); G[2] = (G[2] ^ 1u) % 0x100u; } G[16] = s0; }
// 0x088EABC8 (a0 = the object, a1 = a value whose low byte is used): virtual +0xA0 of the part at +0x538, called with the byte, decides;
// when it answers zero, virtual +0x38 of the same part is called with a1 = the word +0xA8. A non-zero answer clears the word at +0x560
// and returns 2; otherwise 0.
void func_088EABC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA0u); G[16] = G[5] % 0x100u; call_here(rt, ctx, G[2]); G[6] = G[16]; bool hit = G[2] != 0u; if (!hit) { G[4] = word(rt, G[17] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x38u); G[5] = word(rt, G[17] + 0xA8u); call_here(rt, ctx, G[2]); G[3] = 0u; hit = G[2] != 0u; } if (hit) { put(rt, G[17] + 0x560u, 0u); G[3] = 2u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
// 0x088EC13C (a0 = the object): virtual +0xA4 of the object runs first. Then virtual +0x44 of the object's part at +0x538 decides:
// non-zero clears the word at +0x56C and returns 5; zero calls the object's virtual +0x10 and returns 0.
void func_088EC13C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[3] = word(rt, G[2] + 0xA4u); G[16] = G[4]; call_here(rt, ctx, G[3]); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x44u); call_here(rt, ctx, G[2]); G[4] = G[16]; G[3] = 5u; if (G[2] != 0u) put(rt, G[16] + 0x56Cu, 0u); else { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x10u); call_here(rt, ctx, G[3]); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; }
// 0x088F2078 (a0 = the object): stores the vtable 0x08CC3B48 at the object, runs 0x088F1C98 on it, then, when the handler at +0xC
// is set, calls the handler's virtual (a0 = the handler's object, a1 = the word +0x8, which is cleared) and clears +0xC.
// Finally the object's word becomes 0x08CBF518.
void func_088F2078(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CC3B48u;
        put(rt, self, ctx.gpr[2]);
        call_here(rt, ctx, 0x088F1C98u);
        const u32 record = self + 0x8u;
        const u32 handler_slot = record + 0x4u;
        const u32 handler = word(rt, handler_slot);
        ctx.gpr[3] = handler;
        ctx.gpr[4] = handler;
        if (handler != 0u) {
            ctx.gpr[3] = word(rt, handler);
            ctx.gpr[2] = word(rt, ctx.gpr[3]);
            ctx.gpr[5] = word(rt, self + 0x8u);
            call_here(rt, ctx, ctx.gpr[2]);
            put(rt, self + 0x8u, 0u);
            put(rt, handler_slot, 0u);
        }
        ctx.gpr[2] = 0x08CBF518u;
        put(rt, self, ctx.gpr[2]);
    }
}
// 0x08906038 (a0 = the object, f12 = a value): calls 0x08905FD8 (a0, a1 = 1), 0x08905EB4 (a0, a1 = 1, f12 = 100.0), 0x08905F54
// (a0, a1 = 1), 0x08905EB4 (a0, a1 = 1, f12 = minus the value), then tail-calls 0x08905F54 (a0, a1 = 1). The caller's f20 is kept.
void func_08906038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float value = ctx.fpr[12];
    const float saved_f20 = ctx.fpr[20];
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0x10u), bits_of(saved_f20));
        ctx.fpr[20] = value;
        ctx.gpr[5] = 1u;
        call_here(rt, ctx, 0x08905FD8u);
        ctx.gpr[4] = self;
        ctx.fpr[12] = std::bit_cast<float>(0x42C80000u);
        ctx.gpr[5] = 1u;
        call_here(rt, ctx, 0x08905EB4u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 1u;
        call_here(rt, ctx, 0x08905F54u);
        ctx.fpr[12] = -ctx.fpr[20];
        ctx.gpr[4] = self;
        ctx.gpr[5] = 1u;
        call_here(rt, ctx, 0x08905EB4u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 1u;
    }
    ctx.fpr[20] = saved_f20;
    tail_call(ctx, 0x08905F54u, {});
}
// 0x089176EC (a0 = the object, a1 = a holder): when the holder's word +4 is a source object, the source's virtual +0x58 fills three
// floats in the frame (a1 = the frame), and the object's three floats (+0, +4, +8) get them. Otherwise the three words are zeroed.
// Returns the object.
void func_089176EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = word(rt, G[5] + 4u); G[5] = frame.at(0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x58u); call_here(rt, ctx, G[3]); ctx.fpr[1] = float_at(rt, frame.at(4u)); ctx.fpr[2] = float_at(rt, frame.at(8u)); ctx.fpr[0] = float_at(rt, frame.at(0u)); put_float(rt, G[16] + 4u, ctx.fpr[1]); put_float(rt, G[16], ctx.fpr[0]); put_float(rt, G[16] + 8u, ctx.fpr[2]); } else { put(rt, G[16], 0u); put(rt, G[16] + 4u, 0u); put(rt, G[16] + 8u, 0u); } G[2] = G[16]; } G[16] = s0; }
// 0x08931E54 (a0 = the object, a1 = a value): 0x089363FC(a0, a1) gives a handle; 0x089364AC(handle, a1, 0x23) returns a pair (v0, v1).
// A pair of -1, -1 gives 0 (t0 = 0); otherwise 0x08931D70(object, -1, the pair, t0) decides. Returns t0.
void func_08931E54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x089363FCu);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[5] = value;
        ctx.gpr[6] = 0x23u;
        call_here(rt, ctx, 0x089364ACu);
        ctx.gpr[5] = 0xFFFFFFFFu;
        ctx.gpr[4] = self;
        ctx.gpr[6] = ctx.gpr[2];
        ctx.gpr[7] = ctx.gpr[3];
        // The beq's delay slot sets t0 = 0 whenever v0 is -1.
        if (ctx.gpr[2] == 0xFFFFFFFFu) ctx.gpr[8] = 0u;
        if (ctx.gpr[2] != 0xFFFFFFFFu || ctx.gpr[3] != 0xFFFFFFFFu) {
            call_here(rt, ctx, 0x08931D70u);
            ctx.gpr[8] = ctx.gpr[2];
        }
        ctx.gpr[2] = ctx.gpr[8];
    }
}
// 0x08931FF0 (a0 = the object, a1..a3 = values): 0x08931B20 runs on the arguments; 0x089363FC(a0) gives a handle that 0x08936748 takes
// with a2, a3 and t0 = the frame. A non-zero result is stored at the object's +0x18 and the function returns 1; zero returns 0.
void func_08931FF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value2 = ctx.gpr[6];
    const u32 value3 = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x20u);
        call_here(rt, ctx, 0x08931B20u);
        call_here(rt, ctx, 0x089363FCu);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[6] = value2;
        ctx.gpr[7] = value3;
        ctx.gpr[8] = frame.at(0u);
        call_here(rt, ctx, 0x08936748u);
        ctx.gpr[3] = 0u;
        if (ctx.gpr[2] != 0u) {
            put(rt, self + 0x18u, ctx.gpr[2]);
            ctx.gpr[3] = 1u;
        }
        ctx.gpr[2] = ctx.gpr[3];
    }
}
// 0x08947AD8 (a0 = the object, leaf): f0 = min(1.0, b / ((s * k) / (c + (s * k + c)))), where s = (the float at +0x57C + the float at
// +0x580) * (the signed half at +0x58E), k = 0x38DBC304, c = the float at 0x08CF2EA4 and b = the float at +0x534. The object's part is
// the word at +8, left in v1.
void func_08947AD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 part = word(rt, ctx.gpr[4] + 8u);
    ctx.gpr[3] = part;
    ctx.gpr[2] = sext(load16(part + 0x58Eu), 16u);
    const float scale = static_cast<float>(static_cast<std::int32_t>(ctx.gpr[2]));
    const float sum = float_at(rt, part + 0x57Cu) + float_at(rt, part + 0x580u);
    const float k = std::bit_cast<float>(0x38DBC304u);
    const float c = float_at(rt, 0x08CF2EA4u);
    const float product = sum * scale * k;
    const float sum_with_c = product + c;
    const float denominator = c + sum_with_c;
    float ratio = float_at(rt, part + 0x534u) / (product / denominator);
    if (1.0f < ratio) ratio = 1.0f;
    // the registers the asm leaves behind
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[1] = 0x38DBC304u;
    ctx.fpr[1] = k;
    ctx.fpr[2] = sum_with_c;
    ctx.fpr[3] = denominator;
    ctx.fpr[4] = 1.0f;
    ctx.fpr[5] = float_at(rt, part + 0x534u);
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[0] = ratio;
}
// 0x0894F5D0 (a0 = the object): 0x08945664 runs on the object's word +0xC plus 0x1430 (passed as a1). Then a2 = 1 when the float at the
// object's word +8 (+0x53C) is below 0.1, else 0; the tail call goes to 0x0895FFBC with a0 = the object and a1 = that part.
void func_0894F5D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 part = word(rt, self + 0xCu) + 0x1430u;
    const u32 owner = word(rt, self + 0x8u);
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[5] = part;
        call_here(rt, ctx, 0x08945664u);
        ctx.fpr[1] = float_at(rt, owner + 0x53Cu);
        ctx.gpr[1] = 0x3DCCCCCDu;
        ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
        ctx.gpr[4] = self;
        ctx.gpr[5] = part;
        ctx.gpr[6] = ctx.fpr[1] < ctx.fpr[0] ? 1u : 0u;
    }
    tail_call(ctx, 0x0895FFBCu, {});
}
// 0x089B5D48 (a0 = the object, a1 = a limit): follows the object's chain from the word at +0x124 then +0xF4. For each object whose word
// +0xE0 lacks bit 0x1000 the count (from 0) is checked against the limit: at the limit it stops, otherwise it counts and calls
// 0x08968A38(object), whose non-zero result is the next object. Returns the last object (0 when the chain is empty).
void func_089B5D48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 limit = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[3] = 0u;
        ctx.gpr[2] = word(rt, self + 0x124u);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[3] = word(rt, ctx.gpr[2] + 0xF4u);
            if (ctx.gpr[3] != 0u) {
                u32 count = 0u;
                for (;;) {
                    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xE0u) & 0x1000u;
                    ctx.gpr[4] = ctx.gpr[3];
                    if (ctx.gpr[2] == 0u) {
                        const bool at_limit = count == limit;
                        count += 1u;
                        if (at_limit) break;
                    }
                    call_here(rt, ctx, 0x08968A38u);
                    ctx.gpr[3] = ctx.gpr[2];
                    if (ctx.gpr[2] == 0u) break;
                }
            }
        }
        ctx.gpr[2] = ctx.gpr[3];
    }
}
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
// 0x089C66F4 (a0 = the object, a1 and a2 = values): 0x089C6610 runs on (a1, a2, the frame's words 0 and 4 as out-pointers). With its
// result 0: 0x08A44960(object, 0x08CF6ED8). Otherwise 0x08A44D9C(object, result, the frame's word 4, the frame's byte 0). Returns the object.
void func_089C66F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[7] = frame.at(4u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = frame.at(0u); call_here(rt, ctx, 0x089C6610u); G[5] = 0x08CF6ED8u; G[4] = G[16]; if (G[2] == 0u) call_here(rt, ctx, 0x08A44960u); else { G[6] = word(rt, frame.at(4u)); G[7] = load8(frame.at(0u)); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A44D9Cu); } G[2] = G[16]; } G[16] = s0; }
// 0x089C6AB4 (a0 = the object): stores the vtable 0x08CCD338 at the object. The sub-object at +0x240, when set, has its virtual
// (word of its first word, slot 0) called on itself. Then 0x08B22AF0 runs on the part at +0x208 and 0x08978B04 on the object; the
// tail call goes to 0x08A5BC54 with a0 = the object, a1 = 0x4D0, a2 = 4.
void func_089C6AB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCD338u; G[3] = G[4] + 0x240u; G[5] = G[4] + 0x4D0u; G[16] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[4] = G[3]; if (G[3] != G[5]) { G[2] = word(rt, G[16] + 0x240u); G[3] = word(rt, G[2]); call_here(rt, ctx, G[3]); } } G[4] = G[16] + 0x208u; call_here(rt, ctx, 0x08B22AF0u); G[4] = G[16]; call_here(rt, ctx, 0x08978B04u); G[4] = G[16]; G[5] = 0x4D0u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
// 0x089E1674 (a0 = the object, a1 = a record): 0x08B20920 fills a frame word with 0x08C8D41C; bit 9 of the record's word +0x1B0 is
// given to 0x08B20968 (with the frame word), and 0x08B85EB8(object, that result, the frame) decides. Returns the object.
void func_089E1674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(4u);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = 0x08C8D41Cu;
        call_here(rt, ctx, 0x08B20920u);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = (word(rt, record + 0x1B0u) >> 9) % 2u;
        call_here(rt, ctx, 0x08B20968u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = self;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08B85EB8u);
        ctx.gpr[2] = self;
    }
}
// 0x089E16E0 (a0 = the object, a1 = a record): 0x08B20920 fills a frame word with 0x08C8D42C; bit 8 of the record's word +0x1B0 is
// given to 0x08B20968 (with the frame word), and 0x08B85EB8(object, that result, the frame) decides. Returns the object.
void func_089E16E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(4u);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = 0x08C8D42Cu;
        call_here(rt, ctx, 0x08B20920u);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = (word(rt, record + 0x1B0u) >> 8) % 2u;
        call_here(rt, ctx, 0x08B20968u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = self;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08B85EB8u);
        ctx.gpr[2] = self;
    }
}
// 0x089E174C (a0 = the object, a1 = a record): 0x08B20920 fills a frame word with 0x08C8D42C; bit 7 of the record's word +0x1B0 is
// given to 0x08B20968 (with the frame word), and 0x08B85EB8(object, that result, the frame) decides. Returns the object.
void func_089E174C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(4u);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = 0x08C8D42Cu;
        call_here(rt, ctx, 0x08B20920u);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = (word(rt, record + 0x1B0u) >> 7) % 2u;
        call_here(rt, ctx, 0x08B20968u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = self;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08B85EB8u);
        ctx.gpr[2] = self;
    }
}
// 0x08A08384 (a0 = the object, a1 = a record): 0x08B20920 fills a frame word with 0x08C8DDAC; bits 6-7 of the record's word +0x1A0 are
// given to 0x08B20968 (with the frame word), and 0x08B85EB8(object, that result, the frame) decides. Returns the object.
void func_08A08384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(4u);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = 0x08C8DDACu;
        call_here(rt, ctx, 0x08B20920u);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = (word(rt, record + 0x1A0u) >> 6) % 4u;
        call_here(rt, ctx, 0x08B20968u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = self;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08B85EB8u);
        ctx.gpr[2] = self;
    }
}
void func_08A0B114(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; for (std::uint32_t off = 0u; off < 0x10u; off += 4u) { ctx.fpr[1] = float_at(rt, G[4] + off); ctx.fpr[0] = float_at(rt, G[5] + off); if (off == 8u) G[2] = 1u; if (!(ctx.fpr[1] == ctx.fpr[0])) { G[2] = 0u; return; } } G[2] = 1u; }
// 0x08A17698: one-time setup of the two-link ring at 0x08CF6280 (its +4 points at itself and the head stores it) behind the
// "already done" byte 0x08CF6278: a non-zero byte skips it, and otherwise 0x08B6441C's answer decides whether the ring is built
// (0x08B64494 ends the init and 0x08B77B1C registers 0x08A17704). v0 = 0x08CF6280 on every path.
void func_08A17698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 once = 0x08CF6278u;
    if (sext(load8(once), 8u) == 0u) {
        const u32 guard = call_set(rt, ctx, 0x08B6441Cu, {once});
        if (guard != 0u) {
            const u32 ring = 0x08CF6280u;
            put(rt, ring + 4u, ring);
            put(rt, 0x08CF6280u, ring);
            call_set(rt, ctx, 0x08B64494u, {once});
            call_set(rt, ctx, 0x08B77B1Cu, {0x08A17704u});
        }
    }
    ctx.gpr[2] = 0x08CF6280u;
}
// 0x08A18874 (a0 = the object): 0x08B2E05C's pair (v0, v1) is compared with the object's saved one (+0x284, then +0x280 when the
// seconds are equal, unsigned): a newer pair makes the object remember a1 (its +0x260) at +0x6C and the low halves of +0x288 and
// +0x28C at +0x262 and +0x264. Then the tail call 0x08B21A4C, with the pair still in a2 / a3 as the original leaves it.
void func_08A18874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B2E05Cu); G[7] = G[3]; G[3] = word(rt, G[16] + 0x284u); G[6] = G[2]; G[4] = G[16]; G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[5] = G[16] + 0x260u; bool st = G[2] != 0u; if (!st && G[3] == G[7]) { G[2] = word(rt, G[16] + 0x280u); G[2] = G[6] < G[2] ? 1u : 0u; st = G[2] != 0u; } if (st) { G[2] = word(rt, G[16] + 0x288u); G[3] = word(rt, G[16] + 0x28Cu); put(rt, G[16] + 0x6Cu, G[5]); store16(G[16] + 0x262u, G[2]); store16(G[16] + 0x264u, G[3]); } } G[16] = s0; jump(ctx, 0x08B21A4Cu); }
// 0x08A2DED0 (a0 = the object): 0x08A76ACC runs on the object and its vtable 0x08CBE590 goes to +0; the shared object at
// 0x08CF6648 is then built once (8 bytes from 0x08B62344, handed to 0x08B0ACDC) and its 0x08CF664C flag byte set. v0 is the global
// when it already existed and 0x08CF0000 when this call built it.
void func_08A2DED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    call_set(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBE590u);
    const u32 shared = word(rt, 0x08CF6648u);
    u32 result = shared;
    if (shared == 0u) {
        const u32 created = call_set(rt, ctx, 0x08B62344u, {0x8u});
        call_set(rt, ctx, 0x08B0ACDCu, {created});
        put(rt, 0x08CF6648u, created);
        store8(0x08CF664Cu, 1u);
        result = 0x08CF0000u;
    }
    ctx.gpr[2] = result;
}
// 0x08A39BE0 (a0 = the object, a1 and a2 = the call's arguments): the object's lock at +0x124 is taken, 0x08C1B56C runs on its
// +0x14 with (a1, a2), the lock is released and v0 is 0x08C1B56C's answer.
void func_08A39BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], argument1 = ctx.gpr[5], argument2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame,
                         {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 lock = self + 0x124u;
    call_set(rt, ctx, 0x08B344E0u, {lock});
    const u32 result = call_set(rt, ctx, 0x08C1B56Cu, {self + 0x14u, argument1, argument2});
    call_set(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[2] = result;
}
// 0x08A501E4 (a1 = a count, a2 and a3 = the arguments, t0 = a factor, t1 = out): *t1 is set to 0x80460007 and v0 = 0; with a
// non-zero count, sp holds (a2, a3 * t0) for 0x08B0C650, *t1 is cleared and v0 is 0x08B0C650's answer divided (unsigned) by a3 —
// the quotient, with lo 0xFFFFFFFF and hi the dividend when a3 is zero.
void func_08A501E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5], second = ctx.gpr[6], third = ctx.gpr[7];
    const u32 factor = ctx.gpr[8], out = ctx.gpr[9];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    put(rt, out, 0x80460007u);
    u32 result = 0u;
    if (count != 0u) {
        put(rt, frame.at(0u), second);
        put(rt, frame.at(4u), third * factor);
        const u32 value = call_set(rt, ctx, 0x08B0C650u, {count, frame.at(0u)});
        if (third == 0u) {
            ctx.lo = 0xFFFFFFFFu;
            ctx.hi = value;
        } else {
            ctx.lo = value / third;
            ctx.hi = value % third;
        }
        put(rt, out, 0u);
        result = ctx.lo;
    }
    ctx.gpr[2] = result;
}
// 0x08A8A9DC (a0 = the object): 0x08B71C58 takes the two words at +0x18 / +0x1C with a3 = 0xBCB00000 and a2 = 0; a positive
// answer lets 0x08B71B30 try the same pair with a3 = 0x3CB00000, and v0 is then 0 only when that second answer is negative.
void func_08A8A9DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 second = word(rt, self + 0x1Cu);
    const u32 first = word(rt, self + 0x18u);
    ctx.gpr[4] = first;
    ctx.gpr[5] = second;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0xBCB00000u;
    call_here(rt, ctx, 0x08B71C58u);
    u32 answer = 1u;
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        ctx.gpr[4] = first;
        ctx.gpr[5] = second;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 0x3CB00000u;
        call_here(rt, ctx, 0x08B71B30u);
        answer = static_cast<s32>(ctx.gpr[2]) < 0 ? 0u : 1u;
    }
    ctx.gpr[2] = answer;
}
// 0x08A9C70C (a0 = the object, a1 = a key): under the object's lock at +0x4C, 0x08C2FA50 looks the key up in the container at
// +0xC; unless it answers the container's own +0x10 node, v0 is that node's +0x14, and 0 otherwise.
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
// 0x08AA5E24 (a0 = the object, a2 / a3 = the low / high words): the eight bytes at sp hold (a3 << 32 | a2), the bit index running
// 0x0 to 0x38 in steps of 8; an index at or above 0x20 takes a3's logical shift instead of the ORed (a3 << 1) term, whose bits the
// byte store drops anyway. Then 0x08AA5D2C(object, sp, 8).
void func_08AA5E24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[8] = G[6]; G[9] = G[7]; G[13] = G[4]; G[10] = 0u; G[11] = G[7] << 1; G[12] = 8u; do { G[5] = G[10] << 3; G[4] = ~G[5]; G[4] = G[11] << (G[4] % 32u); G[2] = G[8] >> (G[5] % 32u); G[6] = G[5] % 0x40u / 0x20u * 0x20u; G[2] |= G[4]; G[3] = G[9] >> (G[5] % 32u); G[7] = G[10] + frame.at(0u); if (G[6] != 0u) G[2] = G[3]; G[10] += 1u; store8(G[7], G[2]); } while (G[10] != G[12]); G[5] = frame.at(0u); G[4] = G[13]; G[6] = 8u; call_here(rt, ctx, 0x08AA5D2Cu); } }
// 0x08AC41F4 (a0 = the object): the fields start as 3.0f (+0x10) and 1.0f (+0xC), +0 is cleared, +8 is -1 and the bytes +4 / +5
// are 0; 0x08B1ECC8's answer goes to 0x08B1EDE0(object + 0x14, answer), 0x08AC2E7C runs on +0x9DC, and the tail call is
// 0x08AC30AC(object + 0xC94).
void func_08AC41F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        put_float(rt, self + 0x10u, 3.0f);
        put(rt, self, 0u);
        put(rt, self + 8u, 0xFFFFFFFFu);
        store8(self + 4u, 0u);
        store8(self + 5u, 0u);
        put_float(rt, self + 0xCu, 1.0f);
        const u32 answer = call_set(rt, ctx, 0x08B1ECC8u, {});
        call_set(rt, ctx, 0x08B1EDE0u, {self + 0x14u, answer});
        call_set(rt, ctx, 0x08AC2E7Cu, {self + 0x9DCu});
    }
    tail_call(ctx, 0x08AC30ACu, {self + 0xC94u});
}
// 0x08ACA30C (a1 and a2 = two pointers): both non-zero runs 0x08ABDD54, whose answer becomes t0 for
// 0x08B3767C(a1, a2, 0x08CB49A4, 0x08CB49AC), and leaves v0 = 0; otherwise v0 is 0x80001000.
void func_08ACA30C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[5], second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    u32 answer = 0x80001000u;
    if (first != 0u && second != 0u) {
        const u32 extra = call_set(rt, ctx, 0x08ABDD54u, {});
        call_set(rt, ctx, 0x08B3767Cu, {first, second, 0x08CB49A4u, 0x08CB49ACu, extra, ctx.gpr[9], ctx.gpr[10],
                                        ctx.gpr[11]});
        answer = 0u;
    }
    ctx.gpr[2] = answer;
}
// 0x08ACB548 (a0 = the object, a1 = stored at +0x94): the lock at +0x60 is taken, 0x08ACB484 runs on the object, +0x94 takes a1
// and +0x90 is cleared, the object's virtual +0x1C is called, its byte +0x8C is set to 1 and the lock released (tail call
// 0x08B34B24).
void func_08ACB548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x60u; G[16] = G[4]; G[4] = G[18]; G[17] = G[5]; call_here(rt, ctx, 0x08B34888u); G[4] = G[16]; call_here(rt, ctx, 0x08ACB484u); G[3] = word(rt, G[16]); put(rt, G[16] + 0x94u, G[17]); put(rt, G[16] + 0x90u, 0u); G[2] = word(rt, G[3] + 0x1Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = 1u; store8(G[16] + 0x8Cu, G[3]); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
// 0x08AD2108 (a0 = a tree): from the node at a0 + 0x2A4, while the node is non-zero its +0x58 / +0x59 byte pair is rotated left
// by one bit (the byte store drops the bit shifted out of +0x59); a negative signed half at +0xE ends the walk, otherwise the next
// node is a0 + 0x2A4 + 124 * that half + 0xC.
void func_08AD2108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = G[4] + 0x2A4u; G[3] = sext(load16(G[9] + 6u), 16u); if (static_cast<std::int32_t>(G[3]) < 0) return; G[2] = G[3] << 7; G[3] <<= 2; G[2] -= G[3]; G[2] += G[9]; G[8] = G[2] + 0xCu; while (G[8] != 0u) { G[6] = sext(load16(G[8] + 0xEu), 16u); G[4] = load8(G[8] + 0x59u); G[5] = load8(G[8] + 0x58u); G[3] = G[6] << 7; G[2] = G[6] << 2; G[7] = G[4] % 2u; G[3] -= G[2]; G[4] <<= 1; G[3] += G[9]; G[4] |= G[7]; G[5] <<= 1; store8(G[8] + 0x58u, G[5]); store8(G[8] + 0x59u, G[4]); G[8] = G[3] + 0xCu; if (static_cast<std::int32_t>(G[6]) < 0) break; } }
// 0x08AD34E0 (a0 = a container): for each of the container's +0x4 entries, 0x08AB93B4 runs on the entry (32 bytes at
// +0 + 32 * index) and the entry's byte +0x10 is cleared; the count is re-read every round, and v0 ends as the last entry (the
// count when the loop never runs).
void func_08AD34E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    u32 result = word(rt, self + 4u);
    if (static_cast<s32>(result) > 0) {
        for (u32 index = 0u;;) {
            const u32 offset = index << 5;
            ++index;
            call_set(rt, ctx, 0x08AB93B4u, {word(rt, self) + offset});
            const u32 entry = word(rt, self) + offset;
            store8(entry + 0x10u, 0u);
            result = entry;
            if (static_cast<s32>(index) >= static_cast<s32>(word(rt, self + 4u))) break;
        }
    }
    ctx.gpr[2] = result;
}
// 0x08AD8A84 (a0 and a1 = two byte strings): a strcmp-like walk while both sign-extended bytes agree and the first is non-zero;
// v0 = 1 only when the walk ended on the first string's terminator and the second is terminated too (an unsigned sltiu of its
// sign-extended byte), and 0 otherwise.
void func_08AD8A84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 first = ctx.gpr[4], second = ctx.gpr[5];
    u32 byte = load8(first);
    if (sext(byte, 8u) != 0u) {
        u32 other = sext(load8(second), 8u);
        while (other != 0u && sext(byte, 8u) == other) {
            ++first;
            byte = load8(first);
            ++second;
            if (sext(byte, 8u) == 0u) break;
            other = sext(load8(second), 8u);
            if (other == 0u) break;
        }
    }
    u32 answer = 0u;
    if (sext(byte, 8u) == 0u) answer = sext(load8(second), 8u) < 1u ? 1u : 0u;
    ctx.gpr[2] = answer;
}
// 0x08AE1F58 (a0 and a1 = two signed values): both are clamped to [-128, 128], each one goes through 0x08ADFC5C and the two
// answers are combined by 0x08AE1EE4(first answer, second answer).
void func_08AE1F58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4], second = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 clamped_first =
        static_cast<s32>(first) < -0x80 ? 0xFFFFFF80u : (static_cast<s32>(first) < 0x80 ? first : 0x80u);
    const u32 clamped_second =
        static_cast<s32>(second) < -0x80 ? 0xFFFFFF80u : (static_cast<s32>(second) < 0x80 ? second : 0x80u);
    const u32 first_answer = call_set(rt, ctx, 0x08ADFC5Cu, {clamped_first});
    const u32 second_answer = call_set(rt, ctx, 0x08ADFC5Cu, {clamped_second});
    call_set(rt, ctx, 0x08AE1EE4u, {first_answer, second_answer});
}
// 0x08AE4A90 (a0, a1, a3 and t0 = the arguments): 0x08AE4A7C's answer and the signed half at a1 + 0x18 fill a five-word block on
// the stack (0, answer, half, a3, t0) that 0x08AE3828 receives with the first argument.
void func_08AE4A90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], argument1 = ctx.gpr[5], argument2 = ctx.gpr[6], argument3 = ctx.gpr[7],
              argument4 = ctx.gpr[8];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame,
                         {{31u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 answer = call_set(rt, ctx, 0x08AE4A7Cu, {self, argument1, argument2});
    put(rt, frame.at(0xCu), argument3);
    put(rt, frame.at(0x10u), argument4);
    put(rt, frame.at(4u), answer);
    put(rt, frame.at(8u), signed_half(rt, argument1 + 0x18u));
    put(rt, frame.at(0u), 0u);
    call_set(rt, ctx, 0x08AE3828u, {self, frame.at(0u)});
}
// 0x08AE4AFC (a0 and a3 = the arguments): 0x08AE4A7C's answer is the second word of a three-word block whose first word is 2 and
// third 1 when a3 is non-zero (4 and 0 otherwise); 0x08AE39C4 receives it with the first argument.
void func_08AE4AFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[4]; G[16] = G[7]; call_here(rt, ctx, 0x08AE4A7Cu); G[3] = G[2]; if (G[16] != 0u) { G[2] = 2u; put(rt, frame.at(0u), G[2]); G[2] = 1u; put(rt, frame.at(4u), G[3]); put(rt, frame.at(8u), G[2]); } else { G[2] = 4u; put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); put(rt, frame.at(8u), 0u); } G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08AE39C4u); } G[16] = s0; G[17] = s1; }
// 0x08AEC1A4: when the word at 0x08D41AD0 + 0x494 is set, an id at +0x49C that is not negative is handed to 0x08C7A9E0 (and set to
// -1), 0x08B84698 runs, and a non-zero object at +0x4B0 is released by 0x08AD85C8 and cleared.
void func_08AEC1A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = 0x08D41AD0u; G[3] = word(rt, G[16] + 0x494u); if (G[3] != 0u) { G[2] = word(rt, G[16] + 0x49Cu); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7A9E0u); G[3] = 0xFFFFFFFFu; put(rt, G[16] + 0x49Cu, G[3]); } call_here(rt, ctx, 0x08B84698u); G[3] = word(rt, G[16] + 0x4B0u); G[4] = G[3]; if (G[3] != 0u) { call_here(rt, ctx, 0x08AD85C8u); put(rt, G[16] + 0x4B0u, 0u); } } } G[16] = s0; }
// 0x08B08754 (a0 = the object, a1 = a value): the object's virtual +0xD4 is called; over its 16 entries (8 bytes each from
// +0x20) every entry whose +0xC equals a1 has +0xC and +0x10 cleared, and the object's virtual +0xD8 is the tail call (a1 keeps
// the 0x10 the loop left in it).
void func_08B08754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], value = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        call_indirect(rt, ctx, word(rt, word(rt, self) + 0xD4u), {self});
        for (u32 index = 0u; index < 0x10u; ++index) {
            const u32 entry = self + 0x20u + 8u * index;
            if (word(rt, entry + 0xCu) == value) {
                put(rt, entry + 0xCu, 0u);
                put(rt, entry + 0x10u, 0u);
            }
        }
    }
    tail_call(ctx, word(rt, word(rt, self) + 0xD8u), {self, 0x10u});
}
// 0x08B09A10 (a0 = an object): under the lock 0x08D473C0 the word the object points at has its +0xD4 cleared and the ten words
// after it (+0xD8 to +0xFC) zeroed, and the lock is released (tail call 0x08B3457C).
void func_08B09A10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 lock = 0x08D473C0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        call_set(rt, ctx, 0x08B344E0u, {lock});
        const u32 block = word(rt, self);
        put(rt, block + 0xD4u, 0u);
        for (u32 offset = 4u; offset <= 0x28u; offset += 4u) put(rt, block + 0xD4u + offset, 0u);
    }
    tail_call(ctx, 0x08B3457Cu, {lock});
}
void func_08B0B2E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t out = G[6];
        G[16] = out;
        G[8] = 0x08B0B870u;
        G[2] = word(rt, self + 0xCu);
        G[7] = 0x10u;
        G[4] = G[5];
        G[6] = __builtin_bswap32(G[2]);
        G[5] = self + 0x20u;
        call_here(rt, ctx, 0x08B77C14u);
        const std::uint32_t record = G[2];
        G[2] = 0u;
        if (record != 0u) {
            if (out != 0u) {
                G[2] = __builtin_bswap32(word(rt, record + 8u));
                put(rt, out, G[2]);
            }
            G[2] = __builtin_bswap32(word(rt, record + 4u));
        }
    }
    G[16] = s0;
}
void func_08B10F7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        G[16] = G[4];
        G[4] = 0x08D47468u;
        G[3] = load8(0x08D47494u);
        if (G[3] != 0u) {
            call_here(rt, ctx, 0x08B34888u);
            G[4] = 0x08D4745Cu;
            G[5] = G[16] + 4u;
            call_here(rt, ctx, 0x08B1FCD4u);
            G[4] = 0x08D47468u;
            tail = true;
        }
    }
    G[16] = s0;
    G[17] = s1;
    if (tail) jump(ctx, 0x08B34B24u);
}
void func_08B1ABB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t cursor = G[4];
    std::uint32_t count = 0u;
    const std::uint32_t first = load8(cursor);
    if (first != 0u) {
        std::uint32_t step = signed_byte(rt, 0x08C9316Cu + first);
        while (step != 0u) {
            cursor += step;
            const std::uint32_t byte = load8(cursor);
            count += 1u;
            if (byte == 0u) break;
            step = signed_byte(rt, 0x08C9316Cu + byte);
        }
    }
    G[2] = count;
}
// Calls 0x08B77C14(a1, self + 0x20, bswap(word(self + 0xC)), 0x10, 0x08B0B870) and returns bswap(word(record + 4)) for the
// record it gives back (0 for none); when a2 is not null the record's word +8 (swapped) is stored at a2.
// When the flag byte at 0x08D47494 is set: 0x08B34888(0x08D47468), then 0x08B1FCD4(0x08D4745C, self + 4) and a tail jump
// to 0x08B34B24 with a0 = 0x08D47468.
// Walks the bytes at a0: each byte's entry in the signed table at 0x08C9316C moves the cursor; stops at a zero byte or a zero
// entry. v0 = the number of steps taken (0 when the first byte is zero or its entry is zero).
void func_08B1BC20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = word(rt, G[4]); G[9] = 0x55555556u; G[3] = G[6] + 1u; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[9]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[8] = G[4]; G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 31); G[7] = word(rt, G[8] + 4u); put(rt, G[8] + 8u, G[6]); G[5] = ctx.hi; G[5] -= G[4]; G[2] = G[5] << 1; G[2] += G[5]; G[5] = G[3] - G[2]; G[4] = G[5] + 1u; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[4]) >> 31); put(rt, G[8], G[5]); if (G[5] == G[7]) { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[4])) * static_cast<std::int32_t>(G[9]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); G[3] = ctx.hi; G[3] -= G[2]; G[2] = G[3] << 1; G[2] += G[3]; G[2] = G[4] - G[2]; put(rt, G[8], G[2]); } }
// Object setup: vtable 0x08CD9538 at self, 0x08B28DCC(self + 4), 0x08C4FB18(self + 0x34, self), 0x08C4FB30(self + 0x40),
// then the vtable 0x08D68B7C at +0x60 and +0x5C and the words +0x6C, +0x64, +0x68 cleared; +0x2C and +0x30 cleared before 0x08C4FB18.
void func_08B21B8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD9538u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 4u; call_here(rt, ctx, 0x08B28DCCu); G[4] = G[16] + 0x34u; G[5] = G[16]; put(rt, G[16] + 0x2Cu, 0u); put(rt, G[16] + 0x30u, 0u); call_here(rt, ctx, 0x08C4FB18u); G[4] = G[16] + 0x40u; call_here(rt, ctx, 0x08C4FB30u); G[2] = 0x08D68B7Cu; put(rt, G[16] + 0x60u, G[2]); put(rt, G[16] + 0x6Cu, 0u); put(rt, G[16] + 0x5Cu, G[2]); put(rt, G[16] + 0x64u, 0u); put(rt, G[16] + 0x68u, 0u); } G[16] = s0; }
// Object init: vtable 0x08CDA720 at self, word 0x08D69160 cleared; locks (0x08B35214 / 0x08B344E0 on the result) and calls
// 0x08B2F1B4(self + 0x964C), 0x08B35238(0), then unlocks 0x08B3457C; tail-jumps to 0x08B28DC4 with a0 = self + 0x8FC.
void func_08B2FF20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        G[16] = self;
        put(rt, self, 0x08CDA720u);
        put(rt, 0x08D69160u, 0u);
        call_here(rt, ctx, 0x08B35214u);
        G[4] = G[2];
        G[17] = G[2];
        call_here(rt, ctx, 0x08B344E0u);
        G[4] = self + 0x964Cu;
        call_here(rt, ctx, 0x08B2F1B4u);
        G[4] = 0u;
        call_here(rt, ctx, 0x08B35238u);
        G[4] = G[17];
        call_here(rt, ctx, 0x08B3457Cu);
        G[4] = self + 0x8FCu;
    }
    G[16] = s0;
    G[17] = s1;
    jump(ctx, 0x08B28DC4u);
}
// Calls 0x08C7AEE8 when the word at 0x08CE0C84 is not negative, 0x08C7AEF0 on a frame word, 0x08C7AED8 when that call's
// result is not negative and the frame word is not zero; then 0x08B323E4(self + 0x18) and 0x08C7AE40. Sets self + 4 to 0.
void func_08B32460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; put(rt, G[4] + 4u, 0u); G[3] = word(rt, 0x08CE0C84u); G[4] = G[3]; if (static_cast<std::int32_t>(G[3]) >= 0) call_here(rt, ctx, 0x08C7AEE8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08C7AEF0u); const bool neg = static_cast<std::int32_t>(G[2]) < 0; G[2] = word(rt, frame.at(0u)); if (!neg && G[2] != 0u) call_here(rt, ctx, 0x08C7AED8u); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08B323E4u); call_here(rt, ctx, 0x08C7AE40u); } G[16] = s0; }
// When the flag byte at 0x08D6916C is set: 0x08B324CC(self), 0x08B322A0(self), 0x08B2EE2C(0x08D690FC), 0x08B2EE2C(0x08D69110),
// then a tail jump to 0x08B2EE2C with a0 = 0x08D69124.
void func_08B3252C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[3] = load8(0x08D6916Cu); G[16] = G[4]; if (G[3] != 0u) { call_here(rt, ctx, 0x08B324CCu); G[4] = G[16]; call_here(rt, ctx, 0x08B322A0u); G[4] = 0x08D690FCu; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08D69110u; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08D69124u; tail = true; } } G[16] = s0; if (tail) jump(ctx, 0x08B2EE2Cu); }
void func_08B3F7CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[5] + 0x10u; G[2] = load8(G[3]) | (load8(G[3] + 1u) << 8) | (load8(G[3] + 2u) << 16) | (load8(G[3] + 3u) << 24); G[6] = G[4] + 0x10u; G[12] = load16(G[5]); G[13] = load16(G[5] + 2u); G[10] = load16(G[5] + 4u); store8(G[6], G[2]); store8(G[6] + 1u, G[2] >> 8); store8(G[6] + 2u, G[2] >> 16); store8(G[6] + 3u, G[2] >> 24); G[7] = load8(G[3] + 4u); G[11] = load16(G[5] + 6u); G[8] = load16(G[5] + 0xCu); store8(G[6] + 4u, G[7]); G[9] = load16(G[5] + 0xEu); G[7] = load16(G[5] + 8u); G[2] = load8(G[3] + 5u); G[3] = load16(G[5] + 0xAu); store16(G[4], G[12]); store8(G[6] + 5u, G[2]); store16(G[4] + 2u, G[13]); store16(G[4] + 4u, G[10]); store16(G[4] + 6u, G[11]); store16(G[4] + 8u, G[7]); store16(G[4] + 0xAu, G[3]); store16(G[4] + 0xCu, G[8]); store16(G[4] + 0xEu, G[9]); }
// Under the lock at a0 + 0x12C: 0x08B3F2B8(a0 + 0x8DC) and, when it answers non-zero, 0x08B3E7FC(a1, its answer); then unlock
// 0x08B3457C. v0 = 1 when the second call ran, else 0.
void func_08B4043C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        G[18] = G[4] + 0x12Cu;
        G[16] = G[4];
        G[4] = G[18];
        G[17] = G[5];
        call_here(rt, ctx, 0x08B344E0u);
        G[4] = G[16] + 0x8DCu;
        call_here(rt, ctx, 0x08B3F2B8u);
        G[5] = G[2];
        G[4] = G[17];
        G[16] = 0u;
        if (G[2] != 0u) {
            G[16] = 1u;
            call_here(rt, ctx, 0x08B3E7FCu);
        }
        G[4] = G[18];
        call_here(rt, ctx, 0x08B3457Cu);
        G[2] = G[16];
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Resets the object at a0: words +4, +8, +0x18, +0x1C, +0x20, +0x24, +0x38 and +0x40/+0x44 cleared, byte +0x3C cleared,
// +0x28 = a1; 0x08B1FDA4(self + 0xC) in between. v0 = 1.
void func_08B47C50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t value = G[5];
        G[16] = self;
        G[17] = value;
        put(rt, self + 4u, 0u);
        G[4] = self + 0xCu;
        put(rt, self + 8u, 0u);
        call_here(rt, ctx, 0x08B1FDA4u);
        put(rt, self + 0x40u, 0u);
        put(rt, self + 0x44u, 0u);
        put(rt, self + 0x28u, value);
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x1Cu, 0u);
        put(rt, self + 0x20u, 0u);
        put(rt, self + 0x24u, 0u);
        put(rt, self + 0x38u, 0u);
        store8(self + 0x3Cu, 0u);
        G[2] = 1u;
    }
    G[16] = s0;
    G[17] = s1;
}
// Writes a1 << 24 at the buffer pointer of the object at a0 (word +0x5C), then copies four 16-byte records from a2 into it as
// 12-byte records, each word shifted right 8 and ORed with (a1 + 1) << 24; stores the new pointer back at +0x5C. v0 = the last first word.
void func_08B59210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = G[4];
    const std::uint32_t base = word(rt, self + 0x5Cu);
    put(rt, base, G[5] << 24);
    const std::uint32_t mask = (G[5] + 1u) << 24;
    std::uint32_t dst = base + 4u;
    std::uint32_t src = G[6];
    std::uint32_t first = 0u;
    for (std::uint32_t i = 0; i < 4u; ++i) {
        first = (word(rt, src) >> 8) | mask;
        const std::uint32_t second = (word(rt, src + 4u) >> 8) | mask;
        const std::uint32_t third = (word(rt, src + 8u) >> 8) | mask;
        put(rt, dst, first);
        put(rt, dst + 4u, second);
        put(rt, dst + 8u, third);
        src += 0x10u;
        dst += 0xCu;
    }
    put(rt, self + 0x5Cu, dst);
    G[2] = first;
}
// Calls the object's virtual at +0x18 (of a0) on a 0x10-byte out record (word +8 = 0x10, the others cleared) with a2 in a2;
// when the record's word +4 masked to 6 (bits 1-2) is 6, stores the record's word +0 at a2 and answers 1, else 0.
void func_08B62E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[6]; G[3] = 0x10u; G[7] = word(rt, G[4]); G[6] = word(rt, G[6]); put(rt, frame.at(8u), G[3]); G[2] = word(rt, G[7] + 0x18u); put(rt, frame.at(0u), 0u); G[7] = frame.at(0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(0xCu), 0u); call_here(rt, ctx, G[2]); G[3] = 6u; G[2] = word(rt, frame.at(4u)) % 8u / 2u * 2u; G[4] = 0u; if (G[2] == G[3]) { G[2] = word(rt, frame.at(0u)); G[4] = 1u; put(rt, G[16], G[2]); } G[2] = G[4]; } G[16] = s0; }
// Asks the object's vtable slots +0x78, then +0x90 and +0xAC (each only while the earlier ones answered 0) and answers 1 when
// one of them answered non-zero, else the last one's answer as 0/1.
void func_08B8509C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        G[16] = self;
        auto call_slot = [&](std::uint32_t slot) {
            G[2] = word(rt, word(rt, self) + slot);
            call_here(rt, ctx, G[2]);
            G[4] = self;
            return G[2] != 0u;
        };
        const bool answered = call_slot(0x78u) || call_slot(0x90u);
        G[2] = answered ? 1u : (call_slot(0xACu) ? 1u : 0u);
    }
    G[16] = s0;
}
// Copies a block of 0xAC-byte rows: from a2's table (0xA0 bytes of 16-byte records, then a word at +0xA0 and +0xA8)
// into the destination rows from a0 up to a1. v0 = the table's word at +0xA0 of the last row (when any row was copied).
void func_08BAA70C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[12] = G[5]; if (G[5] != G[4]) { G[9] = G[4]; G[11] = G[4]; do { G[10] = G[6] + 0xA0u; G[7] = G[6]; G[8] = G[9]; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[10]); G[2] = word(rt, G[7]); put(rt, G[8], G[2]); G[3] = word(rt, G[6] + 0xA8u); put(rt, G[9] + 0xA8u, G[3]); G[9] = G[11] + 0xACu; G[11] = G[9]; } while (G[12] != G[9]); } }
// Copies 0x20-byte records from a0 up to a1 into the buffer at a2: seven words and the byte at +0x1C each, skipping the
// copy when the destination is null. v0 = the destination after the last record.
void func_08BAC354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[10] = G[4]; G[11] = G[5]; G[9] = G[6]; if (G[4] != G[5]) for (;;) { if (G[9] != 0u) { G[2] = word(rt, G[10]); G[3] = word(rt, G[10] + 4u); G[4] = word(rt, G[10] + 8u); G[5] = word(rt, G[10] + 0xCu); G[6] = word(rt, G[10] + 0x10u); G[7] = word(rt, G[10] + 0x14u); G[8] = word(rt, G[10] + 0x18u); put(rt, G[9], G[2]); put(rt, G[9] + 4u, G[3]); put(rt, G[9] + 8u, G[4]); put(rt, G[9] + 0xCu, G[5]); put(rt, G[9] + 0x10u, G[6]); put(rt, G[9] + 0x14u, G[7]); put(rt, G[9] + 0x18u, G[8]); G[2] = load8(G[10] + 0x1Cu); store8(G[9] + 0x1Cu, G[2]); } G[10] += 0x20u; if (G[11] == G[10]) { G[9] += 0x20u; break; } G[9] += 0x20u; } G[2] = G[9]; }
// Copies 0x20-byte records (eight words each) from a0 up to a1 into the buffer at a2, skipping the copy when the
// destination is null. v0 = the destination after the last record.
void func_08BBAE34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t src = G[4];
    const std::uint32_t end = G[5];
    std::uint32_t dst = G[6];
    if (G[4] != G[5]) {
        for (;;) {
            if (dst != 0u) {
                std::uint32_t words[8];
                for (std::uint32_t i = 0; i < 8u; ++i) words[i] = word(rt, src + 4u * i);
                for (std::uint32_t i = 0; i < 8u; ++i) put(rt, dst + 4u * i, words[i]);
            }
            src += 0x20u;
            dst += 0x20u;
            if (src == end) break;
        }
    }
    G[2] = dst;
}
void func_08BDB52C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = word(rt, G[4] - 4u); G[8] = word(rt, G[4] - 8u); G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u; G[3] = G[4] - 8u; bool shift = G[2] != 0u; if (!shift && G[7] == G[9]) { G[2] = G[6] < G[8] ? 1u : 0u; shift = G[2] != 0u; } if (shift) for (;;) { put(rt, G[4], G[8]); G[10] = G[3] - 8u; put(rt, G[4] + 4u, G[9]); G[4] = G[3]; G[9] = word(rt, G[3] - 4u); G[8] = word(rt, G[3] - 8u); G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u; G[5] = G[6] < G[8] ? 1u : 0u; const bool more = G[2] != 0u || (G[7] == G[9] && G[5] != 0u); if (!more) break; G[3] = G[10]; } put(rt, G[4], G[6]); put(rt, G[4] + 4u, G[7]); }
// For each 0x10-byte record from a0 up to a1: stores the half-word at a2 into it, then calls 0x08BDF848(record + 4, a2 + 4).
void func_08BDFB18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    const std::uint32_t s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t end = G[5];
        const std::uint32_t source = G[6];
        G[19] = end;
        G[18] = source;
        if (end != G[4]) {
            std::uint32_t record = G[4];
            G[16] = record;
            G[17] = source + 4u;
            do {
                const std::uint32_t half = load16(source);
                G[4] = record + 4u;
                G[5] = G[17];
                store16(record, half);
                call_here(rt, ctx, 0x08BDF848u);
                record += 0x10u;
                G[16] = record;
            } while (end != record);
        }
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
void func_08BE95AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[8] = frame.at(0u); G[5] = 0u; G[6] = 0u; G[7] = 0u; G[16] = G[4]; put_float(rt, frame.at(0x10u), ctx.fpr[12]); call_here(rt, ctx, 0x0896A35Cu); G[1] = 0xBF000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = float_at(rt, frame.at(0u)); G[4] = G[16]; G[6] = frame.at(0x10u); ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[0]; ctx.fpr[0] = float_at(rt, frame.at(0x10u)); G[5] = 0u; G[7] = 0u; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; G[8] = 0u; put_float(rt, frame.at(0x10u), ctx.fpr[1]); call_here(rt, ctx, 0x0896A9C4u); } G[16] = s0; }
// Scales the float the first callee (0x0896A35C) writes at the scratch slot: f12 is kept at frame+0x10 and the callee gets
// (self, 0, scratch, 0); then frame+0x10 = scratch * -0.5 + f12 goes to 0x0896A9C4 as (self, &frame+0x10, 0, 0, 0).
void func_08BE9618(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = G[4];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t scratch = frame.at(0u);
    const std::uint32_t value = frame.at(0x10u);
    put_float(rt, value, ctx.fpr[12]);
    G[4] = self;
    G[5] = 0u;
    G[6] = 0u;
    G[7] = scratch;
    G[8] = 0u;
    call_here(rt, ctx, 0x0896A35Cu);
    ctx.fpr[1] = float_at(rt, scratch);
    ctx.fpr[0] = std::bit_cast<float>(0xBF000000u);
    ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[0];
    ctx.fpr[0] = float_at(rt, value);
    ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0];
    put_float(rt, value, ctx.fpr[1]);
    G[4] = self;
    G[5] = value;
    G[6] = 0u;
    G[7] = 0u;
    G[8] = 0u;
    call_here(rt, ctx, 0x0896A9C4u);
}
// Copies 0x70-byte records from a0 up to a1 (step 0x70) to the block at a2, 16 bytes at a time (loads, then stores), and
// returns the advanced destination in v0. a2 = 0 skips the copy but the source still advances; a0 == a1 copies nothing (v0 = a2).
void func_08C4B0D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[11] = G[5]; G[9] = G[6]; if (G[4] != G[5]) { G[8] = G[4]; for (;;) { if (G[9] != 0u) { G[6] = G[4]; G[7] = G[9]; G[10] = G[4] + 0x70u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[10]); } G[8] += 0x70u; if (G[8] == G[11]) { G[9] += 0x70u; break; } G[9] += 0x70u; G[4] = G[8]; } } G[2] = G[9]; }
// Recursive list teardown over the list at a1, linked by +8. Each node first tears down its child at +0xC (recursion with
// the same a0), then frees its owned pointer at +0x14 through 0x08B61FC0 when set, then releases the node (0x08B35254).
void func_08C512F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t owner = G[4];
    std::uint32_t node = G[5];
    GuestFrame frame(ctx, 0x10u);
    while (node != 0u) {
        G[5] = word(rt, node + 0xCu);
        G[4] = owner;
        call_here(rt, ctx, 0x08C512F4u);
        const std::uint32_t owned = word(rt, node + 0x14u);
        const std::uint32_t next = word(rt, node + 8u);
        G[2] = owned;
        if (owned != 0u) {
            G[4] = owned;
            call_here(rt, ctx, 0x08B61FC0u);
        }
        G[4] = node;
        call_here(rt, ctx, 0x08B35254u);
        node = next;
    }
}
// Constructor body: the object at a0 gets vtable 0x08CDB174 and clears +4; its sub-object at a0 + 8 is initialised by
// 0x08B65660 first, then gets vtable 0x08CDB188 at its own +0 and its flags (+0x74, +0x75) and words (+0x70..+0x84) cleared. v0 = 0x08CDB174.
void func_08C55664(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = G[4];
    const std::uint32_t sub = self + 8u;
    GuestFrame frame(ctx, 0x10u);
    G[4] = sub;
    call_here(rt, ctx, 0x08B65660u);
    put(rt, self + 8u, 0x08CDB188u);
    store8(sub + 0x74u, 0u);
    put(rt, sub + 0x84u, 0u);
    G[2] = 0x08CDB174u;
    put(rt, self, G[2]);
    put(rt, self + 4u, 0u);
    put(rt, sub + 0x70u, 0u);
    store8(sub + 0x75u, 0u);
    put(rt, sub + 0x78u, 0u);
    put(rt, sub + 0x7Cu, 0u);
    put(rt, sub + 0x80u, 0u);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_192
} // namespace gt::game

#define HOT192(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_192::name, gt::ReturnKind::kind)
HOT192(0x0886F9B4u, func_0886F9B4, Word);
HOT192(0x0887AC44u, func_0887AC44, Word);
HOT192(0x08880808u, func_08880808, Word);
HOT192(0x08BB922Cu, func_08BB922C, Word);
HOT192(0x08BBA5F0u, func_08BBA5F0, Word);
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
