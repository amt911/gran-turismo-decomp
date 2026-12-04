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
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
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
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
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

void func_08818264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0xB0u); put(rt, frame.at(0u), G[5]); G[2] = 2u; G[5] = frame.at(0u); store8(frame.at(4u), 2u); store8(frame.at(5u), G[6]); store8(frame.at(6u), G[7]); store8(frame.at(7u), G[8]); put(rt, frame.at(8u), G[9]); call_here(rt, ctx, 0x08818168u); }
void func_0881A774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_member(rt, ctx, 0x30u, 0x08B35254u);
}
void func_088221F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    report_global(rt, ctx, 0x08CE2B10u, frame.at(0x0u));
}
void func_08824774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    report_global(rt, ctx, 0x08CE2B3Cu, frame.at(0x0u));
}
void func_08829490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    report_global(rt, ctx, 0x08CE2B8Cu, frame.at(0x0u));
}
void func_08854C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08A76ACCu, 0x08CBD238u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x14u, 0u);
}
// Counts the entries of the table at *a0 (count at +4, entries of 0x188 bytes) whose byte at +0x15 is zero; 0 when the count is not positive.
void func_0885D210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = word(rt, G[4]);
    const s32 count = static_cast<s32>(word(rt, table + 4u));
    u32 zeros = 0u;
    if (count > 0) {
        u32 entry = word(rt, table);
        for (s32 i = 0; i < count; ++i) {
            if (load8(entry + 0x15u) < 1u) zeros += 1u;
            entry += 0x188u;
        }
    }
    G[2] = zeros;
}
void func_0886FA58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x0887E1E0u, 0x08CBF840u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0xCu, 0u);
}
void func_0886FDB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x0887E1E0u, 0x08CBF890u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0xCu, 0u);
}
void func_0887E4F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x0886AD04u, 0x08CC1020u);
    put(rt, self + 0x74u, 0u);
    put(rt, self + 0x70u, 0u);
}
void func_0887E750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x0886AD04u, 0x08CC1058u);
    put(rt, self + 0x74u, 0u);
    put(rt, self + 0x70u, 0u);
}
void func_0887E880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x0886AD04u, 0x08CC1090u);
    put(rt, self + 0x74u, 0u);
    put(rt, self + 0x70u, 0u);
}
void func_0887F37C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[2] = load8(G[4] + 0x20u); G[3] = 0u; if (G[2] != 0u) { G[4] = word(rt, G[4] + 0x74u); call_here(rt, ctx, 0x08883010u); G[3] = 1u; if (G[2] == 0u) G[3] = 0u; } G[2] = G[3]; }
void func_0888B29C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0xB0u); G[2] = 0x1Bu; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(8u), 0u); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(0x10u), 0u); store8(frame.at(0x14u), 0u); G[4] = word(rt, G[4] + 0x18u); call_here(rt, ctx, 0x088936A4u); }
void func_0888FE08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 aligned = (__builtin_bswap32(word(rt, self + 0xCu)) + 0xFu) & ~0xFu;
    put(rt, out, __builtin_bswap32(word(rt, self)) - aligned);
    const u32 next = word(rt, self + 8u);
    put(rt, self, __builtin_bswap32(aligned));
    ctx.gpr[2] = aligned + __builtin_bswap32(next);
}
void func_0888FE40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 aligned = (__builtin_bswap32(word(rt, self + 0xCu)) + 0xFu) & ~0xFu;
    put(rt, out, __builtin_bswap32(word(rt, self)) - aligned);
    const u32 next = word(rt, self + 8u);
    put(rt, self, __builtin_bswap32(aligned));
    ctx.gpr[2] = aligned + __builtin_bswap32(next);
}
void func_088910E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; G[4] = word(rt, G[4] + 0x8Cu); call_here(rt, ctx, 0x088DAD00u); G[4] = word(rt, G[16] + 0x94u); G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 0x20u); } G[16] = s0; jump(ctx, G[25]); }
void func_08891D28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[5] &= 0xFFu; G[2] = 1u; if (G[5] != G[2]) call_here(rt, ctx, 0x088918F8u); else call_here(rt, ctx, 0x08891C5Cu); }
// Clears the state of the object at a0: words +0x30 and +0x34, a byte and a word at 0x8448/0x844C, and the word at +0x41C of four slots 0x3E8 apart.
// Clears the fields at self+0x30/0x34 and at block = self+0x10000 (-0x7BB4/-0x7BB8), then clears the word at +0x41C
// of 4 rows, each 0x3E8 bytes apart from self.
void func_08893160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 block = self + 0x10000u;
    put(rt, block - 0x7BB4u, 0u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
    store8(block - 0x7BB8u, 0u);
    u32 row = self;
    u32 remaining = 4u;
    do {
        remaining -= 1u;
        put(rt, row + 0x41Cu, 0u);
        row += 0x3E8u;
    } while (remaining != 0u);
    ctx.gpr[2] = block;
    ctx.gpr[3] = row;
    ctx.gpr[5] = remaining;
}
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
// Stores the byte-swapped a1 at +0x18 of the object *a0 after 08894B60 has run on it; does nothing when *a0 is null.
void func_08894E8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        G[16] = __builtin_bswap32(G[5]);
        G[2] = word(rt, G[4]);
        G[4] = G[2];
        if (G[2] != 0u) {
            call_here(rt, ctx, 0x08894B60u);
            put(rt, G[2] + 0x18u, G[16]);
        }
    }
    G[16] = s0;
}
// Resets the car-state record at word(a0+0x24): scale 1.0 at +0xA8, the float at 0x520 of the object at word(a0+8) stored at +0x34 and +0x24, zero words at +0x28/+0x2C/+0x30, zero bytes at +0x95 and +0x3A.
// Resets the object at self+0x24 from the state at self+8: its float at +0x520 (scale) goes into the fields
// at +0x34/+0x24, +0x28..+0x30 and the bytes at +0x95/+0x3A are cleared; +0xA8 gets 1.0f.
void func_088BCA5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 state = word(rt, self + 8u);
    const u32 obj = word(rt, self + 0x24u);
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[0] = 1.0f;
    ctx.fpr[1] = float_at(rt, state + 0x520u);
    const u32 scale_bits = bits_of(ctx.fpr[1]);
    put(rt, obj + 0xA8u, bits_of(ctx.fpr[0]));
    put(rt, obj + 0x34u, scale_bits);
    store8(obj + 0x95u, 0u);
    put(rt, obj + 0x24u, scale_bits);
    put(rt, obj + 0x28u, 0u);
    put(rt, obj + 0x2Cu, 0u);
    put(rt, obj + 0x30u, 0u);
    store8(obj + 0x3Au, 0u);
    ctx.gpr[2] = obj;
    ctx.gpr[3] = state;
}
// Calls 088C541C; returns 0 when it returns null, otherwise the word it points to minus 6 when that word is 7 or more, else 0.
void func_088C55C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    G[5] = 4u;
    call_here(rt, ctx, 0x088C541Cu);
    if (G[2] == 0u) {
        G[2] = 0u;
        return;
    }
    const u32 value = word(rt, G[2]);
    G[2] = value - 6u;
    if (static_cast<s32>(value) < 7) G[2] = 0u;
}
// Sets the flag at +0x25 and stores a1 at +0x74; when the low byte of a2 is 1, stores a2 at +0x27 and a1 at +0x194, and also at +0x7C when a1 is below the old value there (unsigned).
// Sets the byte at self+0x25 to 1 and the word at self+0x74 to a1. With a2 (masked) equal to 1 it also stores a1 at
// self+0x194, and at self+0x7C when a1 is below the word there (v0 = that comparison); otherwise v0 = 1.
void func_088D08E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 mode = ctx.gpr[6] & 0xFFu;
    store8(self + 0x25u, 1u);
    put(rt, self + 0x74u, value);
    ctx.gpr[6] = mode;
    if (mode != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 current = word(rt, self + 0x7Cu);
    store8(self + 0x27u, mode);
    const u32 lower = value < current ? 1u : 0u;
    put(rt, self + 0x194u, value);
    if (lower != 0u) put(rt, self + 0x7Cu, value);
    ctx.gpr[2] = lower;
}
// If the signed word at +8 of a0 is below a3, stores a3, a1 and a2 at +8, +0 and +4 and returns 0; otherwise returns -1 when that word differs from a3, else 1.
void func_088D1DCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 current = word(rt, self + 8u);
    if (static_cast<s32>(current) < static_cast<s32>(G[7])) {
        put(rt, self + 8u, G[7]);
        put(rt, self, G[5]);
        put(rt, self + 4u, G[6]);
        G[2] = 0u;
        return;
    }
    G[2] = (current ^ G[7]) != 0u ? 0xFFFFFFFFu : 1u;
}
void func_088D5FA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; call_here(rt, ctx, 0x08931014u); G[6] = G[2]; G[4] = G[16]; G[7] = G[3]; G[8] = 0u; } G[16] = s0; jump(ctx, 0x088D5ED0u); }
void func_088DA3EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[3] = 1u; G[2] = word(rt, G[4] + 0x640u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x088E672Cu); G[3] = G[2]; } G[2] = G[3]; }
// 0x088DA6A8: masks a3 to a byte and, when a0's +0x134 holds an object, calls that object's vtable entry at +0x94
// (a0 = the object, the other argument registers unchanged); v0 = 1 in both cases.
void func_088DA6A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 flag = ctx.gpr[7] & 0xFFu;
    const u32 object = word(rt, ctx.gpr[4] + 0x134u);
    if (object != 0u) call_set(rt, ctx, word(rt, word(rt, object) + 0x94u), {object, ctx.gpr[5], ctx.gpr[6], flag});
    ctx.gpr[2] = 1u;
}
// Moves a slot of a byte table (entries at +0x54 and +0x58, the slot at a0+a1): when the byte at +0x58 is not a2, a3 == -1 means a1, and the entry at +0x54 is swapped into the slot at a0 + that byte. Then stores a2 at +0x58.
// Byte record at self+a1: tag at +0x58, link at +0x54 (both signed). When the tag equals a2 nothing changes
// (v0 = ~a3). Otherwise the old link's entry in the same block takes the record's link and loses its tag, the
// record's link becomes a3 (a1 when a3 is -1), and the tag becomes a2.
void func_088DC180(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5];
    const u32 record = self + offset;
    const u32 tag = sext(load8(record + 0x58u), 8u);
    const u32 inverted = ~ctx.gpr[7];
    u32 link = ctx.gpr[7];
    if (inverted == 0u) link = offset;
    ctx.gpr[2] = inverted;
    ctx.gpr[3] = tag;
    if (tag == ctx.gpr[6]) return;
    const u32 old_link = sext(load8(record + 0x54u), 8u);
    ctx.gpr[2] = old_link;
    if (link != old_link) {
        const u32 target = self + old_link;
        store8(target + 0x54u, old_link);
        store8(target + 0x58u, 0u);
        store8(record + 0x54u, link);
    }
    store8(record + 0x58u, ctx.gpr[6]);
}
void func_088DC1B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 0x30u); G[6] = G[4]; if (G[3] != G[5]) { G[3] = G[5]; put(rt, G[6] + 0x30u, G[5]); } G[2] = word(rt, G[6] + 0x130u); store8(G[2] + 1u, G[3]); G[3] = word(rt, G[6] + 0x640u); G[4] = G[3]; if (G[3] == 0u) return; G[5] = load8(G[6] + 0x30u); jump(ctx, 0x088E649Cu); }
// 0x088E4EC0: 0x08B0979C() makes a handle; with a handle, 0x08B099A4(handle, 3) runs as a tail call; with none
// the function returns 0x5A itself.
void func_088E4EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 handle = call_set(rt, ctx, 0x08B0979Cu, {});
    if (handle != 0u) return tail_call(ctx, 0x08B099A4u, {handle, 3u});
    ctx.gpr[2] = 0x5Au;
}
void func_088E7228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[3] = G[4]; G[5] = 0u; G[2] = word(rt, G[4] + 8u); G[4] = G[2]; if (G[2] != 0u) { G[5] = word(rt, G[3] + 4u); call_here(rt, ctx, 0x088DF13Cu); G[5] = word(rt, G[2] + 0x7Cu); } G[2] = G[5]; }
void func_088E750C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[3] = G[4]; G[5] = 0u; G[2] = word(rt, G[4] + 8u); G[4] = G[2]; if (G[2] != 0u) { G[5] = word(rt, G[3] + 4u); call_here(rt, ctx, 0x088DD0E4u); G[5] = G[2]; } G[2] = G[5]; }
// Stores the sign-extended a1 and a2 bytes at +0x2A1 and +0x2A0 of a0; when the object at +0x2E4 exists and +0x1C is null, stores a2 at its +0x3D and a1 at its +0x3E.
// Stores the bytes a1 and a2 (sign-extended) at self+0x2A1 and self+0x2A0. When the record at self+0x2E4 exists
// and self+0x1C is 0, a2 goes to the record's +0x3D and a1 to the +0x3E of the record (v0 = that record).
void func_088E7EDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = sext(ctx.gpr[5], 8u);
    const u32 second = sext(ctx.gpr[6], 8u);
    store8(self + 0x2A1u, first);
    store8(self + 0x2A0u, second);
    const u32 record = word(rt, self + 0x2E4u);
    ctx.gpr[3] = record;
    if (record == 0u) return;
    const u32 mode = word(rt, self + 0x1Cu);
    ctx.gpr[2] = mode;
    if (mode != 0u) return;
    store8(record + 0x3Du, second);
    const u32 current = word(rt, self + 0x2E4u);
    ctx.gpr[2] = current;
    store8(current + 0x3Eu, first);
}
// Clears bytes +0x12 and +0x2B7 of a0 and sets word +8 to 9; when +0x1C is null and the object at +0x2E4 exists, clears its byte +3 and sets its word +0x38 to 9.
// Clears the bytes at self+0x12 and self+0x2B7 and sets the word at self+8 to 9. When self+0x1C is 0 and the
// record at self+0x2E4 exists, clears its byte +3 and sets its word +0x38 to 9 (v0 = the record).
void func_088E82AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = word(rt, self + 0x1Cu);
    store8(self + 0x12u, 0u);
    store8(self + 0x2B7u, 0u);
    put(rt, self + 8u, 9u);
    ctx.gpr[2] = mode;
    ctx.gpr[3] = 9u;
    if (mode != 0u) return;
    const u32 record = word(rt, self + 0x2E4u);
    ctx.gpr[2] = record;
    if (record == 0u) return;
    store8(record + 3u, 0u);
    const u32 current = word(rt, self + 0x2E4u);
    ctx.gpr[2] = current;
    put(rt, current + 0x38u, 9u);
}
void func_088EF8C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u);  call_here(rt, ctx, 0x088F0FF8u); G[16] = G[2]; call_here(rt, ctx, 0x088F0ED8u); G[16] = G[16] + G[2] + 0x18u; G[2] = G[16] & ~0xFu; } G[16] = s0; }
void func_088F1288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); G[5] = G[4] + 0x14u; G[6] = frame.at(0u); put(rt, G[4], 0u); G[2] = 0x08BB8D54u; G[4] += 4u; put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08BB8D60u); }
// Stores 0x08CC3C58 at *a0, then calls 08B35254 on the pointer at +4 of a0; tail-calls 08AF20E8 with a0 unchanged.
void func_088F40CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        G[2] = 0x08CC3C58u;
        G[16] = G[4];
        G[4] = word(rt, G[4] + 4u);
        put(rt, G[16], G[2]);
        call_here(rt, ctx, 0x08B35254u);
        G[4] = G[16];
    }
    G[16] = s0;
    jump(ctx, 0x08AF20E8u);
}
// Unlinks the node a2 from its doubly linked list (previous at +0x104, next at +0x108): the previous node, or a1 when there is none, gets the next link; the next node gets the previous link; the node's links are cleared.
// Unlinks a two-ended list in self (a2): head at +0x104, tail at +0x108. The tail's value goes to the head's
// +0x108 link, or to *out (a1) when there is no head; the head's value goes to the tail's +0x104 link; then both are cleared.
void func_088F5C54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[6];
    const u32 out = ctx.gpr[5];
    const u32 head = word(rt, self + 0x104u);
    u32 value = word(rt, self + 0x108u);
    if (head != 0u) put(rt, head + 0x108u, value);
    else put(rt, out, value);
    const u32 tail = word(rt, self + 0x108u);
    if (tail != 0u) {
        value = word(rt, self + 0x104u);
        put(rt, tail + 0x104u, value);
    }
    put(rt, self + 0x104u, 0u);
    put(rt, self + 0x108u, 0u);
    ctx.gpr[2] = value;
    ctx.gpr[3] = tail;
}
// Sets bit a1 (mod 32) in the bitmap word at a0+0x2C + (a1 >> 5) * 4, but only for 0 <= a1 < 4.
// Sets bit a1 (mod 32) in the word at self+0x2C + 4*(a1 >> 5), but only for a1 in 0..3 (a1 < 0 does nothing).
// v0 = the word offset and v1 = the bit, both for any a1 >= 0.
void func_088F8A20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    const bool in_range = index < 4;
    if (index < 0) return;
    const u32 word_offset = sra(ctx.gpr[5], 5u) << 2;
    const u32 bit = 1u << (ctx.gpr[5] & 31u);
    ctx.gpr[2] = word_offset;
    ctx.gpr[3] = bit;
    if (!in_range) return;
    const u32 slot = ctx.gpr[4] + 0x2Cu + word_offset;
    const u32 value = word(rt, slot) | bit;
    put(rt, slot, value);
    ctx.gpr[2] = value;
}
void func_088FDF98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B35254u); put(rt, G[16] + 0x4u, 0u); } } G[16] = s0; }
void func_0890599C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_member(rt, ctx, 0x0u, 0x08B59ADCu);
}
void func_08906304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[1] = float_at(rt, G[5]); ctx.fpr[3] = float_at(rt, G[5] + 4u); ctx.fpr[0] = float_at(rt, G[4]); ctx.fpr[2] = float_at(rt, G[4] + 4u); ctx.fpr[4] = float_at(rt, G[5] + 8u); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[3]); ctx.fpr[1] = float_at(rt, G[4] + 8u); ctx.fpr[3] = float_at(rt, G[4] + 0xCu); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[2]; ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[4]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[3]; }
// Adds a1 to the words at +4, +8, ... of a0, count = the word at +0 of a0 (no effect when count is not positive).
// Adds a1 to each of the `count` words at self+4, self+8, ..., where count is the signed word at self.
// count <= 0 returns at once with v0 = count; otherwise v0 = 0 and v1 = the pointer just past the last word.
void func_08915DB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 delta = ctx.gpr[5];
    const u32 count = word(rt, self);
    ctx.gpr[2] = count;
    ctx.gpr[6] = 0u;
    if (static_cast<s32>(count) <= 0) return;
    u32 slot = self;
    u32 done = 0u;
    bool more = true;
    do {
        const u32 value = word(rt, slot + 4u) + delta;
        put(rt, slot + 4u, value);
        done += 1u;
        more = static_cast<s32>(done) < static_cast<s32>(word(rt, self));
        slot += 4u;
    } while (more);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = slot;
    ctx.gpr[6] = done;
}
void func_0891FF94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[4] + 0x1FCu); G[3] = (1u << (G[5] & 31u)) & 0x3C198u; G[5] = G[5] < 0x12u ? 1u : 0u; G[2] = 0u; if (G[5] != 0u && G[3] != 0u) return; G[2] = 1u; }
void func_08927A88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[16]; call_here(rt, ctx, 0x08927A0Cu); G[4] = G[16]; call_here(rt, ctx, 0x08B507B8u); G[2] = G[16]; } G[16] = s0; }
void func_08929D98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x08B35FD8u); G[3] = 0u; if (G[2] == 0u) G[3] = word(rt, G[16] + 4u); G[2] = G[3]; } G[16] = s0; }
// Returns 100 times the halfword at +0x16 of the entry at word(a0+4) + 2*a1, or 0 when a1 is not below 16 (signed).
void func_08931990(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    G[2] = 0u;
    if (static_cast<s32>(G[5]) >= 0x10) return;
    const u32 entry = word(rt, G[4] + 4u) + (G[5] << 1);
    G[2] = load16(entry + 0x16u) * 100u;
}
void func_08931B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_member(rt, ctx, 0x18u, 0x08937B04u);
}
void func_08938F18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_member(rt, ctx, 0x4u, 0x08B35254u);
}
void func_08938F50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_member(rt, ctx, 0x1Cu, 0x08B35254u);
}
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
void func_0893A13C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x0893A104u); G[5] = G[2]; G[3] = word(rt, G[2]); G[2] = 0x7FFFFFFFu; G[4] = G[3] + 1u; if (G[3] != G[2]) put(rt, G[5], G[4]); }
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
// Calls 08958904 on a0; returns f0 = 1.0, or the float at +0x778 of the object at +8 of a0 when that call returns non-zero.
void func_08958AA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        G[16] = G[4];
        call_here(rt, ctx, 0x08958904u);
        ctx.fpr[0] = 1.0f;
        if (G[2] != 0u) {
            G[2] = word(rt, G[16] + 8u);
            ctx.fpr[0] = float_at(rt, G[2] + 0x778u);
        }
    }
    G[16] = s0;
}
void func_08959F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); if (static_cast<std::int32_t>(G[5]) < 0) return; G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(word(rt, G[4] + 8u)) ? 1u : 0u; if (G[2] == 0u) return; call_here(rt, ctx, 0x08959180u); G[3] = 3u; put(rt, G[2] + 0xA0u, 3u); }
void func_08966ED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    state_half(rt, ctx, 0x28u);
}
void func_08966F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    state_half(rt, ctx, 0x2Au);
}
void func_08966F40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    state_half(rt, ctx, 0x2Cu);
}
void func_08966F78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    state_half(rt, ctx, 0x2Eu);
}
// Returns 0.5f. When the call at 08966174 returns non-zero, returns the float at +0x20 of the object pointed to by +0x80 of self.
void func_089671FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08966174u);
    u32 result = G[2];
    float value = 0.5f;
    if (result != 0u) {
        result = word(rt, self + 0x80u);
        value = float_at(rt, result + 0x20u);
    }
    G[2] = result;
    ctx.fpr[0] = value;
}
// Returns 0.5f. When the call at 08966174 returns non-zero, returns the float at +0x24 of the object pointed to by +0x80 of self.
void func_08967234(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08966174u);
    u32 result = G[2];
    float value = 0.5f;
    if (result != 0u) {
        result = word(rt, self + 0x80u);
        value = float_at(rt, result + 0x24u);
    }
    G[2] = result;
    ctx.fpr[0] = value;
}
// Returns the word at +0x1B0 of self as a float divided by 60. When that word is negative it is halved first (low bit kept, logical shift) and doubled as a float.
void func_089775D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 raw = word(rt, ctx.gpr[4] + 0x1B0u);
    const u32 shifted = raw >> 1u;
    const u32 halved = (raw & 1u) | shifted;
    float as_float = static_cast<float>(static_cast<std::int32_t>(raw));
    if (static_cast<std::int32_t>(raw) < 0) {
        as_float = static_cast<float>(static_cast<std::int32_t>(halved));
        as_float = as_float + as_float;
    }
    ctx.fpr[1] = as_float;
    ctx.fpr[0] = as_float / 60.0f;
    G[2] = raw;
    G[3] = shifted;
    G[4] = halved;
}
void func_089893DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x1E0u);
    {
        GuestFrame frame(ctx, 0x10u);
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA39B4u});
    }
    tail_call(ctx, 0x089CBF68u, {member});
}
void func_08989414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x1E0u);
    {
        GuestFrame frame(ctx, 0x10u);
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA39B4u});
    }
    tail_call(ctx, 0x089CBF70u, {member});
}
void func_08A3533C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4] + 0x18u); G[4] = 0x08CACEC8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A3A6FCu); }
void func_0899166C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08A76ACCu, 0x08CCC620u);
    set_byte(rt, self + 0x18u, 0u);
    put(rt, self + 0x14u, 0u);
}
void func_089A0120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0x13Cu); G[3] = G[2] | 0x10u; G[2] &= 8u; G[7] = 0u; if (G[2] != 0u) { put(rt, G[4] + 0x13Cu, G[3]); call_here(rt, ctx, 0x0899FD68u); G[7] = 2u; } G[2] = G[7]; }
// Calls 089CEFE8 on self; returns the float at +0x18 of its result, or +0x1C when the word at +0x120 of self is zero.
void func_089CFC5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x089CEFE8u);
    const u32 obj = G[2];
    const u32 flag = word(rt, self + 0x120u);
    ctx.fpr[0] = float_at(rt, obj + (flag != 0u ? 0x18u : 0x1Cu));
    G[2] = flag;
    G[3] = obj;
}
// Calls 089CEFE8 on self; returns the float at +0x1C of its result, or +0x18 when the word at +0x120 of self is zero.
void func_089CFC94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x089CEFE8u);
    const u32 obj = G[2];
    const u32 flag = word(rt, self + 0x120u);
    ctx.fpr[0] = float_at(rt, obj + (flag != 0u ? 0x1Cu : 0x18u));
    G[2] = flag;
    G[3] = obj;
}
void func_089F9CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x089F9BFCu); G[3] = word(rt, G[2]); G[2] = (G[16] << 4) - (G[16] << 2) + G[3]; } G[16] = s0; }
void func_08A12AE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_member(rt, ctx, 0x44u, 0x08B35254u);
}
void func_08A1845C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[6] = frame.at(0u); G[7] = frame.at(4u); G[8] = frame.at(8u); G[9] = frame.at(0xCu); put(rt, frame.at(0u), bits_of(ctx.fpr[12])); put(rt, frame.at(4u), bits_of(ctx.fpr[13])); put(rt, frame.at(8u), bits_of(ctx.fpr[14])); put(rt, frame.at(0xCu), bits_of(ctx.fpr[15])); call_here(rt, ctx, 0x08A18270u); }
// Calls 08B28DCC on self, then clears its fields: words at +0x28, +0x30, +0x34, bytes at +0x2C and +0x2D.
void func_08A26D68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08B28DCCu);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x28u, 0u);
    store8(self + 0x2Cu, 0u);
    store8(self + 0x2Du, 0u);
    put(rt, self + 0x30u, 0u);
}
void func_08A31880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08A76ACCu, 0x08CD14C0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x14u, 0u);
}
// Tail call. When the pointer at +0x14 of a0 is null, first calls 08A341A4 on a0; then tail-calls 08B2E214 with the pointer at +0x14 as a0.
void func_08A3420C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0x14u) == 0u) {
            call_here(rt, ctx, 0x08A341A4u);
        }
        const u32 target = word(rt, self + 0x14u);
        G[2] = target;
        G[4] = target;
    }
    jump(ctx, 0x08B2E214u);
}
// Calls 08A37DD0 with a0 = 0, stores its result in a frame slot, then calls 08A76AB4 with a0 = self and a1 = that slot.
void func_08A37E90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    G[4] = 0u;
    call_here(rt, ctx, 0x08A37DD0u);
    const u32 handle = G[2];
    put(rt, frame.at(0u), handle);
    G[4] = self;
    G[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AB4u);
}
void func_08A380F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD16E0u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] = 1u; call_here(rt, ctx, 0x08A37DD0u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A780B0u); }
void func_08A4D764(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x58u) & 0x200u; if (G[2] == 0u) return; ctx.fpr[12] = float_at(rt, G[4] + 0x68u); G[1] = 0x41600000u; ctx.fpr[0] = 14.0f; ctx.fpr[1] = float_at(rt, G[4] + 0x24u); ctx.fpr[12] = ctx.fpr[12] + ctx.fpr[0]; put(rt, G[4] + 0x28u, 0u); ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[1]); jump(ctx, 0x08A4CF24u); }
void func_08A50250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[3] = G[5]; G[2] = 0x80460008u; G[4] = G[5]; G[5] = 0u; if (G[3] == 0u) return; G[7] = 0u; call_here(rt, ctx, 0x08B0C5C0u); G[2] = 0u; }
void func_08A5356C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = G[6]; G[16] = G[4] + 0x3Cu; G[4] += 0x38u; call_here(rt, ctx, 0x08C1D1ACu); G[16] ^= G[2]; G[2] = G[16] != 0u ? 1u : 0u; } G[16] = s0; }
void func_08A645EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[6] = G[5]; G[5] = 0x1Cu; G[16] = G[4]; call_here(rt, ctx, 0x08A644FCu); G[2] = 0x08CD2CF0u; put(rt, G[16], G[2]); } G[16] = s0; }
void func_08A64840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD2B38u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A64554u); G[4] = G[16]; G[5] = 0xCu; } G[16] = s0; jump(ctx, 0x08A5BB84u); }
void func_08A64898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[6] = G[5]; G[5] = 0x11u; G[16] = G[4]; call_here(rt, ctx, 0x08A644FCu); G[2] = 0x08CD2B38u; put(rt, G[16], G[2]); } G[16] = s0; }
void func_08A64B44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[6] = G[5]; G[5] = 2u; G[16] = G[4]; call_here(rt, ctx, 0x08A644FCu); G[2] = 0x08CD28E0u; put(rt, G[16], G[2]); } G[16] = s0; }
// Calls 08A5B828 on self, then sets self's vtable to 08CD3C58 and clears the words at +0x0C and +0x10.
void func_08A76B04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08A5B828u);
    const u32 vtable = 0x08CD3C58u;
    put(rt, self, vtable);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0xCu, 0u);
    G[2] = vtable;
}
// Calls 08AA1DE8 with a1 = a two-word scratch pair in the frame, then copies the pair to the address that was passed in a1.
void func_08AA1EAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    G[5] = frame.at(0u);
    call_here(rt, ctx, 0x08AA1DE8u);
    const u32 lo = word(rt, frame.at(0u));
    const u32 hi = word(rt, frame.at(4u));
    put(rt, out, lo);
    put(rt, out + 4u, hi);
    G[2] = lo;
    G[3] = hi;
}
void func_08AAE250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A5B930u); put(rt, G[16] + 0xCu, 0u); } } G[16] = s0; }
void func_08ABB7B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[5]; G[7] = G[6]; if (G[4] == 0u) return; G[2] = word(rt, G[4]); G[5] = G[4]; G[6] = G[3]; G[4] = G[2]; if (G[2] == 0u) return; G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 0x60u); jump(ctx, G[25]); }
// Virtual call: a0 points at an object pointer. Tail-calls the slot at +0x1C of that object with a0 = the object, a1 = a0, a2 = a1, a3 = a2 & 0xFF. Returns 0 when a0 or the object is null.
void func_08ABC958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    G[3] = arg1;
    G[7] = arg2 & 0xFFu;
    if (holder == 0u) {
        G[2] = 0u;
        return;
    }
    const u32 object = word(rt, holder);
    G[5] = holder;
    G[6] = arg1;
    G[4] = object;
    if (object == 0u) {
        G[2] = 0u;
        return;
    }
    const u32 vtable = word(rt, object);
    G[2] = vtable;
    G[25] = word(rt, vtable + 0x1Cu);
    jump(ctx, G[25]);
}
// Virtual call: a0 points at an object pointer. Tail-calls the slot at +0x34 of that object with a0 = the object, a1 = a0, a2 = a1, a3 = a2 & 0xFF. Returns 0 when a0 or the object is null.
void func_08ABCA10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    G[3] = arg1;
    G[7] = arg2 & 0xFFu;
    if (holder == 0u) {
        G[2] = 0u;
        return;
    }
    const u32 object = word(rt, holder);
    G[5] = holder;
    G[6] = arg1;
    G[4] = object;
    if (object == 0u) {
        G[2] = 0u;
        return;
    }
    const u32 vtable = word(rt, object);
    G[2] = vtable;
    G[25] = word(rt, vtable + 0x34u);
    jump(ctx, G[25]);
}
void func_08ABCBB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[5]; G[7] = G[6]; if (G[4] == 0u) return; G[2] = word(rt, G[4]); G[5] = G[4]; G[6] = G[3]; G[4] = G[2]; if (G[2] == 0u) return; G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 0x20u); jump(ctx, G[25]); }
void func_08AC1028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[9] &= 0xFFu; G[3] = word(rt, G[8] + 4u); G[2] = word(rt, G[8]); G[8] = frame.at(0u); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08AC0F08u); }
// Calls 0x08AC1060 with a 0x20-byte frame: its a3 is the frame, which holds the words at a3+0 and a3+4 (the
// callee's arguments), and t0 is masked to a byte.
void func_08AC11E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[8] &= 0xFFu; G[3] = word(rt, G[7] + 4u); G[2] = word(rt, G[7]); G[7] = frame.at(0u); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08AC1060u); }
void func_08AC4658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08C7ACD8u); G[4] = 0x08CFFCB8u; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08CFFCF4u; call_here(rt, ctx, 0x08B2B6F4u); G[4] = G[2]; } jump(ctx, 0x08B35254u); }
// Calls 08AD55EC on self, then sets: self at +0x2C, words zero at +0x28 and +0x30, bytes zero at +0x34 and +0x35.
void func_08AC9208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08AD55ECu);
    put(rt, self + 0x2Cu, self);
    put(rt, self + 0x30u, 0u);
    store8(self + 0x34u, 0u);
    store8(self + 0x35u, 0u);
    put(rt, self + 0x28u, 0u);
}
// Table lookup: a1 is an index, a0 the table, +0x220 the count. Inside the count, the entry address is a0 + 68 * a1 (stored to a2 when a2 is non-null, result 0); otherwise (or a2 null) the result is 0x80001000. v1 = 1 when inside, else 0 (the scaled index when inside).
void func_08ACA378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 inside = index < word(rt, self + 0x220u) ? 1u : 0u;
    u32 result = 0x80001000u;
    u32 scaled = inside;
    if (inside != 0u) {
        scaled = index << 6;
        const u32 entry = self + ((index << 2) + scaled);
        if (out != 0u) {
            put(rt, out, entry);
            result = 0u;
        }
    }
    G[3] = scaled;
    G[2] = result;
}
void func_08AD22D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08AD2060u); G[4] = G[16] + 0x2A4u; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08C3DDB8u); }
// Calls vtable slot 0x64 of self, then tail-jumps to vtable slot 0x1C of self with self in a0. self is kept in s0.
void func_08AD430C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 vtable = word(rt, ctx.gpr[4]);
        const u32 method = word(rt, vtable + 0x64u);
        ctx.gpr[2] = vtable;
        ctx.gpr[3] = method;
        ctx.gpr[16] = ctx.gpr[4];
        call_here(rt, ctx, method);
        ctx.gpr[2] = word(rt, ctx.gpr[16]);
        ctx.gpr[4] = ctx.gpr[16];
        ctx.gpr[25] = word(rt, ctx.gpr[2] + 0x1Cu);
    }
    ctx.gpr[16] = saved_s0;
    jump(ctx, ctx.gpr[25]);
}
// Calls 08AD023C on self, then sets self's vtable to 08CD6E20 and stores self at the global 08D404DC.
void func_08AD43C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08AD023Cu);
    const u32 vtable = 0x08CD6E20u;
    put(rt, self, vtable);
    G[2] = vtable;
    G[3] = high_half(0x08D404DCu);
    put(rt, 0x08D404DCu, self);
}
void func_08ADA968(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = 0x08C90C84u; GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08AD9E74u); G[3] = 0u; if (G[2] != 0u) { G[3] = word(rt, G[2] + 0x38u); G[2] = word(rt, G[2] + 0x28u); G[3] = G[2] + G[3]; } G[2] = G[3]; }
void func_08ADA9A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = 0x08C90C8Cu; GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08AD9E74u); G[3] = 0u; if (G[2] != 0u) { G[3] = word(rt, G[2] + 0x3Cu); G[2] = word(rt, G[2] + 0x28u); G[3] = G[2] + G[3]; } G[2] = G[3]; }
void func_08ADAA90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = 0x08C90CACu; GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08AD9E74u); G[3] = 0u; if (G[2] != 0u) { G[3] = word(rt, G[2] + 0x40u); G[2] = word(rt, G[2] + 0x2Cu); G[3] = G[2] - G[3]; } G[2] = G[3]; }
// Calls 08AE4120 with f12 = the float at 08CB6128; then adds the high half of 08CB6128 to the word at +0x4C of self.
// Calls 0x08AE4120 with f12 = the float at 0x08CB6128, then adds the callee's result to the word at self+0x4C
// (self kept in s0).
void func_08AE4144(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = high_half(0x08CB6128u);
        ctx.gpr[16] = ctx.gpr[4];
        ctx.fpr[12] = float_at(rt, 0x08CB6128u);
        call_here(rt, ctx, 0x08AE4120u);
        const u32 self = ctx.gpr[16];
        const u32 total = word(rt, self + 0x4Cu) + ctx.gpr[2];
        put(rt, self + 0x4Cu, total);
        ctx.gpr[3] = total;
    }
    ctx.gpr[16] = saved_s0;
}
void func_08AEB970(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); if (static_cast<std::int32_t>(G[4]) < 0) return; if (G[5] == 0u) call_here(rt, ctx, 0x08C7AA58u); else call_here(rt, ctx, 0x08C7AA90u); }
void func_08AF0978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = 0x08C926ACu; GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08AEFD90u); G[3] = 0xFFFFFFFFu; if (G[2] != 0u) { G[3] = word(rt, G[2] + 0x24u); G[2] = word(rt, G[2] + 0x20u); G[3] = G[2] - G[3]; } G[2] = G[3]; }
void func_08AF3270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; ctx.fpr[13] = ctx.fpr[13] + ctx.fpr[14]; ctx.fpr[15] = ctx.fpr[15] + ctx.fpr[16]; ctx.fpr[0] = 0.5f; G[1] = 0x3F800000u; ctx.fpr[1] = 1.0f; ctx.fpr[13] = psp_mul(ctx.fpr[13], ctx.fpr[12]); ctx.fpr[15] = psp_mul(ctx.fpr[15], ctx.fpr[0]); ctx.fpr[13] = psp_mul(ctx.fpr[13], ctx.fpr[0]); ctx.fpr[0] = psp_mul(ctx.fpr[13], ctx.fpr[15]); ctx.fpr[13] = ctx.fpr[13] - ctx.fpr[15]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[13] / ctx.fpr[0]; }
// Calls 08B58960 with f12/f13 = the floats at +0x20/+0x24 of self, then 08B52A08 on self+0x2C; returns 1 when that call returns non-zero, else 0.
void func_08AFAC20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.fpr[12] = float_at(rt, self + 0x20u);
    ctx.fpr[13] = float_at(rt, self + 0x24u);
    call_here(rt, ctx, 0x08B58960u);
    G[4] = self + 0x2Cu;
    call_here(rt, ctx, 0x08B52A08u);
    const u32 found = G[2];
    G[2] = found != 0u ? 1u : 0u;
}
// Calls 08B09264 on self with a1 = the second argument, then tail-calls 08B09298 with both arguments unchanged.
void func_08B0A0CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08B09264u);
        G[4] = self;
        G[5] = value;
    }
    jump(ctx, 0x08B09298u);
}
// Initialises the object at a0: vtable 08CD7B50, byte 1 at +0x14, zero words at +0x4, +0x8, +0xC, +0x10, +0x18, +0x1C, zero bytes at +0x15 and +0x16. Returns 1.
void func_08B0CBCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 vtable = 0x08CD7B50u;
    put(rt, self, vtable);
    store8(self + 0x14u, 1u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    store8(self + 0x15u, 0u);
    store8(self + 0x16u, 0u);
    put(rt, self + 0x18u, 0u);
    G[2] = vtable;
    G[3] = 1u;
}
void func_08B0DD50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[2] = G[4]; G[8] = G[5]; G[4] = word(rt, G[4] + 0x38u); G[5] = G[2]; G[7] = G[6]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x74u); G[6] = G[8]; call_here(rt, ctx, G[2]); }
// Calls the virtual slot +8 of the object at a0, then tail-calls its slot +0x10 with a0 = self.
void func_08B0DE3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 slot = word(rt, word(rt, self) + 0x8u);
        call_here(rt, ctx, slot);
        const u32 vtable = word(rt, self);
        G[2] = vtable;
        G[4] = self;
        target = word(rt, vtable + 0x10u);
    }
    G[25] = target;
    jump(ctx, G[25]);
}
void func_08B103EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4] + 0x90u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B2E28Cu); put(rt, G[16] + 0x90u, 0u); } } G[16] = s0; }
// Virtual call on self: slot 2 (`+0x8`) of its vtable with self, then a tail call to slot 5 (`+0x14`) of the same object (v0 = its vtable).
void func_08B10598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    ctx.gpr[16] = ctx.gpr[4];
    call_here(rt, ctx, word(rt, word(rt, ctx.gpr[4]) + 0x8u));
    const u32 object = ctx.gpr[16];
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    ctx.gpr[4] = object;
    ctx.gpr[25] = word(rt, vtable + 0x14u);
    jump(ctx, ctx.gpr[25]);
}
// Virtual call on self: slot 6 (`+0x18`) of its vtable with self, then a tail call to slot 3 (`+0xC`) of the same object (v0 = its vtable).
void func_08B105D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    ctx.gpr[16] = ctx.gpr[4];
    call_here(rt, ctx, word(rt, word(rt, ctx.gpr[4]) + 0x18u));
    const u32 object = ctx.gpr[16];
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    ctx.gpr[4] = object;
    ctx.gpr[25] = word(rt, vtable + 0xCu);
    jump(ctx, ctx.gpr[25]);
}
void func_08B1213C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B343D0u); G[4] = 0u; G[5] = 0u; if (static_cast<std::int32_t>(G[3]) >= 0) { G[4] = G[2]; G[5] = G[3]; } G[2] = G[4]; G[3] = G[5]; }
void func_08B13358(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[4] += 0x4D8u; call_here(rt, ctx, 0x08B2EEB8u); G[4] = 0x08CB4B88u; G[5] = 0u; call_here(rt, ctx, 0x08B1D7F0u); G[4] = G[2]; } jump(ctx, 0x08C7B220u); }
void func_08B19FF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = G[4] + 0x18u; G[3] = word(rt, G[4] + 0x18u); G[16] = G[4]; if (G[3] != 0u) { G[4] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[4] = G[16] + 0x10u; } G[16] = s0; jump(ctx, 0x08B19FECu); }
void func_08B218F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x08B35FD8u); G[3] = 0u; if (G[2] == 0u) G[3] = word(rt, G[16] + 4u); G[2] = G[3]; } G[16] = s0; }
void func_08B22C04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B219B0u); G[2] = 0x08CD95C0u; put(rt, G[16], G[2]); put(rt, G[16] + 8u, 0u); put(rt, G[16] + 4u, 0u); } G[16] = s0; }
// Clears the object: words +0x4, +0x8, +0xC and the 16 words from +0x10 to +0x4C, then +0x54 = -1 and +0x50 = 0.
void func_08B2C2E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    for (u32 i = 0; i < 16u; ++i) put(rt, self + 0x10u + 4u * i, 0u);
    ctx.gpr[3] = 16u;
    ctx.gpr[5] = 0x10u;
    ctx.gpr[2] = 0xFFFFFFFFu;
    put(rt, self + 0x54u, ctx.gpr[2]);
    put(rt, self + 0x50u, 0u);
}
// Size-class index of a1: bits = 32 - clz(a1 - 1). Index = bits - 5 when that is below 16 (else 0xF); 0 when a1 == 0 or bits < 5.
// a2 = 1 when bits < 5, v1 = 1 when the index is in range.
void func_08B2C4A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const u32 size = ctx.gpr[5];
    const u32 bits = 32u - static_cast<u32>(std::countl_zero(size - 1u));
    const bool small = bits < 5u;
    u32 index = 0u;
    ctx.gpr[3] = 32u;
    ctx.gpr[6] = small ? 1u : 0u;
    if (size != 0u) {
        const u32 scaled = bits - 5u;
        ctx.gpr[3] = scaled < 0x10u ? 1u : 0u;
        index = 0xFu;
        if (ctx.gpr[3] != 0u) index = scaled;
        if (small) index = 0u;
    }
    ctx.gpr[4] = index;
    ctx.gpr[2] = index;
}
void func_08B2F17C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = G[4]; G[5] = (G[5] & 0xFFu) ^ 1u; G[4] = 0x08CB5490u; G[7] = 0u; call_with(rt, ctx, 0x08C7A930u, 0x10u); G[3] = 0u; if (static_cast<std::int32_t>(G[2]) < 0) G[2] = 0u; }
// Releases the count at +0 when it is positive (0x08C7A938 with the count as its argument), then clears the count.
void func_08B2F1B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    ctx.gpr[16] = ctx.gpr[4];
    const u32 count = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = count;
    ctx.gpr[4] = count;
    if (static_cast<s32>(count) > 0) {
        call_here(rt, ctx, 0x08C7A938u);
        put(rt, ctx.gpr[16], 0u);
    }
}
// Returns 1 when the word at self+0xC is non-negative and 0x08C7AE80 of it returns non-negative, else 0
// (v0 = v1 = that flag).
void func_08B2FE44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0xCu); G[4] = G[2]; G[3] = 0u; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7AE80u); G[3] = static_cast<std::int32_t>(G[2]) >= 0 ? 1u : 0u; } G[2] = G[3]; }
void func_08B2FE7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = load8(G[4] + 5u); G[16] = G[4]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B2F44Cu); G[2] = 1u; store8(G[16] + 6u, 1u); } } G[16] = s0; }
// Releases the count at +0 when it is positive (0x08C7A938 with the count as its argument), then clears the count.
void func_08B31918(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    ctx.gpr[16] = ctx.gpr[4];
    const u32 count = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = count;
    ctx.gpr[4] = count;
    if (static_cast<s32>(count) > 0) {
        call_here(rt, ctx, 0x08C7A938u);
        put(rt, ctx.gpr[16], 0u);
    }
}
void func_08B32A98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[6] = 0x08C93B34u; G[16] = G[4]; call_here(rt, ctx, 0x08B22C74u); G[2] = 0x08CDA820u; put(rt, G[16], G[2]); } G[16] = s0; }
// Dispatch step: when t0 >= 4 and the handler word at a0+0x24 is set, loads a0, a1, a3 and t0 from the record in a3 and
// tail-jumps to the handler. Otherwise it returns with v0 = a3 (t0 = 1 when t0 < 4; a2 and a3 are set before the handler test).
void func_08B40BA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[7];
    ctx.gpr[8] = ctx.gpr[8] < 4u ? 1u : 0u;
    ctx.gpr[2] = record;
    if (ctx.gpr[8] != 0u) return;
    const u32 handler = word(rt, ctx.gpr[4] + 0x24u);
    ctx.gpr[25] = handler;
    ctx.gpr[6] = record + 0x14u;
    ctx.gpr[3] = record + 0x10u;
    if (handler == 0u) return;
    ctx.gpr[8] = word(rt, ctx.gpr[4] + 0x28u);
    ctx.gpr[7] = half_at(rt, ctx.gpr[3] + 2u);
    ctx.gpr[4] = word(rt, ctx.gpr[2] + 0xCu);
    ctx.gpr[5] = half_at(rt, ctx.gpr[2] + 0x10u);
    jump(ctx, handler);
}
// Tail-jumps to 0x08B40B48 when t0 is 0xC and the 16-bit field at a3+8 is below 0x20 (unsigned) and the signed half at a3+0xA
// is not negative (a2 = that half). Otherwise it returns; v0 is 0xC, or 0 when the field is out of range.
void func_08B40BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 0xCu;
    if (ctx.gpr[8] != 0xCu) return;
    const u32 record = ctx.gpr[7];
    const u32 field = half_at(rt, record + 0x8u);
    ctx.gpr[2] = field < 0x20u ? 1u : 0u;
    ctx.gpr[5] = sext(field, 16u);
    if (ctx.gpr[2] == 0u) return;
    const u32 offset = sext(half_at(rt, record + 0xAu), 16u);
    ctx.gpr[2] = offset;
    ctx.gpr[6] = offset;
    if (static_cast<s32>(offset) < 0) return;
    jump(ctx, 0x08B40B48u);
}
// Calls 08B4BDB0 with a fresh slot at the frame's bottom as its argument, then 08B4B6B0 with self, self and that slot.
void func_08B4BE00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    ctx.gpr[16] = ctx.gpr[4];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B4BDB0u);
    ctx.gpr[4] = ctx.gpr[16];
    ctx.gpr[5] = ctx.gpr[16];
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B4B6B0u);
}
// Calls 08B4BEC8 with a fresh slot at the frame's bottom as its argument, then 08B4B6B0 with self, self and that slot.
void func_08B4BF18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    ctx.gpr[16] = ctx.gpr[4];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B4BEC8u);
    ctx.gpr[4] = ctx.gpr[16];
    ctx.gpr[5] = ctx.gpr[16];
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B4B6B0u);
}
// Calls 08B4BFE0 with a fresh slot at the frame's bottom as its argument, then 08B4B6B0 with self, self and that slot.
void func_08B4C030(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    ctx.gpr[16] = ctx.gpr[4];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B4BFE0u);
    ctx.gpr[4] = ctx.gpr[16];
    ctx.gpr[5] = ctx.gpr[16];
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B4B6B0u);
}
// Compares the words at +4 of a0 and a1: when they differ returns 0; when equal writes 6 at a3+4, 8 at a3+0xC and a2 at a3,
// and returns 1 (a0 = 1).
void func_08B62884(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[3] = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[2] = word(rt, ctx.gpr[5] + 4u);
    ctx.gpr[4] = 0u;
    if (ctx.gpr[3] != ctx.gpr[2]) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, ctx.gpr[7] + 4u, 6u);
    ctx.gpr[4] = 1u;
    put(rt, ctx.gpr[7] + 0xCu, 8u);
    ctx.gpr[2] = 1u;
    put(rt, ctx.gpr[7], ctx.gpr[6]);
}
// 0x08B92B58: copies 8-byte elements from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
void func_08B92B58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 src = G[4];
    const u32 end = G[5];
    u32 dst = G[6];
    while (src != end) {
        const u32 next = src + 8u;
        if (dst != 0u) {
            const u32 high = word(rt, src + 4u);
            const u32 low = word(rt, src);
            put(rt, dst + 4u, high);
            put(rt, dst, low);
        }
        src = next;
        dst += 8u;
    }
    G[2] = dst;
}
// 0x08B92BC0: same 8-byte copy as 0x08B92B58 (from [a0, a1) to a2, null destination skipped).
void func_08B92BC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 src = G[4];
    const u32 end = G[5];
    u32 dst = G[6];
    while (src != end) {
        const u32 next = src + 8u;
        if (dst != 0u) {
            const u32 high = word(rt, src + 4u);
            const u32 low = word(rt, src);
            put(rt, dst + 4u, high);
            put(rt, dst, low);
        }
        src = next;
        dst += 8u;
    }
    G[2] = dst;
}
// 0x08B93AB0: signed binary-tree lookup: walks the tree at a0+8 comparing the node key at +0x10 with [a1];
// v0 = the last node it moved left from, or 0 when the tree is empty.
void func_08B93AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 node = word(rt, G[4] + 8u);
    u32 result = G[4] + 4u;
    if (node != 0u) {
        const u32 key = word(rt, G[5]);
        for (;;) {
            if (static_cast<s32>(word(rt, node + 0x10u)) < static_cast<s32>(key)) {
                node = word(rt, node + 0xCu);
            } else {
                result = node;
                node = word(rt, node + 8u);
            }
            if (node == 0u) break;
        }
    }
    G[2] = result;
}
// 0x08BABCBC: adds func_08894D88(a0)'s result to the sign-extended byte at a1, storing the low byte back through a1.
void func_08BABCBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    const u32 saved_s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 pointer = G[5];
        G[16] = sext(load8(pointer), 8u);
        G[17] = pointer;
        call_here(rt, ctx, 0x08894D88u);
        G[16] += G[2];
        store8(G[17], G[16]);
    }
    G[16] = saved_s0;
    G[17] = saved_s1;
}
// 0x08BABCF4: same as 0x08BABCBC (adds func_08894D88(a0)'s result to the byte at a1).
void func_08BABCF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    const u32 saved_s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 pointer = G[5];
        G[16] = sext(load8(pointer), 8u);
        G[17] = pointer;
        call_here(rt, ctx, 0x08894D88u);
        G[16] += G[2];
        store8(G[17], G[16]);
    }
    G[16] = saved_s0;
    G[17] = saved_s1;
}
// 0x08BBB848: copies 4-byte elements as two halfwords from [a0, a1) to a2, skipping a null destination;
// v0 = a2 + (a1 - a0).
void func_08BBB848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = G[5];
    u32 src = G[4];
    u32 dst = G[6];
    while (src != end) {
        const u32 next = src + 4u;
        if (dst != 0u) {
            const u32 high = load16(src + 2u);
            const u32 low = load16(src);
            store16(dst + 2u, high);
            store16(dst, low);
        }
        src = next;
        dst += 4u;
    }
    G[2] = dst;
}
// 0x08BDD8D8: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
void func_08BDD8D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = G[5];
    u32 src = G[4];
    u32 dst = G[6];
    while (src != end) {
        const u32 next = src + 2u;
        if (dst != 0u) {
            const u32 first = load8(src);
            store8(dst, first);
            const u32 second = load8(src + 1u);
            store8(dst + 1u, second);
        }
        src = next;
        dst += 2u;
    }
    G[2] = dst;
}
// 0x08BDD910: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
void func_08BDD910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = G[5];
    u32 src = G[4];
    u32 dst = G[6];
    while (src != end) {
        const u32 next = src + 2u;
        if (dst != 0u) {
            const u32 first = load8(src);
            store8(dst, first);
            const u32 second = load8(src + 1u);
            store8(dst + 1u, second);
        }
        src = next;
        dst += 2u;
    }
    G[2] = dst;
}
// 0x08BDDA3C: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
void func_08BDDA3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = G[5];
    u32 src = G[4];
    u32 dst = G[6];
    while (src != end) {
        const u32 next = src + 2u;
        if (dst != 0u) {
            const u32 first = load8(src);
            store8(dst, first);
            const u32 second = load8(src + 1u);
            store8(dst + 1u, second);
        }
        src = next;
        dst += 2u;
    }
    G[2] = dst;
}
// 0x08BDDAA0: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
void func_08BDDAA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = G[5];
    u32 src = G[4];
    u32 dst = G[6];
    while (src != end) {
        const u32 next = src + 2u;
        if (dst != 0u) {
            const u32 first = load8(src);
            store8(dst, first);
            const u32 second = load8(src + 1u);
            store8(dst + 1u, second);
        }
        src = next;
        dst += 2u;
    }
    G[2] = dst;
}
void func_08BE9188(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[6] = frame.at(0u); G[7] = 0u; ctx.fpr[0] = float_at(rt, G[5]); ctx.fpr[1] = float_at(rt, G[5] + 4u); G[8] = 0u; G[5] = frame.at(4u); put(rt, frame.at(4u), bits_of(ctx.fpr[0])); put(rt, frame.at(0u), bits_of(ctx.fpr[1])); call_here(rt, ctx, 0x08969D2Cu); }
void func_08BE953C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[7] = frame.at(4u); G[8] = frame.at(0u); ctx.fpr[0] = float_at(rt, G[5]); ctx.fpr[1] = float_at(rt, G[5] + 4u); G[6] = 0u; G[5] = 0u; put(rt, frame.at(4u), bits_of(ctx.fpr[0])); put(rt, frame.at(0u), bits_of(ctx.fpr[1])); call_here(rt, ctx, 0x0896A9C4u); }
void func_08BE9574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[6] = frame.at(0u); G[7] = 0u; ctx.fpr[0] = float_at(rt, G[5]); ctx.fpr[1] = float_at(rt, G[5] + 4u); G[8] = 0u; G[5] = frame.at(4u); put(rt, frame.at(4u), bits_of(ctx.fpr[0])); put(rt, frame.at(0u), bits_of(ctx.fpr[1])); call_here(rt, ctx, 0x0896A9C4u); }
// 0x08BF0DCC: copies 8-byte float pairs from [a0, a1) to a2, moving the words through f0/f1; v0 = a2 + (a1 - a0).
void func_08BF0DCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = G[5];
    u32 src = G[4];
    u32 dst = G[6];
    while (src != end) {
        if (dst != 0u) {
            ctx.fpr[0] = float_at(rt, src);
            put(rt, dst, bits_of(ctx.fpr[0]));
            ctx.fpr[1] = float_at(rt, src + 4u);
            put(rt, dst + 4u, bits_of(ctx.fpr[1]));
        }
        src += 8u;
        dst += 8u;
    }
    G[2] = dst;
}
// 0x08BF114C: copies 8-byte float pairs from [a0, a1) to a2, moving the words through f0/f1; v0 = a2 + (a1 - a0).
void func_08BF114C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = G[5];
    u32 src = G[4];
    u32 dst = G[6];
    while (src != end) {
        if (dst != 0u) {
            ctx.fpr[0] = float_at(rt, src);
            put(rt, dst, bits_of(ctx.fpr[0]));
            ctx.fpr[1] = float_at(rt, src + 4u);
            put(rt, dst + 4u, bits_of(ctx.fpr[1]));
        }
        src += 8u;
        dst += 8u;
    }
    G[2] = dst;
}
// 0x08C01EA4: copies (a1 - a0) bytes from a0 to a2, skipping a null destination; v0 = a2 + (a1 - a0).
void func_08C01EA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[6]; if (G[4] != G[5]) { G[2] = G[5] - G[4]; G[5] = G[6] + G[2]; G[6] = G[4]; do { G[6] += 1u; if (G[3] != 0u) { G[2] = load8(G[4]); store8(G[3], G[2]); } G[3] += 1u; G[4] = G[6]; } while (G[3] != G[5]); } G[2] = G[3]; }
// 0x08C01F80: copies (a1 - a0) bytes from a0 to a2, skipping a null destination; v0 = a2 + (a1 - a0).
void func_08C01F80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 src = G[4];
    const u32 end = G[5];
    u32 dst = G[6];
    if (src != end) {
        const u32 out_end = dst + (end - src);
        while (dst != out_end) {
            if (dst != 0u) {
                const u32 value = load8(src);
                store8(dst, value);
            }
            src += 1u;
            dst += 1u;
        }
    }
    G[2] = dst;
}
// 0x08C066F4: copies 8-byte float pairs from [a0, a1) to a2, moving the words through f0/f1; v0 = a2 + (a1 - a0).
void func_08C066F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = G[5];
    u32 src = G[4];
    u32 dst = G[6];
    while (src != end) {
        if (dst != 0u) {
            ctx.fpr[0] = float_at(rt, src);
            put(rt, dst, bits_of(ctx.fpr[0]));
            ctx.fpr[1] = float_at(rt, src + 4u);
            put(rt, dst + 4u, bits_of(ctx.fpr[1]));
        }
        src += 8u;
        dst += 8u;
    }
    G[2] = dst;
}
// 0x08C1A1E4: base construction with func_08B1E2D4, fixes the vtable at 0x08CD1D40, clears +0x14 and
// tail-calls func_08B1E1C0 with a0 = this.
void func_08C1A1E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 vtable = 0x08CD1D40u;
        G[16] = self;
        call_here(rt, ctx, 0x08B1E2D4u);
        G[2] = vtable;
        put(rt, self, vtable);
        G[4] = self;
        put(rt, self + 0x14u, 0u);
    }
    G[16] = saved_s0;
    jump(ctx, 0x08B1E1C0u);
}
// 0x08C1A254: base construction with func_08B1E2D4, fixes the vtable at 0x08CD1DA0, clears +0x14 and
// tail-calls func_08B1E1C0 with a0 = this.
void func_08C1A254(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 vtable = 0x08CD1DA0u;
        G[16] = self;
        call_here(rt, ctx, 0x08B1E2D4u);
        G[2] = vtable;
        put(rt, self, vtable);
        G[4] = self;
        put(rt, self + 0x14u, 0u);
    }
    G[16] = saved_s0;
    jump(ctx, 0x08B1E1C0u);
}
// 0x08C1A28C: base construction with func_08B1E2D4, fixes the vtable at 0x08CD1DB8, clears +0x14 and
// tail-calls func_08B1E1C0 with a0 = this.
void func_08C1A28C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 vtable = 0x08CD1DB8u;
        G[16] = self;
        call_here(rt, ctx, 0x08B1E2D4u);
        G[2] = vtable;
        put(rt, self, vtable);
        G[4] = self;
        put(rt, self + 0x14u, 0u);
    }
    G[16] = saved_s0;
    jump(ctx, 0x08B1E1C0u);
}
// 0x08C24A38: copies (a1 - a0) bytes from a0 to a2, skipping a null destination; v0 = a2 + (a1 - a0).
void func_08C24A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 src = G[4];
    const u32 end = G[5];
    u32 dst = G[6];
    if (src != end) {
        const u32 out_end = dst + (end - src);
        while (dst != out_end) {
            if (dst != 0u) {
                const u32 value = load8(src);
                store8(dst, value);
            }
            src += 1u;
            dst += 1u;
        }
    }
    G[2] = dst;
}
// 0x08C2B064: unsigned binary-tree lookup: walks the tree at a0+8 comparing the node key at +0x10 with [a1];
// v0 = the last node it moved left from, or 0 when the tree is empty.
void func_08C2B064(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 node = word(rt, G[4] + 8u);
    u32 result = G[4] + 4u;
    if (node != 0u) {
        const u32 key = word(rt, G[5]);
        for (;;) {
            if (word(rt, node + 0x10u) < key) {
                node = word(rt, node + 0xCu);
            } else {
                result = node;
                node = word(rt, node + 8u);
            }
            if (node == 0u) break;
        }
    }
    G[2] = result;
}
void func_08C2B09C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 node = word(rt, ctx.gpr[4] + 8u);
    u32 slot = ctx.gpr[4] + 4u;
    if (node != 0u) {
        const u32 probe = word(rt, ctx.gpr[5]);
        ctx.gpr[5] = probe;
        for (;;) {
            u32 next;
            if (probe < word(rt, node + 0x10u)) {
                next = word(rt, node + 8u);
                slot = node;
            } else {
                next = word(rt, node + 0xCu);
            }
            node = next;
            if (next == 0u) break;
        }
    }
    ctx.gpr[3] = 0u;
    ctx.gpr[4] = slot;
    ctx.gpr[2] = slot;
}
void func_08C39AF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[6] = 1u;
    const u32 answered = call_indirect(rt, ctx, word(rt, word(rt, ctx.gpr[4]) + 0x108u), {});
    const u32 value = answered == 1u ? signed_byte(rt, frame.at(0u)) : 0u;
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}
void func_08C39CD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[6] = 1u;
    const u32 answered = call_indirect(rt, ctx, word(rt, word(rt, ctx.gpr[4]) + 0x108u), {});
    const u32 value = answered == 1u ? byte_at(rt, frame.at(0u)) : 0u;
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}
// 0x08C2B09C: a lookup in the tree hanging at a0 + 8, comparing the unsigned key at a1's address with each node's
// +0x10 key: below it the walk goes left (remembering the node's own +4 slot), otherwise right; answers that slot.
// 0x08C39AF8: has a0's vtable entry +0x108 fill the stack slot at a1 (a2 = 1); answers that byte, sign-extended, when
// the entry answered 1, and 0 otherwise.
// 0x08C39CD8: the same call as 0x08C39AF8, but the byte it fills is read unsigned.
void func_08C3C4E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[7] = G[6]; G[6] = 8u; G[16] = G[4]; call_here(rt, ctx, 0x08B24954u); G[2] = 0x08CD6350u; put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C3CC64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[7] = G[6]; G[6] = 0x1000u; G[16] = G[4]; call_here(rt, ctx, 0x08B24954u); G[2] = 0x08CD6708u; put(rt, G[16], G[2]); } G[16] = s0; }
// 0x08C3EB40: copies the 8-byte elements of [a0, a1) to a2 (null skips the stores); answers the destination's end.
void func_08C3EB40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_word_elements(rt, ctx);
}
// 0x08C46744: scales the four floats at a1 by the float at a2's address into a0; f0 keeps the last factor read.
void func_08C46744(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 in = ctx.gpr[5];
    const float scale = float_at(rt, ctx.gpr[6]);
    ctx.fpr[1] = psp_mul(scale, float_at(rt, in));
    put_float(rt, out, ctx.fpr[1]);
    ctx.fpr[0] = psp_mul(scale, float_at(rt, in + 4u));
    put_float(rt, out + 4u, ctx.fpr[0]);
    ctx.fpr[1] = psp_mul(scale, float_at(rt, in + 8u));
    put_float(rt, out + 8u, ctx.fpr[1]);
    ctx.fpr[0] = float_at(rt, in + 0xCu);
    ctx.fpr[2] = psp_mul(scale, ctx.fpr[0]);
    put_float(rt, out + 0xCu, ctx.fpr[2]);
}
// 0x08C4B040: copies the 4-byte elements of [a0, a1) to a2, each as its two halves (second first); null skips the
// stores, and the answer is the destination's end.
void func_08C4B040(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_half_elements(rt, ctx);
}
// 0x08C4B23C: the same 4-byte copy as 0x08C4B040 (only the loop's equality test is spelled the other way round).
void func_08C4B23C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_half_elements(rt, ctx);
}
// 0x08C4F134: copies the 8-byte elements of [a0, a1) to a2; answers the destination's end.
void func_08C4F134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_word_elements(rt, ctx);
}
// 0x08C4F17C: the same 8-byte copy as 0x08C4F134.
void func_08C4F17C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_word_elements(rt, ctx);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_179
} // namespace gt::game

