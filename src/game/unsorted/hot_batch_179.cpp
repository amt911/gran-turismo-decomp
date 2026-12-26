// Hot batch 179: fourteen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_179 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
// Release the object a member points at (`release(member)`), then clear the member.
void release_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 release) {
    const u32 self = ctx.gpr[4];
    const u32 member = word(rt, self + offset);
    ctx.gpr[2] = member;
    if (member != 0u) {
        call(rt, ctx, release, {member});
        put(rt, self + offset, 0u);
    }
}
// Base constructor, then the vtable; v0 is left holding the vtable.
void construct_with_vtable(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 base, u32 vtable) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, base, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}
// `0x08966174(self)`, then a signed half of the state at self + 0x80 (0 when the check fails).
void state_half(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    s32 value = 0;
    if (call(rt, ctx, 0x08966174u, {self}) != 0u) value = static_cast<std::int16_t>(half_at(rt, word(rt, self + 0x80u) + offset));
    ctx.gpr[2] = static_cast<u32>(value);
}
// `0x08A53224(self, &slot)` with the slot holding the global at `address`; returns self.
void report_global(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 address, u32 slot) {
    const u32 self = ctx.gpr[4];
    put(rt, slot, word(rt, address));
    call(rt, ctx, 0x08A53224u, {self, slot});
    ctx.gpr[2] = self;
}

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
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

// The forward element copies at 0x08C3EB40 / 0x08C4B040 and their twins: 8-byte elements (copied as two words, the
// second first) or 4-byte ones (two halves) from a0 while a0 != a1, into a2 unless it is null. Both leave the registers
// where the loop's blocks do: a0 and the cursor a2 end at a1, a3 and v0 at the destination's end; with nothing to copy
// a0 stays a1, a2 and a3 keep the destination and v0 is that destination.
void copy_word_elements(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = ctx.gpr[5];
    u32 source = ctx.gpr[4];
    u32 dest = ctx.gpr[6];
    u32 cursor = dest;
    if (source != end) {
        do {
            cursor = source + 8u;
            if (dest != 0u) {
                const u32 high = word(rt, source + 4u);
                const u32 low = word(rt, source);
                put(rt, dest + 4u, high);
                put(rt, dest, low);
            }
            source = cursor;
            dest += 8u;
        } while (cursor != end);
    }
    ctx.gpr[4] = source;
    ctx.gpr[6] = cursor;
    ctx.gpr[7] = dest;
    ctx.gpr[2] = dest;
}
void copy_half_elements(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = ctx.gpr[5];
    u32 source = ctx.gpr[4];
    u32 dest = ctx.gpr[6];
    u32 cursor = dest;
    if (source != end) {
        do {
            cursor = source + 4u;
            if (dest != 0u) {
                const u32 high = half_at(rt, source + 2u);
                const u32 low = half_at(rt, source);
                set_half(rt, dest + 2u, high);
                set_half(rt, dest, low);
            }
            source = cursor;
            dest += 4u;
        } while (cursor != end);
    }
    ctx.gpr[4] = source;
    ctx.gpr[6] = cursor;
    ctx.gpr[7] = dest;
    ctx.gpr[2] = dest;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088910E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; G[4] = word(rt, G[4] + 0x8Cu); call_here(rt, ctx, 0x088DAD00u); G[4] = word(rt, G[16] + 0x94u); G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 0x20u); } G[16] = s0; jump(ctx, G[25]); }
