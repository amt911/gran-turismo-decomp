// Hot batch 206: forty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_206 {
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

namespace {
// Family 08A8B224 / 08A8B2C8 / 08A8B36C / 08A8B5D4 (they differ only in `middle`): the object's words at +0x18 and +0x1C go to `middle`
// with the method at 0x58 of *a3 (run on the object) between; the result of 08A8B098 on a stack slot is copied to dest when dest is not that slot.
void copy_pair_through_vtable(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 middle) {
    const u32 object = ctx.gpr[4];
    const u32 dest = ctx.gpr[5];
    const u32 source = word(rt, ctx.gpr[7]);
    const u32 pair_a = word(rt, object + 0x18u);
    const u32 pair_b = word(rt, object + 0x1Cu);
    ctx.gpr[16] = source;
    ctx.gpr[17] = dest;
    ctx.gpr[18] = pair_a;
    ctx.gpr[19] = pair_b;
    if (source == 0u) {
        ctx.gpr[4] = 0x08CB1BE8u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 vtable = word(rt, source);
    const u32 method = word(rt, vtable + 0x58u);
    ctx.gpr[2] = vtable;
    ctx.gpr[4] = source;
    ctx.gpr[5] = method;
    call_here(rt, ctx, method);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[4] = pair_a;
    ctx.gpr[5] = pair_b;
    ctx.gpr[7] = ctx.gpr[3];
    call_here(rt, ctx, middle);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[7] = ctx.gpr[3];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A8B098u);
    const u32 slot = frame.at(0u);
    if (dest != slot) {
        ctx.gpr[4] = dest;
        ctx.gpr[5] = word(rt, slot);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}

// Family 08C3216C / 08C322AC / 08C3253C (they differ only in `first` and `second`): calls `first`, then either `second` and a copy
// (link == 0) or the method at 0xF4 of the object `link` it read (link != 0), and ends with 08A5B9EC on the slot.
void forward_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 first, u32 second) {
    const u32 out = frame.at(4u);
    const u32 object = ctx.gpr[6];
    ctx.gpr[16] = object;
    ctx.gpr[18] = out;
    ctx.gpr[4] = ctx.gpr[5];
    ctx.gpr[5] = frame.at(8u);
    call_here(rt, ctx, first);
    const u32 link = word(rt, object);
    ctx.gpr[17] = link;
    ctx.gpr[4] = frame.at(0u);
    if (link == 0u) {
        ctx.gpr[6] = word(rt, frame.at(8u));
        ctx.gpr[7] = word(rt, frame.at(0xCu));
        ctx.gpr[4] = out;
        call_here(rt, ctx, second);
        ctx.gpr[4] = object;
        if (object != out) {
            ctx.gpr[5] = word(rt, frame.at(4u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = out;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[6] = word(rt, frame.at(8u));
        ctx.gpr[7] = word(rt, frame.at(0xCu));
        const u32 method = word(rt, link + 0xF4u);
        ctx.gpr[16] = method;
        ctx.gpr[2] = link;
        call_here(rt, ctx, second);
        ctx.gpr[4] = link;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, method);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}

// Family 08937BFC / 08937EBC (they differ only in `finish`): 08938DC8 fills the block at sp+0x40; it is copied in 16-byte steps to sp+0,
// its first, second and last words are stored into the caller's object `out`, and `finish` runs on it. The result is the
// reloaded word when `finish` returns non-zero, else 0xFFFFFFFF.
void copy_block_and_finish(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 finish) {
    const u32 out = ctx.gpr[4];
    u32 src = frame.at(0x40u);
    ctx.gpr[16] = src;
    ctx.gpr[17] = out;
    ctx.gpr[4] = src;
    call_here(rt, ctx, 0x08938DC8u);
    const u32 end = frame.at(0x70u);
    ctx.gpr[7] = end;
    u32 dst = frame.at(0u);
    do {
        const u32 w0 = word(rt, src);
        const u32 w1 = word(rt, src + 4u);
        const u32 w2 = word(rt, src + 8u);
        const u32 w3 = word(rt, src + 0xCu);
        put(rt, dst, w0);
        src += 0x10u;
        dst += 0x10u;
        put(rt, dst - 0xCu, w1);
        put(rt, dst - 8u, w2);
        put(rt, dst - 4u, w3);
    } while (src != end);
    ctx.gpr[6] = dst;
    const u32 first = word(rt, src);
    const u32 last = word(rt, src + 8u);
    const u32 second = word(rt, src + 4u);
    put(rt, dst, first);
    ctx.gpr[4] = out;
    put(rt, dst + 8u, last);
    put(rt, dst + 4u, second);
    const u32 s0_back = word(rt, frame.at(0x10u));
    const u32 v0_back = word(rt, frame.at(0x20u));
    ctx.gpr[16] = s0_back;
    put(rt, out + 8u, s0_back);
    put(rt, out + 4u, v0_back);
    ctx.gpr[2] = v0_back;
    ctx.gpr[3] = first;
    const u32 result = call_set(rt, ctx, finish, {out, second, dst, end});
    ctx.gpr[3] = result != 0u ? s0_back : 0xFFFFFFFFu;
    ctx.gpr[2] = ctx.gpr[3];
}

// Family 08B7780C / 08B778B0 (they differ only in `tail`): `kind` (a0) 1 calls 08B77918; 0 calls 08C7A910; 2 calls 08C7A920; other
// values pass through. A non-negative result goes to `tail` with (result, a1, a2), and v1 = 0xFFFFFFF7 when it is negative.
void dispatch_by_kind(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 tail) {
    const u32 kind = ctx.gpr[4];
    const u32 p = ctx.gpr[5];
    const u32 q = ctx.gpr[6];
    ctx.gpr[16] = p;
    ctx.gpr[17] = q;
    u32 v0;
    if (kind == 1u) {
        ctx.gpr[3] = 1u;
        call_here(rt, ctx, 0x08C7A918u);
        v0 = ctx.gpr[2];
    } else {
        ctx.gpr[3] = static_cast<s32>(kind) < 2 ? 1u : 0u;
        ctx.gpr[5] = 2u;
        if (ctx.gpr[3] != 0u) {
            if (kind != 0u) {
                v0 = kind;
            } else {
                call_here(rt, ctx, 0x08C7A910u);
                v0 = ctx.gpr[2];
            }
        } else if (kind == 2u) {
            call_here(rt, ctx, 0x08C7A920u);
            v0 = ctx.gpr[2];
        } else {
            v0 = kind;
        }
    }
    ctx.gpr[3] = 0xFFFFFFF7u;
    if (static_cast<s32>(v0) >= 0) {
        ctx.gpr[4] = v0;
        ctx.gpr[5] = p;
        ctx.gpr[6] = q;
        call_here(rt, ctx, tail);
        ctx.gpr[3] = ctx.gpr[2];
    }
    ctx.gpr[2] = ctx.gpr[3];
}
} // namespace
// 08937BFC: 08938DC8 fills a block that is copied to the stack, its words are stored into the object and 08937B0C finishes it.
void func_08937BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x90u); G[16] = frame.at(0x40u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08938DC8u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[3] = word(rt, G[16]); G[2] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 4u); put(rt, G[6], G[3]); G[4] = G[17]; put(rt, G[6] + 8u, G[2]); put(rt, G[6] + 4u, G[5]); G[16] = word(rt, frame.at(0x10u)); G[2] = word(rt, frame.at(0x20u)); put(rt, G[17] + 8u, G[16]); put(rt, G[17] + 4u, G[2]); call_here(rt, ctx, 0x08937B0Cu); G[3] = 0xFFFFFFFFu; if (G[2] != 0u) G[3] = G[16]; G[2] = G[3]; } G[16] = s0; G[17] = s1; }
// 08A1C94C (a0 = an object under construction): 08A76ACC runs on it, its vtable becomes 0x08CD0B38, +0x14 takes
// 08B62344(1) and +0x18 takes 0x08D77120, the descriptor 08B6441C initialises once (08B64494 installs 0x08CD0D88).
void func_08A1C94C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 guard = 0x08D77118u;
        const u32 slot = 0x08D77120u;
        ctx.gpr[16] = self;
        call_here(rt, ctx, 0x08A76ACCu);
        put(rt, self, 0x08CD0B38u);
        ctx.gpr[4] = 1u;
        call_here(rt, ctx, 0x08B62344u);
        put(rt, self + 0x14u, ctx.gpr[2]);
        ctx.gpr[3] = 0x08D70000u;
        ctx.gpr[2] = 0x08D70000u;
        ctx.gpr[5] = sext(load8(guard), 8);
        ctx.gpr[17] = guard;
        ctx.gpr[18] = slot;
        ctx.gpr[4] = guard;
        ctx.gpr[16] = self + 0x14u;
        if (ctx.gpr[5] == 0u) {
            call_here(rt, ctx, 0x08B6441Cu);
            ctx.gpr[5] = 0x08D70000u;
            ctx.gpr[18] = slot;
            ctx.gpr[4] = guard;
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[18] = slot;
                ctx.gpr[2] = 0x08CD0D88u;
                put(rt, slot, ctx.gpr[2]);
                call_here(rt, ctx, 0x08B64494u);
            }
        }
        put(rt, self + 0x18u, ctx.gpr[18]);
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
void func_08A5E294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = word(rt, G[7]); G[16] = word(rt, G[4] + 0x18u); G[17] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[18]; call_here(rt, ctx, G[2]); { const std::uint64_t p = static_cast<std::uint64_t>(G[16]) * G[2]; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[4] = frame.at(0u); G[7] = ctx.hi; G[6] = ctx.lo; ctx.lo = G[7]; { std::uint64_t acc = (static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo; acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[16])) * static_cast<std::int32_t>(G[3])); acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[17])); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(acc >> 32); } G[7] = ctx.lo; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 08A8B224: copies the object pair through the method at 0x58 of *a3 and 08B71328, then stores the slot (08A8B098) to a1.
void func_08A8B224(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71328u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 08B7780C: dispatches on a0 (1, 0, 2 or other) to one callee, then tail-calls 08C7A830 with the result unless it is negative.
void func_08B7780C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    dispatch_by_kind(rt, ctx, 0x08C7A830u);
}
void func_08B854DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4]); G[5] = word(rt, G[16] + 4u); G[4] += G[6]; G[6] = G[2]; call_here(rt, ctx, 0x08B8543Cu); G[7] = word(rt, G[16]); G[18] = G[2]; G[17] = G[2] + 0xCu; if (G[7] != 0u) { G[2] = 1u; G[6] = G[7]; G[4] = G[17]; G[5] = G[16] + 0xCu; if (G[7] != G[2]) call_here(rt, ctx, 0x08B79A88u); else { G[2] = load8(G[16] + 0xCu); store8(G[18] + 0xCu, G[2]); } G[7] = word(rt, G[16]); } G[4] = 0x08CB0000u; G[5] = load8(0x08CB7430u); G[3] = G[7] + G[17]; put(rt, G[18], G[7]); G[2] = G[17]; put(rt, G[18] + 8u, 0u); store8(G[3], G[5]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 08BBD2DC (a0 = self, a1 = a byte): when self is not null, 08B93B20 hands out the 0x08D75298 node, self goes to +0,
// +8 is zeroed, the sign-extended byte to +0xC (08B36018 copies it when self is not 1) and the byte at 0x08CBF760 to
// self+node+0xC; the node's +0xC address answers (0x08D752A4 when self is null).
void func_08BBD2DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 s3 = ctx.gpr[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        const u32 value = sext(ctx.gpr[5] & 0xFFu, 8);
        u32 result = 0x08D75298u + 0xCu;
        ctx.gpr[18] = value;
        ctx.gpr[19] = result;
        ctx.gpr[5] = 0u;
        ctx.gpr[16] = self;
        if (self != 0u) {
            call_here(rt, ctx, 0x08B93B20u);
            const u32 node = ctx.gpr[2];
            result = node + 0xCu;
            ctx.gpr[19] = result;
            ctx.gpr[17] = node;
            ctx.gpr[3] = sext(value & 0xFFu, 8);
            ctx.gpr[2] = 1u;
            ctx.gpr[6] = self;
            ctx.gpr[5] = ctx.gpr[3];
            ctx.gpr[4] = node + 0xCu;
            if (self != 1u) {
                call_here(rt, ctx, 0x08B36018u);
            } else {
                store8(node + 0xCu, ctx.gpr[3]);
            }
            ctx.gpr[3] = 0x08CC0000u;
            ctx.gpr[4] = load8(0x08CBF760u);
            ctx.gpr[2] = self + node + 0xCu;
            put(rt, node, self);
            put(rt, node + 8u, 0u);
            store8(self + node + 0xCu, ctx.gpr[4]);
        }
        ctx.gpr[2] = result;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
}
// 08C3216C: calls 08C317CC, then 08C3141C and either a copy (08A5BAD8) or the method at 0xF4 of the object it read, then 08A5B9EC.
void func_08C3216C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = G[5]; G[5] = frame.at(8u); G[16] = G[6]; G[18] = frame.at(4u); call_here(rt, ctx, 0x08C317CCu); G[17] = word(rt, G[16]); G[4] = frame.at(0u); if (G[17] == 0u) { G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[4] = G[18]; call_here(rt, ctx, 0x08C3141Cu); G[4] = G[16]; if (G[16] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C3141Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, G[16]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 08A8B2C8: as 08A8B224, with 08B712B0 as the middle callee.
void func_08A8B2C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B712B0u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 08A8B36C: as 08A8B224, with 08B71394 as the middle callee.
void func_08A8B36C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71394u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 08A8B5D4: as 08A8B224, with 08B6683C as the middle callee.
void func_08A8B5D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B6683Cu); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 08C322AC: as 08C3216C, with 08C318D0 and 08C3144C.
void func_08C322AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = G[5]; G[5] = frame.at(8u); G[16] = G[6]; G[18] = frame.at(4u); call_here(rt, ctx, 0x08C318D0u); G[17] = word(rt, G[16]); G[4] = frame.at(0u); if (G[17] == 0u) { G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[4] = G[18]; call_here(rt, ctx, 0x08C3144Cu); G[4] = G[16]; if (G[16] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C3144Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, G[16]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 08C3253C: as 08C3216C, with 08C31954 and 08C3150C.
void func_08C3253C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = G[5]; G[5] = frame.at(8u); G[16] = G[6]; G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31954u); G[17] = word(rt, G[16]); G[4] = frame.at(0u); if (G[17] == 0u) { G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[4] = G[18]; call_here(rt, ctx, 0x08C3150Cu); G[4] = G[16]; if (G[16] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C3150Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, G[16]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 08937EBC: as 08937BFC, with 08937DCC as the finishing callee.
void func_08937EBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x90u); G[16] = frame.at(0x40u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08938DC8u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[3] = word(rt, G[16]); G[2] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 4u); put(rt, G[6], G[3]); G[4] = G[17]; put(rt, G[6] + 8u, G[2]); put(rt, G[6] + 4u, G[5]); G[16] = word(rt, frame.at(0x10u)); G[2] = word(rt, frame.at(0x20u)); put(rt, G[17] + 8u, G[16]); put(rt, G[17] + 4u, G[2]); call_here(rt, ctx, 0x08937DCCu); G[3] = 0xFFFFFFFFu; if (G[2] != 0u) G[3] = G[16]; G[2] = G[3]; } G[16] = s0; G[17] = s1; }
// 08A37B88: as 08A1C94C, for the vtable 0x08CD17F0 and the descriptor 0x08D77168 filled by 0x08CD1E30 (guard byte
// 0x08D77160).
void func_08A37B88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 guard = 0x08D77160u;
        const u32 slot = 0x08D77168u;
        ctx.gpr[16] = self;
        call_here(rt, ctx, 0x08A76ACCu);
        put(rt, self, 0x08CD17F0u);
        ctx.gpr[4] = 1u;
        call_here(rt, ctx, 0x08B62344u);
        put(rt, self + 0x14u, ctx.gpr[2]);
        ctx.gpr[3] = 0x08D70000u;
        ctx.gpr[2] = 0x08D70000u;
        ctx.gpr[5] = sext(load8(guard), 8);
        ctx.gpr[17] = guard;
        ctx.gpr[18] = slot;
        ctx.gpr[4] = guard;
        ctx.gpr[16] = self + 0x14u;
        if (ctx.gpr[5] == 0u) {
            call_here(rt, ctx, 0x08B6441Cu);
            ctx.gpr[5] = 0x08D70000u;
            ctx.gpr[18] = slot;
            ctx.gpr[4] = guard;
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[18] = slot;
                ctx.gpr[2] = 0x08CD1E30u;
                put(rt, slot, ctx.gpr[2]);
                call_here(rt, ctx, 0x08B64494u);
            }
        }
        put(rt, self + 0x18u, ctx.gpr[18]);
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
void func_08A8350C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = word(rt, G[7]); G[16] = word(rt, G[4] + 0x18u); G[17] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[18]; call_here(rt, ctx, G[2]); { const std::uint64_t p = static_cast<std::uint64_t>(G[16]) * G[2]; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[4] = frame.at(0u); G[7] = ctx.hi; G[6] = ctx.lo; ctx.lo = G[7]; { std::uint64_t acc = (static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo; acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[16])) * static_cast<std::int32_t>(G[3])); acc += static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[17])); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(acc >> 32); } G[7] = ctx.lo; call_here(rt, ctx, 0x08A83160u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 08B778B0: as 08B7780C, with 08C7A818 as the final callee.
void func_08B778B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    dispatch_by_kind(rt, ctx, 0x08C7A818u);
}
void func_08B94288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4]); G[5] = word(rt, G[16] + 4u); G[4] += G[6]; G[6] = G[2]; call_here(rt, ctx, 0x08B93B20u); G[7] = word(rt, G[16]); G[18] = G[2]; G[17] = G[2] + 0xCu; if (G[7] != 0u) { G[2] = 1u; G[6] = G[7]; G[4] = G[17]; G[5] = G[16] + 0xCu; if (G[7] != G[2]) call_here(rt, ctx, 0x08B79A88u); else { G[2] = load8(G[16] + 0xCu); store8(G[18] + 0xCu, G[2]); } G[7] = word(rt, G[16]); } G[4] = 0x08CC0000u; G[5] = load8(0x08CBF760u); G[3] = G[7] + G[17]; put(rt, G[18], G[7]); G[2] = G[17]; put(rt, G[18] + 8u, 0u); store8(G[3], G[5]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 08C19348: as 08BBD2DC, with 0x08D74FD0 as the node base, 08B8543C as the allocator and the byte at 0x08CB7430.
void func_08C19348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 s3 = ctx.gpr[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        const u32 value = sext(ctx.gpr[5] & 0xFFu, 8);
        u32 result = 0x08D74FD0u + 0xCu;
        ctx.gpr[18] = value;
        ctx.gpr[19] = result;
        ctx.gpr[5] = 0u;
        ctx.gpr[16] = self;
        if (self != 0u) {
            call_here(rt, ctx, 0x08B8543Cu);
            const u32 node = ctx.gpr[2];
            result = node + 0xCu;
            ctx.gpr[19] = result;
            ctx.gpr[17] = node;
            ctx.gpr[3] = sext(value & 0xFFu, 8);
            ctx.gpr[2] = 1u;
            ctx.gpr[6] = self;
            ctx.gpr[5] = ctx.gpr[3];
            ctx.gpr[4] = node + 0xCu;
            if (self != 1u) {
                call_here(rt, ctx, 0x08B36018u);
            } else {
                store8(node + 0xCu, ctx.gpr[3]);
            }
            ctx.gpr[3] = 0x08CB0000u;
            ctx.gpr[4] = load8(0x08CB7430u);
            ctx.gpr[2] = self + node + 0xCu;
            put(rt, node, self);
            put(rt, node + 8u, 0u);
            store8(self + node + 0xCu, ctx.gpr[4]);
        }
        ctx.gpr[2] = result;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
}
void func_0880461C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = 0u; G[5] = 0xFFFFu; jump(ctx, 0x08804578u); }
// 0881BDD8 (a2 = a count, a3 = the address of an object pointer): when a2 > 0, 0881BD98 fills the sp+0 slot, its
// pointer (0x08C98F48 is logged through 08A5BB7C when null) passes through 0881B068 and the slot is released with
// 08A5B9EC; then the object read from *a3 (0x08C98EFC logged when null) answers its vtable's 0xDC with 0, and
// 0881B660 runs on (handle, that answer).
void func_0881BDD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 slot = frame.at(0u);
        ctx.gpr[17] = ctx.gpr[7];
        if (static_cast<s32>(ctx.gpr[6]) > 0) {
            ctx.gpr[4] = slot;
            call_here(rt, ctx, 0x0881BD98u);
            const u32 object = word(rt, slot);
            ctx.gpr[16] = object;
            if (object == 0u) {
                ctx.gpr[4] = 0x08C98F48u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x0881B068u);
            const u32 handle = ctx.gpr[2];
            ctx.gpr[18] = handle;
            ctx.gpr[4] = slot;
            call_here(rt, ctx, 0x08A5B9ECu);
            const u32 target = word(rt, ctx.gpr[17]);
            ctx.gpr[16] = target;
            if (target == 0u) {
                ctx.gpr[4] = 0x08C98EFCu;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.gpr[3] = word(rt, target);
            ctx.gpr[4] = target;
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xDCu);
            ctx.gpr[5] = 0u;
            call_here(rt, ctx, ctx.gpr[2]);
            ctx.gpr[5] = ctx.gpr[2];
            ctx.gpr[4] = handle;
            call_here(rt, ctx, 0x0881B660u);
        }
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
// 0x0882B31C (a2 = a count, a3 = the address of an object pointer): when a2 > 0, calls 0x088297A8 with a local (sp+0) as a0 and
// takes that local as an object (0x08C9A2F8 is logged through 0x08A5BB7C when it is null), passes the object to 0x088294D0 and keeps
// the result as the handle, then calls 0x08A5B9EC on the local. It then calls the vtable entry 0x50 of the object read from the a3
// slot (0x08C9A2B4 is logged when it is null) and ends with 0x0885E83C(handle, a1, that result, vtable).
void func_0882B31C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}});
    ctx.gpr[17] = slot;
    if (static_cast<s32>(ctx.gpr[6]) <= 0) return;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x088297A8u);
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[16] = object;
    ctx.gpr[4] = 0x08C9A2F8u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x088294D0u);
    const u32 handle = ctx.gpr[2];
    ctx.gpr[18] = handle;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    const u32 target = word(rt, slot);
    ctx.gpr[16] = target;
    ctx.gpr[4] = 0x08C9A2B4u;
    if (target == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 vtable = word(rt, target);
    ctx.gpr[4] = target;
    call_here(rt, ctx, word(rt, vtable + 0x50u));
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[4] = handle;
    ctx.gpr[7] = ctx.gpr[3];
    call_here(rt, ctx, 0x0885E83Cu);
}
// 0x08833954 (a0 = a handle): calls 0x088297A8 with a local (sp+4) as a0, takes the local as an object (0x08C9A2F8 is logged through
// 0x08A5BB7C when it is null), passes it to 0x088294D0 and keeps the result as the handle, then calls 0x08A5B9EC on the local and
// 0x0885EE7C(handle, sp+8). A nonzero result gives 0x08A44D9C(sp, result, word(sp+8), 0); when the entry a0 is not sp it also calls
// 0x08A5BAD8(entry a0, word(sp)); finally 0x08A5B9EC(sp). Returns what the last call returned.
void func_08833954(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; G[5] = frame.at(8u); call_here(rt, ctx, 0x0885EE7Cu); G[5] = G[2]; G[4] = frame.at(0u); G[7] = 0u; if (G[2] != 0u) { G[6] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A44D9Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x0885D720 (a0 = a block base): clears word(base+0x4C), calls 0x088A79AC(base+0x50, 0), then 0x08897B8C twice on each of the
// 0x30-byte records starting at base+0x58 and base+0xB8; 0x088A79AC(base+0x120, 0) and twice on the records at base+0x128.
// Its last step is a jump to 0x0885D5E0 with a0 = base.
void func_0885D720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[18] = self;
    auto run_records = [&](u32 base) {
        for (u32 i = 0; i < 2; ++i) {
            ctx.gpr[16] = base + i * 0x30u;
            ctx.gpr[17] = 1u - i;
            ctx.gpr[4] = ctx.gpr[16];
            call_here(rt, ctx, 0x08897B8Cu);
        }
        ctx.gpr[16] = base + 0x30u + 0x30u;
        ctx.gpr[17] = 0u;
    };
    put(rt, self + 0x4Cu, 0u);
    ctx.gpr[4] = self + 0x50u;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x088A79ACu);
    run_records(self + 0x58u);
    run_records(self + 0xB8u);
    ctx.gpr[4] = self + 0x120u;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x088A79ACu);
    run_records(self + 0x128u);
    ctx.gpr[4] = self;
    jump(ctx, 0x0885D5E0u);
}
// 0x0886B9AC (a0 = the owner, a1 = an index, a2 = a name or 0 for 0x08C9F6B4): looks the name up with 0x0886B9A4(0x08C9F6BC, name);
// when it is found, 0x0886A9A0(entry, 2) gives a block; the block is stored at word(owner+4) + index*4 + 0x48 (through 0x088723E8),
// then 0x0886AFC8(owner, index, block+0xC) finishes it. The result is 1 when the whole path ran, 0 otherwise.
void func_0886B9AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 owner = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    ctx.gpr[17] = owner;
    ctx.gpr[18] = index;
    if (ctx.gpr[6] == 0u) ctx.gpr[6] = 0x08C9F6B4u;
    ctx.gpr[5] = 0x08C9F6BCu;
    call_here(rt, ctx, 0x0886B9A4u);
    const u32 entry = ctx.gpr[2];
    if (entry == 0u) { ctx.gpr[2] = 0u; return; }
    ctx.gpr[4] = entry;
    ctx.gpr[5] = 2u;
    call_here(rt, ctx, 0x0886A9A0u);
    const u32 block = ctx.gpr[2];
    ctx.gpr[16] = block;
    if (block == 0u) { ctx.gpr[2] = 0u; return; }
    const u32 slot = (index << 2) + word(rt, owner + 4u);
    ctx.gpr[4] = block;
    put(rt, slot + 0x48u, block);
    call_here(rt, ctx, 0x088723E8u);
    ctx.gpr[7] = ctx.gpr[2];
    ctx.gpr[4] = owner;
    ctx.gpr[5] = index;
    ctx.gpr[6] = block + 0xCu;
    call_here(rt, ctx, 0x0886AFC8u);
    ctx.gpr[2] = 1u;
}
// 0x0887F458 (a0 = an object): stores the vtable 0x08CC1130 at word(obj) and 0x08CC116C at obj+0x70, calls 0x0886AA0C(obj, k) for
// k = 5, 2, 4, 3, then when word(obj+0x78) is not null calls its vtable entry 0 with (that object, word(obj+0x74)) and clears
// word(obj+0x78) and word(obj+0x74). It ends with 0x08CC1180 at obj+0x70 and a jump to 0x0886A858 with a0 = obj.
void func_0887F458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1130u; G[5] = 5u; G[17] = G[4] + 0x74u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC116Cu; put(rt, G[4] + 0x70u, G[2]); call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 2u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 4u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 3u; call_here(rt, ctx, 0x0886AA0Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x74u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x74u, 0u); } G[2] = 0x08CC1180u; put(rt, G[16] + 0x70u, G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0886A858u); }
// 0x08880874 (a0 = a holder): clears its owner pointer (+0x34) and +0x30; when the owner was set it drops a reference on owner+4
// and, if that was the last one, calls the owner's vtable entry 8, then does the same for owner+8 with entry 0xC. Finally it clears
// bit 0 of word(holder+0x38) and returns that value.
void func_08880874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    const u32 holder = ctx.gpr[4];
    ctx.gpr[17] = holder;
    const u32 owner = word(rt, holder + 0x34u);
    put(rt, holder + 0x30u, 0u);
    put(rt, holder + 0x34u, 0u);
    auto drop_reference = [&](u32 address) {
        const u32 old = word(rt, address);
        put(rt, address, old - 1u);
        return old;
    };
    if (owner != 0u) {
        ctx.gpr[16] = owner;
        if (drop_reference(owner + 4u) == 1u) {
            ctx.gpr[4] = owner;
            call_here(rt, ctx, word(rt, word(rt, owner) + 8u));
            if (drop_reference(owner + 8u) == 1u) {
                ctx.gpr[4] = owner;
                call_here(rt, ctx, word(rt, word(rt, owner) + 0xCu));
            }
        }
    }
    const u32 flags = word(rt, holder + 0x38u) & ~1u;
    put(rt, holder + 0x38u, flags);
    ctx.gpr[2] = flags;
}
// 0x08891854 (a0 = a table, a1 = a key, a2 = a count): when word(table+0x40) is not below the count, calls 0x08891124(key, count);
// on a nonzero result it calls 0x08B79A88(word(+0x34), key, count) and 0x08890068(word(+0x4C)), then 0x0889095C(word(+0x4C), 0), and
// from its record (the byte-swapped word at +0xC of the result) stores the byte 1 at +0x6A and word(+0x7C) at +0x58. Returns 1 then, else 0.
void func_08891854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    ctx.gpr[18] = self;
    ctx.gpr[17] = key;
    ctx.gpr[16] = count;
    bool ok = false;
    if (word(rt, self + 0x40u) >= count) {
        ctx.gpr[4] = key;
        ctx.gpr[5] = count;
        call_here(rt, ctx, 0x08891124u);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = word(rt, self + 0x34u);
            ctx.gpr[5] = key;
            ctx.gpr[6] = count;
            call_here(rt, ctx, 0x08B79A88u);
            ctx.gpr[4] = word(rt, self + 0x4Cu);
            call_here(rt, ctx, 0x08890068u);
            ctx.gpr[4] = word(rt, self + 0x4Cu);
            ctx.gpr[5] = 0u;
            call_here(rt, ctx, 0x0889095Cu);
            const u32 record = __builtin_bswap32(word(rt, ctx.gpr[2] + 0xCu));
            const u32 value = word(rt, record + 0x7Cu);
            store8(self + 0x6Au, 1u);
            put(rt, self + 0x58u, value);
            ok = true;
        }
    }
    ctx.gpr[2] = ok ? 1u : 0u;
}
// 0x088B4894 (a0 = a player block): calls 0x08B36018(block+0xF0, 0, 0xC8) and 0x088C37C0(block+4), then the vtable entry 0xC of the
// object at block+0x38 with (object, block+4). When the float at word(block+0xC)+0x6C4 is at least the threshold 0x415E38E4, it writes
// 0x2BF20 to word(word(block+0x24)+8). Then 0x088B19F4(word(block+4), block+4, 0xC8), and when that returns 0 the float at block+0x120 is 1.0.
void func_088B4894(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[6] = 0xC8u; G[5] = 0u; G[17] = G[4]; G[16] = G[4] + 4u; G[4] = G[4] + 0xF0u; call_here(rt, ctx, 0x08B36018u); G[4] = G[16]; call_here(rt, ctx, 0x088C37C0u); G[4] = word(rt, G[17] + 0x38u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 8u); G[1] = 0x415E38E4u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = float_at(rt, G[3] + 0x6C4u); const bool ge = ctx.fpr[0] <= ctx.fpr[1]; G[2] = 0x20000u; if (ge) { G[3] = word(rt, G[16] + 0x24u); G[2] = 0x2BF20u; put(rt, G[3] + 8u, G[2]); } G[4] = word(rt, G[17] + 4u); call_here(rt, ctx, 0x088B19F4u); if (G[2] == 0u) { G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[17] + 0x120u, ctx.fpr[0]); } } G[16] = s0; G[17] = s1; }
// 0x088B6908 (a0 = a table, a1 = a, a2 = b, a3 = a skip index): walks the table's 0x48-byte records from +0xA4, up to the count at
// +0x188, and calls 0x088B67DC(a, b, record) for every index but the skip index; returns 1 at the first nonzero result, else 0.
void func_088B6908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 arg_a = ctx.gpr[5];
    const u32 arg_b = ctx.gpr[6];
    const u32 skip = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[21] = arg_a;
    ctx.gpr[20] = arg_b;
    ctx.gpr[19] = skip;
    ctx.gpr[18] = table;
    u32 limit = word(rt, table + 0x188u);
    if (limit == 0u) { ctx.gpr[2] = 0u; return; }
    u32 index = 0u;
    u32 record = table + 0xA4u;
    bool hit = false;
    do {
        const u32 current = record;
        record += 0x48u;
        if (index != skip) {
            ctx.gpr[16] = record;
            ctx.gpr[17] = index;
            ctx.gpr[4] = arg_a;
            ctx.gpr[5] = arg_b;
            ctx.gpr[6] = current;
            call_here(rt, ctx, 0x088B67DCu);
            if (ctx.gpr[2] != 0u) { hit = true; break; }
            limit = word(rt, table + 0x188u);
        }
        index += 1u;
    } while (index < limit);
    ctx.gpr[2] = hit ? 1u : 0u;
}
// 0x088DD8E0 (a0 = a state block): count = 0x088D9F80(block). Then for each of the count records of 0x2F8 bytes from word(block+0xC0)
// (kind at +4, flag at +0x1C): kind 1 adds to the kind-1 total (+0x5A4) and, when the flag is 0, to +0x5AC; every kind but 3 adds to
// +0x5A0 and, when the flag is 0, to +0x5A8. The result (v0) is 0.
void func_088DD8E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 block = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    ctx.gpr[16] = block;
    call_here(rt, ctx, 0x088D9F80u);
    const s32 count = static_cast<s32>(ctx.gpr[2]);
    u32 kind_one = 0u, kind_one_zero = 0u, not_three = 0u, not_three_zero = 0u;
    u32 offset = 0u;
    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, block + 0xC0u) + offset;
        const u32 kind = word(rt, entry + 4u);
        const bool zero_flag = word(rt, entry + 0x1Cu) == 0u;
        if (kind == 1u) {
            kind_one += 1u;
            if (zero_flag) kind_one_zero += 1u;
        }
        if (kind != 3u) {
            not_three += 1u;
            if (zero_flag) not_three_zero += 1u;
        }
        offset += 0x2F8u;
    }
    put(rt, block + 0x5ACu, kind_one_zero);
    put(rt, block + 0x5A0u, not_three);
    put(rt, block + 0x5A4u, kind_one);
    put(rt, block + 0x5A8u, not_three_zero);
    ctx.gpr[2] = 0u;
}
// 0x088DEC58 (a0 = a device, a1 = a limit): returns 1 when the halfword at word(device+0x130)+4 is not below the limit. Otherwise it polls:
// 0x088D4C9C(device+4, limit) and, when that is nonzero and the byte at +0x5BC is set, 0x08B2E2B8(0x1388); it gives up with 0 on the
// first failed poll or after 0x4651 polls, and returns 1 as soon as the halfword is not below the limit.
void func_088DEC58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 limit = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[19] = limit;
    ctx.gpr[18] = self + 4u;
    ctx.gpr[16] = self;
    auto below_limit = [&]() {
        return static_cast<s32>(load16(word(rt, self + 0x130u) + 4u)) < static_cast<s32>(limit);
    };
    if (!below_limit()) { ctx.gpr[2] = 1u; return; }
    u32 polls = 0u;
    for (;;) {
        ctx.gpr[4] = self + 4u;
        ctx.gpr[5] = limit;
        call_here(rt, ctx, 0x088D4C9Cu);
        const u32 polled = ctx.gpr[2];
        polls += 1u;
        ctx.gpr[17] = polls;
        if (polled != 0u && load8(self + 0x5BCu) == 0u) { ctx.gpr[2] = 0u; return; }
        ctx.gpr[4] = 0x1388u;
        call_here(rt, ctx, 0x08B2E2B8u);
        if (!below_limit()) { ctx.gpr[2] = 1u; return; }
        if (polls == 0x4651u) { ctx.gpr[2] = 0u; return; }
    }
}
// 0x088EB7C4 (a0 = a component): calls 0x088EB530(component), then stores the results of the object at +0x538's vtable entries
// 0x94, 0x90 and 0x98 at +0x548, +0x54C and +0x550, and calls entry 0xBC. A nonzero result returns 6; otherwise the component's vtable
// entry 0x10 is called and the result is 0.
void func_088EB7C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x088EB530u); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x94u); call_here(rt, ctx, G[2]); G[5] = word(rt, G[16] + 0x538u); put(rt, G[16] + 0x548u, G[2]); G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0x90u); G[4] = G[5]; call_here(rt, ctx, G[2]); G[5] = word(rt, G[16] + 0x538u); put(rt, G[16] + 0x54Cu, G[2]); G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0x98u); G[4] = G[5]; call_here(rt, ctx, G[2]); G[5] = word(rt, G[16] + 0x538u); put(rt, G[16] + 0x550u, G[2]); G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0xBCu); G[4] = G[5]; call_here(rt, ctx, G[2]); G[4] = G[16]; G[3] = 6u; if (G[2] == 0u) { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x10u); call_here(rt, ctx, G[3]); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; }
// 0x088EC328 (a0 = an index, a1 = a value, a2 = a component): the record at (index << 2) + component gets the value at +0x598 and the
// result of the vtable entry 0x74 of the object at component+0x538 at +0x5A8. Helpers 0x08B344E0 and 0x08B3457C run on component+0xEC in
// between, then 0x08B0979C(component+0xEC), and the function tail-jumps to 0x08B0A338(result of 0x08B0979C, s2+0xB, word(s2+0x38)) with
// s2 the stored result.
void func_088EC328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[5]; G[19] = G[6] + 0xECu; G[17] = G[6]; G[16] = G[4] << 2; G[2] = word(rt, G[6] + 0x538u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x74u); G[16] += G[17]; call_here(rt, ctx, G[2]); G[18] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[19]; put(rt, G[16] + 0x598u, G[20]); put(rt, G[16] + 0x5A8u, G[18]); call_here(rt, ctx, 0x08B3457Cu); call_here(rt, ctx, 0x08B0979Cu); G[5] = word(rt, G[16] + 0x5A8u); G[6] = word(rt, G[5] + 0x38u); G[4] = G[2]; G[5] += 0xBu; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B0A338u); }
// 0x088ED4BC (a0 = an object): when word(object+0x548) is -1 it returns -1. Otherwise it calls the vtable entry 0x18 of the object with
// a1 = 0 and the stack words (0, 1); it records the two results in the slot at +0x4C0 when word(+0x4C8) is 0 (then sets +0x4C8 to 3),
// and calls the vtable entry 0xF4 of word(+0x538) with (that object, 2, the old state, 6, sp, 8) as its result.
void func_088ED4BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}});
    ctx.gpr[16] = self;
    const u32 state = word(rt, self + 0x548u);
    ctx.gpr[17] = state;
    ctx.gpr[5] = 0u;
    if (state == 0xFFFFFFFFu) { ctx.gpr[2] = 0xFFFFFFFFu; return; }
    const u32 vtable = word(rt, self);
    put(rt, frame.at(4u), 1u);
    put(rt, frame.at(0u), 0u);
    ctx.gpr[3] = vtable;  // v1: the second result of a method that writes none
    ctx.gpr[2] = word(rt, vtable + 0x18u);
    call_here(rt, ctx, ctx.gpr[2]);
    ctx.gpr[5] = ctx.gpr[3];
    ctx.gpr[4] = ctx.gpr[2];
    const u32 entry = self + 0x4C0u;
    if (word(rt, self + 0x4C8u) == 0u) {
        put(rt, entry + 0x18u, ctx.gpr[4]);
        put(rt, entry + 0x1Cu, ctx.gpr[5]);
        put(rt, entry + 4u, 0u);
        put(rt, self + 0x4C8u, 3u);
    }
    const u32 object = word(rt, self + 0x538u);
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xF4u);
    call_set(rt, ctx, ctx.gpr[2], {object, 2u, state, 6u, frame.at(0u), 8u});
}
// 0x08901498 (a0 = an object, a1 = a delta): adds the delta to each of the fields +0x14, +0x1C, +0x24 and +0xC that is not zero, then
// calls 0x088FB578(word(+0x14), delta) word(+0x10) times when that count is positive (v0 is the count then, else 0).
void func_08901498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 delta = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    ctx.gpr[16] = self;
    ctx.gpr[18] = delta;
    for (const u32 offset : {0x14u, 0x1Cu, 0x24u, 0x0Cu}) {
        const u32 field = word(rt, self + offset);
        if (field != 0u) put(rt, self + offset, field + delta);
    }
    const s32 count = static_cast<s32>(word(rt, self + 0x10u));
    if (count <= 0) { ctx.gpr[2] = static_cast<u32>(count); return; }
    s32 done = 0;
    do {
        ctx.gpr[4] = word(rt, self + 0x14u);
        ctx.gpr[5] = delta;
        done += 1;
        ctx.gpr[17] = static_cast<u32>(done);
        call_here(rt, ctx, 0x088FB578u);
    } while (done < static_cast<s32>(word(rt, self + 0x10u)));
    ctx.gpr[2] = 0u;
}
// 0x0891AB20 (a0 = a player object, a1 = a value): calls 0x0891A698(state) and then 0x0891A6A0(state) with f12 = f0 + 0.2 and f13 = 0,
// where state = word(object+0x1F8). It stores the value at word(state)+8, calls 0x0892632C(state, object+0x10), and finishes with
// 0x08B4A774(object+0x1E4, object+0x10, sp) after writing the stack words (0, 0, 0) and the float 1.0 at sp+0xC.
void func_0891AB20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = G[4] + 0x10u; G[16] = G[4]; G[17] = word(rt, G[4] + 0x1F8u); G[4] = G[17]; call_here(rt, ctx, 0x0891A698u); G[1] = 0x3E4CCCCDu; ctx.fpr[12] = std::bit_cast<float>(G[1]); ctx.fpr[12] = ctx.fpr[0] + ctx.fpr[12]; ctx.fpr[13] = 0.0f; G[4] = G[17]; call_here(rt, ctx, 0x0891A6A0u); G[2] = word(rt, G[16] + 0x1F8u); G[5] = G[18]; put(rt, G[2] + 8u, G[19]); G[4] = word(rt, G[16] + 0x1F8u); call_here(rt, ctx, 0x0892632Cu); G[4] = G[16] + 0x1E4u; G[5] = G[18]; G[6] = frame.at(0u); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0xCu), ctx.fpr[0]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); call_here(rt, ctx, 0x08B4A774u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08929FD8 (a0 = a name, or 0 for 0x08CA1AB4): walks the list at word(0x08D76A14) (next at +0, data at +4) and calls
// 0x08929D98(data, name) for each node; the first nonzero result is the answer. Without one, the answer is word(word(first+4)+4)
// when exactly one node was visited, else 0.
void func_08929FD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 name = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 key = name != 0u ? name : 0x08CA1AB4u;
    ctx.gpr[19] = key;
    u32 node = word(rt, 0x08D76A14u);
    if (node == 0u) { ctx.gpr[2] = 0u; return; }
    u32 visited = 0u;
    u32 first = 0u;
    do {
        ctx.gpr[16] = node;
        visited += 1u;
        if (visited == 1u) first = node;
        ctx.gpr[18] = first;
        ctx.gpr[17] = visited;
        ctx.gpr[4] = word(rt, node + 4u);
        ctx.gpr[5] = key;
        call_here(rt, ctx, 0x08929D98u);
        if (ctx.gpr[2] != 0u) return;
        node = word(rt, node);
    } while (node != 0u);
    ctx.gpr[2] = visited == 1u ? word(rt, word(rt, first + 4u) + 4u) : 0u;
}
// 0x0894DCF8 (a0 = a table, a1 = an index, a2 = a, a3 = b): returns 0 unless the index is below word(table+8). Then
// 0x0894CF40(table, index) gives an entry; with its word(+4) zero it returns 0. Otherwise 0x0894CFF8(table, index) gives a block,
// 0x08941D74(word(block+0xC), b, a, 0) and 0x08942548(word(block+0xC), a, 0) run, and it returns 1.
void func_0894DCF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 arg_a = ctx.gpr[6];
    const u32 arg_b = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[19] = arg_a;
    ctx.gpr[18] = arg_b;
    ctx.gpr[17] = self;
    ctx.gpr[16] = index;
    if (!(static_cast<s32>(index) < static_cast<s32>(word(rt, self + 8u)))) { ctx.gpr[2] = 0u; return; }
    call_here(rt, ctx, 0x0894CF40u);
    const u32 entry = ctx.gpr[2];
    if (word(rt, entry + 4u) == 0u) { ctx.gpr[2] = 0u; return; }
    ctx.gpr[4] = self;
    ctx.gpr[5] = index;
    call_here(rt, ctx, 0x0894CFF8u);
    const u32 node = word(rt, ctx.gpr[2] + 0xCu);
    ctx.gpr[4] = node;
    ctx.gpr[5] = arg_b;
    ctx.gpr[6] = arg_a;
    ctx.gpr[7] = 0u;
    call_here(rt, ctx, 0x08941D74u);
    ctx.gpr[4] = node;
    ctx.gpr[5] = arg_a;
    ctx.gpr[6] = 0u;
    call_here(rt, ctx, 0x08942548u);
    ctx.gpr[2] = 1u;
}
// 0x0897F134 (a0 = an object, a1 = an owner): calls 0x08B344E0(0x08CF4100) and 0x08B88F44(sp+4, word(owner+0x1E4)+8), then
// 0x08B85EB8(object, word(sp+4), sp+1). Unless the pointer read back from sp+4 minus 0xC is the table at 0x08D74FD0, it calls
// 0x08B60804(that pointer - 4, -1) and, when that is not positive, 0x08B8542C(node, sp). It ends with 0x08B3457C(0x08CF4100) and returns the object.
void func_0897F134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[17] = self;
    ctx.gpr[16] = owner;
    ctx.gpr[4] = 0x08CF4100u;
    call_here(rt, ctx, 0x08B344E0u);
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = word(rt, owner + 0x1E4u) + 8u;
    call_here(rt, ctx, 0x08B88F44u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = word(rt, frame.at(4u));
    ctx.gpr[6] = frame.at(1u);
    call_here(rt, ctx, 0x08B85EB8u);
    const u32 stored = word(rt, frame.at(4u));
    const u32 node = stored - 0xCu;
    ctx.gpr[16] = node;
    if (node != 0x08D74FD0u) {
        ctx.gpr[4] = stored - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = node;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    ctx.gpr[4] = 0x08CF4100u;
    call_here(rt, ctx, 0x08B3457Cu);
    ctx.gpr[2] = self;
}
// 0x089BFCA8 (a2 = a count, a3 = a value): when the count is positive it calls 0x089BEE4C(sp, a1) and 0x089BEE4C(sp+4, value);
// it logs 0x08CA5EB4 through 0x08A5BB7C for each of the two stack words that is null, then 0x089BF170(word(sp+4)) feeds
// 0x089BFC50(word(sp), that result). Finally 0x08A5B9EC(sp+4) and 0x08A5B9EC(sp).
void func_089BFCA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}});
    ctx.gpr[18] = frame.at(4u);
    ctx.gpr[16] = value;
    if (static_cast<s32>(count) <= 0) return;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x089BEE4Cu);
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = value;
    call_here(rt, ctx, 0x089BEE4Cu);
    const u32 first = word(rt, frame.at(0u));
    ctx.gpr[17] = first;
    ctx.gpr[4] = 0x08CA5EB4u;
    if (first == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 second = word(rt, frame.at(4u));
    ctx.gpr[16] = second;
    ctx.gpr[4] = 0x08CA5EB4u;
    if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = second;
    call_here(rt, ctx, 0x089BF170u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = first;
    call_here(rt, ctx, 0x089BFC50u);
    ctx.gpr[4] = frame.at(4u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_089E0F48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[16] = ctx.gpr[4];
    ctx.gpr[4] = frame.at(0u);
    const u32 out_x = ctx.gpr[5];
    ctx.gpr[17] = out_x;
    ctx.gpr[5] = ctx.gpr[16];
    const u32 out_y = ctx.gpr[6];
    ctx.gpr[18] = out_y;
    call_here(rt, ctx, 0x089E0570u);
    const u32 reference = word(rt, frame.at(0u));
    ctx.gpr[4] = ctx.gpr[16];
    ctx.gpr[7] = out_x;
    ctx.gpr[8] = out_y;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    if (reference == 0u) {
        call_here(rt, ctx, 0x0896A35Cu);
    } else {
        if (out_x != 0u) put_float(rt, out_x, static_cast<float>(static_cast<s32>(sext(load16(reference + 0x12u), 16u))));
        if (out_y != 0u) put_float(rt, out_y, static_cast<float>(static_cast<s32>(sext(load16(reference + 0x14u), 16u))));
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
void func_08A06ED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 s3 = ctx.gpr[19];
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 list = self + 0x10Cu;
    ctx.gpr[19] = list;
    ctx.gpr[17] = self;
    put_float(rt, frame.at(0x20u), ctx.fpr[20]);
    const u32 flags = word(rt, self + 0x1A0u) | 4u;
    ctx.gpr[4] = list;
    put(rt, self + 0x1A0u, flags);
    call_here(rt, ctx, 0x089FA8A0u);
    const u32 count = ctx.gpr[2];
    ctx.gpr[18] = count;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        ctx.gpr[16] = index;
        ctx.fpr[20] = 1.0f;
        ctx.gpr[5] = index;
        for (;;) {
            ctx.gpr[4] = list;
            call_here(rt, ctx, 0x089F9B34u);
            const float level = float_at(rt, ctx.gpr[2] + 0xCu);
            index += 1u;
            ctx.gpr[16] = index;
            if (level < ctx.fpr[20]) {
                const u32 cleared = word(rt, self + 0x1A0u) & ~4u;
                ctx.gpr[2] = cleared;
                put(rt, self + 0x1A0u, cleared);
                break;
            }
            ctx.gpr[5] = index;
            if (count == index) break;
        }
    }
    ctx.fpr[20] = float_at(rt, frame.at(0x20u));
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
}
// 0x08A06ED8 (a0 = object): sets bit 2 of +0x1A0, asks 0x089FA8A0 for a count and, while the item that
// 0x089F9B34 returns has its +0xC below 1.0f, clears bit 2 again; f20 is kept in the frame at 0x20.
// 0x08A22210 (a0 = out, a2 = count, a3 = object): 0x08A22050 puts a reference at sp+0; when a2 > 0 the object's
// virtual +0x54 result is passed through 0x08AB87B4 on the reference's +0x14.
void func_08A22210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x08A22050u); G[4] = 0x08CAAA84u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[19] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) > 0) { G[16] = word(rt, G[18]); G[4] = 0x08CAAA48u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[19]; call_here(rt, ctx, 0x08AB87B4u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A38A70 (a0 = this): a constructor: 0x08A76ACC initialises the object, then the vtable 0x08CCB088 is set,
// the fields are cleared (1.0f at +0x18, -1.0f at +0x40) and the 32 words from +0x50; v0 is the end pointer.
void func_08A38A70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x08A76ACCu);
    put_float(rt, self + 0x18u, 1.0f);
    put(rt, self, 0x08CCB088u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    put_float(rt, self + 0x40u, -1.0f);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0xD0u, 0u);
    put(rt, self + 0xD4u, 0u);
    u32 field = self;
    for (u32 cleared = 0u; cleared < 0x20u; ++cleared) {
        put(rt, field + 0x50u, 0u);
        field += 4u;
    }
    ctx.gpr[2] = field;
    ctx.gpr[16] = s0;
}
// 0x08A69E50 (a0 = owner, a1 = temporary, a3 = object): the object's virtual +0x5C goes into a temporary at
// sp+4 and 0x08A97A6C gets the comparison with the owner's +0x14 (`!(value < limit)`), then sp+4 is released.
void func_08A69E50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[4]; G[4] = 0x08CB044Cu; G[19] = G[5]; G[18] = frame.at(4u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[5] = word(rt, G[17] + 0x14u); G[2] = word(rt, frame.at(0u)); G[4] = G[18]; G[5] = G[2] < G[5] ? 1u : 0u; G[5] ^= 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A69F94: the same as 0x08A69E50 with the comparison reversed (`!(limit < value)`).
void func_08A69F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[4]; G[4] = 0x08CB044Cu; G[19] = G[5]; G[18] = frame.at(4u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[5] = word(rt, G[17] + 0x14u); G[2] = word(rt, frame.at(0u)); G[4] = G[18]; G[5] = G[5] < G[2] ? 1u : 0u; G[5] ^= 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A6A0D8: the same shape again, with `(limit ^ value) != 0` as the value passed to 0x08A97A6C.
void func_08A6A0D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[4]; G[4] = 0x08CB044Cu; G[19] = G[5]; G[18] = frame.at(4u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[5] = word(rt, G[17] + 0x14u); G[2] = word(rt, frame.at(0u)); G[4] = G[18]; G[5] ^= G[2]; G[5] = G[5] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A8B858 (a0 = pair, a1 = temporary, a3 = object): the object's virtual +0x58 result and a0's +0x18/+0x1C
// go to 0x08B71B30, and 0x08A97A6C gets that result's sign (`!(result < 0)`), then the temporary is released.
void func_08A8B858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71B30u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A9AA30 (a0 = out, a2 = selector, a3 = value): only for selector 1: 0x08A98674 fills sp+0, then the +0x14
// container gets the value appended after the bounds check (0x08B8A03C at the end) and sp+0 is released.
void func_08A9AA30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    const u32 value = ctx.gpr[7];
    ctx.gpr[17] = value;
    if (ctx.gpr[6] == 1u) {
        call_here(rt, ctx, 0x08A98674u);
        const u32 owner = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CB23CCu;
        const u32 begin = owner + 0x14u;
        ctx.gpr[16] = begin;
        if (owner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 current = word(rt, begin + 4u);
        const u32 end = word(rt, begin + 8u);
        if (current == end) {
            ctx.gpr[4] = begin;
            ctx.gpr[5] = current;
            ctx.gpr[6] = value;
            call_here(rt, ctx, 0x08B8A03Cu);
        } else {
            u32 slot = current;
            ctx.gpr[4] = current;
            ctx.gpr[5] = value;
            if (current != 0u) {
                call_here(rt, ctx, 0x08A76ABCu);
                slot = word(rt, begin + 4u);
            }
            put(rt, begin + 4u, slot + 4u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// 0x08AB70EC (a0 = this, a1 = pair): marks word(a1)+0x10, then word(a0+0x14)+4 gets the pair appended
// (0x08AB6F6C) or, when it is already at the end, the work is tail-called to 0x08C3BBB8.
void func_08AB70EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 element = ctx.gpr[5];
        const u32 vector = ctx.gpr[4] + 0x14u;
        ctx.gpr[17] = element;
        ctx.gpr[16] = vector;
        const u32 object = word(rt, element);
        ctx.gpr[18] = object;
        if (object == 0u) {
            ctx.gpr[4] = 0x08CB4274u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[2] = 1u;
        store8(object + 0x10u, ctx.gpr[2]);
        ctx.gpr[4] = vector;
        ctx.gpr[6] = element;
        ctx.gpr[3] = word(rt, vector + 4u);
        ctx.gpr[2] = word(rt, vector + 8u);
        ctx.gpr[5] = ctx.gpr[3];
        if (ctx.gpr[3] == ctx.gpr[2]) {
            tail = true;
        } else {
            ctx.gpr[4] = ctx.gpr[3];
            ctx.gpr[5] = element;
            if (ctx.gpr[3] != 0u) {
                call_here(rt, ctx, 0x08AB6F6Cu);
                ctx.gpr[3] = word(rt, vector + 4u);
            }
            ctx.gpr[3] += 4u;
            put(rt, vector + 4u, ctx.gpr[3]);
        }
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    if (tail) jump(ctx, 0x08C3BBB8u);
}
// 0x08AC36E0 (a0 = this, a1 = name): when +0 stays non-negative 0x08AC2CDC is called; a non-empty name is looked
// up (0x08B0EB48, 0x08C7A850) and stored at +0 with +4 = -1 and +8 = 0. v0 is 0/1; a failed lookup clears +0xC.
void func_08AC36E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[2] = word(rt, G[4]); G[16] = G[5]; if (static_cast<std::int32_t>(G[2]) >= 0) call_here(rt, ctx, 0x08AC2CDCu); G[17] = G[18] + 0xCu; G[3] = 0u; if (G[16] != 0u) { G[2] = sext(load8(G[16]), 8); G[4] = G[16]; G[5] = G[17]; G[6] = 0x180u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B0EB48u); G[4] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x08C7A850u); G[3] = 0xFFFFFFFFu; put(rt, G[18] + 4u, G[3]); G[3] = 1u; put(rt, G[18], G[2]); put(rt, G[18] + 8u, 0u); if (static_cast<std::int32_t>(G[2]) < 0) { G[3] = 0u; store8(G[18] + 0xCu, 0u); } } } } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AC6F3C (a0 = object, f12 = rate): moves the level at +0x558 by +0x55C (up) or +0x560 (down), clamping it
// to [0, 1] (clearing +0x566 at the bottom), and returns +0x550 * +0x554 * the level.
void func_08AC6F3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float zero = 0.0f;
    const float one = 1.0f;
    const float rise = float_at(rt, self + 0x55Cu);
    const bool rising = zero < rise;
    const float up_step = psp_mul(rise, ctx.fpr[12]);
    float level;
    if (rising) {
        level = float_at(rt, self + 0x558u) + up_step;
        const bool full = one <= level;
        put_float(rt, self + 0x558u, level);
        if (full) {
            level = one;
            put_float(rt, self + 0x55Cu, zero);
            put_float(rt, self + 0x558u, one);
        }
    } else {
        const float fall = float_at(rt, self + 0x560u);
        const bool falling = zero < fall;
        ctx.fpr[12] = psp_mul(fall, ctx.fpr[12]);
        if (falling) {
            level = float_at(rt, self + 0x558u) - ctx.fpr[12];
            const bool empty = level <= zero;
            put_float(rt, self + 0x558u, level);
            if (empty) {
                level = zero;
                put_float(rt, self + 0x560u, zero);
                put_float(rt, self + 0x558u, zero);
                store8(self + 0x566u, 0u);
            }
        } else {
            level = float_at(rt, self + 0x558u);
        }
    }
    const float scale = psp_mul(float_at(rt, self + 0x550u), float_at(rt, self + 0x554u));
    ctx.fpr[0] = psp_mul(scale, level);
}
// 0x08AC7384 (a0 = this, a1-a3 = out): locks with 0x08B344E0, asks 0x08C7AB30 for three words at sp+0/+4/+8 and
// returns 1 with them copied out, or 0 (and sets +0x28) when it reports a negative result.
void func_08AC7384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[16] = G[4]; G[20] = G[7]; G[19] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[5] = frame.at(0u); G[4] = word(rt, G[16] + 0x2Cu); G[6] = frame.at(4u); G[7] = frame.at(8u); call_here(rt, ctx, 0x08C7AB30u); G[17] = 0u; if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = 1u; store8(G[16] + 0x28u, G[2]); } else { G[2] = word(rt, frame.at(4u)); G[4] = word(rt, frame.at(8u)); G[3] = word(rt, frame.at(0u)); G[17] = 1u; put(rt, G[18], G[3]); put(rt, G[19], G[2]); put(rt, G[20], G[4]); } G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08AC899C (a0 = id, a1 = value): for id 1 and value 0xFFFF it registers three handlers (0x08B28DCC,
// 0x08B2EE10 x3) and tail-calls 0x08AD454C with 0x08CFFE40; for id 0 and value 0xFFFF it tail-calls 0x08B28DC4.
void func_08AC899C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[4] = 0x08CFFF6Cu;
            ctx.gpr[2] = 0xFFFFu;
            if (ctx.gpr[5] != 0xFFFFu) return;
            call_here(rt, ctx, 0x08B28DCCu);
            ctx.gpr[4] = 0x08CFFF58u;
            ctx.gpr[5] = 2u;
            ctx.gpr[6] = 0x300u;
            call_here(rt, ctx, 0x08B2EE10u);
            ctx.gpr[4] = 0x08CFFF44u;
            ctx.gpr[5] = 2u;
            ctx.gpr[6] = 0x301u;
            call_here(rt, ctx, 0x08B2EE10u);
            ctx.gpr[4] = 0x08CFFF30u;
            ctx.gpr[5] = 2u;
            ctx.gpr[6] = 0x302u;
            call_here(rt, ctx, 0x08B2EE10u);
            ctx.gpr[4] = 0x08CFFE40u;
            target = 0x08AD454Cu;
        } else {
            const bool other = ctx.gpr[4] != 0u;
            ctx.gpr[4] = 0x08D00000u;
            if (other) return;
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08CFFF6Cu;
            if (ctx.gpr[5] != 0xFFFFu) return;
            target = 0x08B28DC4u;
        }
    }
    jump(ctx, target);
}
// 0x08ACD404 (a1 = object): when the object holds a +0xE4 reference it is taken and cleared; 0x08B344E0 /
// 0x08B3457C wrap the +0x84 work, 0x08B34888 / 0x08B34C1C / 0x08B34B24 update it and 0x08B1B99C is tail-called.
void func_08ACD404(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    bool tail = false;
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[5];
    const u32 lock = self + 0x84u;
    ctx.gpr[17] = lock;
    ctx.gpr[4] = lock;
    ctx.gpr[16] = self;
    const u32 reference = word(rt, self + 0xE4u);
    ctx.gpr[18] = reference;
    put(rt, self + 0xE4u, 0u);
    if (reference != 0u) {
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = lock;
        store8(self + 0xE8u, 0u);
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B34888u);
        const u32 list = word(rt, self + 0xACu);
        const u32 current = word(rt, list + 0xCu);
        const u32 end = word(rt, list + 0x18u);
        ctx.gpr[4] = self;
        if (end == current) call_here(rt, ctx, 0x08B34C1Cu);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B34B24u);
        ctx.gpr[4] = reference;
        tail = true;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    if (tail) jump(ctx, 0x08B1B99Cu);
}
// 0x08AD343C (a0 = table, a1 = key): walks the count at +4 entries of word(a0), 0x20 bytes each, asking
// 0x08B35FD8 about key; the first match is released (0x08AB93B4) and its +0x10 byte cleared, and v0 is 0/1.
void func_08AD343C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 s3 = ctx.gpr[19];
    const u32 s4 = ctx.gpr[20];
    const u32 s5 = ctx.gpr[21];
    GuestFrame frame(ctx, 0x20u);
    const u32 key = ctx.gpr[5];
    ctx.gpr[20] = key;
    const u32 count = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[18] = count;
    const u32 table = ctx.gpr[4];
    ctx.gpr[19] = table;
    u32 found = 0u;
    if (static_cast<s32>(count) > 0) {
        u32 entry = word(rt, table);
        ctx.gpr[16] = entry;
        u32 index = 0u;
        ctx.gpr[17] = index;
        do {
            ctx.gpr[4] = entry + 0x10u;
            ctx.gpr[5] = key;
            const u32 offset = index << 5;
            ctx.gpr[21] = offset;
            index += 1u;
            ctx.gpr[17] = index;
            call_here(rt, ctx, 0x08B35FD8u);
            if (ctx.gpr[2] == 0u) {
                ctx.gpr[4] = entry;
                call_here(rt, ctx, 0x08AB93B4u);
                found = 1u;
                store8(word(rt, table) + offset + 0x10u, 0u);
                break;
            }
            entry += 0x20u;
            ctx.gpr[16] = entry;
        } while (index != count);
    }
    ctx.gpr[2] = found;
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
    ctx.gpr[20] = s4;
    ctx.gpr[21] = s5;
}
// 0x08AD4FE8 (a0, a1): the module initialiser for (1, 0xFFFF): registers the 2-byte table 0x08C90808 at
// 0x08D40580, then clears 0x08D4056C and the two 0x44-byte entries starting at 0x08D404E4.
void func_08AD4FE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        if (ctx.gpr[4] != ctx.gpr[2]) return;
        ctx.gpr[2] = 0xFFFFu;
        if (ctx.gpr[5] != ctx.gpr[2]) return;
        ctx.gpr[4] = 0x08D40580u;
        ctx.gpr[5] = 0x08C90808u;
        ctx.gpr[6] = 2u;
        call_here(rt, ctx, 0x08B2095Cu);
        const u32 records = 0x08D404E4u;
        const u32 block = 0x08D4056Cu;
        ctx.gpr[4] = 0x08D40000u;
        ctx.gpr[3] = block;
        ctx.gpr[5] = records;
        put(rt, block + 0x10u, 0u);
        ctx.gpr[2] = block;
        ctx.gpr[6] = records;
        put(rt, block, 0u);
        put(rt, block + 4u, 0u);
        put(rt, block + 8u, 0u);
        put(rt, block + 0xCu, 0u);
        do {
            put(rt, ctx.gpr[6], 0u);
            u32 cursor = ctx.gpr[5] + 4u;
            u32 rounds = 4u;
            do {
                rounds -= 1u;
                put(rt, cursor, 0u);
                put(rt, cursor + 4u, 0u);
                put(rt, cursor + 8u, 0u);
                put(rt, cursor + 0xCu, 0u);
                cursor += 0x10u;
            } while (rounds != 0u);
            ctx.gpr[5] += 0x44u;
            ctx.gpr[6] += 0x44u;
        } while (ctx.gpr[5] != ctx.gpr[2]);
    }
}
// 0x08AD9FF0: while word(0x08D405FC) is set it walks the list at 0x08D40604, calling 0x08ADA528 with
// word(node+8) until that link is negative; then 0x08AD85C8 runs on word(0x08D405F8+0x24) and +4..+0x28 clear.
void func_08AD9FF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[18] = 0x08D40000u;
    const u32 head = word(rt, 0x08D405FCu);
    ctx.gpr[2] = head;
    ctx.gpr[17] = 0x08D40000u;
    if (head != 0u) {
        const u32 list = 0x08D40600u;
        ctx.gpr[16] = list;
        for (;;) {
            u32 node = word(rt, list + 4u);
            if (static_cast<s32>(word(rt, node + 8u)) < 0) node = 0u;
            if (node == 0u) break;
            ctx.gpr[4] = word(rt, node + 8u);
            call_here(rt, ctx, 0x08ADA528u);
            ctx.gpr[16] = list;
        }
        const u32 block = list - 4u;
        ctx.gpr[16] = block;
        ctx.gpr[4] = word(rt, block + 0x24u);
        call_here(rt, ctx, 0x08AD85C8u);
        put(rt, 0x08D405FCu, 0u);
        put(rt, block + 0x28u, 0u);
        for (u32 offset = 4u; offset <= 0x24u; offset += 4u) put(rt, block + offset, 0u);
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
// 0x08ADA644 (a0, a1 = step, a2 = round): 0x08AD9E74 looks up a record for 0x08C90C4C; its +0x1C is rounded up
// to a multiple of a1 and +0x20 - the remainder down to a multiple of a2, stored as +0x28/+0x2C/+0x30/+0x34.
void func_08ADA644(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    GuestFrame frame(ctx, 0x10u);
    const u32 step = ctx.gpr[5];
    ctx.gpr[16] = step;
    ctx.gpr[5] = 0x08C90C4Cu;
    const u32 round = ctx.gpr[6];
    ctx.gpr[17] = round;
    call_here(rt, ctx, 0x08AD9E74u);
    const u32 record = ctx.gpr[2];
    ctx.gpr[4] = record;
    if (record != 0u) {
        const u32 offset = word(rt, record + 0x1Cu);
        u32 aligned = offset;
        if (static_cast<s32>(step) > 0) aligned = static_cast<u32>((static_cast<s32>(offset + step - 1u) / static_cast<s32>(step)) * static_cast<s32>(step));
        u32 base = word(rt, record + 0x20u) - (aligned - offset);
        if (static_cast<s32>(round) > 0) base = static_cast<u32>((static_cast<s32>(base) / static_cast<s32>(round)) * static_cast<s32>(round));
        put(rt, record + 0x34u, round);
        put(rt, record + 0x28u, aligned);
        put(rt, record + 0x2Cu, base);
        put(rt, record + 0x30u, step);
        ctx.gpr[2] = base;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// 0x08B0F780 (a0, a1, a2, a3 = out): builds a temporary at sp+0, 0x08B0EA48 makes the object; when non-null its
// +0x7C/+0x98/+0x9C are set and 0x08B0DE3C / 0x08B0EA58 finish it. v0 is +0xB8, negated when +0xA8 is non-zero
// (or -1 without an object); 0x08B0DDF0 releases the temporary.
// 0x08AEDA20 (a0 = an index, a1 = a flag; v0 = the object at 0x08D41AD0's table or 0): a non-negative index below word(0x08D41AD0 + 0x47C) gives
// word(0x08D41AD0 + 0x478) + 0x60B0 * index; when that is not null and its byte +0x3A is zero it is the answer, else 0. With the flag set and bit 0
// of 0x08CDFB3C set, 0x08AD83B8(word(0x08CDFB40), 0x08C91F50, 0x9D4, 0x08C92334) logs that (t0-t3 hold the flag, the index and the caller's
// t2/t3, as the asm copies them).
void func_08AEDA20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4], complain = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 table = 0x08D41AD0u;
    if (static_cast<s32>(index) >= 0 && !(static_cast<s32>(word(rt, table + 0x47Cu) - 0x1u) < static_cast<s32>(index))) {
        const u32 entry = word(rt, table + 0x478u) + index * 0x60B0u;
        if (entry != 0u && load8(entry + 0x3Au) == 0u) {
            ctx.gpr[2] = entry;
            return;
        }
    }
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 0x1u) != 0u)
        call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0x9D4u, 0x08C92334u, complain, index, ctx.gpr[10], ctx.gpr[11]});
    ctx.gpr[2] = 0u;
}
void func_08B0F780(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x120u); G[16] = G[4]; G[4] = frame.at(0u); G[20] = G[6]; G[19] = G[7]; G[18] = G[5]; call_here(rt, ctx, 0x08B0E0CCu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08B0EA48u); G[16] = G[2]; G[4] = G[2]; G[17] = 0xFFFFFFFFu; if (G[2] != 0u) { put(rt, G[2] + 0x7Cu, G[19]); put(rt, G[2] + 0x98u, G[18]); put(rt, G[2] + 0x9Cu, G[20]); call_here(rt, ctx, 0x08B0DE3Cu); G[4] = G[16]; G[3] = word(rt, G[16] + 0xA8u); G[17] = word(rt, G[16] + 0xB8u); G[2] = 0u - G[3]; if (G[3] != 0u) G[17] = G[2]; call_here(rt, ctx, 0x08B0EA58u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0DDF0u); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08B1094C (a1 = a record): the object at record+0x54 answers its vtable method at +8 (a0 = object); a failed call (zero answer)
// or no object sets the record's status +0xA8 to 2 and returns 2. Else, when record+0x7C is zero, the object's +0x2C (filled from
// record+0xB8 when empty) is the argument of 0x08B15490(a0, 1); its non-zero answer is stored at the object's +0x28 with +0x30 = 1,
// otherwise the status is 3. Returns the first non-zero value found (record+0x7C or the object's +0x28), or what was set last.
void func_08B1094C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
    const u32 record = G[5];
    G[17] = record;
    u32 object = 0u;
    bool failed = true;
    const u32 owner = word(rt, record + 0x54u);
    if (owner != 0u) {
        G[4] = owner;
        G[3] = word(rt, owner);
        G[2] = word(rt, G[3] + 0x8u);
        call_here(rt, ctx, G[2]);
        object = G[2];
        G[16] = object;
        failed = object == 0u;
    }
    if (failed) {
        G[2] = 2u;
        put(rt, record + 0xA8u, G[2]);
        return;
    }
    G[2] = word(rt, record + 0x7Cu);
    if (G[2] != 0u) return;
    u32 slot = word(rt, object + 0x2Cu);
    if (slot == 0u) {
        slot = word(rt, record + 0xB8u);
        put(rt, object + 0x2Cu, slot);
    }
    G[2] = word(rt, object + 0x28u);
    if (G[2] != 0u) return;
    G[4] = slot;
    G[5] = 1u;
    call_here(rt, ctx, 0x08B15490u);
    if (G[2] != 0u) {
        put(rt, object + 0x28u, G[2]);
        G[2] = 1u;
        store8(object + 0x30u, G[2]);
    } else {
        G[2] = 3u;
        put(rt, record + 0xA8u, G[2]);
    }
}
// 0x08B11258 (a0 = a value, passed on as a1 to each call): calls 0x08B34888(0x08D47468); then walks the list at word(0x08D47460)
// (node: +0 = object, +8 = next). For each object, its method at +0x1C (a0 = object, a1 = the value) decides: a non-zero answer makes
// the method at +0x28 the result and ends the walk; a list with no such object gives 0. Ends with 0x08B34B24(0x08D47468).
void func_08B11258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0x10u}, {16u, 0x0u}});
    const u32 value = G[4];
    G[18] = value;
    G[4] = 0x08D47468u;
    call_here(rt, ctx, 0x08B34888u);
    G[2] = 0x08D40000u;
    u32 answer = 0u;
    for (u32 node = word(rt, 0x08D47460u); node != 0u; node = word(rt, node + 0x8u)) {
        G[17] = node;
        const u32 object = word(rt, node);
        G[16] = object;
        G[3] = word(rt, object);
        G[2] = word(rt, G[3] + 0x1Cu);
        G[4] = object;
        G[5] = value;
        call_here(rt, ctx, G[2]);
        if (G[2] != 0u) {
            G[3] = word(rt, object);
            G[2] = word(rt, G[3] + 0x28u);
            G[4] = object;
            call_here(rt, ctx, G[2]);
            answer = G[2];
            break;
        }
    }
    G[4] = 0x08D47468u;
    call_here(rt, ctx, 0x08B34B24u);
    G[2] = answer;
}
// 0x08B1B0F4 (a0 = an object): a float ratio. After 0x08B1B000(a0) and 0x08B344E0(a0) and 0x08B3457C(a0) it computes
// f0 = 0x08B6EF68(v0, v1 of the first call) / 0x08B6EF68(word(obj+0x30), word(obj+0x34)) when word(obj+0x34) > 0, or when it is 0
// and word(obj+0x30) is not 0; otherwise f0 = 0. (The first divisor is taken as the asm does, with a1 = the second value.)
void func_08B1B0F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[16] = G[4]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); call_here(rt, ctx, 0x08B1B000u); G[4] = G[16]; G[18] = G[2]; G[19] = G[3]; call_here(rt, ctx, 0x08B344E0u); G[21] = word(rt, G[16] + 0x34u); G[4] = G[16]; G[20] = word(rt, G[16] + 0x30u); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[18]; G[5] = G[19]; bool calc = true; if (static_cast<std::int32_t>(G[21]) <= 0) { ctx.fpr[0] = 0.0f; if (G[21] != 0u || G[20] == 0u) calc = false; } if (calc) { call_here(rt, ctx, 0x08B6EF68u); ctx.fpr[20] = ctx.fpr[0]; G[4] = G[20]; G[5] = G[21]; call_here(rt, ctx, 0x08B6EF68u); ctx.fpr[0] = ctx.fpr[20] / ctx.fpr[0]; } ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// 0x08B23E50 (a0 = a value, kept as a1): calls 0x08B344E0(0x08D68C98) and 0x08B2E05C(0x08D68C98) first (the answer of the
// second is kept as a2, its v1 as a3). Then walks the list at word(0x08D68C90) (node: +0 = object, +8 = next): 0x08B23DA8(object, a1, a2, a3)
// for each; the first non-zero answer ends the walk with 1; an empty or exhausted list gives 0. Ends with 0x08B3457C(0x08D68C98).
void func_08B23E50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {17u, 0x4u}, {31u, 0x14u}, {19u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
    const u32 value = G[4];
    G[17] = value;
    G[20] = 0x08D70000u;
    G[4] = 0x08D68C98u;
    call_here(rt, ctx, 0x08B344E0u);
    call_here(rt, ctx, 0x08B2E05Cu);
    G[18] = G[2];
    G[19] = G[3];
    G[2] = 0x08D70000u;
    u32 answer = 0u;
    for (u32 node = word(rt, 0x08D68C90u); node != 0u; node = word(rt, node + 0x8u)) {
        G[16] = node;
        G[4] = word(rt, node);
        G[5] = value;
        G[6] = G[18];
        G[7] = G[19];
        call_here(rt, ctx, 0x08B23DA8u);
        if (G[2] != 0u) {
            answer = 1u;
            break;
        }
    }
    G[4] = 0x08D68C98u;
    call_here(rt, ctx, 0x08B3457Cu);
    G[2] = answer;
}
// 0x08B26E14 (a0 = a table base, a1 = an index (x16 bytes), a2 = a value): reads the entry's signed half +8, then stores a2 as its
// half +0xE. Each signed half of the entry (+8, then +0xA) that is >= 0 is a child index: the function calls itself on it with a2 + 1
// and the child's answer replaces the running value (unsigned max of the two). Returns that maximum.
void func_08B26E14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[5] <<= 4; G[20] = G[4]; G[19] = G[6] + 1u; G[18] = G[6]; G[17] = G[5] + G[4]; G[16] = G[6]; G[2] = sext(load16(G[17] + 8u), 16); store16(G[17] + 0xEu, G[6]); G[6] = G[19]; G[5] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B26E14u); G[18] = G[2]; } G[2] = sext(load16(G[17] + 0xAu), 16); G[4] = G[20]; G[6] = G[19]; G[5] = G[2]; G[3] = G[16]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B26E14u); G[3] = G[2]; } G[2] = G[18] < G[3] ? 1u : 0u; if (G[2] != 0u) G[18] = G[3]; G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B28524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 4u); G[18] = G[4]; bool fin = true; if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x08B28470u); G[3] = 1u; if (G[2] != 0u) fin = false; else { G[2] = word(rt, G[18] + 4u); G[3] = 0xFFFFu; if (static_cast<std::int32_t>(G[2]) > 0) { G[2] = word(rt, G[18] + 0x64u); G[2] = G[3] < G[2] ? 1u : 0u; G[4] = G[18]; if (G[2] != 0u) { put(rt, G[18] + 0x64u, G[3]); G[17] = 0x8000u; store8(G[18] + 0x58u, 0u); call_here(rt, ctx, 0x08B272A0u); G[2] = word(rt, G[18] + 0x5Cu); G[16] = G[2] + 0x7FFFu; do { G[5] = load8(G[16]); G[4] = G[18]; G[17] -= 1u; call_here(rt, ctx, 0x08B272D4u); G[16] += 1u; } while (G[17] != 0u); } } } } if (fin) { G[4] = G[18]; call_here(rt, ctx, 0x08B279BCu); G[3] = G[2]; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B2D4E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = 0x08CB541Cu; G[5] = 0u; G[6] = 0u; G[17] = 0x08D70000u; put(rt, 0x08D68CFCu, 0u); call_here(rt, ctx, 0x08C7B150u); G[6] = 0x08D68D00u; G[4] = 0x08CB5400u; G[16] = G[2]; G[5] = 0x40u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = 1u; put(rt, 0x08D68CFCu, G[2]); call_here(rt, ctx, 0x08C7B150u); G[16] = G[2]; G[4] = 0x1CBu; bool fail = static_cast<std::int32_t>(G[2]) < 0; if (!fail) { G[2] = 2u; put(rt, 0x08D68CFCu, G[2]); call_here(rt, ctx, 0x08C7B148u); G[16] = G[2]; fail = static_cast<std::int32_t>(G[2]) < 0; if (!fail) { G[2] = 3u; put(rt, 0x08D68CFCu, G[2]); } } if (fail) call_here(rt, ctx, 0x08B2D45Cu); } G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// 08B2F8A4 (a0 = an object, a2 = a dest): 08B2F854 looks the piece up; when it exists, the object's 0x8FC vector is
// locked (08B344E0), the piece's 0x1A0 bytes are copied after its two-word header, the trailing pair is written to the
// dest and the vector is released (08B3457C). v0 is 1 when the copy happened, 0 otherwise.
void func_08B2F8A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = ctx.gpr[4];
        const u32 dest = ctx.gpr[6];
        u32 result = 0u;
        ctx.gpr[18] = dest;
        ctx.gpr[17] = object;
        call_here(rt, ctx, 0x08B2F854u);
        const u32 piece = ctx.gpr[2];
        ctx.gpr[16] = piece;
        ctx.gpr[2] = 0u;
        if (piece != 0u) {
            const u32 vector = object + 0x8FCu;
            ctx.gpr[17] = vector;
            ctx.gpr[4] = vector;
            call_here(rt, ctx, 0x08B344E0u);
            u32 read = piece;
            u32 write = dest;
            u32 last = 0u;
            const u32 bound = piece + 0x1A0u;
            do {
                const u32 w0 = word(rt, read);
                const u32 w1 = word(rt, read + 4u);
                const u32 w2 = word(rt, read + 8u);
                last = word(rt, read + 0xCu);
                read += 0x10u;
                write += 0x10u;
                put(rt, write - 0x10u, w0);
                put(rt, write - 0xCu, w1);
                put(rt, write - 8u, w2);
                put(rt, write - 4u, last);
            } while (read != bound);
            ctx.gpr[2] = word(rt, read + 4u);
            ctx.gpr[3] = word(rt, read);
            ctx.gpr[4] = vector;
            ctx.gpr[5] = last;
            ctx.gpr[6] = write;
            ctx.gpr[7] = read;
            ctx.gpr[8] = bound;
            put(rt, write + 4u, ctx.gpr[2]);
            put(rt, write, ctx.gpr[3]);
            call_here(rt, ctx, 0x08B3457Cu);
            result = 1u;
        }
        ctx.gpr[2] = result;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
