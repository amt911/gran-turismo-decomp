// Hot batch 193: twenty-eight-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_193 {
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
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A virtual returning four packed bytes: the result is bounced through the frame slot and reassembled (it comes back unchanged).
void bounce_packed_result(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable_offset, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 packed = call_indirect(rt, ctx, word(rt, word(rt, self) + vtable_offset), {self});
    put(rt, slot, packed);
    ctx.gpr[2] = rt.memory().load8(slot) | (rt.memory().load8(slot + 1u) << 8) | (rt.memory().load8(slot + 2u) << 16) | (rt.memory().load8(slot + 3u) << 24);
}
// `0x08B35F60(a2) < limit` selects the tail call target(a0-relative table slot, a2); v0 is that comparison.
bool length_fits(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 limit) {
    const bool fits = call(rt, ctx, 0x08B35F60u, {ctx.gpr[6]}) < limit;
    ctx.gpr[2] = fits ? 1u : 0u;
    return fits;
}
// Copy `count` objects (`step` = 0x20 apart) with 0x0896418C(dest, source) and also the word at +0x10; null slots skipped.
void construct_with_extra_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            call(rt, ctx, 0x0896418Cu, {dest, source});
            ctx.gpr[2] = word(rt, source + 0x10u);
            put(rt, dest + 0x10u, ctx.gpr[2]);
        }
        dest += 0x20u;
    } while (count != done);
}
// Skip the characters 0x08B38938(self) returns while they are blanks (space, tab, line breaks).
void skip_blanks(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    for (;;) {
        const u32 c = call(rt, ctx, 0x08B38938u, {self});
        if (c != 0xCu && c != 0x20u && c != 0xAu && c != 0xDu && c != 9u && c != 0xBu) break;
    }
}
// `read(a, b)` with the errno slot (0x08D774A8) cleared first; on -1 the slot's value (when set) is stored through `out`.
void call_with_errno(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const u32 out = ctx.gpr[4];
    put(rt, 0x08D774A8u, 0u);
    const u32 result = call(rt, ctx, target, arguments);
    if (result == 0xFFFFFFFFu) {
        const u32 error = word(rt, 0x08D774A8u);
        if (error != 0u) put(rt, out, error);
    }
    ctx.gpr[2] = result;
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

// 0x088184F0: sets the object's vtable to 0x08CBE1F0. When the object at +0x18 is set, calls its vtable[0] with that object and the
// word at +0x14, then clears +0x18 and +0x14. Then calls 0x08A780B0(self) and tail-calls 0x08A5BC54(self, 0x1C, 4).
void func_088184F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x14u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self, 0x08CBE1F0u);
        const u32 member = word(rt, link + 4u);
        if (member != 0u) {
            ctx.gpr[4] = member;
            ctx.gpr[5] = word(rt, self + 0x14u);
            call_here(rt, ctx, word(rt, word(rt, member)));
            put(rt, link + 4u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0x1Cu;
        ctx.gpr[6] = 0x4u;
    }
    jump(ctx, 0x08A5BC54u);
}
// 0x0881C378: same as 0x088184F0 with the vtable 0x08CBE450 (see there).
void func_0881C378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x14u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self, 0x08CBE450u);
        const u32 member = word(rt, link + 4u);
        if (member != 0u) {
            ctx.gpr[4] = member;
            ctx.gpr[5] = word(rt, self + 0x14u);
            call_here(rt, ctx, word(rt, word(rt, member)));
            put(rt, link + 4u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0x1Cu;
        ctx.gpr[6] = 0x4u;
    }
    jump(ctx, 0x08A5BC54u);
}
// 0x088390FC: same as 0x088184F0 with the vtable 0x08CBDAB8 (see there).
void func_088390FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBDAB8u; G[17] = G[4] + 0x14u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x14u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x1Cu; G[6] = 0x4u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5BC54u); }
// 0x08843B60: same as 0x088184F0 with the vtable 0x08CBD898 (see there).
void func_08843B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x14u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self, 0x08CBD898u);
        const u32 member = word(rt, link + 4u);
        if (member != 0u) {
            ctx.gpr[4] = member;
            ctx.gpr[5] = word(rt, self + 0x14u);
            call_here(rt, ctx, word(rt, word(rt, member)));
            put(rt, link + 4u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0x1Cu;
        ctx.gpr[6] = 0x4u;
    }
    jump(ctx, 0x08A5BC54u);
}
// 0x08858A54: same as 0x088184F0 with the vtable 0x08CBD128 (see there).
void func_08858A54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x14u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self, 0x08CBD128u);
        const u32 member = word(rt, link + 4u);
        if (member != 0u) {
            ctx.gpr[4] = member;
            ctx.gpr[5] = word(rt, self + 0x14u);
            call_here(rt, ctx, word(rt, word(rt, member)));
            put(rt, link + 4u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0x1Cu;
        ctx.gpr[6] = 0x4u;
    }
    jump(ctx, 0x08A5BC54u);
}
// 0x08A2D5A0: same as 0x088184F0 with the vtable 0x08CBE6A0 (see there).
void func_08A2D5A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x14u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self, 0x08CBE6A0u);
        const u32 member = word(rt, link + 4u);
        if (member != 0u) {
            ctx.gpr[4] = member;
            ctx.gpr[5] = word(rt, self + 0x14u);
            call_here(rt, ctx, word(rt, word(rt, member)));
            put(rt, link + 4u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0x1Cu;
        ctx.gpr[6] = 0x4u;
    }
    jump(ctx, 0x08A5BC54u);
}
// 0x08A31A18: same as 0x088184F0 with the vtable 0x08CD14C0 (see there).
void func_08A31A18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x14u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self, 0x08CD14C0u);
        const u32 member = word(rt, link + 4u);
        if (member != 0u) {
            ctx.gpr[4] = member;
            ctx.gpr[5] = word(rt, self + 0x14u);
            call_here(rt, ctx, word(rt, word(rt, member)));
            put(rt, link + 4u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0x1Cu;
        ctx.gpr[6] = 0x4u;
    }
    jump(ctx, 0x08A5BC54u);
}
// 0x08A37928: same as 0x088184F0 with the vtable 0x08CD17F0 (see there).
void func_08A37928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 link = self + 0x14u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self, 0x08CD17F0u);
        const u32 member = word(rt, link + 4u);
        if (member != 0u) {
            ctx.gpr[4] = member;
            ctx.gpr[5] = word(rt, self + 0x14u);
            call_here(rt, ctx, word(rt, word(rt, member)));
            put(rt, link + 4u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0x1Cu;
        ctx.gpr[6] = 0x4u;
    }
    jump(ctx, 0x08A5BC54u);
}
void func_08C58A20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    bounce_packed_result(rt, ctx, 0x24u, frame.at(0x0u));
}
void func_08C58A90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    bounce_packed_result(rt, ctx, 0x28u, frame.at(0x0u));
}
void func_08C58CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    bounce_packed_result(rt, ctx, 0x24u, frame.at(0x0u));
}
void func_08C58D28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    bounce_packed_result(rt, ctx, 0x28u, frame.at(0x0u));
}
// 0x08B11918: sets the vtable to 0x08CD7CA8 and calls 0x08B10F7C(self). Calls 0x08B28BE0(self + 0x64), then for +0x58, +0x4C and +0x40
// stores 0x08CD7C98 there and calls 0x08B1FD74 on that field. Tail-calls 0x08B28BE0(self + 0x14).
void func_08B11918(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 marker = 0x08CD7C98u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self, 0x08CD7CA8u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B10F7Cu);
        ctx.gpr[4] = self + 0x64u;
        call_here(rt, ctx, 0x08B28BE0u);
        for (const u32 field : {0x58u, 0x4Cu, 0x40u}) {
            put(rt, self + field, marker);
            ctx.gpr[4] = self + field;
            call_here(rt, ctx, 0x08B1FD74u);
        }
        ctx.gpr[4] = self + 0x14u;
    }
    jump(ctx, 0x08B28BE0u);
}
// 0x08B11988: same as 0x08B11918 (see there).
void func_08B11988(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 marker = 0x08CD7C98u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self, 0x08CD7CA8u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B10F7Cu);
        ctx.gpr[4] = self + 0x64u;
        call_here(rt, ctx, 0x08B28BE0u);
        for (const u32 field : {0x58u, 0x4Cu, 0x40u}) {
            put(rt, self + field, marker);
            ctx.gpr[4] = self + field;
            call_here(rt, ctx, 0x08B1FD74u);
        }
        ctx.gpr[4] = self + 0x14u;
    }
    jump(ctx, 0x08B28BE0u);
}
// 0x08B10CC4: calls 0x08B34888 on self + 0x14 and on a1 + 4, then 0x08B1FCD4(self + 0x58, a1 + 0x3C), clears the word at a1 + 0xA4,
// calls 0x08B34B24(a1 + 4). Tail-calls 0x08B34B24(self + 0x14).
void func_08B10CC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x14u; G[18] = G[5] + 4u; G[17] = G[4]; G[4] = G[19]; G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17] + 0x58u; G[5] = G[16] + 0x3Cu; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[18]; put(rt, G[16] + 0xA4u, 0u); call_here(rt, ctx, 0x08B34B24u); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B34B24u); }
// 0x08B11434: same as 0x08B10CC4 with self + 0x4C in place of self + 0x58 (see there).
void func_08B11434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x14u; G[18] = G[5] + 4u; G[17] = G[4]; G[4] = G[19]; G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17] + 0x4Cu; G[5] = G[16] + 0x3Cu; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[18]; put(rt, G[16] + 0xA4u, 0u); call_here(rt, ctx, 0x08B34B24u); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B34B24u); }
// 0x08B0D510: walks the list at 0x08D7734C (node: +0 next, +4 object). For each object calls its vtable[0x44]() and adds to the total
// the result r as (carry + the callee's v1) << 22 | (r + 0x3FF) >> 10, carry = 1 when r + 0x3FF wraps. Returns the total in v0.
void func_08B0D510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, 0x08D7734Cu); G[17] = 0u; while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x44u); call_here(rt, ctx, G[2]); G[4] = G[2] + 0x3FFu; G[6] = G[4] < G[2] ? 1u : 0u; G[5] = G[6] + G[3]; G[16] = word(rt, G[16]); G[2] = G[5] << 22; G[4] >>= 10; G[4] |= G[2]; G[17] += G[4]; } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08B0D790: same as 0x08B0D510 with vtable[0x40] in place of vtable[0x44] (see there).
void func_08B0D790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, 0x08D7734Cu); G[17] = 0u; while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x40u); call_here(rt, ctx, G[2]); G[4] = G[2] + 0x3FFu; G[6] = G[4] < G[2] ? 1u : 0u; G[5] = G[6] + G[3]; G[16] = word(rt, G[16]); G[2] = G[5] << 22; G[4] >>= 10; G[4] |= G[2]; G[17] += G[4]; } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AF2500: for each entry of the list in self (+4 first, +8 end; each entry holds an object) calls the object's vtable[0x10]() with
// a0 = the object, a1 = the original a1 and a2 = the original a2.
void func_08AF2500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}});
    u32 cursor = word(rt, self + 4u);
    const u32 end = word(rt, self + 8u);
    if (cursor != end) {
        do {
            const u32 object = word(rt, cursor);
            ctx.gpr[4] = object;
            ctx.gpr[5] = arg1;
            ctx.gpr[6] = arg2;
            call_here(rt, ctx, word(rt, word(rt, object) + 0x10u));
            cursor += 4u;
        } while (cursor != end);
    }
}
// 0x08AF25D0: same as 0x08AF2500 with vtable[0xC]() in place of vtable[0x10]() (see there).
void func_08AF25D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}});
    u32 cursor = word(rt, self + 4u);
    const u32 end = word(rt, self + 8u);
    if (cursor != end) {
        do {
            const u32 object = word(rt, cursor);
            ctx.gpr[4] = object;
            ctx.gpr[5] = arg1;
            ctx.gpr[6] = arg2;
            call_here(rt, ctx, word(rt, word(rt, object) + 0xCu));
            cursor += 4u;
        } while (cursor != end);
    }
}
// 0x08A8BB2C: the pair at self + 0x18 (lo, hi) becomes 0x08B71328(lo, hi, 0, 1.0) and is stored back. Then 0x08A8B098 fills a stack
// temporary from that pair; when a1 is not the temporary, 0x08A5BAD8(a1, temporary) runs, then 0x08A5B9EC(temporary).
void func_08A8BB2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}});
    ctx.gpr[4] = word(rt, self + 0x18u);
    ctx.gpr[5] = word(rt, self + 0x1Cu);
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0x3FF00000u;
    call_here(rt, ctx, 0x08B71328u);
    const u32 lo = ctx.gpr[2];
    const u32 hi = ctx.gpr[3];
    put(rt, self + 0x18u, lo);
    put(rt, self + 0x1Cu, hi);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[6] = lo;
    ctx.gpr[7] = hi;
    call_here(rt, ctx, 0x08A8B098u);
    ctx.gpr[4] = other;
    if (other != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A8BB9C: same as 0x08A8BB2C with 0x08B712B0 in place of 0x08B71328 (see there).
void func_08A8BB9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}});
    ctx.gpr[4] = word(rt, self + 0x18u);
    ctx.gpr[5] = word(rt, self + 0x1Cu);
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0x3FF00000u;
    call_here(rt, ctx, 0x08B712B0u);
    const u32 lo = ctx.gpr[2];
    const u32 hi = ctx.gpr[3];
    put(rt, self + 0x18u, lo);
    put(rt, self + 0x1Cu, hi);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[6] = lo;
    ctx.gpr[7] = hi;
    call_here(rt, ctx, 0x08A8B098u);
    ctx.gpr[4] = other;
    if (other != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A5A28C: the target is word(a1 + 0x1C); when that is 0 it is word(word(a1 + 0x18) + 0xC), and when word(a1 + 0x18) is 0 first
// 0x08A5BB7C reports 0x08CAFA9C. When the word at a2 holds an object, its vtable[0x34]() result is stored as a byte at the target.
void func_08A5A28C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[5] + 0x1Cu); G[17] = G[6]; G[16] = G[2]; if (G[2] == 0u) { G[16] = word(rt, G[5] + 0x18u); G[4] = 0x08CAFA9Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0xCu); } G[3] = word(rt, G[17]); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x34u); call_here(rt, ctx, G[2]); store8(G[16], G[2]); } } G[16] = s0; G[17] = s1; }
// 0x08AAC738: same as 0x08A5A28C with the constant 0x08CB32D4 and vtable[0x30]() in place of vtable[0x34]() (see there).
void func_08AAC738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[5] + 0x1Cu); G[17] = G[6]; G[16] = G[2]; if (G[2] == 0u) { G[16] = word(rt, G[5] + 0x18u); G[4] = 0x08CB32D4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0xCu); } G[3] = word(rt, G[17]); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x30u); call_here(rt, ctx, G[2]); store8(G[16], G[2]); } } G[16] = s0; G[17] = s1; }
// Tail call of the virtual at +0x144 of the object in a0+0x14 (the callee gets a0 = object, a1 = the caller's a0, a2 = its a1, a3 = its a2).
// A null slot first calls 0x08A5BB7C with a0 = 0x08CAF798. v0 is the object's vtable, t9 the target.
void func_08A565C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x20u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}});
const u32 self = ctx.gpr[4];
const u32 arg1 = ctx.gpr[5];
const u32 arg2 = ctx.gpr[6];
ctx.gpr[19] = arg2;
ctx.gpr[18] = arg1;
ctx.gpr[17] = self;
ctx.gpr[16] = word(rt, self + 0x14u);
ctx.gpr[4] = 0x08CAF798u;
if (ctx.gpr[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
const u32 object = ctx.gpr[16];
ctx.gpr[2] = word(rt, object);
const u32 target = word(rt, ctx.gpr[2] + 0x144u);
ctx.gpr[25] = target;
tail_call(ctx, target, {object, self, arg1, arg2});
}
// Tail call of the virtual at +0x134 of the object in a0+0x14 (the callee gets a0 = object, a1 = the caller's a0, a2 = its a1, a3 = its a2).
// A null slot first calls 0x08A5BB7C with a0 = 0x08CAF798. v0 is the object's vtable, t9 the target.
void func_08A5670C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x20u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}});
const u32 self = ctx.gpr[4];
const u32 arg1 = ctx.gpr[5];
const u32 arg2 = ctx.gpr[6];
ctx.gpr[19] = arg2;
ctx.gpr[18] = arg1;
ctx.gpr[17] = self;
ctx.gpr[16] = word(rt, self + 0x14u);
ctx.gpr[4] = 0x08CAF798u;
if (ctx.gpr[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
const u32 object = ctx.gpr[16];
ctx.gpr[2] = word(rt, object);
const u32 target = word(rt, ctx.gpr[2] + 0x134u);
ctx.gpr[25] = target;
tail_call(ctx, target, {object, self, arg1, arg2});
}
// Returns word(a0+0xA8) + 96*i + 0x40, where i = word(a0+0xA4). When byte a0+0x8C is set, i = (the virtual at +0x1C8 of the object,
// called with a0 = object) - word(a0+0xA4) - 1 instead. Leaves a0 = i << 5 and v1 = 96*i, as the asm does.
void func_08A04F44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
const u32 self = ctx.gpr[4];
ctx.gpr[16] = self;
ctx.gpr[17] = self + 0xA8u;
u32 index = 0u;
if (load8(self + 0x8Cu) != 0u) {
    const u32 vtable = word(rt, self);
    const u32 current = call_indirect(rt, ctx, word(rt, vtable + 0x1C8u), {self});
    index = current - word(rt, self + 0xA4u) - 1u;
} else {
    index = word(rt, self + 0xA4u);
}
const u32 table = word(rt, self + 0xA8u);
const u32 offset = index * 96u;
ctx.gpr[2] = table + offset + 0x40u;
ctx.gpr[3] = offset;
ctx.gpr[4] = index << 5;
}
// Returns word(a0+0xA8) + 96*i + 0x20, where i = word(a0+0xA4). When byte a0+0x8C is set, i = (the virtual at +0x1C8 of the object,
// called with a0 = object) - word(a0+0xA4) - 1 instead. Leaves a0 = i << 5 and v1 = 96*i, as the asm does.
void func_08A051A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
const u32 self = ctx.gpr[4];
const u32 table = self + 0xA8u;
ctx.gpr[16] = self;
ctx.gpr[17] = table;
u32 index;
if (load8(self + 0x8Cu) != 0u) {
    const u32 vtable = word(rt, self);
    call_here(rt, ctx, word(rt, vtable + 0x1C8u));
    index = ctx.gpr[2] - word(rt, self + 0xA4u) - 1u;
} else {
    index = word(rt, self + 0xA4u);
}
ctx.gpr[4] = index << 5;
ctx.gpr[3] = (index << 7) - (index << 5);
ctx.gpr[2] = word(rt, table) + ctx.gpr[3] + 0x20u;
}
// Returns word(a0+0xA8) + 48*i + 0x28, where i = word(a0+0xA4). When byte a0+0x8C is set, i = (the virtual at +0x1C8 of the object,
// called with a0 = object) - word(a0+0xA4) - 1 instead. Leaves a0 = i << 4 and v1 = 48*i, as the asm does.
void func_08974718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
const u32 self = ctx.gpr[4];
ctx.gpr[16] = self;
ctx.gpr[17] = self + 0xA8u;
u32 index = 0u;
if (load8(self + 0x8Cu) != 0u) {
    const u32 vtable = word(rt, self);
    const u32 current = call_indirect(rt, ctx, word(rt, vtable + 0x1C8u), {self});
    index = current - word(rt, self + 0xA4u) - 1u;
} else {
    index = word(rt, self + 0xA4u);
}
const u32 table = word(rt, self + 0xA8u);
const u32 offset = index * 48u;
ctx.gpr[2] = table + offset + 0x28u;
ctx.gpr[3] = offset;
ctx.gpr[4] = index << 4;
}
// Returns word(a0+0xA8) + 48*i + 0x20, where i = word(a0+0xA4). When byte a0+0x8C is set, i = (the virtual at +0x1C8 of the object,
// called with a0 = object) - word(a0+0xA4) - 1 instead. Leaves a0 = i << 4 and v1 = 48*i, as the asm does.
void func_089749A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
const u32 self = ctx.gpr[4];
const u32 table = self + 0xA8u;
ctx.gpr[16] = self;
ctx.gpr[17] = table;
u32 index;
if (load8(self + 0x8Cu) != 0u) {
    const u32 vtable = word(rt, self);
    call_here(rt, ctx, word(rt, vtable + 0x1C8u));
    index = ctx.gpr[2] - word(rt, self + 0xA4u) - 1u;
} else {
    index = word(rt, self + 0xA4u);
}
ctx.gpr[4] = index << 4;
ctx.gpr[3] = (index << 6) - (index << 4);
ctx.gpr[2] = word(rt, table) + ctx.gpr[3] + 0x20u;
}
// Returns the float at word(a0+0xA8) + 40*i + 0x24, where i = word(a0+0xA4). When byte a0+0x8C is set, i = (the virtual at +0x1C8 of the
// object, called with a0 = object) - word(a0+0xA4) - 1 instead. Leaves a0 = word(a0+0xA8), v1 = 32*i and v0 = a0 + 40*i, as the asm does.
void func_089A0B28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
const u32 self = ctx.gpr[4];
const u32 table = self + 0xA8u;
ctx.gpr[16] = self;
ctx.gpr[17] = table;
u32 index;
if (load8(self + 0x8Cu) != 0u) {
    const u32 vtable = word(rt, self);
    call_here(rt, ctx, word(rt, vtable + 0x1C8u));
    index = ctx.gpr[2] - word(rt, self + 0xA4u) - 1u;
} else {
    index = word(rt, self + 0xA4u);
}
const u32 base = word(rt, table);
ctx.gpr[4] = base;
ctx.gpr[3] = index << 5;
ctx.gpr[2] = (index << 3) + ctx.gpr[3] + base;
ctx.fpr[0] = float_at(rt, ctx.gpr[2] + 0x24u);
}
// Returns the float at word(a0+0xA8) + 40*i + 0x20, where i = word(a0+0xA4). When byte a0+0x8C is set, i = (the virtual at +0x1C8 of the
// object, called with a0 = object) - word(a0+0xA4) - 1 instead. Leaves a0 = word(a0+0xA8), v1 = 32*i and v0 = a0 + 40*i, as the asm does.
void func_089A0DB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
const u32 self = ctx.gpr[4];
ctx.gpr[16] = self;
ctx.gpr[17] = self + 0xA8u;
u32 index = 0u;
if (load8(self + 0x8Cu) != 0u) {
    const u32 vtable = word(rt, self);
    const u32 current = call_indirect(rt, ctx, word(rt, vtable + 0x1C8u), {self});
    index = current - word(rt, self + 0xA4u) - 1u;
} else {
    index = word(rt, self + 0xA4u);
}
const u32 table = word(rt, self + 0xA8u);
const u32 offset = index * 40u;
ctx.gpr[2] = table + offset;
ctx.gpr[3] = index * 32u;
ctx.gpr[4] = table;
ctx.fpr[0] = float_at(rt, table + offset + 0x20u);
}
// Loop: for i = 0, 1, ... while i < the virtual at +0x1C8 of the object (called with a0 = object, a1 = the caller's a1), calls
// 0x089FB570(word(a0+0xA8) + 64*i + 0x20, a1). Returns 0 in v0; a0 = object, v1 = 64*i of the last test, s1 = i after the last test.
void func_089F7BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
const u32 self = ctx.gpr[4];
const u32 arg1 = ctx.gpr[5];
ctx.gpr[16] = self;
ctx.gpr[18] = arg1;
ctx.gpr[17] = 0u;
for (;;) {
    const u32 index = ctx.gpr[17];
    ctx.gpr[4] = self;
    const u32 count = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x1C8u), {self, arg1});
    const u32 scaled = index << 6;
    const bool more = static_cast<s32>(index) < static_cast<s32>(count);
    ctx.gpr[2] = more ? 1u : 0u;
    ctx.gpr[3] = scaled;
    ctx.gpr[5] = arg1;
    ctx.gpr[17] = index + 1u;
    if (!more) break;
    ctx.gpr[4] = word(rt, self + 0xA8u) + scaled + 0x20u;
    call_here(rt, ctx, 0x089FB570u);
}
}
// Loop: for i = 0, 1, ... while i < the virtual at +0x1C8 of the object (called with a0 = object, a1 = the caller's a1), calls
// 0x089FB570(word(a0+0xA8) + 64*i + 0x30, a1). Returns 0 in v0; a0 = object, v1 = 64*i of the last test, s1 = i after the last test.
void func_089F7C44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
const u32 self = ctx.gpr[4];
const u32 arg1 = ctx.gpr[5];
ctx.gpr[16] = self;
ctx.gpr[18] = arg1;
ctx.gpr[17] = 0u;
for (;;) {
    const u32 index = ctx.gpr[17];
    ctx.gpr[4] = self;
    const u32 count = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x1C8u), {self, arg1});
    const u32 scaled = index << 6;
    const bool more = static_cast<s32>(index) < static_cast<s32>(count);
    ctx.gpr[2] = more ? 1u : 0u;
    ctx.gpr[3] = scaled;
    ctx.gpr[5] = arg1;
    ctx.gpr[17] = index + 1u;
    if (!more) break;
    ctx.gpr[4] = word(rt, self + 0xA8u) + scaled + 0x30u;
    call_here(rt, ctx, 0x089FB570u);
}
}
// Stores the halfword that the virtual at +0x38 of the object word(a2) returns (called with a0 = object) at `dest`, when the object is not null.
// dest = word(a1+0x1C); when that is null, dest = word(word(a1+0x18)+0xC), and a null word(a1+0x18) first calls 0x08A5BB7C with a0 = 0x08CAF6F4.
void func_08A55B48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
const u32 arg1 = ctx.gpr[5];
const u32 arg2 = ctx.gpr[6];
ctx.gpr[17] = arg2;
u32 dest = word(rt, arg1 + 0x1Cu);
ctx.gpr[2] = dest;
if (dest == 0u) {
    dest = word(rt, arg1 + 0x18u);
    ctx.gpr[4] = 0x08CAF6F4u;
    if (dest == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    dest = word(rt, dest + 0xCu);
}
ctx.gpr[16] = dest;
const u32 object = word(rt, arg2);
ctx.gpr[3] = object;
if (object != 0u) {
    const u32 vtable = word(rt, object);
    ctx.gpr[4] = object;
    ctx.gpr[3] = vtable;
    const u32 value = call_indirect(rt, ctx, word(rt, vtable + 0x38u), {object});
    store16(dest, value);
}
}
// Stores the halfword that the virtual at +0x48 of the object word(a2) returns (called with a0 = object) at `dest`, when the object is not null.
// dest = word(a1+0x1C); when that is null, dest = word(word(a1+0x18)+0xC), and a null word(a1+0x18) first calls 0x08A5BB7C with a0 = 0x08CB31E0.
void func_08AABDA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
const u32 arg1 = ctx.gpr[5];
const u32 arg2 = ctx.gpr[6];
ctx.gpr[17] = arg2;
u32 dest = word(rt, arg1 + 0x1Cu);
ctx.gpr[2] = dest;
if (dest == 0u) {
    dest = word(rt, arg1 + 0x18u);
    ctx.gpr[4] = 0x08CB31E0u;
    if (dest == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    dest = word(rt, dest + 0xCu);
}
ctx.gpr[16] = dest;
const u32 object = word(rt, arg2);
ctx.gpr[3] = object;
if (object != 0u) {
    const u32 vtable = word(rt, object);
    ctx.gpr[4] = object;
    ctx.gpr[3] = vtable;
    const u32 value = call_indirect(rt, ctx, word(rt, vtable + 0x48u), {object});
    store16(dest, value);
}
}
// Calls 0x08B1B420(word(a0)) and writes its 32-bit result as three outputs: the signed halfword of its low 16 bits at a1, the byte at bits
// 16-23 at a2 and the byte at bits 24-31 at a3 (each stored as a word, as the asm does). The result is bounced through the frame's slot at sp+0.
void func_0881799C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x30u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}});
const u32 out_half = ctx.gpr[5];
const u32 out_byte1 = ctx.gpr[6];
const u32 out_byte2 = ctx.gpr[7];
ctx.gpr[16] = out_half;
ctx.gpr[17] = out_byte1;
ctx.gpr[18] = out_byte2;
ctx.gpr[4] = word(rt, ctx.gpr[4]);
call_here(rt, ctx, 0x08B1B420u);
const u32 packed = ctx.gpr[2];
put(rt, frame.at(0x0u), packed);
ctx.gpr[2] = signed_half(rt, frame.at(0x0u));
ctx.gpr[3] = load8(frame.at(0x2u));
ctx.gpr[4] = load8(frame.at(0x3u));
put(rt, out_half, ctx.gpr[2]);
put(rt, out_byte1, ctx.gpr[3]);
put(rt, out_byte2, ctx.gpr[4]);
}
// Calls 0x08A76ACC (with the arguments as they came), then fills the object at a0: the vtable 0x08CBD348 at +0, a5 as a halfword at +0x22,
// a2 at +0x18, a3 at +0x1C and t0 as a halfword at +0x20. v0 is the vtable. Keeps a0 for the stores (the callee's a0 is not used).
void func_0884C664(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x20u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
const u32 self = ctx.gpr[4];
const u32 arg2 = ctx.gpr[6];
const u32 arg3 = ctx.gpr[7];
const u32 arg4 = ctx.gpr[8];
const u32 arg5 = ctx.gpr[9];
ctx.gpr[16] = self;
ctx.gpr[17] = arg5;
ctx.gpr[18] = arg2;
ctx.gpr[19] = arg3;
ctx.gpr[20] = arg4;
call_here(rt, ctx, 0x08A76ACCu);
ctx.gpr[2] = 0x08CBD348u;
store16(self + 0x22u, arg5);
put(rt, self, 0x08CBD348u);
put(rt, self + 0x18u, arg2);
put(rt, self + 0x1Cu, arg3);
store16(self + 0x20u, arg4);
}
// With a1 null: clears the byte at word(a0)+0x19 and returns word(a0) in v0. Otherwise copies the 0x80 bytes at a1 in groups of four words
// into word(word(a0)+0x88), then stores the two words at a1+0x80 as the destination's first two words, and sets the byte at word(a0)+0x19 to 1
// (v0 = 1). Leaves v1 = the word at a1+0x80.
void func_0885BEE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
const u32 object = ctx.gpr[4];
const u32 source = ctx.gpr[5];
if (source == 0u) {
    ctx.gpr[2] = word(rt, object);
    store8(ctx.gpr[2] + 0x19u, 0u);
    return;
}
const u32 header = word(rt, object);
const u32 end = source + 0x80u;
u32 from = source;
u32 to = word(rt, header + 0x88u);
do {
    const u32 w0 = word(rt, from);
    const u32 w1 = word(rt, from + 4u);
    const u32 w2 = word(rt, from + 8u);
    const u32 w3 = word(rt, from + 0xCu);
    put(rt, to, w0);
    from += 0x10u;
    to += 0x10u;
    put(rt, to - 0xCu, w1);
    put(rt, to - 8u, w2);
    put(rt, to - 4u, w3);
} while (from != end);
const u32 last_lo = word(rt, end);
const u32 last_hi = word(rt, end + 4u);
put(rt, to + 4u, last_hi);
ctx.gpr[2] = 1u;
ctx.gpr[3] = last_lo;
put(rt, to, last_lo);
ctx.gpr[4] = header;
store8(header + 0x19u, 1u);
}
// The record X = word(a0+0xC)+4. When f14 < f13: f0 = the float at X+0x18, then f14 at X+0x1C, f12 at X+0x10, f13 at X+0x14, the word at
// X+0x20 with its low two bits set, f0 at X+8 and 0 at X+0xC (f0 is returned). Otherwise: f12 at X+8, 0 at X+0xC, the word at X+0x20 with its
// low two bits cleared, and the words at X+8 and X+0xC copied to X+0x10/X+0x14 and X+0x18/X+0x1C. v0 = X in both.
void func_08871568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
const u32 record = word(rt, ctx.gpr[4] + 0xCu) + 4u;
ctx.gpr[2] = record;
u32 flags = word(rt, record + 0x20u);
if (ctx.fpr[14] < ctx.fpr[13]) {
    ctx.fpr[0] = float_at(rt, record + 0x18u);
    put_float(rt, record + 0x1Cu, ctx.fpr[14]);
    flags |= 3u;
    put_float(rt, record + 0x10u, ctx.fpr[12]);
    put_float(rt, record + 0x14u, ctx.fpr[13]);
    put(rt, record + 0x20u, flags);
    put_float(rt, record + 8u, ctx.fpr[0]);
    put(rt, record + 0xCu, 0u);
    ctx.gpr[3] = flags;
    return;
}
put_float(rt, record + 8u, ctx.fpr[12]);
flags = (flags >> 2) << 2;
put(rt, record + 0xCu, 0u);
const u32 low = word(rt, record + 8u);
const u32 high = word(rt, record + 0xCu);
put(rt, record + 0x20u, flags);
put(rt, record + 0x10u, low);
put(rt, record + 0x14u, high);
put(rt, record + 0x18u, low);
put(rt, record + 0x1Cu, high);
ctx.gpr[3] = flags;
ctx.gpr[4] = low;
ctx.gpr[5] = high;
}
// Walks the 0x14-byte records from 0x08C891F0 while their first word (a name) is non-null, calling 0x08B7B8C4(name, a1) for each.
// Returns the first record for which that call returns 0, or 0 when the walk ends first. s1 = the record, s0 = the next record's name slot.
void func_08875330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x10u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
const u32 arg1 = ctx.gpr[5];
ctx.gpr[18] = arg1;
u32 record = 0x08C891F0u;
u32 name = word(rt, record);
while (name != 0u) {
    ctx.gpr[17] = record;
    ctx.gpr[16] = record + 0x14u;
    ctx.gpr[4] = name;
    const u32 result = call(rt, ctx, 0x08B7B8C4u, {name, arg1});
    if (result == 0u) {
        ctx.gpr[2] = record;
        return;
    }
    record += 0x14u;
    name = word(rt, record);
}
ctx.gpr[17] = 0u;
ctx.gpr[2] = 0u;
}
// Calls 0x0886B2F4(word(a0)) and takes its result as an object. When that is not null: 0x0886A950(object, 0x08CA008C) and, when it returns
// nonzero, 0x0886AB7C(object, that a1). Then tail-calls 0x08879E14(a0, a1) with the arguments as they came. Keeps v0/v1/f0/a1 as the callees left them.
void func_08879FC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x0886B2F4u); G[5] = 0x08CA008Cu; G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A950u); G[4] = G[16]; if (G[2] != 0u) call_here(rt, ctx, 0x0886AB7Cu); } G[4] = G[17]; G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08879E14u); }
// Stores the vtable 0x08CC10C8 at a0, calls 0x0886AA0C(a0, 2); when the word at a0+0x74 is non-null, calls its virtual at +0 (the callee
// gets that object and the word at a0+0x70) and clears the words at a0+0x74 and a0+0x70; then tail-calls 0x08B64654(a0) after 0x0886A858(a0).
void func_0887E908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC10C8u; G[5] = 2u; G[17] = G[4] + 0x70u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0886AA0Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x0886A858u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// Stores float(a1+0x10), float(a1+0x14), float(a1+0x18) and float(a1+0x1C) at a0+0, +4, +8, +0xC; calls 0x08B4A7EC with a1 = a 4-word block at sp
// (floats a1+0x30, a1+0x34, a1+0x38 and a zero word); then stores -f0 (the callee's float result) at a0+0xC.
void func_088822CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x20u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
const u32 dest = ctx.gpr[4];
const u32 src = ctx.gpr[5];
ctx.gpr[2] = src;
ctx.gpr[16] = dest;
put_float(rt, dest, float_at(rt, src + 0x10u));
put_float(rt, dest + 4u, float_at(rt, src + 0x14u));
put(rt, frame.at(0xCu), 0u);
put_float(rt, dest + 8u, float_at(rt, src + 0x18u));
put_float(rt, dest + 0xCu, float_at(rt, src + 0x1Cu));
put_float(rt, frame.at(8u), float_at(rt, src + 0x38u));
put_float(rt, frame.at(0u), float_at(rt, src + 0x30u));
put_float(rt, frame.at(4u), float_at(rt, src + 0x34u));
ctx.gpr[5] = frame.at(0u);
call_here(rt, ctx, 0x08B4A7ECu);
ctx.fpr[0] = -ctx.fpr[0];
put_float(rt, dest + 0xCu, ctx.fpr[0]);
}
// Releases the block's pending child: the queued object at +0xA4 moves into the first word (the one at +0xA8 becomes the second
// word), and when +0xAD is set the first word's object goes through 0x08B35254. Then the header (+0x0, +0x4) and the flags at +0x10/+0x11
// are cleared. Returns with v0 = 0 when the first word is 0.
void func_08891650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = word(rt, self);
    if (ctx.gpr[2] == 0u) return;
    const u32 pending = word(rt, self + 0xA4u);
    ctx.gpr[3] = pending;
    if (pending != 0u) {
        const u32 queued = word(rt, self + 0xA8u);
        put(rt, self, pending);
        put(rt, self + 0xA4u, 0u);
        put(rt, self + 4u, queued);
        put(rt, self + 0xA8u, 0u);
    }
    ctx.gpr[2] = load8(self + 0xADu);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = word(rt, self);
        call_here(rt, ctx, 0x08B35254u);
        store8(self + 0xADu, 0u);
    }
    store8(self + 0x10u, 0u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    store8(self + 0x11u, 0u);
}
void func_08892F74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 text = ctx.gpr[6];
    bool fits;
    {
        GuestFrame frame(ctx, 0x10u);
        fits = length_fits(rt, ctx, 0x7Fu);
    }
    if (fits) tail_call(ctx, 0x08B7BB6Cu, {base + (index << 7u) + 0x230Cu, text});
}
void func_08892FE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 text = ctx.gpr[6];
    bool fits;
    {
        GuestFrame frame(ctx, 0x10u);
        fits = length_fits(rt, ctx, 7u);
    }
    if (fits) tail_call(ctx, 0x08B7BB6Cu, {base + (index << 3u) + 0x260Cu, text});
}
// Releases the two objects a block owns: the one at +0x38, then the one at +0x30, each through its virtual slot 1 (the slot is
// read from the object's vtable at +4) and each cleared first. The block's first word becomes 0x08CC20A8. Tail-calls 0x088F897C on the block.
void func_088983DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        const u32 self = ctx.gpr[4];
        ctx.gpr[2] = 0x08CC20A8u;
        put(rt, self, ctx.gpr[2]);
        const u32 first = word(rt, self + 0x38u);
        ctx.gpr[3] = first;
        ctx.gpr[4] = first;
        if (first != 0u) {
            ctx.gpr[2] = word(rt, first);
            ctx.gpr[3] = word(rt, ctx.gpr[2] + 4u);
            call_here(rt, ctx, ctx.gpr[3]);
        }
        const u32 second = word(rt, self + 0x30u);
        ctx.gpr[2] = second;
        put(rt, self + 0x38u, 0u);
        ctx.gpr[4] = second;
        if (second != 0u) {
            ctx.gpr[2] = word(rt, second);
            ctx.gpr[3] = word(rt, ctx.gpr[2] + 4u);
            call_here(rt, ctx, ctx.gpr[3]);
        }
        put(rt, self + 0x30u, 0u);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x088F897Cu);
}
// Converts the first argument with 0x0894D934(first, source, source), then calls the object's virtual slot 3 (+0xC) with the converted
// value and a frame buffer, then 0x0894D9A0(first, source, buffer); returns the slot's result.
void func_08898744(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[5] = G[6]; G[18] = G[4]; G[17] = G[6]; call_here(rt, ctx, 0x0894D934u); G[3] = word(rt, G[16]); G[5] = G[2]; G[4] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[6] = frame.at(0u); call_here(rt, ctx, G[2]); G[16] = G[2]; G[4] = G[18]; G[5] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x0894D9A0u); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08B4AC0C on the object at a0+8 (both pointer arguments are that object, the third a frame buffer holding f12 and f13), then
// eight more times on the entries of 0x44 bytes starting at a0+0x74, each with the same buffer.
void func_088AC66C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = G[4]; G[4] += 8u; G[5] = G[4]; G[6] = frame.at(0u); G[18] = 8u; G[17] = 0u; G[16] = G[2] + 0x74u; put_float(rt, frame.at(0u), ctx.fpr[12]); put_float(rt, frame.at(4u), ctx.fpr[13]); call_here(rt, ctx, 0x08B4AC0Cu); do { G[4] = G[16]; G[5] = G[16]; G[6] = frame.at(0u); G[17] += 1u; call_here(rt, ctx, 0x08B4AC0Cu); G[16] += 0x44u; } while (G[17] != G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Table lookup from a record: the record's first byte is a row (72 bytes per row, rows at a0+0xA4), its second byte the count
// (when 0, the row's word at +0x40 is the count), and the entry is (count - 1) * 8 into the row. A first byte of 0xFF returns
// a0+0x88 when the record's halfword is not 0x1FF, else a0+0x90. v0 is the entry (a0 too); v1 is the row (0xFF in the 0xFF case).
void func_088B66E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 key = load8(record);
    u32 result = 0u;
    if (key != 0xFFu) {
        const u32 row = self + 0xA4u + key * 72u;
        const u32 count_byte = load8(record + 1u);
        const u32 count = count_byte != 0u ? count_byte : word(rt, row + 0x40u);
        result = row + ((count - 1u) << 3);
        ctx.gpr[3] = row;
    } else {
        result = (load16(record) ^ 0x1FFu) != 0u ? self + 0x88u : self + 0x90u;
        ctx.gpr[3] = 0xFFu;
    }
    ctx.gpr[2] = result;
    ctx.gpr[4] = result;
}
// Calls 0x08B344E0 on the owner's +0xEC part, then the object's virtual slot 0x50 with -1. A non-null result gets the two
// arguments (a2, a3 of this call) stored at +0x28 / +0x2C. Tail-calls 0x08B3457C on the owner's +0xEC part.
void func_088E6A9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x10u); G[19] = G[7]; G[18] = G[6]; G[16] = G[4]; G[4] = word(rt, G[4]) + 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); if (G[2] != 0u) { put(rt, G[2] + 0x28u, G[18]); put(rt, G[2] + 0x2Cu, G[19]); } G[4] = word(rt, G[16]) + 0xECu; } G[16] = s0; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// Calls 0x08B344E0 on the owner's +0xEC part, then the object's virtual slot 0x50 with the second argument. When that returns a
// pointer, the result is its signed halfword at +0x1C, else 0. Then 0x08B3457C runs on the owner's +0xEC part and the value is returned.
void func_088E6F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = 0u; G[17] = G[4]; G[16] = G[5]; G[4] = word(rt, G[4]) + 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = G[16]; call_here(rt, ctx, G[2]); if (G[2] != 0u) G[18] = sext(load16(G[2] + 0x1Cu), 16u); G[4] = word(rt, G[17]) + 0xECu; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Clears a holder whose first word is set to 0x08CC3B48 and then to 0x08CBF518: 0x088F1C98 runs on the holder first. When the
// inner object at +0xC is set, its virtual slot 0 is called with the word at +8 as argument and both links are cleared (the
// inner pointer at +0xC and the word at +8). Tail-calls 0x08B64654 on the holder.
void func_088F1CC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC3B48u; G[17] = G[4] + 8u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x088F1C98u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); } put(rt, G[16] + 8u, 0u); G[2] = 0x08CBF518u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// Scales the 3-float vector at a0 to unit length: with d = |v| * (f12 * f14) + 1 (f14 is first scaled by f13), each component
// is divided by d when d is non-zero, and f0 = (its y component) - f14 is stored back as y and returned.
void func_088F6A74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 vec = ctx.gpr[4];
    const float y = float_at(rt, vec + 4u);
    const float x = float_at(rt, vec);
    const float z = float_at(rt, vec + 8u);
    const float xx = x * x;
    const float yy = y * y;
    const float zz = z * z;
    const float len_sq = xx + yy;
    const float len_sq_z = len_sq + zz;
    const float length = __builtin_sqrtf(len_sq_z);
    const float k12 = ctx.fpr[12] * ctx.fpr[14];
    const float scaled = k12 * length;
    const float d = scaled + 1.0f;
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[14] = ctx.fpr[14] * ctx.fpr[13];
    const float scale = ctx.fpr[14];
    float ny = y;
    if (d != 0.0f) {
        put_float(rt, vec + 8u, z / d);
        put_float(rt, vec, x / d);
        ny = y / d;
        put_float(rt, vec + 4u, ny);
    }
    const float result = ny - scale;
    put_float(rt, vec + 4u, result);
    ctx.fpr[0] = result;
    ctx.fpr[12] = d;
    ctx.fpr[14] = scale;
}
void func_08906160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 handle;
    {
        GuestFrame frame(ctx, 0x10u);
        for (const u32 offset : {4u, 8u, 0xCu, 0x10u, 0x14u, 0x18u}) call(rt, ctx, 0x0890610Cu, {word(rt, self + offset)});
        handle = word(rt, self + 0x84u);
        ctx.gpr[2] = handle;
    }
    if (handle != 0u) tail_call(ctx, 0x08AF7B0Cu, {handle, 0xFFFFFFFFu});
}
// Calls 0x08AF12A4 on the word at +4 of the object, then on the word at +8 when it is set (each with the second argument), and
// tail-calls 0x08AF12A4 on the word at +0xC when that is set (returns 0 otherwise).
void func_08909928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4] + 4u); call_here(rt, ctx, 0x08AF12A4u); G[2] = word(rt, G[16] + 8u); G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08AF12A4u); G[2] = word(rt, G[16] + 0xCu); G[5] = G[17]; G[4] = G[2]; tail = G[2] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08AF12A4u); }
// Two-argument guard: when a0 == 1 and a1 == 0xFFFF it calls 0x08BDABCC on the static block at 0x08CDD7E8 (with its +8 as the
// second pointer and 0 as the third argument), then tail-calls 0x08BDA64C with that block as the third argument. Otherwise it
// returns v0 = 1 (a0 differs) or 0xFFFF (a1 differs).
void func_0890B19C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        ctx.gpr[2] = 1u;
        if (ctx.gpr[4] == 1u) {
            const u32 block = 0x08CDD7E8u;
            const u32 second = block + 8u;
            ctx.gpr[2] = 0xFFFFu;
            if (ctx.gpr[5] == 0xFFFFu) {
                call_set(rt, ctx, 0x08BDABCCu, {block, second, 0u});
                ctx.gpr[4] = block;
                ctx.gpr[5] = second;
                ctx.gpr[6] = block;
                tail = true;
            }
        }
    }
    if (tail) jump(ctx, 0x08BDA64Cu);
}
// Calls 0x08911D88 with the caller's arguments. Then, when the word at a1 is set and the word at +4 of a2 is set, tail-calls the
// object's virtual slot 3 (+0xC) with the object, 0, 0 and that word as a3. Otherwise returns the call's v0 (0 when the a2 word is clear).
void func_08911ED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        const u32 slot = ctx.gpr[5];
        const u32 context = ctx.gpr[6];
        call_here(rt, ctx, 0x08911D88u);
        ctx.gpr[3] = word(rt, slot);
        ctx.gpr[4] = ctx.gpr[3];
        if (ctx.gpr[3] != 0u) {
            ctx.gpr[2] = word(rt, context + 4u);
            ctx.gpr[5] = 0u;
            ctx.gpr[7] = ctx.gpr[2];
            ctx.gpr[6] = 0u;
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[3] = word(rt, ctx.gpr[3]);
                ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
                target = ctx.gpr[2];
            }
        }
    }
    if (target != 0u) jump(ctx, target);
}
// Scans the table at a0+4 for the key in a1: the count is the table's word at +4 and each entry is 8 bytes from +0x10 with its key
// word at +0x14. On a match returns table + 0x10 + count * 8 + the entry's word at +0x10 + 2 (v1 = count * 8); otherwise 0 with a0 = -1.
void func_08938018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    const u32 table = word(rt, ctx.gpr[4] + 4u);
    const u32 count = word(rt, table + 4u);
    ctx.gpr[7] = table;
    ctx.gpr[3] = count;
    ctx.gpr[6] = 0u;
    if (static_cast<s32>(count) <= 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    for (u32 index = 0u; index < count; ++index) {
        const u32 entry = table + (index << 3);
        if (word(rt, entry + 0x14u) == key) {
            ctx.gpr[4] = word(rt, entry + 0x10u);
            ctx.gpr[3] = count << 3;
            ctx.gpr[2] = table + 0x10u + ctx.gpr[3] + ctx.gpr[4] + 2u;
            return;
        }
        ctx.gpr[4] = 0xFFFFFFFFu;
    }
    ctx.gpr[4] = 0xFFFFFFFFu;
    ctx.gpr[2] = 0u;
}
// Reserves a stack block sized from the record at a0+4 (its word at +0x18 plus 0x1E, rounded down to 16), calls 0x089393B4 on it
// with a0 and a1 as given, then 0x089396F8 with a0, the block and the caller's a2. The stack is restored afterwards.
void func_08939828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t fp = G[30]; { GuestFrame frame(ctx, 0x30u); G[30] = G[29]; G[18] = G[6]; G[17] = G[4]; G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[3] + 0x18u) + 0x1Eu; G[2] = G[2] >> 4 << 4; G[29] -= G[2]; G[6] = G[29]; call_here(rt, ctx, 0x089393B4u); G[4] = G[17]; G[5] = G[29]; G[6] = G[18]; call_here(rt, ctx, 0x089396F8u); G[29] = G[30]; } G[16] = s0; G[17] = s1; G[18] = s2; G[30] = fp; }
// Calls 0x08939F4C on the object, then for each index below the object's count at +8 sets the word that 0x0893A104(object, index)
// returns to -1. Tail-calls 0x08939F54 on the object.
void func_0893A2AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
        call_here(rt, ctx, 0x08939F4Cu);
        ctx.gpr[4] = self;
        ctx.gpr[2] = word(rt, self + 8u);
        if (static_cast<s32>(ctx.gpr[2]) > 0) {
            u32 index = 0u;
            ctx.gpr[5] = 0u;
            do {
                ctx.gpr[4] = self;
                call_here(rt, ctx, 0x0893A104u);
                put(rt, ctx.gpr[2], 0xFFFFFFFFu);
                ++index;
                ctx.gpr[2] = static_cast<s32>(index) < static_cast<s32>(word(rt, self + 8u)) ? 1u : 0u;
                ctx.gpr[5] = index;
            } while (ctx.gpr[2] != 0u);
        }
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08939F54u);
}
// Returns a value f0 in (-x, x] built from two calls: with x = f12 (its own copy kept in f20), the call 0x08947B98 gives f21, then the
// result is split by the comparison of f21 and f20 (0x08947B50 and 0x08947B44 finish it on the object). f0 = f20 at the end.
void func_08947C04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {52u, 0x10u}, {53u, 0x14u}});
    ctx.fpr[20] = ctx.fpr[12];
    call_here(rt, ctx, 0x08947B98u);
    ctx.fpr[21] = ctx.fpr[0];
    ctx.fpr[12] = -ctx.fpr[20];
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08947B50u);
    const bool lt = ctx.fpr[21] < ctx.fpr[20];
    ctx.fpr[0] = ctx.fpr[20] - ctx.fpr[21];
    ctx.fpr[12] = 0.0f;
    if (lt) {
        ctx.fpr[20] = ctx.fpr[20] - ctx.fpr[0];
    } else {
        ctx.fpr[12] = ctx.fpr[21] - ctx.fpr[20];
    }
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08947B44u);
    ctx.fpr[0] = ctx.fpr[20];
}
// Calls 0x0896A35C on the object with a zero a1/a2 and two frame buffers (a3, t0) that receive floats a and c; then the object's
// +0xBC = b * a (b the float at the vector argument), +0xC0 = d * c (d the vector's second float), and bit 0x100000 is set in +0xE0.
void func_0896B1F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}});
    call_set(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, frame.at(0u), frame.at(4u)});
    const float a = float_at(rt, frame.at(0u));
    const float b = float_at(rt, vector);
    const float c = float_at(rt, frame.at(4u));
    const float ba = b * a;
    put_float(rt, self + 0xBCu, ba);
    const float d = float_at(rt, vector + 4u);
    ctx.gpr[2] = 0x100000u;
    ctx.gpr[3] = word(rt, self + 0xE0u) | ctx.gpr[2];
    put(rt, self + 0xE0u, ctx.gpr[3]);
    const float dc = d * c;
    put_float(rt, self + 0xC0u, dc);
    ctx.fpr[0] = dc;
    ctx.fpr[1] = ba;
}
// Calls the object's virtual slot 0x114 (vtable word + 0x114) with the object. When it returns non-zero, calls 0x08A69654 on a frame
// block with the second argument, then 0x08A7BFD0 with the returned object, the object's +0x24 and the block, then 0x08A69D68 on the block.
void func_0899C2CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x114u); G[16] = G[5]; call_here(rt, ctx, G[2]); G[17] = G[2]; G[5] = G[16]; G[4] = frame.at(0u); if (G[2] != 0u) { call_here(rt, ctx, 0x08A69654u); G[4] = G[17]; G[5] = G[18] + 0x24u; G[6] = frame.at(0u); call_here(rt, ctx, 0x08A7BFD0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089AC0A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float sum_x = ctx.fpr[12] + ctx.fpr[14];
    const float sum_y = ctx.fpr[13] + ctx.fpr[15];
    GuestFrame frame(ctx, 0x30u);
    put_float(rt, frame.at(0x10u), ctx.fpr[12]);
    put_float(rt, frame.at(0x18u), sum_x);
    put_float(rt, frame.at(0x1Cu), sum_y);
    put_float(rt, frame.at(0u), ctx.fpr[12]);
    put_float(rt, frame.at(4u), ctx.fpr[13]);
    put_float(rt, frame.at(8u), sum_x);
    put_float(rt, frame.at(0xCu), ctx.fpr[13]);
    put_float(rt, frame.at(0x14u), sum_y);
    ctx.gpr[7] = frame.at(0u);
    ctx.gpr[6] = 4u;
    ctx.gpr[8] = 0u;
    ctx.gpr[9] = 0u;
    ctx.gpr[2] = 0x08C90000u;
    ctx.gpr[3] = word(rt, word(rt, self) + 0x10Cu);
    ctx.gpr[5] = word(rt, 0x08C8CC14u);
    call_here(rt, ctx, ctx.gpr[3]);
}
void func_089B4098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    call_here(rt, ctx, 0x08A02B98u);
    ctx.gpr[2] = 0x08CBB320u;
    put(rt, self, ctx.gpr[2]);
    ctx.gpr[3] = 0x08D74FD0u + 0xCu;
    ctx.gpr[2] = 0x08CBB578u;
    ctx.gpr[5] = 0x08CF6ED8u;
    put(rt, self + 0x38u, ctx.gpr[2]);
    ctx.gpr[4] = self + 0x11Cu;
    put(rt, self + 0x118u, ctx.gpr[3]);
    call_here(rt, ctx, 0x08A03794u);
    ctx.gpr[4] = self + 0x120u;
    call_here(rt, ctx, 0x08B487ACu);
    ctx.gpr[2] = word(rt, self + 0x60u) | 8u;
    put(rt, self + 0x60u, ctx.gpr[2]);
}
// 0x089B601C: when self+0x124 is set, runs 0x089AAC8C(arg), then 0x089B5E10(self). A non-null 0x089B5E10 result goes
// with the first result to 0x089A301C. Returns the 0x089B5E10 result (0 when self+0x124 is clear).
void func_089B601C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0u}, {17, 4u}, {18, 8u}});
        if (word(rt, self + 0x124u) != 0u) {
            ctx.gpr[4] = arg;
            call_here(rt, ctx, 0x089AAC8Cu);
            const u32 first = ctx.gpr[2];
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x089B5E10u);
            result = ctx.gpr[2];
            if (result != 0u) {
                ctx.gpr[4] = first;
                ctx.gpr[5] = result;
                call_here(rt, ctx, 0x089A301Cu);
            }
        }
    }
    ctx.gpr[2] = result;
}
// 0x089BF71C: runs 0x08B344E0(self+0x2B0), then calls the method at slot 0x78 of the object stored at self+0x264 with
// (object, arg). A missing object is reported through 0x08A5BB7C first. Tail-jumps to 0x08B3457C with self+0x2B0.
// Fills a 0x30-byte frame with the float arguments f12/f13 and their sums with f14/f15, then calls the vtable slot 0x10C of the word at
// 0x08C8CC14's object (a1 = that object, a2 = 4, a3 = the frame, t0 = t1 = 0). No value is returned by this function itself.
// Initialises an object: 0x08A02B98 first, then the vtable words 0x08CBB320 (+0), 0x08CBB578 (+0x38) and 0x08D74FDC (+0x118),
// 0x08A03794 on its +0x11C block with 0x08CF6ED8, 0x08B487AC on +0x120, and bit 8 is set in the word at +0x60 (returned).
void func_089BF71C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x2B0u; G[16] = G[4]; G[4] = G[17]; G[18] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = 0x08CA5EA4u; G[16] = word(rt, G[16] + 0x264u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x78u); G[5] = G[18]; call_here(rt, ctx, G[2]); G[4] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// 0x089E63F0: stores a2 in the frame, calls 0x08969188(slot, frame) and 0x089E6218(self, arg, slot), then
// 0x08A5B9EC(slot), where slot is sp+4. Sets self+0x1A4 to self+0x19C and self+0x1D8 to 2. Returns 2.
void func_089E63F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = frame.at(4u); G[18] = G[5]; G[5] = frame.at(0u); G[17] = G[4]; G[4] = G[16]; put(rt, frame.at(0u), G[6]); call_here(rt, ctx, 0x08969188u); G[4] = G[17]; G[5] = G[18]; G[6] = G[16]; call_here(rt, ctx, 0x089E6218u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[17] + 0x19Cu); G[2] = 2u; put(rt, G[17] + 0x1D8u, G[2]); put(rt, G[17] + 0x1A4u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089F9BFC: one-time setup. While the signed byte at 0x08CF5B18 is zero and 0x08B6441C(0x08CF5B18) returns
// nonzero, clears the block at 0x08CF5B20 and calls 0x08B64494(0x08CF5B18) and 0x08B77B1C(0x089F9D1C). Returns 0x08CF5B20.
void func_089F9BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 flag = 0x08CF5B18u;
    const u32 block = 0x08CF5B20u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0u}, {17, 4u}});
        ctx.gpr[4] = flag;
        if (sext(load8(flag), 8u) == 0u) {
            call_here(rt, ctx, 0x08B6441Cu);
            if (ctx.gpr[2] != 0u) {
                put(rt, block + 8u, 0u);
                put(rt, block + 4u, 0u);
                put(rt, block, 0u);
                ctx.gpr[4] = flag;
                call_here(rt, ctx, 0x08B64494u);
                ctx.gpr[4] = 0x089F9D1Cu;
                call_here(rt, ctx, 0x08B77B1Cu);
            }
        }
    }
    ctx.gpr[2] = block;
}
// 0x08A10268: sets the vtable (0x08CB9110) and the field at +0x38 (0x08CB92DC) of self, calls 0x08A5B930(*(self+0x74))
// when that is set, then 0x08A5B9EC on the four members at self+0x70, +0x6C, +0x68 and +0x64. Tail-jumps to 0x089BBAC8(self).
void func_08A10268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0u}});
        const u32 owner = word(rt, self + 0x74u);
        put(rt, self, 0x08CB9110u);
        put(rt, self + 0x38u, 0x08CB92DCu);
        if (owner != 0u) {
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08A5B930u);
        }
        ctx.gpr[4] = self + 0x70u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self + 0x6Cu;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self + 0x68u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self + 0x64u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x089BBAC8u);
}
// 0x08A15534 (leaf): walks the box list at self+0x3C..0x40 back to its last 16-byte entry. When that box has a positive
// x extent and then a positive y extent, copies it to a1 (four floats, when a1 is not the box itself) and returns 1; else 0.
void func_08A15534(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 dest = ctx.gpr[5];
    const u32 first = word(rt, self + 0x3Cu);
    const u32 last = word(rt, self + 0x40u);
    const u32 box = last - 0x10u;
    u32 found = 0u;
    float f0 = ctx.fpr[0];
    if (first != last) {
        const float x0 = float_at(rt, box);
        const float x1 = float_at(rt, box + 8u);
        f0 = x1 - x0;
        if (0.0f < f0) {
            const float y1 = float_at(rt, box + 0xCu);
            const float y0 = float_at(rt, box + 4u);
            f0 = y1 - y0;
            if (0.0f < f0) {
                found = 1u;
                if (box != dest) {
                    put_float(rt, dest + 0xCu, y1);
                    put_float(rt, dest, x0);
                    put_float(rt, dest + 4u, y0);
                    put_float(rt, dest + 8u, x1);
                }
            }
        }
    }
    ctx.fpr[0] = f0;
    ctx.gpr[2] = found;
}
// 0x08A202F0: 0x08AC32A4(a0..a3) gives an object; when it is non-null, 0x08AC3360(object, a3) gives a second value.
// Then 0x08A97A6C(sp, second) fills a local, which is copied back through 0x08A5BAD8 when a0 differs from the local's
// address, and 0x08A5B9EC(sp) runs last.
void func_08A202F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}});
        call_here(rt, ctx, 0x08AC32A4u);
        const u32 found = ctx.gpr[2];
        u32 second = 0u;
        ctx.gpr[5] = value;
        if (found != 0u) {
            ctx.gpr[4] = found;
            call_here(rt, ctx, 0x08AC3360u);
            second = ctx.gpr[2];
        }
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = second;
        call_here(rt, ctx, 0x08A97A6Cu);
        ctx.gpr[4] = self;
        if (self != frame.at(0u)) {
            ctx.gpr[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A25428: when a1 > 0, calls 0x08A6C410(sp, a2) for an owner pointer at sp+0. Without an owner it reports 0x08CAAFC4
// through 0x08A5BB7C. Then 0x08A6BFFC(owner), 0x08B497A0 and 0x08A5B9EC(sp) run, and 0x08B49414(0x08D6950C, result).
void func_08A25428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}});
        ctx.gpr[4] = frame.at(0u);
        if (static_cast<s32>(count) > 0) {
            ctx.gpr[5] = ctx.gpr[6];
            call_here(rt, ctx, 0x08A6C410u);
            u32 owner = word(rt, frame.at(0u));
            if (owner == 0u) {
                ctx.gpr[4] = 0x08CAAFC4u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08A6BFFCu);
            ctx.gpr[4] = ctx.gpr[2];
            call_here(rt, ctx, 0x08B497A0u);
            owner = ctx.gpr[2];
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
            ctx.gpr[4] = 0x08D6950Cu;
            ctx.gpr[5] = owner;
            call_here(rt, ctx, 0x08B49414u);
        }
    }
}
// 0x08A39B70: 0x08A39AF0(sp) yields an object at sp+0. Without one, reports 0x08CAD480 through 0x08A5BB7C. Then runs
// 0x08B344E0 on object+0x124, clears three words at object+0x14 (+0x4, +0x8, +0xC) and calls 0x08B3457C on object+0x124.
// Finishes with 0x08A5B9EC(sp).
void func_08A39B70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A39AF0u); G[4] = 0x08CAD480u; G[2] = word(rt, frame.at(0u)); G[17] = G[2] + 0x124u; G[16] = G[2] + 0x14u; if (G[2] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; put(rt, G[16] + 0xCu, 0u); put(rt, G[16] + 4u, 0u); put(rt, G[16] + 8u, 0u); call_here(rt, ctx, 0x08B3457Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// 0x08A57714: calls 0x08A76ACC with the four arguments as they came in, stores the vtable 0x08CB7730 at self, then
// 0x08A52A98(a1) on self+0x14 and 0x08A56010(a2) on self+0x18, and stores a3 at self+0x1C.
void func_08A57714(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0u}, {17, 4u}, {18, 8u}, {19, 0xCu}});
        call_here(rt, ctx, 0x08A76ACCu);
        put(rt, self, 0x08CB7730u);
        ctx.gpr[4] = self + 0x14u;
        ctx.gpr[5] = first;
        call_here(rt, ctx, 0x08A52A98u);
        ctx.gpr[4] = self + 0x18u;
        ctx.gpr[5] = second;
        call_here(rt, ctx, 0x08A56010u);
        put(rt, self + 0x1Cu, third);
    }
}
// 0x08A59DC4: finds the float slot for a1: a1+0x1C, else the object at a1+0x18 (reported through 0x08A5BB7C when null)
// plus 0xC. The object at *a2 (if any) gets its method at vtable slot 0x54 called, and the f0 result is stored in the slot.
// v0 is that object (0 when there is none).
void func_08A59DC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0u}, {17, 4u}});
        u32 slot = word(rt, holder + 0x1Cu);
        if (slot == 0u) {
            slot = word(rt, holder + 0x18u);
            ctx.gpr[4] = 0x08CAFA24u;
            if (slot == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            slot = word(rt, slot + 0xCu);
        }
        const u32 object = word(rt, out);
        ctx.gpr[2] = object;
        ctx.gpr[4] = object;
        if (object != 0u) {
            call_here(rt, ctx, word(rt, word(rt, object) + 0x54u));
            put_float(rt, slot, ctx.fpr[0]);
        }
    }
}
// 0x08A5A764: allocates 0x14 bytes with 0x08B62344 and builds an object there: vtable 0x08CD1F30, 0x08A76AA0 on the
// first member at +4, vtable 0x08CD22B8, 0x08A76AAC(+8, a1) and clears the byte at +0xC and the word at +0x10. Returns it.
void func_08A5A764(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 size_arg = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}});
        ctx.gpr[4] = 0x14u;
        call_here(rt, ctx, 0x08B62344u);
        const u32 object = ctx.gpr[2];
        put(rt, object, 0x08CD1F30u);
        ctx.gpr[4] = object + 4u;
        call_here(rt, ctx, 0x08A76AA0u);
        put(rt, object, 0x08CD22B8u);
        ctx.gpr[4] = object + 8u;
        ctx.gpr[5] = frame.at(0u);
        put(rt, frame.at(0u), size_arg);
        call_here(rt, ctx, 0x08A76AACu);
        store8(object + 0xCu, 0u);
        put(rt, object + 0x10u, 0u);
        ctx.gpr[2] = object;
    }
}
// 0x08A7677C: when the object at self+8 exists, a2 = 0x08B35F60(a1) and the method at its vtable slot 0x108 is the
// tail-call target, entered with (object, a1, a2). Without an object it returns with the registers unchanged.
void func_08A7677C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0u}, {17, 4u}, {18, 8u}});
        const u32 owner = word(rt, self + 8u);
        if (owner != 0u) {
            const u32 vtable = word(rt, owner);
            ctx.gpr[4] = arg;
            call_here(rt, ctx, 0x08B35F60u);
            ctx.gpr[6] = ctx.gpr[2];
            ctx.gpr[2] = word(rt, vtable + 0x108u);
            target = ctx.gpr[2];
            ctx.gpr[4] = owner;
            ctx.gpr[5] = arg;
        }
    }
    if (target != 0u) jump(ctx, target);
}
// 0x08A77BE4: returns 1. When a2 == 1, 0x08A76ABC(sp) yields an object at sp+0 (reported through 0x08A5BB7C when null),
// the method at its vtable slot 0xE8 is called with (object, a3), and 0x08A5B9EC(sp) runs last.
void func_08A77BE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 arg = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}});
        ctx.gpr[2] = 1u;
        ctx.gpr[4] = frame.at(0u);
        if (ctx.gpr[6] == 1u) {
            call_here(rt, ctx, 0x08A76ABCu);
            const u32 owner = word(rt, frame.at(0u));
            if (owner == 0u) {
                ctx.gpr[4] = 0x08CB0E38u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 vtable = word(rt, owner);
            ctx.gpr[4] = owner;
            ctx.gpr[5] = arg;
            call_here(rt, ctx, word(rt, vtable + 0xE8u));
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// 0x08A88F54: calls the method at vtable slot 0x120 of self with a1. Then 0x08B0C5C0(self+0x20, 0, a1, 0) and, when
// bit 0 of the word at self+0x18 is set, clears the words at self+0x13C and self+0x140.
void func_08A88F54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0u}, {17, 4u}, {18, 8u}});
        const u32 arg = ctx.gpr[5];
        call_here(rt, ctx, word(rt, word(rt, self) + 0x120u));
        ctx.gpr[4] = self + 0x20u;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = arg;
        ctx.gpr[7] = 0u;
        call_here(rt, ctx, 0x08B0C5C0u);
        if ((word(rt, self + 0x18u) & 1u) != 0u) {
            put(rt, self + 0x13Cu, 0u);
            put(rt, self + 0x140u, 0u);
        }
    }
}
// 0x08A8B098: 0x08A5BC20(0x20) gives a block; 0x08A8A888(block, a2, a3) gives a result (a1 is still 4), which is stored
// in a local and passed with self to 0x08A76AB4.
void func_08A8B098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
GuestFrame frame(ctx, 0x30u);
SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}});
const u32 self = ctx.gpr[4];
const u32 arg2 = ctx.gpr[6];
const u32 arg3 = ctx.gpr[7];
ctx.gpr[16] = self;
ctx.gpr[18] = arg2;
ctx.gpr[19] = arg3;
ctx.gpr[5] = 4u;
ctx.gpr[4] = 0x20u;
call_here(rt, ctx, 0x08A5BC20u);
const u32 block = ctx.gpr[2];
ctx.gpr[17] = block;
ctx.gpr[4] = block;
ctx.gpr[6] = arg2;
ctx.gpr[7] = arg3;
call_here(rt, ctx, 0x08A8A888u);
ctx.gpr[4] = self;
ctx.gpr[5] = frame.at(0u);
put(rt, frame.at(0u), block);
call_here(rt, ctx, 0x08A76AB4u);
}
// 0x08AAD510: 0x08AACE40(self, 0), 0x08B28DC4(self+0x84) and 0x08C345A8(self+0x68, word at self+0x70). When self is set
// and differs from self+0x68, 26 backwards steps of 4 bytes from self+0x64 each call 0x08A69D68.
void func_08AAD510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[17] = G[4]; call_here(rt, ctx, 0x08AACE40u); G[16] = G[17] + 0x68u; G[4] = G[17] + 0x84u; call_here(rt, ctx, 0x08B28DC4u); G[5] = word(rt, G[16] + 8u); G[4] = G[16]; call_here(rt, ctx, 0x08C345A8u); if (G[17] != 0u && G[17] != G[16]) { G[17] = 0x1Au; G[16] -= 4u; do { G[17] -= 1u; G[4] = G[16]; call_here(rt, ctx, 0x08A69D68u); G[16] -= 4u; } while (G[17] != 0u); } } G[16] = s0; G[17] = s1; }
void func_08ABAD70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {0x08CFFA2Cu});
    u32 created = 0u;
    if (word(rt, 0x08CFFA54u + 0x18u) != 0u) {
        created = call(rt, ctx, 0x08B2B7D8u, {0x08CFFA54u, 0u});
        if (created != 0u) call(rt, ctx, 0x08ABA848u, {created});
    }
    call(rt, ctx, 0x08B3457Cu, {0x08CFFA2Cu});
    ctx.gpr[2] = created;
}
// 0x08ABC318: walks the list headed at 0x08D7718C (node: next at +0, object at +4). For each object, calls its method at
// vtable slot 0x24 with (self, a1 & 0xFF) and stops at the first nonzero result, which is returned; 0 when none is.
void func_08ABC318(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5] & 0xFFu;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0u}, {17, 4u}, {18, 8u}});
        u32 node = word(rt, 0x08D7718Cu);
        while (node != 0u) {
            const u32 object = word(rt, node + 4u);
            ctx.gpr[4] = object;
            ctx.gpr[5] = self;
            ctx.gpr[6] = key;
            call_here(rt, ctx, word(rt, word(rt, object) + 0x24u));
            if (ctx.gpr[2] != 0u) {
                result = ctx.gpr[2];
                break;
            }
            node = word(rt, node);
        }
    }
    ctx.gpr[2] = result;
}
// 0x08ABFE9C: 0x08B344E0(self+0xC), then 0x08B1FBAC(self, a1). When that is nonzero, 0x08B1FA64(self, a1) and
// 0x08ABFDD0(self, a1) run. Tail-jumps to 0x08B3457C with self+0xC.
void func_08ABFE9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 block = self + 0xCu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0u}, {17, 4u}, {18, 8u}});
        ctx.gpr[4] = block;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = arg;
        call_here(rt, ctx, 0x08B1FBACu);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = arg;
            call_here(rt, ctx, 0x08B1FA64u);
            ctx.gpr[4] = self;
            ctx.gpr[5] = arg;
            call_here(rt, ctx, 0x08ABFDD0u);
        }
        ctx.gpr[4] = block;
    }
    jump(ctx, 0x08B3457Cu);
}
// 0x08AC38AC: 0x08B344E0(self+0x18C). When the byte at self+0x1B4 is set, 0x08AC381C(self) runs and the result of
// 0x08AC2DEC(self) is returned; otherwise the result is -1. Then 0x08B3457C(self+0x18C) runs and v0 is that result.
void func_08AC38AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x18Cu; G[16] = G[4]; G[4] = G[17]; G[18] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[2] = load8(G[16] + 0x1B4u); if (G[2] != 0u) { call_here(rt, ctx, 0x08AC381Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AC2DECu); G[18] = G[2]; } G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Shared by 0x08ACE96C and 0x08ACEA1C: sets the flag byte at +flag_offset of `self`, calls 0x08B2E314(3, arg1, table)
// and 0x08B2E134 on its result, then 0x08B1B92C(record, 0, ...) with the record { 0, flags, table, self } in the frame;
// its result goes to +result_offset of `self`. The frame is the caller's (its ra and sp are the caller's).
static void setup_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 self, u32 flags, u32 arg1,
                         u32 table, u32 flag_offset, u32 result_offset) {
    store8(self + flag_offset, 1u);
    put(rt, frame.at(4u), flags);
    put(rt, frame.at(0xCu), self);
    put(rt, frame.at(8u), table);
    put(rt, frame.at(0u), 0u);
    G[2] = table;
    G[3] = flags;
    G[4] = 3u;
    G[5] = arg1;
    call_here(rt, ctx, 0x08B2E314u);
    G[4] = G[2];
    call_here(rt, ctx, 0x08B2E134u);
    G[6] = G[2];
    G[4] = frame.at(8u);
    G[5] = frame.at(0u);
    G[7] = 0u;
    call_here(rt, ctx, 0x08B1B92Cu);
    put(rt, self + result_offset, G[2]);
}
// Object at a0 (this): calls 0x08B34888(this + 8); when the float at +0x560 is 0.0 clears the byte at +0x566. Takes the
// pointer at +0x56C and clears it, calls 0x08B34B24(this + 8) and, when that pointer was set, 0x08AC69C0(pointer). Clears +0x5A4.
void func_08AC77B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 8u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); ctx.fpr[0] = 0.0f; ctx.fpr[1] = float_at(rt, G[17] + 0x560u); G[4] = G[16]; if (ctx.fpr[1] == ctx.fpr[0]) store8(G[17] + 0x566u, 0u); G[16] = word(rt, G[17] + 0x56Cu); put(rt, G[17] + 0x56Cu, 0u); call_here(rt, ctx, 0x08B34B24u); G[4] = G[16]; if (G[16] != 0u) call_here(rt, ctx, 0x08AC69C0u); put(rt, G[17] + 0x5A4u, 0u); } G[16] = s0; G[17] = s1; }
// Object a1: sets its flag byte +0xE8 and, through setup_record (flags 0x800, table 0x08ACD7E8, arg -2), stores the
// result at +0xE4.
void func_08ACE96C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[3] = 0x800u; G[4] = 3u; G[16] = G[5]; store8(G[5] + 0xE8u, G[2]); G[5] = 0xFFFFFFFEu; G[2] = 0x08ACD7E8u; put(rt, frame.at(4u), G[3]); put(rt, frame.at(0xCu), G[16]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08B2E314u); G[4] = G[2]; call_here(rt, ctx, 0x08B2E134u); G[6] = G[2]; G[4] = frame.at(8u); G[5] = frame.at(0u); G[7] = 0u; call_here(rt, ctx, 0x08B1B92Cu); put(rt, G[16] + 0xE4u, G[2]); } G[16] = s0; }
// Object a1: sets its flag byte +0xD4 and, through setup_record (flags 0x2800, table 0x08ACDBF4, arg 0), stores the
// result at +0xD0.
void func_08ACEA1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    {
        GuestFrame frame(ctx, 0x20u);
        G[16] = G[5];
        setup_record(rt, ctx, frame, G[16], 0x2800u, 0u, 0x08ACDBF4u, 0xD4u, 0xD0u);
    }
    G[16] = s0;
}
// Calls 0x08AD39E4(a0, a2 as index): when it returns a table, the index is non-negative and below the table's count
// (+0x10), tail-calls 0x08AD393C(a0, entry +0x14); otherwise returns 0.
void func_08AD3A8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        G[17] = G[4];
        G[16] = G[6];
        call_here(rt, ctx, 0x08AD39E4u);
        const u32 table = G[2];
        if (table != 0u && static_cast<s32>(G[16]) >= 0) {
            const u32 slot = (G[16] << 2) + table;
            const bool in_range = G[16] < word(rt, table + 0x10u);
            G[2] = in_range ? 1u : 0u;
            G[4] = G[17];
            if (in_range) {
                G[5] = word(rt, slot + 0x14u);
                tail = true;
            }
        }
        if (!tail) G[2] = 0u;
    }
    G[16] = s0;
    G[17] = s1;
    if (tail) jump(ctx, 0x08AD393Cu);
}
// Record a0 (pointer at +0, counter at +4): when the pointer and the out-slot a1 are both set, stores pointer + counter
// through a1 and calls 0x08B36018 with it; then adds a2 to the counter.
void func_08AD8F88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 out = G[5];
        const u32 record = G[4];
        G[16] = record;
        G[17] = G[6];
        const u32 base = word(rt, record);
        G[4] = base;
        G[5] = 0u;
        G[7] = out;
        if (base != 0u && out != 0u) {
            G[2] = base + word(rt, record + 4u);
            put(rt, out, G[2]);
            G[4] = G[2];
            call_here(rt, ctx, 0x08B36018u);
        }
        G[2] = word(rt, record + 4u) + G[17];
        put(rt, record + 4u, G[2]);
    }
    G[16] = s0;
    G[17] = s1;
}
// Index a0: below 0x20 stores a1 at 0x08D40674 + 4 * a0 + 0x234. Otherwise, when the flag word at 0x08CDFB3C is odd,
// calls 0x08AD83B8(word at 0x08CDFB40, 0x08C90FE4, 0x2C9, 0x08C9101C).
void func_08ADEA5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    G[3] = 0x08D40674u;
    G[2] = G[4] << 2;
    G[8] = G[4];
    G[4] = G[4] < 0x20u ? 1u : 0u;
    G[2] += G[3];
    if (G[4] != 0u) {
        put(rt, G[2] + 0x234u, G[5]);
        return;
    }
    G[2] = 0x08CE0000u;
    G[3] = word(rt, 0x08CDFB3Cu) % 2u;
    G[7] = 0x08C9101Cu;
    G[5] = 0x08C90FE4u;
    G[6] = 0x2C9u;
    if (G[3] != 0u) {
        G[4] = word(rt, 0x08CDFB40u);
        call_here(rt, ctx, 0x08AD83B8u);
    }
}
// Calls 0x08AE2C98(a0, 0x08C91518) for the code at *a1; for a code below 0x16 calls the handler at table 0x08CDFCA0 +
// 4 * code with (result, a1).
void func_08AE3BE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        G[17] = G[5];
        G[5] = 0x08C91518u;
        G[16] = word(rt, G[17]);
        call_here(rt, ctx, 0x08AE2C98u);
        G[3] = G[16] < 0x16u ? 1u : 0u;
        if (G[2] != 0u) {
            G[4] = G[2];
            G[6] = G[16] << 2;
            G[5] = G[17];
            G[2] = G[6] + 0x08CDFCA0u;
            if (G[3] != 0u) {
                G[2] = word(rt, G[2]);
                call_here(rt, ctx, G[2]);
            }
        }
    }
    G[16] = s0;
    G[17] = s1;
}
// Object a0: calls 0x08B52CDC(this + 0x2C, word(+4), word(+8)) and then 0x08B52D50(this + 0x2C, a2, a3 & 0xFF, a4 = the
// caller's a2, 0); returns whether the second call returned non-zero.
void func_08AFAAAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        G[19] = G[6];
        G[18] = G[5] % 0x100u;
        G[17] = G[7];
        G[16] = G[4] + 0x2Cu;
        G[6] = word(rt, G[4] + 8u);
        G[5] = word(rt, G[4] + 4u);
        G[4] = G[16];
        call_here(rt, ctx, 0x08B52CDCu);
        G[4] = G[16];
        G[6] = G[17];
        G[7] = G[18];
        G[8] = G[19];
        G[5] = 0u;
        call_here(rt, ctx, 0x08B52D50u);
        G[2] = G[2] != 0u ? 1u : 0u;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
