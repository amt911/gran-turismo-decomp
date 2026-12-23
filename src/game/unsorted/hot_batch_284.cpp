// Hot batch 284: seventy-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (list drains, constructors, array fills and two-argument setters).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_284 {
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

void func_0897B5C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x14u), G[31]); G[20] = G[4] + 0x20u; G[18] = G[4]; G[4] = G[20]; G[19] = G[5]; G[17] = G[18] + 0x18u; G[16] = 0u; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[18] + 0x18u); if (G[2] != G[17]) { G[16] = word(rt, G[17] + 4u); G[2] = G[16] + 8u; if (G[19] != G[2]) { G[5] = word(rt, G[16] + 8u); G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); } G[16] = word(rt, G[17] + 4u); G[4] = G[16]; call_here(rt, ctx, 0x08B5C094u); G[4] = G[16] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[18] + 0x18u); G[18] = 0x08CA0000u; bool stop = false; if (G[17] != G[2]) { do { G[16] = word(rt, G[19]); G[4] = 0x08CA2F7Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[6] = word(rt, G[17] + 4u); G[4] = G[16]; G[2] = word(rt, G[3] + 0x110u); G[5] = word(rt, G[6] + 8u); call_here(rt, ctx, G[2]); if (G[2] == 0u) { G[16] = 1u; stop = true; break; } G[16] = word(rt, G[17] + 4u); G[4] = G[16]; call_here(rt, ctx, 0x08B5C094u); G[4] = G[16] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; G[5] = 0xCu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[17]); } while (G[2] != G[17]); } if (!stop) G[16] = 1u; } G[4] = G[20]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; G[20] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x8u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }
void func_08A03ED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[1] = 0x3F800000u; F[0] = 1.0f; G[2] = 0xFFFFFFFFu; G[22] = G[5]; put_float(rt, G[4], F[0]); put(rt, G[4] + 0x10u, G[2]); put_float(rt, G[4] + 0xCu, F[0]); put_float(rt, G[4] + 8u, F[0]); put_float(rt, G[4] + 4u, F[0]); G[16] = word(rt, G[5]); G[19] = G[4]; if (G[16] == 0u) { G[4] = 0x08CA8D38u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x7Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[20] = G[2]; if (G[2] != 0u) { G[23] = frame.at(0u); G[18] = 0u; G[21] = 0x08CB0000u; G[17] = G[19]; do { G[16] = word(rt, G[22]); G[4] = 0x08CA8D38u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = G[16]; G[6] = G[18]; G[3] = word(rt, G[2] + 0x84u); G[4] = frame.at(0u); G[18] += 1u; call_here(rt, ctx, G[3]); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA8D38u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17], F[0]); G[4] = G[23]; call_here(rt, ctx, 0x08A5B9ECu); G[17] += 4u; } while (G[20] != G[18]); } G[2] = G[19]; G[22] = word(rt, frame.at(0x28u)); G[19] = word(rt, frame.at(0x1Cu)); G[23] = word(rt, frame.at(0x2Cu)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } } }
// 08A27FB0: count = 08ABD5EC(sp+8, 0xE) fills the array at sp+8; 08A98A70 prepares the list head at sp+4. For each of the count
// entries: the head's node (created through 08A5BB7C when the head is null) takes the array word through 08A85B1C; when its
// cursor (+4) has reached its end, 08B8A03C grows it, else 08A76ABC constructs at the cursor and the cursor advances by 4;
// then 08A5B9EC is called with sp. Afterwards 08A5BAD8 releases the list when the caller's a0 is not sp+4, and 08A5B9EC closes it.
void func_08A27FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x40u), G[16]);
    put(rt, frame.at(0x5Cu), G[23]);
    put(rt, frame.at(0x50u), G[20]);
    put(rt, frame.at(0x4Cu), G[19]);
    put(rt, frame.at(0x60u), G[31]);
    put(rt, frame.at(0x58u), G[22]);
    put(rt, frame.at(0x54u), G[21]);
    put(rt, frame.at(0x48u), G[18]);
    put(rt, frame.at(0x44u), G[17]);
    const u32 owner = G[4];
    const u32 head_slot = frame.at(4u);
    const u32 array = frame.at(8u);
    G[4] = array;
    G[5] = 0xEu;
    call_here(rt, ctx, 0x08ABD5ECu);
    const u32 count = G[2];
    G[4] = head_slot;
    call_here(rt, ctx, 0x08A98A70u);
    u32 done = 0u;
    u32 cursor = array;
    if (static_cast<s32>(count) > 0) {
        do {
            const u32 head = word(rt, head_slot);
            const u32 node = head + 0x14u;
            if (head == 0u) {
                G[4] = 0x08CAB890u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            G[5] = word(rt, cursor);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A85B1Cu);
            const u32 cur = word(rt, node + 4u);
            const u32 end = word(rt, node + 8u);
            if (cur == end) {
                G[4] = node;
                G[5] = cur;
                G[6] = frame.at(0u);
                call_here(rt, ctx, 0x08B8A03Cu);
            } else {
                G[4] = cur;
                G[5] = frame.at(0u);
                if (cur != 0u) call_here(rt, ctx, 0x08A76ABCu);
                put(rt, node + 4u, word(rt, node + 4u) + 4u);
            }
            done += 1u;
            G[4] = frame.at(0u);
            cursor += 4u;
            call_here(rt, ctx, 0x08A5B9ECu);
        } while (count != done);
    }
    G[5] = word(rt, head_slot);
    if (owner != head_slot) {
        G[4] = owner;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    G[4] = head_slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 08A36240: for count (a2) > 0 the float result f20 starts at 1.0. When count >= 2 the object at a3+4 is asked for its
// method +0x54, whose float result becomes f20. Then the object at a3+0 (created through 08A5BB7C when null) gets its method
// +0xC with (a0 = sp+8, a1 = that object); 08A354EC fills sp+4 from a1, a float method call 08A34FB8 takes f20 in f12, and
// 08A5B9EC closes sp+4. The node at sp+8 is then checked: unless it is the sentinel 0x08D74FD0 it goes through 08B60804 and,
// when that returns <= 0, 08B8542C. f20 is restored from the frame.
void func_08A36240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x10u), G[16]);
    put_float(rt, frame.at(0x20u), F[20]);
    const u32 owner = G[5];
    const u32 pair = G[7];
    const s32 count = static_cast<s32>(G[6]);
    if (count > 0) {
        F[20] = 1.0f;
        if (count >= 2) {
            const u32 second = word(rt, pair + 4u);
            if (second == 0u) {
                G[4] = 0x08CACEB8u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 method = word(rt, word(rt, second) + 0x54u);
            G[4] = second;
            call_here(rt, ctx, method);
            F[20] = F[0];
        }
        const u32 first = word(rt, pair);
        if (first == 0u) {
            G[4] = 0x08CACEB8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 vtable = word(rt, first);
        G[5] = first;
        G[4] = frame.at(8u);
        call_here(rt, ctx, word(rt, vtable + 0xCu));
        G[5] = owner;
        G[4] = frame.at(4u);
        call_here(rt, ctx, 0x08A354ECu);
        const u32 slot_value = word(rt, frame.at(4u));
        if (slot_value == 0u) {
            G[4] = 0x08CACF04u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        F[12] = F[20];
        G[5] = word(rt, frame.at(8u));
        G[4] = slot_value;
        call_here(rt, ctx, 0x08A34FB8u);
        G[4] = frame.at(4u);
        call_here(rt, ctx, 0x08A5B9ECu);
        const u32 node = word(rt, frame.at(8u));
        const u32 base = node - 0xCu;
        if (base != 0x08D74FD0u) {
            G[4] = node - 4u;
            G[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<s32>(G[2]) <= 0) {
                G[4] = base;
                G[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
    }
    F[20] = float_at(rt, frame.at(0x20u));
}
void func_08A392C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x10u), G[16]); G[2] = 1u; G[18] = G[5]; G[17] = G[7]; put_float(rt, frame.at(0x24u), F[21]); put_float(rt, frame.at(0x20u), F[20]); if (G[6] == G[2]) { G[16] = word(rt, G[7]); if (G[16] == 0u) { G[4] = 0x08CAD34Cu; call_here(rt, ctx, 0x08A5BB7Cu); } F[21] = 0.0f; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); F[20] = F[0]; } else { G[2] = static_cast<std::int32_t>(G[6]) < 2 ? 1u : 0u; G[1] = 0x3F800000u; F[20] = 1.0f; F[21] = 0.0f; if (G[2] == 0u) { G[16] = word(rt, G[7]); if (G[16] == 0u) { G[4] = 0x08CAD34Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17] + 4u); F[21] = F[0]; if (G[16] == 0u) { G[4] = 0x08CAD34Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); F[20] = F[0]; } } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A391F0u); G[16] = word(rt, frame.at(0u)); F[12] = F[21]; if (G[16] == 0u) { G[4] = 0x08CAD378u; call_here(rt, ctx, 0x08A5BB7Cu); } F[12] = F[21]; F[13] = F[20]; G[4] = G[16]; call_here(rt, ctx, 0x08A38F98u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); F[21] = float_at(rt, frame.at(0x24u)); F[20] = float_at(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_284
} // namespace gt::game

#define HOT284(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_284::name, gt::ReturnKind::kind)
// HOT284(0x0897B5C0u, func_0897B5C0, Word);  // no comparable synthetic case yet
// HOT284(0x08A03ED8u, func_08A03ED8, Word);  // no comparable synthetic case yet
HOT284(0x08A27FB0u, func_08A27FB0, Word);
HOT284(0x08A36240u, func_08A36240, Word);
// HOT284(0x08A392C8u, func_08A392C8, Word);  // no comparable synthetic case yet