// 0x08B37D8C (a0 = an object, a1 = a bit holder): for each index below word(obj+0x10), when bit `index` is set in the byte at
// word(a1) + index/8 (the bit as the asm reads it for negative indices too), 0x08B37C24(obj, a1, index) runs. The count is read again
// after each such call.
void func_08B37D8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}, {16u, 0x0u}});
    const u32 object = G[4];
    const u32 bits = G[5];
    G[17] = object;
    G[18] = bits;
    s32 count = static_cast<s32>(word(rt, object + 0x10u));
    for (s32 index = 0; index < count; ++index) {
        G[16] = static_cast<u32>(index);
        const s32 adjust = index < 0 ? 7 : 0;
        const s32 byte_offset = (index < 0 ? index + 7 : index) >> 3;
        const u32 byte = load8(word(rt, bits) + static_cast<u32>(byte_offset));
        const s32 shift = ((index + adjust) & 7) - adjust;
        const bool set = ((static_cast<s32>(byte) >> (shift & 31)) & 1) != 0;
        if (set) {
            G[4] = object;
            G[5] = bits;
            G[6] = static_cast<u32>(index);
            call_here(rt, ctx, 0x08B37C24u);
            count = static_cast<s32>(word(rt, object + 0x10u));
        }
        G[2] = index + 1 < count ? 1u : 0u; // the loop test is what v0 holds after it
    }
}
// 0x08B4B7B4 (a0 = out, a1 = A, a2 = B; four floats each at +0, +4, +8, +0xC): the four-component product of A and B, arithmetic
// only (what it means is not known):
//   out[0] = Bw*A0 + Aw*B0 - B4*A8 + A4*B8     out[4]  = Bw*A4 + Aw*B4 + B0*A8 - A0*B8
//   out[8] = A0*B4 - B0*A4 + Bw*A8 + Aw*B8     out[12] = Bw*Aw - A0*B0 - B4*A4 - A8*B8
void func_08B4B7B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float a0 = float_at(rt, G[5]);
    const float a4 = float_at(rt, G[5] + 4u);
    const float a8 = float_at(rt, G[5] + 8u);
    const float aw = float_at(rt, G[5] + 0xCu);
    const float b0 = float_at(rt, G[6]);
    const float b4 = float_at(rt, G[6] + 4u);
    const float b8 = float_at(rt, G[6] + 8u);
    const float bw = float_at(rt, G[6] + 0xCu);
    float x = psp_mul(bw, a0);
    x = x + psp_mul(aw, b0);
    x = x - psp_mul(b4, a8);
    x = x + psp_mul(a4, b8);
    float y = psp_mul(bw, a4);
    y = y + psp_mul(aw, b4);
    y = y + psp_mul(b0, a8);
    y = y - psp_mul(a0, b8);
    float z = psp_mul(a0, b4);
    z = z - psp_mul(b0, a4);
    z = z + psp_mul(bw, a8);
    z = z + psp_mul(aw, b8);
    float w = psp_mul(bw, aw);
    w = w - psp_mul(a0, b0);
    w = w - psp_mul(b4, a4);
    w = w - psp_mul(a8, b8);
    put_float(rt, G[4], x);
    put_float(rt, G[4] + 4u, y);
    put_float(rt, G[4] + 8u, z);
    put_float(rt, G[4] + 0xCu, w);
}
// 08B9E3B8: the one-shot initialiser guarded by the byte at 0x08D75680 (08B6441C claims it, 08B64494 releases
// it): 08B9E208's answer becomes the new 08B9BCB8 object's +0x30, its +8 is 0x08CA0148, 08B9BDE0's answer its +0x2C,
// and a second 08B9BCB8 result goes to 08B18DFC. A claimed or already-initialised guard returns at once.
void func_08B9E3B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 guard = 0x08D75680u;
        ctx.gpr[2] = 0x08D70000u;
        ctx.gpr[18] = guard;
        ctx.gpr[3] = sext(load8(guard), 8);
        ctx.gpr[4] = guard;
        if (ctx.gpr[3] == 0u) {
            call_here(rt, ctx, 0x08B6441Cu);
            if (ctx.gpr[2] != 0u) {
                call_here(rt, ctx, 0x08B9E208u);
                const u32 first = ctx.gpr[2];
                ctx.gpr[17] = first;
                call_here(rt, ctx, 0x08B9BCB8u);
                const u32 object = ctx.gpr[2];
                ctx.gpr[16] = object;
                call_here(rt, ctx, 0x08B9BDE0u);
                ctx.gpr[3] = 0x08CA0148u;
                put(rt, object + 0x30u, first);
                put(rt, object + 8u, ctx.gpr[3]);
                put(rt, object + 0x2Cu, ctx.gpr[2]);
                call_here(rt, ctx, 0x08B9BCB8u);
                ctx.gpr[4] = ctx.gpr[2];
                call_here(rt, ctx, 0x08B18DFCu);
                ctx.gpr[4] = guard;
                tail = true;
            }
        }
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    if (tail) jump(ctx, 0x08B64494u);
}
// 08BBD828 (a0 = self, a1, a2 = an object): when self's +4 object has no +0x2C (08906398 also answering 0), 08B35FD8
// is asked whether a1 names the 0x08CA0DBC entry; if not, a2's vtable's 0xC method runs (a1 = word(0x08CA0000+0x48's
// +0x18*...) with a2 = 0) and the answer is 1. Every other path answers 0.
void func_08BBD828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 name = ctx.gpr[5];
        const u32 object = ctx.gpr[6];
        ctx.gpr[18] = object;
        ctx.gpr[17] = name;
        ctx.gpr[16] = self;
        ctx.gpr[3] = word(rt, self + 4u);
        ctx.gpr[4] = self + 0x34u;
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x2Cu);
        ctx.gpr[5] = 0x08CA0000u;
        bool go = true;
        if (ctx.gpr[2] == 0u) {
            call_here(rt, ctx, 0x08906398u);
            ctx.gpr[5] = 0x08CA0000u;
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[2] = 0u;
                go = false;
            }
        }
        if (go) {
            ctx.gpr[4] = name;
            ctx.gpr[5] = 0x08CA0DBCu;
            call_here(rt, ctx, 0x08B35FD8u);
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[2] = 0u;
            } else {
                const u32 source = word(rt, self + 0x18u);
                const u32 vtable = word(rt, object);
                ctx.gpr[5] = source;
                ctx.gpr[7] = vtable;
                ctx.gpr[4] = object;
                ctx.gpr[2] = word(rt, source + 0x48u);
                ctx.gpr[3] = word(rt, vtable + 0xCu);
                ctx.gpr[6] = 0u;
                ctx.gpr[5] = word(rt, ctx.gpr[2] + 0x18u);
                call_here(rt, ctx, ctx.gpr[3]);
                ctx.gpr[2] = 1u;
            }
        }
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
void func_08C0E054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = G[4]; G[17] = G[6]; if (G[4] != G[5]) { do { G[16] = word(rt, G[18] + 4u); G[2] = word(rt, G[18]); put(rt, G[17] + 4u, 0u); G[4] = 0x10u; G[16] -= G[2]; G[16] &= ~0x1Fu; G[5] = G[16]; put(rt, G[17], 0u); put(rt, G[17] + 8u, 0u); call_here(rt, ctx, 0x08B35840u); G[16] = G[2] + G[16]; put(rt, G[17], G[2]); G[6] = G[2]; G[7] = frame.at(0u); put(rt, G[17] + 4u, G[2]); G[4] = word(rt, G[18]); G[5] = word(rt, G[18] + 4u); put(rt, G[17] + 8u, G[16]); G[18] += 0xCu; call_here(rt, ctx, 0x08C0D7F8u); put(rt, G[17] + 4u, G[2]); G[17] += 0xCu; } while (G[19] != G[18]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 08C1B60C (a0 = a 0x100-byte ring record, a1 = source, a2 = count): copies at most `count` bytes, limited to the
// space left (0x100 - word(a0+0xC)), into the buffer at a0+0x10 from the offset word(a0+4), wrapping at 0x100; the
// offset and the fill counter are updated and the number of bytes copied answers.
void func_08C1B60C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    u32 source = ctx.gpr[5];
    const u32 count = word(rt, base + 0xCu);
    const u32 space = 0x100u - count;
    const u32 limit = ctx.gpr[6] < space ? ctx.gpr[6] : space;
    ctx.gpr[7] = limit;
    ctx.gpr[10] = limit;
    ctx.gpr[9] = 0u;
    ctx.gpr[2] = limit;
    if (limit == 0u) return;
    const u32 offset = word(rt, base + 4u);
    u32 remaining = limit + offset;
    u32 write = base + 0x10u + offset;
    if (remaining >= 0x100u) {
        const u32 to_end = 0x100u - offset;
        for (u32 i = 0u; i != to_end; ++i) {
            store8(write, load8(source));
            source += 1u;
            write += 1u;
        }
        remaining -= 0x100u;
        write = base + 0x10u;
        if (remaining != 0u) {
            for (u32 i = 0u; i != remaining; ++i) {
                store8(write, load8(source));
                source += 1u;
                write += 1u;
            }
        }
    } else {
        for (u32 i = 0u; i != limit; ++i) {
            store8(write, load8(source));
            source += 1u;
            write += 1u;
        }
    }
    ctx.gpr[2] = word(rt, base + 0xCu);
    put(rt, base + 4u, remaining);
    ctx.gpr[2] = limit + ctx.gpr[2];
    put(rt, base + 0xCu, ctx.gpr[2]);
    ctx.gpr[2] = limit;
}
// 08C49480 (a0..a1 = a halfword range, a2 = the two words passed on the stack): while the range holds at least two
// elements, the first halfword replaces the last and 08C4935C sifts the range (a0, a1 = 0, a2 = half the remaining
// count, a3 = the last halfword, t0 = the stack pair).
void func_08C49480(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 s3 = ctx.gpr[19];
    const u32 s4 = ctx.gpr[20];
    const u32 s5 = ctx.gpr[21];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 begin = ctx.gpr[4];
        const u32 end = ctx.gpr[5];
        const u32 first = word(rt, ctx.gpr[6]);
        const u32 second = word(rt, ctx.gpr[6] + 4u);
        u32 span = end - begin;
        ctx.gpr[16] = span;
        ctx.gpr[19] = begin;
        ctx.gpr[18] = end;
        ctx.gpr[21] = first;
        ctx.gpr[20] = second;
        u32 small = static_cast<s32>(sra(span, 1)) < 2 ? 1u : 0u;
        ctx.gpr[2] = small;
        if (small == 0u) {
            u32 rest = span - 2u;
            ctx.gpr[17] = rest;
            do {
                const u32 top = load16(begin);
                ctx.gpr[18] -= 2u;
                const u32 last = sext(load16(ctx.gpr[18]), 16);
                span = sra(rest, 1);
                put(rt, frame.at(4u), second);
                ctx.gpr[6] = span;
                ctx.gpr[4] = begin;
                put(rt, frame.at(0u), first);
                ctx.gpr[7] = last;
                ctx.gpr[5] = 0u;
                ctx.gpr[8] = frame.at(0u);
                store16(ctx.gpr[18], top);
                small = static_cast<s32>(span) < 2 ? 1u : 0u;
                ctx.gpr[16] = small;
                ctx.gpr[17] = rest;
                call_here(rt, ctx, 0x08C4935Cu);
                rest -= 2u;
            } while (small == 0u);
        }
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
    ctx.gpr[20] = s4;
    ctx.gpr[21] = s5;
}
// 0x08C565F4 (a0 = an object): calls 0x08C55FDC(&flag, object, 1). When the flag byte is set and the object's sub-object at
// +0x78 (found through the vtable's -0xC offset) is not null, its method at +0x18 answers; an answer other than -1 gives 0, and -1
// calls 0x08C54CFC(base, word(base+0x14) | 1) on the object's base and returns -1. Every other path returns -1.
void func_08C565F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[5] = G[4]; G[6] = 1u; G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); G[5] = 0xFFFFFFFFu; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] - 0xCu); G[2] = G[16] + G[2]; G[4] = word(rt, G[2] + 0x78u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[3] = 0xFFFFFFFFu; G[5] = 0u; if (G[2] == G[3]) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 1u; call_here(rt, ctx, 0x08C54CFCu); G[5] = 0xFFFFFFFFu; } } } G[2] = G[5]; } G[16] = s0; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_206
} // namespace gt::game

