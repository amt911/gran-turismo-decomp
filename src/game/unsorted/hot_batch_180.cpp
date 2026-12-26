// Hot batch 180: fifteen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_180 {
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

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
void construct_with_two_vtables(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 base, u32 vtable, u32 vtable_38) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, base, {self});
    put(rt, self + 0x38u, vtable_38);
    put(rt, self, vtable);
    ctx.gpr[2] = vtable_38;
}
// `fetch(out)` into a frame slot; when the slot is still empty `report(default_text)` runs; the slot is then released.
void release_slot_with_default(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 fetch, u32 default_text) {
    call(rt, ctx, fetch, {slot});
    if (word(rt, slot) == 0u) call(rt, ctx, 0x08A5BB7Cu, {default_text});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// A vtable store, two calls on `self`, then the base destructor (0x08B64654) as the caller's tail call.
void destroy_through_two(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 first, u32 second) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    call(rt, ctx, first, {self});
    call(rt, ctx, second, {self});
}
// A vtable store and one call on `self`; the caller tail-calls 0x08A5BC54(self, size, 4).
void construct_sized_array(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 init) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    call(rt, ctx, init, {self});
}
// Base constructor 0x08A76ACC, then the vtable; the caller tail-calls the fill (0x08B36018) of `size` bytes at self + 0x14.
void construct_zeroed_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}
// `fill(self, 0, size)` (0x08B36018) of the whole object, then the caller's own fields.
void clear_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 size) {
    call(rt, ctx, 0x08B36018u, {ctx.gpr[4], 0u, size});
}
// Base constructor 0x08A76ACC and a vtable; the caller zeroes its own three fields.
void construct_with_vtable(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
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

// Allocate 8 bytes (0x08B62344) holding `vtable` and a copy of the member at +4 of self (a word, or a byte when `byte_member`).
void clone_small(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, bool byte_member) {
    const u32 self = ctx.gpr[4];
    const u32 object = call(rt, ctx, 0x08B62344u, {8u});
    ctx.gpr[3] = vtable;
    put(rt, object, vtable);
    if (byte_member) set_byte(rt, object + 4u, byte_at(rt, self + 4u));
    else put(rt, object + 4u, word(rt, self + 4u));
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

void func_088757B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = G[5]; G[5] = 0x08C9FF90u; { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x088756F0u); G[4] = G[2]; G[5] = 2u; } if (G[2] == 0u) return; jump(ctx, 0x0886A9A0u); }
void func_0887E978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[16] = G[4]; G[4] += 0x64u; call_here(rt, ctx, 0x0887C5A4u); ctx.fpr[12] = ctx.fpr[20]; G[4] = word(rt, G[16] + 0x70u); } G[16] = s0; ctx.fpr[20] = f20; jump(ctx, 0x0888119Cu); }
void func_0889968C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[6] = word(rt, G[5] + 0xB04u); G[5] = 1u; G[3] = word(rt, G[6]); G[2] = word(rt, G[3] + 0x74u); G[4] = G[6]; call_here(rt, ctx, G[2]); put(rt, G[16], bits_of(ctx.fpr[0])); } G[16] = s0; }
void func_0889A054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[6] = word(rt, G[5] + 0xB04u); G[5] = 0u; G[3] = word(rt, G[6]); G[2] = word(rt, G[3] + 0x74u); G[4] = G[6]; call_here(rt, ctx, G[2]); put(rt, G[16], bits_of(ctx.fpr[0])); } G[16] = s0; }
void func_088DC784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[5]; G[8] = G[4]; if (static_cast<std::int32_t>(G[5]) < 0) return; G[6] = 0u; G[9] = 1u; do { G[5] = word(rt, G[8] + 0x130u); G[2] = 1u << (G[6] & 31u); G[6] += 1u; G[3] = load8(G[5] + 0xEu); G[4] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[2] |= G[3]; store8(G[5] + 0xEu, G[2]); } while (G[4] == 0u); }
void func_0891352C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; call_here(rt, ctx, 0x08912F40u); G[4] = G[16] + 0xB0u; call_here(rt, ctx, 0x08AB93B4u); store8(G[16] + 0x29u, 0u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B3457Cu); }
// 0x08A7CB20: builds an object in a 0x20-byte frame — 0x08A91A38(slot), then 0x08A7C5C8(self, slot), then
// 0x08A5B9EC(slot) to drop it.
void func_08A7CB20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A91A38u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A7C5C8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x08AA6298: 0x08AA623C(self) returns a 64-bit value; stores its two words at out[0] and out[4] and returns self.
void func_08AA6298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08AA623Cu); put(rt, G[16], G[2]); G[2] = G[17]; put(rt, G[16] + 4u, G[3]); } G[16] = s0; G[17] = s1; }
// 0x08AC0124: installs the vtable 0x08CD6450, runs 0x08AC00D8(self) and 0x08B28BE0(self + 4), then tail-calls the
// base destructor 0x08B64654(self).
void func_08AC0124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD6450u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08AC00D8u); G[4] = G[16] + 4u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
void func_08AEEEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; G[3] = G[7]; G[11] = G[8]; G[10] = G[9]; G[6] = G[5]; G[7] = G[2]; G[8] = G[3]; G[9] = G[11]; G[5] = 2u; call_with(rt, ctx, 0x08AEED10u, 0x10u); }
void func_08B0E31C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 4u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17]; store8(G[16] + 0xE8u, 0u); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B34B24u); }
void func_08B0EC2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B17F10u); call_here(rt, ctx, 0x08B17F00u); call_here(rt, ctx, 0x08B10FE8u); call_here(rt, ctx, 0x08B17F08u); } jump(ctx, 0x08B17F18u); }
void func_08B10474(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[16] = G[4]; store8(G[4] + 0x9Cu, 1u); G[4] += 0x64u; call_here(rt, ctx, 0x08B28C74u); G[4] = word(rt, G[16] + 0x90u); call_here(rt, ctx, 0x08B2E224u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B103ECu); }
void func_08B19FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B34888u); G[2] = 1u; G[4] = G[16]; store8(G[16] + 0x2Cu, 1u); call_here(rt, ctx, 0x08B34CA0u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B34B24u); }
void func_08B41F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] & 0xFFFFu; G[5] = sext(G[17], 16u); G[16] = G[4]; call_here(rt, ctx, 0x08B41E58u); G[4] = G[16] + 0x8DCu; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3F4D0u); }
void func_08B56384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[4] + 0xD10u); G[2] = word(rt, G[4] + 0xD18u); G[3] = word(rt, G[4] + 0xD1Cu); G[5] <<= 2; G[8] = word(rt, G[4] + 0xD20u); G[9] = word(rt, G[4] + 0xD24u); G[5] += G[4]; G[6] = G[4]; G[4] = word(rt, G[5] + 0xD00u); G[2] |= G[8]; G[3] |= G[9]; put(rt, G[6] + 0xD18u, G[2]); G[5] = G[4]; put(rt, G[6] + 0xD1Cu, G[3]); jump(ctx, 0x08B57F2Cu); }
void func_08B5C018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[4]; G[8] = G[5]; if (G[4] == G[6]) return; G[3] = word(rt, G[6] + 4u); G[5] = word(rt, G[5] + 4u); G[4] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[3]); G[2] = word(rt, G[8] + 4u); put(rt, G[3], G[7]); put(rt, G[6] + 4u, G[2]); put(rt, G[5], G[6]); put(rt, G[8] + 4u, G[4]); put(rt, G[4], G[8]); }
void func_08B617A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B61664u); G[4] = G[2]; G[5] = G[16]; G[6] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B61484u); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_180
} // namespace gt::game

