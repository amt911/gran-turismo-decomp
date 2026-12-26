// Hot batch 181: sixteen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_181 {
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
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
void init_with_source(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    u32 value = 0u;
    ctx.gpr[2] = 0u;
    put(rt, self, source);
    if (source != 0u) value = call(rt, ctx, 0x0885EE58u, {source});
    put(rt, self + 4u, value);
    set_byte(rt, self + 8u, 0u);
}
// Spin until `ready(word(word(self) + 0x5AC))` is non-zero, sleeping (0x08B2E2B8, 1000) between tries.
void wait_until(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 ready) {
    const u32 self = ctx.gpr[4];
    while (call(rt, ctx, ready, {word(rt, word(rt, self) + 0x5ACu)}) == 0u) call(rt, ctx, 0x08B2E2B8u, {0x3E8u});
}
void clear_low_bits_and_zero(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 aligned = word(rt, self + 0x18u) & ~3u;
    put(rt, self, 0x08CC2F78u);
    put(rt, self + 0x18u, aligned);
    put(rt, self + 0x28u, 0u);
    for (const u32 offset : {4u, 8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x24u}) put(rt, self + offset, 0u);
    ctx.gpr[2] = 0x08CC2F78u;
}
void set_flag_and_half(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 half_offset, u32 flag) {
    const u32 self = ctx.gpr[4];
    const u32 half = call(rt, ctx, 0x0892A958u, {ctx.gpr[5]});
    if (half != 0u) {
        const u32 flags = byte_at(rt, self) | flag;
        set_half(rt, self + half_offset, half);
        set_byte(rt, self, flags);
        ctx.gpr[2] = flags;
    }
}
void construct_with_two_vtables(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 base, u32 mode, u32 vtable, u32 vtable_38) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, base, {self, mode});
    put(rt, self + 0x38u, vtable_38);
    put(rt, self, vtable);
    ctx.gpr[2] = vtable_38;
}
// vtable store, then the two members at `first_offset` and `first_offset - 4` released; the caller tail-calls the base.
void release_members(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 first_offset, u32 first_release, u32 second_release) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    call(rt, ctx, first_release, {self + first_offset});
    call(rt, ctx, second_release, {self + first_offset - 4u});
}
void construct_with_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self + 0x14u, value);
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}
void copy_member_after_base(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    call(rt, ctx, 0x08A7A3D4u, {self});
    if (source != 0u) {
        ctx.gpr[2] = word(rt, source + 0x14u);
        put(rt, self + 0x14u, ctx.gpr[2]);
    }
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

// Lock, unlock `object` (0x08B344E0 / 0x08B3457C).
void lock_cycle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 object) {
    call(rt, ctx, 0x08B344E0u, {object});
    call(rt, ctx, 0x08B3457Cu, {object});
}
// Base constructor 0x08A76ACC, then a small value at +0x14 and the vtable (v0 keeps the vtable).
void construct_with_small_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 value, u32 vtable, unsigned width) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A76ACCu, {self});
    ctx.gpr[2] = vtable;
    if (width == 2u) rt.memory().store16(self + 0x14u, static_cast<std::uint16_t>(value));
    else rt.memory().store8(self + 0x14u, static_cast<std::uint8_t>(value));
    put(rt, self, vtable);
}
// An empty (zeroed) range builder: +0, +4, byte +8 cleared, then `build(self, word(source + 0xC) + offset, 0)`; returns self.
void build_from_source(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 build) {
    const u32 self = ctx.gpr[4];
    const u32 begin = word(rt, ctx.gpr[5] + 0xCu) + ctx.gpr[6];
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    rt.memory().store8(self + 8u, 0u);
    call(rt, ctx, build, {self, begin, 0u});
    ctx.gpr[2] = self;
}
// `target(word(self), word(self + 4), word(self + 8), word(self + 0xC))`, then 0x08B52958(self); returns 1.
void run_command(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = word(rt, self + 4u);
    const u32 a2 = word(rt, self + 8u);
    const u32 a3 = word(rt, self + 0xCu);
    call(rt, ctx, target, {word(rt, self), a1, a2, a3});
    call(rt, ctx, 0x08B52958u, {self});
    ctx.gpr[2] = 1u;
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

void func_0883A45C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = high_half(0x08CE2C20u); G[2] = load8(0x08CE2C20u); if (G[2] == 0u) { call_here(rt, ctx, 0x08930864u); call_here(rt, ctx, 0x08930844u); G[3] = 1u; store8(0x08CE2C20u, 1u); } } G[16] = s0; }
void func_08885B50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[4] = word(rt, G[4] + 0xCu); G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08885994u); ctx.fpr[12] = ctx.fpr[20]; G[4] = word(rt, G[16] + 0xCu); } G[16] = s0; ctx.fpr[20] = f20; jump(ctx, 0x08884C80u); }
void func_088BBE0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; G[16] = G[5]; call_here(rt, ctx, 0x088BBC40u); G[4] = G[16]; ctx.fpr[0] = 0.0f; if (G[2] != 0u) { call_here(rt, ctx, 0x088BBDB8u); ctx.fpr[0] = float_at(rt, G[2] + 0x14u); } } G[16] = s0; }
void func_089BF170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0x2B0u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17] + 0x264u; } G[16] = s0; G[17] = s1; }
void func_08A61280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD2468u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x18u; call_here(rt, ctx, 0x08C1F510u); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A780B0u); }
// Calls 0x08A7A3D4 on self; when the source (a1) is set, its float at +0x14 is copied to self's +0x14.
void func_08A879A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    call_here(rt, ctx, 0x08A7A3D4u);
    if (source != 0u) {
        ctx.fpr[0] = float_at(rt, source + 0x14u);
        put(rt, self + 0x14u, bits_of(ctx.fpr[0]));
    }
}
void func_08A8A690(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD3438u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x1Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A5D354u); }
void func_08A8DB4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A75BDCu); G[4] = G[16]; G[5] = frame.at(0u); G[6] = 1u; call_here(rt, ctx, 0x08A8DAB4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A75A88u); } G[16] = s0; }
void func_08AF2978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x08AF296Cu); ctx.fpr[12] = ctx.fpr[20]; G[5] = G[16]; G[4] = G[2]; } G[16] = s0; ctx.fpr[20] = f20; jump(ctx, 0x08AF10C4u); }
void func_08B18B18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08B18A98u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B18A58u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08B1A02C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17]; G[16] = load8(G[17] + 0x2Cu); call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08B2E9F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = high_half(0x08D690F8u); G[2] = word(rt, 0x08D690F8u); G[4] = G[2]; if (G[2] != 0u) { G[2] = high_half(0x08D690F4u); store8(0x08D690F4u, 0u); call_here(rt, ctx, 0x08B1B99Cu); put(rt, 0x08D690F8u, 0u); } } G[16] = s0; }
void func_08B2F0D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = high_half(0x08D6915Cu); G[2] = load8(0x08D6915Cu); const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = high_half(0x08D69158u); if (G[2] != 0u) { G[4] = word(rt, 0x08D69158u); store8(0x08D6915Cu, 0u); call_here(rt, ctx, 0x08B1B99Cu); put(rt, 0x08D69158u, 0u); } } G[16] = s0; }
void func_08B336F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = high_half(0x08D69208u); G[2] = word(rt, 0x08D69208u); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x08C7B138u); G[4] = word(rt, 0x08D69208u); call_here(rt, ctx, 0x08C7A9C0u); put(rt, 0x08D69208u, 0u); } } G[16] = s0; }
void func_08C0C384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x089FA280u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x089FA8B4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x089F9B74u); G[2] = G[16]; } G[16] = s0; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_181
} // namespace gt::game

