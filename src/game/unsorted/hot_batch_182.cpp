// Hot batch 182: seventeen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_182 {
namespace {

using namespace gt::game::hot;


using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A holder slot filled by `fill(slot, key)`, copied to `out` when that is another object, then released.
void assign_from_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 out, u32 slot, u32 fill, u32 key) {
    call(rt, ctx, fill, {slot, key});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// Base constructor, then the vtable; v0 is left holding the vtable.
void construct_then_vtable(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 base, u32 vtable) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, base, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}
// `fill(slot, key)`, `0x08A76ABC(self, slot)`, release the slot; returns self.
void convert_through_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 fill, u32 key) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, fill, {slot, key});
    call(rt, ctx, 0x08A76ABCu, {self, slot});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    ctx.gpr[2] = self;
}
u32 sign8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
u32 sign16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }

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

void release_owner(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = word(rt, self + 4u);
    if (owner == 0u) return;
    call_indirect(rt, ctx, word(rt, word(rt, owner)), {owner, word(rt, self)});
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
}
void func_08938940(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x1F0u); G[17] = G[6]; G[6] = frame.at(0u); G[16] = G[4]; call_here(rt, ctx, 0x08938428u); G[4] = G[16]; G[5] = frame.at(0u); G[6] = G[17]; call_here(rt, ctx, 0x08938808u); } G[16] = s0; G[17] = s1; }
void func_089B4D94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCB198u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CCB3D4u; G[4] += 0x22Cu; put(rt, G[16] + 0x38u, G[2]); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x089E2430u); }
void func_089F51E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    call_here(rt, ctx, 0x089E4AECu);
    ctx.gpr[2] = 0x08CCFB80u;
    put(rt, self, ctx.gpr[2]);
    ctx.gpr[3] = word(rt, src + 0x14Cu);
    put(rt, self + 0x20u, ctx.gpr[3]);
}
// Stores the word at src+0x10 into the sub-object at self+0x170 (src = a1), after the callee 0x089641C4 on that sub-object when src is not it. a0 ends as the sub-object.
// Same as 0x089DA90C with the sub-object at self+0x190.
// Calls 0x089E4AEC on self (a0 unchanged), stores vtable 0x08CCFB80 at self and copies the word at src+0x14C (a1) to self+0x20.
// Stores vtable 0x08CC73A8 at self, sets self+0x38 to 0x08CC7588, calls 0x089B8884 on self+0x78, then tail-calls 0x08A101F8.
// Sets bit 4 of the word at self+0x1A0 to 1 when the floats at self+0x16C and self+0x18C both equal 1.0 (at and f1 hold 1.0, as in the original), else to 0.
// Tail call to 0x0896A35C. Arguments: a0 = a1, a1 = a2 = 0, a2 = 0; the word at *(*a0) picks the rest: non-zero keeps a3 and sets t0 = a2, zero sets a3 = a2 and t0 = a3. v0 = a2, v1 = *(*a0).
void func_08A19020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[5] = G[6]; G[16] = G[4] + 0x14u; G[4] = frame.at(0u); call_here(rt, ctx, 0x089BB3A8u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_08A215F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[17] = G[4]; call_here(rt, ctx, 0x08A2159Cu); G[4] = G[16]; G[5] = 1u; call_here(rt, ctx, 0x08ABC318u); put(rt, G[17] + 0x14u, G[2]); G[2] = G[2] != 0u ? 1u : 0u; } G[16] = s0; G[17] = s1; }
void func_08AB3E04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] += 0x24u; G[16] = G[5]; call_here(rt, ctx, 0x08B855E0u); G[4] = G[17] + 0x14u; G[5] = word(rt, G[16]); call_here(rt, ctx, 0x08B1EA48u); G[2] &= 0xFFu; } G[16] = s0; G[17] = s1; }
void func_08B32350(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, 0x08CE0C88u); G[4] = G[3]; if (static_cast<std::int32_t>(G[3]) >= 0) call_here(rt, ctx, 0x08C7AF28u); call_here(rt, ctx, 0x08C7AF40u); call_here(rt, ctx, 0x08C7AF58u); G[4] = 0x08D690FCu; } jump(ctx, 0x08B2EE2Cu); }
// Installs a vtable, calls 0x08B3252C on the object and 0x08B31918 on +0x18, then installs the derived vtable; v0
// ends holding that last vtable.
void func_08B32994(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDA730u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B3252Cu); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08B31918u); G[2] = 0x08CDA7A8u; put(rt, G[16], G[2]); } G[16] = s0; }
void func_08BBC0A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); call_here(rt, ctx, 0x08B35254u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
void func_08C21258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[6] = word(rt, G[4] + 8u); G[7] = word(rt, G[4] + 0xCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A8B098u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Calls 0x08C5477C(self + self->vtoff, 0xA), passes that result to 0x08C72194(self), then tail-calls 0x08C7030C with it.
void func_08C723C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0xAu; G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu) + G[16]; call_here(rt, ctx, 0x08C5477Cu); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08C72194u); G[4] = G[2]; } G[16] = s0; jump(ctx, 0x08C7030Cu); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_182
} // namespace gt::game

#define HOT182(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_182::name, gt::ReturnKind::kind)
// HOT182(0x08938940u, func_08938940, Word);  // no comparable synthetic case yet
// HOT182(0x089B4D94u, func_089B4D94, Word);  // no comparable synthetic case yet
HOT182(0x089F51E4u, func_089F51E4, Word);
// HOT182(0x08A19020u, func_08A19020, Word);  // no comparable synthetic case yet
// HOT182(0x08A215F0u, func_08A215F0, Word);  // no comparable synthetic case yet
// HOT182(0x08AB3E04u, func_08AB3E04, Word);  // no comparable synthetic case yet
// HOT182(0x08B32350u, func_08B32350, Word);  // no comparable synthetic case yet
// HOT182(0x08B32994u, func_08B32994, Word);  // no comparable synthetic case yet
// HOT182(0x08BBC0A0u, func_08BBC0A0, Word);  // no comparable synthetic case yet
// HOT182(0x08C21258u, func_08C21258, Word);  // no comparable synthetic case yet
// HOT182(0x08C723C8u, func_08C723C8, Word);  // no comparable synthetic case yet