// Frame of 0x110 bytes: 0x08B0E0CC(buffer); 0x08B0EA48(buffer, a0) gives an object. When it is non-null: +0x7C := 6,
// 0x08B0DE3C(object), and 0x08B0EA58(object) with the status from +0xA8. Then 0x08B0DDF0(buffer); returns the status.
void func_08B0F1F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x110u);
        G[16] = G[4];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08B0E0CCu);
        G[4] = frame.at(0u);
        G[5] = G[16];
        call_here(rt, ctx, 0x08B0EA48u);
        G[16] = G[2];
        G[4] = G[2];
        G[17] = 0x15u;
        if (G[2] != 0u) {
            G[2] = 6u;
            put(rt, G[16] + 0x7Cu, G[2]);
            call_here(rt, ctx, 0x08B0DE3Cu);
            G[4] = G[16];
            G[17] = word(rt, G[16] + 0xA8u);
            call_here(rt, ctx, 0x08B0EA58u);
        }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08B0DDF0u);
        G[2] = G[17];
    }
    G[16] = s0;
    G[17] = s1;
}
// Object a1: when word(+0xC) is set, stores 2 at +4 and returns -1. Otherwise calls 0x08C7A818(word(+0x10), word(a2 + 4),
// word(a1)); a negative result goes through 0x08B1830C and is stored at +4. Returns the call's result (-1 on the first branch).
void func_08B15020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        G[17] = 0xFFFFFFFFu;
        G[16] = G[5];
        G[2] = word(rt, G[5] + 0xCu);
        G[5] = G[6];
        if (G[2] != 0u) {
            G[2] = 2u;
            put(rt, G[16] + 4u, G[2]);
        } else {
            G[4] = word(rt, G[16] + 0x10u);
            G[6] = word(rt, G[6] + 4u);
            G[5] = word(rt, G[5]);
            call_here(rt, ctx, 0x08C7A818u);
            G[17] = G[2];
            G[4] = G[2];
            if (static_cast<s32>(G[2]) < 0) {
                call_here(rt, ctx, 0x08B1830Cu);
                put(rt, G[16] + 4u, G[2]);
            }
        }
        G[2] = G[17];
    }
    G[16] = s0;
    G[17] = s1;
}
// Leaf: maps a status code (compared as signed) to a class: 4 for 0x80020321; 0xA for 0x80020323..0x80020324, 0x80020193 and
// 0x80020320; 2 for 0x80020325; 0x15 otherwise. Result in v0 and v1; a1 is left as 0x80020000.
void func_08B1830C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const s32 code = static_cast<s32>(G[4]);
    u32 result = 0x15u;
    if (code == static_cast<s32>(0x80020321u)) {
        result = 4u;
    } else if (code > static_cast<s32>(0x80020321u)) {
        if (code < static_cast<s32>(0x80020323u)) result = 0x15u;
        else if (code <= static_cast<s32>(0x80020324u)) result = 0xAu;
        else result = code == static_cast<s32>(0x80020325u) ? 2u : 0x15u;
    } else if (G[4] == 0x80020193u || G[4] == 0x80020320u) {
        result = 0xAu;
    }
    G[5] = 0x80020000u;
    G[2] = result;
    G[3] = result;
}
// Destination a0 (two words and a flag byte), source a1 (pointer at +0, its +4 word passed on). When the source pointer
// and a2 are set: 0x08B194E0 fills a temporary from them, 0x08B18A58 and 0x08B18A98 finish it. Otherwise the destination is
// zeroed. Returns the destination.
void func_08B195EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 source = G[5];
        G[2] = source;
        G[16] = G[4];
        G[5] = word(rt, source);
        G[8] = G[7];
        bool ok = false;
        if (G[5] != 0u) {
            G[7] = G[6];
            G[4] = frame.at(0u);
            ok = G[6] != 0u;
        }
        if (ok) {
            G[6] = word(rt, source + 4u);
            call_here(rt, ctx, 0x08B194E0u);
            G[4] = G[16];
            G[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B18A58u);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08B18A98u);
        } else {
            put(rt, G[16], 0u);
            put(rt, G[16] + 4u, 0u);
            store8(G[16] + 8u, 0u);
        }
        G[2] = G[16];
    }
    G[16] = s0;
}
// Walks the list headed at 0x08D773F4 (next at +0, item at +4) and calls each item's vtable slot 0x10 with a0 = this and
// a1 = a0 of this function; returns the first item whose call is non-zero, or 0.
void func_08B2B118(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        G[17] = word(rt, 0x08D773F4u);
        G[18] = G[4];
        bool hit = false;
        if (G[17] != 0u) {
            G[16] = word(rt, G[17] + 4u);
            for (;;) {
                G[5] = G[18];
                G[3] = word(rt, G[16]);
                G[2] = word(rt, G[3] + 0x10u);
                G[4] = G[16];
                call_here(rt, ctx, G[2]);
                if (G[2] != 0u) {
                    hit = true;
                    break;
                }
                G[17] = word(rt, G[17]);
                if (G[17] == 0u) break;
                G[16] = word(rt, G[17] + 4u);
            }
        }
        if (!hit) G[16] = 0u;
        G[2] = G[16];
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Walks the list headed at 0x08D773F4 (next at +0, item at +4) and calls each item's vtable slot 0x14 with a0 = the item,
// a1 = this, a2 = a1 of this function; returns the first non-zero result, or 0.
void func_08B2B37C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        G[18] = G[4];
        G[16] = word(rt, 0x08D773F4u);
        G[17] = G[5];
        bool hit = false;
        if (G[16] != 0u) {
            G[4] = word(rt, G[16] + 4u);
            for (;;) {
                G[5] = G[18];
                G[3] = word(rt, G[4]);
                G[2] = word(rt, G[3] + 0x14u);
                G[6] = G[17];
                call_here(rt, ctx, G[2]);
                if (G[2] != 0u) {
                    hit = true;
                    break;
                }
                G[16] = word(rt, G[16]);
                if (G[16] == 0u) break;
                G[4] = word(rt, G[16] + 4u);
            }
        }
        if (!hit) G[2] = 0u;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Leaf: binary search over the 12-byte entries at 0x08D68DC0 (count word at 0x08D68D88) for a0 against each entry's
// words +4 and +8. Returns the entry index when the +8 test hits, otherwise ~lo (-1 when the table is empty).
void func_08B2E13C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = G[4];
    const u32 table = 0x08D68DC0u;
    u32 hi = word(rt, 0x08D68D88u);
    u32 lo = 0u;
    G[5] = 0xFFFFFFFFu;
    if (static_cast<s32>(hi) <= 0) {
        G[2] = G[5];
        return;
    }
    u32 sum = hi + lo;
    for (;;) {
        const u32 mid = static_cast<u32>(static_cast<s32>(sum) >> 1);
        G[5] = mid;
        const u32 entry = table + mid * 12u;
        if (key < word(rt, entry + 4u)) {
            hi = mid;
        } else {
            lo = mid + 1u;
            if (key < word(rt, entry + 8u)) {
                G[2] = mid;
                return;
            }
        }
        if (static_cast<s32>(lo) >= static_cast<s32>(hi)) break;
        sum = hi + lo;
    }
    G[5] = ~lo;
    G[2] = G[5];
}
// Arguments (1, 0xFFFF): calls 0x08B2EE10 three times with the strings 0x08D69124, 0x08D69110 and 0x08D690FC (slots 0x100,
// 0x101, 0x102); the last call is a tail call. Any other argument returns.
void func_08B2ECF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        G[2] = 1u;
        G[3] = G[5];
        if (G[4] != G[2]) return;
        G[2] = 0xFFFFu;
        G[5] = 2u;
        G[6] = 0x100u;
        G[4] = 0x08D69124u;
        if (G[3] != G[2]) return;
        call_here(rt, ctx, 0x08B2EE10u);
        G[4] = 0x08D69110u;
        G[5] = 2u;
        G[6] = 0x101u;
        call_here(rt, ctx, 0x08B2EE10u);
        G[4] = 0x08D690FCu;
        G[5] = 2u;
        G[6] = 0x102u;
    }
    jump(ctx, 0x08B2EE10u);
}
void func_08B38A14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    skip_blanks(rt, ctx);
}
// Object a0: calls its vtable slot 0x74 with (0x08B41AD0, this), slot 0x78 with (0x08B447B0, this), then tail-jumps
// through slot 0x6C with (0x08B45EB8, this). The object is the one at +0xB0 of this.
void func_08B40080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0x08B41AD0u; G[16] = G[4]; G[4] = word(rt, G[4] + 0xB0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x74u); G[6] = G[16]; call_here(rt, ctx, G[2]); G[4] = word(rt, G[16] + 0xB0u); G[6] = G[16]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x78u); G[5] = 0x08B447B0u; call_here(rt, ctx, G[2]); G[4] = word(rt, G[16] + 0xB0u); G[6] = G[16]; G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 0x6Cu); G[5] = 0x08B45EB8u; } G[16] = s0; jump(ctx, G[25]); }
// Object a0 with a8 == 0x58: calls the object's vtable slot 0x50 (on the object at +0xB0) and 0x08B41F70(this, a3-record
// half-word at +8), then tail-jumps to 0x08B402AC(this). Other a8 values return.
void func_08B42060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        G[2] = 0x58u;
        G[5] = G[7] + 0x1Au;
        G[17] = G[7];
        G[16] = G[4];
        if (G[8] == G[2]) {
            G[2] = word(rt, G[4] + 0xB0u);
            G[3] = word(rt, G[2]);
            G[6] = word(rt, G[3] + 0x50u);
            G[4] = G[2];
            call_here(rt, ctx, G[6]);
            G[5] = load16(G[17] + 8u);
            G[4] = G[16];
            call_here(rt, ctx, 0x08B41F70u);
            G[4] = G[16];
            tail = true;
        }
    }
    G[16] = s0;
    G[17] = s1;
    if (tail) jump(ctx, 0x08B402ACu);
}
// Object a0 with a1 (half-word): builds an 8-byte record { flag, 0, half-word a1, 0 } in the frame, calls the object's
// vtable slot 0xA0, stores its inverted low bit as the record's flag and calls 0x08B42A90(this, 0x4E28, record, -1, 0xC, 1, 1, 0, 0).
void func_08B42D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[3] = word(rt, G[4]); put(rt, frame.at(8u), 0u); put(rt, frame.at(0u), 0u); store16(frame.at(8u), G[5]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] + 0xA0u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] ^= 1u; store8(frame.at(0u), G[2]); G[4] = G[16]; G[6] = frame.at(0u); G[2] = 0xFFFFFFFFu; G[5] = 0x4E28u; G[7] = 0xCu; G[8] = 1u; G[9] = 1u; G[10] = 0u; G[11] = 0u; put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08B42A90u); } G[16] = s0; }
// Object a0 (table at +0x489C, 0x16-byte entries, eight of them): calls 0x08B3F964(entry, a1) for each entry and stops at
// the first non-zero result; returns 1 for that hit, otherwise 0.
void func_08B463D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        G[19] = 8u;
        G[18] = G[5];
        G[17] = 0u;
        G[16] = G[4] + 0x489Cu;
        G[4] = G[16];
        bool hit = false;
        for (;;) {
            G[5] = G[18];
            call_here(rt, ctx, 0x08B3F964u);
            G[17] += 1u;
            G[16] += 0x16u;
            if (G[2] != 0u) {
                hit = true;
                break;
            }
            G[4] = G[16];
            if (G[17] == G[19]) break;
        }
        G[2] = hit ? 1u : 0u;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
