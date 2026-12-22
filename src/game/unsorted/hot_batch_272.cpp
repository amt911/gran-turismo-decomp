// Hot batch 272: sixty-one- and sixty-two-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (a string-suffix compare, a free-list split, insertion sorts on two keys, element
// copies with nested vectors, an unaligned block copy, a bit-mask dispatch and handle-guarded calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_272 {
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

// 0x08B1F1C4 (a0 = the first list, a1 = the second): 0x08B1F4E8(a1) gives a2 for 0x08B1F6D8(a1, 0, a2). Then a loop: two
// 0x08B1F67C calls walk the frame's out slots (sp+0, sp+4) into p and q; 0x08B1F4F4(first, p, [sp+0]) tests the low byte. A zero
// test restarts the loop; otherwise 0x08B1F5DC is called with p and q (or with the sp+4 slot), and a zero result restarts the loop
// too; a non-zero one ends it after the last 0x08B1F5DC. Returns the last call's v0.
void func_08B1F1C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4], second = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {18u, 0x18u}, {20u, 0x20u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}});
    ctx.gpr[19] = first;
    ctx.gpr[18] = second;
    const u32 pair = call_set(rt, ctx, 0x08B1F4E8u, {second});
    call_set(rt, ctx, 0x08B1F6D8u, {second, 0u, pair});
    ctx.gpr[20] = frame.at(4u);
    for (;;) {
        const u32 p = call_set(rt, ctx, 0x08B1F67Cu, {first, frame.at(0u)});
        ctx.gpr[17] = p;
        const u32 q = call_set(rt, ctx, 0x08B1F67Cu, {p, frame.at(4u)});
        ctx.gpr[16] = q;
        const u32 tested = call_set(rt, ctx, 0x08B1F4F4u, {first, p, word(rt, frame.at(0u))});
        if ((tested & 0xFFu) == 0u) continue;
        if (q != 0u) {
            call_set(rt, ctx, 0x08B1F5DCu, {first, p, q, word(rt, frame.at(0u)), word(rt, frame.at(0u)) + 1u});
            continue;
        }
        const u32 slot4 = word(rt, frame.at(4u));
        const u32 done = call_set(rt, ctx, 0x08B1F5DCu, {p, 0u, second, slot4, slot4 + 1u});
        ctx.gpr[7] = word(rt, frame.at(0u));
        if ((done & 0xFFu) == 0u) continue;
        const u32 slot0 = word(rt, frame.at(0u));
        call_set(rt, ctx, 0x08B1F5DCu, {first, p, second, slot0, slot0 + 1u});
        break;
    }
}
// 0x08B27780 (a0 = the object): the halfword at +0x44 is the 0x08B26EB8 result (0x11E, 0xF) + 1, raised to 0x101 when below it; the
// halfword at +0x4C is the result (0x1E, 0xF) + 1, raised to 1 when not above 0. Both are followed by 0x08B276BC. Then 0x08B276B4,
// and 0x08B26EB8(word(+0x50), 0x13, 7). A scan from the table byte 0x08CE0C76 down (12 steps at most) looks for a non-zero word at
// (byte << 4) + word(+0x50); the halfword at +0x54 is that step count + 1, or 4 when it is below 4. Answers 1 when that count is below 4.
void func_08B27780(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[6] = 0xFu; put(rt, frame.at(4u), G[31]); G[5] = 0x11Eu; G[4] = word(rt, G[4] + 0x40u); call_here(rt, ctx, 0x08B26EB8u); G[6] = G[2] + 1u; G[2] = static_cast<std::int32_t>(G[6]) < 0x101 ? 1u : 0u; G[3] = G[6] & 0xFFFFu; if (G[2] == 0u) { G[6] = 0x101u; G[3] = 0x101u; } G[5] = word(rt, G[16] + 0x40u); store16(G[16] + 0x44u, G[3]); G[4] = G[16]; call_here(rt, ctx, 0x08B276BCu); G[4] = word(rt, G[16] + 0x48u); G[6] = 0xFu; G[5] = 0x1Eu; call_here(rt, ctx, 0x08B26EB8u); G[6] = G[2] + 1u; G[2] = G[6] & 0xFFFFu; if (static_cast<std::int32_t>(G[6]) <= 0) { G[6] = 1u; G[2] = 1u; } G[5] = word(rt, G[16] + 0x48u); store16(G[16] + 0x4Cu, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B276BCu); G[4] = G[16]; call_here(rt, ctx, 0x08B276B4u); G[4] = word(rt, G[16] + 0x50u); G[5] = 0x13u; G[6] = 7u; call_here(rt, ctx, 0x08B26EB8u); G[6] = word(rt, G[16] + 0x50u); G[2] = 0x08CE0000u; G[4] = 0x08CE0C76u; G[5] = 0x12u; G[7] = 0xFFFFFFFFu; G[2] = load8(G[4]); while (true) { G[2] = G[2] << 4; G[2] += G[6]; G[3] = word(rt, G[2]); G[4] -= 1u; if (G[3] != 0u) break; G[5] -= 1u; if (G[5] == G[7]) break; G[2] = load8(G[4]); } G[2] = G[5] + 1u; G[4] = G[2] & 0xFFFFu; G[3] = 4u; G[2] = static_cast<std::int32_t>(G[2]) < 4 ? 1u : 0u; if (G[2] == 0u) G[3] = G[4]; store16(G[16] + 0x54u, G[3]); G[16] = word(rt, frame.at(0u)); } } }
// 0x08B2C62C (a0 = the table, a1 = the node, a2 = the key, a3 = a mask): links the node at a1 into the table's list at the
// position of `word(node + 4) & -a3` minus a2. When that position is not the node itself, the node is spliced in before the
// next entry when it lies within the table's span at +0x54 (its next link set and the table's head/tail updated), otherwise
// 0x08B2C42C(table, node, span) and 0x08B2C504(table, position, span) run. Then the answer is the position, and the same
// two calls run if the position's next link is out of the span.
void func_08B2C62C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); G[7] = 0u - G[7]; G[20] = G[6]; put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); G[18] = G[4]; put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); put(rt, frame.at(0x14u), G[31]); G[3] = word(rt, G[5] + 4u); G[19] = G[3] & G[7]; G[16] = G[19] - G[6]; G[17] = G[5]; bool reload = true; if (G[5] != G[16]) { G[2] = word(rt, G[4] + 0x54u); G[6] = G[16] - G[5]; G[2] = G[6] < G[2] ? 1u : 0u; if (G[2] == 0u) { call_here(rt, ctx, 0x08B2C42Cu); G[4] = G[18]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08B2C504u); } else { G[5] = word(rt, G[5]); put(rt, G[16] + 4u, G[3]); put(rt, G[16], G[5]); if (G[5] != 0u) put(rt, G[5] + 4u, G[16]); else put(rt, G[4] + 0xCu, G[16]); G[2] = word(rt, G[18] + 8u); G[2] = G[3] < G[2] ? 1u : 0u; if (G[2] != 0u) put(rt, G[3], G[16]); } } if (reload) G[2] = word(rt, G[16] + 4u); G[3] = word(rt, G[18] + 0x54u); G[2] -= G[19]; G[2] = G[2] < G[3] ? 1u : 0u; if (G[2] != 0u) G[2] = G[16]; else { G[4] = G[18]; G[5] = G[16]; G[6] = G[20]; call_here(rt, ctx, 0x08B2C42Cu); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08B2C504u); G[2] = G[16]; } G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08B60568 (a0 = the text, a1 = its length, a2 = a pointer to the pattern's pointer): a suffix compare. With n = a1 - 1 and
// m = len(pattern) - 1 (len at pattern - 0xC), the first min(n, m) text bytes are compared with the pattern read backwards from m;
// a mismatch ends it. The byte after them (text[count], signed) then decides: non-positive gives the match flag, else the flag
// and text[count] >= pattern[0]. With pattern bytes left over, they are compared with that byte, walking back. Answers 0 or 1.
void func_08B60568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); G[6] = word(rt, G[6]); G[5] -= 1u; G[2] = word(rt, G[6] - 0xCu); put(rt, frame.at(0u), G[5]); G[10] = G[4]; G[7] = G[2] - 1u; G[5] = G[5] < G[7] ? 1u : 0u; G[2] = frame.at(4u); if (G[5] != 0u) G[2] = frame.at(0u); put(rt, frame.at(4u), G[7]); G[9] = word(rt, G[2]); G[3] = 1u; if (G[9] != 0u) { G[5] = G[7] + G[6]; G[8] = 0u; G[2] = G[10] + G[8]; while (true) { G[3] = sext(load8(G[5]), 8); G[4] = sext(load8(G[2]), 8); G[8] += 1u; G[5] -= 1u; G[3] ^= G[4]; G[3] = G[3] < 1u ? 1u : 0u; G[7] -= 1u; if (G[9] == G[8]) break; G[2] = G[10] + G[8]; if (G[3] == 0u) break; } } G[2] = G[10] + G[9]; bool cmp = true; if (G[7] != 0u && G[3] != 0u) { G[2] = G[10] + G[9]; G[4] = load8(G[2]); G[9] = G[7] - 1u; G[5] = G[6] + G[7]; G[8] = sext(G[4], 8); G[7] = 0u; bool hitEnd = false; while (true) { G[2] = sext(load8(G[5]), 8); G[5] -= 1u; G[2] ^= G[8]; G[3] = G[2] < 1u ? 1u : 0u; if (G[9] == G[7]) { hitEnd = true; break; } G[7] += 1u; if (G[3] == 0u) break; } if (!hitEnd) { G[4] = sext(G[4], 8); if (static_cast<std::int32_t>(G[4]) <= 0) { G[2] = G[3]; cmp = false; } else { G[2] = sext(load8(G[6]), 8); G[2] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[2] ^= 1u; G[3] &= G[2]; G[2] = G[3]; cmp = false; } } } else G[4] = load8(G[2]); if (cmp) { G[4] = sext(G[4], 8); if (static_cast<std::int32_t>(G[4]) <= 0) G[2] = G[3]; else { G[2] = sext(load8(G[6]), 8); G[2] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[2] ^= 1u; G[3] &= G[2]; G[2] = G[3]; } } } } }
// 0x08B784B0 (a0 = the wanted slot): takes a free record from the list at pool + 0x25C (the pool at 0x08CE0E60; 0x08B78430 first
// when the pool's +0x38 is zero). A record is free when its halfword at +0xC is zero: the head record is checked first, then the
// entries at +0x68 of the next 0x5C-byte records, up to the list's count (+4) minus one. A free one gets +0xC = 1, +0xE = -1 and its
// words at +0, 4, 8, 0x10, 0x14, 0x18, 0x30, 0x34, 0x44, 0x48 cleared, and is the answer. Otherwise the list's link (+0) is followed;
// at its end 0x08B783B8(wanted, 4) makes a new list, stored as the link; when that is zero the slot gets 0xC and the answer is 0.
void func_08B784B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 wanted = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    ctx.gpr[17] = wanted;

    u32 pool = word(rt, 0x08CE0E60u);
    if (word(rt, pool + 0x38u) == 0u) {
        call_set(rt, ctx, 0x08B78430u, {pool});
        pool = word(rt, 0x08CE0E60u);
    }
    u32 list = pool + 0x25Cu;
    u32 record = 0u;
    bool found = false;
    for (;;) {
        const s32 last = static_cast<s32>(word(rt, list + 4u)) - 1;
        const u32 head = word(rt, list + 8u);
        record = head;
        found = false;
        if (last >= 0) {
            if (signed_half(rt, head + 0xCu) == 0u) {
                found = true;
            } else {
                u32 cursor = head + 0x68u;
                for (s32 index = 0;;) {
                    record += 0x5Cu;
                    if (index == last) break;
                    const u32 value = signed_half(rt, cursor);
                    ++index;
                    cursor += 0x5Cu;
                    if (value == 0u) {
                        found = true;
                        break;
                    }
                }
            }
        }
        if (found) break;

        const u32 link = word(rt, list);
        if (link != 0u) {
            list = link;
            continue;
        }
        const u32 created = call_set(rt, ctx, 0x08B783B8u, {wanted, 4u});
        put(rt, list, created);
        if (created == 0u) {
            put(rt, wanted, 0xCu);
            record = 0u;
            break;
        }
        list = created;
    }

    if (found) {
        store16(record + 0xCu, 1u);
        store16(record + 0xEu, 0xFFFFFFFFu);
        for (const u32 offset : {0x0u, 0x8u, 0x4u, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u, 0x44u, 0x48u}) put(rt, record + offset, 0u);
    }
    ctx.gpr[2] = record;
}
// Creates an entry of the object: asks 0x08B785BC for the flag word (a zero answers no entry), takes a fresh
// 0x08B784B0 entry for it, opens the 0x1B6 handle with 0x08B7A2C8 (a negative answer clears its +0xC half and
// yields no entry) and installs it: the handle at +0xE, the four type words at +0x20..+0x2C, the flag word at
// +0xC and itself at +0x1C; with bit 8 of the flags set 0x08B789A4 runs too. Answers the entry.
void func_08B7865C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], second = ctx.gpr[5], third = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x20u}, {16u, 0x10u}});
    const u32 slot = frame.at(0u);
    ctx.gpr[19] = second;
    ctx.gpr[17] = object;
    const u32 flags = call_set(rt, ctx, 0x08B785BCu, {object, third, slot});
    ctx.gpr[18] = flags;
    ctx.gpr[16] = 0u;
    if (flags == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 entry = call_set(rt, ctx, 0x08B784B0u, {object});
    ctx.gpr[16] = entry;
    if (entry == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 handle = call_set(rt, ctx, 0x08B7A2C8u, {object, second, word(rt, slot), 0x1B6u});
    const u32 masked = flags & 0x100u;
    if (static_cast<s32>(handle) < 0) {
        store16(entry + 0xCu, 0u);
        ctx.gpr[2] = 0u;
        return;
    }
    store16(entry + 0xEu, handle);
    put(rt, entry + 0x20u, 0x08B7B6F0u);
    put(rt, entry + 0x24u, 0x08B7B780u);
    put(rt, entry + 0x28u, 0x08B7B804u);
    put(rt, entry + 0x2Cu, 0x08B7B898u);
    store16(entry + 0xCu, flags);
    put(rt, entry + 0x1Cu, entry);
    if (masked != 0u) call_set(rt, ctx, 0x08B789A4u, {object, entry, 0u, 0x2u});
    ctx.gpr[2] = entry;
}
// 0x08B92C28 (a0 = the first, a1 = the end of 8-byte records, a float key at +0 and an int at +4): an insertion sort. Each record after
// the first is compared with the first one, its float key first and then (on equal keys) its int, signed. A smaller one moves to the
// front and the records before it shift up one slot; otherwise 0x08B92A3C(record, a temporary holding its key and int) inserts it.
// Answers the last v0 the original leaves (the shift's word, or 0x08B92A3C's answer).
void func_08B92C28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4], end = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {17u, 0x14u}, {31u, 0x20u}, {18u, 0x18u}, {16u, 0x10u}});
    ctx.gpr[19] = end;
    ctx.gpr[17] = begin;
    if (begin == end) return;
    u32 cur = begin + 8u;
    ctx.gpr[18] = 8u;
    if (cur == end) return;

    for (;;) {
        ctx.gpr[16] = cur;
        ctx.gpr[18] = cur - begin;
        const float key = float_at(rt, cur);
        const float first = float_at(rt, begin);
        const u32 value = word(rt, cur + 4u);
        ctx.gpr[8] = value;
        bool before;
        if (key < first) {
            before = true;
        } else if (first < key) {
            before = false;
        } else {
            ctx.gpr[2] = word(rt, begin + 4u);
            before = static_cast<s32>(value) < static_cast<s32>(ctx.gpr[2]);
        }

        if (before) {
            const u32 count = sra(cur - begin, 3);
            ctx.gpr[2] = cur + 8u;
            if (static_cast<s32>(count) > 0) {
                u32 source = cur, target = cur + 8u;
                u32 done = 0u;
                do {
                    source -= 8u;
                    const u32 low = word(rt, source), high = word(rt, source + 4u);
                    target -= 8u;
                    ++done;
                    ctx.gpr[2] = low;
                    ctx.gpr[3] = high;
                    put(rt, target, low);
                    put(rt, target + 4u, high);
                } while (done != count);
                ctx.gpr[4] = source;
                ctx.gpr[5] = target;
                ctx.gpr[6] = count;
                ctx.gpr[7] = count;
            }
            put(rt, begin + 4u, value);
            put_float(rt, begin, key);
        } else {
            ctx.gpr[4] = cur;
            put(rt, frame.at(4u), value);
            put_float(rt, frame.at(0u), key);
            call_set(rt, ctx, 0x08B92A3Cu, {cur, frame.at(0u)});
        }

        cur += 8u;
        if (cur == end) break;
    }
}
// 0x08BBF640 (a0 = the first, a1 = the end of 0x14-byte records, a2 = the destination records): copies each source record into the
// next destination record. A null destination record is skipped. Otherwise 0x08B9432C(destination, source) runs, then the record's
// +4 and +8 words (a range of 16-byte elements) give the element count; a non-empty range gets a buffer from 0x08B35DA0, and the
// destination's +4..+0xC words are set to that buffer and its end. 0x08BBEC68(range begin, range end, buffer, &slot) fills the
// buffer, and the source's +0x10 word is copied last. Answers the destination end.
void func_08BBF640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x28u), G[22]); G[22] = G[5]; put(rt, frame.at(0x20u), G[20]); G[20] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = G[6]; put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); if (G[5] != G[4]) { G[18] = G[4]; do { G[19] = G[18] + 4u; G[4] = G[16]; G[5] = G[18]; G[20] += 0x14u; G[17] = G[16] + 4u; if (G[16] != 0u) { G[21] = 0u; call_here(rt, ctx, 0x08B9432Cu); G[3] = word(rt, G[18] + 4u); G[2] = word(rt, G[19] + 4u); put(rt, G[16] + 4u, 0u); G[4] = 0u; G[2] -= G[3]; G[2] = sra(G[2], 4); put(rt, G[17] + 4u, 0u); put(rt, G[17] + 8u, 0u); if (G[2] != 0u) { G[21] = G[2] << 4; G[4] = G[21]; call_here(rt, ctx, 0x08B35DA0u); G[4] = G[2]; } put(rt, G[17] + 4u, G[4]); G[2] = G[4] + G[21]; G[6] = G[4]; put(rt, G[17], G[4]); G[7] = frame.at(0u); G[5] = word(rt, G[19] + 4u); G[4] = word(rt, G[19]); put(rt, G[17] + 8u, G[2]); call_here(rt, ctx, 0x08BBEC68u); put(rt, G[17] + 4u, G[2]); G[2] = word(rt, G[18] + 0x10u); put(rt, G[16] + 0x10u, G[2]); } G[18] = G[20]; G[16] += 0x14u; } while (G[20] != G[22]); } G[2] = G[16]; G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08BBF9B8 (the same code as 0x08BBF640) (a0 = the first, a1 = the end of 0x14-byte records, a2 = the destination records): copies each source record into the
// next destination record. A null destination record is skipped. Otherwise 0x08B9432C(destination, source) runs, then the record's
// +4 and +8 words (a range of 16-byte elements) give the element count; a non-empty range gets a buffer from 0x08B35DA0, and the
// destination's +4..+0xC words are set to that buffer and its end. 0x08BBEC68(range begin, range end, buffer, &slot) fills the
// buffer, and the source's +0x10 word is copied last. Answers the destination end.
void func_08BBF9B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x28u), G[22]); G[22] = G[5]; put(rt, frame.at(0x20u), G[20]); G[20] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = G[6]; put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); if (G[5] != G[4]) { G[18] = G[4]; do { G[19] = G[18] + 4u; G[4] = G[16]; G[5] = G[18]; G[20] += 0x14u; G[17] = G[16] + 4u; if (G[16] != 0u) { G[21] = 0u; call_here(rt, ctx, 0x08B9432Cu); G[3] = word(rt, G[18] + 4u); G[2] = word(rt, G[19] + 4u); put(rt, G[16] + 4u, 0u); G[4] = 0u; G[2] -= G[3]; G[2] = sra(G[2], 4); put(rt, G[17] + 4u, 0u); put(rt, G[17] + 8u, 0u); if (G[2] != 0u) { G[21] = G[2] << 4; G[4] = G[21]; call_here(rt, ctx, 0x08B35DA0u); G[4] = G[2]; } put(rt, G[17] + 4u, G[4]); G[2] = G[4] + G[21]; G[6] = G[4]; put(rt, G[17], G[4]); G[7] = frame.at(0u); G[5] = word(rt, G[19] + 4u); G[4] = word(rt, G[19]); put(rt, G[17] + 8u, G[2]); call_here(rt, ctx, 0x08BBEC68u); put(rt, G[17] + 4u, G[2]); G[2] = word(rt, G[18] + 0x10u); put(rt, G[16] + 0x10u, G[2]); } G[18] = G[20]; G[16] += 0x14u; } while (G[20] != G[22]); } G[2] = G[16]; G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08BE7CD8 (a0 = the source, a1 = its end, a2 = the destination; 0x60-byte records): copies each record. Its words at +4 and +8, its
// floats at +0xC..+0x1C and the word 0x08CCFF88 at +0 go to the destination record; then the sub-records at +0x20 and +0x40 go through
// 0x0896418C(destination sub-record, source sub-record), and the words at source +0x30 and +0x50 are copied to the destination's +0x30
// and +0x50 between and after those calls. A null destination record is skipped. Answers the destination end.
void func_08BE7CD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); auto &F = ctx.fpr; put(rt, frame.at(0x18u), G[22]); G[22] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0u), G[16]); G[16] = G[6]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[23]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); if (G[4] != G[5]) { G[2] = 0x08CD0000u; G[23] = 0x08CCFF88u; do { G[19] = G[16] + 0x20u; G[18] = G[17] + 0x20u; G[4] = G[19]; G[5] = G[18]; G[21] = G[16] + 0x40u; G[20] = G[17] + 0x40u; if (G[16] != 0u) { G[2] = word(rt, G[17] + 4u); G[3] = word(rt, G[17] + 8u); F[0] = float_at(rt, G[17] + 0xCu); F[1] = float_at(rt, G[17] + 0x10u); F[2] = float_at(rt, G[17] + 0x14u); F[3] = float_at(rt, G[17] + 0x18u); F[4] = float_at(rt, G[17] + 0x1Cu); put(rt, G[16] + 4u, G[2]); put(rt, G[16] + 8u, G[3]); put_float(rt, G[16] + 0xCu, F[0]); put_float(rt, G[16] + 0x10u, F[1]); put_float(rt, G[16] + 0x14u, F[2]); put_float(rt, G[16] + 0x18u, F[3]); put_float(rt, G[16] + 0x1Cu, F[4]); put(rt, G[16], G[23]); call_here(rt, ctx, 0x0896418Cu); G[4] = G[21]; G[2] = word(rt, G[18] + 0x10u); G[5] = G[20]; put(rt, G[19] + 0x10u, G[2]); call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[20] + 0x10u); put(rt, G[21] + 0x10u, G[2]); } G[17] += 0x60u; G[16] += 0x60u; } while (G[22] != G[17]); } G[2] = G[16]; G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08BF8ECC (a0 = the first, a1 = the end of 8-byte records, each an object pointer and an int): an insertion step against the first
// record only. The object's signed word at +0x134 is the key, compared with the first object's; on equal keys the record's int is
// compared with the first's int, signed. A record that sorts before the first moves to the front and the records before it shift up
// one slot (the answer is the last shifted word); otherwise 0x08BF8E6C(record, a temporary holding it, record) runs. Answers the last v0.
void func_08BF8ECC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = G[5]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); if (G[4] != G[5]) { G[4] += 8u; G[18] = G[4] - G[17]; if (G[4] != G[5]) { G[16] = G[4]; while (true) { G[8] = word(rt, G[4]); G[3] = word(rt, G[17]); G[5] = word(rt, G[8] + 0x134u); G[3] = word(rt, G[3] + 0x134u); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[9] = word(rt, G[4] + 4u); bool shift; if (G[2] != 0u) shift = true; else { G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; if (G[2] != 0u) shift = false; else { G[2] = word(rt, G[17] + 4u); G[2] = static_cast<std::int32_t>(G[9]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; shift = G[2] != 0u; } } if (shift) { G[7] = sra(G[18], 3); G[2] = G[4] + 8u; if (static_cast<std::int32_t>(G[7]) > 0) { G[5] = G[2]; G[4] = G[16]; G[6] = 0u; do { G[4] -= 8u; G[2] = word(rt, G[4]); G[3] = word(rt, G[4] + 4u); G[5] -= 8u; G[6] += 1u; put(rt, G[5], G[2]); put(rt, G[5] + 4u, G[3]); } while (G[7] != G[6]); } put(rt, G[17] + 4u, G[9]); put(rt, G[17], G[8]); } else { G[4] = G[16]; G[5] = frame.at(0u); G[6] = G[16]; put(rt, frame.at(4u), G[9]); put(rt, frame.at(0u), G[8]); call_here(rt, ctx, 0x08BF8E6Cu); } G[16] += 8u; G[18] += 8u; if (G[19] == G[16]) break; G[4] = G[16]; } } } G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08C2C1FC (a0 = the object, a1 = the destination, a2 = the source; 12-byte elements): moves the source elements into the
// destination, count = (word(object + 4) - source) / 12 (the signed quotient, by the multiply by 0xAAAAAAAB). Each element goes
// through 0x08A6A23C(destination, source), its word at +4 is copied, and 0x08A5BAD8(destination + 8, the source's +8 word) runs
// unless the two +8 addresses are equal. Then 0x08C2B500(the destination end, word(object + 4), &temporary) runs, and the object's
// word at +4 drops by (source - destination) rounded down to a multiple of 4. Answers the destination.
void func_08C2C1FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[23]); G[2] = 0xAAAAAAABu; put(rt, frame.at(0x28u), G[22]); G[23] = G[4] + 4u; G[22] = G[6]; put(rt, frame.at(0x24u), G[21]); G[21] = G[4]; put(rt, frame.at(0x20u), G[20]); G[20] = G[5]; put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = sra(G[3], 2); const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); G[19] = ctx.lo; G[16] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[17] = G[6]; G[18] = 0u; do { G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A6A23Cu); G[5] = word(rt, G[17] + 4u); G[3] = G[16] + 8u; G[2] = G[17] + 8u; put(rt, G[16] + 4u, G[5]); G[18] += 1u; G[4] = G[3]; G[16] += 0xCu; if (G[3] != G[2]) { G[5] = word(rt, G[17] + 8u); call_here(rt, ctx, 0x08A5BAD8u); } G[17] += 0xCu; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[16]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C2B500u); G[3] = word(rt, G[21] + 4u); G[2] = (G[22] - G[20]) & ~3u; G[3] -= G[2]; put(rt, G[21] + 4u, G[3]); G[2] = G[20]; G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x0881B660 (a0 = the destination, a1 = the source): 0x0881A774(destination) and 0x0881A7AC(destination, word(source)) set the destination up,
// then 0x30 bytes of the source are copied into it — 4 words at a time, byte-wise when the two pointers disagree in their low two bits — and
// 0x08B79A88(word(destination + 0x30), source + 0x30, word(destination) * 0x21) finishes the copy. Returns source + 0x30 + word(destination) * 0x21.
void func_0881B660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4], source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}});
    ctx.gpr[16] = source;
    ctx.gpr[18] = destination;
    call_set(rt, ctx, 0x0881A774u, {destination});
    call_set(rt, ctx, 0x0881A7ACu, {destination, word(rt, source)});
    const u32 source_end = source + 0x30u;
    ctx.gpr[17] = source_end;
    u32 from = source;
    u32 to = destination;
    if (((from | to) & 0x3u) == 0u) {
        do {
            const u32 first = word(rt, from), second = word(rt, from + 0x4u);
            const u32 third = word(rt, from + 0x8u), fourth = word(rt, from + 0xCu);
            put(rt, to, first);
            put(rt, to + 0x4u, second);
            put(rt, to + 0x8u, third);
            put(rt, to + 0xCu, fourth);
            from += 0x10u;
            to += 0x10u;
        } while (from != source_end);
    } else {
        // The source's four words are read byte by byte when the pointers are not word-aligned.
        const auto unaligned = [&](u32 address) {
            return load8(address) | (load8(address + 0x1u) << 8) | (load8(address + 0x2u) << 16) | (load8(address + 0x3u) << 24);
        };
        do {
            const u32 first = unaligned(from), second = unaligned(from + 0x4u);
            const u32 third = unaligned(from + 0x8u), fourth = unaligned(from + 0xCu);
            put(rt, to, first);
            put(rt, to + 0x4u, second);
            put(rt, to + 0x8u, third);
            put(rt, to + 0xCu, fourth);
            from += 0x10u;
            to += 0x10u;
        } while (from != source_end);
    }
    const u32 count = word(rt, destination);
    call_set(rt, ctx, 0x08B79A88u, {word(rt, destination + 0x30u), source_end, (count << 5) + (count << 1)});
    const u32 final_count = word(rt, destination);
    ctx.gpr[2] = source_end + (final_count << 5) + (final_count << 1);
}
void func_0887AB44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
    ctx.gpr[17] = holder;
    const u32 object = word(rt, holder);
    ctx.gpr[4] = object;
    ctx.gpr[6] = 0u;
    if (object == 0u) return;
    ctx.gpr[7] = 0u;
    const u32 first_call = word(rt, word(rt, object) + 0x14u);
    ctx.gpr[2] = first_call;
    call_set(rt, ctx, first_call, {object});
    const u32 again = word(rt, holder);
    ctx.gpr[4] = again;
    ctx.gpr[6] = 0u;
    ctx.fpr[12] = std::bit_cast<float>(0x3C888889u);
    const u32 second_call = word(rt, word(rt, again) + 0x18u);
    ctx.gpr[2] = second_call;
    ctx.gpr[7] = 0u;
    call_set(rt, ctx, second_call, {again});
    if (static_cast<s32>(word(rt, holder + 0xCu)) <= 0) return;
    for (u32 index = 0u;;) {
        ctx.gpr[16] = index;
        bool set = false;
        if (static_cast<s32>(index) >= 0 && static_cast<s32>(index) < 0x18) {
            const u32 slot = holder + 0x28u + ((index >> 5u) << 2u);
            ctx.gpr[5] = index;
            set = ((word(rt, slot) >> (index & 31u)) & 1u) != 0u;
        }
        if (set) {
            const u32 owner = word(rt, holder);
            const u32 select = word(rt, word(rt, owner) + 0x50u);
            ctx.gpr[2] = select;
            const u32 pick = call_set(rt, ctx, select, {owner});
            if (pick != 0u) {
                ctx.gpr[16] = index + 1u;
                const u32 handler = word(rt, word(rt, pick) + 0xD8u);
                ctx.gpr[2] = word(rt, pick);
                call_set(rt, ctx, handler, {pick});
            }
        }
        ++index;
        if (!(static_cast<s32>(index) < static_cast<s32>(word(rt, holder + 0xCu)))) break;
    }
    ctx.gpr[2] = 0u;
}
// 0x0887AB44 (a0 = a holder; v0 = 0 when the walk ended, else the last call's): the object at the holder's +0 is called through its virtual +0x14 (a2 and a3
// both 0) and then its virtual +0x18 with f12 = 0x3C888889 (a2 and a3 still 0). When the count at the holder's +0xC is above 0 the entries are walked from 0:
// for an index below 0x18 with its bit set in the 0x18-bit set at holder +0x28, the object's virtual +0x50(object) is called with a1 = the index; a non-null
// answer is called again through its own virtual +0xD8(pick). The count is read again for every step, and the walk ends when the index reaches it.
// 0x088D7D04 (a0 = the object, a1 = an index k): answers 0 for a negative k or when k is not below 0x088D9F80(object, k). Otherwise
// the record at object + 0xC0 + 760k (k * 95 * 8 past the base) is looked at: when the object's +0x640 word is set and that record's
// +0x1C word is 1 it answers 0; when its byte at +0x2B4 is zero and its +0x2C8 word is not 1 it answers 0. Else with a1 = its
// +0x1FC word: a1 >= 0 calls 0x088DE8D4(object, a1) and then 0x088DE8D4(object, k); a1 == -1 or -3 calls 0x088DE8D4(object, k);
// anything else answers 0. The answer is the last call's v0.
void func_088D7D04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    ctx.gpr[17] = object;
    ctx.gpr[16] = index;

    u32 result = 0u;
    if (static_cast<s32>(index) >= 0) {
        const u32 count = call_set(rt, ctx, 0x088D9F80u, {object, index});
        if (static_cast<s32>(index) < static_cast<s32>(count)) {
            const u32 scaled = ((index << 7) - (index << 5) - index) << 3;
            const u32 record = word(rt, object + 0xC0u) + scaled;
            const bool blocked = word(rt, object + 0x640u) != 0u && word(rt, record + 0x1Cu) == 1u;
            const bool refused = load8(record + 0x2B4u) == 0u && word(rt, record + 0x2C8u) != 1u;
            if (!blocked && !refused) {
                const u32 selector = word(rt, record + 0x1FCu);
                const s32 signedSelector = static_cast<s32>(selector);
                if (signedSelector >= 0) {
                    call_set(rt, ctx, 0x088DE8D4u, {object, selector});
                    result = call_set(rt, ctx, 0x088DE8D4u, {object, index});
                } else if (signedSelector == -1 || signedSelector == -3) {
                    result = call_set(rt, ctx, 0x088DE8D4u, {object, index});
                }
            }
        }
    }
    ctx.gpr[2] = result;
}
// 0x08A470A8 (a0 = the list, a1 = a count, a2 = a pointer to the holder pointer): does nothing for a count <= 0 (v0 kept). Else the
// holder's virtual +0xC is called with (&temp, holder), and 0x08B1E528(temp) gives a record. When that is non-zero the record goes
// through 0x08B7DF7C(record, 0, 10) and 0x08A85B1C(temp + 8, that); when it is zero, 0x08A76AA0(temp + 4) runs. Then 0x08A5BAD8 moves
// the list's element (when the slot is not the list itself), 0x08A5B9EC(slot) runs, and with the temp's word at +0xC minus 0xC: the
// table end 0x08D74FD0 answers it; else 0x08B60804(word - 4, -1) answers when positive, else 0x08B8542C(word - 0xC, &temp) answers.
void func_08A470A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 list = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    ctx.gpr[17] = list;
    if (static_cast<s32>(count) <= 0) return;

    u32 holder = word(rt, ctx.gpr[6]);
    ctx.gpr[16] = holder;
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAEA9Cu});
    const u32 vtable = word(rt, holder);
    call_set(rt, ctx, word(rt, vtable + 0xCu), {frame.at(0xCu), holder});

    const u32 record = call_set(rt, ctx, 0x08B1E528u, {word(rt, frame.at(0xCu))});
    if (record != 0u) {
        const u32 part = call_set(rt, ctx, 0x08B7DF7Cu, {record, 0u, 0xAu});
        holder = frame.at(8u);
        ctx.gpr[16] = holder;
        call_set(rt, ctx, 0x08A85B1Cu, {holder, part});
        if (list != holder) call_set(rt, ctx, 0x08A5BAD8u, {list, word(rt, frame.at(8u))});
    } else {
        holder = frame.at(4u);
        ctx.gpr[16] = holder;
        call_set(rt, ctx, 0x08A76AA0u, {holder});
        if (list != holder) call_set(rt, ctx, 0x08A5BAD8u, {list, word(rt, frame.at(4u))});
    }
    call_set(rt, ctx, 0x08A5B9ECu, {holder});

    const u32 out = word(rt, frame.at(0xCu));
    const u32 base = out - 0xCu;
    ctx.gpr[16] = base;
    if (base == 0x08D74FD0u) {
        ctx.gpr[2] = 0x08D74FD0u;
        return;
    }
    const u32 probe = call_set(rt, ctx, 0x08B60804u, {out - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(probe) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {base, frame.at(0u)});
}
// 0x088E7894 (a0 = the object, a1, a2, a3 = arguments, f12 = a scale): a virtual dispatch. The object's vtable words at +0x148 and
// +0x14C give a holder and a slot (0x088F8D58 answers the slot); the holder's method at +0x30 (of its vtable) is called with
// (holder, a1, a2, a3, 0, 0, slot, 0x088DAF88(object)'s answer). Then the holder's method at +0x44 with (holder, a1) and f12 = the
// scale times 0.2779 (0x3E8E38E4). Then the slot's method at +0x1C with (slot, 1, its vtable), and a tail jump to the slot's +0x10
// method with (slot, 0). The answer is that method's v0.
void func_088E7894(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); auto &F = ctx.fpr; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[22]); G[22] = G[5]; put(rt, frame.at(0x14u), G[21]); G[21] = G[6]; put(rt, frame.at(0x10u), G[20]); G[20] = G[7]; put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); G[18] = G[4]; put(rt, frame.at(4u), G[17]); put_float(rt, frame.at(0x20u), F[20]); F[20] = F[12]; put(rt, frame.at(0u), G[16]); G[2] = word(rt, G[4]); G[4] = word(rt, G[2] + 0x14Cu); G[16] = word(rt, G[2] + 0x148u); call_here(rt, ctx, 0x088F8D58u); G[17] = G[2]; G[2] = word(rt, G[16]); G[4] = word(rt, G[18]); G[19] = word(rt, G[2] + 0x30u); call_here(rt, ctx, 0x088DAF88u); G[11] = G[2]; G[6] = G[21]; G[7] = G[20]; G[10] = G[17]; G[4] = G[16]; G[5] = G[22]; G[8] = 0u; G[9] = 0u; call_here(rt, ctx, G[19]); G[2] = word(rt, G[16]); G[1] = 0x3E8E38E4u; F[12] = std::bit_cast<float>(G[1]); F[12] = F[20] * F[12]; G[3] = word(rt, G[2] + 0x44u); G[4] = G[16]; G[5] = G[22]; call_here(rt, ctx, G[3]); G[6] = word(rt, G[17]); G[4] = G[17]; G[2] = word(rt, G[6] + 0x1Cu); G[5] = 1u; call_here(rt, ctx, G[2]); G[3] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[3] + 0x10u); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); F[20] = float_at(rt, frame.at(0x20u)); G[5] = 0u; } jump(ctx, G[25]); } }
// 0x089010EC (a0 = the object, f12/f13/f14 = three floats; v0 = f0 = a ratio): 0x089010A0 runs three times, each time with (object, 0)
// and a different pair of the three floats (f14/f13, then f13/f12, then f14/f12); the results are f23, f20 and f3. f0 starts at 0;
// when 0 < f23 and f20 < 0 and 0 <= f3 it is (-f20) / f23, else when f23 < 0 and 0 < f20 and f3 <= 0 it is f20 / f23.
void func_089010EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{54u, 0x18u}, {52u, 0x10u}, {31u, 0x4u}, {16u, 0x0u}, {55u, 0x1Cu}, {53u, 0x14u}});
    ctx.fpr[22] = ctx.fpr[12];
    ctx.fpr[12] = ctx.fpr[14];
    ctx.fpr[20] = ctx.fpr[13];
    ctx.gpr[16] = self;
    ctx.fpr[21] = ctx.fpr[14];
    call_set(rt, ctx, 0x089010A0u, {self, 0u});
    ctx.fpr[12] = ctx.fpr[20];
    ctx.fpr[13] = ctx.fpr[22];
    ctx.fpr[23] = ctx.fpr[0];
    call_set(rt, ctx, 0x089010A0u, {self, 0u});
    ctx.fpr[12] = ctx.fpr[21];
    ctx.fpr[13] = ctx.fpr[22];
    ctx.fpr[20] = ctx.fpr[0];
    call_set(rt, ctx, 0x089010A0u, {self, 0u});
    const float upper = ctx.fpr[23];
    const float lower = ctx.fpr[20];
    const float third = ctx.fpr[0];
    ctx.fpr[0] = 0.0f;
    if (0.0f < upper && lower < 0.0f) {
        if (0.0f <= third) ctx.fpr[0] = -lower / upper;
    } else if (upper < 0.0f && 0.0f < lower && third <= 0.0f) {
        ctx.fpr[0] = lower / upper;
    }
}
// 0x08A3B330 (a0 = the object, a1 = a count, a2 = a pointer, t0 = a pointer): with a1 == 0 the object's two slots at +0x30 and +0x34
// are reset: for each, 0x08A76AAC(temp, 0x08CF6ED8) fills a temporary, 0x08A5BAD8(slot, the temporary's word) runs unless the slot is
// the temporary, and 0x08A5B9EC(temporary) ends it; answers 1. Otherwise, when the object's word at +0x18 is not zero, 0x08A5BAD8
// runs on +0x30 (unless it is a3) and on +0x34 (unless it is t0), then 0x08ABCBB4(that word, a1, a2); answers 1. A zero word answers 0.
void func_08A3B330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], count = ctx.gpr[5], arg2 = ctx.gpr[6], arg3 = ctx.gpr[7], arg4 = ctx.gpr[8];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {31u, 0x24u}});
    ctx.gpr[16] = object;
    ctx.gpr[18] = arg4;
    ctx.gpr[19] = count;
    ctx.gpr[20] = arg2;

    u32 result = 0u;
    if (count == 0u) {
        const u32 first = frame.at(4u);
        ctx.gpr[18] = first;
        const u32 firstSlot = object + 0x30u;
        ctx.gpr[17] = firstSlot;
        call_set(rt, ctx, 0x08A76AACu, {first, 0x08CF6ED8u});
        if (firstSlot != first) call_set(rt, ctx, 0x08A5BAD8u, {firstSlot, word(rt, first)});
        call_set(rt, ctx, 0x08A5B9ECu, {first});

        const u32 second = object + 0x34u;
        ctx.gpr[16] = second;
        const u32 temp = frame.at(0u);
        call_set(rt, ctx, 0x08A76AACu, {temp, 0x08CF6ED8u});
        if (second != temp) call_set(rt, ctx, 0x08A5BAD8u, {second, word(rt, temp)});
        call_set(rt, ctx, 0x08A5B9ECu, {temp});
        result = 1u;
    } else {
        const u32 link = word(rt, object + 0x18u);
        ctx.gpr[17] = link;
        if (link != 0u) {
            if (object + 0x30u != arg3) call_set(rt, ctx, 0x08A5BAD8u, {object + 0x30u, word(rt, arg3)});
            if (object + 0x34u != arg4) call_set(rt, ctx, 0x08A5BAD8u, {object + 0x34u, word(rt, arg4)});
            call_set(rt, ctx, 0x08ABCBB4u, {link, count, arg2});
            result = 1u;
        }
    }
    ctx.gpr[2] = result;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_272
} // namespace gt::game

