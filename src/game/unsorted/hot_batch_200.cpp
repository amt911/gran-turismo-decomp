// Hot batch 200: thirty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_200 {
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
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Binary search over 8-byte records [a0, a1) for the first one that `0x08B35FD8` does not order before the key at *a2 (the byte a3 is
// parked in the frame); `key_first` swaps the compare's arguments and the sense (advance past records the key is not before).
// v0 = the record found.
void search_records(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool key_first) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 key_at = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    u32 first = begin;
    rt.memory().store8(frame.at(0u), static_cast<std::uint8_t>(ctx.gpr[7]));
    if (static_cast<s32>(count) > 0) {
        const u32 key = word(rt, key_at);
        u32 half = static_cast<u32>(static_cast<s32>(count) >> 1);
        do {
            const u32 middle = (half << 3) + first;
            const u32 order = key_first ? call(rt, ctx, 0x08B35FD8u, {key, word(rt, middle)})
                                        : call(rt, ctx, 0x08B35FD8u, {word(rt, middle), key});
            const u32 rest = count - half;
            count = half;
            const bool advance = key_first ? static_cast<s32>(order) >= 0 : static_cast<s32>(order) < 0;
            if (advance) {
                first = middle + 8u;
                count = rest - 1u;
            }
            half = static_cast<u32>(static_cast<s32>(count) >> 1);
        } while (static_cast<s32>(count) > 0);
    }
    ctx.gpr[2] = first;
}