void func_08B4845C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Dispatch a queue entry: a non-negative index goes to the object's virtual slot 0xA4; a negative one has
    // 0x08B2CE7C flush the entry's pending value (when it has one) and then handle the entry itself.
    const u32 self = ctx.gpr[4];
    const u32 entry = ctx.gpr[5];
    const u32 index = word(rt, entry);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[5] = index;
        if (static_cast<s32>(index) >= 0) {
            target = word(rt, word(rt, self) + 0xA4u);
            ctx.gpr[25] = target;
        } else {
            const u32 pending = word(rt, entry + 0x40u);
            ctx.gpr[5] = pending;
            if (pending != 0u) call_set(rt, ctx, 0x08B2CE7Cu, {word(rt, self + 0x28u), pending});
            ctx.gpr[4] = word(rt, self + 0x28u);
            ctx.gpr[5] = entry;
            target = 0x08B2CE7Cu;
        }
    }
    jump(ctx, target);
}
void func_08B485C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Constructor: installs the vtable at 0x08CDAB78, zeroes the fields and builds the two members at +0x0C and +0x2C.
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDAB78u);
        put(rt, self + 4u, 0u);
        put(rt, self + 8u, 0u);
        call_set(rt, ctx, 0x08C52464u, {self + 0xCu});
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x1Cu, 0u);
        put(rt, self + 0x20u, 0u);
        put(rt, self + 0x24u, 0u);
        put(rt, self + 0x28u, 0u);
        call_set(rt, ctx, 0x08C52494u, {self + 0x2Cu});
        put(rt, self + 0x40u, 0u);
        put(rt, self + 0x44u, 0u);
        put(rt, self + 0x38u, 0u);
        store8(self + 0x3Cu, 0u);
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
    }
}
void func_08B4EB70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Copies the nine floats 0x08B4D24C leaves in the caller's frame into `self` (a rectangle/matrix block); the
    // callee also reads the caller's a1/a2, which this function never sets.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    call_set(rt, ctx, 0x08B4D24Cu, {frame.at(0u), ctx.gpr[5], ctx.gpr[6]});
    const float at00 = float_at(rt, frame.at(0u));
    const float at04 = float_at(rt, frame.at(4u));
    const float at08 = float_at(rt, frame.at(8u));
    const float at0C = float_at(rt, frame.at(0xCu));
    const float at10 = float_at(rt, frame.at(0x10u));
    const float at14 = float_at(rt, frame.at(0x14u));
    const float at18 = float_at(rt, frame.at(0x18u));
    const float at1C = float_at(rt, frame.at(0x1Cu));
    const float at20 = float_at(rt, frame.at(0x20u));
    put_float(rt, self + 0xCu, at0C);
    put_float(rt, self, at00);
    put_float(rt, self + 0x20u, at20);
    put_float(rt, self + 0x18u, at18);
    put_float(rt, self + 4u, at04);
    put_float(rt, self + 0x10u, at10);
    put_float(rt, self + 0x1Cu, at1C);
    put_float(rt, self + 8u, at08);
    put_float(rt, self + 0x14u, at14);
    ctx.fpr[0] = at00;  // $f0 as the original leaves it
}
void func_08B52958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Rebuilds the rectangle at +0x10 (left, top, right, bottom) as origin and size for 0x08B58A54, then draws it
    // with 0x08B58978.
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x10u);
    const u32 top = word(rt, self + 0x14u);
    const u32 width = word(rt, self + 0x18u) - left;
    const u32 height = word(rt, self + 0x1Cu) - top;
    {
        GuestFrame frame(ctx, 0x20u);
        call_set(rt, ctx, 0x08B58A54u, {left, top, width, height});
    }
    tail_call(ctx, 0x08B58978u, {left, top, width, height});
}
void func_08B805F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_errno(rt, ctx, 0x08B77954u, {ctx.gpr[5]});
}
// 0x08B82E54 (a0 = an index, a1 = a selector; v0 = a state word): with the index above 3 the answer is 0x80440010; otherwise 0x80440011 unless
// the selector minus 0x40 is above 0xFF80 or its low six bits are set, in which case the table at 0x08D740EC indexed by a0 goes to 0x08C7ABD8
// and its result is the answer.
void func_08B82E54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4], selector = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 result = 0x80440010u;
    if (index < 4u) {
        result = 0x80440011u;
        if (selector - 0x40u <= 0xFF80u && (selector & 0x3Fu) == 0u)
            result = call_set(rt, ctx, 0x08C7ABD8u, {word(rt, 0x08D740ECu + 4u * index)});
    }
    ctx.gpr[2] = result;
}
void func_08BA0304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Creates the 8-byte node 0x08B62344 hands out, initialises it with 0x08BA0210 and 0x08BA0140 and registers it
    // with `self` through 0x08B9E548; the byte at +8 then says the object is initialised. Returns `self`.
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 node = call_set(rt, ctx, 0x08B62344u, {8u});
        call_set(rt, ctx, 0x08BA0210u, {node});
        call_set(rt, ctx, 0x08BA0140u, {node});
        put(rt, node + 4u, 0u);
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        store8(self + 8u, 0u);
        // 0x08B9E548 also reads a3 and t0-t3: the original never writes them, so they stay the caller's.
        call_set(rt, ctx, 0x08B9E548u, {self, node, 0u, ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
        store8(self + 8u, 1u);
    }
    ctx.gpr[2] = self;
}
void func_08BA616C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Tears the item at +8 down: 0x08AF98F0 clears it, and when 0x08AF7FEC reports nothing is left, 0x08AF9010 releases
    // it and 0x08AF93DC finishes with the item's handle at +0x68.
    const u32 self = ctx.gpr[4];
    const u32 item = word(rt, self + 8u);
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = self;
        if (item != 0u) {
            call_set(rt, ctx, 0x08AF98F0u, {item, word(rt, self + 0x10u)});
            if (call_set(rt, ctx, 0x08AF7FECu, {item}) == 0u) {
                call_set(rt, ctx, 0x08AF9010u, {item, 0u});
                const u32 handle = word(rt, item + 0x68u);
                ctx.gpr[4] = word(rt, handle);
                ctx.gpr[5] = handle;
                ctx.gpr[6] = 0u;
                ctx.gpr[7] = 0u;
                tail = true;
            }
        }
    }
    if (tail) jump(ctx, 0x08AF93DCu);
}
void func_08BAC53C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Copies the records of [begin, end) to `dest` — seven words and the byte at +0x1C, 0x20 bytes apart — skipping
    // the stores while `dest` is null; returns the destination after the last record.
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 dest = ctx.gpr[6];
    for (u32 source = begin; source != end; source += 0x20u, dest += 0x20u) {
        if (dest == 0u) continue;
        const u32 w0 = word(rt, source);
        const u32 w1 = word(rt, source + 4u);
        const u32 w2 = word(rt, source + 8u);
        const u32 w3 = word(rt, source + 0xCu);
        const u32 w4 = word(rt, source + 0x10u);
        const u32 w5 = word(rt, source + 0x14u);
        const u32 w6 = word(rt, source + 0x18u);
        put(rt, dest, w0);
        put(rt, dest + 4u, w1);
        put(rt, dest + 8u, w2);
        put(rt, dest + 0xCu, w3);
        put(rt, dest + 0x10u, w4);
        put(rt, dest + 0x14u, w5);
        put(rt, dest + 0x18u, w6);
        store8(dest + 0x1Cu, load8(source + 0x1Cu));
    }
    ctx.gpr[2] = dest;
}
void func_08BAC618(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Copies the records of [begin, end) to `dest` — seven words and the byte at +0x1C, 0x20 bytes apart — skipping
    // the stores while `dest` is null; returns the destination after the last record.
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 dest = ctx.gpr[6];
    for (u32 source = begin; source != end; source += 0x20u, dest += 0x20u) {
        if (dest == 0u) continue;
        const u32 w0 = word(rt, source);
        const u32 w1 = word(rt, source + 4u);
        const u32 w2 = word(rt, source + 8u);
        const u32 w3 = word(rt, source + 0xCu);
        const u32 w4 = word(rt, source + 0x10u);
        const u32 w5 = word(rt, source + 0x14u);
        const u32 w6 = word(rt, source + 0x18u);
        put(rt, dest, w0);
        put(rt, dest + 4u, w1);
        put(rt, dest + 8u, w2);
        put(rt, dest + 0xCu, w3);
        put(rt, dest + 0x10u, w4);
        put(rt, dest + 0x14u, w5);
        put(rt, dest + 0x18u, w6);
        store8(dest + 0x1Cu, load8(source + 0x1Cu));
    }
    ctx.gpr[2] = dest;
}
void func_08BBA7E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Copies the records of [begin, end) to `dest` — eight words, 0x20 bytes apart — skipping the stores while
    // `dest` is null; returns the destination after the last record.
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 dest = ctx.gpr[6];
    for (u32 source = begin; source != end; source += 0x20u, dest += 0x20u) {
        if (dest == 0u) continue;
        const u32 last = word(rt, source + 0x1Cu);
        const u32 w0 = word(rt, source);
        const u32 w1 = word(rt, source + 4u);
        const u32 w2 = word(rt, source + 8u);
        const u32 w3 = word(rt, source + 0xCu);
        const u32 w4 = word(rt, source + 0x10u);
        const u32 w5 = word(rt, source + 0x14u);
        const u32 w6 = word(rt, source + 0x18u);
        put(rt, dest, w0);
        put(rt, dest + 4u, w1);
        put(rt, dest + 8u, w2);
        put(rt, dest + 0xCu, w3);
        put(rt, dest + 0x10u, w4);
        put(rt, dest + 0x14u, w5);
        put(rt, dest + 0x18u, w6);
        put(rt, dest + 0x1Cu, last);
    }
    ctx.gpr[2] = dest;
}
void func_08BBAF0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[12] = G[5]; G[8] = G[4]; G[10] = G[6]; if (G[4] != G[5]) { G[11] = G[4]; do { G[11] += 0x20u; if (G[10] != 0u) { G[9] = word(rt, G[8] + 0x1Cu); G[2] = word(rt, G[8]); G[3] = word(rt, G[8] + 4u); G[4] = word(rt, G[8] + 8u); G[5] = word(rt, G[8] + 0xCu); G[6] = word(rt, G[8] + 0x10u); G[7] = word(rt, G[8] + 0x14u); G[8] = word(rt, G[8] + 0x18u); put(rt, G[10], G[2]); put(rt, G[10] + 4u, G[3]); put(rt, G[10] + 8u, G[4]); put(rt, G[10] + 0xCu, G[5]); put(rt, G[10] + 0x10u, G[6]); put(rt, G[10] + 0x14u, G[7]); put(rt, G[10] + 0x18u, G[8]); put(rt, G[10] + 0x1Cu, G[9]); } G[8] = G[11]; G[10] += 0x20u; } while (G[12] != G[11]); } G[2] = G[10]; }
// Lower-bound search over 8-byte entries {object, key2} from a0 up to a1 (count = (a1 - a0) >> 3, arithmetic). An entry is before
// the key when word(object+0x134) is below the key's (the key is the object word(a2)), or equal and its +4 word is not above
// word(a2+4). Returns the first entry that is not before (a0 when the count is 0 or less); the count is left in a1.
void func_08BFA300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
u32 entry = ctx.gpr[4];
s32 count = static_cast<s32>(sra(ctx.gpr[5] - entry, 3));
if (count > 0) {
    const s32 key = static_cast<s32>(word(rt, word(rt, ctx.gpr[6]) + 0x134u));
    const s32 key2 = static_cast<s32>(word(rt, ctx.gpr[6] + 4u));
    while (count > 0) {
        const s32 half = count >> 1;
        const u32 mid = entry + (static_cast<u32>(half) << 3);
        const s32 mid_key = static_cast<s32>(word(rt, word(rt, mid) + 0x134u));
        bool before = mid_key < key;
        if (!before && mid_key == key) before = !(key2 < static_cast<s32>(word(rt, mid + 4u)));
        if (before) {
            entry = mid + 8u;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
}
ctx.gpr[2] = entry;
ctx.gpr[4] = entry;
ctx.gpr[5] = static_cast<u32>(count);
}
// Lower-bound search over 8-byte entries {object, key2} from a0 up to a1 (count = (a1 - a0) >> 3, arithmetic). An entry is before
// the key when word(object+0x134) is below the key's (the key is the object word(a2)), or equal and its +4 word is below
// word(a2+4). Returns the first entry that is not before (a0 when the count is 0 or less); the count is left in a1.
void func_08BFA370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
u32 entry = ctx.gpr[4];
s32 count = static_cast<s32>(sra(ctx.gpr[5] - entry, 3));
if (count > 0) {
    const s32 key = static_cast<s32>(word(rt, word(rt, ctx.gpr[6]) + 0x134u));
    const s32 key2 = static_cast<s32>(word(rt, ctx.gpr[6] + 4u));
    while (count > 0) {
        const s32 half = count >> 1;
        const u32 mid = entry + (static_cast<u32>(half) << 3);
        const s32 mid_key = static_cast<s32>(word(rt, word(rt, mid) + 0x134u));
        bool before = mid_key < key;
        if (!before && mid_key == key) before = static_cast<s32>(word(rt, mid + 4u)) < key2;
        if (before) {
            entry = mid + 8u;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
}
ctx.gpr[2] = entry;
ctx.gpr[4] = entry;
ctx.gpr[5] = static_cast<u32>(count);
}
void func_08C0D8F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_with_extra_word(rt, ctx);
}
void func_08C0DB4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[6]; if (G[4] != G[5]) { G[16] = G[4]; G[18] = G[4]; do { G[4] = G[16]; G[5] = G[17]; if (G[17] != G[16]) { call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[17] + 0x10u); put(rt, G[16] + 0x10u, G[3]); } G[16] = G[18] + 0x20u; G[18] = G[16]; } while (G[16] != G[19]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C47034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Copies the records of [begin, end) to `dest` — 0x54 bytes each, written as five groups of four words and the
    // word at +0x50 — skipping the stores while `dest` is null; returns the destination after the last record.
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 dest = ctx.gpr[6];
    for (u32 source = begin; source != end; source += 0x54u, dest += 0x54u) {
        if (dest == 0u) continue;
        for (u32 offset = 0u; offset != 0x50u; offset += 0x10u) {
            const u32 w0 = word(rt, source + offset);
            const u32 w1 = word(rt, source + offset + 4u);
            const u32 w2 = word(rt, source + offset + 8u);
            const u32 w3 = word(rt, source + offset + 0xCu);
            put(rt, dest + offset, w0);
            put(rt, dest + offset + 4u, w1);
            put(rt, dest + offset + 8u, w2);
            put(rt, dest + offset + 0xCu, w3);
        }
        put(rt, dest + 0x50u, word(rt, source + 0x50u));
    }
    ctx.gpr[2] = dest;
}
void func_08C70078(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] - 0xCu); G[2] = G[4] + G[2]; G[4] = word(rt, G[2] + 0x78u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x30u); G[16] = G[6]; call_here(rt, ctx, G[2]); if (G[16] != G[2]) { G[2] = word(rt, G[17]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[17] + G[4]; G[5] = word(rt, G[4] + 0x14u) | 1u; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08C54CFCu); }
void func_08C73368(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5] + 0x1Cu; G[16] = G[5]; G[5] = G[18]; G[19] = G[4]; G[17] = G[6]; call_here(rt, ctx, 0x08B5C450u); G[4] = G[16]; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[5] = G[17]; call_here(rt, ctx, G[2]); G[4] = G[18]; G[5] = G[17]; call_here(rt, ctx, 0x08B5D1E0u); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_193
} // namespace gt::game