#define HOT272(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_272::name, gt::ReturnKind::kind)
HOT272(0x08B1F1C4u, func_08B1F1C4, Word);
// HOT272(0x08B27780u, func_08B27780, Word);  // no comparable synthetic case yet
// HOT272(0x08B2C62Cu, func_08B2C62C, Word);  // no comparable synthetic case yet
HOT272(0x08B60568u, func_08B60568, Word);
HOT272(0x08B784B0u, func_08B784B0, Word);
HOT272(0x08B7865Cu, func_08B7865C, Word);
HOT272(0x08B92C28u, func_08B92C28, Word);
HOT272(0x08BBF640u, func_08BBF640, Word);
// HOT272(0x08BBF9B8u, func_08BBF9B8, Word);  // no comparable synthetic case yet
HOT272(0x08BE7CD8u, func_08BE7CD8, Word);
// HOT272(0x08BF8ECCu, func_08BF8ECC, Word);  // no comparable synthetic case yet
// HOT272(0x08C2C1FCu, func_08C2C1FC, Word);  // no comparable synthetic case yet
HOT272(0x0881B660u, func_0881B660, Word);
HOT272(0x0887AB44u, func_0887AB44, Word);
HOT272(0x088D7D04u, func_088D7D04, Word);
HOT272(0x08A470A8u, func_08A470A8, Word);
// HOT272(0x088E7894u, func_088E7894, Word);  // no comparable synthetic case yet
HOT272(0x089010ECu, func_089010EC, Float);
HOT272(0x08A3B330u, func_08A3B330, Word);