// A function-local static, guarded by the flag byte at `flag`: 0x08B6441C(flag) says whether this call constructs it; the object at
// `object` is built by `construct(object, klass, size)`, gets `vtable`, is registered by 0x08B9D88C, and 0x08B64494(flag) ends the guard.
void construct_once(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 flag, u32 object, u32 klass, u32 size, u32 construct,
                    u32 vtable) {
    bool end_guard = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 guard = sext(rt.memory().load8(flag), 8);
        ctx.gpr[2] = 0x08D70000u;
        ctx.gpr[3] = guard;
        ctx.gpr[4] = flag;
        if (guard == 0u) {
            const u32 acquired = call(rt, ctx, 0x08B6441Cu, {flag});
            ctx.gpr[3] = object;
            if (acquired != 0u) {
                ctx.gpr[4] = object;
                ctx.gpr[5] = klass;
                ctx.gpr[6] = size;
                if (object != 0u) {
                    call(rt, ctx, construct, {object, klass, size});
                    ctx.gpr[2] = vtable;
                    put(rt, object, vtable);
                    call(rt, ctx, 0x08B9D88Cu, {object, klass, size});
                }
                ctx.gpr[4] = flag;
                end_guard = true;
            }
        }
    }
    if (end_guard) tail_call(ctx, 0x08B64494u, {flag});
}
// a0 = self: when the virtual at +0x28 answers 0 the result is `fallback(self, self)`, else a handle is built in the frame
// (0x08A56884(frame, self)), the object at its address (0x08A5BB7C reports a null one) answers its virtual `slot`, and the handle is
// released (0x08A5B9EC); the result is that answer.
void answer_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 fallback, u32 slot) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 available = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x28u), {self});
    ctx.gpr[5] = self;
    ctx.gpr[4] = frame.at(0u);
    u32 result;
    if (available == 0u) {
        ctx.gpr[4] = self;
        result = call(rt, ctx, fallback, {self, self});
    } else {
        call(rt, ctx, 0x08A56884u, {frame.at(0u), self});
        const u32 object = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CAF778u;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF778u});
        result = call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object});
        ctx.gpr[4] = frame.at(0u);
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    ctx.gpr[2] = result;
}
// Under the lock 0x08CF575C: whether 0 <= a1 < 0x089E6B00(a0) and a flag of the record 0x089E5A1C(a0, a1) (the bits of `mask` in the word
// at +0x20) is set; v0 = 1 or 0. The lock is released with 0x08B3457C(lock).
void record_flag_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 mask) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {0x08CF575Cu});
    ctx.gpr[4] = self;
    bool set = false;
    if (static_cast<s32>(index) >= 0) {
        const u32 count = call(rt, ctx, 0x089E6B00u, {self});
        const bool inside = static_cast<s32>(index) < static_cast<s32>(count);
        ctx.gpr[2] = inside ? 1u : 0u;
        ctx.gpr[4] = self;
        ctx.gpr[5] = index;
        if (inside) {
            const u32 record = call(rt, ctx, 0x089E5A1Cu, {self, index});
            const u32 bits = word(rt, record + 0x20u) & mask;
            ctx.gpr[2] = mask;
            ctx.gpr[3] = bits;
            set = bits != 0u;
        }
    }
    ctx.gpr[4] = 0x08CF575Cu;
    call(rt, ctx, 0x08B3457Cu, {0x08CF575Cu});
    ctx.gpr[2] = set ? 1u : 0u;
}
} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08A57034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_virtual(rt, ctx, 0x08A76DA8u, 0x30u);
}
void func_08BDA464(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    search_records(rt, ctx, false);
}
void func_08BA2D18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_once(rt, ctx, 0x08D75410u, 0x08D75CF8u, 0x08CA024Cu, 0x70u, 0x08BA2CD4u, 0x08CC0B30u);
}
void func_089E6C80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    record_flag_set(rt, ctx, 0x100000u);
}
void func_08C1C42C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08C1B7ACu); G[5] = G[16]; G[4] = G[19]; G[18] = G[2]; call_here(rt, ctx, 0x08C1BC9Cu); G[17] = G[2]; G[16] = 0u; if (G[18] != G[2]) { G[2] = G[18]; do { G[4] = G[2]; call_here(rt, ctx, 0x08B5F100u); G[16] += 1u; } while (G[2] != G[17]); } G[4] = G[19]; G[5] = G[18]; G[6] = G[17]; put(rt, frame.at(0u), G[18]); put(rt, frame.at(4u), G[17]); call_here(rt, ctx, 0x08C1C304u); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08979910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08978000u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA2F94u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA2F84u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x089798C0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_0896DA20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x08969244u); G[4] = 0x08CA2880u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08965BCCu); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088258D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885BDA8u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BE8FA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_089BFEF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x089BEE4Cu); G[4] = 0x08CA5EB4u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089BF1B0u); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A570C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_virtual(rt, ctx, 0x08A76DB0u, 0x34u);
}
void func_08A5714C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_virtual(rt, ctx, 0x08A76DB8u, 0x38u);
}
void func_08A571D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_virtual(rt, ctx, 0x08A76DC0u, 0x3Cu);
}
void func_08A57304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_virtual(rt, ctx, 0x08A76DD4u, 0x44u);
}
void func_08A57390(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_virtual(rt, ctx, 0x08A76DDCu, 0x48u);
}
void func_08A5741C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_virtual(rt, ctx, 0x08A76DE4u, 0x4Cu);
}
void func_08C3FDC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    search_records(rt, ctx, false);
}
void func_08C40B10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    search_records(rt, ctx, false);
}
void func_08C40C04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    search_records(rt, ctx, false);
}
void func_08C40CF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    search_records(rt, ctx, false);
}
void func_08C42398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    search_records(rt, ctx, false);
}
void func_08BA2E08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_once(rt, ctx, 0x08D75418u, 0x08D75D08u, 0x08CA0264u, 0x6Cu, 0x08BA2DC4u, 0x08CC0AE0u);
}
void func_08BA2EF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_once(rt, ctx, 0x08D75420u, 0x08D75D18u, 0x08CA0278u, 0x68u, 0x08BA2EB4u, 0x08CC0A90u);
}
void func_08BA2FE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_once(rt, ctx, 0x08D75428u, 0x08D75D28u, 0x08CA0290u, 0x64u, 0x08BA2FA4u, 0x08CC0A40u);
}
void func_08BA30D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    construct_once(rt, ctx, 0x08D75430u, 0x08D75D38u, 0x08CA029Cu, 0x60u, 0x08BA3094u, 0x08CC09F0u);
}
void func_089E6E60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    record_flag_set(rt, ctx, 0x80000u);
}
void func_089E7340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    record_flag_set(rt, ctx, 0x40000u);
}
void func_089E7520(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    record_flag_set(rt, ctx, 0x20000u);
}
void func_089E7700(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    record_flag_set(rt, ctx, 0x10000u);
}
void func_08C1C5E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08C1BAF8u); G[5] = G[16]; G[4] = G[19]; G[18] = G[2]; call_here(rt, ctx, 0x08C1BA58u); G[17] = G[2]; G[16] = 0u; if (G[18] != G[2]) { G[2] = G[18]; do { G[4] = G[2]; call_here(rt, ctx, 0x08B5F100u); G[16] += 1u; } while (G[2] != G[17]); } G[4] = G[19]; G[5] = G[18]; G[6] = G[17]; put(rt, frame.at(0u), G[18]); put(rt, frame.at(4u), G[17]); call_here(rt, ctx, 0x08C1C4B8u); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C2973C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08C287ACu); G[5] = G[16]; G[4] = G[19]; G[18] = G[2]; call_here(rt, ctx, 0x08C295D0u); G[17] = G[2]; G[16] = 0u; if (G[18] != G[2]) { G[2] = G[18]; do { G[4] = G[2]; call_here(rt, ctx, 0x08B5F100u); G[16] += 1u; } while (G[2] != G[17]); } G[4] = G[19]; G[5] = G[18]; G[6] = G[17]; put(rt, frame.at(0u), G[18]); put(rt, frame.at(4u), G[17]); call_here(rt, ctx, 0x08C286C4u); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C2BE98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08C2B064u); G[5] = G[16]; G[4] = G[19]; G[18] = G[2]; call_here(rt, ctx, 0x08C2B09Cu); G[17] = G[2]; G[16] = 0u; if (G[18] != G[2]) { G[2] = G[18]; do { G[4] = G[2]; call_here(rt, ctx, 0x08B5F100u); G[16] += 1u; } while (G[2] != G[17]); } G[4] = G[19]; G[5] = G[18]; G[6] = G[17]; put(rt, frame.at(0u), G[18]); put(rt, frame.at(4u), G[17]); call_here(rt, ctx, 0x08C2BD64u); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0898991C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x089896CCu); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA39F0u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA39E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x089894E4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_089BF78C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x089BEE4Cu); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA5EB4u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA5E6Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x089BF71Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_08A23E10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A23C8Cu); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CAACE0u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CAACC8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A23A1Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_0896DAAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x08969244u); G[4] = 0x08CA2880u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08968A98u); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0896DB38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x08969244u); G[4] = 0x08CA2880u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08968770u); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089BDF0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089BB3A8u); G[4] = 0x08CA5CB0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089BD4DCu); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x089A32B4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0882629C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885BCC0u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08826328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885BD24u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088263B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885BD30u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BFDF44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08BFF240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_089BFF7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x089BEE4Cu); G[4] = 0x08CA5EB4u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089BF228u); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089C0008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x089BEE4Cu); G[4] = 0x08CA5EB4u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089BF2A0u); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08808948(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = 0x1Cu; G[17] = G[5]; G[5] = 4u; G[18] = G[6]; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CB8BD8u; put(rt, G[16], G[2]); G[5] = G[17]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A80FA4u); G[5] = G[18]; G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08A983E8u); G[4] = G[19]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0880C020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x30u; G[17] = G[4]; call_here(rt, ctx, 0x08B344E0u); G[4] = frame.at(0u); G[5] = 0x08CF6ED8u; G[16] = G[17] + 0x208u; call_here(rt, ctx, 0x08A76AACu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); put(rt, G[17] + 0x200u, 0u); G[5] = frame.at(4u); G[4] = G[18]; put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); call_here(rt, ctx, 0x0886924Cu); G[4] = G[18]; call_here(rt, ctx, 0x088691D8u); G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0881D908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x0881BD98u); G[4] = 0x08C98F48u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = word(rt, G[16]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088407D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); G[4] = 0x08C9BD48u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = 4u; G[4] = 0u; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08B29E88u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_088669F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; if (G[4] == G[2]) { G[6] = 0x08CE0000u; G[7] = 0x08CE0000u; G[2] = 0xFFFFu; G[3] = 0x08CE2DF4u; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[4] = 0x08CE2E0Cu; if (G[5] == G[2]) { put(rt, G[4] + 4u, 0u); put_float(rt, G[3] + 0x10u, ctx.fpr[0]); put(rt, G[3] + 0x14u, 0u); put(rt, 0x08CE2E0Cu, 0u); put(rt, 0x08CE2DF4u, 0u); put(rt, G[3] + 4u, 0u); put_float(rt, G[3] + 8u, ctx.fpr[0]); put_float(rt, G[3] + 0xCu, ctx.fpr[0]); } } else { G[2] = 0xFFFFu; if (G[4] == 0u) { G[16] = 0x08CE0000u; if (G[5] == G[2]) { G[4] = word(rt, 0x08CE2E0Cu); call_here(rt, ctx, 0x08B59ADCu); G[2] = 0x08CE2E0Cu; put(rt, G[2] + 4u, 0u); put(rt, 0x08CE2E0Cu, 0u); } } } } G[16] = s0; }
void func_08872150(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBFA2Cu; G[17] = G[4] + 0x5Cu; G[16] = G[4]; put(rt, G[4] + 0xCu, G[2]); G[2] = 0x08CBFA00u; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x5Cu); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x5Cu, 0u); } G[2] = 0x08CD7310u; put(rt, G[16] + 0xCu, G[2]); G[4] = G[16] + 0xCu; call_here(rt, ctx, 0x08AF484Cu); G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_0888B2D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0xB0u); G[17] = G[4]; G[2] = 0x1Eu; G[4] = 0x30u; put(rt, frame.at(0xCu), G[6]); put(rt, frame.at(8u), G[5]); G[16] = G[7]; put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08B62344u); G[18] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08897B8Cu); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x088972BCu); G[4] = word(rt, G[17] + 0x18u); G[5] = frame.at(0u); put(rt, frame.at(0x10u), G[18]); call_here(rt, ctx, 0x088936A4u); G[4] = G[18]; if (G[18] != 0u) { call_here(rt, ctx, 0x088978B4u); G[4] = G[18]; call_here(rt, ctx, 0x08B64654u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0888FEF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x0888F550u); G[3] = word(rt, G[2] + 0xD8u); G[4] = word(rt, G[2] + 0xDCu); G[6] = __builtin_bswap32(G[3]); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[4] = __builtin_bswap32(G[4]); bool hit = false; if (G[2] != 0u) { G[3] = (G[16] << 5) + G[4]; G[2] = word(rt, G[3]); G[2] = __builtin_bswap32(G[2]); if (G[16] == G[2]) hit = true; } if (!hit) { G[5] = G[4]; G[4] = 0u; for (;;) { G[2] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[3] = G[5]; G[4] += 1u; G[5] += 0x20u; if (G[2] == 0u) { G[3] = 0u; break; } G[2] = word(rt, G[3]); G[2] = __builtin_bswap32(G[2]); if (G[16] == G[2]) break; } } G[2] = G[3]; } G[16] = s0; }
void func_088918F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[2] = word(rt, G[4] + 4u); G[3] = word(rt, G[2] + 0x628u); G[4] = G[3]; if (G[3] != 0u) { call_here(rt, ctx, 0x088CEF70u); G[6] = word(rt, G[17] + 0x74u); G[7] = G[2]; G[2] = (G[6] << 2) + G[17]; G[3] = word(rt, G[2] + 0x5Cu); G[3] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; if (G[3] == 0u) { G[2] = word(rt, G[17] + 0x70u); G[5] = word(rt, G[17] + 0x18u); G[4] = word(rt, G[17] + 4u); G[16] = (G[2] << 2) + G[17]; put(rt, G[17] + 0x70u, G[6]); put(rt, G[17] + 0x74u, G[2]); put(rt, G[16] + 0x5Cu, G[7]); call_here(rt, ctx, 0x088DF160u); put(rt, G[16] + 0x50u, G[2]); } } G[2] = 0u; } G[16] = s0; G[17] = s1; }
void func_088B6A3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[5] + 0x40u); ctx.fpr[7] = 0.0f; if (G[7] != 0u) { ctx.fpr[6] = float_at(rt, G[4] + 4u); ctx.fpr[5] = float_at(rt, G[4]); G[8] = G[7] - 1u; G[4] = 0u; G[6] = G[5]; G[3] = G[4] ^ G[8]; do { G[2] = 0u; G[4] += 1u; if (G[3] != 0u) G[2] = G[4]; G[2] <<= 3; G[2] = G[5] + G[2]; ctx.fpr[3] = float_at(rt, G[6]); ctx.fpr[1] = float_at(rt, G[6] + 4u); ctx.fpr[2] = float_at(rt, G[2] + 4u); ctx.fpr[0] = float_at(rt, G[2]); ctx.fpr[4] = ctx.fpr[3] - ctx.fpr[5]; ctx.fpr[2] = ctx.fpr[2] - ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[3]; ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[6]; ctx.fpr[2] = ctx.fpr[2] * ctx.fpr[4]; ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[2]; const bool out = ctx.fpr[0] < ctx.fpr[7]; G[6] += 8u; if (out) { G[2] = 0u; return; } G[3] = G[4] ^ G[8]; } while (G[7] != G[4]); } G[2] = 1u; }
void func_088CFC48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[5] = word(rt, G[4] + 0x10u); G[4] = word(rt, G[4]); call_here(rt, ctx, 0x088DA788u); G[16] = G[2]; G[3] = word(rt, G[2] + 0x14u); G[2] = word(rt, G[2] + 0x18u); const bool diff = G[3] != G[2]; G[3] = 0u; if (!diff) { ctx.fpr[1] = float_at(rt, G[16] + 0xCu); ctx.fpr[0] = float_at(rt, G[16]); if (!(ctx.fpr[0] < ctx.fpr[1])) { G[4] = word(rt, G[17] + 0xCu); call_here(rt, ctx, 0x088FE518u); ctx.fpr[12] = float_at(rt, G[17] + 0x138u); ctx.fpr[14] = float_at(rt, G[16]); ctx.fpr[13] = float_at(rt, G[16] + 4u); G[4] = G[2]; call_here(rt, ctx, 0x088FB144u); G[3] = static_cast<std::int32_t>(G[2]) > 0 ? 1u : 0u; } } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_088DBE80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = word(rt, G[4] + 0x640u); put(rt, G[16] + 0xB0u, 0u); call_here(rt, ctx, 0x088E48DCu); G[5] = frame.at(0u); if (G[2] != 0u) { G[4] = word(rt, G[16] + 0x640u); call_here(rt, ctx, 0x088E48B0u); if (G[2] == 0u) { G[4] = word(rt, G[16] + 0x130u); G[2] = 1u; G[3] = load8(G[4] + 1u); store8(G[4] + 0x1Au, G[3]); G[3] = 1u; store8(G[16] + 0x5BFu, G[2]); put(rt, G[16] + 0x5C4u, G[3]); } else { G[3] = word(rt, G[16] + 0x134u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[6] = word(rt, frame.at(0u)); G[2] = word(rt, G[3] + 0x3Cu); G[7] = word(rt, frame.at(4u)); call_here(rt, ctx, G[2]); } } G[4] = word(rt, G[16] + 0x640u); call_here(rt, ctx, 0x088E4910u); } } G[16] = s0; }
void func_088E7FEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 0x2E4u); G[7] = G[6]; bool copy = false; if (G[3] != 0u) { G[2] = load8(G[3] + 3u); G[8] = 0u; if (G[2] != 0u) copy = true; } if (copy) { for (;;) { G[2] = G[8] << 2; G[2] += G[3]; ctx.fpr[0] = float_at(rt, G[2] + 0x20u); G[8] += 1u; G[2] = 3u; put_float(rt, G[5], ctx.fpr[0]); G[5] += 4u; put(rt, G[7], 0u); G[7] += 4u; if (G[8] == G[2]) break; G[3] = word(rt, G[4] + 0x2E4u); } G[2] = word(rt, G[4] + 0x2E4u); G[3] = 1u; ctx.fpr[0] = float_at(rt, G[2] + 0x2Cu); put_float(rt, G[6] + 4u, ctx.fpr[0]); } else { G[4] = 0u; G[7] = 0xCu; do { G[2] = G[5] + G[4]; G[3] = G[6] + G[4]; G[4] += 4u; put(rt, G[2], 0u); put(rt, G[3], 0u); } while (G[4] != G[7]); G[3] = 0u; } G[2] = G[3]; }
void func_088F2C60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC3C58u; G[5] = 0u; G[6] = 0x164u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 1u; G[4] = G[4] + 0x2Cu; store8(G[16] + 0x196u, G[2]); G[2] = 0x12345678u; put(rt, G[16] + 0x198u, G[2]); store8(G[16] + 0x194u, 0u); store8(G[16] + 0x195u, 0u); store8(G[16] + 0x197u, 0u); call_here(rt, ctx, 0x08B36018u); G[4] = 0x40u; G[5] = 0x4000u; call_here(rt, ctx, 0x08B2B4D8u); G[1] = 0x40800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); put(rt, G[16] + 4u, G[2]); G[4] = G[16]; put_float(rt, G[16] + 0x19Cu, ctx.fpr[0]); put_float(rt, G[16] + 0x1A0u, ctx.fpr[1]); put(rt, G[16] + 0x24u, 0u); } G[16] = s0; jump(ctx, 0x088F2BE8u); }
void func_088FAD1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[3] = G[5]; G[16] = G[4]; G[4] = frame.at(0u); G[2] = word(rt, G[5] + 4u); G[5] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08900D94u); G[2] = word(rt, frame.at(4u)); G[4] = word(rt, frame.at(8u)); G[3] = word(rt, frame.at(0u)); put(rt, G[16] + 4u, G[2]); put(rt, G[16], G[3]); put(rt, G[16] + 8u, G[4]); } else { G[2] = word(rt, G[3]); G[4] = frame.at(0x10u); G[5] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x089032FCu); G[2] = word(rt, frame.at(0x14u)); G[4] = word(rt, frame.at(0x18u)); G[3] = word(rt, frame.at(0x10u)); put(rt, G[16] + 4u, G[2]); put(rt, G[16], G[3]); put(rt, G[16] + 8u, G[4]); } } G[2] = G[16]; } G[16] = s0; }
void func_0891A3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC5AE8u; G[16] = G[4]; G[3] = word(rt, G[4] + 0x204u); put(rt, G[16], G[2]); G[4] = G[3]; if (G[3] != 0u) { G[2] = word(rt, G[3]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x204u, 0u); } G[2] = 0x08CC6130u; G[4] = G[16]; put(rt, G[16] + 0x20Cu, G[2]); for (const std::uint32_t off : {0x3CCu, 0x3A0u, 0x374u, 0x348u, 0x31Cu, 0x2F0u, 0x2C4u, 0x294u, 0x268u, 0x238u}) put(rt, G[16] + off, G[2]); call_here(rt, ctx, 0x08925FF8u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
void func_0894F63C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = word(rt, G[4]); call_here(rt, ctx, 0x089552F4u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x0894CF78u); G[5] = G[2]; G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08945664u); G[3] = word(rt, G[17] + 8u); G[4] = word(rt, G[17] + 0xCu); G[2] = load8(G[3] + 0x5F9u); G[2] ^= 2u; G[18] = G[2] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08949A08u); G[4] = G[17]; G[5] = G[16]; G[6] = G[18]; if (G[2] != 0u) { G[2] = 0x08CE0000u; G[3] = load8(0x08CDE084u); G[6] = 0u; if (G[3] == 0u) G[6] = G[18]; } } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x0895FFBCu); }
void func_0896545C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = 0u; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x118u); G[17] = G[4]; call_here(rt, ctx, G[2]); G[16] = G[2]; while (G[16] != 0u) { G[3] = word(rt, G[17]); G[4] = G[17]; G[6] = G[16]; G[2] = word(rt, G[3] + 0x11Cu); G[5] = G[19]; call_here(rt, ctx, G[2]); G[18] = G[2]; G[4] = G[16]; if (G[2] != 0u) break; call_here(rt, ctx, 0x08965CE0u); G[16] = G[2]; } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0896B164(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[6] = 0u; G[17] = G[4]; G[5] = 0u; G[7] = frame.at(0u); G[4] = G[16]; G[8] = frame.at(4u); call_here(rt, ctx, 0x0896A35Cu); ctx.fpr[2] = 0.0f; ctx.fpr[3] = float_at(rt, frame.at(0u)); ctx.fpr[4] = float_at(rt, frame.at(4u)); ctx.fpr[1] = ctx.fpr[2]; G[2] = G[17]; if (ctx.fpr[2] < ctx.fpr[3]) { ctx.fpr[0] = float_at(rt, G[16] + 0xBCu); ctx.fpr[2] = ctx.fpr[0] / ctx.fpr[3]; } if (ctx.fpr[1] < ctx.fpr[4]) { ctx.fpr[0] = float_at(rt, G[16] + 0xC0u); ctx.fpr[1] = ctx.fpr[0] / ctx.fpr[4]; } put_float(rt, G[17], ctx.fpr[2]); put_float(rt, G[17] + 4u, ctx.fpr[1]); } G[16] = s0; G[17] = s1; }
void func_0898E268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4] + 0x12Cu; G[2] = word(rt, G[5]); G[4] = G[18]; if (G[2] == 0u) { G[5] = 0x08CF6ED8u; call_here(rt, ctx, 0x08A399C0u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A39AF0u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0899F5CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; if (G[6] == 0u) { call_here(rt, ctx, 0x0899DD60u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA496Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x13Cu); G[4] = frame.at(0u); G[5] = (G[5] >> 4) & 1u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089B3880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x089B3840u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA567Cu; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA5650u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x089B34B0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_089BAB88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[3] = G[4]; G[18] = G[6]; G[17] = frame.at(4u); G[4] = G[17]; G[16] = G[5]; G[2] = word(rt, G[16]); G[5] = frame.at(0u); if (G[2] != 0u) { put(rt, frame.at(0u), G[3]); call_here(rt, ctx, 0x08A76AACu); G[4] = 0x08CA5CA0u; G[16] = word(rt, G[16]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[6] = G[18]; G[2] = word(rt, G[3] + 0x20u); G[5] = G[17]; call_here(rt, ctx, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089BF634(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x089BEE4Cu); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA5EB4u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA5E6Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[17]; call_here(rt, ctx, 0x089BF5D0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_08A3B4B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A3A9D0u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CAD544u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CAD518u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[17]; call_here(rt, ctx, 0x08A3A7C8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_089CD6AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[2] = word(rt, G[4] + 0x120u); G[16] = word(rt, G[4] + 0x188u); G[4] = 0x08CA6984u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = 0u; G[6] = 0u; if (G[2] == 0u) { G[7] = 0u; G[8] = frame.at(0u); } else { G[7] = frame.at(0u); G[8] = 0u; } call_here(rt, ctx, 0x0896A35Cu); ctx.fpr[0] = float_at(rt, frame.at(0u)); } G[16] = s0; }
void func_089CD9C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[2] = word(rt, G[4] + 0x120u); G[16] = word(rt, G[4] + 0x188u); G[4] = 0x08CA6984u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = 0u; G[6] = 0u; if (G[2] == 0u) { G[7] = frame.at(0u); G[8] = 0u; } else { G[7] = 0u; G[8] = frame.at(0u); } call_here(rt, ctx, 0x0896A35Cu); ctx.fpr[0] = float_at(rt, frame.at(0u)); } G[16] = s0; }
void func_089CD884(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[16] = G[5]; G[5] = 0x08C8CCC4u; G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B20920u); G[4] = G[17]; G[5] = word(rt, G[16] + 0x14Cu); G[5] = (G[5] >> 6) & 1u; call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); if (G[2] != 0u) call_here(rt, ctx, 0x08B85EB8u); else { G[2] = 0x08D74FDCu; put(rt, G[18], G[2]); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A0F990(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[16] = G[5]; G[5] = 0x08C8E004u; G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B20920u); G[4] = G[17]; G[5] = load8(G[16] + 0x63u); G[5] &= 0xFu; call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); if (G[2] != 0u) call_here(rt, ctx, 0x08B85EB8u); else { G[2] = 0x08D74FDCu; put(rt, G[18], G[2]); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A0FA1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[16] = G[5]; G[5] = 0x08C8E004u; G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B20920u); G[4] = G[17]; G[5] = word(rt, G[16] + 0x60u); G[5] = (G[5] >> 20) & 0xFu; call_here(rt, ctx, 0x08B20968u); G[5] = G[2]; G[4] = G[18]; G[6] = frame.at(0u); if (G[2] != 0u) call_here(rt, ctx, 0x08B85EB8u); else { G[2] = 0x08D74FDCu; put(rt, G[18], G[2]); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089EDA30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = 0x08CF0000u; G[17] = G[4]; G[4] = 0x08CF587Cu; G[16] = G[5]; call_here(rt, ctx, 0x08B34880u); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[17] + 0x258u, ctx.fpr[0]); G[6] = G[16] + 0x800u; G[17] += 0x264u; do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[17], G[2]); G[16] += 0x10u; G[17] += 0x10u; put(rt, G[17] - 0xCu, G[3]); put(rt, G[17] - 8u, G[4]); put(rt, G[17] - 4u, G[5]); } while (G[16] != G[6]); G[2] = word(rt, G[16]); G[4] = 0x08CF587Cu; put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B1Cu); }
void func_089FA398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; G[16] = word(rt, G[5] + 4u); G[2] = word(rt, G[5]); put(rt, G[4] + 4u, 0u); G[16] -= G[2]; G[16] &= ~0x1Fu; G[5] = G[16]; put(rt, G[4], 0u); G[4] = 0x10u; put(rt, G[17] + 8u, 0u); call_here(rt, ctx, 0x08B35840u); G[16] = G[2] + G[16]; put(rt, G[17], G[2]); G[7] = frame.at(0u); G[6] = G[2]; put(rt, G[17] + 4u, G[2]); G[5] = word(rt, G[18] + 4u); G[4] = word(rt, G[18]); put(rt, G[17] + 8u, G[16]); call_here(rt, ctx, 0x08C0D7F8u); G[3] = 0xFFFFFFFFu; put(rt, G[17] + 0xCu, G[3]); put(rt, G[17] + 4u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089FAEEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x089FAEC0u); G[16] = G[2]; G[4] = G[17]; bool same = static_cast<std::int32_t>(G[2]) >= 0; if (!same) { call_here(rt, ctx, 0x089FAEC0u); G[4] = G[18]; same = static_cast<std::int32_t>(G[2]) >= 0; } if (same) { G[4] = G[17]; call_here(rt, ctx, 0x089FAEC0u); G[2] = G[16] ^ G[2]; G[2] = G[2] < 1u ? 1u : 0u; } else { call_here(rt, ctx, 0x089F9B24u); G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x089F9B24u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A0B1A4u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A28D8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); G[4] = 0x08CAB54Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(4u); call_here(rt, ctx, G[2]); G[4] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08ABDCBCu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } } G[16] = s0; }
void func_08A2E840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CBE590u; G[19] = 0x08CF0000u; G[18] = 0x08CF0000u; put(rt, G[4], G[2]); G[16] = word(rt, 0x08CF6648u); G[17] = G[4]; if (G[16] != 0u) { G[2] = load8(0x08CF664Cu); G[4] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B097ACu); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); put(rt, 0x08CF6648u, 0u); store8(0x08CF664Cu, 0u); } } G[4] = G[17]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[17]; G[5] = 0x14u; G[6] = 4u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08A5BC54u); }
void func_08A3F3CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[6]); G[18] = G[4]; G[4] = 0x08CADA48u; G[17] = G[5] + 0x14u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B21410u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A7043C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08A70424u); G[4] = 0x08CB0000u; if (G[2] != 0u) G[2] = 0u; else { G[16] = word(rt, G[16] + 0x14u); G[4] = 0x08CB08FCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = G[17]; G[2] = word(rt, G[3] + 0x10Cu); G[6] = G[18]; G[25] = G[2]; target = G[2]; } } G[16] = s0; G[17] = s1; G[18] = s2; if (target != 0u) jump(ctx, target); }
void func_08A7BD0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; if (G[4] == G[2]) { G[2] = 0xFFFFu; G[4] = 0x08CFF450u; if (G[5] == G[2]) { call_here(rt, ctx, 0x08B28DCCu); G[4] = 0x08CFF434u; G[5] = 0x08CB131Cu; G[7] = 0x08A7BC90u; G[8] = 0x08A7F134u; G[9] = 0x08A7BCB4u; G[6] = 0x38u; target = 0x08A92114u; } } else { const bool zero = G[4] == 0u; G[4] = 0x08D00000u; if (zero) { G[2] = 0xFFFFu; G[4] = 0x08CFF450u; if (G[5] == G[2]) target = 0x08B28DC4u; } } } if (target != 0u) jump(ctx, target); }
void func_08A8091C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[18] = G[4]; G[4] = 0x08CB1538u; G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x14u); G[2] = word(rt, G[18] + 0x14u); G[6] = 0u; if (G[2] == G[3]) { G[16] = word(rt, G[17]); G[4] = 0x08CB1538u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[18] + 0x18u); G[2] = word(rt, G[16] + 0x18u); G[6] = 1u; if (G[3] != G[2]) G[6] = 0u; } G[2] = G[6]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A809A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[18] = G[4]; G[4] = 0x08CB1538u; G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x14u); G[2] = word(rt, G[18] + 0x14u); G[6] = 1u; if (G[2] == G[3]) { G[16] = word(rt, G[17]); G[4] = 0x08CB1538u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[18] + 0x18u); G[2] = word(rt, G[16] + 0x18u); G[6] = 0u; if (G[3] != G[2]) G[6] = 1u; } G[2] = G[6]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A3F458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[6]); G[18] = G[4]; G[4] = 0x08CADA48u; G[17] = G[5] + 0x14u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B21590u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A9846C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x14u; G[17] = G[5]; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[2] = 0x08CD1F30u; put(rt, G[16], G[2]); G[4] = G[16] + 4u; call_here(rt, ctx, 0x08A76AA0u); G[2] = 0x08CD22B8u; put(rt, G[16], G[2]); G[4] = G[16] + 8u; G[5] = frame.at(0u); put(rt, frame.at(0u), G[17]); call_here(rt, ctx, 0x08A76AACu); G[2] = 1u; store8(G[16] + 0xCu, G[2]); G[5] = G[16]; G[4] = G[18]; put(rt, G[16] + 0x10u, 0u); call_here(rt, ctx, 0x08A851CCu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AB4698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CD4A58u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x24u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1E9F0u); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x28u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
void func_08ABAF40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[17] = G[7] & 0xFFu; G[16] = G[4]; G[4] = G[6]; put_float(rt, frame.at(0x14u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[13]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); G[2] = word(rt, G[5] + 4u); ctx.fpr[20] = ctx.fpr[12]; if (G[2] == 0u) { call_here(rt, ctx, 0x08AD3BA4u); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = ctx.fpr[21]; G[4] = G[16]; G[6] = G[17]; G[5] = G[2]; tail = true; } else G[2] = 0u; ctx.fpr[21] = float_at(rt, frame.at(0x14u)); ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08ABADE0u); }
void func_08AC1654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = load16(G[4] + 0x3Cu); put(rt, G[4] + 0x40u, 0u); if (G[2] != 0u) { G[18] = 0u; G[17] = 0u; G[4] = word(rt, G[16] + 0x38u); for (;;) { G[4] += G[17]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x24u); G[18] += 1u; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 0x38u); G[3] += G[17]; G[2] = word(rt, G[3] + 8u); G[17] += 0x2Cu; if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x20u); G[2] |= 2u; put(rt, G[3] + 0x20u, G[2]); } G[2] = load16(G[16] + 0x3Cu); G[2] = G[18] < G[2] ? 1u : 0u; if (G[2] == 0u) break; G[4] = word(rt, G[16] + 0x38u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AC67B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[2] = 1u; store8(G[16] + 0x25B2u, G[2]); G[3] = 0x2000u; G[5] = 0u; G[4] = 1u; G[2] = 0x08AC6414u; put(rt, frame.at(4u), G[3]); put(rt, frame.at(0xCu), G[16]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08B2E314u); G[4] = G[2]; call_here(rt, ctx, 0x08B2E134u); G[6] = G[2]; G[4] = frame.at(8u); G[5] = frame.at(0u); G[7] = 0u; call_here(rt, ctx, 0x08B1B92Cu); put(rt, G[16] + 0x25B8u, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; }
void func_08ACD1F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[2] = word(rt, G[4] + 0x32Cu); G[18] = G[4]; if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = G[4]; G[19] = 0u; G[1] = 0xBD4CCCCDu; ctx.fpr[20] = std::bit_cast<float>(G[1]); G[16] = G[4] + 0x4A0u; do { G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); put_float(rt, G[17] + 0x4FCu, ctx.fpr[20]); G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[2] = word(rt, G[18] + 0x32Cu); G[19] += 1u; G[16] += 0xF0u; G[2] = static_cast<std::int32_t>(G[19]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[17] += 0xF0u; } while (G[2] != 0u); } ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AEA178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[8] = 0x08C91D10u; G[7] = 0x08C91D18u; G[9] = 0x08C91D14u; G[18] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08AEAB24u); G[17] = G[2]; if (G[16] != 0u) { G[2] = sext(load8(G[16]), 8); G[4] = G[16]; G[5] = G[19]; G[6] = G[18]; if (G[2] == 0u) call_here(rt, ctx, 0x08AD89ECu); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AF4478(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = G[5]; G[16] = G[5]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B507B8u); G[4] = G[17]; G[5] = G[16] + 0x30u; call_here(rt, ctx, 0x08AF43B4u); G[4] = G[17]; G[5] = G[16] + 0x10u; call_here(rt, ctx, 0x08AF43ECu); ctx.fpr[0] = float_at(rt, G[16] + 0x24u); ctx.fpr[14] = float_at(rt, G[16] + 0x28u); ctx.fpr[12] = float_at(rt, G[16] + 0x20u); ctx.fpr[1] = float_at(rt, G[17] + 0x14u); ctx.fpr[14] = ctx.fpr[20] * ctx.fpr[14]; ctx.fpr[12] = ctx.fpr[12] * ctx.fpr[20]; ctx.fpr[20] = ctx.fpr[20] * ctx.fpr[0]; ctx.fpr[13] = float_at(rt, G[17] + 0x18u); ctx.fpr[0] = float_at(rt, G[17] + 0x1Cu); ctx.fpr[12] = ctx.fpr[1] - ctx.fpr[12]; ctx.fpr[13] = ctx.fpr[13] - ctx.fpr[20]; ctx.fpr[14] = ctx.fpr[0] - ctx.fpr[14]; G[4] = G[17]; ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; jump(ctx, 0x08AF430Cu); }
void func_08B01778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = G[5] << 8; G[3] = G[5] << 4; G[2] = G[2] - G[3]; G[6] = frame.at(0u); G[16] = G[4]; G[4] = word(rt, G[4]); put(rt, frame.at(0u), G[5]); G[17] = G[4] + G[2]; G[2] = load16(G[17] + 0xE2u); G[2] &= 0x80u; G[18] = G[16] + 0x2Cu; if (G[2] == 0u) { G[4] = word(rt, G[16] + 0x2Cu); G[5] = word(rt, G[16] + 0x30u); call_here(rt, ctx, 0x08C46E38u); G[3] = word(rt, G[16] + 0x30u); G[4] = G[18]; G[5] = G[2]; if (G[2] != G[3]) call_here(rt, ctx, 0x08C46DDCu); G[2] = load16(G[17] + 0xE2u); G[2] |= 0x80u; store16(G[17] + 0xE2u, G[2]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B09DE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = 0x08D40000u; G[2] = 0u; G[18] = G[5]; G[16] = G[4]; G[4] = 0x08D473C0u; if (G[5] != 0u) { call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16]); G[16] = G[2] + 0xD4u; G[3] = load8(G[16] + 0x29u); G[4] = G[16]; bool ok = false; if (G[3] != 0u) { call_here(rt, ctx, 0x08B09530u); G[4] = 0x08D473C0u; if (G[18] == G[2]) ok = true; } if (ok) { store8(G[16] + 0x28u, 0u); call_here(rt, ctx, 0x08B3457Cu); G[2] = 1u; } else { G[4] = 0x08D473C0u; call_here(rt, ctx, 0x08B3457Cu); G[2] = 0u; } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B10EF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { G[3] = 0x08D40000u; G[2] = load8(0x08D47494u); GuestFrame frame(ctx, 0x10u); if (G[2] != 0u) tail = true; else { G[2] = 1u; store8(0x08D47494u, G[2]); call_here(rt, ctx, 0x08B17924u); G[16] = word(rt, 0x08D77350u); G[2] = 0x08D40000u; while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); call_here(rt, ctx, 0x08B10E58u); G[16] = word(rt, G[16]); G[2] = 0x08D40000u; } G[16] = word(rt, 0x08D47460u); while (G[16] != 0u) { G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08B10598u); G[2] = word(rt, G[16] + 8u); G[16] = G[2]; } } } G[16] = s0; if (tail) jump(ctx, 0x08B2E064u); }
void func_08B14E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[5] = G[6]; G[16] = G[4]; G[6] = G[7]; G[4] = frame.at(0u); G[7] = G[8]; G[8] = G[9] & 0xFFu; call_here(rt, ctx, 0x08B18534u); G[7] = frame.at(0u); G[6] = G[16]; G[8] = frame.at(0x30u); do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[6], G[2]); G[7] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[7] != G[8]); G[2] = word(rt, G[7] + 8u); G[3] = word(rt, G[7]); G[4] = word(rt, G[7] + 4u); put(rt, G[6] + 8u, G[2]); G[2] = G[16]; put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[4]); } G[16] = s0; }
void func_08B1A2AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = 0x30u; G[18] = G[17] + 4u; call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B28D34u); G[2] = 1u; store8(G[16] + 0x2Cu, G[2]); G[4] = 0x10u; store8(G[16] + 0x2Du, 0u); put(rt, G[17], G[16]); call_here(rt, ctx, 0x08B62344u); G[3] = 0x08CD9310u; G[7] = 1u; put(rt, G[2] + 4u, G[7]); G[5] = G[16]; G[4] = G[18]; put(rt, G[2], G[3]); G[6] = G[16]; put(rt, G[2] + 8u, G[7]); put(rt, G[2] + 0xCu, G[16]); put(rt, G[17] + 4u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B8E380u); }
void func_08B1E484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; if (G[4] == G[2]) { G[2] = 0xFFFFu; G[4] = 0x08D68B00u; if (G[5] == G[2]) { call_here(rt, ctx, 0x08B28DCCu); G[2] = 0x08D68AE8u; G[3] = 0x08D68AECu; put(rt, G[2] + 0x10u, G[3]); put(rt, G[2] + 0x14u, 0u); put(rt, G[2] + 4u, 0u); put(rt, G[2] + 8u, 0u); put(rt, G[2] + 0xCu, G[3]); } } else { const bool zero = G[4] == 0u; G[4] = 0x08D70000u; if (zero) { G[2] = 0xFFFFu; G[4] = 0x08D68AE8u; if (G[5] == G[2]) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C4E874u); G[4] = 0x08D68B00u; target = 0x08B28DC4u; } } } } if (target != 0u) jump(ctx, target); }
void func_08B28090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[5] = G[6]; G[17] = G[4]; G[16] = G[6]; call_here(rt, ctx, 0x08B28068u); G[2] <<= 2; G[3] = 0xAAAAAAABu; G[2] += 2u; { const std::uint64_t p = static_cast<std::uint64_t>(G[2]) * G[3]; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[4] = 0x8000u; G[3] = G[4] < G[16] ? 1u : 0u; if (G[3] == 0u) G[4] = G[16]; G[4] <<= 2; G[2] = ctx.hi; G[2] >>= 1; G[2] += 1u; G[4] = G[18] + G[4]; G[3] = G[2] << 1; G[3] = G[4] + G[3]; put(rt, G[17] + 0x10u, G[3]); put(rt, G[17] + 0x18u, G[18]); put(rt, G[17] + 0x20u, G[4]); put(rt, G[17] + 0x28u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B346BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08C7A888u); G[4] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[17] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[16] + 8u, 0u); put(rt, G[16] + 0xCu, 0u); G[3] = word(rt, G[16] + 0x14u); if (G[2] != 0u && G[17] != 0u) { if (G[3] == 0u) put(rt, G[16] + 0x10u, G[17]); else put(rt, G[3], G[17]); put(rt, G[16] + 0x14u, G[5]); G[17] = 0u; } call_here(rt, ctx, 0x08C7A8A8u); while (G[17] != 0u) { G[4] = word(rt, G[17] + 4u); G[16] = word(rt, G[17]); call_here(rt, ctx, 0x08C7A990u); G[17] = G[16]; } } G[16] = s0; G[17] = s1; }
void func_08B37954(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[2] = word(rt, G[4] + 0xCu); G[6] = word(rt, G[4] + 4u); G[17] = word(rt, G[16] + 0x10u); G[2] <<= 3; G[5] = G[6] + G[2]; G[6] = G[16]; call_here(rt, ctx, 0x08B3772Cu); G[4] = word(rt, G[16] + 0xCu); G[3] = 0xFFFFFFFFu; G[5] = G[2]; put(rt, G[4], G[3]); G[6] = 0u; G[2] = word(rt, G[16] + 0xCu); put(rt, G[2] + 4u, G[3]); if (G[5] != 0u) { G[3] = word(rt, G[16]); G[4] = word(rt, G[16] + 0xCu); G[6] = 1u; G[3] = G[17] - G[3]; put(rt, G[4], G[3]); G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 0xCu); G[2] = G[5] - G[2]; put(rt, G[3] + 4u, G[2]); } G[2] = G[6]; } G[16] = s0; G[17] = s1; }
// 0x08B416B0: only when t0 == 12: walks the `count` records at a0+0x454 (a flag byte at +0x400, a key at +0x200),
// finds the first whose flag is set and whose key is the signed halfword at a3+8, then stores a3's other halfword
// (+0xA) at +0x16 of the object that record points to.
void func_08B416B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    G[2] = 0xCu;
    const u32 base = G[4] + 0x454u;
    if (G[8] != 0xCu) return;
    const u32 count = word(rt, base + 0x480u);
    const u32 key = sext(load16(G[7] + 8u), 16);
    if (count == 0u) return;
    const u32 halfwords = G[7];
    u32 flags = base;
    u32 keys = base;
    for (u32 index = 0u;; ++index) {
        G[2] = load8(flags);
        flags += 1u;
        bool match = false;
        if (G[2] != 0u) {
            G[2] = word(rt, keys + 0x200u);
            match = key == G[2];
        }
        if (match) {
            G[2] = index << 2;
            if (static_cast<s32>(index) < 0) return;
            G[2] = word(rt, base + G[2]);
            if (G[2] == 0u) return;
            const u32 object = word(rt, G[2]);
            if (object == 0u) return;
            G[2] = sext(load16(halfwords + 0xAu), 16);
            store16(object + 0x16u, G[2]);
            return;
        }
        keys += 4u;
        if (count == index + 1u) return;
    }
}
// 0x08B43554: a0 = self, a1/a2 = two ids in their low halfwords: calls the virtual at +0xA0(self), puts its inverted
// answer plus both ids into a frame record and calls 0x08B42A90(self, 0x4E2A, &record, 0xC, 1, 1, 0, 0).
void func_08B43554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = sext(G[6] & 0xFFFFu, 16); G[17] = sext(G[5] & 0xFFFFu, 16); G[3] = word(rt, G[4]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); G[2] = word(rt, G[3] + 0xA0u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] ^= 1u; store8(frame.at(0u), G[2]); G[4] = G[16]; G[6] = frame.at(0u); G[2] = 0xFFFFFFFFu; G[5] = 0x4E2Au; G[7] = 0xCu; G[8] = 1u; G[9] = 1u; G[10] = 0u; G[11] = 0u; store16(frame.at(8u), G[17]); store16(frame.at(0xAu), G[18]); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08B42A90u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08B46444: a0 = self, a1 = object: when 0x08B47CE0(self) answers non-zero, walks the eight 0x16-byte records at
// self+0x489C until 0x08B3F910(record) answers 0 and calls 0x08B3F7CC(record, object+0x1A); v0 = the first answer.
void func_08B46444(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 object = G[5];
    GuestFrame frame(ctx, 0x20u);
    G[4] = self;
    call_here(rt, ctx, 0x08B47CE0u);
    const u32 found = G[2];
    if (found != 0u) {
        u32 record = self + 0x489Cu;
        for (u32 index = 0u; index != 8u; ++index) {
            G[4] = record;
            call_here(rt, ctx, 0x08B3F910u);
            G[4] = record;
            if (G[2] == 0u) {
                G[5] = object + 0x1Au;
                call_here(rt, ctx, 0x08B3F7CCu);
                break;
            }
            record += 0x16u;
        }
    }
    G[2] = found;
}
// 0x08B48944: a0 = a record list (pointer at +0, count at +4, records at +8), a1 = delta: shifts the pointer and the
// record base by the delta and calls 0x08B4891C(record, delta) for each of the count 8-byte records.
void func_08B48944(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 list = G[4];
    const u32 delta = G[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 pointer = word(rt, list);
    if (pointer != 0u) put(rt, list, delta + pointer);
    const u32 records_before = word(rt, list + 8u);
    if (records_before != 0u) put(rt, list + 8u, delta + records_before);
    G[2] = word(rt, list + 4u);
    if (static_cast<s32>(G[2]) > 0) {
        u32 records = word(rt, list + 8u);
        for (u32 index = 0u;; ++index) {
            G[4] = records + (index << 3);
            G[5] = delta;
            call_here(rt, ctx, 0x08B4891Cu);
            G[2] = word(rt, list + 4u);
            G[2] = static_cast<s32>(index + 1u) < static_cast<s32>(G[2]) ? 1u : 0u;
            if (G[2] == 0u) break;
            records = word(rt, list + 8u);
        }
    }
}
// 0x08B4C1F0: a0 = 2x2 matrix out: halves the two angles in f12/f13 and has 0x08B498AC write each one's sine and
// cosine into the frame (sine at +0/+8, cosine at +4/+0xC), then stores sin(a)*cos(b), cos(a)*sin(b), sin(a)*sin(b)
// and cos(b)*cos(a) at out+0/+4/+8/+0xC.
void func_08B4C1F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = G[4];
    GuestFrame frame(ctx, 0x30u);
    put_float(rt, frame.at(0x20u), ctx.fpr[20]);
    put_float(rt, frame.at(0x24u), ctx.fpr[21]);
    const float half = 0.5f;
    ctx.fpr[12] = ctx.fpr[12] * half;
    ctx.fpr[21] = ctx.fpr[13];
    G[4] = frame.at(0u);
    G[5] = frame.at(4u);
    call_here(rt, ctx, 0x08B498ACu);
    ctx.fpr[12] = ctx.fpr[21] * half;
    G[4] = frame.at(8u);
    G[5] = frame.at(0xCu);
    call_here(rt, ctx, 0x08B498ACu);
    const float sine_a = float_at(rt, frame.at(0u));
    const float cosine_a = float_at(rt, frame.at(4u));
    const float sine_b = float_at(rt, frame.at(8u));
    const float cosine_b = float_at(rt, frame.at(0xCu));
    put_float(rt, out + 0u, sine_a * cosine_b);
    put_float(rt, out + 4u, cosine_a * sine_b);
    put_float(rt, out + 8u, sine_a * sine_b);
    put_float(rt, out + 0xCu, cosine_a * cosine_b);
    ctx.fpr[21] = float_at(rt, frame.at(0x24u));
    ctx.fpr[20] = float_at(rt, frame.at(0x20u));
}
// 0x08B4C3DC: a0 = 2x2 matrix out: the same two half-angle sine/cosine pairs through 0x08B498AC as 0x08B4C1F0, but
// stores sin(a)*sin(b), sin(a)*cos(b), sin(b)*cos(a) and cos(b)*cos(a) at out+0/+4/+8/+0xC.
void func_08B4C3DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = G[4];
    GuestFrame frame(ctx, 0x30u);
    put_float(rt, frame.at(0x20u), ctx.fpr[20]);
    put_float(rt, frame.at(0x24u), ctx.fpr[21]);
    const float half = 0.5f;
    ctx.fpr[12] = ctx.fpr[12] * half;
    ctx.fpr[21] = ctx.fpr[13];
    G[4] = frame.at(0u);
    G[5] = frame.at(4u);
    call_here(rt, ctx, 0x08B498ACu);
    ctx.fpr[12] = ctx.fpr[21] * half;
    G[4] = frame.at(8u);
    G[5] = frame.at(0xCu);
    call_here(rt, ctx, 0x08B498ACu);
    const float sine_a = float_at(rt, frame.at(0u));
    const float cosine_a = float_at(rt, frame.at(4u));
    const float sine_b = float_at(rt, frame.at(8u));
    const float cosine_b = float_at(rt, frame.at(0xCu));
    put_float(rt, out + 0u, sine_a * sine_b);
    put_float(rt, out + 4u, sine_a * cosine_b);
    put_float(rt, out + 8u, sine_b * cosine_a);
    put_float(rt, out + 0xCu, cosine_b * cosine_a);
    ctx.fpr[21] = float_at(rt, frame.at(0x24u));
    ctx.fpr[20] = float_at(rt, frame.at(0x20u));
}
// 0x08B4C5C8: a0 = 2x2 matrix out: the same two half-angle sine/cosine pairs through 0x08B498AC as 0x08B4C1F0, but
// stores sin(a)*cos(b), sin(a)*sin(b), sin(b)*cos(a) and cos(b)*cos(a) at out+0/+4/+8/+0xC.
void func_08B4C5C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = G[4];
    GuestFrame frame(ctx, 0x30u);
    put_float(rt, frame.at(0x20u), ctx.fpr[20]);
    put_float(rt, frame.at(0x24u), ctx.fpr[21]);
    const float half = 0.5f;
    ctx.fpr[12] = ctx.fpr[12] * half;
    ctx.fpr[21] = ctx.fpr[13];
    G[4] = frame.at(0u);
    G[5] = frame.at(4u);
    call_here(rt, ctx, 0x08B498ACu);
    ctx.fpr[12] = ctx.fpr[21] * half;
    G[4] = frame.at(8u);
    G[5] = frame.at(0xCu);
    call_here(rt, ctx, 0x08B498ACu);
    const float sine_a = float_at(rt, frame.at(0u));
    const float cosine_a = float_at(rt, frame.at(4u));
    const float sine_b = float_at(rt, frame.at(8u));
    const float cosine_b = float_at(rt, frame.at(0xCu));
    put_float(rt, out + 0u, sine_a * cosine_b);
    put_float(rt, out + 4u, sine_a * sine_b);
    put_float(rt, out + 8u, sine_b * cosine_a);
    put_float(rt, out + 0xCu, cosine_b * cosine_a);
    ctx.fpr[21] = float_at(rt, frame.at(0x24u));
    ctx.fpr[20] = float_at(rt, frame.at(0x20u));
}
// 0x08B54E98: a0 = object, a1 = count: zeroes the seven words of each 0x1C-byte record after the 0x10-byte header,
// clears the header words and calls 0x08B54810(self), then links the node at +0x14 with the words at +0 and +4.
void func_08B54E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 count = G[5];
    GuestFrame frame(ctx, 0x10u);
    if (static_cast<s32>(count) > 0) {
        u32 record = self + 0x10u;
        for (u32 index = 0u; index != count; ++index) {
            put(rt, record + 0x18u, 0u);
            put(rt, record + 0x14u, 0u);
            put(rt, record + 0x10u, 0u);
            put(rt, record + 0x0Cu, 0u);
            put(rt, record + 0x20u, 0u);
            put(rt, record + 0x1Cu, 0u);
            put(rt, record + 0x24u, 0u);
            record += 0x1Cu;
        }
    }
    G[4] = self;
    put(rt, self + 0x18u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0x10u, 0u);
    call_here(rt, ctx, 0x08B54810u);
    const u32 node = self + 0x14u;
    put(rt, self + 0x14u, G[2]);
    put(rt, G[2] + 0x18u, node);
    G[2] = word(rt, self);
    G[4] = word(rt, self + 0x14u);
    put(rt, G[4] + 4u, G[2]);
    G[3] = word(rt, self + 4u);
    G[2] = word(rt, self + 0x14u);
    put(rt, G[2] + 8u, G[3]);
}
// 0x08B552EC: a0 = render state, a1..a3 and t0 = four payload words: appends the eight words before the ring pointer
// at +0x60 and the four-word GE block at the packet pointer +0x5C (0x10000000 | (pointer >> 24) << 16,
// 0x01000000 | pointer, 0x1280011E, 0x04060002), advancing both; v0 = the packet.
void func_08B552EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 ring = word(rt, self + 0x60u);
    const u32 next = ring - 0x20u;
    const u32 payload0 = G[7];
    const u32 payload1 = G[5];
    const u32 payload2 = G[8];
    const u32 payload3 = G[6];
    const u32 value0 = word(rt, self + 0x2C0u);
    const u32 value1 = word(rt, self + 0x2C4u);
    const u32 upper = 0x10000000u | (((next >> 24) & 0xFFu) << 16);
    const u32 lower = 0x01000000u | (next & 0xFFFFFFu);
    const u32 command = 0x12000000u | 0x0080011Eu;
    const u32 flags = 0x04000000u | (6u << 16) | 2u;
    put(rt, self + 0x60u, next);
    put(rt, ring - 0x20u, payload0);
    put(rt, ring - 0x18u, payload1);
    put(rt, ring - 4u, value0);
    put(rt, ring - 0x10u, payload2);
    put(rt, ring - 0x0Cu, value1);
    put(rt, ring - 8u, payload3);
    put(rt, ring - 0x1Cu, value1);
    put(rt, ring - 0x14u, value0);
    G[2] = word(rt, self + 0x5Cu);
    const u32 packet = G[2];
    put(rt, packet, upper);
    put(rt, packet + 4u, lower);
    put(rt, packet + 8u, command);
    put(rt, packet + 0xCu, flags);
    put(rt, self + 0x5Cu, packet + 0x10u);
}
// 0x08B6197C: a0 = state, a1 = value: when 0x08B61534(state) answers 0 and value is set, clears the word that
// 0x08B77D40() points at and waits for 0x08B61974(state) to answer 0, then publishes value at state[0] with a zero byte
// at +4, retrying while the word 0x08B77D40() points at reads 4; v0 = state on success, 0 otherwise.
void func_08B6197C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 value = G[5];
    GuestFrame frame(ctx, 0x10u);
    G[4] = self;
    call_here(rt, ctx, 0x08B61534u);
    const bool busy = G[2] != 0u;
    G[2] = 0u;
    if (!busy && value != 0u) {
        const u32 expected = 4u;
        call_here(rt, ctx, 0x08B77D40u);
        put(rt, G[2], 0u);
        for (;;) {
            G[4] = self;
            call_here(rt, ctx, 0x08B61974u);
            if (G[2] == 0u) {
                G[2] = self;
                put(rt, self, value);
                store8(self + 4u, 0u);
                break;
            }
            call_here(rt, ctx, 0x08B77D40u);
            G[3] = word(rt, G[2]);
            G[2] = 0u;
            if (G[3] != expected) break;
        }
    }
}
// 0x08B87CAC: a0 = object: installs the vtable 0x08CB88A8 and, unless the record at *(a0+0x44) is the sentinel
// 0x08D74FD0, releases it through 0x08B60804(record-4, -1) and 0x08B8542C(record, &frame) when that answers
// non-positive; then frees the lists at +0x2C and +0x14 and calls 0x08A780B0(self).
void func_08B87CAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CB88A8u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x44u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0x2Cu; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08B87B60u); G[4] = G[16] + 0x14u; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08B87AB0u); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
// 0x08B97820: a0 = owner, a1 = slot, a2 = value: stores value at *slot, bumps the owner's count at +8, drops the old
// slot entry's count (calling its virtual +0xC when it reaches zero) and points the slot at the owner.
void func_08B97820(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = G[5];
    if (slot == 0u) return;
    put(rt, slot, G[6]);
    const u32 owner = word(rt, G[4]);
    const u32 next = slot + 4u;
    if (owner != 0u) {
        G[2] = word(rt, owner + 8u);
        G[2] += 1u;
        put(rt, owner + 8u, G[2]);
        G[2] = 1u;
    }
    G[4] = word(rt, next);
    if (G[4] != 0u) {
        G[5] = word(rt, G[4] + 8u);
        G[2] = G[5] - 1u;
        put(rt, G[4] + 8u, G[2]);
        G[2] = 1u;
        if (G[5] == G[2]) {
            G[3] = word(rt, G[4]);
            G[2] = word(rt, G[3] + 0xCu);
            call_here(rt, ctx, G[2]);
        }
    }
    put(rt, next, owner);
}
// 0x08B9EB88: a0 = source object: allocates 0x3F0 bytes through 0x08B62344, puts the vtable 0x08CC0200 at its start
// and copies the 0x3E0 bytes from source+4 in 16-byte chunks plus the trailing 12; v0 = the new object.
void func_08B9EB88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x10u);
    G[4] = 0x3F0u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = G[2];
    put(rt, object, 0x08CC0200u);
    u32 source = self + 4u;
    u32 dest = object + 4u;
    const u32 end = self + 0x3E4u;
    do {
        put(rt, dest, word(rt, source));
        put(rt, dest + 0xCu, word(rt, source + 0xCu));
        put(rt, dest + 8u, word(rt, source + 8u));
        put(rt, dest + 4u, word(rt, source + 4u));
        source += 0x10u;
        dest += 0x10u;
    } while (source != end);
    put(rt, dest + 8u, word(rt, source + 8u));
    put(rt, dest, word(rt, source));
    put(rt, dest + 4u, word(rt, source + 4u));
    G[2] = object;
}
// 0x08BA62F0: a0 = state, a1 = three floats out: takes the record at *(*(state+0x10)+0x30) + *(state+0x1C)*0x30,
// packs three of its floats and 1.0 into a frame vector and has 0x08B4A774 transform it; the result's three
// components land at out+4, out+0 and out+8.
void func_08BA62F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 out = G[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, self + 0x10u);
    const u32 index = word(rt, self + 0x1Cu);
    const u32 record = word(rt, table + 0x30u) + (index << 6) - (index << 4);
    const float first = float_at(rt, record + 4u);
    const float second = float_at(rt, record + 8u);
    const float third = float_at(rt, record + 0xCu);
    G[5] = word(rt, self + 0x0Cu);
    G[6] = frame.at(0u);
    G[4] = frame.at(0u);
    put_float(rt, frame.at(4u), second);
    put_float(rt, frame.at(0u), first);
    put_float(rt, frame.at(8u), third);
    put_float(rt, frame.at(0xCu), 1.0f);
    call_here(rt, ctx, 0x08B4A774u);
    put_float(rt, out + 4u, float_at(rt, frame.at(4u)));
    put_float(rt, out, float_at(rt, frame.at(0u)));
    put_float(rt, out + 8u, float_at(rt, frame.at(8u)));
}
// 0x08BC3114: a0 = source object: allocates 0x4B0 bytes through 0x08B62344, puts the vtable 0x08CC43E8 at its start
// and copies the 0x4A0 bytes from source+4 in 16-byte chunks plus the trailing 12; v0 = the new object.
void func_08BC3114(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x10u);
    G[4] = 0x4B0u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = G[2];
    put(rt, object, 0x08CC43E8u);
    u32 source = self + 4u;
    u32 dest = object + 4u;
    const u32 end = self + 0x4A4u;
    do {
        put(rt, dest, word(rt, source));
        put(rt, dest + 0xCu, word(rt, source + 0xCu));
        put(rt, dest + 8u, word(rt, source + 8u));
        put(rt, dest + 4u, word(rt, source + 4u));
        source += 0x10u;
        dest += 0x10u;
    } while (source != end);
    put(rt, dest + 8u, word(rt, source + 8u));
    put(rt, dest, word(rt, source));
    put(rt, dest + 4u, word(rt, source + 4u));
    G[2] = object;
}
// 0x08BC5CE0: a0 = object: allocates 0x18 bytes, runs 0x08BC5B70 on it and 0x08BC5C54 on its +0x10, fills it (1.0
// at +0xC and +0x10), clears the object's three words, lets 0x08BC5A08 wire them and flags the object ready at +8;
// v0 = the object.
void func_08BC5CE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x10u);
    G[4] = 0x18u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 helper = G[2];
    G[4] = helper;
    call_here(rt, ctx, 0x08BC5B70u);
    G[4] = helper + 0x10u;
    call_here(rt, ctx, 0x08BC5C54u);
    put_float(rt, helper + 0x10u, 1.0f);
    G[5] = helper;
    G[4] = self;
    put(rt, helper, 0u);
    G[6] = 0u;
    put(rt, helper + 4u, 0u);
    put(rt, helper + 8u, 0u);
    put_float(rt, helper + 0xCu, 1.0f);
    put(rt, helper + 0x14u, 0u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    store8(self + 8u, 0u);
    call_here(rt, ctx, 0x08BC5A08u);
    G[2] = 1u;
    store8(self + 8u, G[2]);
    G[2] = self;
}
// 0x08C2C4E0: a0 = dest, a1 = end, a2 = source: for the 12-byte records from a0 to a1 copies the source record
// with 0x08A6A23C(dest, source), the word at +4 directly and, when the destination's +8 differs from the source's,
// releases it through 0x08A5BAD8.
void func_08C2C4E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[5]; G[18] = G[6]; if (G[4] != G[5]) { G[16] = G[4]; G[17] = G[4]; G[19] = G[6] + 8u; do { G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x08A6A23Cu); G[3] = word(rt, G[18] + 4u); G[2] = G[16] + 8u; G[17] += 0xCu; put(rt, G[16] + 4u, G[3]); G[4] = G[2]; G[16] = G[17]; if (G[2] != G[19]) { G[5] = word(rt, G[18] + 8u); call_here(rt, ctx, 0x08A5BAD8u); } } while (G[17] != G[20]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08C3BF2C: a0 = object: installs the vtable 0x08CD5E80, releases the vector at +0x14 through 0x08C351DC and
// 0x08A5BC54(begin, ((end - begin) >> 2) << 2, 4), then the vtable 0x08CD5E30 and the members at +0xC and +0 through
// 0x08A5B9EC and 0x08A5BB5C.
void func_08C3BF2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CD5E80u; G[17] = G[4]; G[6] = frame.at(0u); G[16] = G[4] + 0x14u; put(rt, G[4], G[2]); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[4] + 0x14u); call_here(rt, ctx, 0x08C351DCu); G[2] = word(rt, G[17] + 0x14u); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] = G[5] - G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[2] = 0x08CD5E30u; put(rt, G[17], G[2]); G[4] = G[17] + 0xCu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5BB5Cu); } G[16] = s0; G[17] = s1; }
void func_08C4230C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    search_records(rt, ctx, true);
}
// 0x08BCF958: a0 = owner, a1 = slot, a2 = value: stores value at *slot, bumps the owner's count at +8, drops the old
// slot entry's count (calling its virtual +0xC when it reaches zero) and points the slot at the owner.
void func_08BCF958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = G[5];
    if (slot == 0u) return;
    put(rt, slot, G[6]);
    const u32 owner = word(rt, G[4]);
    const u32 next = slot + 4u;
    if (owner != 0u) {
        G[2] = word(rt, owner + 8u);
        G[2] += 1u;
        put(rt, owner + 8u, G[2]);
        G[2] = 1u;
    }
    G[4] = word(rt, next);
    if (G[4] != 0u) {
        G[5] = word(rt, G[4] + 8u);
        G[2] = G[5] - 1u;
        put(rt, G[4] + 8u, G[2]);
        G[2] = 1u;
        if (G[5] == G[2]) {
            G[3] = word(rt, G[4]);
            G[2] = word(rt, G[3] + 0xCu);
            call_here(rt, ctx, G[2]);
        }
    }
    put(rt, next, owner);
}
// 0x08A978D4: only when a2 == 1: builds a handle in the frame with 0x08A97894(&frame), takes the object at *a3,
// calls its virtual +0x30 and stores the non-zero test of the answer as a byte at handle+0x14, then releases the handle.
void func_08A978D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 argument = G[7];
    GuestFrame frame(ctx, 0x20u);
    G[2] = 1u;
    G[4] = frame.at(0u);
    if (G[6] == G[2]) {
        call_here(rt, ctx, 0x08A97894u);
        const u32 handle = word(rt, frame.at(0u));
        G[4] = 0x08CB2308u;
        if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 object = word(rt, argument);
        G[4] = 0x08CB2298u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[3] = word(rt, object);
        G[2] = word(rt, G[3] + 0x30u);
        G[4] = object;
        call_here(rt, ctx, G[2]);
        G[2] = G[2] != 0u ? 1u : 0u;
        store8(handle + 0x14u, G[2]);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_200
} // namespace gt::game