#define HOT179(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_179::name, gt::ReturnKind::kind)
HOT179(0x08818264u, func_08818264, Word);
HOT179(0x0881A774u, func_0881A774, Word);
HOT179(0x088221F4u, func_088221F4, Word);
HOT179(0x08824774u, func_08824774, Word);
HOT179(0x08829490u, func_08829490, Word);
HOT179(0x08854C74u, func_08854C74, Word);
HOT179(0x0885D210u, func_0885D210, Word);
HOT179(0x0886FA58u, func_0886FA58, Word);
HOT179(0x0886FDB0u, func_0886FDB0, Word);
HOT179(0x0887E4F0u, func_0887E4F0, Word);
HOT179(0x0887E750u, func_0887E750, Word);
HOT179(0x0887E880u, func_0887E880, Word);
HOT179(0x0887F37Cu, func_0887F37C, Word);
HOT179(0x0888B29Cu, func_0888B29C, Word);
HOT179(0x0888FE08u, func_0888FE08, Word);
HOT179(0x0888FE40u, func_0888FE40, Word);
// HOT179(0x088910E4u, func_088910E4, Word);  // no comparable synthetic case yet
HOT179(0x08891D28u, func_08891D28, Word);
HOT179(0x08893160u, func_08893160, Word);
HOT179(0x088936F8u, func_088936F8, Word);
HOT179(0x08894E8Cu, func_08894E8C, Word);
HOT179(0x088BCA5Cu, func_088BCA5C, Word);
HOT179(0x088C55C4u, func_088C55C4, Word);
HOT179(0x088D08E0u, func_088D08E0, Word);
HOT179(0x088D1DCCu, func_088D1DCC, Word);
HOT179(0x088D5FA4u, func_088D5FA4, Word);
HOT179(0x088DA3ECu, func_088DA3EC, Word);
HOT179(0x088DA6A8u, func_088DA6A8, Word);
HOT179(0x088DC180u, func_088DC180, Word);
// HOT179(0x088DC1B8u, func_088DC1B8, Word);  // no comparable synthetic case yet
HOT179(0x088E4EC0u, func_088E4EC0, Word);
HOT179(0x088E7228u, func_088E7228, Word);
HOT179(0x088E750Cu, func_088E750C, Word);
HOT179(0x088E7EDCu, func_088E7EDC, Word);
HOT179(0x088E82ACu, func_088E82AC, Word);
HOT179(0x088EF8C4u, func_088EF8C4, Word);
HOT179(0x088F1288u, func_088F1288, Word);
HOT179(0x088F40CCu, func_088F40CC, Word);
HOT179(0x088F5C54u, func_088F5C54, Word);
HOT179(0x088F8A20u, func_088F8A20, Word);
HOT179(0x088FDF98u, func_088FDF98, Word);
HOT179(0x0890599Cu, func_0890599C, Word);
HOT179(0x08906304u, func_08906304, Float);
HOT179(0x08915DB4u, func_08915DB4, Word);
HOT179(0x0891FF94u, func_0891FF94, Word);
// HOT179(0x08927A88u, func_08927A88, Word);  // no comparable synthetic case yet
HOT179(0x08929D98u, func_08929D98, Word);
HOT179(0x08931990u, func_08931990, Word);
HOT179(0x08931B20u, func_08931B20, Word);
HOT179(0x08938F18u, func_08938F18, Word);
HOT179(0x08938F50u, func_08938F50, Word);
HOT179(0x0893A104u, func_0893A104, Word);
HOT179(0x0893A13Cu, func_0893A13C, Word);
HOT179(0x0893A3A4u, func_0893A3A4, Word);
HOT179(0x0893A3DCu, func_0893A3DC, Word);
HOT179(0x08958AA0u, func_08958AA0, Float);
HOT179(0x08959F1Cu, func_08959F1C, Word);
HOT179(0x08966ED0u, func_08966ED0, Word);
HOT179(0x08966F08u, func_08966F08, Word);
HOT179(0x08966F40u, func_08966F40, Word);
HOT179(0x08966F78u, func_08966F78, Word);
HOT179(0x089671FCu, func_089671FC, Float);
HOT179(0x08967234u, func_08967234, Float);
HOT179(0x089775D8u, func_089775D8, Float);
HOT179(0x089893DCu, func_089893DC, Word);
HOT179(0x08989414u, func_08989414, Word);
HOT179(0x08A3533Cu, func_08A3533C, Word);
HOT179(0x0899166Cu, func_0899166C, Word);
HOT179(0x089A0120u, func_089A0120, Word);
HOT179(0x089CFC5Cu, func_089CFC5C, Float);
HOT179(0x089CFC94u, func_089CFC94, Float);
HOT179(0x089F9CA8u, func_089F9CA8, Word);
HOT179(0x08A12AE0u, func_08A12AE0, Word);
HOT179(0x08A1845Cu, func_08A1845C, Word);
HOT179(0x08A26D68u, func_08A26D68, Word);
HOT179(0x08A31880u, func_08A31880, Word);
HOT179(0x08A3420Cu, func_08A3420C, Word);
HOT179(0x08A37E90u, func_08A37E90, Word);
HOT179(0x08A380F0u, func_08A380F0, Word);
HOT179(0x08A4D764u, func_08A4D764, Word);
HOT179(0x08A50250u, func_08A50250, Word);
HOT179(0x08A5356Cu, func_08A5356C, Word);
HOT179(0x08A645ECu, func_08A645EC, Word);
HOT179(0x08A64840u, func_08A64840, Word);
HOT179(0x08A64898u, func_08A64898, Word);
HOT179(0x08A64B44u, func_08A64B44, Word);
HOT179(0x08A76B04u, func_08A76B04, Word);
HOT179(0x08AA1EACu, func_08AA1EAC, Word);
HOT179(0x08AAE250u, func_08AAE250, Word);
HOT179(0x08ABB7B8u, func_08ABB7B8, Word);
HOT179(0x08ABC958u, func_08ABC958, Word);
HOT179(0x08ABCA10u, func_08ABCA10, Word);
HOT179(0x08ABCBB4u, func_08ABCBB4, Word);
// HOT179(0x08AC1028u, func_08AC1028, Word);  // no comparable synthetic case yet
HOT179(0x08AC11E4u, func_08AC11E4, Word);
// HOT179(0x08AC4658u, func_08AC4658, Word);  // no comparable synthetic case yet
HOT179(0x08AC9208u, func_08AC9208, Word);
HOT179(0x08ACA378u, func_08ACA378, Word);
// HOT179(0x08AD22D4u, func_08AD22D4, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
HOT179(0x08AD430Cu, func_08AD430C, Word);
HOT179(0x08AD43C0u, func_08AD43C0, Word);
HOT179(0x08ADA968u, func_08ADA968, Word);
HOT179(0x08ADA9A0u, func_08ADA9A0, Word);
HOT179(0x08ADAA90u, func_08ADAA90, Word);
HOT179(0x08AE4144u, func_08AE4144, Word);
HOT179(0x08AEB970u, func_08AEB970, Word);
HOT179(0x08AF0978u, func_08AF0978, Word);
HOT179(0x08AF3270u, func_08AF3270, Float);
HOT179(0x08AFAC20u, func_08AFAC20, Word);
HOT179(0x08B0A0CCu, func_08B0A0CC, Word);
HOT179(0x08B0CBCCu, func_08B0CBCC, Word);
// HOT179(0x08B0DD50u, func_08B0DD50, Word);  // no comparable synthetic case yet
HOT179(0x08B0DE3Cu, func_08B0DE3C, Word);
HOT179(0x08B103ECu, func_08B103EC, Word);
HOT179(0x08B10598u, func_08B10598, Word);
HOT179(0x08B105D0u, func_08B105D0, Word);
// HOT179(0x08B1213Cu, func_08B1213C, DoubleWord);  // no comparable synthetic case yet
// HOT179(0x08B13358u, func_08B13358, Word);  // no comparable synthetic case yet
// HOT179(0x08B19FF4u, func_08B19FF4, Word);  // no comparable synthetic case yet
HOT179(0x08B218F0u, func_08B218F0, Word);
HOT179(0x08B22C04u, func_08B22C04, Word);
HOT179(0x08B2C2E0u, func_08B2C2E0, Word);
HOT179(0x08B2C4A4u, func_08B2C4A4, Word);
HOT179(0x08B2F17Cu, func_08B2F17C, Word);
HOT179(0x08B2F1B4u, func_08B2F1B4, Word);
HOT179(0x08B2FE44u, func_08B2FE44, Word);
HOT179(0x08B2FE7Cu, func_08B2FE7C, Word);
HOT179(0x08B31918u, func_08B31918, Word);
HOT179(0x08B32A98u, func_08B32A98, Word);
HOT179(0x08B40BA8u, func_08B40BA8, Word);
HOT179(0x08B40BE0u, func_08B40BE0, Word);
HOT179(0x08B4BE00u, func_08B4BE00, Word);
HOT179(0x08B4BF18u, func_08B4BF18, Word);
HOT179(0x08B4C030u, func_08B4C030, Word);
HOT179(0x08B62884u, func_08B62884, Word);
HOT179(0x08B92B58u, func_08B92B58, Word);
HOT179(0x08B92BC0u, func_08B92BC0, Word);
HOT179(0x08B93AB0u, func_08B93AB0, Word);
HOT179(0x08BABCBCu, func_08BABCBC, Word);
HOT179(0x08BABCF4u, func_08BABCF4, Word);
HOT179(0x08BBB848u, func_08BBB848, Word);
HOT179(0x08BDD8D8u, func_08BDD8D8, Word);
HOT179(0x08BDD910u, func_08BDD910, Word);
HOT179(0x08BDDA3Cu, func_08BDDA3C, Word);
HOT179(0x08BDDAA0u, func_08BDDAA0, Word);
HOT179(0x08BE9188u, func_08BE9188, Word);
HOT179(0x08BE953Cu, func_08BE953C, Word);
HOT179(0x08BE9574u, func_08BE9574, Word);
HOT179(0x08BF0DCCu, func_08BF0DCC, Word);
HOT179(0x08BF114Cu, func_08BF114C, Word);
HOT179(0x08C01EA4u, func_08C01EA4, Word);
HOT179(0x08C01F80u, func_08C01F80, Word);
HOT179(0x08C066F4u, func_08C066F4, Word);
HOT179(0x08C1A1E4u, func_08C1A1E4, Word);
HOT179(0x08C1A254u, func_08C1A254, Word);
HOT179(0x08C1A28Cu, func_08C1A28C, Word);
HOT179(0x08C24A38u, func_08C24A38, Word);
HOT179(0x08C2B064u, func_08C2B064, Word);
HOT179(0x08C2B09Cu, func_08C2B09C, Word);
HOT179(0x08C39AF8u, func_08C39AF8, Word);
HOT179(0x08C39CD8u, func_08C39CD8, Word);
HOT179(0x08C3C4E0u, func_08C3C4E0, Word);
HOT179(0x08C3CC64u, func_08C3CC64, Word);
HOT179(0x08C3EB40u, func_08C3EB40, Word);
HOT179(0x08C46744u, func_08C46744, Word);
HOT179(0x08C4B040u, func_08C4B040, Word);
HOT179(0x08C4B23Cu, func_08C4B23C, Word);
HOT179(0x08C4F134u, func_08C4F134, Word);
HOT179(0x08C4F17Cu, func_08C4F17C, Word);