#define HOT181(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_181::name, gt::ReturnKind::kind)
// HOT181(0x0883A45Cu, func_0883A45C, Word);  // no comparable synthetic case yet
// HOT181(0x08885B50u, func_08885B50, Word);  // no comparable synthetic case yet
// HOT181(0x088BBE0Cu, func_088BBE0C, Float);  // no comparable synthetic case yet
// HOT181(0x089BF170u, func_089BF170, Word);  // no comparable synthetic case yet
// HOT181(0x08A61280u, func_08A61280, Word);  // no comparable synthetic case yet
HOT181(0x08A879A8u, func_08A879A8, Word);
// HOT181(0x08A8A690u, func_08A8A690, Word);  // no comparable synthetic case yet
// HOT181(0x08A8DB4Cu, func_08A8DB4C, Word);  // no comparable synthetic case yet
// HOT181(0x08AF2978u, func_08AF2978, Word);  // no comparable synthetic case yet
// HOT181(0x08B18B18u, func_08B18B18, Word);  // no comparable synthetic case yet
// HOT181(0x08B1A02Cu, func_08B1A02C, Word);  // no comparable synthetic case yet
// HOT181(0x08B2E9F8u, func_08B2E9F8, Word);  // no comparable synthetic case yet
// HOT181(0x08B2F0D4u, func_08B2F0D4, Word);  // no comparable synthetic case yet
// HOT181(0x08B336F0u, func_08B336F0, Word);  // no comparable synthetic case yet
// HOT181(0x08C0C384u, func_08C0C384, Word);  // no comparable synthetic case yet
