// Hot batch 294: seventy-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (a cursor step, a masked byte unpack, wrapped searches, list builders and a path string).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_294 {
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

void func_08927D14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); G[17] = G[5]; G[16] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x089273D8u); G[4] = G[2]; G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 0xCu); G[5] = 1u; call_here(rt, ctx, G[2]); bool go = G[2] != 0u; if (!go) { G[4] = G[16]; call_here(rt, ctx, 0x089273D8u); G[4] = G[2]; G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 0xCu); G[5] = 64u; call_here(rt, ctx, G[2]); go = G[2] != 0u; } if (go) { G[2] = word(rt, G[16] + 0x1FB0u); if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[16]; call_here(rt, ctx, 0x089273D8u); G[4] = G[2]; G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 0xCu); G[5] = 64u; call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 8u); if (G[2] != 0u) G[3] -= 1u; else G[3] += 1u; put(rt, G[17] + 8u, G[3]); G[4] = word(rt, G[17] + 4u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[4]) ? 1u : 0u; if (G[2] == 0u) put(rt, G[17] + 8u, 0u); else if (static_cast<std::int32_t>(G[3]) < 0) { G[2] = G[4] - 1u; put(rt, G[17] + 8u, G[2]); } G[4] = G[16]; call_here(rt, ctx, 0x089273D8u); G[4] = G[2]; G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 0xCu); G[5] = 64u; call_here(rt, ctx, G[2]); G[7] = G[2]; G[4] = G[16]; G[5] = G[17]; G[6] = 0u; call_here(rt, ctx, 0x08927BE4u); if (G[2] != 0u) { G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089274C8u); } store8(G[16] + 0x1FCDu, 0u); put(rt, G[16] + 0x1FC8u, 0u); store8(G[16] + 0x1FCCu, 0u); G[2] = word(rt, G[17] + 8u); put(rt, G[17] + 0xCu, G[2]); } } G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }
void func_089396F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { bool tail = false; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x0u), G[16]); G[18] = G[5] + 1u; G[17] = G[6]; G[3] = load8(G[5]); G[2] = word(rt, G[4] + 4u); G[7] = G[3] >> 6; G[16] = word(rt, G[2] + 0x18u); G[5] = G[3] & 0x3Fu; if (G[7] == 1u) { G[4] = G[6]; G[5] = G[18]; G[6] = G[16]; tail = true; } else if (G[7] == 2u) { call_here(rt, ctx, 0x089396D8u); G[5] = G[2]; G[4] = G[17]; G[6] = G[16]; call_here(rt, ctx, 0x08B79A88u); G[2] = static_cast<std::int32_t>(G[16]) < 0 ? 1u : 0u; G[3] = G[16] + 7u; if (G[2] == 0u) G[3] = G[16]; G[3] = sra(G[3], 3); G[2] = G[16] & 7u; G[7] = G[18] + G[3]; G[2] = G[2] != 0u ? 1u : 0u; G[7] += G[2]; if (static_cast<std::int32_t>(G[16]) > 0) { G[6] = 0u; do { G[2] = static_cast<std::int32_t>(G[6]) < 0 ? 1u : 0u; G[3] = G[6] + 7u; if (G[2] == 0u) G[3] = G[6]; G[4] = sra(G[6], 31); G[3] = sra(G[3], 3); G[4] >>= 29; G[3] = G[18] + G[3]; G[5] = load8(G[3]); G[2] = G[6] + G[4]; G[2] &= 7u; G[2] -= G[4]; G[5] = sra(G[5], G[2] & 31u); G[5] &= 1u; G[3] = G[17] + G[6]; G[6] += 1u; if (G[5] != 0u) { G[2] = load8(G[7]); G[7] += 1u; store8(G[3], G[2]); } } while (G[16] != G[6]); } } else if (G[7] == 0u) { call_here(rt, ctx, 0x089396D8u); G[5] = G[2]; G[4] = G[17]; G[6] = G[16]; tail = true; } G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail) jump(ctx, 0x08B79A88u); } }
// 0x089E7D1C (a0 = the object, a1 = a count (s3); v0 = 1 when an entry was taken over, else 0): s4 = 0x089E4EA0(object) and s0 = 0x089E4EC8(object) first.
// The loop walks s0: while it is not above -1 (signed) and the count is positive, s0 + 1 against the object's word at +0x158 is the limit — reaching it either
// restarts at -1 or, with bit 1 of the object's +0x150 set, at 0. A negative s0 restarts the loop. Otherwise 0x089E4DE0(object, s4, s0) gives an entry which
// 0x089E6C80(object, entry) filters (nonzero continues) and 0x089E7520(object, entry) accepts (0 continues); an accepted one drops the count by one, and when
// 0x089E4EC8(object) answers that same s0 the walk restarts at -1. With the count spent the last s0, when valid, goes through 0x089E4DE0 and 0x089E7C4C(object, entry).
void func_089E7D1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {16u, 0x0u}, {18u, 0x8u}});
    u32 remaining = ctx.gpr[5];
    ctx.gpr[19] = remaining;
    ctx.gpr[17] = self;
    const u32 span = call_set(rt, ctx, 0x089E4EA0u, {self});
    ctx.gpr[20] = span;
    u32 index = call_set(rt, ctx, 0x089E4EC8u, {self});
    ctx.gpr[16] = index;
    u32 result = 0u;
    for (;;) {
        const bool valid = static_cast<s32>(index) >= 0;
        if (static_cast<s32>(remaining) <= 0) {
            if (valid) {
                const u32 entry = call_set(rt, ctx, 0x089E4DE0u, {self, span, index});
                call_set(rt, ctx, 0x089E7C4Cu, {self, entry});
                result = 1u;
            }
            break;
        }
        if (!valid) break;
        const u32 limit = word(rt, self + 0x158u);
        index += 1u;
        ctx.gpr[16] = index;
        if (index == limit) {
            if ((word(rt, self + 0x150u) & 2u) == 0u) {
                index = 0xFFFFFFFFu;
                ctx.gpr[16] = index;
                continue;
            }
            index = 0u;
            ctx.gpr[16] = index;
        } else if (static_cast<s32>(index) < 0) {
            continue;
        }
        const u32 entry = call_set(rt, ctx, 0x089E4DE0u, {self, span, index});
        ctx.gpr[18] = entry;
        if (call_set(rt, ctx, 0x089E6C80u, {self, entry}) != 0u) continue;
        if (call_set(rt, ctx, 0x089E7520u, {self, entry}) == 0u) continue;
        remaining -= 1u;
        ctx.gpr[19] = remaining;
        const u32 now = call_set(rt, ctx, 0x089E4EC8u, {self});
        if (now == index) {
            index = 0xFFFFFFFFu;
            ctx.gpr[16] = index;
        }
    }
    ctx.gpr[2] = result;
}
// 0x089E7F74 (a0 = the object, a1 = a count (s3); v0 = 1 when an entry was taken over, else 0): s0 = 0x089E4EA0(object) and s4 = 0x089E4EC8(object) first.
// The loop walks s0: while it is not above -1 (signed) and the count is positive, s0 + 1 against the object's word at +0x154 is the limit — reaching it either
// restarts at -1 or, with bit 1 of the object's +0x150 set, at 0. A negative s0 restarts the loop. Otherwise 0x089E4DE0(object, s0, s4) gives an entry which
// 0x089E6C80(object, entry) filters (nonzero continues) and 0x089E7520(object, entry) accepts (0 continues); an accepted one drops the count by one, and when
// 0x089E4EA0(object) answers that same s0 the walk restarts at -1. With the count spent the last s0, when valid, goes through 0x089E4DE0 and 0x089E7C4C(object, entry).
void func_089E7F74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {16u, 0x0u}, {18u, 0x8u}});
    u32 remaining = ctx.gpr[5];
    ctx.gpr[19] = remaining;
    ctx.gpr[17] = self;
    u32 index = call_set(rt, ctx, 0x089E4EA0u, {self});
    ctx.gpr[16] = index;
    const u32 span = call_set(rt, ctx, 0x089E4EC8u, {self});
    ctx.gpr[20] = span;
    u32 result = 0u;
    for (;;) {
        const bool valid = static_cast<s32>(index) >= 0;
        if (static_cast<s32>(remaining) <= 0) {
            if (valid) {
                const u32 entry = call_set(rt, ctx, 0x089E4DE0u, {self, index, span});
                call_set(rt, ctx, 0x089E7C4Cu, {self, entry});
                result = 1u;
            }
            break;
        }
        if (!valid) break;
        const u32 limit = word(rt, self + 0x154u);
        index += 1u;
        ctx.gpr[16] = index;
        if (index == limit) {
            if ((word(rt, self + 0x150u) & 2u) == 0u) {
                index = 0xFFFFFFFFu;
                ctx.gpr[16] = index;
                continue;
            }
            index = 0u;
            ctx.gpr[16] = index;
        } else if (static_cast<s32>(index) < 0) {
            continue;
        }
        const u32 entry = call_set(rt, ctx, 0x089E4DE0u, {self, index, span});
        ctx.gpr[18] = entry;
        if (call_set(rt, ctx, 0x089E6C80u, {self, entry}) != 0u) continue;
        if (call_set(rt, ctx, 0x089E7520u, {self, entry}) == 0u) continue;
        remaining -= 1u;
        ctx.gpr[19] = remaining;
        const u32 now = call_set(rt, ctx, 0x089E4EA0u, {self});
        if (now == index) {
            index = 0xFFFFFFFFu;
            ctx.gpr[16] = index;
        }
    }
    ctx.gpr[2] = result;
}
// 0x08A42370 (a0 = the object, a1 = a source, a2 / a3 = two values passed on; returns a0): the object's first word is set to the link
// 0x08D74FDC (the sentinel 0x08D74FD0 + 0xC). Then, for each index below the count 0x08A40BF8(source) returns: 0x08A41258 fills a pointer
// (frame+4), a null pointer is reported through 0x08A5BB7C, 0x08A425E4 works on that pointer with a2 / a3, and 0x08B89054 on the object and
// frame+8. A node in frame+8 that is not the sentinel goes through 0x08B60804 and, when that returns 0 or less, 0x08B8542C. 0x08A5B9EC
// closes each index.
void func_08A42370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];
    const u32 sentinel = 0x08D74FD0u;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x34u}, {16u, 0x10u}});
    put(rt, self, sentinel + 0xCu);
    u32 index = 0u;
    for (;;) {
        const u32 count = call_set(rt, ctx, 0x08A40BF8u, {source});
        const u32 current = index;
        index += 1u;
        if (static_cast<s32>(current) >= static_cast<s32>(count)) break;
        call_set(rt, ctx, 0x08A41258u, {frame.at(4u), source, current});
        const u32 pointer = word(rt, frame.at(4u));
        if (pointer == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADBFCu});
        call_set(rt, ctx, 0x08A425E4u, {frame.at(8u), pointer, arg2, arg3});
        call_set(rt, ctx, 0x08B89054u, {self, frame.at(8u)});
        const u32 node = word(rt, frame.at(8u));
        const u32 cell = node - 0xCu;
        if (cell != sentinel) {
            const u32 released = call_set(rt, ctx, 0x08B60804u, {node - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(released) <= 0) call_set(rt, ctx, 0x08B8542Cu, {cell, frame.at(0u)});
        }
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    }
    ctx.gpr[2] = self;
}

