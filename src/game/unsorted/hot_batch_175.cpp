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
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08805774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08AB7754u, 0x10u); G[2] = high_half(0x08D69524u); G[5] = word(rt, 0x08D69524u); G[4] = 0x08D6950Cu; jump(ctx, 0x08B49414u); }
void func_0881AA18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x088A6C78u, 0x10u); G[3] = (G[2] << 5) - (G[2] << 1); G[2] = G[3] + 0x320u; }
void func_0884F734(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08B35254u, 0x10u); G[3] = high_half(0x08CE2CECu); G[2] = word(rt, 0x08CE2CECu) - 1u; put(rt, 0x08CE2CECu, G[2]); }
void func_0885C1D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = word(rt, G[4]); G[2] = G[5] << 6; G[5] <<= 3; G[2] -= G[5]; G[3] = word(rt, G[8]); G[4] = (G[2] << 3) - G[2] + G[3]; G[5] = G[6]; G[6] = G[7]; jump(ctx, 0x0885D868u); }
void func_0888B670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0xB0u); G[2] = 0x10u; put(rt, frame.at(8u), G[5]); G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); G[4] = word(rt, G[4] + 0x18u); call_here(rt, ctx, 0x088936A4u); }
// 0x088BF94C: reset the object at word(self + 0x24) (tag byte at +0x10 and +0x15, zeroes at +0x20/+0x54/+0x7C/+0x80/+0x84),
// then tail-call 0x088BF82C with the second argument as the new self.
void func_088BF94C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[5] + 0x24u); G[3] = G[4] & 0xFFu; G[4] = G[5]; store8(G[2] + 0x15u, G[3]); put(rt, G[2] + 0x84u, 0u); store8(G[2] + 0x10u, G[3]); put(rt, G[2] + 0x20u, 0u); put(rt, G[2] + 0x54u, 0u); put(rt, G[2] + 0x7Cu, 0u); put(rt, G[2] + 0x80u, 0u); jump(ctx, 0x088BF82Cu); }
void func_08A61714(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; call_here(rt, ctx, 0x08AA64DCu); put(rt, G[16] + 8u, G[2]); } G[16] = s0; }
void func_08A72600(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08A5D444u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A8DC58u); }
void func_08A80288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08A5D444u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A8DC28u); }
void func_08A86C50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08A5D444u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A8DBF8u); }
void func_08A98290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08A5D444u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A8DC88u); }
void func_08AC2BAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, 0x08CFFCA0u); G[5] = G[4]; G[4] = G[2]; if (G[2] == 0u) return; G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 0x5Cu); jump(ctx, G[25]); }
void func_08AD0878(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B2F0D4u); G[2] = high_half(0x08CFFAACu); G[4] = word(rt, 0x08CFFAACu); G[3] = word(rt, G[4]); G[25] = word(rt, G[3] + 0x24u); } jump(ctx, G[25]); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_175
} // namespace gt::game

#define HOT175(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_175::name, gt::ReturnKind::kind)
// HOT175(0x08805774u, func_08805774, Word);  // no comparable synthetic case yet
HOT175(0x0881AA18u, func_0881AA18, Word);
HOT175(0x0884F734u, func_0884F734, Word);
// HOT175(0x0885C1D0u, func_0885C1D0, Word);  // no comparable synthetic case yet
// HOT175(0x0888B670u, func_0888B670, Word);  // no comparable synthetic case yet
// HOT175(0x088BF94Cu, func_088BF94C, Word);  // no comparable synthetic case yet
// HOT175(0x08A61714u, func_08A61714, Word);  // no comparable synthetic case yet
// HOT175(0x08A72600u, func_08A72600, Word);  // no comparable synthetic case yet
// HOT175(0x08A80288u, func_08A80288, Word);  // no comparable synthetic case yet
// HOT175(0x08A86C50u, func_08A86C50, Word);  // no comparable synthetic case yet
// HOT175(0x08A98290u, func_08A98290, Word);  // no comparable synthetic case yet
// HOT175(0x08AC2BACu, func_08AC2BAC, Word);  // no comparable synthetic case yet
// HOT175(0x08AD0878u, func_08AD0878, Word);  // no comparable synthetic case yet
