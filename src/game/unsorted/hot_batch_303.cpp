// Hot batch 303: eighty and eighty-one-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bridges and property accessors with string temporaries, object setup,
// name comparisons, a struct copy-out and a hundred-slot collector).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_303 {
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

// 0x0899C0C4 (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CA4750, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08973B48() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then 0x08B8850C(object, 0x08CF6F14, 0x0899BCDC), 0x08B8A004(object, 0x08CF6F24, 0x0899BD6C) and the two 8-byte pairs at
// 0x08C8C44C (frame +0x10) and 0x08C8C444 (frame +8), which 0x08BF3FC4(object, 0x08CA4778, +0x10, +8) registers.
void func_0899C0C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}, {17u, 0x24u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CA4750u, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08973B48u, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x0899BCDCu});
    call_set(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x0899BD6Cu});
    auto copy_pair = [&](u32 source, u32 slot) {
        put(rt, frame.at(slot), word(rt, source));
        put(rt, frame.at(slot + 0x4u), word(rt, source + 0x4u));
    };
    copy_pair(0x08C8C44Cu, 0x10u);
    copy_pair(0x08C8C444u, 0x8u);
    call_set(rt, ctx, 0x08BF3FC4u, {object, 0x08CA4778u, frame.at(0x10u), frame.at(0x8u)});
}
void func_089B4614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[19] = G[4]; G[4] = G[5]; G[18] = G[6]; G[17] = frame.at(0xCu); call_here(rt, ctx, 0x08A7BDB0u); G[16] = frame.at(8u); G[5] = G[2]; G[6] = frame.at(3u); G[4] = G[16]; call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08B88F44u); G[6] = 2u; G[4] = G[17]; G[5] = 0x08CA573Cu; call_here(rt, ctx, 0x08BEED1Cu); G[4] = G[18]; call_here(rt, ctx, 0x089BD5D4u); G[16] = frame.at(4u); G[5] = G[2] + 0x130u; G[4] = G[16]; call_here(rt, ctx, 0x08B88F44u); G[5] = G[17]; G[4] = G[19]; G[6] = G[16]; call_here(rt, ctx, 0x08B89124u); G[2] = 0x08D70000u; G[17] = 0x08D74FD0u; G[3] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[17]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x2u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[3] = word(rt, frame.at(0xCu)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[17]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[3] = word(rt, frame.at(0x8u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[17]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[19]; G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x08A314B0 (a0 = the object): 0x08B31B3C(0x08D69170, sp+0x14, 0x80) looks the text up. On a hit the text is formatted at sp+0xC
// (0x08B85EB8 with sp+0x14 and sp+3) and the pending handle is sp+0x10; on a miss it is formatted at sp+4 with 0x08C8E67C and sp+2, and the
// pending handle is sp+8. Then 0x08A6D2D4 and 0x08A5B9EC take the pending handle, the object's own handle is released (0x08A5BAD8) when it is
// not the pending one, and the text is released (0x08B60804, and 0x08B8542C with the out slot when no one is left).
void func_08A314B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0xB0u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xACu}, {18u, 0xA8u}, {17u, 0xA4u}, {16u, 0xA0u}});
    ctx.gpr[18] = object;
    ctx.gpr[17] = frame.at(0x14u);
    // Releases the text stored at `text_slot`: header = text - 0xC; unless it is the empty header 0x08D74FD0, its count drops and the
    // header is freed (0x08B8542C with the out slot) when none is left.
    auto release_text = [&](u32 text_slot, u32 out_slot) {
        const u32 text = word(rt, frame.at(text_slot));
        const u32 header = text - 0xCu;
        ctx.gpr[2] = 0x08D74FD0u;
        ctx.gpr[16] = header;
        if (header != 0x08D74FD0u) {
            const u32 remaining = call_set(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(remaining) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(out_slot)});
        }
    };
    const u32 found = call_set(rt, ctx, 0x08B31B3Cu, {0x08D69170u, frame.at(0x14u), 0x80u});
    if (found != 0u) {
        const u32 text = frame.at(0xCu);
        ctx.gpr[16] = text;
        call_set(rt, ctx, 0x08B85EB8u, {text, frame.at(0x14u), frame.at(0x3u)});
        const u32 pending = frame.at(0x10u);
        ctx.gpr[17] = pending;
        call_set(rt, ctx, 0x08A6D2D4u, {pending, text});
        ctx.gpr[5] = word(rt, pending);
        if (object != pending) call_set(rt, ctx, 0x08A5BAD8u, {object, ctx.gpr[5]});
        call_set(rt, ctx, 0x08A5B9ECu, {pending});
        release_text(0xCu, 0x1u);
    } else {
        const u32 text = frame.at(0x4u);
        ctx.gpr[16] = text;
        const u32 pending = frame.at(0x8u);
        ctx.gpr[17] = pending;
        call_set(rt, ctx, 0x08B85EB8u, {text, 0x08C8E67Cu, frame.at(0x2u)});
        call_set(rt, ctx, 0x08A6D2D4u, {pending, text});
        ctx.gpr[5] = word(rt, pending);
        if (object != pending) call_set(rt, ctx, 0x08A5BAD8u, {object, ctx.gpr[5]});
        call_set(rt, ctx, 0x08A5B9ECu, {pending});
        release_text(0x4u, 0x0u);
    }
}
// 0x08A5AA18 (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CAFB60, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A5261C() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then 0x08B8850C(object, 0x08CF6F14, 0x08A5B788), 0x08B8A004(object, 0x08CF6F24, 0x08A5A828) and the two 8-byte pairs at
// 0x08C8EA64 (frame +0x10) and 0x08C8EA5C (frame +8), which 0x08C1EAC0(object, 0x08CAFB88, +0x10, +8) registers.
void func_08A5AA18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}, {17u, 0x24u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CAFB60u, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08A5261Cu, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A5B788u});
    call_set(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A5A828u});
    auto copy_pair = [&](u32 source, u32 slot) {
        put(rt, frame.at(slot), word(rt, source));
        put(rt, frame.at(slot + 0x4u), word(rt, source + 0x4u));
    };
    copy_pair(0x08C8EA64u, 0x10u);
    copy_pair(0x08C8EA5Cu, 0x8u);
    call_set(rt, ctx, 0x08C1EAC0u, {object, 0x08CAFB88u, frame.at(0x10u), frame.at(0x8u)});
}
void func_08A44E1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x24u), G[21]); G[20] = G[5]; G[19] = G[7]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[18] = G[4]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[19]); G[17] = G[2]; if (G[16] == 0u) { G[4] = 0x08CADDF4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); if (G[17] == G[2]) { G[3] = word(rt, G[18]); G[4] = G[18]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[16] = word(rt, G[19]); G[21] = G[2]; if (G[16] == 0u) { G[4] = 0x08CADDF4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = 0u; G[2] = word(rt, G[3] + 0xDCu); G[17] = frame.at(4u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[18]); G[16] = G[2]; G[2] = word(rt, G[3] + 0xD8u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[5] = G[16]; G[4] = G[21]; call_here(rt, ctx, 0x08B36170u); G[5] = G[2] == 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[5] = word(rt, frame.at(4u)); if (G[20] != G[17]) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[5] = 0u; call_here(rt, ctx, 0x08A97A6Cu); G[5] = word(rt, frame.at(0u)); if (G[20] != frame.at(0u)) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[21] = word(rt, frame.at(0x24u)); }  } }
void func_08A44F5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x24u), G[21]); G[20] = G[5]; G[19] = G[7]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[18] = G[4]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[19]); G[17] = G[2]; if (G[16] == 0u) { G[4] = 0x08CADDF4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); if (G[17] == G[2]) { G[3] = word(rt, G[18]); G[4] = G[18]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[16] = word(rt, G[19]); G[21] = G[2]; if (G[16] == 0u) { G[4] = 0x08CADDF4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = 0u; G[2] = word(rt, G[3] + 0xDCu); G[17] = frame.at(4u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[18]); G[16] = G[2]; G[2] = word(rt, G[3] + 0xD8u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[5] = G[16]; G[4] = G[21]; call_here(rt, ctx, 0x08B36170u); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[5] = word(rt, frame.at(4u)); if (G[20] != G[17]) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[5] = 1u; call_here(rt, ctx, 0x08A97A6Cu); G[5] = word(rt, frame.at(0u)); if (G[20] != frame.at(0u)) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[21] = word(rt, frame.at(0x24u)); }  } }
// 0x08A4AAA4 (a0 = the object, a1 = a count, a2 = a pointer to a handle): 0x08B85EB8(sp+0xC, 0x08CAEFD4, sp+2) formats the text. With a count
// above 0 the handle at *a2 is used (0x08CAED38 is reported when it is null): its vtable +0xC is called with (sp+8, handle), and the text at sp+8
// is released. Then 0x08B0E9B0(text) gives (v0, v1) to 0x08A83160 (sp+4); the object's own handle is released (0x08A5BAD8) when it is not sp+4,
// 0x08A5B9EC releases sp+4 and the text at sp+0xC is released.
void func_08A4AAA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 handle_slot = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x20u}, {18u, 0x18u}, {16u, 0x10u}, {19u, 0x1Cu}, {17u, 0x14u}});
    const u32 text = frame.at(0xCu);
    ctx.gpr[18] = text;
    ctx.gpr[19] = object;
    ctx.gpr[16] = ctx.gpr[5];
    ctx.gpr[17] = handle_slot;
    // Releases the text stored at `text_slot`: header = text - 0xC; unless it is the empty header 0x08D74FD0, its count drops and the
    // header is freed (0x08B8542C with the out slot) when none is left.
    auto release_text = [&](u32 text_slot, u32 out_slot) {
        const u32 stored = word(rt, frame.at(text_slot));
        const u32 header = stored - 0xCu;
        ctx.gpr[16] = header;
        if (header != 0x08D74FD0u) {
            const u32 remaining = call_set(rt, ctx, 0x08B60804u, {stored - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(remaining) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(out_slot)});
        }
    };
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CAEFD4u, frame.at(0x2u)});
    if (count > 0) {
        const u32 handle = word(rt, handle_slot);
        ctx.gpr[17] = handle;
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAED38u});
        const u32 vtable = word(rt, handle);
        ctx.gpr[3] = vtable;
        const u32 target = word(rt, vtable + 0xCu);
        ctx.gpr[16] = frame.at(0x8u);
        call_set(rt, ctx, target, {frame.at(0x8u), handle});
        call_set(rt, ctx, 0x08B855E0u, {text, frame.at(0x8u)});
        release_text(0x8u, 0x1u);
    }
    const u32 value = call_set(rt, ctx, 0x08B0E9B0u, {word(rt, text)});
    ctx.gpr[16] = frame.at(0x4u);
    call_set(rt, ctx, 0x08A83160u, {frame.at(0x4u), ctx.gpr[5], value, ctx.gpr[3]});
    ctx.gpr[5] = word(rt, frame.at(0x4u));
    if (object != frame.at(0x4u)) call_set(rt, ctx, 0x08A5BAD8u, {object, ctx.gpr[5]});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    release_text(0xCu, 0x0u);
}
void func_08A95378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x24u), G[21]); G[20] = G[5]; G[19] = G[7]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[18] = G[4]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[19]); G[17] = G[2]; if (G[16] == 0u) { G[4] = 0x08CB211Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); if (G[17] == G[2]) { G[3] = word(rt, G[18]); G[4] = G[18]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[16] = word(rt, G[19]); G[21] = G[2]; if (G[16] == 0u) { G[4] = 0x08CB211Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = 0u; G[2] = word(rt, G[3] + 0xDCu); G[17] = frame.at(4u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[18]); G[16] = G[2]; G[2] = word(rt, G[3] + 0xD8u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[5] = G[16]; G[4] = G[21]; call_here(rt, ctx, 0x08B36170u); G[5] = G[2] == 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[5] = word(rt, frame.at(4u)); if (G[20] != G[17]) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[5] = 0u; call_here(rt, ctx, 0x08A97A6Cu); G[5] = word(rt, frame.at(0u)); if (G[20] != frame.at(0u)) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[21] = word(rt, frame.at(0x24u)); }  } }
// 0x08AA0528 (a0 = the out pointer, a1 = an argument): 0x08B85EB8(sp+8, a1, sp+1) formats the text at sp+8; 0x08A69530 turns it into a handle,
// and the text is released (0x08B60804, and 0x08B8542C with sp+0 when none is left). With a handle, 0x08A9DD14(sp+0xC) and 0x08A85C88(sp+0x10)
// are called, the word at sp+0xC is looked up by 0x08A9BD30 (0x08CB277C is reported when it is null), and the entry it gives is used with
// 0x08A69B3C(sp+4, a1) and 0x08A7BFD0(entry, sp+0x10, sp+4); 0x08A69D68 finishes. A non-zero word at sp+0x10 goes through 0x08A855E8 and its
// result is stored at the out pointer. Then sp+0x10 and sp+0xC are released (0x08A5B9EC). Returns 1 when the store happened, else 0.
void func_08AA0528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {20u, 0x30u}, {31u, 0x38u}, {19u, 0x2Cu}, {17u, 0x24u}, {21u, 0x34u}, {18u, 0x28u}});
    ctx.gpr[20] = out;
    ctx.gpr[19] = argument;
    const u32 text = frame.at(0x8u);
    call_set(rt, ctx, 0x08B85EB8u, {text, argument, frame.at(0x1u)});
    const u32 handle = call_set(rt, ctx, 0x08A69530u, {text});
    ctx.gpr[17] = handle;
    // Releases the text stored at `text_slot`: header = text - 0xC; unless it is the empty header 0x08D74FD0, its count drops and the
    // header is freed (0x08B8542C with the out slot) when none is left.
    auto release_text = [&](u32 text_slot, u32 out_slot) {
        const u32 stored = word(rt, frame.at(text_slot));
        const u32 header = stored - 0xCu;
        ctx.gpr[16] = header;
        if (header != 0x08D74FD0u) {
            const u32 remaining = call_set(rt, ctx, 0x08B60804u, {stored - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(remaining) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(out_slot)});
        }
    };
    release_text(0x8u, 0x0u);
    u32 flag = 0u;
    if (handle != 0u) {
        call_set(rt, ctx, 0x08A9DD14u, {frame.at(0xCu)});
        call_set(rt, ctx, 0x08A85C88u, {frame.at(0x10u)});
        const u32 value = word(rt, frame.at(0xCu));
        if (value == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB277Cu});
        const u32 entry_slot = call_set(rt, ctx, 0x08A9BD30u, {value});
        const u32 entry = word(rt, entry_slot);
        ctx.gpr[17] = entry;
        if (entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2784u});
        ctx.gpr[16] = frame.at(0x4u);
        call_set(rt, ctx, 0x08A69B3Cu, {frame.at(0x4u), argument});
        call_set(rt, ctx, 0x08A7BFD0u, {entry, frame.at(0x10u), frame.at(0x4u)});
        call_set(rt, ctx, 0x08A69D68u, {frame.at(0x4u)});
        const u32 pending = word(rt, frame.at(0x10u));
        if (pending != 0u) {
            flag = 1u;
            const u32 stored = call_set(rt, ctx, 0x08A855E8u, {pending});
            put(rt, out, stored);
        }
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    }
    ctx.gpr[2] = flag;
}
// 0x08B0F264 (a0 = the destination, a1 and a2 as given, a3 = a pair, t0 = a block, t1 = a byte): 0x08B0CE58 runs with the arguments as they came,
// then 0x08B0DC34(sp) and 0x08B0EA48(sp, a1) give a record. With a record, the pair goes to sp+0x120, the byte to sp+0x10C, record+0x7C is
// zeroed and 0x08B0DE84(record, a2) runs; the block's two 8-byte pairs go to record+0x6C and +0x74 when non-zero; 0x08B0DE3C(record) runs,
// 0x30 bytes from record+0xA8 and 12 bytes from record+0xD8 are copied to the destination, and 0x08B0EA58 finishes. Then 0x08B0DCA8(sp)
// runs and the destination is returned.
void func_08B0F264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4];
    const u32 a1_in = ctx.gpr[5];
    const u32 a2_in = ctx.gpr[6];
    const u32 pair = ctx.gpr[7];
    const u32 block = ctx.gpr[8];
    const u32 flag_byte = ctx.gpr[9] & 0xFFu;
    GuestFrame frame(ctx, 0x150u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x148u}, {21u, 0x144u}, {20u, 0x140u}, {19u, 0x13Cu}, {18u, 0x138u}, {17u, 0x134u}, {16u, 0x130u}});
    ctx.gpr[21] = dest;
    ctx.gpr[20] = a2_in;
    ctx.gpr[19] = flag_byte;
    ctx.gpr[18] = pair;
    ctx.gpr[17] = block;
    ctx.gpr[16] = a1_in;
    call_here(rt, ctx, 0x08B0CE58u);
    call_set(rt, ctx, 0x08B0DC34u, {frame.at(0u)});
    const u32 record = call_set(rt, ctx, 0x08B0EA48u, {frame.at(0u), a1_in});
    ctx.gpr[16] = record;
    if (record != 0u) {
        const u32 pair_low = word(rt, pair);
        const u32 pair_high = word(rt, pair + 4u);
        put(rt, frame.at(0x124u), pair_high);
        put(rt, frame.at(0x120u), pair_low);
        store8(frame.at(0x10Cu), flag_byte);
        store8(frame.at(0x128u), 0u);
        put(rt, record + 0x7Cu, 0u);
        call_set(rt, ctx, 0x08B0DE84u, {record, a2_in});
        const u32 first = word(rt, block);
        if (first != 0u) {
            put(rt, record + 0x6Cu, first);
            put(rt, record + 0x70u, word(rt, block + 4u));
        }
        const u32 second = word(rt, block + 8u);
        if (second != 0u) {
            put(rt, record + 0x74u, second);
            put(rt, record + 0x78u, word(rt, block + 0xCu));
        }
        call_set(rt, ctx, 0x08B0DE3Cu, {record});
        // Three 16-byte blocks from record+0xA8, then a 12-byte tail from record+0xD8.
        const u32 end = record + 0xD8u;
        u32 source = record + 0xA8u;
        u32 out = dest;
        do {
            const u32 w0 = word(rt, source);
            const u32 w1 = word(rt, source + 0x4u);
            const u32 w2 = word(rt, source + 0x8u);
            const u32 w3 = word(rt, source + 0xCu);
            put(rt, out, w0);
            put(rt, out + 0x4u, w1);
            put(rt, out + 0x8u, w2);
            put(rt, out + 0xCu, w3);
            source += 0x10u;
            out += 0x10u;
        } while (source != end);
        const u32 tail_8 = word(rt, end + 0x8u);
        const u32 tail_0 = word(rt, end);
        const u32 tail_4 = word(rt, end + 0x4u);
        put(rt, out + 0x8u, tail_8);
        put(rt, out, tail_0);
        put(rt, out + 0x4u, tail_4);
        ctx.gpr[4] = record;
        ctx.gpr[5] = tail_4;
        ctx.gpr[6] = end;
        ctx.gpr[7] = out;
        ctx.gpr[8] = end;
        call_here(rt, ctx, 0x08B0EA58u);
    }
    call_set(rt, ctx, 0x08B0DCA8u, {frame.at(0u)});
    ctx.gpr[2] = dest;
}
// 0x0881D994 (a0 = the object, a1 = a base): 0x08A98A70 runs first; then for each of the 100 slots 0x0881ACA0(base, slot) gives an entry whose
// half-word id is used: 0x089300C0(id) gives a key (v0, v1), and 0x0881A8C0(base, slot, key, byte at entry+2) gives a record. The object's word
// +0x14 is the slot pointer (0x08A5BB7C is reported when the object's word is null). 0x0884CD28(sp, key, byte, record) runs, then either
// 0x08B8A03C(slot, word, sp) or 0x08A76ABC(word, sp) and a store of the slot's word + 4 follow, and 0x08A5B9EC releases sp. Returns the object.
void func_0881D994(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 base = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x34u}, {30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[30] = object;
    ctx.gpr[22] = base;
    ctx.gpr[23] = 0x64u;
    call_here(rt, ctx, 0x08A98A70u);
    for (u32 slot = 0; slot < 0x64u; ++slot) {
        ctx.gpr[20] = slot;
        const u32 entry_ptr = call_set(rt, ctx, 0x0881ACA0u, {base, slot});
        const u32 id = load16(entry_ptr);
        if (id == 0u) continue;
        const u32 key = call_set(rt, ctx, 0x089300C0u, {id});
        const u32 key_high = ctx.gpr[3];
        ctx.gpr[8] = load8(entry_ptr + 0x2u);
        ctx.gpr[4] = base;
        ctx.gpr[6] = key;
        ctx.gpr[7] = key_high;
        ctx.gpr[18] = key;
        ctx.gpr[19] = key_high;
        call_here(rt, ctx, 0x0881A8C0u);
        const u32 record = ctx.gpr[2];
        ctx.gpr[21] = record;
        const u32 object_entry = word(rt, object);
        ctx.gpr[3] = 0x08CA0000u;
        if (object_entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99264u});
        const u32 slot_ptr = object_entry + 0x14u;
        ctx.gpr[8] = load8(entry_ptr + 0x2u);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[6] = key;
        ctx.gpr[7] = key_high;
        ctx.gpr[9] = record;
        call_here(rt, ctx, 0x0884CD28u);
        u32 high = word(rt, slot_ptr + 0x4u);
        const u32 next_word = word(rt, slot_ptr + 0x8u);
        ctx.gpr[4] = slot_ptr;
        ctx.gpr[5] = high;
        ctx.gpr[6] = frame.at(0u);
        if (high == next_word) {
            call_here(rt, ctx, 0x08B8A03Cu);
        } else {
            ctx.gpr[4] = high;
            ctx.gpr[5] = frame.at(0u);
            if (high != 0u) {
                call_here(rt, ctx, 0x08A76ABCu);
                high = word(rt, slot_ptr + 0x4u);
            }
            put(rt, slot_ptr + 0x4u, high + 0x4u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[2] = object;
}
// 0x0881DB64 (a0 = the object, a1 = a base): 0x08A98A70 runs first; then for each of the 100 slots 0x0881ACB0(base, slot) gives an entry whose
// half-word id is used: 0x089300C0(id) gives a key (v0, v1), and 0x0881A8C0(base, slot, key, byte at entry+2) gives a record. The object's word
// +0x14 is the slot pointer (0x08A5BB7C is reported when the object's word is null). 0x0884CD28(sp, key, byte, record) runs, then either
// 0x08B8A03C(slot, word, sp) or 0x08A76ABC(word, sp) and a store of the slot's word + 4 follow, and 0x08A5B9EC releases sp. Returns the object.
void func_0881DB64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 base = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x34u}, {30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[30] = object;
    ctx.gpr[22] = base;
    ctx.gpr[23] = 0x64u;
    call_here(rt, ctx, 0x08A98A70u);
    for (u32 slot = 0; slot < 0x64u; ++slot) {
        ctx.gpr[20] = slot;
        const u32 entry_ptr = call_set(rt, ctx, 0x0881ACB0u, {base, slot});
        const u32 id = load16(entry_ptr);
        if (id == 0u) continue;
        const u32 key = call_set(rt, ctx, 0x089300C0u, {id});
        const u32 key_high = ctx.gpr[3];
        ctx.gpr[8] = load8(entry_ptr + 0x2u);
        ctx.gpr[4] = base;
        ctx.gpr[6] = key;
        ctx.gpr[7] = key_high;
        ctx.gpr[18] = key;
        ctx.gpr[19] = key_high;
        call_here(rt, ctx, 0x0881A8C0u);
        const u32 record = ctx.gpr[2];
        ctx.gpr[21] = record;
        const u32 object_entry = word(rt, object);
        ctx.gpr[3] = 0x08CA0000u;
        if (object_entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99264u});
        const u32 slot_ptr = object_entry + 0x14u;
        ctx.gpr[8] = load8(entry_ptr + 0x2u);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[6] = key;
        ctx.gpr[7] = key_high;
        ctx.gpr[9] = record;
        call_here(rt, ctx, 0x0884CD28u);
        u32 high = word(rt, slot_ptr + 0x4u);
        const u32 next_word = word(rt, slot_ptr + 0x8u);
        ctx.gpr[4] = slot_ptr;
        ctx.gpr[5] = high;
        ctx.gpr[6] = frame.at(0u);
        if (high == next_word) {
            call_here(rt, ctx, 0x08B8A03Cu);
        } else {
            ctx.gpr[4] = high;
            ctx.gpr[5] = frame.at(0u);
            if (high != 0u) {
                call_here(rt, ctx, 0x08A76ABCu);
                high = word(rt, slot_ptr + 0x4u);
            }
            put(rt, slot_ptr + 0x4u, high + 0x4u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[2] = object;
}
void func_08C27E30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = frame.at(0xCu); G[5] = 2u; G[19] = G[4]; G[4] = G[21]; G[20] = frame.at(4u); call_here(rt, ctx, 0x08A98C1Cu); G[5] = 4u; G[2] = word(rt, frame.at(0xCu)); G[4] = 0x18u; G[17] = word(rt, G[19] + 0x24u); G[18] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CB6B88u; G[17] += 0x10u; G[5] = G[17]; put(rt, G[16], G[2]); G[4] = G[16] + 0x14u; G[17] = frame.at(8u); call_here(rt, ctx, 0x08A6972Cu); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, G[19] + 0x24u); G[18] = word(rt, G[2] + 0x14u); G[4] = 0x08CB1358u; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, frame.at(0xCu)); G[3] = word(rt, G[18]); G[4] = G[20]; G[16] = word(rt, G[2] + 0x14u); G[17] = word(rt, G[3] + 0x1Cu); call_here(rt, ctx, 0x08A76AA0u); G[16] += 4u; G[4] = G[18]; G[5] = G[16]; G[6] = G[20]; call_here(rt, ctx, G[17]); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[19] + 4u; G[4] = G[2]; if (G[2] != G[21]) { G[5] = word(rt, frame.at(0xCu)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = word(rt, G[19] + 0x24u); call_here(rt, ctx, 0x08B5F16Cu); put(rt, G[19] + 0x24u, G[2]); G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x0897FFA4 (a0 = the object, a2 = a mode, a3 = a pointer): mode 0 takes a handle from 0x0897E844(sp+0xC) and passes it to 0x0897E2C8; the
// result goes with sp+0x10 to 0x08A6D2D4, the object's handle is released (0x08A5BAD8) when it is not sp+0x10, then sp+0x10 and sp+0xC are
// released (0x08A5B9EC). Mode 1 takes sp+8 from 0x0897E844; the word at the pointer is the entry and its word is a method, called (+0xC) with
// (sp+4, entry); 0x0897E6A4(handle, sp+4) follows, sp+4 is released (0x08B60804, 0x08B8542C) and sp+8 is released (0x08A5B9EC). Any other mode
// returns 1.
void func_0897FFA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 pointer = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x30u}, {16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}});
    ctx.gpr[17] = object;
    ctx.gpr[16] = pointer;
    if (mode == 0u) {
        const u32 slot = frame.at(0xCu);
        ctx.gpr[18] = slot;
        call_set(rt, ctx, 0x0897E844u, {slot, ctx.gpr[5]});
        const u32 handle = word(rt, slot);
        ctx.gpr[16] = handle;
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3400u});
        const u32 handle_result = call_set(rt, ctx, 0x0897E2C8u, {handle});
        const u32 pending = frame.at(0x10u);
        ctx.gpr[16] = pending;
        call_set(rt, ctx, 0x08A6D2D4u, {pending, handle_result});
        ctx.gpr[5] = word(rt, pending);
        if (object != pending) call_set(rt, ctx, 0x08A5BAD8u, {object, ctx.gpr[5]});
        call_set(rt, ctx, 0x08A5B9ECu, {pending});
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
    } else {
        ctx.gpr[2] = 1u;
        if (mode == 1u) {
            const u32 slot = frame.at(0x8u);
            ctx.gpr[19] = slot;
            call_set(rt, ctx, 0x0897E844u, {slot, ctx.gpr[5]});
            const u32 handle = word(rt, slot);
            ctx.gpr[18] = handle;
            if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3400u});
            const u32 entry = word(rt, pointer);
            ctx.gpr[17] = entry;
            if (entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3390u});
            const u32 table = word(rt, entry);
            ctx.gpr[3] = table;
            ctx.gpr[16] = frame.at(0x4u);
            const u32 method = word(rt, table + 0xCu);
            call_set(rt, ctx, method, {frame.at(0x4u), entry});
            call_set(rt, ctx, 0x0897E6A4u, {handle, frame.at(0x4u)});
            const u32 text = word(rt, frame.at(0x4u));
            const u32 header = text - 0xCu;
            ctx.gpr[2] = 0x08D74FD0u;
            ctx.gpr[16] = header;
            if (header != 0x08D74FD0u) {
                const u32 remaining = call_set(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
                if (static_cast<s32>(remaining) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
            }
            call_set(rt, ctx, 0x08A5B9ECu, {slot});
        }
    }
}
// 0x089E30BC (a0 = the object, a2 = a mode, a3 = a pointer): mode 0 takes a handle from 0x089E1104(sp+0xC), passes it to 0x089DFA30 and the
// result with sp+8 to 0x08A6D2D4; the object's handle is released (0x08A5BAD8) when it is not sp+8, then sp+8 and sp+0xC are released (0x08A5B9EC).
// Mode 1 takes sp+0xC from 0x089E1104; the word at the pointer is the entry and its word is a method, called (+0xC) with (sp+4, entry);
// 0x089E2F88(handle, sp+4) follows, sp+4 is released (0x08B60804, 0x08B8542C) and sp+0xC is released (0x08A5B9EC). Any other mode returns 1.
void func_089E30BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 pointer = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x20u}, {16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}});
    ctx.gpr[17] = object;
    ctx.gpr[16] = pointer;
    if (mode == 0u) {
        const u32 slot = frame.at(0xCu);
        ctx.gpr[18] = slot;
        call_set(rt, ctx, 0x089E1104u, {slot, ctx.gpr[5]});
        const u32 handle = word(rt, slot);
        ctx.gpr[16] = handle;
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA77A4u});
        const u32 handle_result = call_set(rt, ctx, 0x089DFA30u, {handle});
        const u32 pending = frame.at(0x8u);
        ctx.gpr[16] = pending;
        call_set(rt, ctx, 0x08A6D2D4u, {pending, handle_result});
        ctx.gpr[5] = word(rt, pending);
        if (object != pending) call_set(rt, ctx, 0x08A5BAD8u, {object, ctx.gpr[5]});
        call_set(rt, ctx, 0x08A5B9ECu, {pending});
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
    } else {
        ctx.gpr[2] = 1u;
        if (mode == 1u) {
            const u32 slot = frame.at(0xCu);
            ctx.gpr[19] = slot;
            call_set(rt, ctx, 0x089E1104u, {slot, ctx.gpr[5]});
            const u32 handle = word(rt, slot);
            ctx.gpr[18] = handle;
            if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA77A4u});
            const u32 entry = word(rt, pointer);
            ctx.gpr[17] = entry;
            if (entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7770u});
            const u32 table = word(rt, entry);
            ctx.gpr[3] = table;
            ctx.gpr[16] = frame.at(0x4u);
            const u32 method = word(rt, table + 0xCu);
            call_set(rt, ctx, method, {frame.at(0x4u), entry});
            call_set(rt, ctx, 0x089E2F88u, {handle, frame.at(0x4u)});
            const u32 text = word(rt, frame.at(0x4u));
            const u32 header = text - 0xCu;
            ctx.gpr[2] = 0x08D74FD0u;
            ctx.gpr[16] = header;
            if (header != 0x08D74FD0u) {
                const u32 remaining = call_set(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
                if (static_cast<s32>(remaining) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
            }
            call_set(rt, ctx, 0x08A5B9ECu, {slot});
        }
    }
}
// 0x089C8EE0 (a0 unused, a2 = a mode, a3 = a pointer to two entries): only mode 2 does anything (other modes return 2). 0x089C5850(sp+0xC) gives
// a handle; the first entry (word at the pointer) has its method (+0xC) called with (sp+8, entry), the second (word at pointer+4) with (sp+4, entry)
// (0x08CA6304 is reported for a null entry, 0x08CA63A0 for a null handle); 0x089C8C70(handle, sp+8, sp+4) follows, sp+4 and sp+8 are released
// (0x08B60804, 0x08B8542C) and sp+0xC is released (0x08A5B9EC).
void func_089C8EE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[6];
    const u32 pointer = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}});
    ctx.gpr[2] = 2u;
    ctx.gpr[17] = pointer;
    // Releases the text stored at `text_slot`: header = text - 0xC; unless it is the empty header 0x08D74FD0, its count drops and the
    // header is freed (0x08B8542C with the out slot) when none is left.
    auto release_text = [&](u32 text_slot, u32 out_slot) {
        const u32 text = word(rt, frame.at(text_slot));
        const u32 header = text - 0xCu;
        ctx.gpr[16] = header;
        if (header != 0x08D74FD0u) {
            const u32 remaining = call_set(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(remaining) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(out_slot)});
        }
    };
    if (mode == 2u) {
        const u32 slot = frame.at(0xCu);
        ctx.gpr[20] = slot;
        call_set(rt, ctx, 0x089C5850u, {slot, ctx.gpr[5]});
        const u32 handle = word(rt, slot);
        ctx.gpr[18] = handle;
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA63A0u});
        const u32 first = word(rt, pointer);
        ctx.gpr[16] = first;
        if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6304u});
        const u32 first_table = word(rt, first);
        ctx.gpr[3] = first_table;
        const u32 first_pending = frame.at(0x8u);
        ctx.gpr[19] = first_pending;
        call_set(rt, ctx, word(rt, first_table + 0xCu), {first_pending, first});
        const u32 second = word(rt, pointer + 0x4u);
        ctx.gpr[17] = second;
        if (second == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6304u});
        const u32 second_table = word(rt, second);
        ctx.gpr[3] = second_table;
        const u32 second_pending = frame.at(0x4u);
        ctx.gpr[16] = second_pending;
        call_set(rt, ctx, word(rt, second_table + 0xCu), {second_pending, second});
        call_set(rt, ctx, 0x089C8C70u, {handle, first_pending, second_pending});
        release_text(0x4u, 0x1u);
        release_text(0x8u, 0x0u);
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
    }
}
void func_089A4DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xB0u); put(rt, frame.at(0xA0u), G[31]); put(rt, frame.at(0x9Cu), G[19]); put(rt, frame.at(0x98u), G[18]); put(rt, frame.at(0x94u), G[17]); put(rt, frame.at(0x90u), G[16]); G[2] = 0x08D70000u; G[19] = frame.at(0x10u); G[18] = G[4]; G[4] = word(rt, 0x08D69524u); call_here(rt, ctx, 0x08B49634u); G[4] = G[18]; G[17] = G[2]; call_here(rt, ctx, 0x089BD608u); G[5] = G[2]; G[4] = frame.at(0xCu); call_here(rt, ctx, 0x089B3560u); G[16] = word(rt, frame.at(0xCu)); G[4] = frame.at(8u); G[5] = G[18] + 0x130u; call_here(rt, ctx, 0x08B88F44u); G[9] = word(rt, frame.at(8u)); G[6] = 0x08CA4EE8u; G[7] = G[16]; G[8] = G[17]; G[4] = G[19]; G[5] = 0x80u; call_here(rt, ctx, 0x08B3767Cu); G[4] = word(rt, frame.at(8u)); G[2] = 0x08D70000u; G[17] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[17]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } G[4] = word(rt, frame.at(0xCu)); G[16] = G[4] - 0xCu; if (G[16] != G[17]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } G[16] = frame.at(4u); G[17] = G[18] + 0x150u; G[4] = G[16]; call_here(rt, ctx, 0x089F0AA4u); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18] + 0x150u); if (G[16] == 0u) { G[4] = 0x08CA4D10u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[19]; call_here(rt, ctx, 0x089F0AF4u); G[19] = word(rt, frame.at(0x9Cu)); G[18] = word(rt, frame.at(0x98u)); G[17] = word(rt, frame.at(0x94u)); G[16] = word(rt, frame.at(0x90u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_303
} // namespace gt::game

#define HOT303(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_303::name, gt::ReturnKind::kind)
HOT303(0x0899C0C4u, func_0899C0C4, Word);
// HOT303(0x089B4614u, func_089B4614, Word);  // no comparable synthetic case yet
HOT303(0x08A314B0u, func_08A314B0, Word);
HOT303(0x08A5AA18u, func_08A5AA18, Word);
// HOT303(0x08A44E1Cu, func_08A44E1C, Word);  // no comparable synthetic case yet
// HOT303(0x08A44F5Cu, func_08A44F5C, Word);  // no comparable synthetic case yet
HOT303(0x08A4AAA4u, func_08A4AAA4, Word);
// HOT303(0x08A95378u, func_08A95378, Word);  // no comparable synthetic case yet
HOT303(0x08AA0528u, func_08AA0528, Word);
HOT303(0x08B0F264u, func_08B0F264, Word);
HOT303(0x0881D994u, func_0881D994, Word);
HOT303(0x0881DB64u, func_0881DB64, Word);
// HOT303(0x08C27E30u, func_08C27E30, Word);  // no comparable synthetic case yet
HOT303(0x0897FFA4u, func_0897FFA4, Word);
HOT303(0x089E30BCu, func_089E30BC, Word);
HOT303(0x089C8EE0u, func_089C8EE0, Word);
// HOT303(0x089A4DB8u, func_089A4DB8, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
