// Hot batch 263: small functions no route reaches, written by hand from `tools.disasm` and verified by synthetic
// cases (jump tables on a code, a bit-by-bit callback dispatch, a float formula around two calls, a resource open
// and calls with a zeroed float argument).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_263 {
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

// 0x08918BB8 (a0 = the object): calls 0x08926384 with f12 = 0.0 and a0 = the object + 0x20C, then with a0 = the object + each of
// 0x268, 0x2C4, 0x2F0, 0x31C, 0x348, 0x374 (f12 = 0.0 before each), and tail-calls it with a0 = the object + 0x3A0.
void func_08918BB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[16] = object;
    ctx.fpr[12] = 0.0f;
    ctx.gpr[4] = object + 0x20Cu;
    call_here(rt, ctx, 0x08926384u);
    for (const u32 offset : {0x268u, 0x2C4u, 0x2F0u, 0x31Cu, 0x348u, 0x374u}) {
        ctx.fpr[12] = 0.0f;
        ctx.gpr[4] = object + offset;
        call_here(rt, ctx, 0x08926384u);
    }
    ctx.fpr[12] = 0.0f;
    ctx.gpr[4] = object + 0x3A0u;
    jump(ctx, 0x08926384u);
}
// 0x08926140 (f12 = x): calls 0x08B66604 with x / 2 * 0x3C8EFA35 (pi / 180); takes 1 / its result, times 0x3ED1F42C and
// 0x4013CD46, as 1 / that, the argument of 0x08B65F0C; answers twice that result times 0x42652EE1 (180 / pi).
void func_08926140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0u), ctx.gpr[31]);
    const float half_input = ctx.fpr[12] * 0.5f;
    ctx.fpr[12] = half_input * std::bit_cast<float>(0x3C8EFA35u);
    call_here(rt, ctx, 0x08B66604u);
    const float inverse = 1.0f / ctx.fpr[0];
    const float scale = (inverse * std::bit_cast<float>(0x3ED1F42Cu)) * std::bit_cast<float>(0x4013CD46u);
    ctx.fpr[12] = 1.0f / scale;
    call_here(rt, ctx, 0x08B65F0Cu);
    const float doubled = ctx.fpr[0] + ctx.fpr[0];
    ctx.fpr[0] = doubled * std::bit_cast<float>(0x42652EE1u);
}
// 0x08B59118 (a0 = the object, a1 = a bit mask): clears the mask's bits in the word at object + 0x6C. For each bit of the mask
// that was set, from the highest down, calls the handler word at 0x08CE0E50 - 4 * (leading zeros of the rest) with a0 = the
// object and a1 = the handler. Answers the leading-zero count of the last bits (32 after the last bit). Nothing to clear: no call,
// v0 untouched.
void func_08B59118(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto clz = [](std::uint32_t x) { return x == 0u ? 32u : static_cast<std::uint32_t>(__builtin_clz(x)); };
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 mask = ctx.gpr[5];
    const u32 flags = word(rt, object + 0x6Cu);
    ctx.gpr[3] = flags;
    ctx.gpr[18] = object;
    u32 bits = flags & mask;
    ctx.gpr[16] = bits;
    if (bits == 0u) return;
    put(rt, object + 0x6Cu, ~mask & flags);
    ctx.gpr[17] = 0x08CE0E54u;
    u32 shift = clz(bits);
    do {
        const u32 entry = ctx.gpr[17] - (shift << 2);
        const u32 handler = word(rt, entry - 4u);
        ctx.gpr[3] = entry;
        ctx.gpr[2] = bits << (shift & 31u);
        bits = ctx.gpr[2] << 1;
        ctx.gpr[16] = bits;
        ctx.gpr[17] = entry - 4u;
        ctx.gpr[4] = object;
        ctx.gpr[5] = handler;
        call_here(rt, ctx, handler);
        shift = clz(bits);
    } while (bits != 0u);
    ctx.gpr[2] = shift;
}
// 0x08949D40 (a0 = a record: +0x8 the object, +0xC the sub-object): f0 = 0.0, then for the sub-object's kind byte (+0x270, below
// 12; the jump table at 0x08C8B3B8 gives the handler) the float: 0x08949D78 takes object +0x600, 0x08949D80 object +0x5FC,
// 0x08949D88 (object +0x5FC + object +0x600) * 0.5, 0x08949DA4 object +0x600 + (sub-object +0x278) * (object +0x5FC - object +0x600).
// Any other kind, or one at 12 and above, leaves 0.
void func_08949D40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 sub = word(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = 0.0f;
    const u32 kind = load8(sub + 0x270u);
    if (kind >= 0xCu) return;
    switch (word(rt, 0x08C8B3B8u + (kind << 2))) {
    case 0x08949D78u: ctx.fpr[0] = float_at(rt, object + 0x600u); break;
    case 0x08949D80u: ctx.fpr[0] = float_at(rt, object + 0x5FCu); break;
    case 0x08949D88u: ctx.fpr[0] = (float_at(rt, object + 0x5FCu) + float_at(rt, object + 0x600u)) * 0.5f; break;
    case 0x08949DA4u: {
        const float first = float_at(rt, object + 0x600u);
        const float second = float_at(rt, object + 0x5FCu);
        const float weight = float_at(rt, sub + 0x278u);
        ctx.fpr[0] = first + weight * (second - first);
        break;
    }
    default: break;
    }
}
void func_08B2F774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[5] < 0xEu ? ctx.gpr[5] : 0u;
}
// 0x0890AD68 (a0 = the object, a1 = a word pointer, a2 = a third value; v0 = the object or 0): the word at a1 is cleared; the global at 0x08CE9F68
// (none: 0) goes to 0x08AB7EC4(global, a2) for a handle, and a handle makes the object's word +0 = 1, +4 = the handle and +8 = 0x20, the word at a1
// = 0x08AB7F5C(word(0x08CE9F68), a2), and answers the object; anything else answers 0.
void func_0890AD68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], word_pointer = ctx.gpr[5], third = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
    ctx.gpr[18] = word_pointer;
    ctx.gpr[17] = third;
    ctx.gpr[16] = object;
    put(rt, word_pointer, 0u);
    const u32 global = word(rt, 0x08CE9F68u);
    u32 result = 0u;
    if (global != 0u) {
        const u32 handle = call_set(rt, ctx, 0x08AB7EC4u, {global, third});
        if (handle != 0u) {
            put(rt, object, 0x1u);
            put(rt, object + 0x4u, handle);
            put(rt, object + 0x8u, 0x20u);
            put(rt, word_pointer, call_set(rt, ctx, 0x08AB7F5Cu, {word(rt, 0x08CE9F68u), third}));
            result = object;
        }
    }
    ctx.gpr[2] = result;
}
// 0x08B2F774: the 14-entry jump table at 0x08C93A78 (read from the ELF's .rodata) sends a1 below 14 to the handler
// that returns its own index — entry 13 goes to 0x08B2F798, which returns 13 — so the function returns a1 itself
// when it is below 14, and 0 otherwise.
// 0x08B56E20 (a0 = the object, a1 = a selector): for a selector below 16, the entry of the table at 0x08C95674 (read from the ELF's
// .rodata) decides: 0x08B56E50/58/60/68 answer the words at object +0xD00/+0xD04/+0xD08/+0xD0C, 0x08B56E80 answers object +0x700 and
// 0x08B56EB8 answers object +0x8C0; eight entries tail-call their handler (0x08B56C34, C94, F34, CF4, A88, D4C, DC0, B10) with a0 = the
// object; any other entry answers 0. A selector of 16 or more answers 0.
void func_08B56E20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 selector = ctx.gpr[5];
    ctx.gpr[6] = object;
    if (selector >= 0x10u) { ctx.gpr[2] = 0u; return; }
    const u32 entry = word(rt, 0x08C95674u + (selector << 2));
    const auto tail_call = [&](u32 target) { ctx.gpr[4] = object; jump(ctx, target); };
    switch (entry) {
    case 0x08B56E50u: ctx.gpr[2] = word(rt, object + 0xD00u); return;
    case 0x08B56E58u: ctx.gpr[2] = word(rt, object + 0xD04u); return;
    case 0x08B56E60u: ctx.gpr[2] = word(rt, object + 0xD08u); return;
    case 0x08B56E68u: ctx.gpr[2] = word(rt, object + 0xD0Cu); return;
    case 0x08B56E80u: ctx.gpr[2] = object + 0x700u; return;
    case 0x08B56EB8u: ctx.gpr[2] = object + 0x8C0u; return;
    case 0x08B56E70u: tail_call(0x08B56C34u); return;
    case 0x08B56E78u: tail_call(0x08B56C94u); return;
    case 0x08B56E88u: tail_call(0x08B56F34u); return;
    case 0x08B56E90u: tail_call(0x08B56CF4u); return;
    case 0x08B56E98u: tail_call(0x08B56A88u); return;
    case 0x08B56EA0u: tail_call(0x08B56D4Cu); return;
    case 0x08B56EA8u: tail_call(0x08B56DC0u); return;
    case 0x08B56EB0u: tail_call(0x08B56B10u); return;
    default: ctx.gpr[2] = 0u; return;
    }
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_263
} // namespace gt::game

#define HOT263(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_263::name, gt::ReturnKind::kind)
HOT263(0x08918BB8u, func_08918BB8, Word);
HOT263(0x08926140u, func_08926140, Float);
HOT263(0x08B59118u, func_08B59118, Word);
HOT263(0x08949D40u, func_08949D40, Float);
HOT263(0x08B2F774u, func_08B2F774, Word);
HOT263(0x0890AD68u, func_0890AD68, Word);
HOT263(0x08B56E20u, func_08B56E20, Word);