void func_08891D28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[5] &= 0xFFu; G[2] = 1u; if (G[5] != G[2]) call_here(rt, ctx, 0x088918F8u); else call_here(rt, ctx, 0x08891C5Cu); }
// Returns 1000 * a1 + (signed byte at *a0) * 0x14C (the product goes through HI:LO) + *a0 + 0x38, the address of a record in a table.
void func_088936F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 block = word(rt, G[4]);
    const u32 base = ((G[5] << 7) - (G[5] << 2) + G[5]) << 3;
    const s32 tag = static_cast<s32>(sext(load8(block), 8u));
    ctx.lo = base;
    const std::int64_t sum = static_cast<std::int64_t>((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) + static_cast<std::int64_t>(tag) * 0x14C;
    ctx.lo = static_cast<std::uint32_t>(sum);
    ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(sum) >> 32);
    G[2] = ctx.lo + block + 0x38u;
}
void func_088DC1B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 0x30u); G[6] = G[4]; if (G[3] != G[5]) { G[3] = G[5]; put(rt, G[6] + 0x30u, G[5]); } G[2] = word(rt, G[6] + 0x130u); store8(G[2] + 1u, G[3]); G[3] = word(rt, G[6] + 0x640u); G[4] = G[3]; if (G[3] == 0u) return; G[5] = load8(G[6] + 0x30u); jump(ctx, 0x088E649Cu); }
void func_08927A88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[16]; call_here(rt, ctx, 0x08927A0Cu); G[4] = G[16]; call_here(rt, ctx, 0x08B507B8u); G[2] = G[16]; } G[16] = s0; }
// Returns the low word of HI:LO after adding a1 * word(a0+0xC) to word(a0+0x10), plus 4u; 0 when a1 is negative or not below word(a0+8).
void func_0893A104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const s32 index = static_cast<s32>(G[5]);
    if (index < 0 || index >= static_cast<s32>(word(rt, self + 8u))) {
        G[2] = 0u;
        return;
    }
    ctx.lo = word(rt, self + 0x10u);
    const u32 scale = word(rt, self + 0xCu);
    const std::int64_t sum = static_cast<std::int64_t>((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) + static_cast<std::int64_t>(index) * static_cast<std::int32_t>(scale);
    ctx.lo = static_cast<std::uint32_t>(sum);
    ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(sum) >> 32);
    G[2] = ctx.lo + 4u;
}
// Returns the low word of HI:LO after adding a1 * word(a0+0xC) to word(a0+0x10), plus 8u; 0 when a1 is negative or not below word(a0+8).
void func_0893A3A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const s32 index = static_cast<s32>(G[5]);
    if (index < 0 || index >= static_cast<s32>(word(rt, self + 8u))) {
        G[2] = 0u;
        return;
    }
    ctx.lo = word(rt, self + 0x10u);
    const u32 scale = word(rt, self + 0xCu);
    const std::int64_t sum = static_cast<std::int64_t>((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) + static_cast<std::int64_t>(index) * static_cast<std::int32_t>(scale);
    ctx.lo = static_cast<std::uint32_t>(sum);
    ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(sum) >> 32);
    G[2] = ctx.lo + 8u;
}
// Returns the low word of HI:LO after adding a1 * word(a0+0xC) to word(a0+0x10), plus 0x10u; 0 when a1 is negative or not below word(a0+8).
void func_0893A3DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const s32 index = static_cast<s32>(G[5]);
    if (index < 0 || index >= static_cast<s32>(word(rt, self + 8u))) {
        G[2] = 0u;
        return;
    }
    ctx.lo = word(rt, self + 0x10u);
    const u32 scale = word(rt, self + 0xCu);
    const std::int64_t sum = static_cast<std::int64_t>((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) + static_cast<std::int64_t>(index) * static_cast<std::int32_t>(scale);
    ctx.lo = static_cast<std::uint32_t>(sum);
    ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(sum) >> 32);
    G[2] = ctx.lo + 0x10u;
}
void func_08AC1028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[9] &= 0xFFu; G[3] = word(rt, G[8] + 4u); G[2] = word(rt, G[8]); G[8] = frame.at(0u); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08AC0F08u); }
void func_08AC4658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08C7ACD8u); G[4] = 0x08CFFCB8u; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08CFFCF4u; call_here(rt, ctx, 0x08B2B6F4u); G[4] = G[2]; } jump(ctx, 0x08B35254u); }
void func_08AD22D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08AD2060u); G[4] = G[16] + 0x2A4u; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08C3DDB8u); }
void func_08B0DD50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[2] = G[4]; G[8] = G[5]; G[4] = word(rt, G[4] + 0x38u); G[5] = G[2]; G[7] = G[6]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x74u); G[6] = G[8]; call_here(rt, ctx, G[2]); }
void func_08B1213C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B343D0u); G[4] = 0u; G[5] = 0u; if (static_cast<std::int32_t>(G[3]) >= 0) { G[4] = G[2]; G[5] = G[3]; } G[2] = G[4]; G[3] = G[5]; }
void func_08B13358(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[4] += 0x4D8u; call_here(rt, ctx, 0x08B2EEB8u); G[4] = 0x08CB4B88u; G[5] = 0u; call_here(rt, ctx, 0x08B1D7F0u); G[4] = G[2]; } jump(ctx, 0x08C7B220u); }
void func_08B19FF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = G[4] + 0x18u; G[3] = word(rt, G[4] + 0x18u); G[16] = G[4]; if (G[3] != 0u) { G[4] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[4] = G[16] + 0x10u; } G[16] = s0; jump(ctx, 0x08B19FECu); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_179
} // namespace gt::game

#define HOT179(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_179::name, gt::ReturnKind::kind)
// HOT179(0x088910E4u, func_088910E4, Word);  // no comparable synthetic case yet
HOT179(0x08891D28u, func_08891D28, Word);
HOT179(0x088936F8u, func_088936F8, Word);
// HOT179(0x088DC1B8u, func_088DC1B8, Word);  // no comparable synthetic case yet
// HOT179(0x08927A88u, func_08927A88, Word);  // no comparable synthetic case yet
HOT179(0x0893A104u, func_0893A104, Word);
HOT179(0x0893A3A4u, func_0893A3A4, Word);
HOT179(0x0893A3DCu, func_0893A3DC, Word);
// HOT179(0x08AC1028u, func_08AC1028, Word);  // no comparable synthetic case yet
// HOT179(0x08AC4658u, func_08AC4658, Word);  // no comparable synthetic case yet
// HOT179(0x08AD22D4u, func_08AD22D4, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT179(0x08B0DD50u, func_08B0DD50, Word);  // no comparable synthetic case yet
// HOT179(0x08B1213Cu, func_08B1213C, DoubleWord);  // no comparable synthetic case yet
// HOT179(0x08B13358u, func_08B13358, Word);  // no comparable synthetic case yet
// HOT179(0x08B19FF4u, func_08B19FF4, Word);  // no comparable synthetic case yet
