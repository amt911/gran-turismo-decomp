// Hot batch 204: thirty-nine-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_204 {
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
// The FPU's multiply and add with fs first: of two NaNs the first operand's stays, whichever way the compiler orders `a * b` or `a + b`.
float quiet(float nan) { return std::bit_cast<float>(bits_of(nan) | 0x00400000u); }
float mul_keeping_nan(float a, float b) { return std::isnan(a) ? quiet(a) : psp_mul(a, b); }
float add_keeping_nan(float a, float b) { return std::isnan(a) ? quiet(a) : a + b; }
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
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// A function-local static singleton: allocates `size` bytes (0x08B62344), constructs the object with `construct`, stores it at *a0 and
// stores at +4 the address of the static slot at `guard` + 8, filled once with `vtable` between the guard's acquire (0x08B6441C)
// and release (0x08B64494); the guard byte at `guard` says whether that already happened.
void new_with_static(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 size, u32 construct, u32 guard, u32 vtable) {
    const u32 out = ctx.gpr[4];
    const u32 slot = guard + 8u;
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call_args(rt, ctx, 0x08B62344u, {size});
    call_args(rt, ctx, construct, {object});
    put(rt, out, object);
    const u32 initialised = sext(rt.memory().load8(guard), 8);
    ctx.gpr[3] = 0x08D70000u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[5] = initialised;
    ctx.gpr[4] = guard;
    if (initialised == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard});
        ctx.gpr[5] = 0x08D70000u;
        ctx.gpr[4] = guard;
        if (acquired != 0u) {
            ctx.gpr[2] = vtable;
            put(rt, slot, vtable);
            call_args(rt, ctx, 0x08B64494u, {guard});
        }
    }
    put(rt, out + 4u, slot);
}
// Builds a heap over the 8-byte elements [a0, a1): from the last parent down to the root, `sift` is called with
// (first, index, count, &element) where the element's two words were copied to the frame (it is not called for fewer than two).
void make_heap_8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 sift) {
    const u32 first = ctx.gpr[4];
    const u32 bytes = ctx.gpr[5] - first;
    GuestFrame frame(ctx, 0x30u);
    const s32 count = static_cast<s32>(sra(bytes, 3));
    ctx.gpr[5] = bytes;
    ctx.gpr[2] = count < 2 ? 1u : 0u;
    if (count < 2) return;
    const u32 less_two = static_cast<u32>(count) - 2u;
    const s32 parent = static_cast<s32>(sra(less_two + (less_two >> 31), 1));
    for (s32 index = parent; index >= 0; --index) {
        const u32 element = first + static_cast<u32>(index) * 8u;
        put(rt, frame.at(0u), word(rt, element));
        put(rt, frame.at(4u), word(rt, element + 4u));
        call_args(rt, ctx, sift, {first, static_cast<u32>(index), static_cast<u32>(count), frame.at(0u)});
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

// 0x088334D8: a handle chain through the frame: 0x088297A8 fills the slot, 0x088294D0 and 0x0885EDF8 make the handle, 0x088DA880 and
// 0x08A85B1C store its result in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot; 0x08A5B9EC closes the slot.
void func_088334D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088DA880u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08833E1C: the slot from 0x088297A8 goes through 0x088294D0 and 0x0885EDF8; 0x08A5B9EC closes the temp; 0x088D9EF8 makes the
// result that 0x08A97A6C stores in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot.
void func_08833E1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[2]; call_here(rt, ctx, 0x0885EDF8u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D9EF8u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088AB254(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    new_with_static(rt, ctx, 0x2E0u, 0x088AB1F0u, 0x08D75F38u, 0x08CC2EA8u);
}
void func_08B929A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    make_heap_8(rt, ctx, 0x08B92850u);
}
// 0x08833FCC: the slot from 0x088297A8 goes through 0x088294D0 and 0x08A5B9EC (temp closed), then 0x0885EDF8 and 0x088D698C; 0x08A85B1C
// stores the result in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot; 0x08A5B9EC closes the slot.
void func_08833FCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088D698Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08834068: the slot from 0x088297A8 goes through 0x088294D0 and 0x08A5B9EC (temp closed), then 0x0885EDF8 and 0x088D699C; 0x08A85B1C
// stores the result in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot; 0x08A5B9EC closes the slot.
void func_08834068(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088D699Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08841BD4: the slot from 0x088418B4 goes through 0x0884177C and 0x08A5B9EC (temp closed), then 0x0888EB9C and 0x0888FC14; 0x08A85B1C
// stores the result in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot; 0x08A5B9EC closes the slot.
void func_08841BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[4] = G[2]; call_here(rt, ctx, 0x0888FC14u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AC42FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    new_with_static(rt, ctx, 0xDACu, 0x08AC41F4u, 0x08D77198u, 0x08CD6660u);
}
void func_08ACC220(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    new_with_static(rt, ctx, 0xD4u, 0x08ACB73Cu, 0x08D77240u, 0x08CD6A70u);
}
void func_08ACCAB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    new_with_static(rt, ctx, 0x35Cu, 0x08ACC2BCu, 0x08D77250u, 0x08CD6AF8u);
}
// 0x088578B0: the slot from 0x088547C4 goes through 0x08854678 and 0x088A6608; 0x08A5B9EC closes the temp; 0x08932598 makes the
// value that 0x08A97A6C stores in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot; 0x08A5B9EC closes the slot.
void func_088578B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A6608u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08932598u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C3E840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    make_heap_8(rt, ctx, 0x08C3E6F0u);
}
// Index of the first entry (the table's count is at +8) whose first lookup (0x0893A104) is not -1 and whose second (0x0893A0D0)
// equals a1; -1 when none.
// 0x08805320: with a0 = 1 and a1 = 0xFFFF, 0x08AD09AC on 0x08CE27F4, then 0x08AC2B20 on (0x08CE27F0, 0x08CE27F4, 0x08CDC5AC) and
// tail-calls 0x08AC2B64(0x08CE27E8, 0x08805238, 0); with a0 = 0 and a1 = 0xFFFF it tail-calls 0x08AD09EC(0x08CE27F4, a1). Other calls
// return v0 = 0xFFFF (a1 not 0xFFFF) or 1 (a0 not 0 or 1).
void func_08805320(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0u}, {31u, 4u}});
        if (mode == 1u) {
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08CE27F4u;
            if (flag != 0xFFFFu) return;
            call_here(rt, ctx, 0x08AD09ACu);
            ctx.gpr[5] = 0x08CE27F4u;
            ctx.gpr[4] = 0x08CE27F0u;
            ctx.gpr[6] = 0x08CDC5ACu;
            call_here(rt, ctx, 0x08AC2B20u);
            ctx.gpr[4] = 0x08CE27E8u;
            ctx.gpr[5] = 0x08805238u;
            ctx.gpr[6] = 0u;
            tail = 0x08AC2B64u;
        } else if (mode == 0u) {
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08CE27F4u;
            if (flag != 0xFFFFu) return;
            tail = 0x08AD09ECu;
        } else {
            ctx.gpr[2] = 1u;
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
// 0x0880B678: with a0 = 1 and a1 = 0xFFFF, 0x08B88BA0 on (0x08CE2998, 0x08C98420, 0), then tail-calls 0x08A92114 with six arguments
// (0x08CE2980, 0x08C98430, 0xF0, 0x0880B648, 0x0880C578, 0x0880B66C); with a0 = 0 and a1 = 0xFFFF it tail-calls 0x08B88C48(0x08CE2998, a1).
// Other calls return v0 = 0xFFFF (a1 not 0xFFFF) or 1 (a0 not 0 or 1).
void func_0880B678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0u}});
        if (mode == 1u) {
            ctx.gpr[4] = 0x08CE2998u;
            ctx.gpr[5] = 0x08C98420u;
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[6] = 0u;
            if (flag != 0xFFFFu) return;
            call_here(rt, ctx, 0x08B88BA0u);
            ctx.gpr[4] = 0x08CE2980u;
            ctx.gpr[5] = 0x08C98430u;
            ctx.gpr[6] = 0xF0u;
            ctx.gpr[7] = 0x0880B648u;
            ctx.gpr[8] = 0x0880C578u;
            ctx.gpr[9] = 0x0880B66Cu;
            tail = 0x08A92114u;
        } else if (mode == 0u) {
            ctx.gpr[4] = 0x08CE2998u;
            ctx.gpr[2] = 0xFFFFu;
            if (flag != 0xFFFFu) return;
            tail = 0x08B88C48u;
        } else {
            ctx.gpr[2] = 1u;
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
// 0x088209A0: with a0 = 1 and a1 = 0xFFFF, 0x08B28DCC on 0x08CE2AE0, then the words at 0x08CE2AD8 and 0x08CE2ADC are cleared and the
// call returns v0 = v1 = 0x08CE0000. With a0 = 0 and a1 = 0xFFFF, 0x08A5B930 runs on each of those two words that is not 0, then it
// tail-calls 0x08B28DC4(0x08CE2AE0). Other calls return v0 = 0xFFFF.
void func_088209A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0u}});
        if (mode == 1u) {
            ctx.gpr[2] = 0xFFFFu;
            if (flag != 0xFFFFu) return;
            ctx.gpr[4] = 0x08CE2AE0u;
            call_here(rt, ctx, 0x08B28DCCu);
            ctx.gpr[2] = 0x08CE0000u;
            ctx.gpr[3] = 0x08CE0000u;
            put(rt, 0x08CE2ADCu, 0u);
            put(rt, 0x08CE2AD8u, 0u);
            return;
        }
        ctx.gpr[2] = 0xFFFFu;
        if (mode != 0u || flag != 0xFFFFu) return;
        ctx.gpr[2] = 0x08CE0000u;
        ctx.gpr[4] = word(rt, 0x08CE2AD8u);
        if (ctx.gpr[4] != 0u) call_here(rt, ctx, 0x08A5B930u);
        ctx.gpr[2] = 0x08CE0000u;
        ctx.gpr[4] = word(rt, 0x08CE2ADCu);
        if (ctx.gpr[4] != 0u) call_here(rt, ctx, 0x08A5B930u);
        ctx.gpr[4] = 0x08CE2AE0u;
        tail = 0x08B28DC4u;
    }
    if (tail != 0u) jump(ctx, tail);
}
// 0x0882ED78: returns at once when a2 is positive (signed); else the slot from 0x088297A8 goes through 0x088294D0 and 0x08A5B9EC (temp
// closed), then 0x0885E4B8 whose result the 0x08A85B1C takes; 0x08A5BAD8 releases the owner when it is not the slot; 0x08A5B9EC closes it.
void func_0882ED78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {18u, 0x18u}, {16u, 0x10u}, {31u, 0x1Cu}});
    const u32 temp = frame.at(4u);
    ctx.gpr[4] = temp;
    if (static_cast<s32>(count) > 0) return;
    call_here(rt, ctx, 0x088297A8u);
    u32 handle = word(rt, temp);
    if (handle == 0u) {
        ctx.gpr[4] = 0x08C9A2F8u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = handle;
    call_here(rt, ctx, 0x088294D0u);
    handle = ctx.gpr[2];
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = handle;
    call_here(rt, ctx, 0x0885E4B8u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = ctx.gpr[2];
    call_here(rt, ctx, 0x08A85B1Cu);
    if (owner != frame.at(0u)) {
        ctx.gpr[4] = owner;
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x088315AC: the slot from 0x088297A8 goes through 0x088294D0 and 0x08A5B9EC (temp closed), then 0x0885EDEC, and 0x088D5D98 on the
// handle + 4; 0x08A85B1C stores the result in the slot; 0x08A5BAD8 releases the caller's owner when it is not the slot.
void func_088315AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDECu); G[4] = G[2] + 4u; call_here(rt, ctx, 0x088D5D98u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088345D4: the slot from 0x088297A8 goes through 0x088294D0 and 0x08A5B9EC (temp closed), then 0x0885EDF8 and 0x088DA460; the float
// that 0x088DA460 returns is the argument (f12) of 0x08A87EEC, which takes the slot; 0x08A5BAD8 releases the owner when it is not the slot.
void func_088345D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088DA460u); ctx.fpr[12] = ctx.fpr[0]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08856E5C: a float-returning chain in a 0x30-byte frame (f20 saved): the slot from 0x088547C4 goes through 0x08854678 and 0x088A5AA0,
// whose float (kept in f20) is the argument (f12) of 0x08A87EEC that takes the slot; 0x08A5B9EC closes the temp; the owner is released
// by 0x08A5BAD8 when it is not the slot.
void func_08856E5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A5AA0u); ctx.fpr[20] = ctx.fpr[0]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x0885DB58: resets the record at a0: 0x088A6C18 on a0+0x50, 0x088A5938 on it, 0x088A6C18 on a0+0x120 with a0+0x50 as a1; clears the byte
// at +0x15, the bytes at +0x40/+0x41 and the words at +0x44/+0x48 (-1); then 0x08897470 on a0+0x58 with a2 and sets the byte at +0x40 to 1.
void func_0885DB58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 sub = self + 0x50u;
    const u32 mode = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 0xCu}});
    ctx.gpr[4] = sub;
    call_here(rt, ctx, 0x088A6C18u);
    ctx.gpr[4] = sub;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x088A5938u);
    ctx.gpr[4] = self + 0x120u;
    ctx.gpr[5] = sub;
    call_here(rt, ctx, 0x088A6C18u);
    store8(self + 0x15u, 0u);
    for (u32 i = 0; i < 2; ++i) {
        store8(self + 0x40u + i, 0u);
        put(rt, self + 0x44u + 4u * i, 0xFFFFFFFFu);
    }
    ctx.gpr[6] = 0xFFFFFFFFu;
    ctx.gpr[4] = self + 0x58u;
    ctx.gpr[5] = mode;
    call_here(rt, ctx, 0x08897470u);
    store8(self + 0x40u, 1u);
}
// 0x08872548: copies three vectors of a1 into a0 (+0x14 to +0x48, +0x20 to +0x54, +0x2C to +0x60) and a1's float +4 to +0x6C, then calls
// the function in the vtable slot 0x18 of a1 with a0 = a1 and stores its float result at +0x70.
static void copy_vec3_204(psprecomp::Runtime &rt, u32 dst, u32 src) {
    const float x = float_at(rt, src);
    const float y = float_at(rt, src + 4u);
    const float z = float_at(rt, src + 8u);
    put_float(rt, dst, x);
    put_float(rt, dst + 4u, y);
    put_float(rt, dst + 8u, z);
}
// 0x08872548 (a0 = self, a1 = source): copies the three vectors and the float of a1 into a0, then calls vtable slot 0x18 of a1
// with a0 = a1 and stores its float result at self + 0x70.
void func_08872548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 src = G[5];
        copy_vec3_204(rt, self + 0x48u, src + 0x14u);
        copy_vec3_204(rt, self + 0x54u, src + 0x20u);
        copy_vec3_204(rt, self + 0x60u, src + 0x2Cu);
        ctx.fpr[0] = float_at(rt, src + 4u);
        put_float(rt, self + 0x6Cu, ctx.fpr[0]);
        // Argument registers as the original leaves them at the virtual call.
        G[6] = self + 0x54u;
        G[7] = src + 0x2Cu;
        G[8] = self + 0x60u;
        G[2] = word(rt, src);
        G[3] = word(rt, G[2] + 0x18u);
        G[4] = src;
        call_here(rt, ctx, G[3]);
        put_float(rt, self + 0x70u, ctx.fpr[0]);
    }
    G[16] = s0;
}
// When the sampler at +0x54 exists and a1 < the count at +0x14: three queries of it at index a1 fill the record a2 (+0x34 a float,
// +0x38..+0x40, +0x44..+0x4C, +0x50); v0 is the last query's answer, else 0.
// 0x08883AE0: calls 0x08B4E648 and returns its v0 when a1 is 0; else 0x0886F8CC, 0x0886F8E4 and 0x0886F8DC on a1, then 0x0886F8C4 with
// (a1, that result); its result 3 tail-calls 0x0888329C(a0, a1, a1), any other result tail-calls 0x08882030(a0, a0, a1).
void func_08883AE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {31u, 8u}});
        call_here(rt, ctx, 0x08B4E648u);
        if (second != 0u) {
            ctx.gpr[4] = second;
            call_here(rt, ctx, 0x0886F8CCu);
            ctx.gpr[4] = second;
            call_here(rt, ctx, 0x0886F8E4u);
            ctx.gpr[4] = second;
            call_here(rt, ctx, 0x0886F8DCu);
            ctx.gpr[5] = ctx.gpr[2];
            ctx.gpr[4] = second;
            call_here(rt, ctx, 0x0886F8C4u);
            if (ctx.gpr[2] == 3u) {
                ctx.gpr[4] = first;
                ctx.gpr[5] = second;
                ctx.gpr[6] = second;
                tail = 0x0888329Cu;
            } else {
                ctx.gpr[4] = first;
                ctx.gpr[5] = first;
                ctx.gpr[6] = second;
                tail = 0x08882030u;
            }
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
// 0x088937E0 (a0 = self): calls 0x08B344E0 and 0x08B3457C on self + 4, swaps the signed bytes at self + 1 and + 2, then when
// the flag at self + 0x2C is 1 clears it and calls 0x0889349C(self, frame) with the frame set to 0x1A, 0, 0, 0 and a zero byte at +0x14.
void func_088937E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0xB0u); G[16] = G[4] + 4u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[3] = sext(load8(G[17] + 1u), 8); G[2] = sext(load8(G[17] + 2u), 8); store8(G[17] + 2u, G[3]); store8(G[17] + 1u, G[2]); call_here(rt, ctx, 0x08B3457Cu); G[3] = G[17] + 0x2Cu; G[4] = word(rt, G[3]); G[2] = (G[4] ^ 1u) != 0u ? 1u : 0u; if (G[2] != 0u) G[2] = 1u; else { put(rt, G[3], G[2]); G[2] = 1u; } if (G[4] == G[2]) { G[2] = 0x1Au; G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(8u), 0u); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(0x10u), 0u); store8(frame.at(0x14u), 0u); call_here(rt, ctx, 0x0889349Cu); } } G[16] = s0; G[17] = s1; }
// 0x08897190: 0x08931B74 and 0x08931D70 on a 0x30-byte scratch (a0 = scratch, a2/a3 kept); when the second answers non-zero, the record
// at *a0 gets three bytes from 0x089317A8, 0x089317CC and 0x0893179C (at +0xA8, +0xAB, +0xAE) and zeros at +0xA9, +0xAA, +0xAC, +0xAD, +0xAF;
// 0x08931C38 on the scratch closes it.
void func_08897190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x2Cu}});
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08931B74u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[6] = a2;
    ctx.gpr[7] = a3;
    call_here(rt, ctx, 0x08931D70u);
    if (ctx.gpr[2] != 0u) {
        const u32 target = word(rt, record);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x089317A8u);
        const u32 cell = target + 0xA8u;
        store8(cell, ctx.gpr[2]);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x089317CCu);
        store8(cell + 3u, ctx.gpr[2]);
        store8(cell + 4u, 0u);
        store8(cell + 5u, 0u);
        store8(cell + 7u, 0u);
        store8(cell + 1u, 0u);
        store8(cell + 2u, 0u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x0893179Cu);
        store8(cell + 6u, ctx.gpr[2]);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08931C38u);
}
// 0x0889A100: when a0+0x68 holds a node, its entry (+0x68) gets 0x08AF93DC(its first word) and its link at +4 = a0+0xB0C; a node whose
// +0x48 word is 0 takes the +0x48 word of the first node in a0's chain (+0x20, else 0) and tail-calls 0x08AF8EB4(node, 0); else it returns the +0x48 word.
void func_0889A100(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[6] = 0x08C89A88u;
    ctx.gpr[7] = 0xEu;
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 0xCu}});
        const u32 node = word(rt, self + 0x68u);
        if (node != 0u) {
            const u32 entry = word(rt, node + 0x68u);
            ctx.gpr[4] = word(rt, entry);
            ctx.gpr[5] = entry;
            call_here(rt, ctx, 0x08AF93DCu);
            put(rt, entry + 4u, self + 0xB0Cu);
            ctx.gpr[4] = node;
            ctx.gpr[5] = 0u;
            const u32 slot = word(rt, node + 0x48u);
            ctx.gpr[2] = slot;
            if (slot == 0u) {
                const u32 link = word(rt, self + 0x20u);
                const u32 next = link != 0u ? word(rt, link + 8u) : 0u;
                put(rt, node + 0x48u, word(rt, next + 0x48u));
                tail = 0x08AF8EB4u;
            }
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
void func_088A15B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 record = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 sampler = word(rt, self + 0x54u);
    ctx.gpr[2] = 0u;
    if (sampler == 0u || !(static_cast<s32>(index) < static_cast<s32>(word(rt, self + 0x14u)))) return;
    call_args(rt, ctx, 0x08959344u, {sampler, index, record + 0x44u, record + 0x48u, record + 0x4Cu});
    put_float(rt, record + 0x34u, ctx.fpr[0]);
    call_args(rt, ctx, 0x0895935Cu, {word(rt, self + 0x54u), index, record + 0x50u, 0x80u});
    call_args(rt, ctx, 0x089592BCu, {word(rt, self + 0x54u), index, record + 0x38u, record + 0x3Cu, record + 0x40u});
}
// With the object at +0x14: f12 = the float at +0x28 after 0x08A3A4CC, then 0x08ABCA10 (positive) or 0x08ABC958 (else, f12 = the
// original f12) answers the handle stored at +0x18. f12 / f13 carry the extent and the original scale.
// 0x088A5DB8: a0 is a pointer to a record pointer. 0x088A579C on the record: when it answers 0, 0x088A5D50 runs on the record and the
// call is owned; 0x0892F95C(record->+0x4C0, 0x1A, a1) answers two words; an owned call then closes with 0x088A5748. Answers 1 unless both
// words are -1.
void func_088A5DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0u; G[18] = G[4]; G[16] = G[5]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x088A579Cu); if (G[2] != 0u) G[2] = word(rt, G[18]); else { G[4] = word(rt, G[18]); G[19] = 1u; call_here(rt, ctx, 0x088A5D50u); G[2] = word(rt, G[18]); } G[6] = G[16]; G[5] = 0x1Au; G[4] = word(rt, G[2] + 0x4C0u); call_here(rt, ctx, 0x0892F95Cu); G[16] = G[2]; G[17] = G[3]; if (G[19] != 0u) { G[4] = word(rt, G[18]); call_here(rt, ctx, 0x088A5748u); } G[3] = 0xFFFFFFFFu; G[2] = 0u; if (G[16] != G[3] || G[17] != G[3]) G[2] = 1u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x088B2DB0 (a0 = an owner, a1 = an index, a2 = a value): when the index is non-negative and below the count at +0x2E0 and
// bit (index & 31) of the owner's table at +0x2F0 is set, 0x088B4F3C(table at +0x2DC + index * 0x400, value) runs and its
// answer is v0, else 0.
void func_088B2DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    const u32 value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 table = self + 0x2DCu;
    if (index < 0 || !(index < static_cast<s32>(word(rt, table + 4u)))) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 bits = word(rt, self + 0x2F0u) + (static_cast<u32>(index) >> 5) * 4u;
    if ((word(rt, bits) & (1u << (static_cast<u32>(index) & 31u))) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_args(rt, ctx, 0x088B4F3Cu, {word(rt, table) + (static_cast<u32>(index) << 10), value});
}
// 0x088E5DC4 (a0 = a pointer to a holder, a2 = a record): 0x088E511C(*a0) answers whether the lock at holder + 0x4C8 is
// to be taken (to 1, released to 0 again) with 0 as the answer; when the answer is 0 instead and that word is 4, it stores 0
// there and answers the record's +0xC; 0 otherwise.
void func_088E5DC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = word(rt, ctx.gpr[4]);
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    call_here(rt, ctx, 0x088E511Cu);
    if (ctx.gpr[2] != 0u) {
        const u32 lock = self + 0x4C8u;
        if (word(rt, lock) == 0u) {
            put(rt, lock, 1u);
            if (word(rt, lock) == 1u) put(rt, lock, 0u);
        }
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 region = self + 0x4C0u;
    if (word(rt, region + 8u) == 4u) {
        put(rt, region + 8u, 0u);
        ctx.gpr[2] = word(rt, region + 0xCu);
        return;
    }
    ctx.gpr[2] = 0u;
}
// 0x088EC28C (a0 = an index, a1 = a first argument, a2 = a count, a3 = a block): locks block + 0xEC (0x08B344E0), then,
// when the object at block + index * 4 + 0x5A8 exists, 0x08B36018(a1, 0, count) and 0x08B7C830(a1, object + 0xB,
// min(count - 1, 0x10)) run; 0x08B3457C(block + 0xEC) finishes.
void func_088EC28C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 block = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame,
                         {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    const u32 region = block + 0xECu;
    call_args(rt, ctx, 0x08B344E0u, {region});
    const u32 object = word(rt, block + index * 4u + 0x5A8u);
    if (object != 0u) {
        call_args(rt, ctx, 0x08B36018u, {first, 0u, count});
        call_args(rt, ctx, 0x08B7C830u, {first, object + 0xBu, count < 0x11u ? count - 1u : 0x10u});
    }
    ctx.gpr[4] = region;
    jump(ctx, 0x08B3457Cu);
}
// 0x08907874 (a0 = a table whose first word is the entry count, f12 = a key): binary-searches the lowest of the count
// 8-byte entries whose +4 float is not below f12, then interpolates between the floats at +8, +0xC and +0x10 around that
// entry into f0; v0 ends at count - 1 and a0 at count - 2.
void func_08907874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const s32 count = static_cast<s32>(word(rt, table));
    s32 low = 0;
    s32 high = count;
    while (low < high) {
        const s32 middle = (high + low) >> 1;
        if (ctx.fpr[12] < float_at(rt, table + static_cast<u32>(middle) * 8u + 4u)) high = middle;
        else low = middle + 1;
    }
    s32 nearest = low - 1;
    if (!(nearest < count - 1)) nearest = count - 2;
    ctx.gpr[2] = static_cast<u32>(count) - 1u;
    ctx.gpr[4] = static_cast<u32>(count) - 2u;
    const u32 base = table + static_cast<u32>(nearest) * 8u;
    const u32 next = base + 8u;
    const float below = float_at(rt, base + 4u);
    const float first = float_at(rt, next);
    const float above = float_at(rt, next + 4u);
    const float last = float_at(rt, next + 8u);
    ctx.fpr[0] = first + (last - first) * (ctx.fpr[12] - below) / (above - below);
}
// 0x0891A8F0 (a0 = a record, a1 = an output block, a2 = an owner): 0x088D390C(owner->+0x61C, frame, frame + 0xC, 6) with
// f12 = the record's +0xC and f13 = 0 fills the frame; its six floats become the block's +0x40 and +0x50 triples, then
// 0x088D2BC8(owner->+0x61C) answers f0, stored at the record's +0xC.
void func_0891A8F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); ctx.fpr[13] = 0.0f; G[7] = 6u; G[18] = G[6]; G[17] = G[4]; G[16] = G[5]; G[5] = frame.at(0u); G[4] = word(rt, G[6] + 0x61Cu); ctx.fpr[12] = float_at(rt, G[17] + 0xCu); G[6] = frame.at(0xCu); call_here(rt, ctx, 0x088D390Cu); ctx.fpr[4] = float_at(rt, frame.at(4u)); ctx.fpr[1] = float_at(rt, frame.at(8u)); ctx.fpr[3] = float_at(rt, frame.at(0xCu)); ctx.fpr[5] = float_at(rt, frame.at(0x10u)); ctx.fpr[2] = float_at(rt, frame.at(0x14u)); ctx.fpr[0] = float_at(rt, frame.at(0u)); G[2] = G[16] + 0x40u; G[3] = G[16] + 0x50u; put_float(rt, G[16] + 0x40u, ctx.fpr[0]); put_float(rt, G[2] + 8u, ctx.fpr[1]); put_float(rt, G[2] + 4u, ctx.fpr[4]); put_float(rt, G[16] + 0x50u, ctx.fpr[3]); put_float(rt, G[3] + 8u, ctx.fpr[2]); put_float(rt, G[3] + 4u, ctx.fpr[5]); G[4] = word(rt, G[18] + 0x61Cu); ctx.fpr[12] = float_at(rt, G[17] + 0xCu); call_here(rt, ctx, 0x088D2BC8u); put_float(rt, G[17] + 0xCu, ctx.fpr[0]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x0892B558 (a0 = a record): clears the frame bytes +0x16..+0x1F and +3, has 0x08948B54(sp) fill the frame, then copies the
// eight bytes at sp + 0x16 to the record's +0x16, the frame bytes +0x1E and +0x1F to +0x1E and +0x1F and the frame byte +3 to
// +3; v0 ends at the record + 0x16.
void func_0892B558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    for (u32 offset = 0x16u; offset <= 0x1Fu; ++offset) store8(frame.at(offset), 0u);
    store8(frame.at(3u), 0u);
    call_args(rt, ctx, 0x08948B54u, {frame.at(0u)});
    const u32 data = frame.at(0x16u);
    const u32 first = load8(data) | (load8(data + 1u) << 8) | (load8(data + 2u) << 16) | (load8(data + 3u) << 24);
    const u32 second =
        load8(data + 4u) | (load8(data + 5u) << 8) | (load8(data + 6u) << 16) | (load8(data + 7u) << 24);
    const u32 flag = load8(frame.at(3u));
    const u32 second_last = load8(frame.at(0x1Eu));
    const u32 last = load8(frame.at(0x1Fu));
    store8(record + 0x16u, first);
    store8(record + 0x17u, first >> 8);
    store8(record + 0x18u, first >> 16);
    store8(record + 0x19u, first >> 24);
    store8(record + 0x1Au, second);
    store8(record + 0x1Bu, second >> 8);
    store8(record + 0x1Cu, second >> 16);
    store8(record + 0x1Du, second >> 24);
    store8(record + 3u, flag);
    store8(record + 0x1Fu, last);
    store8(record + 0x1Eu, second_last);
    ctx.gpr[2] = record + 0x16u;
}
// 0x08930C0C (a0 = a first key part, a1 = a second key part): 0x089364AC(0x089363FC(), a0, 0) looks the pair up; when both
// its words are -1 the lookup is retried with 0x26 and a pair that is still -1 becomes a null answer; otherwise
// 0x08930B60(first, second, a1) answers the result.
void func_08930C0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    for (u32 attempt = 0; attempt < 2u; ++attempt) {
        const u32 handle = call_args(rt, ctx, 0x089363FCu, {self});
        const u32 first = call_args(rt, ctx, 0x089364ACu, {handle, self, attempt == 0u ? 0u : 0x26u});
        const u32 second = ctx.gpr[3];
        if (first != 0xFFFFFFFFu || second != 0xFFFFFFFFu) {
            ctx.gpr[2] = call_args(rt, ctx, 0x08930B60u, {first, second, mode});
            return;
        }
    }
    ctx.gpr[2] = 0u;
}
// 0x08936D20 (a0 = an object): vtable 0x08CC67B8, its two sub-objects at +0x1F4 and +0x2D0 initialised (0x08938EAC), -1 at
// +8, 0 at +4, both 0x2C-entry words at +0x8C and +0x13C cleared, +0x1EC and +0x1F0 cleared, and the 8 bytes at 0x08CA21E4
// copied to +0xC; v0 is the object + 0xC.
void func_08936D20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    put(rt, self, 0x08CC67B8u);
    call_args(rt, ctx, 0x08938EACu, {self + 0x1F4u});
    call_args(rt, ctx, 0x08938EACu, {self + 0x2D0u});
    put(rt, self + 8u, 0xFFFFFFFFu);
    put(rt, self + 4u, 0u);
    for (u32 entry = 0; entry < 0x2Cu; ++entry) {
        put(rt, self + 0x8Cu + entry * 4u, 0u);
        put(rt, self + 0x13Cu + entry * 4u, 0u);
    }
    put(rt, self + 0x1ECu, 0u);
    put(rt, self + 0x1F0u, 0u);
    const u32 initial = 0x08CA21E4u;
    put(rt, self + 0xCu, word(rt, initial));
    put(rt, self + 0x10u, word(rt, initial + 4u));
    ctx.gpr[2] = self + 0xCu;
}
void func_0893A174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const s32 count = static_cast<s32>(word(rt, table + 8u));
    s32 found = -1;
    for (s32 index = 0; index < count; ++index) {
        const u32 first = word(rt, call_args(rt, ctx, 0x0893A104u, {table, static_cast<u32>(index)}));
        if (first == 0xFFFFFFFFu) continue;
        const u32 second = word(rt, call_args(rt, ctx, 0x0893A0D0u, {table, static_cast<u32>(index)}));
        if (second == key) {
            found = index;
            break;
        }
    }
    ctx.gpr[2] = static_cast<u32>(found);
}
// 0x0893A210 (a0 = a table with its count at +8): the index of the smallest value 0x0893A104 answers (the word at its
// answer) among the count entries, stopping early at -1; -1 when the count is not positive.
void func_0893A210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame,
                         {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    const s32 count = static_cast<s32>(word(rt, table + 8u));
    s32 best = 0x7FFFFFFF;
    u32 best_index = 0xFFFFFFFFu;
    for (s32 index = 0; index < count; ++index) {
        const s32 value = static_cast<s32>(word(rt, call_args(rt, ctx, 0x0893A104u, {table, static_cast<u32>(index)})));
        if (value < best) {
            best = value;
            best_index = static_cast<u32>(index);
        }
        if (best == -1) break;
    }
    ctx.gpr[2] = best_index;
}
// 1 when the two ranges (begin at +0, end at +4) hold as many 0x20-byte elements and 0x08A0B180 answers 0 for each pair, else 0.
// 0x0894161C (a0 = ?, a1 = the first destination, a2 = the second destination, a3 = a count in 0..255, t0 and t1 = the
// sources): for each of the count bytes, the first destination gets byte * 0.0017453292 and the second byte * 0.2 * pi/180;
// then a1 = the count, a2 = the original a1, a3 = the original a2, t0 = t1 = 0 and 0x08946734 continues.
void func_0894161C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[7] & 0xFFu;
    const u32 first_source = ctx.gpr[8];
    const u32 second_source = ctx.gpr[9];
    const u32 first_out = ctx.gpr[5];
    const u32 second_out = ctx.gpr[6];
    for (u32 index = 0; index < count; ++index) {
        put_float(rt, first_out + index * 4u,
                  static_cast<float>(static_cast<s32>(load8(first_source + index))) * std::bit_cast<float>(0x3E8E38E4u));
        put_float(rt, second_out + index * 4u,
                  static_cast<float>(static_cast<s32>(load8(second_source + index))) * std::bit_cast<float>(0x3E4CCCCDu) *
                      std::bit_cast<float>(0x3C8EFA35u));
    }
    ctx.gpr[5] = count;
    ctx.gpr[6] = first_out;
    ctx.gpr[7] = second_out;
    ctx.gpr[8] = 0u;
    ctx.gpr[9] = 0u;
    jump(ctx, 0x08946734u);
}
// 0x0894A520 (a0 = a game object): sums over the four entries 0..3 the product of the float at +8 of the table
// 0x0894268C answers (indexed by the byte at +0xE9 of 0x08955300(a0, i)) and that table's own first float; f0 is the sum.
void func_0894A520(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}, {52u, 0x20u}});
    const u32 table = word(rt, self + 0xCu);
    float total = 0.0f;
    for (u32 slot = 0; slot < 4u; ++slot) {
        const u32 entry = call_args(rt, ctx, 0x08955300u, {self, slot});
        const u32 index = load8(entry + 0xE9u);
        const u32 values = call_args(rt, ctx, 0x0894268Cu, {table, slot, index});
        // of two NaNs the FPU's first operand stays (the entry's weight; the running total)
        total = add_keeping_nan(total, mul_keeping_nan(float_at(rt, values + index * 4u + 8u), float_at(rt, values)));
    }
    ctx.fpr[0] = total;
}
// 0x0894E678: copies the bytes at 0x08CDE641 and 0x08CDE642 into 0x08CF2F0C and 0x08CF2F10, then, over the two 3-byte
// entries at 0x08CDE643, writes three floats per 4 bytes at 0x08CF2F14 (r * 0.0017453292, g * 10.0, b) and clears the first
// word when a zero byte is met; that word goes back to 0x08CF2F0C and v0 keeps the last byte read.
void func_0894E678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = 0x08CDE508u;
    const u32 state = 0x08CF2F0Cu;
    u32 selected = load8(base + 0x139u);
    put(rt, state, selected);
    put(rt, state + 4u, load8(base + 0x13Au));
    u32 out = 0x08CF2F14u;
    u32 last = 0u;
    for (u32 entry = 0x08CDE643u; entry != 0x08CDE645u; ++entry) {
        last = load8(entry);
        const u32 green = load8(entry + 2u);
        const u32 blue = load8(entry + 4u);
        if (last == 0u) selected = 0u;
        put_float(rt, out, static_cast<float>(static_cast<s32>(last)) * std::bit_cast<float>(0x3AE4C388u));
        put_float(rt, out + 0x10u, static_cast<float>(static_cast<s32>(blue)));
        put_float(rt, out + 8u, static_cast<float>(static_cast<s32>(green)) * 10.0f);
        out += 4u;
    }
    put(rt, state, selected);
    ctx.gpr[2] = last;
}
// 0x089A6C20 (a0 = an object, a1 = a new value): under the lock 0x08CF4994, hands the value to the holder at a0 + 0x14
// (0x089A32B4 with the value staged on the frame), releases the replaced holder and the staged temporary, sets 0x64 at the
// new holder's +0x134 and unlocks (0x08B3457C).
void func_089A6C20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {31u, 0x24u}});
    call_args(rt, ctx, 0x08B344E0u, {0x08CF4994u});
    put(rt, frame.at(0u), value);
    const u32 staged = frame.at(4u);
    call_args(rt, ctx, 0x089A32B4u, {staged, frame.at(0u)});
    if (self + 0x14u != staged) call_args(rt, ctx, 0x08A5BAD8u, {self + 0x14u, word(rt, staged)});
    call_args(rt, ctx, 0x08A5B9ECu, {staged});
    const u32 holder = word(rt, self + 0x14u);
    if (holder != 0u) put(rt, holder + 0x134u, 0x64u);
    call_args(rt, ctx, 0x08B3457Cu, {0x08CF4994u});
}
// 0x089AD9FC (a0 = an object, a2 = a flag): when the flag is 0, 0x089AB370 fills the frame's +8 record, the word at the
// object's +0xB8 (asserted non-null) is staged at the frame's +0 and assigned through 0x08A76AAC(frame + 4, frame), and the
// replaced holder and both temporaries are released; v0 keeps the caller's value when the flag is set.
void func_089AD9FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    if (flag != 0u) return;
    const u32 record = frame.at(8u);
    const u32 staged = frame.at(4u);
    call_args(rt, ctx, 0x089AB370u, {record});
    const u32 object = word(rt, record);
    if (object == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08CA50C4u});
    put(rt, frame.at(0u), word(rt, object + 0xB8u));
    call_args(rt, ctx, 0x08A76AACu, {staged, frame.at(0u)});
    if (self != staged) call_args(rt, ctx, 0x08A5BAD8u, {self, word(rt, staged)});
    call_args(rt, ctx, 0x08A5B9ECu, {staged});
    call_args(rt, ctx, 0x08A5B9ECu, {record});
}
// 0x089AF974 (a0 = an object): 0x089AA658(frame, a0) fills the frame, 0x089AF91C(a0) answers a count, and one more is added
// when the object at the frame's +0 (asserted non-null) answers true through both 0x089A717C and 0x089A7120; v0 is that sum.
void func_089AF974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    call_args(rt, ctx, 0x089AA658u, {frame.at(0u), self});
    const u32 counted = call_args(rt, ctx, 0x089AF91Cu, {self});
    u32 object = word(rt, frame.at(0u));
    if (object == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08CA50ACu});
    u32 extra = 0u;
    if (call_args(rt, ctx, 0x089A717Cu, {object}) != 0u) {
        object = word(rt, frame.at(0u));
        if (object == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08CA50ACu});
        extra = call_args(rt, ctx, 0x089A7120u, {object}) != 0u ? 1u : 0u;
    }
    call_args(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = extra + counted;
}
// 0x089B5B3C (a0 = an owner, a1 = a limit): counts down from (0x08A008BC of the list at +0x124) - 1 over the owner's chain
// (first node at +0xF8, next by 0x08965BCC), skipping nodes whose +0xE0 flags hold 0x1000, and answers the position of the
// first remaining node at a position <= a1 for which 0x089660E8 answers 0; -1 when none or when there is no owner.
void func_089B5B3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 limit = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    s32 position = -1;
    if (word(rt, self + 0x124u) != 0u) {
        position = static_cast<s32>(call_args(rt, ctx, 0x08A008BCu, {word(rt, self + 0x124u)})) - 1;
        u32 node = word(rt, word(rt, self + 0x124u) + 0xF8u);
        bool found = false;
        while (node != 0u) {
            if ((word(rt, node + 0xE0u) & 0x1000u) == 0u) {
                if (!(limit < position) && call_args(rt, ctx, 0x089660E8u, {node}) == 0u) {
                    found = true;
                    break;
                }
                --position;
            }
            node = call_args(rt, ctx, 0x08965BCCu, {node});
        }
        if (!found) position = -1;
    }
    ctx.gpr[2] = static_cast<u32>(position);
}
// Replaces `count` (a3) elements at `position` (a2) of the string whose data pointer is *a0 (size word at data - 0xC) when the range
// fits (position + count <= size, unsigned); 0x08B8D5D8 gets (data + position, data + size, a1, count + a1, 0x08B8D5C4) and the answer
// is its result as an offset from data, -1 when it does not fit or when it stopped at the end with a non-empty count.
// 0x089C4810 (a1 = a mode): 1 and 0 run 0x08B58874(0x8002), 0x08B584D0(0x400, 0x302, 1 or 0x303) and
// 0x08B58744(6, 0, 0xFF) and finish at 0x08B58874; 2 runs 0x08B54FB8(0x8002) and finishes there; both ends get a0 = 0x6F,
// and any other mode answers 2.
void func_089C4810(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 target = 0u;
    if (mode == 1u || mode == 0u) {
        call_args(rt, ctx, 0x08B58874u, {0x8002u});
        call_args(rt, ctx, 0x08B584D0u, {0x400u, 0x302u, mode == 1u ? 1u : 0x303u});
        call_args(rt, ctx, 0x08B58744u, {6u, 0u, 0xFFu});
        target = 0x08B58874u;
    } else if (mode == 2u) {
        call_args(rt, ctx, 0x08B54FB8u, {0x8002u});
        target = 0x08B54FB8u;
    } else {
        ctx.gpr[2] = 2u;
        return;
    }
    ctx.gpr[4] = 0x6Fu;
    jump(ctx, target);
}
void func_089C843C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[5] = 4u;
    ctx.gpr[4] = 0xCu;
    if (word(rt, self + 0x2Cu) != 0u) {
        const u32 block = call_args(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
        ctx.gpr[5] = self + 0x30u;
        if (block + 8u != 0u) put(rt, block + 8u, word(rt, self + 0x2Cu));
        call_args(rt, ctx, 0x08B5C078u, {block, self + 0x30u});
    }
    const u32 node = call_args(rt, ctx, 0x08B62344u, {0x30u});
    const u32 first_head = node + 4u;
    const u32 second = node + 0x18u;
    const u32 second_head = node + 0x1Cu;
    put(rt, node + 0x14u, 0u);
    put(rt, node + 0x10u, first_head);
    put(rt, node + 4u, 0u);
    put(rt, node + 8u, 0u);
    put(rt, node + 0xCu, first_head);
    put(rt, second + 0x10u, second_head);
    put(rt, second + 4u, 0u);
    put(rt, second + 0x14u, 0u);
    put(rt, second + 8u, 0u);
    put(rt, second + 0xCu, second_head);
    put(rt, self + 0x2Cu, node);
}
// Initialises the object: vtable 0x08CD6FC8, 0xC8 at +0x2C, 1.0 at +0x34 and +0x38, zeroes elsewhere up to +0x44, then its two
// 16-byte sub-objects at +4 and +0x14 (0x08AD7CA0 each, their first word cleared afterwards).
// 0x089C95D4 (a0 = an object): vtable 0x08CBB888, its +0x14 sub-object's slots cleared around 0x08C012FC, 0x089C946C on the
// object, 0x08C01C34 on +0x48, releases at +0x40, +0x3C and +0x38, 0x08C00980 on +0x30 and 0x08C012FC once more;
// 0x08A780B0(object) finishes.
void func_089C95D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBB888u; G[17] = G[4] + 0x14u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] = G[17]; G[5] = word(rt, G[17] + 8u); call_here(rt, ctx, 0x08C012FCu); G[2] = G[16] + 0x18u; put(rt, G[17] + 0x10u, G[2]); G[4] = G[16]; put(rt, G[17] + 0xCu, G[2]); put(rt, G[17] + 8u, 0u); put(rt, G[17] + 0x14u, 0u); call_here(rt, ctx, 0x089C946Cu); G[4] = G[16] + 0x48u; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C01C34u); G[4] = G[16] + 0x40u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x3Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x38u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x08C00980u); G[5] = word(rt, G[17] + 8u); G[4] = G[17]; call_here(rt, ctx, 0x08C012FCu); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A780B0u); }
// 0x089D60F4 (a0 = an object): 0x089D5DF4(&record) fills the frame, the object at the frame's +0 (asserted non-null) lends
// its +0x24 word (or 0 when that word's +4 is 0) through the frame's +4 on to 0x08A76AAC(frame + 8, frame + 4); the replaced
// holder and the temporaries are released afterwards.
void func_089D60F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089D5DF4u); G[4] = 0x08CA6E2Cu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x24u); G[5] = frame.at(4u); G[4] = G[17]; if (G[3] != 0u) { G[2] = word(rt, G[3] + 4u); if (G[2] == 0u) G[3] = 0u; } put(rt, frame.at(4u), G[3]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A0B1A4 (a0 and a1 = two ranges, begin at +0 and end at +4): 1 when both hold as many 0x20-byte elements and
// 0x08A0B180 answers 0 for every pair of them, 0 otherwise.
void func_08A0B1A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 left = ctx.gpr[4];
    const u32 right = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame,
                         {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 left_first = word(rt, left);
    const u32 right_first = word(rt, right);
    const s32 count = static_cast<s32>(sra(word(rt, left + 4u) - left_first, 5));
    const s32 other_count = static_cast<s32>(sra(word(rt, right + 4u) - right_first, 5));
    bool equal = false;
    if (count == other_count) {
        equal = true;
        for (s32 index = 0; index < count; ++index) {
            const u32 offset = static_cast<u32>(index) * 0x20u;
            if (call_args(rt, ctx, 0x08A0B180u, {left_first + offset, right_first + offset}) != 0u) {
                equal = false;
                break;
            }
        }
    }
    ctx.gpr[2] = equal ? 1u : 0u;
}
// Counts down from (0x08A008BC of the list owner at +0x124) - 1 over the owner's chain (first node at owner + 0xF8, next by
// 0x08965BCC), skipping nodes whose flags (+0xE0) have 0x1000; the answer is the position of the first remaining node for which
// 0x089660E8 answers 0 at a position <= a1 (nodes at a position > a1 only count down); -1 when none or no owner.
// 0x08A14650: when a2 > 0, the method at +0x3C of the object at word(a3) is called on that object (flag = its v0 != 0, else 1);
// 0x08A14610 fills a stack slot with the handle (a1 = mode), 0x08A14374 takes the handle and the flag, and 0x08A5B9EC releases the slot.
void func_08A14650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = 1u; G[17] = G[5]; if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); G[4] = 0x08CA9A08u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[18] = G[2] != 0u ? 1u : 0u; } G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x08A14610u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA9A6Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x08A14374u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A20360: when a1 > 0, 0x08AC32A4 is called, then the method at +0x54 of the object at word(a2) on that object, then
// 0x08AC3384 with the first call's v0 (f12 = the method's f0). Then a tail jump to 0x08A202F0 with a0, a1, a2 as they came in and a3 = 5.
void func_08A20360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        const u32 mode = ctx.gpr[5];
        const u32 owner_slot = ctx.gpr[6];
        if (static_cast<s32>(mode) > 0) {
            call_here(rt, ctx, 0x08AC32A4u);
            const u32 value = ctx.gpr[2];
            const u32 object = word(rt, owner_slot);
            ctx.gpr[4] = 0x08CAA6B4u;
            if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            const u32 vtable = word(rt, object);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable + 0x54u);
            ctx.gpr[4] = object;
            call_here(rt, ctx, ctx.gpr[2]);
            ctx.fpr[12] = ctx.fpr[0];
            ctx.gpr[4] = value;
            call_here(rt, ctx, 0x08AC3384u);
        }
        ctx.gpr[4] = self;
        ctx.gpr[5] = mode;
        ctx.gpr[6] = owner_slot;
        ctx.gpr[7] = 5u;
    }
    jump(ctx, 0x08A202F0u);
}
// 0x08A238A8: for the owner at +0x5C (when set): 0x08ABB72C with f12 = +0x74, 0x08ABB6D4 with f12 = +0x78 and f13 = +0x7C, then
// 0x08ABB6A4 with +0x70 truncated to an integer. The same with +0x60, +0x80, +0x84, +0x88 (its last call is a tail jump).
void func_08A238A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4] + 0x5Cu); G[4] = G[2]; if (G[2] != 0u) { ctx.fpr[12] = float_at(rt, G[16] + 0x74u); call_here(rt, ctx, 0x08ABB72Cu); G[4] = word(rt, G[16] + 0x5Cu); ctx.fpr[13] = float_at(rt, G[16] + 0x7Cu); ctx.fpr[12] = float_at(rt, G[16] + 0x78u); call_here(rt, ctx, 0x08ABB6D4u); ctx.fpr[0] = float_at(rt, G[16] + 0x70u); G[4] = word(rt, G[16] + 0x5Cu); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); call_here(rt, ctx, 0x08ABB6A4u); } G[2] = word(rt, G[16] + 0x60u); G[4] = G[2]; if (G[2] == 0u) { G[16] = s0; return; } ctx.fpr[12] = float_at(rt, G[16] + 0x80u); call_here(rt, ctx, 0x08ABB72Cu); G[4] = word(rt, G[16] + 0x60u); ctx.fpr[12] = float_at(rt, G[16] + 0x84u); ctx.fpr[13] = float_at(rt, G[16] + 0x88u); call_here(rt, ctx, 0x08ABB6D4u); ctx.fpr[0] = float_at(rt, G[16] + 0x70u); G[4] = word(rt, G[16] + 0x60u); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); } G[16] = s0; jump(ctx, 0x08ABB6A4u); }
// 0x08A30DAC: 0x08B31950 fills the stack slots (a byte flag at +0, two words at +4 and +8) for the object a0 (the flag is the
// result). Then 0x08A85B1C on the slot that holds the chosen object, 0x08A5BAD8 when it differs from a0, and 0x08A5B9EC releases it.
void func_08A30DAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 flag_slot = frame.at(0u);
    const u32 first_slot = frame.at(4u);
    const u32 second_slot = frame.at(8u);
    ctx.gpr[4] = 0x08D69170u;
    ctx.gpr[5] = flag_slot;
    call_here(rt, ctx, 0x08B31950u);
    ctx.gpr[4] = second_slot;
    ctx.gpr[5] = 0u;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[5] = static_cast<u32>(load8(flag_slot));
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = self;
        if (self != second_slot) {
            ctx.gpr[5] = word(rt, second_slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = second_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[4] = first_slot;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = self;
        if (self != first_slot) {
            ctx.gpr[5] = word(rt, first_slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = first_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A33BD4: 0x08A33604 fills a stack slot with an object; its +0x14 part goes to 0x08B1B668 (v0, v1 kept), the object is
// released with 0x08A5B9EC, then 0x08A83160 takes the stack slot with v0 and v1. Last, 0x08A5BAD8 (when a0 differs from the
// slot) and 0x08A5B9EC release the slot.
void func_08A33BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[19]; call_here(rt, ctx, 0x08A33604u); G[4] = 0x08CACCECu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1B668u); G[16] = G[2]; G[17] = G[3]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x08A83160u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A3A520(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    const float scale = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = word(rt, self + 0x14u);
    ctx.gpr[2] = owner;
    if (owner == 0u) return;
    ctx.fpr[12] = float_at(rt, self + 0x28u);
    call_here(rt, ctx, 0x08A3A4CCu);
    const float extent = float_at(rt, self + 0x28u);
    ctx.fpr[13] = scale;
    ctx.fpr[12] = extent;
    ctx.gpr[6] = flag;
    if (0.0f < extent) {
        call_args(rt, ctx, 0x08ABCA10u, {word(rt, self + 0x14u), mode, flag});
    } else {
        ctx.fpr[12] = scale;
        call_args(rt, ctx, 0x08ABC958u, {word(rt, self + 0x14u), mode, flag});
    }
    put(rt, self + 0x18u, ctx.gpr[2]);
}
// 0x08A3AC40: scale (f20) = 0.0, or the result of the method at +0x54 of the object at word(a3) when a2 > 0. 0x08A3A9D0 (a1 as it
// came in) fills a stack slot with an object, 0x08A3A4CC takes that object with the scale in f12, and 0x08A5B9EC releases the slot.
// f20 is restored on exit.
void func_08A3AC40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[20] = 0.0f; if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); G[4] = 0x08CAD518u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[20] = ctx.fpr[0]; } G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x08A3A9D0u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CAD544u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; call_here(rt, ctx, 0x08A3A4CCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// 0x08A50038: stores 0x80460007 at the slot in t1 and returns 0 in v0. When a1 is set, it reads the three words of the pair at a1
// (+0, +4, +8): amount = a3 * t0 (low word), capped at word(+8) - word(+4); 0x08B79A88 gets a1 = word(+0) + word(+4) and a2 = amount.
// Then lo = amount / a3 and hi = amount % a3 (lo is v0; a3 = 0 gives lo = 0xFFFFFFFF, hi = amount), word(+4) becomes amount + word(+4),
// and the slot in t1 is set to 0.
void func_08A50038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 pair = ctx.gpr[5];
    const u32 out_slot = ctx.gpr[9];
    const u32 divisor = ctx.gpr[7];
    ctx.gpr[4] = ctx.gpr[6];
    put(rt, out_slot, 0x80460007u);
    ctx.gpr[2] = 0u;
    if (pair != 0u) {
        const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(divisor)) * static_cast<std::int32_t>(ctx.gpr[8]);
        u32 amount = static_cast<u32>(product);
        const u32 part_a = word(rt, pair);
        const u32 part_b = word(rt, pair + 4u);
        const u32 part_c = word(rt, pair + 8u);
        const u32 span = part_c - part_b;
        if (span < amount) amount = span;
        ctx.gpr[5] = part_a + part_b;
        ctx.gpr[6] = amount;
        call_here(rt, ctx, 0x08B79A88u);
        if (divisor == 0u) {
            ctx.lo = 0xFFFFFFFFu;
            ctx.hi = amount;
        } else {
            ctx.lo = amount / divisor;
            ctx.hi = amount % divisor;
        }
        const u32 after = word(rt, pair + 4u);
        ctx.gpr[3] = after;
        put(rt, pair + 4u, amount + after);
        put(rt, out_slot, 0u);
        ctx.gpr[2] = ctx.lo;
    }
}
// 0x08A55420: count = word(a1 + 0x38). When it is set, the value is word(a2 + 0x1C), or when that is 0, word(word(a2 + 0x18) + 0xC)
// (a null handle there is reported by 0x08A5BB7C and the count is read again). Then 0x08A950D0 fills a stack slot with (value, count, 0x10),
// 0x08A76ABC gets a0 = self and the slot, 0x08A5B9EC releases the slot, and v0 = self.
void func_08A55420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 other = ctx.gpr[6];
    u32 count = word(rt, source + 0x38u);
    u32 value = 0u;
    if (count != 0u) {
        value = word(rt, other + 0x1Cu);
        if (value == 0u) {
            const u32 handle = word(rt, other + 0x18u);
            ctx.gpr[4] = 0x08CAF634u;
            if (handle == 0u) {
                call_here(rt, ctx, 0x08A5BB7Cu);
                count = word(rt, source + 0x38u);
            }
            value = word(rt, handle + 0xCu);
        }
    }
    ctx.gpr[5] = value;
    ctx.gpr[6] = count;
    ctx.gpr[7] = 0x10u;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A950D0u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = self;
}
// 0x08A57894: v0 = 2 on exit. When a2 == 2: 0x08A57854 fills a stack slot with a handle (a0 = slot); the handle must be set, then the
// object at word(a3) (both reported by 0x08A5BB7C when 0) gets its method at +0x3C called on it; 0x08A5670C gets a0 = handle,
// a1 = that result, a2 = a3 + 4; 0x08A5B9EC releases the slot.
void func_08A57894(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 extra = ctx.gpr[7];
    ctx.gpr[2] = 2u;
    ctx.gpr[4] = slot;
    if (ctx.gpr[6] == 2u) {
        call_here(rt, ctx, 0x08A57854u);
        const u32 handle = word(rt, slot);
        ctx.gpr[4] = 0x08CAF7ECu;
        if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 object = word(rt, extra);
        ctx.gpr[4] = 0x08CAF778u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vtable = word(rt, object);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = word(rt, vtable + 0x3Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = handle;
        ctx.gpr[6] = extra + 4u;
        call_here(rt, ctx, 0x08A5670Cu);
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A738A8: f20 = (float) the signed half at a0 + 0x14. The object at word(a3) gets its method at +0x38 called (its v0 is an int);
// 0x08B67720 takes f12 = f20 and f13 = (float) v0; the truncated f0 is the value for 0x08A85B1C (stack slot), then 0x08A5BAD8 when a1
// differs from the slot, and 0x08A5B9EC releases the slot. f20 is restored on exit.
void func_08A738A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[4] = sext(load16(G[4] + 0x14u), 16); G[16] = word(rt, G[7]); ctx.fpr[0] = std::bit_cast<float>(G[4]); G[4] = 0x08CB0BA8u; ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[0] = std::bit_cast<float>(G[2]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = static_cast<float>(static_cast<std::int32_t>(G[2])); call_here(rt, ctx, 0x08B67720u); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// 0x08A83824: the object at word(a3) gets its method at +0x40 called (reported by 0x08A5BB7C when 0); 0x08A97A6C gets a0 = a stack slot,
// a1 = 1 when the result equals word(a0 + 0x18) and (v1 of that call) ^ word(a0 + 0x1C) is 0, else 0. Then 0x08A5BAD8 when a1
// differs from the slot, and 0x08A5B9EC releases the slot.
void func_08A83824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[3] ^ G[19]; G[4] = frame.at(0u); G[5] = 0u; if (G[2] == G[18]) G[5] = G[6] < 1u ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A9661C: f20 = (float) the signed byte at a0 + 0x14. The object at word(a3) gets its method at +0x34 called (reported by 0x08A5BB7C
// when 0); 0x08B67720 takes f12 = f20 and f13 = (float) v0; the truncated f0 is the value for 0x08A85B1C (stack slot), then 0x08A5BAD8
// when a1 differs from the slot, and 0x08A5B9EC releases the slot. f20 is restored on exit.
void func_08A9661C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[4] = sext(load8(G[4] + 0x14u), 8); G[16] = word(rt, G[7]); ctx.fpr[0] = std::bit_cast<float>(G[4]); G[4] = 0x08CB21E8u; ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[0] = std::bit_cast<float>(G[2]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = static_cast<float>(static_cast<std::int32_t>(G[2])); call_here(rt, ctx, 0x08B67720u); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// 0x08AB0788: f20 = (float) the unsigned half at a0 + 0x14. The object at word(a3) gets its method at +0x48 called (reported by 0x08A5BB7C
// when 0); 0x08B67720 takes f12 = f20 and f13 = (float) v0; the truncated f0 is the value for 0x08A85B1C (stack slot), then 0x08A5BAD8
// when a1 differs from the slot, and 0x08A5B9EC releases the slot. f20 is restored on exit.
void func_08AB0788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[4] = load16(G[4] + 0x14u); G[16] = word(rt, G[7]); ctx.fpr[0] = std::bit_cast<float>(G[4]); G[4] = 0x08CB3A78u; ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[0] = std::bit_cast<float>(G[2]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = static_cast<float>(static_cast<std::int32_t>(G[2])); call_here(rt, ctx, 0x08B67720u); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// 0x08A9A994: when a2 == 1: 0x08A98674 fills a stack slot with a handle (a0 = the slot), the handle's word (reported by 0x08A5BB7C when 0)
// goes with a3 to 0x08A9A948 (a0 = the first stack slot, a1 = the word, a2 = a3); 0x08A5BAD8 when a0 differs from the first slot; the
// first slot and then the second are released by 0x08A5B9EC.
void func_08A9A994(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 handle_slot = frame.at(4u);
    const u32 out_slot = frame.at(0u);
    const u32 extra = ctx.gpr[7];
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = handle_slot;
    if (ctx.gpr[6] == 1u) {
        call_here(rt, ctx, 0x08A98674u);
        const u32 handle = word(rt, handle_slot);
        ctx.gpr[4] = 0x08CB23CCu;
        if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = out_slot;
        ctx.gpr[5] = handle;
        ctx.gpr[6] = extra;
        call_here(rt, ctx, 0x08A9A948u);
        ctx.gpr[4] = self;
        if (self != out_slot) {
            ctx.gpr[5] = word(rt, out_slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = out_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = handle_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08AA49B8: 0x08AA45F8 fills a stack slot (a0 = the slot at +4) with a text pointer; 0x08A6D2D4 takes that slot and a second one
// (+8); 0x08A5BAD8 when a0 differs from the second slot; then 0x08A5B9EC releases it. When the text's representation (text - 0xC) is not
// the shared empty one, 0x08B60804 drops its reference (a0 = text - 4) and 0x08B8542C frees it when the count returned by 0x08B60804 is 0 or less.
void func_08AA49B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 text_slot = frame.at(4u);
    const u32 second_slot = frame.at(8u);
    ctx.gpr[4] = text_slot;
    call_here(rt, ctx, 0x08AA45F8u);
    ctx.gpr[4] = second_slot;
    ctx.gpr[5] = text_slot;
    call_here(rt, ctx, 0x08A6D2D4u);
    ctx.gpr[4] = self;
    if (self != second_slot) {
        ctx.gpr[5] = word(rt, second_slot);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = second_slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    const u32 text = word(rt, text_slot);
    ctx.gpr[3] = text;
    ctx.gpr[2] = 0x08D74FD0u;
    const u32 representation = text - 0xCu;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = text - 4u;
    if (representation != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = representation;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
}
// 0x08AC87E4: runs the start-up sequence of a 0x08CFFF98 flag: the flag word at 0x08CFFF9C is read and cleared, 0x08B1B99C runs, and
// while the flag byte at 0x08CFFF98 is 0, 0x08B2EFDC is called with -1 until it is set; then 0x08AEB954, 0x08AD9784 with the
// result, 0x08AD9404, and 0x08B2EE2C on the three strings at 0x08CFFF30, 0x08CFFF44 and 0x08CFFF58 (the last one left in a0). Its
// last call is a tail jump. s0 and s1 are set to 0x08D00000 while it runs and restored after.
void func_08AC87E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D00000u; G[17] = 0x08D00000u; G[16] = 0x08D00000u; G[4] = word(rt, 0x08CFFF9Cu); store8(0x08CFFF99u, 0u); call_here(rt, ctx, 0x08B1B99Cu); G[2] = load8(0x08CFFF98u); put(rt, 0x08CFFF9Cu, 0u); if (G[2] == 0u) { G[4] = 0xFFFFFFFFu; do { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B2EFDCu); G[4] = load8(0x08CFFF98u); if (G[4] != 0u) break; G[4] = 0xFFFFFFFFu; } while (true); } call_here(rt, ctx, 0x08AEB954u); G[4] = G[2]; call_here(rt, ctx, 0x08AD9784u); call_here(rt, ctx, 0x08AD9404u); G[4] = 0x08CFFF30u; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08CFFF44u; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08CFFF58u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B2EE2Cu); }
void func_08AD7CC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.fpr[0] = 1.0f;
    put(rt, self, 0x08CD6FC8u);
    put(rt, self + 0x2Cu, 0xC8u);
    put_float(rt, self + 0x38u, 1.0f);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x30u, 0u);
    put_float(rt, self + 0x34u, 1.0f);
    put(rt, self + 0x3Cu, 0u);
    put(rt, self + 0x40u, 0u);
    store8(self + 0x44u, 0u);
    for (u32 entry = 0; entry < 2u; ++entry) {
        const u32 sub_object = self + 4u + entry * 0x10u;
        call_args(rt, ctx, 0x08AD7CA0u, {sub_object});
        put(rt, sub_object, 0u);
    }
}
// Constructs a 0x14-byte node (0x08B9FC30, 0x08B9FB40, 0x08B9F960 on its +0xC part, flag byte 1 at +0xC) and a handle at a0
// (cleared, flag byte at +8 cleared) that 0x08B9D15C attaches the node to; the flag byte is set last. Answers the handle.
// 0x08AD9E74 (a0 = an index, a1 = a flag; v0 = the entry at 0x08D405FC's table or 0): a non-negative index below word(0x08D405FC + 0x28) gives
// word(0x08D405FC + 0x24) + 0x58 * index; when bit 0 of its word +0xC is set that entry is the answer, else 0. With the flag set and bit 1 of
// 0x08CDFB3C set, 0x08AD83B8(word(0x08CDFB44), 0x08C90B68, 0x6C, 0x08C90B74) logs that (t0-t3 hold the index, the flag and the caller's t2/t3).
void func_08AD9E74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4], complain = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 table = 0x08D405FCu;
    if (static_cast<s32>(index) >= 0 && !(static_cast<s32>(word(rt, table + 0x28u) - 0x1u) < static_cast<s32>(index))) {
        const u32 entry = word(rt, table + 0x24u) + index * 0x58u;
        if ((word(rt, entry + 0xCu) & 0x1u) != 0u) {
            ctx.gpr[2] = entry;
            return;
        }
    }
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 0x2u) != 0u)
        call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90B68u, 0x6Cu, 0x08C90B74u, index, complain, ctx.gpr[10], ctx.gpr[11]});
    ctx.gpr[2] = 0u;
}
void func_08AEB320(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = 0x08D41AD0u;
    GuestFrame frame(ctx, 0x20u);
    const s32 count = static_cast<s32>(word(rt, table + 0x47Cu));
    ctx.gpr[2] = table;
    if (count > 0) {
        s32 index = 0;
        u32 offset = 0u;
        do {
            const u32 entry = word(rt, table + 0x478u) + offset;
            while (load8(entry + 0x38u) != 0u) call_args(rt, ctx, 0x08C7A988u, {0x2710u});
            ++index;
            offset += 0x60B0u;
        } while (index < static_cast<s32>(word(rt, table + 0x47Cu)));
        ctx.gpr[2] = 0u;
    }
}
// a0 = a vector perpendicular to the vector at a1: (-y, x, 0) when x != 0, else (0, -z, y) when y != 0, else (z, 0, -x) when
// z != 0, else a copy of the vector at a2. (Each read follows the previous store, as the original does.)
// 0x08AED010: with a1 scaled by 4 (sa), word(self + 0x2094) + sa is divided by word(self + 0x2098) (lo = quotient, hi = remainder; INT_MIN / -1
// gives 0x80000000, hi 0). The 64-bit counter at +0x60A8 / +0x60AC (words) gets a1 (sign-extended) added. A zero divisor is reported with
// rt.unsupported ("special? not lowered yet") and returns. Otherwise the remainder goes to +0x2094, 0x08C7AA20 is called with a0 = word(self + 0x1C)
// and a1 = 1, then sa is subtracted from word(self + 0x209C) and 0x08C7AA08 is called with the same a0 and a1 = 1.
void func_08AED010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 amount = ctx.gpr[5];
    const u32 amount_sign = sra(amount, 31);
    const u32 scaled = amount << 2;
    ctx.gpr[2] = amount;
    ctx.gpr[5] = 1u;
    ctx.gpr[6] = word(rt, self + 0x60A8u);
    ctx.gpr[7] = word(rt, self + 0x60ACu);
    const u32 divisor = word(rt, self + 0x2098u);
    ctx.gpr[8] = divisor;
    const u32 dividend = word(rt, self + 0x2094u) + scaled;
    ctx.gpr[4] = dividend;
    if (divisor != 0u) {
        if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) {
            ctx.lo = 0x80000000u;
            ctx.hi = 0u;
        } else {
            ctx.lo = static_cast<u32>(static_cast<s32>(dividend) / static_cast<s32>(divisor));
            ctx.hi = static_cast<u32>(static_cast<s32>(dividend) % static_cast<s32>(divisor));
        }
    }
    ctx.gpr[6] += amount;
    ctx.gpr[4] = ctx.gpr[6] < amount ? 1u : 0u;
    ctx.gpr[7] += amount_sign;
    ctx.gpr[7] += ctx.gpr[4];
    put(rt, self + 0x60A8u, ctx.gpr[6]);
    put(rt, self + 0x60ACu, ctx.gpr[7]);
    if (divisor == 0u) {
        rt.unsupported(0x08AED068u, 0x000001CDu, "special? not lowered yet");
        return;
    }
    ctx.gpr[6] = 0u;
    ctx.gpr[4] = word(rt, self + 0x1Cu);
    ctx.gpr[9] = ctx.hi;
    put(rt, self + 0x2094u, ctx.gpr[9]);
    call_here(rt, ctx, 0x08C7AA20u);
    ctx.gpr[3] = word(rt, self + 0x209Cu);
    ctx.gpr[4] = word(rt, self + 0x1Cu);
    ctx.gpr[5] = 1u;
    ctx.gpr[3] -= scaled;
    put(rt, self + 0x209Cu, ctx.gpr[3]);
    call_here(rt, ctx, 0x08C7AA08u);
}
// 0x08AF7504: when word(self + 0x2C) is set (the object), a 0x0C-byte record at its +0x26-based offset (a half at self + 0x26, times 12)
// gets the values 0x08AF7420 and 0 in the stack words +0x10 and +0x14, 0x08C3FFD4 is called on it, and the call's two results fill +0x18..+0x24.
// Then 0x08C3FF20 is called with the stack words (0x08AF7320, 0) and the block at word(self + 0x1C) + (half at self + 0x16) * 32; its first word
// is set to 0x54585333. Stack +0 is the second argument.
void func_08AF7504(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x40u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[6] = frame.at(0x10u);
        const u32 object = word(rt, self + 0x2Cu);
        ctx.gpr[2] = object;
        ctx.gpr[4] = object;
        if (object != 0u) {
            const u32 height = static_cast<u32>(load16(self + 0x26u));
            ctx.gpr[2] = height << 2;
            ctx.gpr[3] = 0x08AF7420u;
            ctx.gpr[5] = object + ((height << 4) - (height << 2));
            put(rt, frame.at(0x10u), ctx.gpr[3]);
            put(rt, frame.at(0x14u), 0u);
            call_here(rt, ctx, 0x08C3FFD4u);
            put(rt, frame.at(0x18u), ctx.gpr[2]);
            put(rt, frame.at(0x1Cu), ctx.gpr[3]);
            put(rt, frame.at(0x20u), ctx.gpr[2]);
            put(rt, frame.at(0x24u), ctx.gpr[3]);
        }
        const u32 base = word(rt, self + 0x1Cu);
        ctx.gpr[5] = base + (static_cast<u32>(load16(self + 0x16u)) << 5);
        ctx.gpr[4] = base;
        ctx.gpr[6] = frame.at(0u);
        ctx.gpr[2] = 0x08AF7320u;
        put(rt, frame.at(0u), ctx.gpr[2]);
        put(rt, frame.at(4u), 0u);
        call_here(rt, ctx, 0x08C3FF20u);
        ctx.gpr[4] = 0x54585333u;
        put(rt, self, ctx.gpr[4]);
    }
}
// 0x08AF89B4: when word(self + 0x10) is 0 and word(self + 0xC) is set, 0x08B52814 gets a0 = 0x8892 and a1 = word(self + 8) times the byte at
// a1 + 0x19 (64-bit product, low word), and its result goes to self + 0x10. When word(self + 0x1C) is 0 and word(self + 0x18) is set, 0x08B52814
// gets a0 = 0x8893 and a1 = word(self + 0x14) times (2 or 4, by the 0x40 flag in word(self)), and its result goes to self + 0x1C. Last, v0 =
// word(self + 0x2C) and a0 = its word at +0x30; a tail jump to 0x08B537B4.
void func_08AF89B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 arg = ctx.gpr[5];
        const u32 first = word(rt, self + 0x10u);
        ctx.gpr[2] = first;
        if (first == 0u) {
            const u32 part = word(rt, self + 0xCu);
            ctx.gpr[4] = 0x8892u;
            ctx.gpr[6] = part;
            ctx.gpr[2] = part;
            if (part != 0u) {
                const u32 flag = static_cast<u32>(load8(arg + 0x19u));
                const u32 count = word(rt, self + 8u);
                const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(count)) * static_cast<s32>(flag);
                ctx.lo = static_cast<u32>(product);
                ctx.hi = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
                ctx.gpr[2] = flag;
                ctx.gpr[5] = ctx.lo;
                call_here(rt, ctx, 0x08B52814u);
                put(rt, self + 0x10u, ctx.gpr[2]);
            }
        }
        if (word(rt, self + 0x1Cu) == 0u) {
            const u32 part = word(rt, self + 0x18u);
            ctx.gpr[7] = 4u;
            ctx.gpr[4] = 0x8893u;
            ctx.gpr[6] = part;
            ctx.gpr[2] = part;
            if (part != 0u) {
                const u32 flags = word(rt, self);
                const u32 size = word(rt, self + 0x14u);
                const u32 scale = (flags & 0x40u) != 0u ? 4u : 2u;
                const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(scale)) * static_cast<s32>(size);
                ctx.lo = static_cast<u32>(product);
                ctx.hi = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
                ctx.gpr[7] = scale;
                ctx.gpr[5] = ctx.lo;
                call_here(rt, ctx, 0x08B52814u);
                put(rt, self + 0x1Cu, ctx.gpr[2]);
            }
        }
        const u32 record = word(rt, self + 0x2Cu);
        ctx.gpr[2] = record;
        ctx.gpr[4] = word(rt, record + 0x30u);
    }
    jump(ctx, 0x08B537B4u);
}
// 0x08B01154: v0 = the signed half at a0 + 4. When it is negative the function returns. Otherwise it fills the 0x30-byte stack block from the
// record at a1 (word(a1 + 0x60) + 7 * 12 * half, with a1 + 0x60 as the second pointer), then walks the list from v0: each node's half at +0x52
// (sign-extended) clears its byte at +0x51, the next node is word(a1 + 0x60) + 84 * half, and the walk stops at a node that is 0 or returns when
// the half is negative.
void func_08B01154(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = sext(load16(G[4] + 4u), 16); { GuestFrame frame(ctx, 0x30u); G[6] = G[5]; if (static_cast<std::int32_t>(G[2]) < 0) return; G[3] = G[2] << 4; G[2] <<= 2; G[4] = word(rt, G[5] + 0x60u); G[3] -= G[2]; G[2] = G[3] << 3; G[2] -= G[3]; G[5] = word(rt, frame.at(0u)); G[4] += G[2]; G[6] += 0x60u; G[2] = G[4]; put(rt, frame.at(0x20u), G[5]); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(8u), G[4]); put(rt, frame.at(4u), G[6]); put(rt, frame.at(0x10u), G[5]); put(rt, frame.at(0x14u), G[6]); put(rt, frame.at(0x18u), G[4]); put(rt, frame.at(0x1Cu), 0u); put(rt, frame.at(0x24u), G[6]); put(rt, frame.at(0x28u), G[4]); put(rt, frame.at(0x2Cu), 0u); while (G[2] != 0u) { G[5] = sext(load16(G[2] + 0x52u), 16); store8(G[2] + 0x51u, 0u); G[3] = G[5] << 2; G[2] = G[5] << 4; G[2] -= G[3]; G[4] = G[2] << 3; G[4] -= G[2]; if (static_cast<std::int32_t>(G[5]) < 0) return; G[2] = word(rt, G[6]); G[2] += G[4]; } } }
// Walks the table at a0 (big-endian words: magic 0x33627067 at +0, size at +4, entry count at +0xC, 16-byte entries from +0x20).
// With the magic present, it stores the size left after a1 (byte-swapped) at +4 and, while the index is below the count,
// calls 0x08B0B1D8 with each entry's address and that size. Without the magic it answers the magic's word in v0.
void func_08B0B1F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 table = ctx.gpr[4];
    const u32 given = ctx.gpr[5];
    ctx.gpr[2] = 0x33627067u;
    ctx.gpr[3] = __builtin_bswap32(word(rt, table));
    if (ctx.gpr[3] != ctx.gpr[2]) return;
    ctx.gpr[2] = __builtin_bswap32(word(rt, table + 4u));
    const u32 remaining = given - ctx.gpr[2];
    ctx.gpr[3] = __builtin_bswap32(remaining);
    put(rt, table + 4u, ctx.gpr[3]);
    if (remaining == 0u) return;
    u32 entry = table + 0x20u;
    s32 index = 0;
    for (;;) {
        const u32 count = __builtin_bswap32(word(rt, table + 0xCu));
        const u32 current = entry;
        const bool more = index < static_cast<s32>(count);
        entry += 0x10u;
        index += 1;
        ctx.gpr[2] = more ? 1u : 0u;
        ctx.gpr[4] = current;
        ctx.gpr[5] = remaining;
        if (!more) break;
        call_here(rt, ctx, 0x08B0B1D8u);
    }
}
// Two-byte lookups through the table at 0x08C92BC0. With a1 == 0 it reads the bytes at a0 and answers a0 plus a 12-bit-stride
// offset from the 11-bit field of the pair (a0 + ((12 * x) + 7) / 8). Otherwise it reads the pair at a0 + (12 * a1) / 8 and
// answers a0 plus its 12-bit field, shifted by 4 when a1 is odd. v1 is the value the asm leaves there on each path.
void func_08B13038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 table = 0x08C92BC0u;
    const auto byte_at = [&rt](u32 address) -> u32 { return static_cast<u32>(load8(address)); };
    if (a1 == 0u) {
        const u32 high = byte_at(table + byte_at(base + 1u)) << 8;
        const u32 low = byte_at(table + byte_at(base));
        const u32 value = low | high;
        const u32 x = (value >> 1) & 0x7FFu;
        ctx.gpr[3] = x << 2;
        ctx.gpr[2] = base + (((x << 4) - (x << 2) + 7u) >> 3);
        return;
    }
    const u32 shift = (a1 & 1u) << 2;
    const u32 pointer = base + ((((a1 << 4) - (a1 << 2)) >> 3));
    const u32 high = byte_at(table + byte_at(pointer + 1u)) << 8;
    const u32 low = byte_at(table + byte_at(pointer));
    ctx.gpr[3] = high;
    ctx.gpr[2] = base + (((low | high) >> shift) & 0xFFFu);
}
void func_08B3209C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[6] = 8u; G[17] = G[4]; G[4] = frame.at(8u); G[16] = G[5] + 0xCu; G[2] = word(rt, G[5]); G[5] += 4u; put(rt, frame.at(8u), 0u); put(rt, frame.at(4u), G[2]); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(0x10u), 0u); put(rt, frame.at(0x14u), 0u); put(rt, frame.at(0x18u), 0u); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08B7C830u); G[2] = frame.at(0x10u); G[3] = (load8(G[16]) | (load8(G[16] + 1u) << 8) | (load8(G[16] + 2u) << 16) | (load8(G[16] + 3u) << 24)); G[6] = load8(G[16] + 5u); G[5] = load8(G[16] + 4u); put(rt, G[17] + 8u, 0u); G[4] = frame.at(0u); store8(G[2], G[3]); store8(G[2] + 1u, G[3] >> 8); store8(G[2] + 2u, G[3] >> 16); store8(G[2] + 3u, G[3] >> 24); store8(frame.at(0x14u), G[5]); store8(frame.at(0x15u), G[6]); put(rt, frame.at(0x18u), 0u); call_here(rt, ctx, 0x08C7AEE0u); G[2] >>= 31; G[2] ^= 1u; } G[16] = s0; G[17] = s1; }
// Links a new 16-byte node (allocated by 0x08B62344) into the bucket a1 * 4 of the list at a0 + 4: the node takes vtable 0x08CDA8F8
// then 0x08CDA8E8, a1's link (a3 + 4, its count bumped) at +4, a2 at +8 and the bucket's old head at +0xC; the bucket then points at it.
// Answers 0x08CDA8E8 in v0.
void func_08B380C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x10u; G[19] = G[6]; G[17] = G[7]; G[16] = G[5] << 2; call_here(rt, ctx, 0x08B62344u); G[3] = G[2]; G[2] = word(rt, G[18] + 4u); G[4] = word(rt, G[17] + 4u); G[5] = G[2] + G[16]; G[2] = 0x08CDA8F8u; G[6] = word(rt, G[5]); put(rt, G[3], G[2]); put(rt, G[3] + 4u, G[4]); if (G[4] != 0u) { G[2] = word(rt, G[4] + 4u) + 1u; put(rt, G[4] + 4u, G[2]); } G[2] = 0x08CDA8E8u; put(rt, G[3], G[2]); put(rt, G[3] + 8u, G[19]); put(rt, G[3] + 0xCu, G[6]); put(rt, G[5], G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// When there is an object at +0x2C, a 12-byte block (0x08A5BC20, align 4) pointing back at it is made and handed to 0x08B5C078
// with self + 0x30; then a fresh 0x30-byte node with two empty circular list heads (at +4 and +0x1C) replaces the object.
// Hands a record's buffer to its functions: when the record at a0 has a size at +4 and a3 is non-zero, it runs 0x08B47AB8 on a
// 0x18-byte frame buffer, then 0x08B47C00 with the a2 and a3 halfword stored there; if that answers non-zero it calls the
// record's +4 function with the buffer and the record's +8 word, and in every case ends by 0x08B47ACC on the buffer.
void func_08B47F3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x560u);
    const u32 owner = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    ctx.gpr[2] = word(rt, owner + 4u);
    if (ctx.gpr[2] == 0u) return;
    const u32 buffer = frame.at(0x18u);
    put(rt, frame.at(0xCu), a1);
    put(rt, frame.at(4u), a2);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(0x10u), 0u);
    store16(frame.at(8u), a3);
    if ((a3 & 0xFFFFu) == 0u) return;
    ctx.gpr[4] = buffer;
    call_here(rt, ctx, 0x08B47AB8u);
    ctx.gpr[4] = buffer;
    ctx.gpr[5] = word(rt, frame.at(4u));
    ctx.gpr[6] = a3 & 0xFFFFu;
    call_here(rt, ctx, 0x08B47C00u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = word(rt, owner + 8u);
        put(rt, frame.at(0x10u), buffer);
        call_indirect(rt, ctx, word(rt, owner + 4u), {frame.at(0u), ctx.gpr[5]});
    }
    ctx.gpr[4] = buffer;
    call_here(rt, ctx, 0x08B47ACCu);
}
void func_08B4F678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    const u32 fallback = ctx.gpr[6];
    if (float_at(rt, vector) != 0.0f) {
        put_float(rt, out, -float_at(rt, vector + 4u));
        const float x = float_at(rt, vector);
        put_float(rt, out + 8u, 0.0f);
        put_float(rt, out + 4u, x);
        return;
    }
    if (float_at(rt, vector + 4u) != 0.0f) {
        put_float(rt, out, 0.0f);
        put_float(rt, out + 4u, -float_at(rt, vector + 8u));
        const float y = float_at(rt, vector + 4u);
        put_float(rt, out + 8u, y);
        return;
    }
    const float z = float_at(rt, vector + 8u);
    if (z != 0.0f) {
        put_float(rt, out, z);
        put_float(rt, out + 4u, 0.0f);
        put_float(rt, out + 8u, -float_at(rt, vector));
        return;
    }
    put_float(rt, out, float_at(rt, fallback));
    put_float(rt, out + 4u, float_at(rt, fallback + 4u));
    put_float(rt, out + 8u, float_at(rt, fallback + 8u));
}
// Erases a range of a vector of 8-byte (two float) elements (end at +4): the elements from a2 to the end move down to a1
// (0x08BF1070 is told the new end and the old one), and the end drops by (a2 - a1) & ~7. Answers a1.
// Stores 0x08C7A888's answer (for the a0-a2 given) at 0x08D6E12C, then fills the slot a2 * 4 of the list at owner + 0xC: an empty
// slot takes a new node from 0x08B6085C (a1 = 1) holding a1 + 4 and then a1 itself; a filled slot with a1 non-zero gets the
// function at vtable + 4 of a1 called on a1. Ends with 0x08C7A8A8 on the stored answer.
void func_08B5C2F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = ctx.gpr[4];
    const u32 handle = ctx.gpr[5];
    const u32 index = ctx.gpr[6] << 2;
    call_here(rt, ctx, 0x08C7A888u);
    put(rt, 0x08D6E12Cu, ctx.gpr[2]);
    const u32 slot = word(rt, owner + 0xCu) + index;
    if (word(rt, slot) == 0u) {
        ctx.gpr[4] = handle + 4u;
        ctx.gpr[5] = 1u;
        call_here(rt, ctx, 0x08B6085Cu);
        put(rt, word(rt, owner + 0xCu) + index, handle);
    } else if (handle != 0u) {
        const u32 vtable = word(rt, handle);
        call_indirect(rt, ctx, word(rt, vtable + 4u), {handle});
    }
    ctx.gpr[4] = word(rt, 0x08D6E12Cu);
    call_here(rt, ctx, 0x08C7A8A8u);
}
void func_08B85CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CB6FE0u; G[3] = G[4] + 0x3Cu; G[18] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[2] = G[4] + 0xA4u; G[16] = G[4] + 0xA0u; G[17] = 0x1Au; if (G[3] != G[2]) { for (;;) { G[2] = word(rt, G[16]); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[17] -= 1u; const bool z = G[17] == 0u; G[16] -= 4u; if (z) break; } } } G[4] = word(rt, G[18] + 0x38u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A7D4E4u); }
void func_08B9FD44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 node = call_args(rt, ctx, 0x08B62344u, {0x14u});
    call_args(rt, ctx, 0x08B9FC30u, {node});
    put(rt, node + 8u, 0u);
    put(rt, node + 4u, 0u);
    put(rt, node, 0u);
    call_args(rt, ctx, 0x08B9FB40u, {node});
    call_args(rt, ctx, 0x08B9F960u, {node + 0xCu});
    store8(node + 0xCu, 1u);
    put(rt, node, 0u);
    put(rt, node + 4u, 0u);
    put(rt, node + 8u, 0u);
    put(rt, node + 0x10u, 0u);
    put(rt, handle, 0u);
    put(rt, handle + 4u, 0u);
    store8(handle + 8u, 0u);
    call_args(rt, ctx, 0x08B9D15Cu, {handle, node, 0u});
    store8(handle + 8u, 1u);
    ctx.gpr[2] = handle;
}
// The same for a 0x20-byte node: 100.0 at +0x10, 1000.0 at +0x14, zero at +0x18 and +0x1C after their sub-constructors.
void func_08BA17A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 node = call_args(rt, ctx, 0x08B62344u, {0x20u});
    call_args(rt, ctx, 0x08BA1704u, {node});
    call_args(rt, ctx, 0x08BA1678u, {node + 0x10u});
    put_float(rt, node + 0x10u, 100.0f);
    call_args(rt, ctx, 0x08BA1588u, {node + 0x14u});
    put_float(rt, node + 0x14u, 1000.0f);
    call_args(rt, ctx, 0x08BA1498u, {node + 0x18u});
    put(rt, node + 0x18u, 0u);
    put(rt, node + 0x1Cu, 0u);
    put(rt, handle, 0u);
    put(rt, handle + 4u, 0u);
    store8(handle + 8u, 0u);
    call_args(rt, ctx, 0x08B9DA24u, {handle, node, 0u});
    store8(handle + 8u, 1u);
    ctx.gpr[2] = handle;
}
// Deleting destructor: the element block (begin at +0x14, end of storage at +0x1C) is released with the range helper 0x08C351DC and
// freed when it exists, the vtable goes 0x08CD5E80 -> 0x08CD5E30, the member at +0xC and the base part are released, and the
// 0x20-byte object is freed (0x08A5BC54, align 4).
void func_08BB8FA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC3B30u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] = G[4] + 0x844u; call_here(rt, ctx, 0x088F6284u); G[2] = G[16] + 0x30u; G[17] = G[16] + 0x840u; if (G[2] != 0u) { G[18] = G[16] + 0x438u; if (G[2] != G[17]) { G[19] = 2u; G[2] = word(rt, G[18]); for (;;) { G[17] -= 0x408u; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[17]; G[18] -= 0x408u; call_here(rt, ctx, G[3]); if (G[19] == 0u) break; G[2] = word(rt, G[18]); } } } G[4] = G[16] + 4u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[16]; call_here(rt, ctx, 0x08AF20E8u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B64654u); }
// Erases the elements from a2 to the end of the vector at a0 (8-byte elements, end at +4): they are copied down to a1, 0x08BF1070
// is told the new start and the old end, and the end drops by (a2 - a1) & ~7. Answers a1.
void func_08BF1080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 vector = ctx.gpr[4];
    const u32 to = ctx.gpr[5];
    const u32 from = ctx.gpr[6];
    const s32 count = static_cast<s32>(sra(word(rt, vector + 4u) - from, 3));
    u32 out = to;
    if (count > 0) {
        u32 source = from;
        for (s32 i = 0; i < count; ++i) {
            put(rt, out, word(rt, source));
            put(rt, out + 4u, word(rt, source + 4u));
            source += 8u;
            out += 8u;
        }
    }
    ctx.gpr[4] = out;
    ctx.gpr[5] = word(rt, vector + 4u);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08BF1070u);
    const u32 end = word(rt, vector + 4u) - ((from - to) & ~7u);
    put(rt, vector + 4u, end);
    ctx.gpr[3] = end;
    ctx.gpr[2] = to;
}
// Copies the three vectors at a1 + 0x14, + 0x20 and + 0x2C to a0 + 0x48, + 0x54 and + 0x60, the float at a1 + 4 to a0 + 0x6C, and
// stores at a0 + 0x70 what a1's virtual +0x18 answers (a float).
// Allocates a block of a0 elements of 8 bytes through 0x08B644BC (a1 = 0x08C95EF4): when that fails the count is halved and the
// allocation tried again while the count stays positive. Answers the block in v0 and the count it got in v1; 0 and 0 when the
// request is not positive or nothing fits. A request above 0x0FFFFFFF is cut to 0x0FFFFFFF.
void func_08BF9270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 requested = ctx.gpr[4];
    if (static_cast<s32>(requested) <= 0) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
        return;
    }
    u32 count = static_cast<s32>(requested) > 0x0FFFFFFF ? 0x0FFFFFFFu : requested;
    u32 block = 0u;
    for (;;) {
        ctx.gpr[4] = count << 3;
        ctx.gpr[5] = 0x08C95EF4u;
        call_here(rt, ctx, 0x08B644BCu);
        block = ctx.gpr[2];
        if (block != 0u) break;
        count = sra(count + (count >> 31), 1);
        if (static_cast<s32>(count) <= 0) {
            block = 0u;
            count = 0u;
            break;
        }
    }
    ctx.gpr[2] = block;
    ctx.gpr[3] = count;
}
// Releases the object at a1 in the usual order: 0x08B5C094 on it (its first word is the answer), then 0x08A5B930 on its +0xC when set,
// then 0x08B60804 on the node behind its +8 (skipped when that node is the static one at 0x08D74FD0; a positive answer skips
// 0x08B8542C on the node), and finally 0x08A5BC54 on the object (a1 = 0x10, a2 = 4). Answers the object's first word.
void func_08C18DDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = ctx.gpr[5];
    const u32 first = word(rt, object);
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B5C094u);
    const u32 owned = word(rt, object + 0xCu);
    if (owned != 0u) {
        ctx.gpr[4] = owned;
        call_here(rt, ctx, 0x08A5B930u);
    }
    const u32 link = word(rt, object + 8u);
    const u32 node = link - 0xCu;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (node != 0x08D74FD0u) {
        ctx.gpr[4] = link - 4u;
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = node;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.gpr[4] = object;
    ctx.gpr[5] = 0x10u;
    ctx.gpr[6] = 4u;
    call_here(rt, ctx, 0x08A5BC54u);
    ctx.gpr[2] = first;
}
// Describes the object at a0 into the three words at a1: with its +8 pointer null it answers 0; otherwise it stores the +8 pointer,
// the index 0x08A905B4 answers for the list at +8 (its +0x30 record's +0x1C against the object's +0xC), and the +0x10 word, and answers 1.
void func_08C213F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    if (word(rt, self + 8u) == 0u) {
        ctx.gpr[2] = 0u;
        ctx.gpr[4] = 0u;
        return;
    }
    const u32 record = word(rt, word(rt, self + 8u) + 0x30u);
    const u32 end = word(rt, self + 0xCu);
    if (record == 0u) {
        ctx.gpr[4] = 0x08CB02A4u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = word(rt, self + 8u);
    const u32 record_base = word(rt, record + 0x1Cu);
    ctx.gpr[5] = sra(end - record_base, 2) - 1u;
    call_here(rt, ctx, 0x08A905B4u);
    put(rt, out, ctx.gpr[2]);
    put(rt, out + 4u, word(rt, self + 8u));
    ctx.gpr[3] = word(rt, self + 0x10u);
    put(rt, out + 8u, ctx.gpr[3]);
    ctx.gpr[4] = 1u;
    ctx.gpr[2] = 1u;
}
// Fills the frame's pair from the a1 object (0x08C31850), then either calls 0x08B8C5AC with f12 = the frame's float and
// the slot's own object's vtable entry 0xF4 on the object at the slot (with the frame's address), or, when the slot is
// empty, does the same 0x08B8C5AC call and releases the holder through 0x08A5BAD8 and 0x08A5B9EC.
void func_08C32210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = G[5]; G[5] = frame.at(8u); G[16] = G[6]; G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31850u); G[17] = word(rt, G[16]); G[4] = frame.at(0u); if (G[17] == 0u) { ctx.fpr[12] = float_at(rt, frame.at(8u)); G[4] = G[18]; call_here(rt, ctx, 0x08B8C5ACu); G[4] = G[16]; if (G[16] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); ctx.fpr[12] = float_at(rt, frame.at(8u)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08B8C5ACu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, G[16]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Releases the list at +0x14 of the object at a0 (through 0x08C351DC, then 0x08A5BC54 on its block when there is one), sets the
// vtable 0x08CD5E80 and then 0x08CD5E30, and runs 0x08A5B9EC on +0xC, 0x08A5BB5C and 0x08A5BC54 (a1 = 0x20) on the object.
void func_08C3BDF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 list = self + 0x14u;
    put(rt, self, 0x08CD5E80u);
    ctx.gpr[4] = word(rt, self + 0x14u);
    ctx.gpr[5] = word(rt, list + 4u);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08C351DCu);
    const u32 begin = word(rt, self + 0x14u);
    ctx.gpr[4] = begin;
    ctx.gpr[5] = sra(word(rt, list + 8u) - begin, 2) << 2;
    ctx.gpr[6] = 4u;
    if (begin != 0u) call_here(rt, ctx, 0x08A5BC54u);
    put(rt, self, 0x08CD5E30u);
    ctx.gpr[4] = self + 0xCu;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08A5BB5Cu);
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x20u;
    ctx.gpr[6] = 4u;
    call_here(rt, ctx, 0x08A5BC54u);
}
// Waits (0x08C7A988 with 10000) for every 0x60B0-byte entry of the table at 0x08D41AD0 (array pointer +0x478, count +0x47C) to
// clear its busy byte (+0x38); v0 is the table when it has no entries and 0 after the last one.
void func_08C5B9A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = G[6]; G[18] = G[8]; G[6] = G[5]; G[5] = sext(G[7] & 0xFFu, 8); G[8] = G[10]; G[19] = G[11]; G[4] = G[9]; G[7] = G[2]; G[16] = G[9]; G[17] = G[18] - G[10]; if (G[18] == 0u) G[17] = word(rt, G[11]); G[9] = G[17] + G[8]; call_here(rt, ctx, 0x08C5942Cu); G[4] = G[2]; G[5] = G[18]; G[16] = G[2] - G[16]; if (G[18] != 0u) { G[6] = word(rt, G[19]); G[6] -= G[17]; call_here(rt, ctx, 0x08B79A88u); G[3] = word(rt, G[19]); G[3] -= G[17]; G[16] += G[3]; } put(rt, G[19], G[16]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Finds a range in the buffer whose pointer is at a0 (the buffer's length is the word at -0xC): it answers -1 when the buffer
// is too short for a2 + a3, else calls 0x08B8D5D8 at base + a2 with the end, a1 and a3 + a1, and answers its result minus the
// base, or -1 when that result is the end and a3 is non-zero.
void func_08C735D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    ctx.gpr[8] = 0x08B8D5C4u;
    const u32 base = word(rt, slot);
    const u32 length = word(rt, base - 0xCu);
    const u32 end = base + length;
    const u32 wanted = a2 + a3;
    ctx.gpr[5] = end;
    if (length < wanted) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    ctx.gpr[4] = base + a2;
    ctx.gpr[6] = a1;
    ctx.gpr[7] = a3 + a1;
    call_here(rt, ctx, 0x08B8D5D8u);
    if (ctx.gpr[2] == end && a3 != 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    ctx.gpr[2] = ctx.gpr[2] - base;
}
// A 16-byte node (0x08B62344) with the vtable 0x08CDA8E8, the ref-counted object of a3 + 4 (count at +4 incremented), a2 and the
// previous entry of the list at a0 + 4 slot a1; the node becomes that slot's entry.

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_204
} // namespace gt::game

#define HOT204(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_204::name, gt::ReturnKind::kind)
// HOT204(0x088334D8u, func_088334D8, Word);  // no comparable synthetic case yet
// HOT204(0x08833E1Cu, func_08833E1C, Word);  // no comparable synthetic case yet
HOT204(0x088AB254u, func_088AB254, Word);
HOT204(0x08B929A0u, func_08B929A0, Word);
// HOT204(0x08833FCCu, func_08833FCC, Word);  // no comparable synthetic case yet
// HOT204(0x08834068u, func_08834068, Word);  // no comparable synthetic case yet
// HOT204(0x08841BD4u, func_08841BD4, Word);  // no comparable synthetic case yet
HOT204(0x08AC42FCu, func_08AC42FC, Word);
HOT204(0x08ACC220u, func_08ACC220, Word);
HOT204(0x08ACCAB4u, func_08ACCAB4, Word);
// HOT204(0x088578B0u, func_088578B0, Word);  // no comparable synthetic case yet
HOT204(0x08C3E840u, func_08C3E840, Word);
HOT204(0x08805320u, func_08805320, Word);
HOT204(0x0880B678u, func_0880B678, Word);
HOT204(0x088209A0u, func_088209A0, Word);
HOT204(0x0882ED78u, func_0882ED78, Word);
// HOT204(0x088315ACu, func_088315AC, Word);  // no comparable synthetic case yet
// HOT204(0x088345D4u, func_088345D4, Word);  // no comparable synthetic case yet
// HOT204(0x08856E5Cu, func_08856E5C, Word);  // no comparable synthetic case yet
HOT204(0x0885DB58u, func_0885DB58, Word);
HOT204(0x08872548u, func_08872548, Word);
HOT204(0x08883AE0u, func_08883AE0, Word);
HOT204(0x088937E0u, func_088937E0, Word);
HOT204(0x08897190u, func_08897190, Word);
HOT204(0x0889A100u, func_0889A100, Word);
HOT204(0x088A15B0u, func_088A15B0, Word);
// HOT204(0x088A5DB8u, func_088A5DB8, Word);  // no comparable synthetic case yet
HOT204(0x088B2DB0u, func_088B2DB0, Word);
HOT204(0x088E5DC4u, func_088E5DC4, Word);
HOT204(0x088EC28Cu, func_088EC28C, Word);
HOT204(0x08907874u, func_08907874, Float);
HOT204(0x0891A8F0u, func_0891A8F0, Word);
HOT204(0x0892B558u, func_0892B558, Word);
HOT204(0x08930C0Cu, func_08930C0C, Word);
HOT204(0x08936D20u, func_08936D20, Word);
HOT204(0x0893A174u, func_0893A174, Word);
HOT204(0x0893A210u, func_0893A210, Word);
HOT204(0x0894161Cu, func_0894161C, Word);
HOT204(0x0894A520u, func_0894A520, Float);
HOT204(0x0894E678u, func_0894E678, Word);
HOT204(0x089A6C20u, func_089A6C20, Word);
HOT204(0x089AD9FCu, func_089AD9FC, Word);
HOT204(0x089AF974u, func_089AF974, Word);
HOT204(0x089B5B3Cu, func_089B5B3C, Word);
HOT204(0x089C4810u, func_089C4810, Word);
HOT204(0x089C843Cu, func_089C843C, Word);
// HOT204(0x089C95D4u, func_089C95D4, Word);  // no comparable synthetic case yet
// HOT204(0x089D60F4u, func_089D60F4, Word);  // no comparable synthetic case yet
HOT204(0x08A0B1A4u, func_08A0B1A4, Word);
// HOT204(0x08A14650u, func_08A14650, Word);  // no comparable synthetic case yet
HOT204(0x08A20360u, func_08A20360, Word);
// HOT204(0x08A238A8u, func_08A238A8, Word);  // no comparable synthetic case yet
HOT204(0x08A30DACu, func_08A30DAC, Word);
// HOT204(0x08A33BD4u, func_08A33BD4, Word);  // no comparable synthetic case yet
HOT204(0x08A3A520u, func_08A3A520, Word);
// HOT204(0x08A3AC40u, func_08A3AC40, Word);  // no comparable synthetic case yet
HOT204(0x08A50038u, func_08A50038, Word);
HOT204(0x08A55420u, func_08A55420, Word);
HOT204(0x08A57894u, func_08A57894, Word);
// HOT204(0x08A738A8u, func_08A738A8, Word);  // no comparable synthetic case yet
// HOT204(0x08A83824u, func_08A83824, Word);  // no comparable synthetic case yet
// HOT204(0x08A9661Cu, func_08A9661C, Word);  // no comparable synthetic case yet
// HOT204(0x08AB0788u, func_08AB0788, Word);  // no comparable synthetic case yet
HOT204(0x08A9A994u, func_08A9A994, Word);
HOT204(0x08AA49B8u, func_08AA49B8, Word);
// HOT204(0x08AC87E4u, func_08AC87E4, Word);  // no comparable synthetic case yet
HOT204(0x08AD7CC0u, func_08AD7CC0, Word);
HOT204(0x08AD9E74u, func_08AD9E74, Word);
HOT204(0x08AEB320u, func_08AEB320, Word);
HOT204(0x08AED010u, func_08AED010, Word);
HOT204(0x08AF7504u, func_08AF7504, Word);
HOT204(0x08AF89B4u, func_08AF89B4, Word);
// HOT204(0x08B01154u, func_08B01154, Word);  // no comparable synthetic case yet
HOT204(0x08B0B1F8u, func_08B0B1F8, Word);
HOT204(0x08B13038u, func_08B13038, Word);
// HOT204(0x08B3209Cu, func_08B3209C, Word);  // no comparable synthetic case yet
HOT204(0x08B380C4u, func_08B380C4, Word);
HOT204(0x08B47F3Cu, func_08B47F3C, Word);
HOT204(0x08B4F678u, func_08B4F678, Word);
HOT204(0x08B5C2F8u, func_08B5C2F8, Word);
// HOT204(0x08B85CB8u, func_08B85CB8, Word);  // no comparable synthetic case yet
HOT204(0x08B9FD44u, func_08B9FD44, Word);
HOT204(0x08BA17A4u, func_08BA17A4, Word);
// HOT204(0x08BB8FA8u, func_08BB8FA8, Word);  // no comparable synthetic case yet
HOT204(0x08BF1080u, func_08BF1080, Word);
HOT204(0x08BF9270u, func_08BF9270, DoubleWord);
HOT204(0x08C18DDCu, func_08C18DDC, Word);
HOT204(0x08C213F0u, func_08C213F0, Word);
// HOT204(0x08C32210u, func_08C32210, Word);  // no comparable synthetic case yet
HOT204(0x08C3BDF8u, func_08C3BDF8, Word);
// HOT204(0x08C5B9A4u, func_08C5B9A4, Word);  // no comparable synthetic case yet
HOT204(0x08C735D0u, func_08C735D0, Word);