#define HOT180(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_180::name, gt::ReturnKind::kind)
// HOT180(0x088757B0u, func_088757B0, Word);  // no comparable synthetic case yet
// HOT180(0x0887E978u, func_0887E978, Word);  // no comparable synthetic case yet
// HOT180(0x0889968Cu, func_0889968C, Word);  // no comparable synthetic case yet
// HOT180(0x0889A054u, func_0889A054, Word);  // no comparable synthetic case yet
// HOT180(0x088DC784u, func_088DC784, Word);  // no comparable synthetic case yet
// HOT180(0x0891352Cu, func_0891352C, Word);  // no comparable synthetic case yet
// HOT180(0x08A7CB20u, func_08A7CB20, Word);  // no comparable synthetic case yet
// HOT180(0x08AA6298u, func_08AA6298, Word);  // no comparable synthetic case yet
// HOT180(0x08AC0124u, func_08AC0124, Word);  // no comparable synthetic case yet
// HOT180(0x08AEEEB8u, func_08AEEEB8, Word);  // no comparable synthetic case yet
// HOT180(0x08B0E31Cu, func_08B0E31C, Word);  // no comparable synthetic case yet
// HOT180(0x08B0EC2Cu, func_08B0EC2C, Word);  // no comparable synthetic case yet
// HOT180(0x08B10474u, func_08B10474, Word);  // no comparable synthetic case yet
// HOT180(0x08B19FB0u, func_08B19FB0, Word);  // no comparable synthetic case yet
// HOT180(0x08B41F70u, func_08B41F70, Word);  // no comparable synthetic case yet
// HOT180(0x08B56384u, func_08B56384, Word);  // no comparable synthetic case yet
// HOT180(0x08B5C018u, func_08B5C018, Word);  // no comparable synthetic case yet
// HOT180(0x08B617A8u, func_08B617A8, Word);  // no comparable synthetic case yet
