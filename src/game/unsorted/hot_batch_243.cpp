// Hot batch 243: sixty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (property getters and setters through temporary handles).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_243 {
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
    if (!(value >= -2437483648.0f && value < 2437483648.0f)) return 0x7FFFFFFF;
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

// 0x089C6CB0 (a0 = the destination, a2 = the mode, a3 = the object): a flag byte carried by a text. In mode 0
// 0x089C5850(frame + 4) gives the object (0x08A5BB7C(0x08CA63A0) when null) and its byte at +0x44 goes to
// 0x08A97A6C(frame + 8, byte), a text copied into the destination by 0x08A5BAD8; the text and the object are released by
// 0x08A5B9EC. In mode 1 0x089C5850(frame) gives the object (0x08A5BB7C(0x08CA63A0) when null), the object's word at +0
// (0x08A5BB7C(0x08CA6304) when null) is called through its slot 0x30 and the result byte is stored at +0x44 of the
// object; the frame is released. Any other mode returns 1. The last call's result is returned.
void func_089C6CB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 object = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {18u, 0x18u}});
    ctx.gpr[17] = destination;
    ctx.gpr[16] = object;
    if (mode == 0u) {
        const u32 source = frame.at(4u);
        const u32 text = frame.at(8u);
        ctx.gpr[18] = source;
        call_set(rt, ctx, 0x089C5850u, {source, ctx.gpr[5]});
        const u32 held = word(rt, source);
        ctx.gpr[16] = held;
        if (held == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA63A0u});
        const u32 flag = load8(held + 0x44u);
        ctx.gpr[16] = text;
        call_set(rt, ctx, 0x08A97A6Cu, {text, flag});
        if (destination != text) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, text)});
        call_set(rt, ctx, 0x08A5B9ECu, {text});
        call_set(rt, ctx, 0x08A5B9ECu, {source});
        return;
    }
    ctx.gpr[2] = 1u;
    if (mode != 1u) return;
    call_set(rt, ctx, 0x089C5850u, {frame.at(0u), ctx.gpr[5]});
    const u32 held = word(rt, frame.at(0u));
    ctx.gpr[17] = held;
    if (held == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA63A0u});
    const u32 inner = word(rt, object);
    ctx.gpr[16] = inner;
    if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6304u});
    const u32 result = call_set(rt, ctx, word(rt, word(rt, inner) + 0x30u), {inner});
    store8(held + 0x44u, result);
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// 0x089C6DA4 (a0 = the destination, a2 = the mode, a3 = the object): the twin of 0x089C6CB0 one byte on. In mode 0
// 0x089C5850(frame + 4) gives the object (0x08A5BB7C(0x08CA63A0) when null) and its byte at +0x45 goes to
// 0x08A97A6C(frame + 8, byte), a text copied into the destination by 0x08A5BAD8; the text and the object are released by
// 0x08A5B9EC. In mode 1 0x089C5850(frame) gives the object (0x08A5BB7C(0x08CA63A0) when null), the object's word at +0
// (0x08A5BB7C(0x08CA6304) when null) is called through its slot 0x30 and the result byte is stored at +0x45 of the
// object; the frame is released. Any other mode returns 1. The last call's result is returned.
void func_089C6DA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 object = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {18u, 0x18u}});
    ctx.gpr[17] = destination;
    ctx.gpr[16] = object;
    if (mode == 0u) {
        const u32 source = frame.at(4u);
        const u32 text = frame.at(8u);
        ctx.gpr[18] = source;
        call_set(rt, ctx, 0x089C5850u, {source, ctx.gpr[5]});
        const u32 held = word(rt, source);
        ctx.gpr[16] = held;
        if (held == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA63A0u});
        const u32 flag = load8(held + 0x45u);
        ctx.gpr[16] = text;
        call_set(rt, ctx, 0x08A97A6Cu, {text, flag});
        if (destination != text) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, text)});
        call_set(rt, ctx, 0x08A5B9ECu, {text});
        call_set(rt, ctx, 0x08A5B9ECu, {source});
        return;
    }
    ctx.gpr[2] = 1u;
    if (mode != 1u) return;
    call_set(rt, ctx, 0x089C5850u, {frame.at(0u), ctx.gpr[5]});
    const u32 held = word(rt, frame.at(0u));
    ctx.gpr[17] = held;
    if (held == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA63A0u});
    const u32 inner = word(rt, object);
    ctx.gpr[16] = inner;
    if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6304u});
    const u32 result = call_set(rt, ctx, word(rt, word(rt, inner) + 0x30u), {inner});
    store8(held + 0x45u, result);
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// 0x089BBC34 (a0 = the destination, a2 = the mode, a3 = the object). Mode 0: 0x089BB3A8(frame + 8) gives an owner (0x08A5BB7C(0x08CA5CB0)
// text when null); its word at +0x4C goes to frame + 0xC and 0x08A76AAC(frame + 0x10, frame + 0xC) fills frame + 0x10, which is copied
// into the destination by 0x08A5BAD8 when different; frame + 0x10 and frame + 8 are released by 0x08A5B9EC. Mode 1: 0x089BB3A8(frame + 4)
// gives the word s1 (0x08A5BB7C(0x08CA5CB0) text when null), 0x089BB3A8(frame) is called, then 0x089BA420(s1, word(frame)); frame and
// frame + 4 are released by 0x08A5B9EC. Any other mode returns 1.
void func_089BBC34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 object = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {18u, 0x28u}, {31u, 0x2Cu}});
    ctx.gpr[17] = destination;
    ctx.gpr[16] = object;
    if (mode == 0u) {
        ctx.gpr[18] = frame.at(8u);
        call_set(rt, ctx, 0x089BB3A8u, {frame.at(8u)});
        const u32 owner = word(rt, frame.at(8u));
        ctx.gpr[16] = owner;
        if (owner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5CB0u});
        put(rt, frame.at(0xCu), word(rt, owner + 0x4Cu));
        ctx.gpr[16] = frame.at(0x10u);
        call_set(rt, ctx, 0x08A76AACu, {frame.at(0x10u), frame.at(0xCu)});
        const u32 result = word(rt, frame.at(0x10u));
        ctx.gpr[5] = result;
        if (destination != frame.at(0x10u)) call_set(rt, ctx, 0x08A5BAD8u, {destination, result});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    } else if (mode == 1u) {
        ctx.gpr[18] = frame.at(4u);
        call_set(rt, ctx, 0x089BB3A8u, {frame.at(4u)});
        const u32 held = word(rt, frame.at(4u));
        ctx.gpr[17] = held;
        ctx.gpr[5] = object;
        if (held == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5CB0u});
        call_set(rt, ctx, 0x089BB3A8u, {frame.at(0u)});
        const u32 value = word(rt, frame.at(0u));
        ctx.gpr[5] = value;
        call_set(rt, ctx, 0x089BA420u, {held, value});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    } else {
        ctx.gpr[2] = 1u;
    }
}
// 0x089C0538 (a0 = the destination, a1 = the source, a2 = the count, a3 = the holder of the object): with a positive count the holder's
// object (0x08CA5E6C text when null) answers a bool through its slot 0x3C, which goes with the source to 0x089BEE4C into the frame; the
// frame's object gets that bool as its byte at +0x260 (0x08CA5EB4 text when null) and is released by 0x08A5B9EC. Otherwise 0x089BEE4C fills
// the frame and the object's byte at +0x260 (0x08CA5EB4 text when null), as a bool, goes to 0x08A85B1C in the frame's text; that text is copied
// into the destination by 0x08A5BAD8 when different, and both texts are released by 0x08A5B9EC.
void func_089C0538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); G[17] = G[5]; put(rt, frame.at(0x10u), G[16]); G[16] = G[4]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); if (G[16] == 0u) { G[4] = 0x08CA5E6Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x3Cu); G[18] = frame.at(8u); call_here(rt, ctx, G[2]); G[5] = G[17]; G[4] = G[18]; G[17] = G[2] != 0u ? 1u : 0u; call_here(rt, ctx, 0x089BEE4Cu); G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) { G[4] = 0x08CA5EB4u; call_here(rt, ctx, 0x08A5BB7Cu); } store8(G[16] + 0x260u, G[17]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x089BEE4Cu); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA5EB4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = load8(G[17] + 0x260u); G[17] = frame.at(4u); G[4] = G[17]; G[5] = G[5] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(4u)); if (G[16] != G[17]) { G[4] = G[16]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_089ECE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[2] = 0x08CCFA30u; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = G[4] + 0x14u; put(rt, frame.at(0x18u), G[18]); put(rt, G[4], G[2]); call_here(rt, ctx, 0x089EC798u); G[6] = frame.at(2u); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[17] + 0x14u); call_here(rt, ctx, 0x08C0A850u); G[2] = word(rt, G[17] + 0x14u); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17] + 0x10u; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[17] + 8u); G[2] = 0x08D70000u; G[18] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[17] + 4u); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[18] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[17]; call_here(rt, ctx, 0x08B64654u); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_089FE61C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 1u; put(rt, frame.at(0x18u), G[31]); G[3] = G[5]; put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); if (G[4] == G[2]) { G[16] = 0x08CB0000u; G[8] = 0x089FEAD8u; G[9] = 0x089FE44Cu; G[4] = 0x08CF5BF4u; G[7] = 0x089FE428u; G[2] = 0xFFFFu; G[5] = 0x08CA88BCu; G[6] = 0x140u; G[17] = 0x08CF0000u; if (G[3] == G[2]) { call_here(rt, ctx, 0x08A92114u); G[6] = 0x089FEC9Cu; G[7] = 0x089FEC58u; G[5] = 0x08CA88BCu; G[4] = 0x08CF5BE4u; call_here(rt, ctx, 0x0897D534u); G[3] = 0x08C90000u; G[2] = 0x08C8DB44u; G[9] = word(rt, G[2] + 4u); G[8] = word(rt, 0x08C8DB44u); G[4] = 0x08CF5C20u; G[5] = 0x08CA88C4u; G[6] = frame.at(8u); G[7] = 0x08CF5BE4u; put(rt, frame.at(8u), G[8]); put(rt, frame.at(0xCu), G[9]); call_here(rt, ctx, 0x08C0EE7Cu); G[3] = 0x08C90000u; G[2] = 0x08C8DB3Cu; G[9] = word(rt, G[2] + 4u); G[8] = word(rt, 0x08C8DB3Cu); G[4] = 0x08CF5C10u; G[5] = 0x08CA88D0u; G[7] = 0x08CF5BE4u; G[6] = frame.at(0u); put(rt, frame.at(0u), G[8]); put(rt, frame.at(4u), G[9]); call_here(rt, ctx, 0x08C0EE7Cu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_089D43F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[19]); G[19] = frame.at(4u); put(rt, frame.at(0x28u), G[18]); G[18] = G[4]; G[4] = G[5]; put(rt, frame.at(0x24u), G[17]); G[17] = 0x08D74FD0u; G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x20u), G[16]); G[3] = G[17] + 0xCu; put(rt, frame.at(0x30u), G[31]); G[6] = word(rt, G[5]); put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9D8u; put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(4u), G[3]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0x14u), G[19]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(8u), G[2]); G[4] = G[3] - 4u; if (G[16] != G[17]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18] + 0x150u; G[5] = G[19]; call_here(rt, ctx, 0x08B855E0u); G[3] = word(rt, frame.at(4u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
void func_08A086B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0xCu), G[19]); G[19] = G[4] + 0x10Cu; put(rt, frame.at(0x14u), G[21]); G[21] = G[4]; G[4] = G[19]; put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[16] = G[6]; put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x10u), G[20]); call_here(rt, ctx, 0x089FA8A0u); G[17] = G[2]; if (static_cast<std::int32_t>(G[16]) >= 0) { G[3] = G[2] - 1u; G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) G[16] = G[3]; G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x089F9B34u); G[16] = G[2]; if (G[2] != G[18]) { G[4] = G[2]; G[5] = G[18]; call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[18] + 0x10u); put(rt, G[16] + 0x10u, G[3]); } G[4] = G[21]; } else { G[4] = G[21]; if (static_cast<std::int32_t>(G[2]) > 0) { G[20] = 0u; G[5] = G[20]; do { G[4] = G[19]; call_here(rt, ctx, 0x089F9B34u); G[16] = G[2]; G[4] = G[2]; G[5] = G[18]; G[20] += 1u; if (G[18] != G[2]) { call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[18] + 0x10u); put(rt, G[16] + 0x10u, G[3]); } G[5] = G[20]; } while (G[17] != G[20]); G[4] = G[21]; } } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08A06ED8u); } }
// 0x08A08A38 (a0 = the object): stores its vtable (0x08CBC288) and the vtable of the sub-object at +0x38 (0x08CBC4C0), calls 0x089F9B74 on
// the sub-object at +0x10C, passes the word at +0x100 (and +0x104) to 0x08C12060 and, when the word at +0x100 is not null, to 0x08B35254,
// copies the lists at +0xF4 and +0xE8 with 0x08BEEA84 and 0x08A5BC54 (as 0x08BEF6F4 does), then returns 0x0896BC0C(object).
void func_08A08A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[2] = 0x08CBC288u; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[18] = G[4] + 0xE8u; put(rt, frame.at(0x14u), G[17]); G[17] = G[4] + 0xF4u; put(rt, frame.at(0x10u), G[16]); G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBC4C0u; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x10Cu; call_here(rt, ctx, 0x089F9B74u); G[4] = word(rt, G[16] + 0x100u); G[5] = word(rt, G[16] + 0x104u); G[6] = frame.at(2u); call_here(rt, ctx, 0x08C12060u); G[2] = word(rt, G[16] + 0x100u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = word(rt, G[16] + 0xF4u); G[5] = word(rt, G[17] + 4u); G[6] = frame.at(1u); call_here(rt, ctx, 0x08BEEA84u); G[2] = word(rt, G[16] + 0xF4u); G[5] = word(rt, G[17] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = word(rt, G[16] + 0xE8u); G[5] = word(rt, G[18] + 4u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BEEA84u); G[2] = word(rt, G[16] + 0xE8u); G[5] = word(rt, G[18] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; call_here(rt, ctx, 0x0896BC0Cu); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08A62908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); G[20] = G[5]; put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x38u), G[22]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); G[19] = word(rt, G[4] + 0x24u); G[2] = word(rt, G[4] + 0x28u); put(rt, frame.at(8u), 0u); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(0x10u), 0u); if (G[2] != G[19]) { G[3] = G[2]; G[2] = 0x08D70000u; G[22] = 0x08D74FD0u; G[18] = frame.at(8u); G[21] = 0x08CB0000u; do { G[4] = word(rt, G[3] - 4u); G[17] = G[3] - 4u; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x14u); G[5] = G[18]; call_here(rt, ctx, G[2]); G[5] = G[18]; G[4] = frame.at(4u); if (G[2] != 0u) { call_here(rt, ctx, 0x08A93500u); G[6] = word(rt, frame.at(4u)); G[7] = word(rt, frame.at(8u)); G[4] = G[20]; G[5] = 0x08CB0360u; call_here(rt, ctx, 0x08A767ECu); G[2] = word(rt, frame.at(4u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[22]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[3] = G[17]; } while (G[19] != G[17]); } G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x08A7531C (a0 = the destination, a1 = a record): builds a text from the record's fields with 0x08AABA8C (appends), 0x08A5D454 (a field's
// text) and 0x08AAB540, then stores it into the destination with 0x08B88F44. The text is released by 0x08B60804 and 0x08B8542C unless it is
// the empty sentinel 0x08D74FD0. Returns the destination.
void func_08A7531C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[16]); G[16] = frame.at(4u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[16]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[17]); G[17] = G[5]; call_here(rt, ctx, 0x08AAB5DCu); G[4] = G[16]; G[5] = 0x08CB0D5Cu; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[17]; call_here(rt, ctx, 0x08A5D454u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[2]; G[5] = 0x08CB0D70u; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[16]; G[5] = 0x08CB0D74u; call_here(rt, ctx, 0x08AABA8Cu); G[3] = word(rt, G[17] + 0x14u); G[4] = G[2]; G[5] = word(rt, G[3] + 4u); call_here(rt, ctx, 0x08AABA8Cu); G[5] = 0x08CB0D78u; G[4] = G[2]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AAB540u); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08B88F44u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[18]; G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08AB44C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); G[2] = 1u; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = G[7]; put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); if (G[6] == G[2]) { G[20] = frame.at(8u); G[4] = G[20]; call_here(rt, ctx, 0x08AB3FC0u); G[18] = word(rt, frame.at(8u)); if (G[18] == 0u) { G[4] = 0x08CB3D40u; call_here(rt, ctx, 0x08A5BB7Cu); } G[17] = word(rt, G[16]); if (G[17] == 0u) { G[4] = 0x08CB3D0Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[17]); G[16] = frame.at(4u); G[4] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[5] = G[17]; call_here(rt, ctx, G[2]); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08AB3DF8u); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } G[5] = word(rt, frame.at(8u)); if (G[19] != G[20]) { G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08ADADC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[23]); G[23] = G[5]; G[5] = 0x08C90CE4u; put(rt, frame.at(0x18u), G[22]); G[22] = G[6]; put(rt, frame.at(0x10u), G[20]); G[20] = G[7]; put(rt, frame.at(0xCu), G[19]); G[19] = G[4]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08AD9E74u); G[3] = 0u; if (G[2] != 0u) { G[18] = 0u; if (static_cast<std::int32_t>(G[20]) > 0) { G[17] = G[23] + G[18]; do { G[4] = G[19]; G[5] = G[17]; call_here(rt, ctx, 0x08ADAB7Cu); G[3] = G[20] - G[18]; G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[21] = G[22] + G[18]; G[4] = G[19]; G[5] = G[17]; G[16] = G[3]; if (G[2] == 0u) { call_here(rt, ctx, 0x08ADAB7Cu); G[16] = G[2]; } G[5] = G[17]; G[4] = G[19]; if (static_cast<std::int32_t>(G[16]) <= 0) break; G[18] += G[16]; call_here(rt, ctx, 0x08ADAA34u); G[5] = G[2]; G[4] = G[21]; G[6] = G[16]; call_here(rt, ctx, 0x08B79A88u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[20]) ? 1u : 0u; G[17] = G[23] + G[18]; } while (G[2] != 0u); } G[3] = G[18]; } G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); G[2] = G[3]; } } }
void func_08B42D80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(8u), G[18]); G[18] = G[4] + 0x12Cu; put(rt, frame.at(4u), G[17]); G[17] = G[4]; G[4] = G[18]; put(rt, frame.at(0u), G[16]); G[16] = G[5]; put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); call_here(rt, ctx, 0x08B344E0u); G[7] = G[17] + 0x454u; G[6] = word(rt, G[7] + 0x480u); if (G[6] == 0u) { G[16] = 0u; goto unlock; } G[3] = G[7]; G[4] = G[7]; G[5] = 0u; for (;;) { G[2] = load8(G[3] + 0x400u); G[3] += 1u; if (G[2] != 0u) { G[2] = word(rt, G[4] + 0x200u); if (G[16] == G[2]) { const bool found = static_cast<std::int32_t>(G[5]) >= 0; G[2] = G[5] << 2; if (found) goto slot; G[16] = 0u; goto unlock; } } G[5] += 1u; G[4] += 4u; if (G[6] == G[5]) break; } G[16] = 0u; goto unlock; slot: G[2] += G[7]; G[2] = word(rt, G[2]); G[16] = 0u; if (G[2] == 0u) goto unlock; G[19] = word(rt, G[2]); if (G[19] == 0u) goto unlock; G[3] = word(rt, G[17]); G[16] = sext(load16(G[19] + 0x16u), 16); G[2] = word(rt, G[3] + 0x90u); G[4] = G[17]; call_here(rt, ctx, G[2]); if (G[16] != G[2]) { G[16] = 0u; goto unlock; } G[5] = sext(load16(G[19]), 16); G[4] = G[17]; G[16] = 1u; call_here(rt, ctx, 0x08B42D10u); unlock: G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
void func_08B31328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x150u); put(rt, frame.at(0x138u), G[18]); G[18] = G[4]; G[7] = 0u; put(rt, frame.at(0x140u), G[31]); put(rt, frame.at(0x13Cu), G[19]); put(rt, frame.at(0x134u), G[17]); put(rt, frame.at(0x130u), G[16]); G[2] = 0u; for (std::uint32_t i = 0u; i < 4u; ++i) G[2] |= static_cast<std::uint32_t>(load8(G[5] + i)) << (i * 8u); G[4] = load8(G[5] + 5u); G[3] = load8(G[5] + 4u); G[16] = word(rt, G[18] + 0x8F8u); put(rt, frame.at(0x14u), G[7]); put(rt, frame.at(0x10u), G[2]); store8(frame.at(0x14u), G[3]); store8(frame.at(0x15u), G[4]); if (static_cast<std::int32_t>(G[16]) > 0) { G[17] = 0u; G[19] = 1u; G[5] = G[17]; do { G[4] = G[18]; call_here(rt, ctx, 0x08B2F948u); G[7] = G[2]; G[5] = G[2] + 0xA8u; G[2] = word(rt, G[2] + 4u); G[4] = frame.at(0x28u); G[17] += 1u; if (G[2] != 0u) { G[2] = word(rt, G[7]); put(rt, frame.at(0x18u), G[2]); G[6] = word(rt, G[7] + 4u); put(rt, frame.at(0x1Cu), G[6]); G[3] = word(rt, G[7] + 0xA4u); G[2] = word(rt, G[7] + 0xA0u); put(rt, frame.at(0x24u), G[3]); put(rt, frame.at(0x20u), G[2]); G[6] = word(rt, G[7] + 4u); call_here(rt, ctx, 0x08B79A88u); G[9] = word(rt, frame.at(0x1Cu)); G[6] = word(rt, frame.at(0x10u)); G[7] = word(rt, frame.at(0x14u)); G[4] = G[18]; G[9] += 0x10u; G[8] = frame.at(0x18u); G[10] = 3u; G[11] = 1u; put(rt, frame.at(0u), G[19]); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08B30660u); G[16] = word(rt, G[18] + 0x8F8u); } G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[16]) ? 1u : 0u; G[5] = G[17]; } while (G[2] != 0u); } G[19] = word(rt, frame.at(0x13Cu)); G[18] = word(rt, frame.at(0x138u)); G[17] = word(rt, frame.at(0x134u)); G[16] = word(rt, frame.at(0x130u)); } } }
// 0x08BCBDF4 (a0 = the object): allocates a 0x2C-byte block (0x08B62344), builds its parts with 0x08BCB55C .. 0x08BCBD68 (at +0 .. +0x24),
// sets 1.0 at +0, then 0.5 and 0.1 alternately from +4 to +0x24, and the int at +0x28 to 0. The object's two words and its byte at +8 are
// cleared, 0x08BC5E74(object, block, 0) is called, the byte at +8 is set to 1. Returns the object.
void func_08BCBDF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    ctx.gpr[17] = object;
    const u32 block = call_set(rt, ctx, 0x08B62344u, {0x2Cu});
    ctx.gpr[16] = block;
    call_set(rt, ctx, 0x08BCBD68u, {block});
    call_set(rt, ctx, 0x08BCBCDCu, {block + 0x4u});
    call_set(rt, ctx, 0x08BCBBECu, {block + 0x8u});
    call_set(rt, ctx, 0x08BCBAFCu, {block + 0xCu});
    call_set(rt, ctx, 0x08BCBA0Cu, {block + 0x10u});
    call_set(rt, ctx, 0x08BCB91Cu, {block + 0x14u});
    call_set(rt, ctx, 0x08BCB82Cu, {block + 0x18u});
    call_set(rt, ctx, 0x08BCB73Cu, {block + 0x1Cu});
    call_set(rt, ctx, 0x08BCB64Cu, {block + 0x20u});
    call_set(rt, ctx, 0x08BCB55Cu, {block + 0x24u});
    put_float(rt, block, 1.0f);
    put_float(rt, block + 0x4u, 0.5f);
    put_float(rt, block + 0x8u, 0.5f);
    put_float(rt, block + 0xCu, 0.1f);
    put_float(rt, block + 0x10u, 0.5f);
    put_float(rt, block + 0x14u, 0.1f);
    put_float(rt, block + 0x18u, 0.5f);
    put_float(rt, block + 0x1Cu, 0.1f);
    put_float(rt, block + 0x20u, 0.5f);
    put_float(rt, block + 0x24u, 0.1f);
    put(rt, block + 0x28u, 0u);
    put(rt, object, 0u);
    put(rt, object + 0x4u, 0u);
    store8(object + 0x8u, 0u);
    call_set(rt, ctx, 0x08BC5E74u, {object, block, 0u});
    store8(object + 0x8u, 1u);
    ctx.gpr[2] = object;
}
void func_08BE81A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x70u); put(rt, frame.at(0x68u), G[18]); G[18] = G[4] + 0xA8u; put(rt, frame.at(0x60u), G[16]); G[16] = G[4]; G[4] = frame.at(0u); put(rt, frame.at(0x64u), G[17]); put(rt, frame.at(0x6Cu), G[31]); G[17] = G[5]; call_here(rt, ctx, 0x089D76A8u); G[2] = 0xAAAA0000u; G[4] = word(rt, G[16] + 0xA8u); G[9] = word(rt, G[18] + 4u); G[2] = 0xAAAAAAABu; G[5] = G[17] << 7; G[3] = G[9] - G[4]; G[3] = sra(G[3], 5); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[16] = 0x08CD0000u; G[2] = G[17] << 5; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[5] -= G[2]; G[10] = ctx.lo; G[3] = 0xFFFFFFFFu; G[2] = 0x08CCFF88u; G[8] = G[17] < G[10] ? 1u : 0u; G[5] = G[4] + G[5]; G[6] = G[9]; G[4] = G[18]; G[7] = frame.at(0u); put(rt, frame.at(0u), G[2]); put_float(rt, frame.at(0x40u), ctx.fpr[0]); put(rt, frame.at(0x50u), G[3]); put_float(rt, frame.at(0x2Cu), ctx.fpr[0]); put_float(rt, frame.at(0x28u), ctx.fpr[0]); put_float(rt, frame.at(0x24u), ctx.fpr[0]); put_float(rt, frame.at(0x20u), ctx.fpr[0]); put(rt, frame.at(0x30u), G[3]); put_float(rt, frame.at(0x4Cu), ctx.fpr[0]); put_float(rt, frame.at(0x48u), ctx.fpr[0]); put_float(rt, frame.at(0x44u), ctx.fpr[0]); if (G[8] != 0u) { call_here(rt, ctx, 0x08BE6244u); } else { G[6] = G[17] - G[10]; G[4] = G[18]; G[5] = G[9]; call_here(rt, ctx, 0x08BE7DCCu); } G[2] = 0x08CCFF88u; G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x089D6684u); G[18] = word(rt, frame.at(0x68u)); G[17] = word(rt, frame.at(0x64u)); G[16] = word(rt, frame.at(0x60u)); } } }
void func_08BA637C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); G[19] = G[16] + 8u; put(rt, frame.at(4u), G[17]); G[17] = G[5]; put(rt, frame.at(8u), G[18]); call_here(rt, ctx, 0x08B569A0u); G[4] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08B566BCu); G[5] = word(rt, G[16] + 8u); G[4] = sext(load16(G[5] + 0x9Au), 16); if (static_cast<std::int32_t>(G[4]) > 0) { G[5] += 0x9Cu; call_here(rt, ctx, 0x08B543B4u); if (G[2] == 0u) goto done; G[5] = word(rt, G[16] + 8u); } G[4] = word(rt, G[5] + 0x48u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x48u); call_here(rt, ctx, G[2]); G[18] = G[2]; } else { G[5] = word(rt, G[5] + 0x40u); G[18] = 0u; if (G[5] != 0u) G[18] = load16(G[5] + 0x10u); } G[4] = G[17]; call_here(rt, ctx, 0x08884B1Cu); G[17] = G[19] + 4u; put(rt, G[17] + 0xCu, G[2]); if (G[18] != 0u) { G[16] = 0u; G[4] = word(rt, G[19]); do { G[5] = G[16]; call_here(rt, ctx, 0x08884D6Cu); G[5] = G[16]; if (G[2] != 0u) { G[4] = word(rt, G[17]); call_here(rt, ctx, 0x08884BD8u); G[4] = word(rt, G[17] + 4u); G[6] = word(rt, G[17] + 8u); G[7] = word(rt, G[17] + 0xCu); G[5] = G[16]; call_here(rt, ctx, 0x08AFA170u); } G[16] += 1u; if (G[18] == G[16]) break; G[4] = word(rt, G[19]); } while (true); } done: G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08B56940u); } }
void func_08BED6FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[9] = word(rt, G[4]); G[2] = 0xAAAAAAABu; G[3] = G[5] - G[9]; G[3] = sra(G[3], 4); { GuestFrame frame(ctx, 0x10u); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[17] = ctx.lo; put(rt, frame.at(8u), G[31]); G[8] = word(rt, G[4] + 4u); G[7] = word(rt, G[4] + 8u); G[16] = G[4]; if (G[8] != G[7] && G[5] == G[8]) { G[2] = G[8] + 0x30u; if (G[8] != 0u) { G[2] = word(rt, G[6] + 4u); ctx.fpr[0] = float_at(rt, G[6] + 0xCu); ctx.fpr[1] = float_at(rt, G[6] + 0x10u); G[3] = word(rt, G[6] + 8u); ctx.fpr[2] = float_at(rt, G[6] + 0x14u); ctx.fpr[3] = float_at(rt, G[6] + 0x18u); ctx.fpr[4] = float_at(rt, G[6] + 0x1Cu); put(rt, G[8] + 4u, G[2]); G[2] = 0x08CCDE00u; put(rt, G[8] + 8u, G[3]); put_float(rt, G[8] + 0xCu, ctx.fpr[0]); put_float(rt, G[8] + 0x10u, ctx.fpr[1]); put_float(rt, G[8] + 0x14u, ctx.fpr[2]); put_float(rt, G[8] + 0x18u, ctx.fpr[3]); put_float(rt, G[8] + 0x1Cu, ctx.fpr[4]); put(rt, G[8], G[2]); ctx.fpr[0] = float_at(rt, G[6] + 0x20u); put_float(rt, G[8] + 0x20u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[6] + 0x24u); put_float(rt, G[8] + 0x24u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[6] + 0x28u); put_float(rt, G[8] + 0x28u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[6] + 0x2Cu); put_float(rt, G[8] + 0x2Cu, ctx.fpr[1]); G[8] = word(rt, G[4] + 4u); G[9] = word(rt, G[4]); G[2] = G[8] + 0x30u; } put(rt, G[16] + 4u, G[2]); } else { call_here(rt, ctx, 0x08BED390u); G[9] = word(rt, G[16]); } G[2] = G[17] << 6; G[3] = G[17] << 4; G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); G[2] -= G[3]; G[2] = G[9] + G[2]; } } }
// 0x08BEF6F4 (a0 = the object): stores the object's vtable (0x08CCE158), passes the list at +0xE4 and the list at +0xCC to 0x08BEEA84
// (with the frame's temp as a2), and then calls 0x08A5BC54 on each list's begin and byte size when the begin is not null. Next it releases
// the list at +0x30 with 0x08B60804 and 0x08B8542C unless it is the empty sentinel 0x08D74FD0, and returns the result of 0x0897D548(object).
void func_08BEF6F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 list_e4 = object + 0xE4u;
    const u32 list_cc = object + 0xCCu;
    ctx.gpr[16] = list_e4;
    ctx.gpr[17] = object;
    ctx.gpr[18] = list_cc;
    put(rt, object, 0x08CCE158u);
    call_set(rt, ctx, 0x08BEEA84u, {word(rt, list_e4), word(rt, list_e4 + 4u), frame.at(2u)});
    const u32 begin_e4 = word(rt, list_e4);
    const u32 size_e4 = sra(word(rt, list_e4 + 8u) - begin_e4, 2) << 2;
    if (begin_e4 != 0u) call_set(rt, ctx, 0x08A5BC54u, {begin_e4, size_e4, 4u});
    call_set(rt, ctx, 0x08BEEA84u, {word(rt, list_cc), word(rt, list_cc + 4u), frame.at(1u)});
    const u32 begin_cc = word(rt, list_cc);
    const u32 size_cc = sra(word(rt, list_cc + 8u) - begin_cc, 2) << 2;
    if (begin_cc != 0u) call_set(rt, ctx, 0x08A5BC54u, {begin_cc, size_cc, 4u});
    const u32 owner = word(rt, object + 0x30u);
    const u32 header = owner - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 released = call_set(rt, ctx, 0x08B60804u, {owner - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(released) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x0897D548u);
}
// 0x08C57470 (a0 = the stream object; v0 = the byte read, or -1): clears the object's word +4 and lets 0x08C55FDC(sp, object, 1) read a
// byte: when it is nonzero (the byte at sp) the stream at object + word(-0xC) + 0x78 gives the next byte — from its buffer at +8 when that is
// below +0xC, else through its virtual +0x28 — which goes to s1; a byte of -1 leaves the flags at 2, any other byte sets the object's word
// +4 and answers it. When the word +4 is clear the flags take 4 and 0x08C54CFC(object + offset, word(object + offset + 0x14) | flags)
// reports them. v0 is s1 either way.
void func_08C57470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    ctx.gpr[16] = self;
    ctx.gpr[6] = 1u;
    ctx.gpr[17] = 0xFFFFFFFFu;
    put(rt, self + 0x4u, 0u);
    call_set(rt, ctx, 0x08C55FDCu, {frame.at(0u), self, 1u});
    u32 flags = 0u;
    if (load8(frame.at(0u)) != 0u) {
        const u32 offset = word(rt, word(rt, self) - 0xCu);
        const u32 stream = word(rt, self + offset + 0x78u);
        const u32 position = word(rt, stream + 0x8u);
        if (position < word(rt, stream + 0xCu)) {
            ctx.gpr[17] = load8(position);
            put(rt, stream + 0x8u, position + 1u);
        } else {
            ctx.gpr[17] = call_indirect(rt, ctx, word(rt, word(rt, stream) + 0x28u), {stream});
        }
        if (ctx.gpr[17] == 0xFFFFFFFFu) {
            flags = 2u;
        } else {
            put(rt, self + 0x4u, 1u);
            flags = 0u;
        }
    }
    if (word(rt, self + 0x4u) == 0u) flags |= 4u;
    ctx.gpr[2] = ctx.gpr[17];
    if (flags != 0u) {
        const u32 offset = word(rt, word(rt, self) - 0xCu);
        call_set(rt, ctx, 0x08C54CFCu, {self + offset, word(rt, self + offset + 0x14u) | flags});
        ctx.gpr[2] = ctx.gpr[17];
    }
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_243
} // namespace gt::game