#define HOT206(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_206::name, gt::ReturnKind::kind)
// HOT206(0x08937BFCu, func_08937BFC, Word);  // no comparable synthetic case yet
HOT206(0x08A1C94Cu, func_08A1C94C, Word);
// HOT206(0x08A5E294u, func_08A5E294, Word);  // no comparable synthetic case yet
// HOT206(0x08A8B224u, func_08A8B224, Word);  // no comparable synthetic case yet
HOT206(0x08B7780Cu, func_08B7780C, Word);
// HOT206(0x08B854DCu, func_08B854DC, Word);  // no comparable synthetic case yet
HOT206(0x08BBD2DCu, func_08BBD2DC, Word);
// HOT206(0x08C3216Cu, func_08C3216C, Word);  // no comparable synthetic case yet
// HOT206(0x08A8B2C8u, func_08A8B2C8, Word);  // no comparable synthetic case yet
// HOT206(0x08A8B36Cu, func_08A8B36C, Word);  // no comparable synthetic case yet
// HOT206(0x08A8B5D4u, func_08A8B5D4, Word);  // no comparable synthetic case yet
// HOT206(0x08C322ACu, func_08C322AC, Word);  // no comparable synthetic case yet
// HOT206(0x08C3253Cu, func_08C3253C, Word);  // no comparable synthetic case yet
// HOT206(0x08937EBCu, func_08937EBC, Word);  // no comparable synthetic case yet
HOT206(0x08A37B88u, func_08A37B88, Word);
// HOT206(0x08A8350Cu, func_08A8350C, Word);  // no comparable synthetic case yet
HOT206(0x08B778B0u, func_08B778B0, Word);
// HOT206(0x08B94288u, func_08B94288, Word);  // no comparable synthetic case yet
HOT206(0x08C19348u, func_08C19348, Word);
HOT206(0x0880461Cu, func_0880461C, Word);
HOT206(0x0881BDD8u, func_0881BDD8, Word);
HOT206(0x0882B31Cu, func_0882B31C, Word);
// HOT206(0x08833954u, func_08833954, Word);  // no comparable synthetic case yet
HOT206(0x0885D720u, func_0885D720, Word);
HOT206(0x0886B9ACu, func_0886B9AC, Word);
// HOT206(0x0887F458u, func_0887F458, Word);  // no comparable synthetic case yet
HOT206(0x08880874u, func_08880874, Word);
HOT206(0x08891854u, func_08891854, Word);
// HOT206(0x088B4894u, func_088B4894, Word);  // no comparable synthetic case yet
HOT206(0x088B6908u, func_088B6908, Word);
HOT206(0x088DD8E0u, func_088DD8E0, Word);
HOT206(0x088DEC58u, func_088DEC58, Word);
// HOT206(0x088EB7C4u, func_088EB7C4, Word);  // no comparable synthetic case yet
// HOT206(0x088EC328u, func_088EC328, Word);  // no comparable synthetic case yet
HOT206(0x088ED4BCu, func_088ED4BC, Word);
HOT206(0x08901498u, func_08901498, Word);
// HOT206(0x0891AB20u, func_0891AB20, Word);  // no comparable synthetic case yet
HOT206(0x08929FD8u, func_08929FD8, Word);
HOT206(0x0894DCF8u, func_0894DCF8, Word);
HOT206(0x0897F134u, func_0897F134, Word);
HOT206(0x089BFCA8u, func_089BFCA8, Word);
HOT206(0x089E0F48u, func_089E0F48, Word);
HOT206(0x08A06ED8u, func_08A06ED8, Word);
// HOT206(0x08A22210u, func_08A22210, Word);  // no comparable synthetic case yet
HOT206(0x08A38A70u, func_08A38A70, Word);
// HOT206(0x08A69E50u, func_08A69E50, Word);  // no comparable synthetic case yet
// HOT206(0x08A69F94u, func_08A69F94, Word);  // no comparable synthetic case yet
// HOT206(0x08A6A0D8u, func_08A6A0D8, Word);  // no comparable synthetic case yet
// HOT206(0x08A8B858u, func_08A8B858, Word);  // no comparable synthetic case yet
HOT206(0x08A9AA30u, func_08A9AA30, Word);
HOT206(0x08AB70ECu, func_08AB70EC, Word);
// HOT206(0x08AC36E0u, func_08AC36E0, Word);  // no comparable synthetic case yet
HOT206(0x08AC6F3Cu, func_08AC6F3C, Float);
// HOT206(0x08AC7384u, func_08AC7384, Word);  // no comparable synthetic case yet
HOT206(0x08AC899Cu, func_08AC899C, Word);
HOT206(0x08ACD404u, func_08ACD404, Word);
HOT206(0x08AD343Cu, func_08AD343C, Word);
HOT206(0x08AD4FE8u, func_08AD4FE8, Word);
HOT206(0x08AD9FF0u, func_08AD9FF0, Word);
HOT206(0x08ADA644u, func_08ADA644, Word);
HOT206(0x08AEDA20u, func_08AEDA20, Word);
HOT206(0x08B0F780u, func_08B0F780, Word);
HOT206(0x08B1094Cu, func_08B1094C, Word);
HOT206(0x08B11258u, func_08B11258, Word);
HOT206(0x08B1B0F4u, func_08B1B0F4, Float);
HOT206(0x08B23E50u, func_08B23E50, Word);
// HOT206(0x08B26E14u, func_08B26E14, Word);  // no comparable synthetic case yet
// HOT206(0x08B28524u, func_08B28524, Word);  // no comparable synthetic case yet
// HOT206(0x08B2D4E0u, func_08B2D4E0, Word);  // no comparable synthetic case yet
HOT206(0x08B2F8A4u, func_08B2F8A4, Word);
HOT206(0x08B37D8Cu, func_08B37D8C, Word);
HOT206(0x08B4B7B4u, func_08B4B7B4, Word);
HOT206(0x08B9E3B8u, func_08B9E3B8, Word);
HOT206(0x08BBD828u, func_08BBD828, Word);
// HOT206(0x08C0E054u, func_08C0E054, Word);  // no comparable synthetic case yet
HOT206(0x08C1B60Cu, func_08C1B60C, Word);
HOT206(0x08C49480u, func_08C49480, Word);
HOT206(0x08C565F4u, func_08C565F4, Word);