#define HOT193(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_193::name, gt::ReturnKind::kind)
HOT193(0x088184F0u, func_088184F0, Word);
HOT193(0x0881C378u, func_0881C378, Word);
// HOT193(0x088390FCu, func_088390FC, Word);  // no comparable synthetic case yet
HOT193(0x08843B60u, func_08843B60, Word);
HOT193(0x08858A54u, func_08858A54, Word);
HOT193(0x08A2D5A0u, func_08A2D5A0, Word);
HOT193(0x08A31A18u, func_08A31A18, Word);
HOT193(0x08A37928u, func_08A37928, Word);
HOT193(0x08C58A20u, func_08C58A20, Word);
HOT193(0x08C58A90u, func_08C58A90, Word);
HOT193(0x08C58CB8u, func_08C58CB8, Word);
HOT193(0x08C58D28u, func_08C58D28, Word);
HOT193(0x08B11918u, func_08B11918, Word);
HOT193(0x08B11988u, func_08B11988, Word);
// HOT193(0x08B10CC4u, func_08B10CC4, Word);  // no comparable synthetic case yet
// HOT193(0x08B11434u, func_08B11434, Word);  // no comparable synthetic case yet
// HOT193(0x08B0D510u, func_08B0D510, Word);  // no comparable synthetic case yet
// HOT193(0x08B0D790u, func_08B0D790, Word);  // no comparable synthetic case yet
HOT193(0x08AF2500u, func_08AF2500, Word);
HOT193(0x08AF25D0u, func_08AF25D0, Word);
HOT193(0x08A8BB2Cu, func_08A8BB2C, Word);
HOT193(0x08A8BB9Cu, func_08A8BB9C, Word);
// HOT193(0x08A5A28Cu, func_08A5A28C, Word);  // no comparable synthetic case yet
// HOT193(0x08AAC738u, func_08AAC738, Word);  // no comparable synthetic case yet
HOT193(0x08A565C0u, func_08A565C0, Word);
HOT193(0x08A5670Cu, func_08A5670C, Word);
HOT193(0x08A04F44u, func_08A04F44, Word);
HOT193(0x08A051A4u, func_08A051A4, Word);
HOT193(0x08974718u, func_08974718, Word);
HOT193(0x089749A4u, func_089749A4, Word);
HOT193(0x089A0B28u, func_089A0B28, Float);
HOT193(0x089A0DB4u, func_089A0DB4, Float);
HOT193(0x089F7BD4u, func_089F7BD4, Word);
HOT193(0x089F7C44u, func_089F7C44, Word);
HOT193(0x08A55B48u, func_08A55B48, Word);
HOT193(0x08AABDA4u, func_08AABDA4, Word);
HOT193(0x0881799Cu, func_0881799C, Word);
HOT193(0x0884C664u, func_0884C664, Word);
HOT193(0x0885BEE0u, func_0885BEE0, Word);
HOT193(0x08871568u, func_08871568, Word);
HOT193(0x08875330u, func_08875330, Word);
// HOT193(0x08879FC8u, func_08879FC8, Word);  // no comparable synthetic case yet
// HOT193(0x0887E908u, func_0887E908, Word);  // no comparable synthetic case yet
HOT193(0x088822CCu, func_088822CC, Word);
HOT193(0x08891650u, func_08891650, Word);
HOT193(0x08892F74u, func_08892F74, Word);
HOT193(0x08892FE4u, func_08892FE4, Word);
HOT193(0x088983DCu, func_088983DC, Word);
HOT193(0x08898744u, func_08898744, Word);
HOT193(0x088AC66Cu, func_088AC66C, Word);
HOT193(0x088B66E8u, func_088B66E8, Word);
// HOT193(0x088E6A9Cu, func_088E6A9C, Word);  // no comparable synthetic case yet
// HOT193(0x088E6F94u, func_088E6F94, Word);  // no comparable synthetic case yet
// HOT193(0x088F1CC0u, func_088F1CC0, Word);  // no comparable synthetic case yet
HOT193(0x088F6A74u, func_088F6A74, Word);
HOT193(0x08906160u, func_08906160, Word);
// HOT193(0x08909928u, func_08909928, Word);  // no comparable synthetic case yet
HOT193(0x0890B19Cu, func_0890B19C, Word);
HOT193(0x08911ED8u, func_08911ED8, Word);
HOT193(0x08938018u, func_08938018, Word);
// HOT193(0x08939828u, func_08939828, Word);  // no comparable synthetic case yet
HOT193(0x0893A2ACu, func_0893A2AC, Word);
HOT193(0x08947C04u, func_08947C04, Float);
HOT193(0x0896B1F0u, func_0896B1F0, Word);
HOT193(0x0899C2CCu, func_0899C2CC, Word);
HOT193(0x089AC0A0u, func_089AC0A0, Word);
HOT193(0x089B4098u, func_089B4098, Word);
HOT193(0x089B601Cu, func_089B601C, Word);
// HOT193(0x089BF71Cu, func_089BF71C, Word);  // no comparable synthetic case yet
// HOT193(0x089E63F0u, func_089E63F0, Word);  // no comparable synthetic case yet
HOT193(0x089F9BFCu, func_089F9BFC, Word);
HOT193(0x08A10268u, func_08A10268, Word);
HOT193(0x08A15534u, func_08A15534, Word);
HOT193(0x08A202F0u, func_08A202F0, Word);
HOT193(0x08A25428u, func_08A25428, Word);
// HOT193(0x08A39B70u, func_08A39B70, Word);  // no comparable synthetic case yet
HOT193(0x08A57714u, func_08A57714, Word);
HOT193(0x08A59DC4u, func_08A59DC4, Word);
HOT193(0x08A5A764u, func_08A5A764, Word);
HOT193(0x08A7677Cu, func_08A7677C, Word);
HOT193(0x08A77BE4u, func_08A77BE4, Word);
HOT193(0x08A88F54u, func_08A88F54, Word);
HOT193(0x08A8B098u, func_08A8B098, Word);
// HOT193(0x08AAD510u, func_08AAD510, Word);  // no comparable synthetic case yet
HOT193(0x08ABAD70u, func_08ABAD70, Word);
HOT193(0x08ABC318u, func_08ABC318, Word);
HOT193(0x08ABFE9Cu, func_08ABFE9C, Word);
// HOT193(0x08AC38ACu, func_08AC38AC, Word);  // no comparable synthetic case yet
// HOT193(0x08AC77B0u, func_08AC77B0, Word);  // no comparable synthetic case yet
// HOT193(0x08ACE96Cu, func_08ACE96C, Word);  // no comparable synthetic case yet
HOT193(0x08ACEA1Cu, func_08ACEA1C, Word);
HOT193(0x08AD3A8Cu, func_08AD3A8C, Word);
HOT193(0x08AD8F88u, func_08AD8F88, Word);
HOT193(0x08ADEA5Cu, func_08ADEA5C, Word);
HOT193(0x08AE3BE8u, func_08AE3BE8, Word);
HOT193(0x08AFAAACu, func_08AFAAAC, Word);
HOT193(0x08B0F1F4u, func_08B0F1F4, Word);
HOT193(0x08B15020u, func_08B15020, Word);
HOT193(0x08B1830Cu, func_08B1830C, Word);
HOT193(0x08B195ECu, func_08B195EC, Word);
HOT193(0x08B2B118u, func_08B2B118, Word);
HOT193(0x08B2B37Cu, func_08B2B37C, Word);
HOT193(0x08B2E13Cu, func_08B2E13C, Word);
HOT193(0x08B2ECF0u, func_08B2ECF0, Word);
HOT193(0x08B38A14u, func_08B38A14, Word);
// HOT193(0x08B40080u, func_08B40080, Word);  // no comparable synthetic case yet
HOT193(0x08B42060u, func_08B42060, Word);
HOT193(0x08B42D10u, func_08B42D10, Word);
HOT193(0x08B463D4u, func_08B463D4, Word);
HOT193(0x08B4845Cu, func_08B4845C, Word);
HOT193(0x08B485C8u, func_08B485C8, Word);
HOT193(0x08B4EB70u, func_08B4EB70, Word);
HOT193(0x08B52958u, func_08B52958, Word);
HOT193(0x08B805F8u, func_08B805F8, Word);
HOT193(0x08B82E54u, func_08B82E54, Word);
HOT193(0x08BA0304u, func_08BA0304, Word);
HOT193(0x08BA616Cu, func_08BA616C, Word);
HOT193(0x08BAC53Cu, func_08BAC53C, Word);
HOT193(0x08BAC618u, func_08BAC618, Word);
HOT193(0x08BBA7E4u, func_08BBA7E4, Word);
HOT193(0x08BBAF0Cu, func_08BBAF0C, Word);
HOT193(0x08BFA300u, func_08BFA300, Word);
HOT193(0x08BFA370u, func_08BFA370, Word);
HOT193(0x08C0D8F8u, func_08C0D8F8, Word);
HOT193(0x08C0DB4Cu, func_08C0DB4C, Word);
HOT193(0x08C47034u, func_08C47034, Word);
// HOT193(0x08C70078u, func_08C70078, Word);  // no comparable synthetic case yet
// HOT193(0x08C73368u, func_08C73368, Word);  // no comparable synthetic case yet