// 0x08A4B700 (a0 = the object, a1 = a count, a2 = a pair of pointers): returns at once when the count is below 2. Otherwise it calls the
// virtual slot +0xC of each pointer's object in the pair (frame+8 and frame+0xC are their out words), passes the two results through
// 0x08B0EFAC and 0x08A85B1C, calls 0x08A5BAD8 when the object is not the frame+4 pointer, and closes the way 0x08A42370 does (0x08A5B9EC,
// then 0x08B60804 / 0x08B8542C on the sentinel-linked nodes). A null pointer is reported through 0x08A5BB7C. The count test leaves 1 in a1.
void func_08A4B700(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 pair = ctx.gpr[6];
    const u32 sentinel = 0x08D74FD0u;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x1Cu}, {16u, 0x10u}});
    const bool short_count = static_cast<s32>(count) < 2;
    ctx.gpr[5] = short_count ? 1u : 0u;
    if (short_count) return;

    const u32 first = word(rt, pair);
    if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAED38u});
    const u32 first_slot = word(rt, word(rt, first) + 0xCu);
    ctx.gpr[2] = first_slot;
    call_set(rt, ctx, first_slot, {frame.at(8u), first});

    const u32 second = word(rt, pair + 4u);
    if (second == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAED38u});
    const u32 second_slot = word(rt, word(rt, second) + 0xCu);
    ctx.gpr[2] = second_slot;
    call_set(rt, ctx, second_slot, {frame.at(0xCu), second});

    const u32 combined = call_set(rt, ctx, 0x08B0EFACu, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu))});
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(4u), combined});
    if (self != frame.at(4u)) call_set(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(4u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});

    const u32 tail_a = word(rt, frame.at(0xCu));
    const u32 cell_a = tail_a - 0xCu;
    if (cell_a != sentinel) {
        const u32 released = call_set(rt, ctx, 0x08B60804u, {tail_a - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(released) <= 0) call_set(rt, ctx, 0x08B8542Cu, {cell_a, frame.at(1u)});
    }

    const u32 tail_b = word(rt, frame.at(8u));
    const u32 cell_b = tail_b - 0xCu;
    if (cell_b != sentinel) {
        const u32 released = call_set(rt, ctx, 0x08B60804u, {tail_b - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(released) <= 0) call_set(rt, ctx, 0x08B8542Cu, {cell_b, frame.at(0u)});
    }
}
void func_08A74B34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[19] = frame.at(4u); G[20] = G[4]; G[4] = G[19]; G[18] = G[5]; call_here(rt, ctx, 0x08AAB5DCu); G[4] = G[19]; G[5] = 0x08CB0C94u; call_here(rt, ctx, 0x08AABA8Cu); G[16] = word(rt, G[18] + 0x14u); G[17] = G[2]; if (G[16] == 0u) { G[4] = 0x08CB0CA4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = word(rt, G[16] + 0x14u); if (G[4] != 0u) { G[2] = word(rt, G[4] + 4u); if (G[2] == 0u) G[4] = 0u; } call_here(rt, ctx, 0x08A7BDB0u); G[4] = G[17]; G[5] = G[2]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[2]; G[5] = 0x08CB0CACu; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[18]; G[16] = G[2]; call_here(rt, ctx, 0x08A5D454u); G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[2]; G[5] = 0x08CB0CB0u; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[19]; call_here(rt, ctx, 0x08AAB540u); G[5] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08B88F44u); G[4] = word(rt, frame.at(4u)); G[16] = G[4] - 0xCu; if (G[16] != 0x08D74FD0u) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } G[2] = G[20]; G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_294
} // namespace gt::game

#define HOT294(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_294::name, gt::ReturnKind::kind)
// HOT294(0x08927D14u, func_08927D14, Word);  // no comparable synthetic case yet
// HOT294(0x089396F8u, func_089396F8, Word);  // no comparable synthetic case yet
HOT294(0x089E7D1Cu, func_089E7D1C, Word);
HOT294(0x089E7F74u, func_089E7F74, Word);
HOT294(0x08A42370u, func_08A42370, Word);
HOT294(0x08A4B700u, func_08A4B700, Word);
// HOT294(0x08A74B34u, func_08A74B34, Word);  // no comparable synthetic case yet
