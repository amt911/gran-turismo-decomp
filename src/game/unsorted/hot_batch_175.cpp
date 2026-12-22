// Hot batch 175: eleven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_175 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
// Store `tag` as the byte at +4 and return the word there masked to its low byte (what the asm re-reads and writes back).
u32 tag_byte(psprecomp::Runtime &rt, u32 self, u32 tag) {
    set_byte(rt, self + 4u, tag);
    return word(rt, self + 4u) & 0xFFu;
}
// `0x08A9FCD8(word(word(self + 0x14) + 4), &slot)` with the slot cleared first; the raw result.
u32 query_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    put(rt, slot, 0u);
    return call(rt, ctx, 0x08A9FCD8u, {word(rt, word(rt, ctx.gpr[4] + 0x14u) + 4u), slot});
}
// `callee(self, word(source + offset))`; returns self.
void call_with_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 callee, u32 offset) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, callee, {self, word(rt, ctx.gpr[5] + offset)});
    ctx.gpr[2] = self;
}
// A byte stored in a frame slot, then the virtual at `slot_offset` of the object's vtable called as (self, &byte, 1).
void call_virtual_with_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable_offset, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 vtable = word(rt, self);
    set_byte(rt, slot, ctx.gpr[5]);
    call_indirect(rt, ctx, word(rt, vtable + vtable_offset), {self, slot, 1u});
}
// A command {kind, value} posted to the object at word(self + 0x18) (0x088936A4).
void post_kind(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 kind, u32 slot) {
    put(rt, slot + 8u, ctx.gpr[5]);
    put(rt, slot, kind);
    call(rt, ctx, 0x088936A4u, {word(rt, ctx.gpr[4] + 0x18u), slot});
}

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
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap). The
// callers rule out a zero divisor.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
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