#define HOT243(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_243::name, gt::ReturnKind::kind)
HOT243(0x089C6CB0u, func_089C6CB0, Word);
HOT243(0x089C6DA4u, func_089C6DA4, Word);
HOT243(0x089BBC34u, func_089BBC34, Word);
// HOT243(0x089C0538u, func_089C0538, Word);  // no comparable synthetic case yet
// HOT243(0x089ECE50u, func_089ECE50, Word);  // no comparable synthetic case yet
HOT243(0x089FE61Cu, func_089FE61C, Word);
HOT243(0x089D43F8u, func_089D43F8, Word);
HOT243(0x08A086B0u, func_08A086B0, Word);
// HOT243(0x08A08A38u, func_08A08A38, Word);  // no comparable synthetic case yet
HOT243(0x08A62908u, func_08A62908, Word);
// HOT243(0x08A7531Cu, func_08A7531C, Word);  // no comparable synthetic case yet
HOT243(0x08AB44C0u, func_08AB44C0, Word);
HOT243(0x08ADADC8u, func_08ADADC8, Word);
HOT243(0x08B42D80u, func_08B42D80, Word);
HOT243(0x08B31328u, func_08B31328, Word);
HOT243(0x08BCBDF4u, func_08BCBDF4, Word);
// HOT243(0x08BE81A0u, func_08BE81A0, Word);  // no comparable synthetic case yet
HOT243(0x08BA637Cu, func_08BA637C, Word);
// HOT243(0x08BED6FCu, func_08BED6FC, Word);  // no comparable synthetic case yet
HOT243(0x08BEF6F4u, func_08BEF6F4, Word);
HOT243(0x08C57470u, func_08C57470, Word);
