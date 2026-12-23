// Hot batch 289: seventy-four and seventy-five-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (a sorted bucket insert, slot claims, list erasure and a table of child updates).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_289 {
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

// Reference-counted pointer assignment: out (G4) becomes a new object (vtable 0x08CDA8F8 / 0x08CDA908 in its first word,
// its count at +4 incremented). The previous referent, if any, is released (count at +4 decremented; at zero its vtable
// slot +4 runs). Returns out.
void func_08B395AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 holder = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x28u}, {20u, 0x20u}, {16u, 0x10u}});

    const auto add_ref = [&rt](u32 obj) { put(rt, obj + 4u, word(rt, obj + 4u) + 1u); };

    constexpr u32 first_vtable = 0x08CDA8F8u;
    constexpr u32 second_vtable = 0x08CDA908u;
    const u32 held = word(rt, holder + 4u);
    put(rt, out, first_vtable);
    put(rt, out + 4u, held);
    if (held != 0u) add_ref(held);

    const u32 other = word(rt, source + 4u);
    put(rt, out, second_vtable);
    ctx.gpr[3] = other;
    if (other != 0u) {
        const u32 kind = load16(other + 8u);
        ctx.gpr[3] = kind;
        if (kind != 5u) {
            const u32 fresh = call_set(rt, ctx, 0x08B62344u, {0x24u});
            call_set(rt, ctx, 0x08B38C78u, {fresh, 1u, holder, source});
            put(rt, frame.at(0u), first_vtable);
            put(rt, frame.at(4u), fresh);
            if (fresh != 0u) add_ref(fresh);
            put(rt, frame.at(0u), second_vtable);

            if (out != frame.at(0u)) {
                const u32 old = word(rt, out + 4u);
                u32 replacement = word(rt, frame.at(4u));
                if (old != 0u) {
                    const u32 references = word(rt, old + 4u) - 1u;
                    put(rt, old + 4u, references);
                    if (references == 0u) {
                        const u32 vtable = word(rt, old);
                        ctx.gpr[3] = vtable;
                        call_indirect(rt, ctx, word(rt, vtable + 4u), {old});
                    }
                    replacement = word(rt, frame.at(4u));
                }
                put(rt, out + 4u, replacement);
                ctx.gpr[3] = replacement;
                if (replacement != 0u) add_ref(replacement);
            }
            call_set(rt, ctx, 0x08C50CCCu, {frame.at(0u)});
        }
    }
    ctx.gpr[2] = out;
}
void func_08C11A30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); G[2] = 0xAAAAAAABu; G[16] = G[4]; G[10] = word(rt, G[4]); G[8] = word(rt, G[4] + 4u); G[7] = word(rt, G[4] + 8u); G[3] = G[5] - G[10]; G[3] = sra(G[3], 5); const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); G[2] = G[6]; G[17] = ctx.lo; bool grow = G[8] == G[7]; if (!grow) { G[19] = G[8] + 0x20u; grow = G[8] != G[5]; } if (grow) { call_here(rt, ctx, 0x08C11600u); G[10] = word(rt, G[16]); } else { G[18] = G[6] + 0x20u; G[4] = G[19]; G[5] = G[18]; G[21] = G[8] + 0x40u; G[20] = G[6] + 0x40u; if (G[8] != 0u) { G[3] = word(rt, G[6] + 4u); F[0] = float_at(rt, G[2] + 0xCu); F[1] = float_at(rt, G[2] + 0x10u); F[2] = float_at(rt, G[2] + 0x14u); F[3] = float_at(rt, G[2] + 0x18u); F[4] = float_at(rt, G[2] + 0x1Cu); G[6] = word(rt, G[6] + 8u); G[2] = 0x08CCFF88u; put(rt, G[8], G[2]); put(rt, G[8] + 4u, G[3]); put(rt, G[8] + 8u, G[6]); put_float(rt, G[8] + 0xCu, F[0]); put_float(rt, G[8] + 0x10u, F[1]); put_float(rt, G[8] + 0x14u, F[2]); put_float(rt, G[8] + 0x18u, F[3]); put_float(rt, G[8] + 0x1Cu, F[4]); call_here(rt, ctx, 0x0896418Cu); G[4] = G[21]; G[2] = word(rt, G[18] + 0x10u); G[5] = G[20]; put(rt, G[19] + 0x10u, G[2]); call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[20] + 0x10u); put(rt, G[21] + 0x10u, G[2]); } G[8] = word(rt, G[16] + 4u); G[10] = word(rt, G[16]); G[2] = G[8] + 0x60u; put(rt, G[16] + 4u, G[2]); } G[2] = G[17] << 7; G[3] = G[17] << 5; G[2] -= G[3]; G[2] = G[10] + G[2]; G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); }  } } }
void func_08C1C304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[6]; G[19] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[18] = G[5]; bool all = false; if (G[2] == G[5]) { G[22] = G[4] + 4u; all = G[6] == G[22]; } if (all) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08B87AB0u); put(rt, G[19] + 0x10u, G[22]); put(rt, G[19] + 0x14u, 0u); put(rt, G[19] + 0xCu, G[22]); put(rt, G[19] + 8u, 0u); } else { G[2] = 0x08D70000u; if (G[21] != G[5]) { G[23] = 0x08D74FD0u; G[20] = G[5]; G[22] = G[19] + 4u; do { G[4] = G[18]; call_here(rt, ctx, 0x08B5F100u); G[4] = G[20]; G[5] = G[22]; G[18] = G[2]; call_here(rt, ctx, 0x08B5F444u); G[4] = G[2] + 0x14u; G[16] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, G[16] + 0x10u); G[5] = 0xFFFFFFFFu; G[20] = G[18]; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[23]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[19] + 0x14u); G[2] -= 1u; put(rt, G[19] + 0x14u, G[2]); } while (G[21] != G[18]); } } G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08C1C4B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[6]; G[19] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[18] = G[5]; bool all = false; if (G[2] == G[5]) { G[22] = G[4] + 4u; all = G[6] == G[22]; } if (all) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08B87B60u); put(rt, G[19] + 0x10u, G[22]); put(rt, G[19] + 0x14u, 0u); put(rt, G[19] + 0xCu, G[22]); put(rt, G[19] + 8u, 0u); } else { G[2] = 0x08D70000u; if (G[21] != G[5]) { G[23] = 0x08D74FD0u; G[20] = G[5]; G[22] = G[19] + 4u; do { G[4] = G[18]; call_here(rt, ctx, 0x08B5F100u); G[4] = G[20]; G[5] = G[22]; G[18] = G[2]; call_here(rt, ctx, 0x08B5F444u); G[4] = G[2] + 0x14u; G[16] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, G[16] + 0x10u); G[5] = 0xFFFFFFFFu; G[20] = G[18]; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[23]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[19] + 0x14u); G[2] -= 1u; put(rt, G[19] + 0x14u, G[2]); } while (G[21] != G[18]); } } G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// Initialises the sub-object at self+0xAC (its link words, the flag bytes and 0x78-0x84 cleared), runs the three calls
// 0x08B65660 / 0x08C771D4 / 0x08C54A7C, then 0x08C7835C; the last 0x08C54CFC runs on self's sub-object at the offset
// the first word of self gives, with flags 4 when 0x08C7835C returned 0.
void func_08C79610(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x14u), G[21]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x10u), G[20]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0x18u), G[31]);

    const u32 self = G[4];
    const u32 part = self + 0xACu;
    const u32 link = self + 8u;
    const u32 table = 0x08CDC2F8u;
    G[17] = self;
    G[19] = G[5];
    G[20] = G[6];
    G[18] = link;
    G[16] = part;

    G[4] = part;
    call_here(rt, ctx, 0x08B65660u);

    G[5] = table;
    G[3] = word(rt, table + 4u);
    store8(part + 0x74u, 0u);
    G[2] = word(rt, G[3] - 0xCu);
    G[4] = word(rt, table + 8u);
    put(rt, part + 0x70u, 0u);
    G[2] = self + G[2];
    put(rt, G[2], G[4]);
    put(rt, self, 0x08CDC314u);
    put(rt, self + 0xACu, 0x08CDC328u);

    G[4] = link;
    store8(part + 0x75u, 0u);
    put(rt, part + 0x78u, 0u);
    put(rt, part + 0x7Cu, 0u);
    put(rt, part + 0x80u, 0u);
    put(rt, part + 0x84u, 0u);
    put(rt, self + 4u, 0u);
    call_here(rt, ctx, 0x08C771D4u);

    G[4] = part;
    G[5] = link;
    call_here(rt, ctx, 0x08C54A7Cu);

    G[4] = link;
    G[5] = G[19];
    G[6] = G[20] | 8u;
    call_here(rt, ctx, 0x08C7835Cu);
    const bool opened = G[2] != 0u;

    G[2] = word(rt, self);
    G[4] = word(rt, G[2] - 0xCu);
    G[4] = self + G[4];
    if (opened) {
        G[5] = 0u;
    } else {
        G[5] = word(rt, G[4] + 0x14u);
        G[5] |= 4u;
    }
    call_here(rt, ctx, 0x08C54CFCu);

    G[16] = word(rt, frame.at(0x0u));
    G[21] = word(rt, frame.at(0x14u));
    G[17] = word(rt, frame.at(0x4u));
    G[20] = word(rt, frame.at(0x10u));
    G[19] = word(rt, frame.at(0xCu));
    G[18] = word(rt, frame.at(0x8u));
}
// Flags the object in table slot (index-based) with 0x4000 in its word at +0xE0. Unless its float at +0x90 is <= 0 (or the
// vtable call 0x1A4 returns 0), calls vtable 0x1A8 on the object at slot 0 and then 0x08A0F0CC on the three following
// slots' objects, the last one as a tail call.
void func_0880DC94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
        ctx.gpr[2] = static_cast<s32>(index) < 0xA ? 1u : 0u;
        if (static_cast<s32>(index) < 0xA) {
            u32 lane = 0u;
            u32 pivot = 0x2Eu;
            if (static_cast<s32>(index) >= 0) {
                lane = index * 3u;
                pivot = index + 0x2Eu;
            }
            const u32 flagged = word(rt, table + (pivot << 2) + 0x24u);
            u32 slot = ((lane + 5u) << 2) + table;
            const u32 flags = word(rt, flagged + 0xE0u) | 0x4000u;
            ctx.fpr[0] = 0.0f;
            put(rt, flagged + 0xE0u, flags);
            ctx.gpr[2] = flags;

            const u32 first = word(rt, slot + 0x180u);
            ctx.gpr[2] = first;
            bool go = float_at(rt, first + 0x90u) <= 0.0f;
            if (!go) {
                const u32 vtable = word(rt, first);
                ctx.gpr[3] = vtable;
                go = call_indirect(rt, ctx, word(rt, vtable + 0x1A4u), {first}) != 0u;
            }
            if (go) {
                for (u32 step = 6u;; ++step) {
                    const u32 object = word(rt, slot + 0x180u);
                    const u32 vtable = word(rt, object);
                    ctx.gpr[3] = vtable;
                    ctx.gpr[5] = 0u;
                    call_indirect(rt, ctx, word(rt, vtable + 0x1A8u), {object, 0u});
                    const u32 next = word(rt, slot + 0x180u);
                    if (step == 8u) {
                        ctx.gpr[4] = next;
                        tail = true;
                        break;
                    }
                    slot = ((lane + step) << 2) + table;
                    call_set(rt, ctx, 0x08A0F0CCu, {next});
                }
            }
        }
    }
    if (tail) jump(ctx, 0x08A0F0CCu);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_289
} // namespace gt::game

#define HOT289(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_289::name, gt::ReturnKind::kind)
HOT289(0x08B395ACu, func_08B395AC, Word);
HOT289(0x08C11A30u, func_08C11A30, Word);
// HOT289(0x08C1C304u, func_08C1C304, Word);  // no comparable synthetic case yet
HOT289(0x08C1C4B8u, func_08C1C4B8, Word);
HOT289(0x08C79610u, func_08C79610, Word);
HOT289(0x0880DC94u, func_0880DC94, Word);
