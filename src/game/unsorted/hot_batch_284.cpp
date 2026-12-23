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
// 089A3744: 0896F1BC(a0, a1, a2) first; a non-zero result is returned. Otherwise the record at a2 picks a method by its kind
// at +0x24: kind 1 calls 08A11BF0 and kind 2 calls 08A0BE48, each after 089A3130 (a2 = the result when non-zero). The callee
// fills sp+0 with an object whose method at +0x108 is called (a0 = that object; a null object is reported through 08A5BB7C
// first); a non-zero method result makes the return value 2, then 08A5B9EC is called with sp. Otherwise the return value is 0.
void func_089A3744(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x20u), G[31]);
    const u32 a0 = G[4];
    const u32 a1 = G[5];
    const u32 record = G[6];
    call_here(rt, ctx, 0x0896F1BCu);
    u32 result = G[2];
    if (result == 0u) {
        const u32 kind = word(rt, record + 0x24u);
        if (kind == 1u || kind == 2u) {
            G[4] = a0;
            call_here(rt, ctx, 0x089A3130u);
            G[6] = a0;
            if (G[2] != 0u) G[6] = G[2];
            G[4] = frame.at(0u);
            G[5] = a1;
            call_here(rt, ctx, kind == 1u ? 0x08A11BF0u : 0x08A0BE48u);
            const u32 object = word(rt, frame.at(0u));
            if (object == 0u) {
                G[4] = kind == 1u ? 0x08CA4D34u : 0x08CA4D44u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 method = word(rt, word(rt, object) + 0x108u);
            G[4] = object;
            result = 0u;
            call_here(rt, ctx, method);
            G[3] = 2u;
            G[4] = frame.at(0u);
            if (G[2] != 0u) result = G[3];
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[2] = result;
}
// 089A5BCC: initialises the object at a0 after its base init 089A2528: vtable 0x08CBAD20, a second table pointer at +0x38,
// two zeroed words at +0x120/+0x124, a call 08B85EB8 with a0 = +0x128, the flag word at +0x138 (bits 0-3 cleared, bit 4 set,
// bits 5-6 cleared; then bit 7 from the byte at 0x08CF38F0, bit 8 set, bit 9 cleared), the list heads at +0x154 and +0x16C
// (their sentinel nodes point back to themselves), a call 0896A824 with a0 = the object, and bit 3 set at +0x60.
void func_089A5BCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[31]);
    put(rt, frame.at(0x10u), G[16]);
    const u32 object = G[4];
    G[16] = object;

    // Base init, then the vtable, the second table pointer and two zeroed words.
    call_here(rt, ctx, 0x089A2528u);
    put(rt, object, 0x08CBAD20u);
    put(rt, object + 0x38u, 0x08CBAF78u);
    G[6] = frame.at(0u);
    put(rt, object + 0x120u, 0u);
    put(rt, object + 0x124u, 0u);
    G[4] = object + 0x128u;
    G[5] = 0x08CA4F10u;
    call_here(rt, ctx, 0x08B85EB8u);

    // Flag word at +0x138: bits 0-3 cleared, bit 4 set, bits 5-6 cleared.
    const u32 table = 0x08D74FDCu;
    u32 flags = word(rt, object + 0x138u);
    flags &= ~0xFu;
    flags |= 0x10u;
    flags &= ~(3u << 5);
    put(rt, object + 0x138u, flags);
    put(rt, object + 0x130u, table);
    const u32 slot = object + 0x13Cu;
    put(rt, object + 0x12Cu, table);
    G[5] = 0x08CF6ED8u;
    G[4] = object + 0x150u;
    put(rt, object + 0x134u, 0u);
    const u32 flag_byte = load8(0x08CF38F0u);
    G[6] = flag_byte;
    G[2] = 0x08CF0000u;
    G[7] = slot;
    put(rt, object + 0x13Cu, slot);

    // Bit 7 from the flag byte, bit 8 set, bit 9 cleared.
    flags = (flags & ~(1u << 7)) | ((flag_byte & 1u) << 7);
    flags |= 0x100u;
    flags &= ~(1u << 9);
    put(rt, object + 0x138u, flags);
    put(rt, slot + 4u, slot);
    put(rt, object + 0x144u, 0u);
    put(rt, object + 0x148u, 0u);
    put(rt, object + 0x14Cu, 0u);
    G[3] = flags;
    call_here(rt, ctx, 0x089F09DCu);

    // Two list heads whose sentinel nodes point back to themselves.
    const u32 head_a = object + 0x154u;
    const u32 head_b = object + 0x16Cu;
    const u32 node_a = object + 0x158u;
    const u32 node_b = object + 0x170u;
    put(rt, head_a + 0x14u, 0u);
    G[4] = object;
    G[5] = 0u;
    put(rt, head_a + 0x10u, node_a);
    put(rt, head_a + 4u, 0u);
    put(rt, head_a + 8u, 0u);
    put(rt, head_a + 0xCu, node_a);
    put(rt, head_b + 0x10u, node_b);
    put(rt, head_b + 4u, 0u);
    put(rt, head_b + 0x14u, 0u);
    put(rt, head_b + 8u, 0u);
    put(rt, head_b + 0xCu, node_b);
    G[2] = head_a;
    G[3] = head_b;
    G[6] = node_a;
    G[7] = node_b;

    // Bit 0 set at +0x110, then the object is passed to 0896A824; bit 3 set at +0x60.
    put(rt, object + 0x110u, word(rt, object + 0x110u) | 1u);
    call_here(rt, ctx, 0x0896A824u);
    G[2] = word(rt, object + 0x60u) | 8u;
    put(rt, object + 0x60u, G[2]);
    G[16] = word(rt, frame.at(0x10u));
}
// 0x089F12C4 (a0 = the object, a1 = a value, a2 = a count, a3 = an array of counted texts): builds the object — 0x089FD978(object, a1) first, its vtable at +0,
// 0x08A76ABC(object + 0x1C, a1), and the three words at +0x20 / +0x24 / +0x28 zeroed. 0x08A5BC20(count * 4, 4) makes an array that +0x20 and +0x24 point at,
// +0x28 at its end; 0x08A76AA0(sp + 4) prepares a slot and 0x08B85AF4(array, count, sp + 4, sp) turns the texts into the array, then sp + 4 is released. With a
// count above 0 each of the array's words, 4 bytes apart, takes the array of texts' entry unless it is the same pointer (0x08A5BAD8), the array being read
// again from the object's +0x20 for every step.
void func_089F12C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], first = ctx.gpr[5], count = ctx.gpr[6], source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame,
                         {{31u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[23] = count;
    ctx.gpr[22] = self;
    ctx.gpr[21] = 0u;
    ctx.gpr[19] = source;
    ctx.gpr[20] = source;
    const u32 holder = self + 0x20u;
    ctx.gpr[18] = holder;
    const u32 bytes = count << 2u;
    ctx.gpr[17] = bytes;
    ctx.gpr[16] = first;
    call_set(rt, ctx, 0x089FD978u, {self, first});
    put(rt, self, 0x08CBA5F8u);
    call_set(rt, ctx, 0x08A76ABCu, {self + 0x1Cu, first});
    put(rt, self + 0x20u, 0u);
    ctx.gpr[16] = frame.at(0x4u);
    put(rt, holder + 0x4u, 0u);
    put(rt, holder + 0x8u, 0u);
    const u32 block = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    ctx.gpr[19] = block;
    put(rt, holder + 0x8u, block + bytes);
    put(rt, self + 0x20u, block);
    put(rt, holder + 0x4u, block);
    call_set(rt, ctx, 0x08A76AA0u, {frame.at(0x4u)});
    call_set(rt, ctx, 0x08B85AF4u, {block, count, frame.at(0x4u), frame.at(0x0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    ctx.gpr[19] = word(rt, self + 0x20u);
    put(rt, holder + 0x4u, bytes + ctx.gpr[19]);
    if (static_cast<s32>(count) > 0) {
        for (;;) {
            const u32 slot = (ctx.gpr[21] << 2u) + ctx.gpr[19];
            ctx.gpr[21] += 1u;
            ctx.gpr[2] = slot;  // returned when the last entry is already in place
            if (ctx.gpr[20] != slot) call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, ctx.gpr[20])});
            const bool more = count != ctx.gpr[21];
            ctx.gpr[20] += 4u;
            if (!more) break;
            ctx.gpr[19] = word(rt, self + 0x20u);
        }
    }
}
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
HOT284(0x089A3744u, func_089A3744, Word);
HOT284(0x089A5BCCu, func_089A5BCC, Word);
HOT284(0x089F12C4u, func_089F12C4, Word);
// HOT284(0x08A03ED8u, func_08A03ED8, Word);  // no comparable synthetic case yet
HOT284(0x08A27FB0u, func_08A27FB0, Word);
HOT284(0x08A36240u, func_08A36240, Word);
// HOT284(0x08A392C8u, func_08A392C8, Word);  // no comparable synthetic case yet