void func_08805774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08AB7754u, 0x10u); G[2] = high_half(0x08D69524u); G[5] = word(rt, 0x08D69524u); G[4] = 0x08D6950Cu; jump(ctx, 0x08B49414u); }
// 0x088057CC: three no-argument calls in order (0x08B1E278, 0x08B1DF7C, 0x08B2E250), then 0x08B2B2E4 as a
// tail call (no arguments). Their results are discarded; v0 is the tail target's.
void func_088057CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    call_set(rt, ctx, 0x08B1E278u, {});
    call_set(rt, ctx, 0x08B1DF7Cu, {});
    call_set(rt, ctx, 0x08B2E250u, {});
    tail_call(ctx, 0x08B2B2E4u, {});
}
void func_08817934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = load8(G[4] + 4u); G[4] = (G[2] << 2) + 0x08CDC5FCu; G[2] = G[2] < 4u ? 1u : 0u; G[3] = 0u; if (G[2] != 0u) G[3] = word(rt, G[4]); G[2] = G[3]; }
void func_0881AA18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x088A6C78u, 0x10u); G[3] = (G[2] << 5) - (G[2] << 1); G[2] = G[3] + 0x320u; }
void func_0884F734(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08B35254u, 0x10u); G[3] = high_half(0x08CE2CECu); G[2] = word(rt, 0x08CE2CECu) - 1u; put(rt, 0x08CE2CECu, G[2]); }
void func_0885C1D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = word(rt, G[4]); G[2] = G[5] << 6; G[5] <<= 3; G[2] -= G[5]; G[3] = word(rt, G[8]); G[4] = (G[2] << 3) - G[2] + G[3]; G[5] = G[6]; G[6] = G[7]; jump(ctx, 0x0885D868u); }
void func_0885F004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[5] &= 0xFFu; G[3] = word(rt, G[2] + 0x5ACu); G[4] = G[3]; if (G[3] == 0u) return; jump(ctx, 0x088D6918u); }
void func_0886A9E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[5]; G[5] = G[4] + 0x64u; G[4] = G[3]; if (G[3] == 0u) return; G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x20u); G[25] = G[2]; jump(ctx, G[25]); }
void func_0887ED1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[5] = word(rt, G[5] + 0x74u); call_here(rt, ctx, 0x08882B20u); G[2] = G[16]; } G[16] = s0; }
void func_0888B670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0xB0u); G[2] = 0x10u; put(rt, frame.at(8u), G[5]); G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); G[4] = word(rt, G[4] + 0x18u); call_here(rt, ctx, 0x088936A4u); }
void func_0888B69C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xB0u);
    post_kind(rt, ctx, 0x11u, frame.at(0x0u));
}
void func_0888B71C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xB0u);
    post_kind(rt, ctx, 0x22u, frame.at(0x0u));
}
void func_0888C0B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0xB0u); G[2] = 0x20u; put(rt, frame.at(8u), G[5]); G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); G[4] = word(rt, G[4] + 0x18u); call_here(rt, ctx, 0x088936A4u); }
void func_08893B80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = 0u; G[4] = static_cast<std::int32_t>(G[5]) < 0xB ? 1u : 0u; if (static_cast<std::int32_t>(G[5]) >= 0) { G[2] = 0x08CDD054u; G[3] = (G[5] << 2) + G[2]; if (G[4] != 0u) G[6] = word(rt, G[3]); } G[2] = G[6]; }
void func_0889496C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[2] = word(rt, G[4] + 0x54u); G[3] = word(rt, G[4] + 0x58u); G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); call_here(rt, ctx, 0x088B160Cu); }
void func_0889658C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[2] = word(rt, G[4] + 0x58u); G[3] = word(rt, G[4] + 0x5Cu); G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); call_here(rt, ctx, 0x088B160Cu); }
// 0x088970EC: clamp `value` (a1): anything at or above 0x65 becomes 0x64, a negative value keeps its sign-extended
// byte, anything else becomes 0; store the clamped value + 1 as the byte at word(self) + 0xAD.
void func_088970EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = G[5];
    const bool below_limit = static_cast<std::int32_t>(value) < 0x65;
    const bool negative = static_cast<std::int32_t>(value) < 0;
    G[5] = sext(value, 8u);
    u32 clamped = 0x64u;
    if (below_limit) {
        clamped = negative ? 0u : G[5];
    }
    const u32 self_target = word(rt, G[4]);
    G[6] = clamped;
    G[3] = self_target;
    G[2] = clamped + 1u;
    store8(self_target + 0xADu, G[2]);
}
void func_088A2898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(4u), G[6]); G[6] = frame.at(0u); store8(frame.at(8u), 0u); store8(frame.at(9u), 0u); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x088A26E0u); }
void func_088B04F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[6] = frame.at(0u); G[16] = G[4]; call_here(rt, ctx, 0x08B93CD8u); G[2] = G[16]; } G[16] = s0; }
// 0x088BF94C: reset the object at word(self + 0x24) (tag byte at +0x10 and +0x15, zeroes at +0x20/+0x54/+0x7C/+0x80/+0x84),
// then tail-call 0x088BF82C with the second argument as the new self.
void func_088BF94C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[5] + 0x24u); G[3] = G[4] & 0xFFu; G[4] = G[5]; store8(G[2] + 0x15u, G[3]); put(rt, G[2] + 0x84u, 0u); store8(G[2] + 0x10u, G[3]); put(rt, G[2] + 0x20u, 0u); put(rt, G[2] + 0x54u, 0u); put(rt, G[2] + 0x7Cu, 0u); put(rt, G[2] + 0x80u, 0u); jump(ctx, 0x088BF82Cu); }
// 0x088CEA34: initialise the fields at +0xE8 (1.0f) and +0x130 (0x78) and clear the five words at
// +0x128/+0x12C/+0x134/+0x138/+0x13C.
void func_088CEA34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 one = bits_of(1.0f);
    ctx.fpr[0] = 1.0f;
    put(rt, self + 0xE8u, one);
    put(rt, self + 0x130u, 0x78u);
    put(rt, self + 0x134u, 0u);
    put(rt, self + 0x128u, 0u);
    put(rt, self + 0x12Cu, 0u);
    put(rt, self + 0x138u, 0u);
    put(rt, self + 0x13Cu, 0u);
    ctx.gpr[2] = 0x78u;
}
void func_088CFA28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 base = call(rt, ctx, 0x088CF978u, {self});
    ctx.gpr[2] = word(rt, self + 0xB4u) + base;
}
// 0x088D0590: copy the 16 floats at self to self + 0x40, then tail-call 0x088D04FC with self + 0x90 as self
// and self + 0x88 as the second argument.
void func_088D0590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    for (u32 i = 0; i < 0x10u; ++i) {
        const float value = float_at(rt, self + i * 4u);
        ctx.fpr[0] = value;
        put(rt, self + 0x40u + i * 4u, bits_of(value));
    }
    ctx.gpr[3] = 0x10u;
    ctx.gpr[2] = self + 0x40u;
    ctx.gpr[5] = self + 0x88u;
    ctx.gpr[4] = self + 0x90u;
    jump(ctx, 0x088D04FCu);
}
void func_088D097C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 extra = word(rt, self + 0x70u);
    put(rt, self + 0x78u, call(rt, ctx, 0x088D0974u, {self, ctx.gpr[5], extra}));
}
void func_088D2674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] += 0x23Cu; G[3] = 0u; G[6] = 0x10u; do { G[2] = word(rt, G[4]); G[3] += 1u; G[4] += 0xCu; put(rt, G[5], G[2]); G[5] += 4u; } while (G[3] != G[6]); }
void func_088D6958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x088F8D58u, {word(rt, ctx.gpr[4] + 0x14Cu)});
    u32 value = 0u;
    if (found != 0u) value = byte_at(rt, found + 0xCu);
    ctx.gpr[2] = value;
}
void func_088DA550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[5] << 5; G[2] = (G[5] << 7) - G[3]; G[4] = word(rt, G[4] + 0xC0u); G[2] = (G[2] - G[5]) << 3; G[3] = ~G[6]; if (G[3] == 0u) G[6] = G[5]; G[4] += G[2]; G[5] = G[7]; jump(ctx, 0x088E7EDCu); }
void func_088E48B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[2] = load8(G[4] + 0x52Cu); G[6] = 0u; if (G[2] != 0u) { G[2] = word(rt, G[4] + 0x500u); G[3] = word(rt, G[4] + 0x504u); G[6] = 1u; put(rt, G[5], G[2]); put(rt, G[5] + 4u, G[3]); } G[2] = G[6]; }
// 0x088E4B08: store a1..t1 into the five words at +0xB0..+0xC0 of the object at word(self), re-reading the
// pointer for each store as the asm does.
void func_088E4B08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, word(rt, self) + 0xB0u, ctx.gpr[5]);
    put(rt, word(rt, self) + 0xB4u, ctx.gpr[6]);
    put(rt, word(rt, self) + 0xB8u, ctx.gpr[7]);
    put(rt, word(rt, self) + 0xBCu, ctx.gpr[8]);
    const u32 object = word(rt, self);
    put(rt, object + 0xC0u, ctx.gpr[9]);
    ctx.gpr[2] = object;
    ctx.gpr[3] = object;
}
void func_088E511C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[2] = 0xFFFFFFFFu; G[3] = word(rt, G[4] + 0x548u); G[5] = 1u; if (G[3] != G[2]) { G[2] = word(rt, G[4] + 0x54Cu); if (G[3] == G[2]) { G[2] = G[5]; return; } } G[5] = 0u; G[2] = 0u; }
// 0x088E84B8: store a2/a3 at self + 0x2D8/+0x2DC; when the object at self + 0x2E4 exists and self + 0x1C is
// clear, store them there too (at +0x18/+0x1C).
void func_088E84B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = word(rt, self + 0x2E4u);
    ctx.gpr[3] = target;
    put(rt, self + 0x2D8u, ctx.gpr[6]);
    put(rt, self + 0x2DCu, ctx.gpr[7]);
    if (target == 0u) return;
    const u32 link = word(rt, self + 0x1Cu);
    ctx.gpr[2] = link;
    if (link != 0u) return;
    put(rt, target + 0x18u, ctx.gpr[6]);
    put(rt, target + 0x1Cu, ctx.gpr[7]);
}
void func_088EB35C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[4] = word(rt, G[4] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x44u); call_here(rt, ctx, G[2]); } G[2] = 1u; }
// 0x088ECA54: when the table at self + 0x11C exists, mark its entry at index a1 (a halfword) as 0xFFFF and clear
// the byte at the table's +0x1A; always clear the byte at self + a1 + 0x4B8.
void func_088ECA54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 table = word(rt, self + 0x11Cu);
    u32 result = index << 1;
    if (table != 0u) {
        result = 0xFFFFFFFFu;
        store16((index << 1) + table, result);
        set_byte(rt, word(rt, self + 0x11Cu) + 0x1Au, 0u);
    }
    set_byte(rt, self + index + 0x4B8u, 0u);
    ctx.gpr[3] = table;
    ctx.gpr[2] = result;
}
// 0x08900DE8: element `index` (a1) of the 8-byte records at word(self + 0x48), or 0 when the signed index is not
// below the count at self + 0x44.
void func_08900DE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 element = 0u;
    if (index < static_cast<s32>(word(rt, self + 0x44u)))
        element = word(rt, word(rt, self + 0x48u) + static_cast<u32>(index) * 8u);
    ctx.gpr[3] = self;
    ctx.gpr[2] = element;
}
// func_08900DE8 with other constants:
void func_08900EF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 element = 0u;
    if (index < static_cast<s32>(word(rt, self + 0x10u)))
        element = word(rt, word(rt, self + 0x14u) + static_cast<u32>(index) * 8u);
    ctx.gpr[3] = self;
    ctx.gpr[2] = element;
}
void func_089099FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x10u); G[4] = 0u; if (G[2] != 0u) { G[3] = (G[5] << 1) + G[2]; G[2] = G[5] < load16(G[2]) ? 1u : 0u; if (G[2] != 0u) G[4] = load16(G[3] + 2u); } G[2] = G[4]; }
// 0x0890B428: address of element `index` (a1) of the 12-byte records at self + 0x44, or 0 when the signed index is
// not below the count at self + 0x5C.
void func_0890B428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 address = 0u;
    if (index < static_cast<s32>(word(rt, self + 0x5Cu)))
        address = self + static_cast<u32>(index) * 12u + 0x44u;
    ctx.gpr[3] = address;
    ctx.gpr[2] = address;
}
// 0x08910838: sign-extended byte `index` (a1) of row `row` (a0, 24 bytes each) of the table at 0x08CDD81C; f1 gets
// its bit pattern and f0 its value as a float.
void func_08910838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 row = ctx.gpr[4];
    const u32 value = sext(byte_at(rt, 0x08CDD81Cu + row * 24u + ctx.gpr[5]), 8u);
    ctx.fpr[1] = std::bit_cast<float>(value);
    ctx.fpr[0] = static_cast<float>(static_cast<s32>(value));
    ctx.gpr[3] = value;
    ctx.gpr[2] = 0x08CDD81Cu;
}
// 0x0891A898: copy the four floats at source + 0xD4 to dest; f0 ends as the fourth, f1 as the third.
void func_0891A898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4];
    const u32 source = ctx.gpr[5] + 0xD4u;
    for (u32 i = 0; i < 0x10u; i += 4u) {
        const float value = float_at(rt, source + i);
        if (i == 8u) ctx.fpr[1] = value;
        else ctx.fpr[0] = value;
        put(rt, dest + i, bits_of(value));
    }
    ctx.gpr[2] = dest;
}
void func_0891A8C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_member(rt, ctx, 0x0891A898u, 0x1F8u);
}
// 0x0891A9B4: copy the four floats at source + 0xC4 to dest; f0 ends as the fourth, f1 as the third.
void func_0891A9B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4];
    const u32 source = ctx.gpr[5] + 0xC4u;
    for (u32 i = 0; i < 0x10u; i += 4u) {
        const float value = float_at(rt, source + i);
        if (i == 8u) ctx.fpr[1] = value;
        else ctx.fpr[0] = value;
        put(rt, dest + i, bits_of(value));
    }
    ctx.gpr[2] = dest;
}
void func_0891A9E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_member(rt, ctx, 0x0891A9B4u, 0x1F8u);
}
void func_089264E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[6] = 1u; G[16] = G[4]; call_here(rt, ctx, 0x08926488u); put(rt, G[16] + 0x2Cu, 0u); } G[16] = s0; }
void func_089277BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x089277B4u); G[4] = G[2]; G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 8u); G[25] = G[2]; } jump(ctx, G[25]); }
void func_089279B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x089277B4u); G[4] = G[2]; G[5] = G[16]; } G[16] = s0; jump(ctx, 0x08926AB8u); }
void func_089279E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x089277B4u); G[4] = G[2]; G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 0x2Cu); G[25] = G[2]; } jump(ctx, G[25]); }
void func_08927EAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x1FB0u); G[4] = G[5]; G[5] = G[2]; call_with(rt, ctx, 0x088DF13Cu, 0x10u); G[2] = word(rt, G[2] + 0x54u) != 0u ? 1u : 0u; }
// 0x089281B8: copy the four floats at source + 0x20F4 to dest; f0 ends as the fourth, f1 as the third.
void func_089281B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4];
    const u32 source = ctx.gpr[5] + 0x20F4u;
    for (u32 i = 0; i < 0x10u; i += 4u) {
        const float value = float_at(rt, source + i);
        if (i == 8u) ctx.fpr[1] = value;
        else ctx.fpr[0] = value;
        put(rt, dest + i, bits_of(value));
    }
    ctx.gpr[2] = dest;
}
// 0x0892A92C: round the signed value a0 to a multiple of 4 (adding 2 or -2 before the shift) and clamp it to
// [-0x2000, 0x2000].
void func_0892A92C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const s32 value = static_cast<s32>(ctx.gpr[4]);
    u32 rounded = sra(static_cast<u32>(value < 0 ? value - 2 : value + 2), 2u);
    if (static_cast<s32>(rounded) < -0x2000) rounded = 0xFFFFE000u;
    if (static_cast<s32>(rounded) >= 0x2000) rounded = 0x2000u;
    ctx.gpr[3] = 0xFFFFE000u;
    ctx.gpr[2] = rounded;
}
void func_089312B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x089363FCu); G[4] = word(rt, G[2] + 0x1ECu); G[5] = G[16]; } G[16] = s0; jump(ctx, 0x08937D90u); }
void func_0895EDD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[1] = 0x40C90FDBu; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[14] = psp_mul(ctx.fpr[14], ctx.fpr[0]); ctx.fpr[13] = psp_mul(ctx.fpr[13], ctx.fpr[13]); ctx.fpr[12] = psp_mul(ctx.fpr[14], ctx.fpr[12]); ctx.fpr[14] = psp_mul(ctx.fpr[14], ctx.fpr[12]); ctx.fpr[13] = ctx.fpr[14] / ctx.fpr[13]; put(rt, G[5], bits_of(ctx.fpr[14])); put(rt, G[4], bits_of(ctx.fpr[13])); }
void func_0896147C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08961468u, {self});
    ctx.gpr[2] = 1u;
    set_byte(rt, self + 0x48u, 1u);
}
void func_089833D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B2E05Cu); put(rt, G[16] + 0xD8u, G[2]); put(rt, G[16] + 0xDCu, G[3]); } G[16] = s0; }
void func_089CDFC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x178u); G[3] = (G[2] << 4) - (G[2] << 2) + 0x160u; G[2] <<= 2; G[4] += G[3]; G[5] = word(rt, G[4]); G[2] = sra(word(rt, G[4] + 4u) - G[5], 2u); }
void func_089CE0F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4] + 0x188u); call_here(rt, ctx, 0x089CDFC4u); G[16] = G[16] != 0u ? 1u : 0u; G[2] += G[16]; } G[16] = s0; }
void func_089E6B00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x180u); G[3] = (G[2] << 4) - (G[2] << 2) + 0x160u; G[2] <<= 2; G[4] += G[3]; G[5] = word(rt, G[4] + 8u); G[2] = sra(word(rt, G[4] + 0xCu) - G[5], 2u); }
void func_089FAEC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[4]); G[3] = 1u; G[2] = sra(word(rt, G[4] + 4u) - G[5], 5u); if (G[2] != G[3]) { G[2] = word(rt, G[4] + 0xCu); return; } G[2] = word(rt, G[5] + 0x10u); }
void func_08A0AD70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_member(rt, ctx, 0x089F9ED4u, 0x10u);
}
void func_08A1B34C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08ACB0D8u); G[4] = G[16] + 8u; put(rt, G[16] + 8u, 0u); } G[16] = s0; jump(ctx, 0x08ACA948u); }
// func_08A1B34C with other constants:
void func_08A1B320(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08ACB0D8u); G[4] = G[16] + 8u; put(rt, G[16] + 8u, 0u); } G[16] = s0; jump(ctx, 0x08ACA948u); }
void func_08A32A14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[4]; G[3] = G[4] + 0x408u; put(rt, G[4] + 0x408u, 0u); G[6] = G[5]; G[4] = G[3]; store8(G[2], 0u); G[5] = 0u; put(rt, G[2] + 4u, 0u); put(rt, G[3] + 4u, 0u); put(rt, G[3] + 8u, 0u); jump(ctx, 0x08C1ABE0u); }
// func_08A32A14 with other constants:
void func_08A32BC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[4]; G[3] = G[4] + 0x408u; put(rt, G[4] + 0x408u, 0u); G[6] = G[5]; G[4] = G[3]; store8(G[2], 0u); G[5] = 0u; put(rt, G[2] + 4u, 0u); put(rt, G[3] + 4u, 0u); put(rt, G[3] + 8u, 0u); jump(ctx, 0x08C1ABE0u); }
void func_08A3A4A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = word(rt, G[4] + 0x18u); G[2] = G[4]; G[3] = G[5] & 0xFFu; G[5] = G[3]; G[4] = G[6]; store8(G[2] + 0x2Cu, G[3]); if (G[6] == 0u) return; jump(ctx, 0x08ABCBECu); }
void func_08A61714(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; call_here(rt, ctx, 0x08AA64DCu); put(rt, G[16] + 8u, G[2]); } G[16] = s0; }
void func_08A644FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store8(G[4] + 4u, G[5]); G[2] = G[4]; G[5] = word(rt, G[4] + 4u); G[3] = 0x08CD2868u; put(rt, G[4], G[3]); G[5] &= 0xFFu; G[4] += 8u; put(rt, G[2] + 4u, G[5]); G[5] = G[6]; jump(ctx, 0x08A6972Cu); }
// func_08A644FC with other constants:
void func_08A64528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store8(G[4] + 4u, G[5]); G[2] = G[4]; G[5] = word(rt, G[4] + 4u); G[3] = 0x08CD2868u; put(rt, G[4], G[3]); G[5] &= 0xFFu; G[4] += 8u; put(rt, G[2] + 4u, G[5]); G[5] = G[6]; jump(ctx, 0x08A6972Cu); }
void func_08A677E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = tag_byte(rt, self, 0x2Bu);
    put(rt, self + 8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self + 4u, tag);
    put(rt, self, 0x08CD2F48u);
    ctx.gpr[2] = 0x08CD2F48u;
}
// func_08A677E4 with other constants:
void func_08A677B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = tag_byte(rt, self, 0x2Bu);
    put(rt, self + 8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self + 4u, tag);
    put(rt, self, 0x08CD2F48u);
    ctx.gpr[2] = 0x08CD2F48u;
}
void func_08A685F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = tag_byte(rt, self, 0x3Bu);
    put(rt, self + 8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self + 4u, tag);
    put(rt, self, 0x08CD32D8u);
    ctx.gpr[2] = 0x08CD32D8u;
}
void func_08A686D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = tag_byte(rt, self, 0x3Cu);
    put(rt, self + 8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self + 4u, tag);
    put(rt, self, 0x08CD3410u);
    ctx.gpr[2] = 0x08CD3410u;
}
void func_08A679B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = tag_byte(rt, self, 0x2Du);
    set_byte(rt, self + 0xCu, ctx.gpr[6]);
    put(rt, self + 4u, tag);
    put(rt, self, 0x08CD2F98u);
    put(rt, self + 8u, ctx.gpr[5]);
    ctx.gpr[2] = 0x08CD2F98u;
}
// func_08A679B8 with other constants:
void func_08A6798C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = tag_byte(rt, self, 0x2Du);
    set_byte(rt, self + 0xCu, ctx.gpr[6]);
    put(rt, self + 4u, tag);
    put(rt, self, 0x08CD2F98u);
    put(rt, self + 8u, ctx.gpr[5]);
    ctx.gpr[2] = 0x08CD2F98u;
}
void func_08A67DB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = tag_byte(rt, self, 0x31u);
    put(rt, self + 0xCu, ctx.gpr[6]);
    put(rt, self + 4u, tag);
    put(rt, self, 0x08CD3038u);
    put(rt, self + 8u, ctx.gpr[5]);
    ctx.gpr[2] = 0x08CD3038u;
}
// func_08A67DB8 with other constants:
void func_08A67D8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = tag_byte(rt, self, 0x31u);
    put(rt, self + 0xCu, ctx.gpr[6]);
    put(rt, self + 4u, tag);
    put(rt, self, 0x08CD3038u);
    put(rt, self + 8u, ctx.gpr[5]);
    ctx.gpr[2] = 0x08CD3038u;
}
void func_08A68620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = tag_byte(rt, self, 0x3Bu);
    put(rt, self + 8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self + 4u, tag);
    put(rt, self, 0x08CD32D8u);
    ctx.gpr[2] = 0x08CD32D8u;
}
void func_08A68700(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 tag = tag_byte(rt, self, 0x3Cu);
    put(rt, self + 8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self + 4u, tag);
    put(rt, self, 0x08CD3410u);
    ctx.gpr[2] = 0x08CD3410u;
}
void func_08A68D78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call_virtual_with_byte(rt, ctx, 0x108u, frame.at(0x0u));
}
void func_08A6986C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 raw = query_slot(rt, ctx, frame.at(0x0u));
    ctx.gpr[2] = raw & 0xFFFFu;
}
void func_08A69898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 raw = query_slot(rt, ctx, frame.at(0x0u));
    ctx.gpr[2] = raw & 0xFFu;
}
void func_08A69914(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 raw = query_slot(rt, ctx, frame.at(0x0u));
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(raw)));
}
void func_08A69940(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 raw = query_slot(rt, ctx, frame.at(0x0u));
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(raw)));
}
void func_08A69D3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); G[2] = G[3] - 1u; put(rt, G[4], G[2]); G[2] = 1u; if (G[3] != G[2]) return; jump(ctx, 0x08A69CBCu); }
void func_08A72600(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08A5D444u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A8DC58u); }
void func_08A80288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08A5D444u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A8DC28u); }
void func_08A86C50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08A5D444u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A8DBF8u); }
void func_08A98290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08A5D444u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A8DC88u); }
void func_08A9E32C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[6]; G[4] = word(rt, G[4] + 0x20u); call_here(rt, ctx, 0x08BEED1Cu); G[2] = G[16]; } G[16] = s0; }
void func_08AA18F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call_virtual_with_byte(rt, ctx, 0x10Cu, frame.at(0x0u));
}
void func_08AA199C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call_virtual_with_byte(rt, ctx, 0x10Cu, frame.at(0x0u));
}
void func_08AAE224(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_member(rt, ctx, 0x08A6A40Cu, 0x10u);
}
void func_08ABA410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08AD3C38u); G[4] = G[2]; G[5] = G[16]; } G[16] = s0; jump(ctx, 0x08AD3CB0u); }
// 0x08ABA57C: 0x08AD3B00() runs first (result discarded), then 0x08B2B6F4(0x08CFFA54) makes a handle and
// 0x08B35254(handle) runs as a tail call.
void func_08ABA57C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    call_set(rt, ctx, 0x08AD3B00u, {});
    const u32 handle = call_set(rt, ctx, 0x08B2B6F4u, {0x08CFFA54u});
    tail_call(ctx, 0x08B35254u, {handle});
}
void func_08AC2BAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, 0x08CFFCA0u); G[5] = G[4]; G[4] = G[2]; if (G[2] == 0u) return; G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 0x5Cu); jump(ctx, G[25]); }
void func_08AD0878(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B2F0D4u); G[2] = high_half(0x08CFFAACu); G[4] = word(rt, 0x08CFFAACu); G[3] = word(rt, G[4]); G[25] = word(rt, G[3] + 0x24u); } jump(ctx, G[25]); }
// 0x08AD0FAC: write 1.0f at +0x1C/+0x08/+0x10/+0x14/+0x18 and 0 at +0x00/+0x04/+0x0C.
void func_08AD0FAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 one = bits_of(1.0f);
    ctx.fpr[0] = 1.0f;
    put(rt, self + 0x1Cu, one);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, one);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, one);
    put(rt, self + 0x14u, one);
    put(rt, self + 0x18u, one);
}
// func_08AD0FAC with other constants:
void func_08AD0F80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 one = bits_of(1.0f);
    ctx.fpr[0] = 1.0f;
    put(rt, self + 0x1Cu, one);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, one);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, one);
    put(rt, self + 0x14u, one);
    put(rt, self + 0x18u, one);
}
// 0x08AD8308: initialise the fields at +0x2C (0xC8), +0x34/+0x38 (1.0f), +0x40 (a1), +0x44 (byte 0) and
// +0x30/+0x3C (0).
void func_08AD8308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 one = bits_of(1.0f);
    ctx.fpr[0] = 1.0f;
    put(rt, self + 0x2Cu, 0xC8u);
    put(rt, self + 0x38u, one);
    put(rt, self + 0x40u, ctx.gpr[5]);
    set_byte(rt, self + 0x44u, 0u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, one);
    put(rt, self + 0x3Cu, 0u);
    ctx.gpr[2] = 0xC8u;
}
void func_08ADA488(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[5]; G[7] = G[6]; G[5] = G[4]; G[6] = G[2]; G[4] = 0xFFFFFFFFu; call_with(rt, ctx, 0x08ADA094u, 0x10u); }
void func_08AE3110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[5] = frame.at(0u); G[6] = 1u; G[4] = sext(load16(G[4] + 0x1Cu), 16u); store8(frame.at(0u), 0u); call_here(rt, ctx, 0x08ADACC8u); G[2] = load8(frame.at(0u)); }
void func_08AE3C58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08AE2C98u, {ctx.gpr[4], 0u});
    u32 value = 0u;
    if (found != 0u) value = word(rt, found + 0xCu);
    ctx.gpr[2] = value;
}
void func_08AECFE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 0x2094u); G[2] = G[4]; G[4] = word(rt, G[4] + 0x2098u); G[3] += G[5]; if (G[4] == 0u) return; divide(ctx, G[3], G[4]); G[5] = ctx.hi; G[2] += G[5] + 0x20A0u; }
void func_08AF2B70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, G[4], G[5]); G[4] = G[5]; call_with(rt, ctx, 0x08AF296Cu, 0x10u); G[5] = word(rt, G[2]); G[6] = word(rt, G[2] + 4u); G[4] = G[2]; jump(ctx, 0x08BD3210u); }
void func_08AF7C8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = (G[4] << 4) + 0x08D471C4u; G[2] = high_half(0x08D471C0u); put(rt, G[4] + 0xCu, G[8]); put(rt, G[4], G[5]); put(rt, G[4] + 4u, G[6]); put(rt, G[4] + 8u, G[7]); put(rt, 0x08D471C0u, 0u); }
// 0x08AFABF4: build a record at a1: pointer self + 0x2C, zeroes at +4/+8, and the integer interpretations of the
// words at self + 8/+4 (taken as ints, converted to float) at +0x10/+0x0C.
void func_08AFABF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    put(rt, out, self + 0x2Cu);
    ctx.fpr[0] = float_at(rt, self + 8u);
    ctx.fpr[1] = float_at(rt, self + 4u);
    put(rt, out + 4u, 0u);
    ctx.fpr[2] = static_cast<float>(static_cast<s32>(bits_of(ctx.fpr[0])));
    ctx.fpr[3] = static_cast<float>(static_cast<s32>(bits_of(ctx.fpr[1])));
    put(rt, out + 8u, 0u);
    put(rt, out + 0x10u, bits_of(ctx.fpr[2]));
    put(rt, out + 0xCu, bits_of(ctx.fpr[3]));
    ctx.gpr[2] = self + 0x2Cu;
}
void func_08B09264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x24u, 0u);
    for (const u32 offset : {0u, 4u, 8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x1Cu, 0x20u}) put(rt, self + offset, 0u);
}
void func_08B09538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = high_half(0x08D47348u); const std::uint32_t handler = word(rt, 0x08D47348u); G[2] = high_half(0x08D47344u); if (handler == 0u) return; G[3] = word(rt, 0x08D47344u); put(rt, G[4] + 0x1Cu, G[3]); G[25] = word(rt, 0x08D47348u); jump(ctx, G[25]); }
// 0x08B0C208: set the flag byte at +0x14, clear +0x15/+0x16, and clear the words at +0x04/+0x08/+0x0C/+0x10/+0x18/+0x1C.
void func_08B0C208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    set_byte(rt, self + 0x14u, 1u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    set_byte(rt, self + 0x15u, 0u);
    set_byte(rt, self + 0x16u, 0u);
    put(rt, self + 0x1Cu, 0u);
    ctx.gpr[2] = 1u;
}
void func_08B0DBCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[4] + 0xF8u; put(rt, G[4] + 0x54u, G[3]); G[2] = 0x08B1094Cu; G[3] = 0x08B10590u; put(rt, G[4] + 0x6Cu, G[2]); put(rt, G[4] + 0x74u, G[3]); put(rt, G[4] + 0x78u, 0u); put(rt, G[4] + 0x70u, 0u); }
void func_08B10448(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B1039Cu); G[4] = word(rt, G[16] + 0x90u); store8(G[16] + 0x9Cu, 0u); } G[16] = s0; jump(ctx, 0x08B2E214u); }
void func_08B1257C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[2] = G[4] + 1u; G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08B12268u); G[3] = word(rt, frame.at(0u)); G[2] += G[3]; }
void func_08B15A6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[4] + 0xF8u; put(rt, G[4] + 0x54u, G[3]); G[2] = 0x08B10588u; G[3] = 0x08B10590u; put(rt, G[4] + 0x6Cu, G[2]); put(rt, G[4] + 0x74u, G[3]); put(rt, G[4] + 0x78u, 0u); put(rt, G[4] + 0x70u, 0u); }
void func_08B1A088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B34888u); G[4] = G[16]; store8(G[16] + 0x2Cu, 0u); } G[16] = s0; jump(ctx, 0x08B34B24u); }
void func_08B1B5E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[7] = (G[4] << 8) - (G[4] << 4); G[4] <<= 4; G[3] = (G[5] << 6) - (G[5] << 2); G[5] <<= 2; G[2] = (G[7] << 4) - G[7] + G[3] + G[6]; }
void func_08B1BFAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] += 0x98u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B28DC4u); }
// 0x08B21458: the byte at self + index + 5, or 0 when the signed index is negative or not below (byte(self + 4) + 7) >> 3.
void func_08B21458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 value = 0u;
    if (index >= 0) {
        const s32 count = static_cast<s32>(sra(byte_at(rt, self + 4u) + 7u, 3u));
        if (index < count) value = byte_at(rt, self + static_cast<u32>(index) + 5u);
    }
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}
void func_08B24AE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 8u); G[5] = word(rt, G[4] + 0xCu); G[4] = word(rt, G[4] + 0x18u); G[3] += G[5]; G[2] = G[4] < G[3] ? 1u : 0u; if (G[2] != 0u) { G[2] = G[3] - G[4]; G[5] -= G[2]; } G[2] = G[5]; }
void func_08B273A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 0x2Cu); G[2] = G[3] < word(rt, G[4] + 0x24u) ? 1u : 0u; G[6] = 0u; G[7] = G[3] + 2u; if (G[2] != 0u) { store16(G[3], G[5]); G[6] = 1u; put(rt, G[4] + 0x2Cu, G[7]); } G[2] = G[6]; }
// 0x08B27874: advance the cursor: `count` (a1) of 0 means all of the limit at +0x7C, then cap it at that limit;
// +0x78 = base (+0x74) + count, +0x80 = base, byte +0x84 = byte(+0x90).
void func_08B27874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 limit = word(rt, self + 0x7Cu);
    const u32 base = word(rt, self + 0x74u);
    const u32 flags = byte_at(rt, self + 0x90u);
    const u32 requested = ctx.gpr[5];
    u32 count = requested;
    ctx.gpr[3] = limit < requested ? 1u : 0u;
    if (count == 0u) count = limit;
    if (limit < count) count = limit;
    set_byte(rt, self + 0x84u, flags);
    put(rt, self + 0x78u, base + count);
    put(rt, self + 0x80u, base);
    ctx.gpr[2] = base + count;
}
void func_08B2C42C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 prev = ctx.gpr[5];
    const u32 node = prev + ctx.gpr[6];
    const u32 next = word(rt, prev + 4u);
    ctx.gpr[2] = node;
    if (next < word(rt, self + 8u)) put(rt, next, node);
    put(rt, node + 4u, next);
    put(rt, node, prev);
    put(rt, prev + 4u, node);
}
// 0x08B2C42C: insert the node at `prev + offset` into a doubly linked list, between `prev` and `prev`'s
// next (the pointer at +4): the old next's back-pointer (at +0) is rewritten only when it is below the
// limit at self + 8; the new node's links are then set both ways and v0 is the new node.
void func_08B2C458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[5] + 4u); G[3] = word(rt, G[4] + 4u); put(rt, G[4] + 0xCu, G[3]); put(rt, G[3], 0u); put(rt, G[3] + 4u, G[5]); G[2] = G[5] < word(rt, G[4] + 8u) ? 1u : 0u; if (G[2] != 0u) put(rt, G[5], G[3]); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_175
} // namespace gt::game