#define HOT200(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_200::name, gt::ReturnKind::kind)
HOT200(0x08A57034u, func_08A57034, Word);
HOT200(0x08BDA464u, func_08BDA464, Word);
HOT200(0x08BA2D18u, func_08BA2D18, Word);
HOT200(0x089E6C80u, func_089E6C80, Word);
HOT200(0x08C1C42Cu, func_08C1C42C, Word);
HOT200(0x08979910u, func_08979910, Word);
// HOT200(0x0896DA20u, func_0896DA20, Word);  // no comparable synthetic case yet
// HOT200(0x088258D4u, func_088258D4, Word);  // no comparable synthetic case yet
HOT200(0x08BE8FA0u, func_08BE8FA0, Word);
// HOT200(0x089BFEF0u, func_089BFEF0, Word);  // no comparable synthetic case yet
HOT200(0x08A570C0u, func_08A570C0, Word);
HOT200(0x08A5714Cu, func_08A5714C, Word);
HOT200(0x08A571D8u, func_08A571D8, Word);
HOT200(0x08A57304u, func_08A57304, Word);
HOT200(0x08A57390u, func_08A57390, Word);
HOT200(0x08A5741Cu, func_08A5741C, Word);
HOT200(0x08C3FDC4u, func_08C3FDC4, Word);
HOT200(0x08C40B10u, func_08C40B10, Word);
HOT200(0x08C40C04u, func_08C40C04, Word);
HOT200(0x08C40CF8u, func_08C40CF8, Word);
HOT200(0x08C42398u, func_08C42398, Word);
HOT200(0x08BA2E08u, func_08BA2E08, Word);
HOT200(0x08BA2EF8u, func_08BA2EF8, Word);
HOT200(0x08BA2FE8u, func_08BA2FE8, Word);
HOT200(0x08BA30D8u, func_08BA30D8, Word);
HOT200(0x089E6E60u, func_089E6E60, Word);
HOT200(0x089E7340u, func_089E7340, Word);
HOT200(0x089E7520u, func_089E7520, Word);
HOT200(0x089E7700u, func_089E7700, Word);
HOT200(0x08C1C5E0u, func_08C1C5E0, Word);
HOT200(0x08C2973Cu, func_08C2973C, Word);
HOT200(0x08C2BE98u, func_08C2BE98, Word);
HOT200(0x0898991Cu, func_0898991C, Word);
HOT200(0x089BF78Cu, func_089BF78C, Word);
HOT200(0x08A23E10u, func_08A23E10, Word);
// HOT200(0x0896DAACu, func_0896DAAC, Word);  // no comparable synthetic case yet
// HOT200(0x0896DB38u, func_0896DB38, Word);  // no comparable synthetic case yet
HOT200(0x089BDF0Cu, func_089BDF0C, Word);
// HOT200(0x0882629Cu, func_0882629C, Word);  // no comparable synthetic case yet
// HOT200(0x08826328u, func_08826328, Word);  // no comparable synthetic case yet
// HOT200(0x088263B4u, func_088263B4, Word);  // no comparable synthetic case yet
HOT200(0x08BFDF44u, func_08BFDF44, Word);
HOT200(0x08BFF240u, func_08BFF240, Word);
// HOT200(0x089BFF7Cu, func_089BFF7C, Word);  // no comparable synthetic case yet
// HOT200(0x089C0008u, func_089C0008, Word);  // no comparable synthetic case yet
HOT200(0x08808948u, func_08808948, Word);
// HOT200(0x0880C020u, func_0880C020, Word);  // no comparable synthetic case yet
// HOT200(0x0881D908u, func_0881D908, Word);  // no comparable synthetic case yet
HOT200(0x088407D0u, func_088407D0, Word);
HOT200(0x088669F8u, func_088669F8, Word);
HOT200(0x08872150u, func_08872150, Word);
// HOT200(0x0888B2D4u, func_0888B2D4, Word);  // no comparable synthetic case yet
HOT200(0x0888FEF0u, func_0888FEF0, Word);
HOT200(0x088918F8u, func_088918F8, Word);
HOT200(0x088B6A3Cu, func_088B6A3C, Word);
HOT200(0x088CFC48u, func_088CFC48, Word);
HOT200(0x088DBE80u, func_088DBE80, Word);
HOT200(0x088E7FECu, func_088E7FEC, Word);
HOT200(0x088F2C60u, func_088F2C60, Word);
// HOT200(0x088FAD1Cu, func_088FAD1C, Word);  // no comparable synthetic case yet
HOT200(0x0891A3C8u, func_0891A3C8, Word);
HOT200(0x0894F63Cu, func_0894F63C, Word);
HOT200(0x0896545Cu, func_0896545C, Word);
HOT200(0x0896B164u, func_0896B164, Word);
// HOT200(0x0898E268u, func_0898E268, Word);  // no comparable synthetic case yet
HOT200(0x0899F5CCu, func_0899F5CC, Word);
HOT200(0x089B3880u, func_089B3880, Word);
HOT200(0x089BAB88u, func_089BAB88, Word);
HOT200(0x089BF634u, func_089BF634, Word);
HOT200(0x08A3B4B4u, func_08A3B4B4, Word);
HOT200(0x089CD6ACu, func_089CD6AC, Float);
HOT200(0x089CD9C0u, func_089CD9C0, Float);
HOT200(0x089CD884u, func_089CD884, Word);
HOT200(0x08A0F990u, func_08A0F990, Word);
HOT200(0x08A0FA1Cu, func_08A0FA1C, Word);
HOT200(0x089EDA30u, func_089EDA30, Word);
// HOT200(0x089FA398u, func_089FA398, Word);  // no comparable synthetic case yet
HOT200(0x089FAEECu, func_089FAEEC, Word);
HOT200(0x08A28D8Cu, func_08A28D8C, Word);
HOT200(0x08A2E840u, func_08A2E840, Word);
HOT200(0x08A3F3CCu, func_08A3F3CC, Word);
HOT200(0x08A7043Cu, func_08A7043C, Word);
HOT200(0x08A7BD0Cu, func_08A7BD0C, Word);
HOT200(0x08A8091Cu, func_08A8091C, Word);
HOT200(0x08A809A8u, func_08A809A8, Word);
// HOT200(0x08A3F458u, func_08A3F458, Word);  // no comparable synthetic case yet
HOT200(0x08A9846Cu, func_08A9846C, Word);
HOT200(0x08AB4698u, func_08AB4698, Word);
HOT200(0x08ABAF40u, func_08ABAF40, Word);
HOT200(0x08AC1654u, func_08AC1654, Word);
HOT200(0x08AC67B0u, func_08AC67B0, Word);
HOT200(0x08ACD1F8u, func_08ACD1F8, Word);
HOT200(0x08AEA178u, func_08AEA178, Word);
HOT200(0x08AF4478u, func_08AF4478, Word);
HOT200(0x08B01778u, func_08B01778, Word);
HOT200(0x08B09DE4u, func_08B09DE4, Word);
// HOT200(0x08B10EF0u, func_08B10EF0, Word);  // no comparable synthetic case yet
// HOT200(0x08B14E34u, func_08B14E34, Word);  // no comparable synthetic case yet
HOT200(0x08B1A2ACu, func_08B1A2AC, Word);
HOT200(0x08B1E484u, func_08B1E484, Word);
HOT200(0x08B28090u, func_08B28090, Word);
HOT200(0x08B346BCu, func_08B346BC, Word);
HOT200(0x08B37954u, func_08B37954, Word);
HOT200(0x08B416B0u, func_08B416B0, Word);
HOT200(0x08B43554u, func_08B43554, Word);
HOT200(0x08B46444u, func_08B46444, Word);
HOT200(0x08B48944u, func_08B48944, Word);
HOT200(0x08B4C1F0u, func_08B4C1F0, Word);
HOT200(0x08B4C3DCu, func_08B4C3DC, Word);
HOT200(0x08B4C5C8u, func_08B4C5C8, Word);
HOT200(0x08B54E98u, func_08B54E98, Word);
HOT200(0x08B552ECu, func_08B552EC, Word);
HOT200(0x08B6197Cu, func_08B6197C, Word);
// HOT200(0x08B87CACu, func_08B87CAC, Word);  // no comparable synthetic case yet
HOT200(0x08B97820u, func_08B97820, Word);
HOT200(0x08B9EB88u, func_08B9EB88, Word);
HOT200(0x08BA62F0u, func_08BA62F0, Word);
HOT200(0x08BC3114u, func_08BC3114, Word);
HOT200(0x08BC5CE0u, func_08BC5CE0, Word);
// HOT200(0x08C2C4E0u, func_08C2C4E0, Word);  // no comparable synthetic case yet
HOT200(0x08C3BF2Cu, func_08C3BF2C, Word);
HOT200(0x08C4230Cu, func_08C4230C, Word);
HOT200(0x08BCF958u, func_08BCF958, Word);
HOT200(0x08A978D4u, func_08A978D4, Word);