#define HOT175(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_175::name, gt::ReturnKind::kind)
// HOT175(0x08805774u, func_08805774, Word);  // no comparable synthetic case yet
HOT175(0x088057CCu, func_088057CC, Word);
HOT175(0x08817934u, func_08817934, Word);
HOT175(0x0881AA18u, func_0881AA18, Word);
HOT175(0x0884F734u, func_0884F734, Word);
// HOT175(0x0885C1D0u, func_0885C1D0, Word);  // no comparable synthetic case yet
HOT175(0x0885F004u, func_0885F004, Word);
HOT175(0x0886A9E0u, func_0886A9E0, Word);
HOT175(0x0887ED1Cu, func_0887ED1C, Word);
// HOT175(0x0888B670u, func_0888B670, Word);  // no comparable synthetic case yet
HOT175(0x0888B69Cu, func_0888B69C, Word);
HOT175(0x0888B71Cu, func_0888B71C, Word);
HOT175(0x0888C0B8u, func_0888C0B8, Word);
HOT175(0x08893B80u, func_08893B80, Word);
HOT175(0x0889496Cu, func_0889496C, Word);
HOT175(0x0889658Cu, func_0889658C, Word);
HOT175(0x088970ECu, func_088970EC, Word);
HOT175(0x088A2898u, func_088A2898, Word);
HOT175(0x088B04F4u, func_088B04F4, Word);
// HOT175(0x088BF94Cu, func_088BF94C, Word);  // no comparable synthetic case yet
HOT175(0x088CEA34u, func_088CEA34, Word);
HOT175(0x088CFA28u, func_088CFA28, Word);
HOT175(0x088D0590u, func_088D0590, Word);
HOT175(0x088D097Cu, func_088D097C, Word);
HOT175(0x088D2674u, func_088D2674, Word);
HOT175(0x088D6958u, func_088D6958, Word);
HOT175(0x088DA550u, func_088DA550, Word);
HOT175(0x088E48B0u, func_088E48B0, Word);
HOT175(0x088E4B08u, func_088E4B08, Word);
HOT175(0x088E511Cu, func_088E511C, Word);
HOT175(0x088E84B8u, func_088E84B8, Word);
HOT175(0x088EB35Cu, func_088EB35C, Word);
HOT175(0x088ECA54u, func_088ECA54, Word);
HOT175(0x08900DE8u, func_08900DE8, Word);
HOT175(0x08900EF4u, func_08900EF4, Word);
HOT175(0x089099FCu, func_089099FC, Word);
HOT175(0x0890B428u, func_0890B428, Word);
HOT175(0x08910838u, func_08910838, Float);
HOT175(0x0891A898u, func_0891A898, Word);
HOT175(0x0891A8C4u, func_0891A8C4, Word);
HOT175(0x0891A9B4u, func_0891A9B4, Word);
HOT175(0x0891A9E0u, func_0891A9E0, Word);
HOT175(0x089264E8u, func_089264E8, Word);
HOT175(0x089277BCu, func_089277BC, Word);
HOT175(0x089279B4u, func_089279B4, Word);
HOT175(0x089279E0u, func_089279E0, Word);
HOT175(0x08927EACu, func_08927EAC, Word);
HOT175(0x089281B8u, func_089281B8, Word);
HOT175(0x0892A92Cu, func_0892A92C, Word);
HOT175(0x089312B0u, func_089312B0, Word);
HOT175(0x0895EDD8u, func_0895EDD8, Word);
HOT175(0x0896147Cu, func_0896147C, Word);
HOT175(0x089833D0u, func_089833D0, Word);
HOT175(0x089CDFC4u, func_089CDFC4, Word);
HOT175(0x089CE0F8u, func_089CE0F8, Word);
HOT175(0x089E6B00u, func_089E6B00, Word);
HOT175(0x089FAEC0u, func_089FAEC0, Word);
HOT175(0x08A0AD70u, func_08A0AD70, Word);
HOT175(0x08A1B34Cu, func_08A1B34C, Word);
HOT175(0x08A1B320u, func_08A1B320, Word);
HOT175(0x08A32A14u, func_08A32A14, Word);
HOT175(0x08A32BC8u, func_08A32BC8, Word);
HOT175(0x08A3A4A0u, func_08A3A4A0, Word);
// HOT175(0x08A61714u, func_08A61714, Word);  // no comparable synthetic case yet
HOT175(0x08A644FCu, func_08A644FC, Word);
HOT175(0x08A64528u, func_08A64528, Word);
HOT175(0x08A677E4u, func_08A677E4, Word);
HOT175(0x08A677B8u, func_08A677B8, Word);
HOT175(0x08A685F4u, func_08A685F4, Word);
HOT175(0x08A686D4u, func_08A686D4, Word);
HOT175(0x08A679B8u, func_08A679B8, Word);
HOT175(0x08A6798Cu, func_08A6798C, Word);
HOT175(0x08A67DB8u, func_08A67DB8, Word);
HOT175(0x08A67D8Cu, func_08A67D8C, Word);
HOT175(0x08A68620u, func_08A68620, Word);
HOT175(0x08A68700u, func_08A68700, Word);
HOT175(0x08A68D78u, func_08A68D78, Word);
HOT175(0x08A6986Cu, func_08A6986C, Word);
HOT175(0x08A69898u, func_08A69898, Word);
HOT175(0x08A69914u, func_08A69914, Word);
HOT175(0x08A69940u, func_08A69940, Word);
HOT175(0x08A69D3Cu, func_08A69D3C, Word);
// HOT175(0x08A72600u, func_08A72600, Word);  // no comparable synthetic case yet
// HOT175(0x08A80288u, func_08A80288, Word);  // no comparable synthetic case yet
// HOT175(0x08A86C50u, func_08A86C50, Word);  // no comparable synthetic case yet
// HOT175(0x08A98290u, func_08A98290, Word);  // no comparable synthetic case yet
HOT175(0x08A9E32Cu, func_08A9E32C, Word);
HOT175(0x08AA18F0u, func_08AA18F0, Word);
HOT175(0x08AA199Cu, func_08AA199C, Word);
HOT175(0x08AAE224u, func_08AAE224, Word);
HOT175(0x08ABA410u, func_08ABA410, Word);
HOT175(0x08ABA57Cu, func_08ABA57C, Word);
// HOT175(0x08AC2BACu, func_08AC2BAC, Word);  // no comparable synthetic case yet
// HOT175(0x08AD0878u, func_08AD0878, Word);  // no comparable synthetic case yet
HOT175(0x08AD0FACu, func_08AD0FAC, Word);
HOT175(0x08AD0F80u, func_08AD0F80, Word);
HOT175(0x08AD8308u, func_08AD8308, Word);
HOT175(0x08ADA488u, func_08ADA488, Word);
HOT175(0x08AE3110u, func_08AE3110, Word);
HOT175(0x08AE3C58u, func_08AE3C58, Word);
HOT175(0x08AECFE4u, func_08AECFE4, Word);
HOT175(0x08AF2B70u, func_08AF2B70, Word);
HOT175(0x08AF7C8Cu, func_08AF7C8C, Word);
HOT175(0x08AFABF4u, func_08AFABF4, Word);
HOT175(0x08B09264u, func_08B09264, Word);
HOT175(0x08B09538u, func_08B09538, Word);
HOT175(0x08B0C208u, func_08B0C208, Word);
HOT175(0x08B0DBCCu, func_08B0DBCC, Word);
HOT175(0x08B10448u, func_08B10448, Word);
HOT175(0x08B1257Cu, func_08B1257C, Word);
HOT175(0x08B15A6Cu, func_08B15A6C, Word);
HOT175(0x08B1A088u, func_08B1A088, Word);
HOT175(0x08B1B5E0u, func_08B1B5E0, Word);
HOT175(0x08B1BFACu, func_08B1BFAC, Word);
HOT175(0x08B21458u, func_08B21458, Word);
HOT175(0x08B24AE8u, func_08B24AE8, Word);
HOT175(0x08B273A0u, func_08B273A0, Word);
HOT175(0x08B27874u, func_08B27874, Word);
HOT175(0x08B2C42Cu, func_08B2C42C, Word);
HOT175(0x08B2C458u, func_08B2C458, Word);
