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
// Bounds of a range from 0x08C1B7AC and 0x08C1BC9C (each called with a0 and a1 as given); walks from the first bound to the second with 0x08B5F100, counting the steps; then 0x08C1C304(a0, first, last) and v0 = the count.
void func_08C1C42C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    call_here(rt, ctx, 0x08C1B7ACu);
    const u32 first = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = arg;
    call_here(rt, ctx, 0x08C1BC9Cu);
    const u32 last = ctx.gpr[2];
    u32 count = 0u;
    if (first != last) {
        u32 cursor = first;
        do {
            ctx.gpr[4] = cursor;
            call_here(rt, ctx, 0x08B5F100u);
            cursor = ctx.gpr[2];
            count += 1u;
        } while (cursor != last);
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = first;
    ctx.gpr[6] = last;
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), last);
    call_here(rt, ctx, 0x08C1C304u);
    ctx.gpr[2] = count;
}
// Under a2 > 0: 0x08978000 writes a pointer to the frame; the object at *a3 (both checked non-null by 0x08A5BB7C) gets its +0x3C
// slot called with itself as a0; that result goes with the pointer to 0x089798C0, then the frame is released by 0x08A5B9EC.
void func_08979910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08978000u);
        const u32 pointer = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CA2F94u;
        if (pointer == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 object = word(rt, slot);
        ctx.gpr[4] = 0x08CA2F84u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 method = word(rt, word(rt, object) + 0x3Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, method);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = pointer;
        call_here(rt, ctx, 0x089798C0u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08969244 fills frame +0 (an object, non-null) and frame +8 (a slot). 0x08965BCC(object) gives a value, stored at frame +4;
// 0x08A76AAC(slot, &frame+4) follows. When the caller's a0 differs from the slot, 0x08A5BAD8(a0, word at +8) runs.
// Both slots are then released with 0x08A5B9EC.
void func_0896DA20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x08969244u); G[4] = 0x08CA2880u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08965BCCu); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088248E4 fills frame +4 with an object (non-null, else 0x08A5BB7C). Its field +0x14 is the argument of 0x0885BDA8; the
// result, with frame +0, goes to 0x08A97A6C. Frame +4 is released first (0x08A5B9EC); a0 is released through 0x08A5BAD8 when it
// differs from frame +0, then frame +0 is released.
void func_088258D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885BDA8u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls two entries of the table at a1: the first is the half of the object's +0x18 count (odd count: the word the entry
// points to plus the field at +0x14); its result becomes a1 for the second, the half of +0x20 (odd: indirect via +0x1C).
// a0 = self: two selector steps over the table at +0x14. Step 1 takes the middle entry of count (+0x18) entries from a1 and
// calls the function it selects (odd count: the function in that entry's table slot; even: the table pointer itself).
// Step 2 does the same with count (+0x20) entries from that result, calling the function at +0x1C (odd count: through the
// slot of the middle entry). v0 = step 2's result.
void func_08BE8FA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
// func_08BE8FA0 with other constants:
void func_08B8CBD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
// func_08B8CBD4 with other constants:
void func_08BF2B34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08BFDB48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08BFF454(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08C05C88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08C0BCDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08BEB3F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08BEE158(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08BF428C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08BF6720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08BFBFA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08C00420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08C03F58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08C07A2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08C0A51C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08C153C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08C1D980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08C1E914(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
// Calls 0x089BEE4C into frame +0, then the object there (non-null, 0x08A5BB7C otherwise) through 0x089BF1B0; its two results
// go to 0x08A83160 with a0 = frame +4. Frame +4 is then released through 0x08A5BAD8 (when a0 differs) and 0x08A5B9EC, then frame +0.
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
// Bounds of a range from 0x08C1BAF8 and 0x08C1BA58 (each called with a0 and a1 as given); walks from the first bound to the second with 0x08B5F100, counting the steps; then 0x08C1C4B8(a0, first, last) and v0 = the count.
void func_08C1C5E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    call_here(rt, ctx, 0x08C1BAF8u);
    const u32 first = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = arg;
    call_here(rt, ctx, 0x08C1BA58u);
    const u32 last = ctx.gpr[2];
    u32 count = 0u;
    if (first != last) {
        u32 cursor = first;
        do {
            ctx.gpr[4] = cursor;
            call_here(rt, ctx, 0x08B5F100u);
            cursor = ctx.gpr[2];
            count += 1u;
        } while (cursor != last);
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = first;
    ctx.gpr[6] = last;
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), last);
    call_here(rt, ctx, 0x08C1C4B8u);
    ctx.gpr[2] = count;
}
// Bounds of a range from 0x08C287AC and 0x08C295D0 (each called with a0 and a1 as given); walks from the first bound to the second with 0x08B5F100, counting the steps; then 0x08C286C4(a0, first, last) and v0 = the count.
void func_08C2973C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    call_here(rt, ctx, 0x08C287ACu);
    const u32 first = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = arg;
    call_here(rt, ctx, 0x08C295D0u);
    const u32 last = ctx.gpr[2];
    u32 count = 0u;
    if (first != last) {
        u32 cursor = first;
        do {
            ctx.gpr[4] = cursor;
            call_here(rt, ctx, 0x08B5F100u);
            cursor = ctx.gpr[2];
            count += 1u;
        } while (cursor != last);
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = first;
    ctx.gpr[6] = last;
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), last);
    call_here(rt, ctx, 0x08C286C4u);
    ctx.gpr[2] = count;
}
// Bounds of a range from 0x08C2B064 and 0x08C2B09C (each called with a0 and a1 as given); walks from the first bound to the second with 0x08B5F100, counting the steps; then 0x08C2BD64(a0, first, last) and v0 = the count.
void func_08C2BE98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    call_here(rt, ctx, 0x08C2B064u);
    const u32 first = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = arg;
    call_here(rt, ctx, 0x08C2B09Cu);
    const u32 last = ctx.gpr[2];
    u32 count = 0u;
    if (first != last) {
        u32 cursor = first;
        do {
            ctx.gpr[4] = cursor;
            call_here(rt, ctx, 0x08B5F100u);
            cursor = ctx.gpr[2];
            count += 1u;
        } while (cursor != last);
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = first;
    ctx.gpr[6] = last;
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), last);
    call_here(rt, ctx, 0x08C2BD64u);
    ctx.gpr[2] = count;
}
// Under a2 > 0: 0x089896CC writes a pointer to the frame; the object at *a3 (both checked non-null by 0x08A5BB7C) gets its +0x3C
// slot called with itself as a0; that result goes with the pointer to 0x089894E4, then the frame is released by 0x08A5B9EC.
void func_0898991C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x089896CCu);
        const u32 pointer = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CA39F0u;
        if (pointer == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 object = word(rt, slot);
        ctx.gpr[4] = 0x08CA39E8u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 method = word(rt, word(rt, object) + 0x3Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, method);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = pointer;
        call_here(rt, ctx, 0x089894E4u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Under a2 > 0: 0x089BEE4C writes a pointer to the frame; the object at *a3 (both checked non-null by 0x08A5BB7C) gets its +0x40
// slot called with itself as a0; that result goes with the pointer to 0x089BF71C, then the frame is released by 0x08A5B9EC.
void func_089BF78C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x089BEE4Cu);
        const u32 pointer = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CA5EB4u;
        if (pointer == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 object = word(rt, slot);
        ctx.gpr[4] = 0x08CA5E6Cu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 method = word(rt, word(rt, object) + 0x40u);
        ctx.gpr[4] = object;
        call_here(rt, ctx, method);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = pointer;
        call_here(rt, ctx, 0x089BF71Cu);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Under a2 > 0: 0x08A23C8C writes a pointer to the frame; the object at *a3 (both checked non-null by 0x08A5BB7C) gets its +0x3C
// slot called with itself as a0; that result goes with the pointer to 0x08A23A1C, then the frame is released by 0x08A5B9EC.
void func_08A23E10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A23C8Cu);
        const u32 pointer = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CAACE0u;
        if (pointer == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 object = word(rt, slot);
        ctx.gpr[4] = 0x08CAACC8u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 method = word(rt, word(rt, object) + 0x3Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, method);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = pointer;
        call_here(rt, ctx, 0x08A23A1Cu);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08969244 fills frame +0 (an object, non-null) and frame +8 (a slot). 0x08968A98(object) gives a value, stored at frame +4;
// 0x08A76AAC(slot, &frame+4) follows. When the caller's a0 differs from the slot, 0x08A5BAD8(a0, word at +8) runs.
// Both slots are then released with 0x08A5B9EC.
void func_0896DAAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x08969244u); G[4] = 0x08CA2880u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08968A98u); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08969244 fills frame +0 (an object, non-null) and frame +8 (a slot). 0x08968770(object) gives a value, stored at frame +4;
// 0x08A76AAC(slot, &frame+4) follows. When the caller's a0 differs from the slot, 0x08A5BAD8(a0, word at +8) runs.
// Both slots are then released with 0x08A5B9EC.
void func_0896DB38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x08969244u); G[4] = 0x08CA2880u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08968770u); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089BB3A8 fills frame +0 (an object, non-null) and frame +8 (a slot). 0x089BD4DC(object) gives a value, stored at frame +4;
// 0x08A76AAC(slot, &frame+4) follows. When the caller's a0 differs from the slot, 0x08A5BAD8(a0, word at +8) runs.
// Both slots are then released with 0x08A5B9EC.
// a0 = self: opens an object into the frame slot at sp+0 (0x089BB3A8 fills it and the reference at sp+8). The object gets
// 0x08A5BB7C(0x08CA5CB0) first when the slot came back null; then 0x089BD4DC(object) and 0x089A32B4(reference, sp+4, where the
// first result is stored). self != reference: 0x08A5BAD8(self, the word at the reference). Finally both the reference and the
// object are released with 0x08A5B9EC.
void func_089BDF0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089BB3A8u); G[4] = 0x08CA5CB0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089BD4DCu); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x089A32B4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088248E4 fills frame +4 with an object (non-null, else 0x08A5BB7C). Its field +0x14 is the argument of 0x0885BCC0; the
// result, with frame +0, goes to 0x08A97A6C. Frame +4 is released first (0x08A5B9EC); a0 is released through 0x08A5BAD8 when it
// differs from frame +0, then frame +0 is released.
void func_0882629C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885BCC0u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088248E4 fills frame +4 with an object (non-null, else 0x08A5BB7C). Its field +0x14 is the argument of 0x0885BD24; the
// result, with frame +0, goes to 0x08A85B1C. Frame +4 is released first (0x08A5B9EC); a0 is released through 0x08A5BAD8 when it
// differs from frame +0, then frame +0 is released.
void func_08826328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885BD24u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088248E4 fills frame +4 with an object (non-null, else 0x08A5BB7C). Its field +0x14 is the argument of 0x0885BD30; the
// result, with frame +0, goes to 0x08A85B1C. Frame +4 is released first (0x08A5B9EC); a0 is released through 0x08A5BAD8 when it
// differs from frame +0, then frame +0 is released.
void func_088263B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885BD30u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls two entries of the table at a1: the first is the half of the object's +0x18 count (odd count: the word the entry
// points to plus the field at +0x14); its result becomes a1 for the second, the half of +0x20 (odd: indirect via +0x1C).
void func_08BFDF44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0x18u);
    const u32 offset = word(rt, self + 0x14u);
    const u32 entry = ctx.gpr[5] + static_cast<u32>(static_cast<s32>(count) >> 1);
    u32 target = offset;
    if ((count & 1u) != 0u) target = word(rt, word(rt, entry) + offset);
    ctx.gpr[4] = entry;
    ctx.gpr[6] = offset;
    ctx.gpr[7] = target;
    call_here(rt, ctx, target);
    ctx.gpr[5] = ctx.gpr[2];
    const u32 count2 = word(rt, self + 0x20u);
    const u32 entry2 = ctx.gpr[5] + static_cast<u32>(static_cast<s32>(count2) >> 1);
    const u32 slot = word(rt, self + 0x1Cu);
    ctx.gpr[4] = entry2;
    const u32 target2 = (count2 & 1u) != 0u ? word(rt, word(rt, entry2) + slot) : slot;
    call_here(rt, ctx, target2);
}
// Calls two entries of the table at a1: the first is the half of the object's +0x18 count (odd count: the word the entry
// points to plus the field at +0x14); its result becomes a1 for the second, the half of +0x20 (odd: indirect via +0x1C).
// a0 = self: two selector steps over the table at +0x14. Step 1 takes the middle entry of count (+0x18) entries from a1 and
// calls the function it selects (odd count: the function in that entry's table slot; even: the table pointer itself).
// Step 2 does the same with count (+0x20) entries from that result, calling the function at +0x1C (odd count: through the
// slot of the middle entry). v0 = step 2's result.
void func_08BFF240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[4] + 0x14u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[5] + G[2]; G[2] = G[3] & 1u; G[7] = G[6]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); } G[16] = s0; }
// a0 = self. 0x089BEE4C fills an object pointer into the frame; a null one is reported through 0x08A5BB7C. The object is probed by `probe`
// (here 0x089BF228), and its (v0, v1) pair goes to 0x08A83160 with the slot at frame+4. self is released through 0x08A5BAD8 when it is not
// the slot; the slot and then the frame are released through 0x08A5B9EC.
void probe_and_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 probe) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(4u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x089BEE4Cu);
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) {
        ctx.gpr[4] = 0x08CA5EB4u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = object;
    call_here(rt, ctx, probe);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[7] = ctx.gpr[3];
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A83160u);
    ctx.gpr[4] = self;
    if (self != slot) {
        ctx.gpr[5] = word(rt, frame.at(4u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_089BFF7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { probe_and_release(rt, ctx, 0x089BF228u); }
// Same as 089BFF7C with the probe 0x089BF2A0 (see probe_and_release).
void func_089C0008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { probe_and_release(rt, ctx, 0x089BF2A0u); }
// a0 = owner, a1 = a, a2 = b: allocates a 0x1C-byte object (0x08A5BC20), runs 0x08A76ACC on it, sets its vtable 0x08CB8BD8, initialises
// the sub-objects at +0x14 (0x08A80FA4 with a) and +0x18 (0x08A983E8 with b), then hands it to the owner through 0x08A76AB4.
void func_08808948(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[4] = 0x1Cu;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08A76ACCu);
    ctx.gpr[2] = 0x08CB8BD8u;
    put(rt, object, ctx.gpr[2]);
    ctx.gpr[5] = first;
    ctx.gpr[4] = object + 0x14u;
    call_here(rt, ctx, 0x08A80FA4u);
    ctx.gpr[5] = second;
    ctx.gpr[4] = object + 0x18u;
    call_here(rt, ctx, 0x08A983E8u);
    ctx.gpr[4] = owner;
    ctx.gpr[5] = frame.at(0u);
    put(rt, frame.at(0u), object);
    call_here(rt, ctx, 0x08A76AB4u);
}
// a0 = self: 0x08B344E0 on self; a frame object is set up by 0x08A76AAC (with the text 0x08CF6ED8) and the slot self+0x208 is released
// through 0x08A5BAD8 when it is not that frame object, then 0x08A5B9EC on the frame. self+0x200 is cleared; then 0x0886924C and
// 0x088691D8 work on the block at self+0x30 (two frame words cleared for the first), and 0x08B3457C finishes self.
void func_0880C020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x30u; G[17] = G[4]; call_here(rt, ctx, 0x08B344E0u); G[4] = frame.at(0u); G[5] = 0x08CF6ED8u; G[16] = G[17] + 0x208u; call_here(rt, ctx, 0x08A76AACu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); put(rt, G[17] + 0x200u, 0u); G[5] = frame.at(4u); G[4] = G[18]; put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); call_here(rt, ctx, 0x0886924Cu); G[4] = G[18]; call_here(rt, ctx, 0x088691D8u); G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self: 0x0881BD98 fills a handle in the frame; the object it names (0x08C98F48 is reported through 0x08A5BB7C when null) goes to
// 0x0881B068, whose result is the object for 0x08A85B1C with the handle's word. The handle is released through 0x08A5B9EC, self through
// 0x08A5BAD8 when it is not the frame, and the frame through 0x08A5B9EC.
void func_0881D908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x0881BD98u); G[4] = 0x08C98F48u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = word(rt, G[16]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self, a1 = count, a2 = slot: when count > 0 the object in *slot (0x08C9BD48 is reported through 0x08A5BB7C when null) answers its
// virtual at +0x40 with the object itself; that result goes to 0x08B29E88 (a0 = 0, a1 = frame+4, a2 = 4) and then to 0x08A85B1C. self is
// released through 0x08A5BAD8 when it is not the frame, and the frame through 0x08A5B9EC. v0 is left as it was when count <= 0.
void func_088407D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 slot = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(rt, slot);
        ctx.gpr[4] = 0x08C9BD48u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = object;
        const u32 method = word(rt, word(rt, object) + 0x40u);
        const u32 answer = call_indirect(rt, ctx, method, {});
        ctx.gpr[6] = 4u;
        ctx.gpr[4] = 0u;
        ctx.gpr[5] = frame.at(4u);
        put(rt, frame.at(4u), answer);
        call_here(rt, ctx, 0x08B29E88u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = self;
        if (self != frame.at(0u)) {
            ctx.gpr[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// a0 = mode, a1 = which: mode 1 sets f0 = 1.0 and v0 = 0xFFFF; when which is 0xFFFF it clears the words at 0x08CE2E0C (+4) and
// 0x08CE2DF4 (+0, +4, +0x14 with 1.0 at +0x10, +8 and +0xC). mode 0 with which 0xFFFF calls 0x08B59ADC on the word at 0x08CE2E0C,
// then clears its +4 and its own word, and returns that address. Any other mode returns v0 = 0xFFFF.
void func_088669F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[4];
    const u32 which = ctx.gpr[5];
    constexpr u32 kSlot = 0x08CE2E0Cu;
    constexpr u32 kBlock = 0x08CE2DF4u;
    GuestFrame frame(ctx, 0x10u);
    if (mode == 1u) {
        ctx.fpr[0] = 1.0f;
        ctx.gpr[2] = 0xFFFFu;
        if (which == 0xFFFFu) {
            put(rt, kSlot + 4u, 0u);
            put_float(rt, kBlock + 0x10u, ctx.fpr[0]);
            put(rt, kBlock + 0x14u, 0u);
            put(rt, kSlot, 0u);
            put(rt, kBlock, 0u);
            put(rt, kBlock + 4u, 0u);
            put_float(rt, kBlock + 8u, ctx.fpr[0]);
            put_float(rt, kBlock + 0xCu, ctx.fpr[0]);
        }
    } else if (mode == 0u) {
        ctx.gpr[2] = 0xFFFFu;
        if (which == 0xFFFFu) {
            ctx.gpr[4] = word(rt, kSlot);
            call_here(rt, ctx, 0x08B59ADCu);
            ctx.gpr[2] = kSlot;
            put(rt, kSlot + 4u, 0u);
            put(rt, kSlot, 0u);
        }
    } else {
        ctx.gpr[2] = 0xFFFFu;
    }
}
// a0 = self: sets self's vtable words (+0 and +0xC); the object at self+0x5C+4 (if any) is torn down through its virtual slot 0 with
// the pointer at self+0x5C, both cleared; +0xC is re-pointed at 0x08CD7310 and released through 0x08AF484C; +0 gets 0x08CBF428.
// Tail call 0x08B64654 with self.
void func_08872150(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 slot = self + 0x5Cu;
        ctx.gpr[2] = 0x08CBFA2Cu;
        put(rt, self + 0xCu, ctx.gpr[2]);
        ctx.gpr[2] = 0x08CBFA00u;
        put(rt, self, ctx.gpr[2]);
        const u32 owner = word(rt, slot + 4u);
        ctx.gpr[4] = owner;
        if (owner != 0u) {
            const u32 method = word(rt, word(rt, owner));
            ctx.gpr[5] = word(rt, slot);
            call_indirect(rt, ctx, method, {});
            put(rt, slot + 4u, 0u);
            put(rt, slot, 0u);
        }
        ctx.gpr[2] = 0x08CD7310u;
        put(rt, self + 0xCu, ctx.gpr[2]);
        ctx.gpr[4] = self + 0xCu;
        call_here(rt, ctx, 0x08AF484Cu);
        ctx.gpr[2] = 0x08CBF428u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// a0 = self, a1 = a, a2 = b, a3 = d: a 0x30-byte object comes from 0x08B62344 (the frame's word at +0 is 0x1E); it is run through 0x08897B8C
// and 0x088972BC (with d), its owner word self+0x18 gets it through 0x088936A4 (the frame's +0x10 holds it), and when it is not null it is
// finished through 0x088978B4 and then 0x08B64654 (a call, not a tail jump).
void func_0888B2D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0xB0u); G[17] = G[4]; G[2] = 0x1Eu; G[4] = 0x30u; put(rt, frame.at(0xCu), G[6]); put(rt, frame.at(8u), G[5]); G[16] = G[7]; put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08B62344u); G[18] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08897B8Cu); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x088972BCu); G[4] = word(rt, G[17] + 0x18u); G[5] = frame.at(0u); put(rt, frame.at(0x10u), G[18]); call_here(rt, ctx, 0x088936A4u); G[4] = G[18]; if (G[18] != 0u) { call_here(rt, ctx, 0x088978B4u); G[4] = G[18]; call_here(rt, ctx, 0x08B64654u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self, a1 = key: 0x0888F550 gives the header in v0 (its +0xD8 count and +0xDC table are big-endian words); the entry at
// table + key*32 is tested first when key < count, else the table is scanned in order for a big-endian word equal to key. v0 = the entry
// found (its address) or 0.
void func_0888FEF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x0888F550u);
    const u32 header = ctx.gpr[2];
    const u32 count = __builtin_bswap32(word(rt, header + 0xD8u));
    const u32 table = __builtin_bswap32(word(rt, header + 0xDCu));
    if (static_cast<s32>(key) < static_cast<s32>(count)) {
        const u32 entry = table + (key << 5);
        if (key == __builtin_bswap32(word(rt, entry))) {
            ctx.gpr[2] = entry;
            return;
        }
    }
    u32 result = 0u;
    u32 cursor = table;
    u32 visited = 0u;
    while (static_cast<s32>(visited) < static_cast<s32>(count)) {
        const u32 current = cursor;
        ++visited;
        cursor += 0x20u;
        if (key == __builtin_bswap32(word(rt, current))) {
            result = current;
            break;
        }
    }
    ctx.gpr[2] = result;
}
// a0 = self: when self+4's owner has a list at +0x628, 0x088CEF70 gives r for it; if r is not below the limit at self+0x5C+(self+0x74)*4,
// the entry at the index (self+0x70) is pushed: the list words are moved, and 0x088DF160 (a1 = self+0x18 owner word, a2 = old index,
// a3 = r) fills the node's +0x50. v0 = 0 on every path.
void func_088918F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, self + 4u);
        const u32 list = word(rt, owner + 0x628u);
        if (list != 0u) {
            ctx.gpr[4] = list;
            call_here(rt, ctx, 0x088CEF70u);
            const u32 r = ctx.gpr[2];
            const u32 index = word(rt, self + 0x74u);
            const u32 limit = word(rt, (index << 2) + self + 0x5Cu);
            if (!(static_cast<s32>(r) < static_cast<s32>(limit))) {
                const u32 previous = word(rt, self + 0x70u);
                const u32 node = (previous << 2) + self;
                ctx.gpr[5] = word(rt, self + 0x18u);
                ctx.gpr[4] = word(rt, self + 4u);
                put(rt, self + 0x70u, index);
                put(rt, self + 0x74u, previous);
                put(rt, node + 0x5Cu, r);
                ctx.gpr[6] = index;
                ctx.gpr[7] = r;
                call_here(rt, ctx, 0x088DF160u);
                put(rt, node + 0x50u, ctx.gpr[2]);
            }
        }
        ctx.gpr[2] = 0u;
    }
}
// a0 = a point (x at +0, y at +4), a1 = a closed polygon: N records of two floats (x, y) with N = the word at +0x40 of a1.
// Point-in-polygon edge test: for each edge from record k to record (k + 1) mod N, the cross product of the edge with the vector
// from the edge's start to the point must not be negative. v0 = 1 when no edge fails, 0 at the first that does; N = 0 gives 1.
// Leaf: f0 = the last cross product computed.
void func_088B6A3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 polygon = G[5];
    const u32 count = word(rt, polygon + 0x40u);
    ctx.fpr[7] = 0.0f;
    if (count == 0u) {
        G[2] = 1u;
        return;
    }
    const float px = float_at(rt, G[4]);
    const float py = float_at(rt, G[4] + 4u);
    for (u32 k = 0u; k < count; ++k) {
        const u32 current = polygon + 8u * k;
        const u32 next = polygon + 8u * (k + 1u == count ? 0u : k + 1u);
        const float x0 = float_at(rt, current);
        const float y0 = float_at(rt, current + 4u);
        const float x1 = float_at(rt, next);
        const float y1 = float_at(rt, next + 4u);
        const float cross = (x1 - x0) * (y0 - py) - (y1 - y0) * (x0 - px);
        ctx.fpr[0] = cross;
        if (cross < 0.0f) {
            G[2] = 0u;
            return;
        }
    }
    G[2] = 1u;
}
// a0 = self: 0x088DA788 (a0 = self's +0, a1 = +0x10) gives an entry whose two words at +0x14 and +0x18 must be equal; then, unless the
// entry's point (f0) is below the reference (f1 = +0xC), 0x088FE518 (a0 = self's +0xC) and 0x088FB144 (floats f12 = self+0x138, f13, f14
// from the entry) decide v0 = (result > 0). v0 = 0 otherwise.
void func_088CFC48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[5] = word(rt, self + 0x10u);
    ctx.gpr[4] = word(rt, self);
    call_here(rt, ctx, 0x088DA788u);
    const u32 entry = ctx.gpr[2];
    const bool differs = word(rt, entry + 0x14u) != word(rt, entry + 0x18u);
    u32 result = 0u;
    if (!differs) {
        ctx.fpr[1] = float_at(rt, entry + 0xCu);
        ctx.fpr[0] = float_at(rt, entry);
        if (!(ctx.fpr[0] < ctx.fpr[1])) {
            ctx.gpr[4] = word(rt, self + 0xCu);
            call_here(rt, ctx, 0x088FE518u);
            ctx.fpr[12] = float_at(rt, self + 0x138u);
            ctx.fpr[14] = float_at(rt, entry);
            ctx.fpr[13] = float_at(rt, entry + 4u);
            ctx.gpr[4] = ctx.gpr[2];
            call_here(rt, ctx, 0x088FB144u);
            result = static_cast<s32>(ctx.gpr[2]) > 0 ? 1u : 0u;
        }
    }
    ctx.gpr[2] = result;
}
// a0 = self: 0x088E48DC on self+0x640 (self+0xB0 cleared first); when it answers nonzero, 0x088E48B0 on the same object. If that
// answers 0, the word at self+0x130 gets its byte flags set (+0x1A, self+0x5BF = 1, self+0x5C4 = 1); otherwise, if self+0x134 is set,
// its virtual at +0x3C runs with the frame words. Then 0x088E4910 on self+0x640.
void func_088DBE80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = word(rt, self + 0x640u);
    put(rt, self + 0xB0u, 0u);
    call_here(rt, ctx, 0x088E48DCu);
    ctx.gpr[5] = frame.at(0u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = word(rt, self + 0x640u);
        call_here(rt, ctx, 0x088E48B0u);
        if (ctx.gpr[2] == 0u) {
            const u32 sub = word(rt, self + 0x130u);
            ctx.gpr[2] = 1u;
            store8(sub + 0x1Au, load8(sub + 1u));
            store8(self + 0x5BFu, static_cast<std::uint8_t>(1u));
            put(rt, self + 0x5C4u, 1u);
        } else {
            const u32 hook = word(rt, self + 0x134u);
            ctx.gpr[4] = hook;
            if (hook != 0u) {
                const u32 method = word(rt, word(rt, hook) + 0x3Cu);
                ctx.gpr[6] = word(rt, frame.at(0u));
                ctx.gpr[7] = word(rt, frame.at(4u));
                ctx.gpr[5] = frame.at(0u);
                ctx.gpr[4] = hook;
                call_indirect(rt, ctx, method, {});
            }
        }
        ctx.gpr[4] = word(rt, self + 0x640u);
        call_here(rt, ctx, 0x088E4910u);
    }
}
// a0 = self, a1 = floats out, a2 = ints out: when self+0x2E4 holds a record whose byte +3 is set, three floats (+0x20 + 4k) go to a1 and
// zeros to a2, then the record's float +0x2C goes to a2+4 and v0 = 1; otherwise six words of zero are written and v0 = 0.
void func_088E7FEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 floats_out = ctx.gpr[5];
    const u32 ints_out = ctx.gpr[6];
    const u32 first = word(rt, self + 0x2E4u);
    bool copy = false;
    if (first != 0u) copy = load8(first + 3u) != 0u;
    if (copy) {
        u32 source = first;
        for (u32 k = 0u; k < 3u; ++k) {
            if (k != 0u) source = word(rt, self + 0x2E4u);
            ctx.fpr[0] = float_at(rt, source + (k << 2) + 0x20u);
            put_float(rt, floats_out + (k << 2), ctx.fpr[0]);
            put(rt, ints_out + (k << 2), 0u);
        }
        const u32 record = word(rt, self + 0x2E4u);
        ctx.fpr[0] = float_at(rt, record + 0x2Cu);
        put_float(rt, ints_out + 4u, ctx.fpr[0]);
        ctx.gpr[2] = 1u;
    } else {
        for (u32 i = 0u; i < 12u; i += 4u) {
            put(rt, floats_out + i, 0u);
            put(rt, ints_out + i, 0u);
        }
        ctx.gpr[2] = 0u;
    }
}
// a0 = self: sets the vtable word at +0 and the fields +0x196 (1), +0x198 (0x12345678), +0x194/+0x195/+0x197 (0); 0x08B36018 on self+0x2C
// (a1 = 0, a2 = 0x164); 0x08B2B4D8 (a0 = 0x40, a1 = 0x4000) gives the word at +4; floats 4.0 and 1.0 go to +0x19C and +0x1A0, +0x24 = 0.
// Tail call 0x088F2BE8 with self.
void func_088F2C60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CC3C58u;
        put(rt, self, ctx.gpr[2]);
        store8(self + 0x196u, static_cast<std::uint8_t>(1u));
        ctx.gpr[2] = 0x12345678u;
        put(rt, self + 0x198u, ctx.gpr[2]);
        store8(self + 0x194u, static_cast<std::uint8_t>(0u));
        store8(self + 0x195u, static_cast<std::uint8_t>(0u));
        store8(self + 0x197u, static_cast<std::uint8_t>(0u));
        ctx.gpr[4] = self + 0x2Cu;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0x164u;
        call_here(rt, ctx, 0x08B36018u);
        ctx.gpr[4] = 0x40u;
        ctx.gpr[5] = 0x4000u;
        call_here(rt, ctx, 0x08B2B4D8u);
        ctx.fpr[0] = std::bit_cast<float>(0x40800000u);
        ctx.fpr[1] = std::bit_cast<float>(0x3F800000u);
        put(rt, self + 4u, ctx.gpr[2]);
        ctx.gpr[4] = self;
        put_float(rt, self + 0x19Cu, ctx.fpr[0]);
        put_float(rt, self + 0x1A0u, ctx.fpr[1]);
        put(rt, self + 0x24u, 0u);
    }
    jump(ctx, 0x088F2BE8u);
}
// a0 = out, a1 = source: when source+4 is set, 0x08900D94 (a1 = that) fills a three-word value in the frame; otherwise when source's
// word is set, 0x089032FC does the same from the frame's second triple. The filled triple (words +0, +4, +8 of the frame) goes to out
// (+0, +4, +8). v0 = out.
void func_088FAD1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[3] = G[5]; G[16] = G[4]; G[4] = frame.at(0u); G[2] = word(rt, G[5] + 4u); G[5] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08900D94u); G[2] = word(rt, frame.at(4u)); G[4] = word(rt, frame.at(8u)); G[3] = word(rt, frame.at(0u)); put(rt, G[16] + 4u, G[2]); put(rt, G[16], G[3]); put(rt, G[16] + 8u, G[4]); } else { G[2] = word(rt, G[3]); G[4] = frame.at(0x10u); G[5] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x089032FCu); G[2] = word(rt, frame.at(0x14u)); G[4] = word(rt, frame.at(0x18u)); G[3] = word(rt, frame.at(0x10u)); put(rt, G[16] + 4u, G[2]); put(rt, G[16], G[3]); put(rt, G[16] + 8u, G[4]); } } G[2] = G[16]; } G[16] = s0; }
void func_0891A3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CC5AE8u;
        put(rt, self, ctx.gpr[2]);
        const u32 owner = word(rt, self + 0x204u);
        ctx.gpr[4] = owner;
        if (owner != 0u) {
            const u32 vtable = word(rt, owner);
            ctx.gpr[2] = vtable;
            call_here(rt, ctx, word(rt, vtable + 4u));
            put(rt, self + 0x204u, 0u);
        }
        ctx.gpr[2] = 0x08CC6130u;
        ctx.gpr[4] = self;
        put(rt, self + 0x20Cu, ctx.gpr[2]);
        for (const u32 off : {0x3CCu, 0x3A0u, 0x374u, 0x348u, 0x31Cu, 0x2F0u, 0x2C4u, 0x294u, 0x268u, 0x238u}) put(rt, self + off, ctx.gpr[2]);
        call_here(rt, ctx, 0x08925FF8u);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
void func_0894F63C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, self);
        call_here(rt, ctx, 0x089552F4u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x0894CF78u);
        const u32 resolved = ctx.gpr[2];
        ctx.gpr[5] = resolved;
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08945664u);
        const u32 owner = word(rt, self + 8u);
        ctx.gpr[4] = word(rt, self + 0xCu);
        const u32 flag = (load8(owner + 0x5F9u) ^ 2u) != 0u ? 1u : 0u;
        call_here(rt, ctx, 0x08949A08u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = resolved;
        ctx.gpr[6] = flag;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = 0x08CE0000u;
            ctx.gpr[6] = 0u;
            if (load8(0x08CDE084u) == 0u) ctx.gpr[6] = flag;
        }
    }
    jump(ctx, 0x0895FFBCu);
}
void func_0896545C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    u32 candidate = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x118u), {});
    u32 answer = 0u;
    while (candidate != 0u) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = arg;
        ctx.gpr[6] = candidate;
        answer = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x11Cu), {});
        if (answer != 0u) break;
        ctx.gpr[4] = candidate;
        call_here(rt, ctx, 0x08965CE0u);
        candidate = ctx.gpr[2];
    }
    ctx.gpr[2] = answer;
}
// Writes two floats at a0 (out): x = self.+0xBC / ex when 0 < ex and y = self.+0xC0 / ey when 0 < ey, where (ex, ey) are the two floats
// 0x0896A35C writes for self (a1) into the frame; a component stays 0 otherwise. v0 = out.
void func_0896B164(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 self = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = frame.at(0u);
    ctx.gpr[8] = frame.at(4u);
    call_here(rt, ctx, 0x0896A35Cu);
    const float extent_x = float_at(rt, frame.at(0u));
    const float extent_y = float_at(rt, frame.at(4u));
    float scale_x = 0.0f;
    float scale_y = 0.0f;
    if (0.0f < extent_x) {
        ctx.fpr[0] = float_at(rt, self + 0xBCu);
        scale_x = ctx.fpr[0] / extent_x;
    }
    if (0.0f < extent_y) {
        ctx.fpr[0] = float_at(rt, self + 0xC0u);
        scale_y = ctx.fpr[0] / extent_y;
    }
    put_float(rt, out, scale_x);
    put_float(rt, out + 4u, scale_y);
    ctx.gpr[2] = out;
}

// Stores into the field a0+0x12C a handle from one of two builders. a1 points at a word: when it is 0 the handle at frame+4 is built by
// 0x08A399C0(handle, 0x08CF6ED8); otherwise frame+0 is built by 0x08A39AF0. The handle is stored into the field by 0x08A5BAD8 (unless
// the field already holds it) and released by 0x08A5B9EC. v0 = the release's answer.
// a0 = self: sets the vtable word at +0 to 0x08CC5AE8; the object at self+0x204 (if any) is finished through its virtual at +4, then the
// word is cleared. Eleven words (+0x20C and ten others) get 0x08CC6130, and 0x08925FF8 runs on self. Tail call 0x08B64654 with self.
// a0 = self: 0x089552F4 (a0 = self) gives a value that 0x0894CF78 resolves against the object at *self; the result goes to 0x08945664
// (a0 = self). Then the byte at self+8's +0x5F9 (xor 2) gives a flag for 0x08949A08 (a0 = self+0xC). A nonzero answer sets v0 = 0x08CE0000,
// and the third argument is then the flag unless the byte at 0x08CDE084 is set. Tail call 0x0895FFBC.
// a0 = self, a1 = arg: 0x118 of self's vtable gives a first candidate (v0); while it is not 0, self's virtual at +0x11C answers for
// (self, arg, candidate); a nonzero answer ends the walk, else 0x08965CE0 gives the next candidate. v0 = the last answer (0 if none).
void func_0898E268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4] + 0x12Cu; G[2] = word(rt, G[5]); G[4] = G[18]; if (G[2] == 0u) { G[5] = 0x08CF6ED8u; call_here(rt, ctx, 0x08A399C0u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A39AF0u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }

// a2 == 0 only: 0x0899DD60 builds an object in frame+4; its word at +0x13C, bit 4, goes to 0x08A85B1C with frame+0, frame+0 is stored
// into self by 0x08A5BAD8 when different, and both handles are released by 0x08A5B9EC. a2 != 0 does nothing.
void func_0899F5CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    if (ctx.gpr[6] == 0u) {
        const u32 handle = frame.at(4u);
        ctx.gpr[4] = handle;
        call_here(rt, ctx, 0x0899DD60u);
        const u32 object = word(rt, handle);
        ctx.gpr[4] = 0x08CA496Cu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[5] = (word(rt, object + 0x13Cu) >> 4) & 1u;
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = self;
        if (self != frame.at(0u)) {
            ctx.gpr[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = handle;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}

// a2 > 0: 0x089B3840 builds an object in frame+0 (asserted, 0x08CA567C); the object behind *a3 (asserted, 0x08CA5650) has its virtual
// +0x3C called; 0x089B34B0(owner, answer != 0) follows; frame+0 is released by 0x08A5B9EC.
// a3 = a pointer to an object pointer, a2 = count. When count > 0: 0x089B3840 fills the frame slot sp+0 (the first object);
// both objects are checked against null (0x08A5BB7C with 0x08CA567C and 0x08CA5650), the second's virtual at +0x3C is called on
// it, and 0x089B34B0(first, result != 0) follows. The slot is released with 0x08A5B9EC.
void func_089B3880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x089B3840u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA567Cu; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA5650u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x089B34B0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }

// a2 > 0: 0x089BEE4C builds an object in frame+0 (asserted, 0x08CA5EB4); the object behind *a3 (asserted, 0x08CA5E6C) has its virtual
// +0x54 called; its float result (f12) and the frame object go to 0x089BF5D0; frame+0 is released by 0x08A5B9EC.
void func_089BF634(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 slot_ref = ctx.gpr[7];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x089BEE4Cu);
        const u32 owner = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CA5EB4u;
        if (owner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 object = word(rt, slot_ref);
        ctx.gpr[4] = 0x08CA5E6Cu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vptr = word(rt, object);
        const u32 method = word(rt, vptr + 0x54u);
        ctx.gpr[2] = method;
        ctx.gpr[3] = vptr;
        ctx.gpr[4] = object;
        call_here(rt, ctx, method);
        ctx.fpr[12] = ctx.fpr[0];
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x089BF5D0u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}

// a2 > 0: 0x08A3A9D0 builds an object in frame+0 (asserted, 0x08CAD544); the object behind *a3 (asserted, 0x08CAD518) has its virtual
// +0x54 called, its float result goes to 0x08A3A7C8 with the frame object; frame+0 is released by 0x08A5B9EC.
void func_08A3B4B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 slot_ref = ctx.gpr[7];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A3A9D0u);
        const u32 owner = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CAD544u;
        if (owner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 object = word(rt, slot_ref);
        ctx.gpr[4] = 0x08CAD518u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vptr = word(rt, object);
        const u32 method = word(rt, vptr + 0x54u);
        ctx.gpr[2] = method;
        ctx.gpr[3] = vptr;
        ctx.gpr[4] = object;
        call_here(rt, ctx, method);
        ctx.fpr[12] = ctx.fpr[0];
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x08A3A7C8u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}

// The word at self+0x120 picks which of a3 / t0 gets frame+0 (the other is 0); the object at self+0x188 is asserted (0x08CA6984)
// and passed to 0x0896A35C. v0 = the call's answer, f0 = the float at frame+0.
void func_089CD6AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 flag = word(rt, self + 0x120u);
    const u32 object = word(rt, self + 0x188u);
    ctx.gpr[4] = 0x08CA6984u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = object;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    if (flag == 0u) {
        ctx.gpr[7] = 0u;
        ctx.gpr[8] = frame.at(0u);
    } else {
        ctx.gpr[7] = frame.at(0u);
        ctx.gpr[8] = 0u;
    }
    call_here(rt, ctx, 0x0896A35Cu);
    ctx.fpr[0] = float_at(rt, frame.at(0u));
}

// Same as 089CD6AC with the flag's sides swapped: flag == 0 gives a3 = frame+0 and t0 = 0.
void func_089CD9C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 flag = word(rt, self + 0x120u);
    const u32 object = word(rt, self + 0x188u);
    ctx.gpr[4] = 0x08CA6984u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = object;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    if (flag == 0u) {
        ctx.gpr[7] = frame.at(0u);
        ctx.gpr[8] = 0u;
    } else {
        ctx.gpr[7] = 0u;
        ctx.gpr[8] = frame.at(0u);
    }
    call_here(rt, ctx, 0x0896A35Cu);
    ctx.fpr[0] = float_at(rt, frame.at(0u));
}

// a0 = self, a1 = source: 0x08B20920(handle, 0x08C8CCC4) then 0x08B20968(handle, bit 6 of the word at source+0x14C) build a handle in
// frame+4; if the answer is non-zero 0x08B85EB8 fills self from it, else self's vtable becomes 0x08D74FDC. v0 = self.
void func_089CD884(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 handle = frame.at(4u);
    ctx.gpr[4] = handle;
    ctx.gpr[5] = 0x08C8CCC4u;
    call_here(rt, ctx, 0x08B20920u);
    ctx.gpr[4] = handle;
    ctx.gpr[5] = (word(rt, source + 0x14Cu) >> 6) & 1u;
    call_here(rt, ctx, 0x08B20968u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[6] = frame.at(0u);
    if (ctx.gpr[2] != 0u) {
        call_here(rt, ctx, 0x08B85EB8u);
    } else {
        put(rt, self, 0x08D74FDCu);
    }
    ctx.gpr[2] = self;
}

// Same shape as 089CD884: 0x08B20968(handle, byte at source+0x63, low nibble) instead; the answer is the same.
void func_08A0F990(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 handle = frame.at(4u);
    ctx.gpr[4] = handle;
    ctx.gpr[5] = 0x08C8E004u;
    call_here(rt, ctx, 0x08B20920u);
    ctx.gpr[4] = handle;
    ctx.gpr[5] = static_cast<u32>(load8(source + 0x63u)) & 0xFu;
    call_here(rt, ctx, 0x08B20968u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[6] = frame.at(0u);
    if (ctx.gpr[2] != 0u) {
        call_here(rt, ctx, 0x08B85EB8u);
    } else {
        put(rt, self, 0x08D74FDCu);
    }
    ctx.gpr[2] = self;
}

// Same shape as 089CD884: 0x08B20968(handle, bits 20..23 of the word at source+0x60) instead; the answer is the same.
void func_08A0FA1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 handle = frame.at(4u);
    ctx.gpr[4] = handle;
    ctx.gpr[5] = 0x08C8E004u;
    call_here(rt, ctx, 0x08B20920u);
    ctx.gpr[4] = handle;
    ctx.gpr[5] = (word(rt, source + 0x60u) >> 20) & 0xFu;
    call_here(rt, ctx, 0x08B20968u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[6] = frame.at(0u);
    if (ctx.gpr[2] != 0u) {
        call_here(rt, ctx, 0x08B85EB8u);
    } else {
        put(rt, self, 0x08D74FDCu);
    }
    ctx.gpr[2] = self;
}

// a0 = self, a1 = source: self.+0x258 = 1.0f; then the 0x800 bytes from source (16-byte blocks, four words each, from source to
// source+0x800) are copied to self+0x264, the last word too. Tail-calls 0x08B34B1C with a0 = 0x08CF587C after 0x08B34880(0x08CF587C).
void func_089EDA30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = 0x08CF587Cu;
    call_here(rt, ctx, 0x08B34880u);
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
    put_float(rt, self + 0x258u, ctx.fpr[0]);
    const u32 end = source + 0x800u;
    u32 from = source;
    u32 to = self + 0x264u;
    u32 w1 = 0u;
    u32 w3 = 0u;
    do {
        const u32 w0 = word(rt, from);
        w1 = word(rt, from + 4u);
        const u32 w2 = word(rt, from + 8u);
        w3 = word(rt, from + 0xCu);
        put(rt, to, w0);
        from += 0x10u;
        to += 0x10u;
        put(rt, to - 0xCu, w1);
        put(rt, to - 8u, w2);
        put(rt, to - 4u, w3);
    } while (from != end);
    const u32 last = word(rt, from);
    put(rt, to, last);
    ctx.gpr[2] = last;
    ctx.gpr[3] = w1;
    ctx.gpr[4] = 0x08CF587Cu;
    ctx.gpr[5] = w3;
    ctx.gpr[6] = end;
    jump(ctx, 0x08B34B1Cu);
}

// 0x089FAEC0(self, other) decides: when it is non-negative, or 0x089FAEC0(other, ...) is non-negative after 0x089FAEC0 on self's
// route, v0 = 1 when the first answer and the last call's answer are equal; otherwise 0x08A0B1A4 gets 0x089F9B24(self) and 0x089F9B24(other).
void func_089FAEEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x089FAEC0u);
    const u32 first = ctx.gpr[2];
    bool same = static_cast<s32>(first) >= 0;
    if (!same) {
        ctx.gpr[4] = other;
        call_here(rt, ctx, 0x089FAEC0u);
        ctx.gpr[4] = self;
        same = static_cast<s32>(ctx.gpr[2]) >= 0;
    }
    if (same) {
        ctx.gpr[4] = other;
        call_here(rt, ctx, 0x089FAEC0u);
        ctx.gpr[2] = (first ^ ctx.gpr[2]) < 1u ? 1u : 0u;
    } else {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x089F9B24u);
        const u32 left = ctx.gpr[2];
        ctx.gpr[4] = other;
        call_here(rt, ctx, 0x089F9B24u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = left;
        call_here(rt, ctx, 0x08A0B1A4u);
    }
}

// a1 > 0: the object at a2 (asserted, 0x08CAB54C) has its virtual +0xC called with frame+4 as out-param; 0x08ABDCBC gets that word; if the
// record 0xC before it is not the 0x08D74FD0 sentinel, 0x08B60804 is asked, and on a result <= 0 0x08B8542C runs on it. v0 = 0x08D74FD0
// when the sentinel check skips (a1 <= 0 leaves v0 as it was).
void func_08A28D8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(ctx.gpr[5]) > 0) {
        const u32 object = word(rt, ctx.gpr[6]);
        ctx.gpr[4] = 0x08CAB54Cu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vptr = word(rt, object);
        const u32 method = word(rt, vptr + 0xCu);
        ctx.gpr[3] = vptr;
        ctx.gpr[5] = object;
        ctx.gpr[2] = method;
        ctx.gpr[4] = frame.at(4u);
        call_here(rt, ctx, method);
        ctx.gpr[4] = word(rt, frame.at(4u));
        call_here(rt, ctx, 0x08ABDCBCu);
        const u32 node = word(rt, frame.at(4u));
        ctx.gpr[3] = node;
        const u32 record = node - 0xCu;
        ctx.gpr[2] = 0x08D74FD0u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        ctx.gpr[4] = node - 4u;
        if (record != 0x08D74FD0u) {
            call_here(rt, ctx, 0x08B60804u);
            ctx.gpr[4] = record;
            ctx.gpr[5] = frame.at(0u);
            if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
    }
}

// a0 = self: its vtable becomes 0x08CBE590; if the global 0x08CF6648 holds an object and the flag byte at 0x08CF664C is set, that object
// is passed to 0x08B097AC and 0x08B64654, the global is cleared and the flag too. Then 0x08A780B0(self) and a tail call of 0x08A5BC54
// with (self, 0x14, 4).
void func_08A2E840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self, 0x08CBE590u);
        const u32 owner = word(rt, 0x08CF6648u);
        if (owner != 0u && load8(0x08CF664Cu) != 0u) {
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08B097ACu);
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08B64654u);
            put(rt, 0x08CF6648u, 0u);
            store8(0x08CF664Cu, 0u);
        }
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x14u;
    ctx.gpr[6] = 4u;
    jump(ctx, 0x08A5BC54u);
}

// The object at *a2 (asserted, 0x08CADA48) has its virtual +0x3C called; 0x08B21410(a1+0x14, that answer) follows, then 0x08A85B1C(frame+0,
// its result), 0x08A76ABC(self, frame+0), and frame+0 is released by 0x08A5B9EC. v0 = self.
void func_08A3F3CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 region = ctx.gpr[5] + 0x14u;
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, ctx.gpr[6]);
    ctx.gpr[4] = 0x08CADA48u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 vptr = word(rt, object);
    const u32 method = word(rt, vptr + 0x3Cu);
    ctx.gpr[3] = vptr;
    ctx.gpr[2] = method;
    ctx.gpr[4] = object;
    call_here(rt, ctx, method);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = region;
    call_here(rt, ctx, 0x08B21410u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = self;
}

// 0x08A70424(a0, a1, a2) decides; when it answers non-zero the result is 0. Otherwise the object at a0+0x14 (asserted, 0x08CB08FC) is
// tail-called through its virtual +0x10C with (object, a1, a2). A zero method does not jump.
void func_08A7043C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1_in = ctx.gpr[5];
    const u32 a2_in = ctx.gpr[6];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08A70424u);
        ctx.gpr[4] = 0x08CB0000u;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = 0u;
        } else {
            const u32 owner = word(rt, self + 0x14u);
            ctx.gpr[4] = 0x08CB08FCu;
            if (owner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            const u32 vptr = word(rt, owner);
            const u32 method = word(rt, vptr + 0x10Cu);
            ctx.gpr[3] = vptr;
            ctx.gpr[4] = owner;
            ctx.gpr[5] = a1_in;
            ctx.gpr[6] = a2_in;
            ctx.gpr[2] = method;
            ctx.gpr[25] = method;
            target = method;
        }
    }
    if (target != 0u) jump(ctx, target);
}

// a0 == 1 and a1 == 0xFFFF: 0x08B28DCC(0x08CFF450), then a tail call of 0x08A92114 with (0x08CFF434, 0x08CB131C, 0x38, 0x08A7BC90,
// 0x08A7F134, 0x08A7BCB4). a0 == 0 and a1 == 0xFFFF: tail call of 0x08B28DC4(0x08CFF450, 0xFFFF). Otherwise nothing.
void func_08A7BD0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        if (ctx.gpr[4] == ctx.gpr[2]) {
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08CFF450u;
            if (ctx.gpr[5] == ctx.gpr[2]) {
                call_here(rt, ctx, 0x08B28DCCu);
                ctx.gpr[4] = 0x08CFF434u;
                ctx.gpr[5] = 0x08CB131Cu;
                ctx.gpr[6] = 0x38u;
                ctx.gpr[7] = 0x08A7BC90u;
                ctx.gpr[8] = 0x08A7F134u;
                ctx.gpr[9] = 0x08A7BCB4u;
                target = 0x08A92114u;
            }
        } else {
            const bool zero = ctx.gpr[4] == 0u;
            ctx.gpr[4] = 0x08D00000u;
            if (zero) {
                ctx.gpr[2] = 0xFFFFu;
                ctx.gpr[4] = 0x08CFF450u;
                if (ctx.gpr[5] == ctx.gpr[2]) target = 0x08B28DC4u;
            }
        }
    }
    if (target != 0u) jump(ctx, target);
}

// a0 = value, a1 = slot, a2 = extra. v0 = *slot. When *slot is non-zero: value goes to frame+0, 0x08A76AAC(out = frame+4, frame+0) follows,
// then the object *slot (asserted, 0x08CA5CA0) has its virtual +0x20 called with (object, extra, out), and out is released by 0x08A5B9EC.
void func_089BAB88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 out = frame.at(4u);
    const u32 first = word(rt, slot);
    ctx.gpr[2] = first;
    ctx.gpr[3] = value;
    ctx.gpr[4] = out;
    ctx.gpr[5] = frame.at(0u);
    if (first != 0u) {
        put(rt, frame.at(0u), value);
        call_here(rt, ctx, 0x08A76AACu);
        ctx.gpr[4] = 0x08CA5CA0u;
        const u32 object = word(rt, slot);
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vptr = word(rt, object);
        const u32 method = word(rt, vptr + 0x20u);
        ctx.gpr[3] = vptr;
        ctx.gpr[2] = method;
        ctx.gpr[4] = object;
        ctx.gpr[5] = out;
        ctx.gpr[6] = extra;
        call_here(rt, ctx, method);
        ctx.gpr[4] = out;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}

// Fills the object at a0 from the range at a1 (begin word at +0, end word at +4). Its words are cleared, 0x08B35840(0x10, size) allocates
// a block of the range size rounded down to 32 bytes, 0x08C0D7F8(range begin, range end, block, frame+0) fills it. Result words: +0 = block,
// +4 = the answer, +8 = block + size, +0xC = -1.
void func_089FA398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; G[16] = word(rt, G[5] + 4u); G[2] = word(rt, G[5]); put(rt, G[4] + 4u, 0u); G[16] -= G[2]; G[16] &= ~0x1Fu; G[5] = G[16]; put(rt, G[4], 0u); G[4] = 0x10u; put(rt, G[17] + 8u, 0u); call_here(rt, ctx, 0x08B35840u); G[16] = G[2] + G[16]; put(rt, G[17], G[2]); G[7] = frame.at(0u); G[6] = G[2]; put(rt, G[17] + 4u, G[2]); G[5] = word(rt, G[18] + 4u); G[4] = word(rt, G[18]); put(rt, G[17] + 8u, G[16]); call_here(rt, ctx, 0x08C0D7F8u); G[3] = 0xFFFFFFFFu; put(rt, G[17] + 0xCu, G[3]); put(rt, G[17] + 4u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self, a1 = a pointer to an object pointer. Both objects (the one at a1 and the one at self's table) are guarded against null
// (0x08A5BB7C with 0x08CB1538). v0 = 1 when their +0x14 words are equal and their +0x18 words are equal, else 0.
void func_08A8091C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 slot = G[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, slot);
    if (first == 0u) {
        G[4] = 0x08CB1538u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    u32 same = 0u;
    if (word(rt, self + 0x14u) == word(rt, first + 0x14u)) {
        const u32 second = word(rt, slot);
        if (second == 0u) {
            G[4] = 0x08CB1538u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        same = word(rt, self + 0x18u) == word(rt, second + 0x18u) ? 1u : 0u;
    }
    G[2] = same;
}
// a0 = self, a1 = a pointer to an object pointer. Same walk as 0x08A8091C with the sense inverted: v0 = 1 when the +0x14 words
// differ, or when they are equal and the +0x18 words differ; 0 when both match. Both objects are guarded against null (0x08A5BB7C).
void func_08A809A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 slot = G[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, slot);
    if (first == 0u) {
        G[4] = 0x08CB1538u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    u32 different = 1u;
    if (word(rt, self + 0x14u) == word(rt, first + 0x14u)) {
        const u32 second = word(rt, slot);
        if (second == 0u) {
            G[4] = 0x08CB1538u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        different = word(rt, self + 0x18u) != word(rt, second + 0x18u) ? 1u : 0u;
    }
    G[2] = different;
}
void func_08A3F458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[6]); G[18] = G[4]; G[4] = 0x08CADA48u; G[17] = G[5] + 0x14u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B21590u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self, a1 = a source word. Allocates an object of 0x14 bytes (0x08B62344), gives it the vtable 0x08CD1F30, then the base
// 0x08A76AA0 at +4, the vtable 0x08CD22B8, and 0x08A76AAC(+8, source) with the source on the frame; sets +0xC to 1 and +0x10 to 0,
// and calls 0x08A851CC(self, object). v0 = self.
void func_08A9846C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 source = G[5];
    GuestFrame frame(ctx, 0x20u);
    G[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = G[2];
    put(rt, object, 0x08CD1F30u);
    G[4] = object + 4u;
    call_here(rt, ctx, 0x08A76AA0u);
    put(rt, object, 0x08CD22B8u);
    G[4] = object + 8u;
    G[5] = frame.at(0u);
    put(rt, frame.at(0u), source);
    call_here(rt, ctx, 0x08A76AACu);
    store8(object + 0xCu, 1u);
    put(rt, object + 0x10u, 0u);
    G[5] = object;
    G[4] = self;
    call_here(rt, ctx, 0x08A851CCu);
    G[2] = self;
}
// a0 = self: stores the vtable 0x08CD4A58 at self. The record at (the word at +0x24) - 0xC gets 0x08B60804(record + 0xC - 4, -1)
// unless it is the empty record 0x08D74FD0; then 0x08B8542C(record, frame) when that result is not positive. Finally
// 0x08B1E9F0(self + 0x14), 0x08A780B0(self) and 0x08A5BC54(self, 0x28, 4).
void func_08AB4698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD4A58u);
    const u32 link = word(rt, self + 0x24u);
    const u32 record = link - 0xCu;
    G[5] = 0xFFFFFFFFu;
    G[4] = link - 4u;
    if (record != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = record;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    G[4] = self + 0x14u;
    call_here(rt, ctx, 0x08B1E9F0u);
    G[4] = self;
    call_here(rt, ctx, 0x08A780B0u);
    G[4] = self;
    G[5] = 0x28u;
    G[6] = 4u;
    call_here(rt, ctx, 0x08A5BC54u);
}
// func_08AB4698 with other constants:
void func_08A70940(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCD860u);
    const u32 link = word(rt, self + 0x18u);
    const u32 record = link - 0xCu;
    G[5] = 0xFFFFFFFFu;
    G[4] = link - 4u;
    if (record != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = record;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    G[4] = self + 0x14u;
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = self;
    call_here(rt, ctx, 0x08A780B0u);
    G[4] = self;
    G[5] = 0x1Cu;
    G[6] = 4u;
    call_here(rt, ctx, 0x08A5BC54u);
}
// a0 = self, a1 = a record whose word at +4 is tested, a2 = a value, a3 & 0xFF = a flag, f12 / f13 = floats. When the record's
// word at +4 is zero: 0x08AD3BA4(a2, f12, f13) gives a value, and 0x08ABADE0(self, value, flag) is tail-called with the floats
// as they came in; otherwise v0 = 0. f20 / f21 are kept across the call.
void func_08ABAF40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 flag = G[7] & 0xFFu;
    const float f12 = ctx.fpr[12];
    const float f13 = ctx.fpr[13];
    const float f20 = ctx.fpr[20];
    const float f21 = ctx.fpr[21];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        if (word(rt, G[5] + 4u) == 0u) {
            G[4] = G[6];
            call_here(rt, ctx, 0x08AD3BA4u);
            G[5] = G[2];
            G[4] = self;
            G[6] = flag;
            tail = true;
        } else {
            G[2] = 0u;
        }
        ctx.fpr[12] = f12;
        ctx.fpr[13] = f13;
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
    }
    if (tail) jump(ctx, 0x08ABADE0u);
}
// a0 = self: clears the word at +0x40. When the count at +0x3C (halfword) is not zero, walks the table at +0x38 in records of
// 0x2C bytes: each record's object gets its virtual at +0x24 called with the record's address; a record whose word at +8 is not
// zero gets bit 2 set in its word at +0x20. The walk stops after count records.
void func_08AC1654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x10u);
    G[2] = load16(self + 0x3Cu);
    put(rt, self + 0x40u, 0u);
    if (G[2] != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        G[4] = word(rt, self + 0x38u);
        for (;;) {
            G[4] += offset;
            const u32 method = word(rt, word(rt, G[4]) + 0x24u);
            ++index;
            call_here(rt, ctx, method);
            const u32 record = word(rt, self + 0x38u) + offset;
            const u32 has_flag = word(rt, record + 8u);
            offset += 0x2Cu;
            if (has_flag != 0u) put(rt, record + 0x20u, word(rt, record + 0x20u) | 2u);
            G[2] = index < load16(self + 0x3Cu) ? 1u : 0u;  // v0 = the loop test, 0 on exit
            if (G[2] == 0u) break;
            G[4] = word(rt, self + 0x38u);
        }
    }
}
// a0 = self: 0x08B344E0(self + 8), then the byte at +0x25B2 is set to 1. A frame block (0x2000, self, 0x08AC6414, 0) goes to
// 0x08B2E314(1, 0, ...); its result goes to 0x08B2E134, and that result as a2 of 0x08B1B92C(block + 8, block, 0) gives the word
// at +0x25B8. Finally 0x08B3457C(self + 8).
void func_08AC67B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 inner = self + 8u;
    GuestFrame frame(ctx, 0x20u);
    G[4] = inner;
    call_here(rt, ctx, 0x08B344E0u);
    store8(self + 0x25B2u, 1u);
    put(rt, frame.at(4u), 0x2000u);
    put(rt, frame.at(0xCu), self);
    put(rt, frame.at(8u), 0x08AC6414u);
    put(rt, frame.at(0u), 0u);
    G[4] = 1u;
    G[5] = 0u;
    call_here(rt, ctx, 0x08B2E314u);
    G[4] = G[2];
    call_here(rt, ctx, 0x08B2E134u);
    G[6] = G[2];
    G[4] = frame.at(8u);
    G[5] = frame.at(0u);
    G[7] = 0u;
    call_here(rt, ctx, 0x08B1B92Cu);
    put(rt, self + 0x25B8u, G[2]);
    G[4] = inner;
    call_here(rt, ctx, 0x08B3457Cu);
}
// a0 = self: for each of the count (+0x32C, signed) entries of 0xF0 bytes from self, the object at entry + 0x4A0 gets 0x08B344E0,
// the float -0.05 is stored at entry + 0x4FC, and 0x08B3457C(object) runs. f20 is restored at the end.
void func_08ACD1F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x30u);
    const float saved20 = ctx.fpr[20];
    s32 count = static_cast<s32>(word(rt, self + 0x32Cu));
    if (count > 0) {
        ctx.fpr[20] = std::bit_cast<float>(0xBD4CCCCDu);
        u32 entry = self;
        s32 i = 0;
        do {
            const u32 object = entry + 0x4A0u;
            G[4] = object;
            call_here(rt, ctx, 0x08B344E0u);
            put_float(rt, entry + 0x4FCu, ctx.fpr[20]);
            G[4] = object;
            call_here(rt, ctx, 0x08B3457Cu);
            count = static_cast<s32>(word(rt, self + 0x32Cu));
            ++i;
            entry += 0xF0u;
        } while (i < count);
    }
    ctx.fpr[20] = saved20;
}
// a0..a3 = the arguments. Calls 0x08AEAB24 with a3 = 0x08C91D18, t0 = 0x08C91D10, t1 = 0x08C91D14 and keeps its v0. When a1 is
// not null and the byte at a1 is zero (lb, sign-extended), 0x08AD89EC(a1, a3 as given, a2) runs. v0 = the first result.
void func_08AEA178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 pointer = G[5];
    const u32 value = G[7];
    const u32 table = G[6];
    GuestFrame frame(ctx, 0x20u);
    G[8] = 0x08C91D10u;
    G[7] = 0x08C91D18u;
    G[9] = 0x08C91D14u;
    call_here(rt, ctx, 0x08AEAB24u);
    const u32 result = G[2];
    if (pointer != 0u) {
        G[2] = sext(load8(pointer), 8);
        G[4] = pointer;
        G[5] = value;
        G[6] = table;
        if (G[2] == 0u) call_here(rt, ctx, 0x08AD89ECu);
    }
    G[2] = result;
}
// a0 = self, a1 = source. f20 = f12 across 0x08B507B8(source), then 0x08AF43B4(self, source + 0x30) and 0x08AF43EC(self, source + 0x10).
// Then with k = f20 and the floats a = [source+0x24], b = [source+0x28], c = [source+0x20]: f12 = [self+0x14] - c*k,
// f13 = [self+0x18] - a*k, f14 = [self+0x1C] - b*k (f0 = [self+0x1C], f1 = [self+0x14]); tail-jumps to 0x08AF430C(self, ...).
void func_08AF4478(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = G[5]; G[16] = G[5]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B507B8u); G[4] = G[17]; G[5] = G[16] + 0x30u; call_here(rt, ctx, 0x08AF43B4u); G[4] = G[17]; G[5] = G[16] + 0x10u; call_here(rt, ctx, 0x08AF43ECu); ctx.fpr[0] = float_at(rt, G[16] + 0x24u); ctx.fpr[14] = float_at(rt, G[16] + 0x28u); ctx.fpr[12] = float_at(rt, G[16] + 0x20u); ctx.fpr[1] = float_at(rt, G[17] + 0x14u); ctx.fpr[14] = ctx.fpr[20] * ctx.fpr[14]; ctx.fpr[12] = ctx.fpr[12] * ctx.fpr[20]; ctx.fpr[20] = ctx.fpr[20] * ctx.fpr[0]; ctx.fpr[13] = float_at(rt, G[17] + 0x18u); ctx.fpr[0] = float_at(rt, G[17] + 0x1Cu); ctx.fpr[12] = ctx.fpr[1] - ctx.fpr[12]; ctx.fpr[13] = ctx.fpr[13] - ctx.fpr[20]; ctx.fpr[14] = ctx.fpr[0] - ctx.fpr[14]; G[4] = G[17]; ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; jump(ctx, 0x08AF430Cu); }
// a0 = self, a1 = an index (entries of 0xF0 bytes from word(self)). The entry's halfword at +0xE2 gets bit 0x80: when the bit was
// clear, 0x08C46E38(word(self + 0x2C), word(self + 0x30), frame slot = index) gives a value; 0x08C46DDC(self + 0x2C, value) runs
// when it differs from word(self + 0x30). v0 = the halfword with 0x80 set (0x80 when it was already set).
void func_08B01778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 index = G[5];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), index);
    const u32 entry = word(rt, self) + ((index << 8) - (index << 4));
    u32 result = load16(entry + 0xE2u) & 0x80u;
    if (result == 0u) {
        G[4] = word(rt, self + 0x2Cu);
        G[5] = word(rt, self + 0x30u);
        G[6] = frame.at(0u);
        call_here(rt, ctx, 0x08C46E38u);
        const u32 value = G[2];
        if (value != word(rt, self + 0x30u)) {
            G[4] = self + 0x2Cu;
            G[5] = value;
            call_here(rt, ctx, 0x08C46DDCu);
        }
        result = load16(entry + 0xE2u) | 0x80u;
        store16(entry + 0xE2u, result);
    }
    G[2] = result;
}
// a0 = self, a1 = a value (zero: nothing). With a1 != 0: 0x08B344E0(0x08D473C0), then on the record at word(self) + 0xD4: when its
// byte at +0x29 is set, 0x08B09530(record) must return a1; then the byte at +0x28 is cleared and v0 = 1. Otherwise v0 = 0.
// 0x08B3457C(0x08D473C0) ends both paths.
void func_08B09DE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 value = G[5];
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (value != 0u) {
        G[4] = 0x08D473C0u;
        call_here(rt, ctx, 0x08B344E0u);
        const u32 record = word(rt, self) + 0xD4u;
        bool ok = false;
        if (load8(record + 0x29u) != 0u) {
            G[4] = record;
            call_here(rt, ctx, 0x08B09530u);
            ok = G[2] == value;
        }
        if (ok) {
            store8(record + 0x28u, 0u);
            G[4] = 0x08D473C0u;
            call_here(rt, ctx, 0x08B3457Cu);
            result = 1u;
        } else {
            G[4] = 0x08D473C0u;
            call_here(rt, ctx, 0x08B3457Cu);
        }
    }
    G[2] = result;
}
void func_08B10EF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { G[3] = 0x08D40000u; G[2] = load8(0x08D47494u); GuestFrame frame(ctx, 0x10u); if (G[2] != 0u) tail = true; else { G[2] = 1u; store8(0x08D47494u, G[2]); call_here(rt, ctx, 0x08B17924u); G[16] = word(rt, 0x08D77350u); G[2] = 0x08D40000u; while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); call_here(rt, ctx, 0x08B10E58u); G[16] = word(rt, G[16]); G[2] = 0x08D40000u; } G[16] = word(rt, 0x08D47460u); while (G[16] != 0u) { G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08B10598u); G[2] = word(rt, G[16] + 8u); G[16] = G[2]; } } } G[16] = s0; if (tail) jump(ctx, 0x08B2E064u); }
void func_08B14E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[5] = G[6]; G[16] = G[4]; G[6] = G[7]; G[4] = frame.at(0u); G[7] = G[8]; G[8] = G[9] & 0xFFu; call_here(rt, ctx, 0x08B18534u); G[7] = frame.at(0u); G[6] = G[16]; G[8] = frame.at(0x30u); do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[6], G[2]); G[7] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[7] != G[8]); G[2] = word(rt, G[7] + 8u); G[3] = word(rt, G[7]); G[4] = word(rt, G[7] + 4u); put(rt, G[6] + 8u, G[2]); G[2] = G[16]; put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[4]); } G[16] = s0; }
// a0 = self: allocates 0x30 bytes (0x08B62344), 0x08B28D34(object) runs, flags +0x2C = 1 and +0x2D = 0, and the object is stored
// at self. Then a 0x10-byte block (word 0 = 0x08CD9310, word 4 = 1, word 8 = 1, word 0xC = object) is stored at self + 4 and
// the call tail-jumps to 0x08B8E380(self + 4, object, object, 1), with v0 = the block.
void func_08B1A2AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x10u);
        G[4] = 0x30u;
        call_here(rt, ctx, 0x08B62344u);
        const u32 object = G[2];
        G[4] = object;
        call_here(rt, ctx, 0x08B28D34u);
        store8(object + 0x2Cu, 1u);
        store8(object + 0x2Du, 0u);
        put(rt, self, object);
        G[4] = 0x10u;
        call_here(rt, ctx, 0x08B62344u);
        const u32 block = G[2];
        G[3] = 0x08CD9310u;
        G[7] = 1u;
        put(rt, block + 4u, G[7]);
        G[5] = object;
        G[4] = self + 4u;
        put(rt, block, G[3]);
        G[6] = object;
        put(rt, block + 8u, G[7]);
        put(rt, block + 0xCu, object);
        put(rt, self + 4u, block);
    }
    jump(ctx, 0x08B8E380u);
}
// a0 = a state, a1 = a key. State 1 with key 0xFFFF: 0x08B28DCC(0x08D68B00), then the object at 0x08D68AE8 gets the vtable
// 0x08D68AEC at +0x10 and +0xC and zero words at +0x14, +4, +8; v0 = the object. State 0 with key 0xFFFF: 0x08C4E874 is called
// with the object at 0x08D68AE8 and a1 = its word at +8, then the call tail-jumps to 0x08B28DC4 with a0 = 0x08D68B00.
// Any other input does nothing.
void func_08B1E484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; if (G[4] == G[2]) { G[2] = 0xFFFFu; G[4] = 0x08D68B00u; if (G[5] == G[2]) { call_here(rt, ctx, 0x08B28DCCu); G[2] = 0x08D68AE8u; G[3] = 0x08D68AECu; put(rt, G[2] + 0x10u, G[3]); put(rt, G[2] + 0x14u, 0u); put(rt, G[2] + 4u, 0u); put(rt, G[2] + 8u, 0u); put(rt, G[2] + 0xCu, G[3]); } } else { const bool zero = G[4] == 0u; G[4] = 0x08D70000u; if (zero) { G[2] = 0xFFFFu; G[4] = 0x08D68AE8u; if (G[5] == G[2]) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C4E874u); G[4] = 0x08D68B00u; target = 0x08B28DC4u; } } } } if (target != 0u) jump(ctx, target); }
// a0 = self, a1 = a source, a2 = a count. n = 0x08B28068(self, count, count) gives v0 and n = (v0 * 4 + 2) / 3 (multu by 0xAAAAAAAB,
// high word >> 1, + 1). base = source + 4 * min(count, 0x8000). The records at self: +0x10 = base + 2n, +0x18 = source,
// +0x20 = base, +0x28 = n. v0 = n.
void func_08B28090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 source = G[5];
    const u32 count = G[6];
    GuestFrame frame(ctx, 0x10u);
    G[5] = count;
    call_here(rt, ctx, 0x08B28068u);
    const std::uint64_t product = static_cast<std::uint64_t>((G[2] << 2) + 2u) * 0xAAAAAAABu;
    ctx.lo = static_cast<std::uint32_t>(product);
    ctx.hi = static_cast<std::uint32_t>(product >> 32);
    const u32 capped = count > 0x8000u ? 0x8000u : count;
    const u32 base = source + (capped << 2);
    const u32 n = (ctx.hi >> 1) + 1u;
    const u32 end = base + (n << 1);
    put(rt, self + 0x10u, end);
    put(rt, self + 0x18u, source);
    put(rt, self + 0x20u, base);
    put(rt, self + 0x28u, n);
    G[2] = n;
    G[3] = end;
    G[4] = base;
}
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
        G[2] = load8(flags + 0x400u);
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
    const u32 holder = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    if (slot == 0u) return;
    put(rt, slot, value);
    const u32 owner = word(rt, holder);
    const u32 next = slot + 4u;
    if (owner != 0u) {
        put(rt, owner + 8u, word(rt, owner + 8u) + 1u);
        ctx.gpr[2] = 1u;  // the `sc` result
        ctx.gpr[3] = owner + 8u;
    }
    const u32 old = word(rt, next);
    if (old != 0u) {
        const u32 count = word(rt, old + 8u);
        put(rt, old + 8u, count - 1u);
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = old + 8u;
        if (count == 1u) {
            const u32 vtable = word(rt, old);
            ctx.gpr[3] = vtable;
            call_indirect(rt, ctx, word(rt, vtable + 0xCu), {old, count});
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
// func_08B9EB88 with other constants:
void func_08B9EAA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x10u);
    G[4] = 0x400u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = G[2];
    put(rt, object, 0x08CBFF58u);
    u32 source = self + 4u;
    u32 dest = object + 4u;
    const u32 end = self + 0x3F4u;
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
    G[2] = (index << 6) - (index << 4);  // v0 / v1 as the original leaves them; the callee may hand them back
    G[3] = record + 4u;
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
    const u32 holder = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    if (slot == 0u) return;
    put(rt, slot, value);
    const u32 owner = word(rt, holder);
    const u32 next = slot + 4u;
    if (owner != 0u) {
        put(rt, owner + 8u, word(rt, owner + 8u) + 1u);
        ctx.gpr[2] = 1u;  // the `sc` result
        ctx.gpr[3] = owner + 8u;
    }
    const u32 old = word(rt, next);
    if (old != 0u) {
        const u32 count = word(rt, old + 8u);
        put(rt, old + 8u, count - 1u);
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = old + 8u;
        if (count == 1u) {
            const u32 vtable = word(rt, old);
            ctx.gpr[3] = vtable;
            call_indirect(rt, ctx, word(rt, vtable + 0xCu), {old, count});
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
HOT200(0x08B8CBD4u, func_08B8CBD4, Word);
HOT200(0x08BF2B34u, func_08BF2B34, Word);
HOT200(0x08BFDB48u, func_08BFDB48, Word);
HOT200(0x08BFF454u, func_08BFF454, Word);
HOT200(0x08C05C88u, func_08C05C88, Word);
HOT200(0x08C0BCDCu, func_08C0BCDC, Word);
HOT200(0x08BEB3F0u, func_08BEB3F0, Word);
HOT200(0x08BEE158u, func_08BEE158, Word);
HOT200(0x08BF428Cu, func_08BF428C, Word);
HOT200(0x08BF6720u, func_08BF6720, Word);
HOT200(0x08BFBFA0u, func_08BFBFA0, Word);
HOT200(0x08C00420u, func_08C00420, Word);
HOT200(0x08C03F58u, func_08C03F58, Word);
HOT200(0x08C07A2Cu, func_08C07A2C, Word);
HOT200(0x08C0A51Cu, func_08C0A51C, Word);
HOT200(0x08C153C8u, func_08C153C8, Word);
HOT200(0x08C1D980u, func_08C1D980, Word);
HOT200(0x08C1E914u, func_08C1E914, Word);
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
HOT200(0x08A70940u, func_08A70940, Word);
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
HOT200(0x08B9EAA8u, func_08B9EAA8, Word);
HOT200(0x08BA62F0u, func_08BA62F0, Word);
HOT200(0x08BC3114u, func_08BC3114, Word);
HOT200(0x08BC5CE0u, func_08BC5CE0, Word);
// HOT200(0x08C2C4E0u, func_08C2C4E0, Word);  // no comparable synthetic case yet
HOT200(0x08C3BF2Cu, func_08C3BF2C, Word);
HOT200(0x08C4230Cu, func_08C4230C, Word);
HOT200(0x08BCF958u, func_08BCF958, Word);
HOT200(0x08A978D4u, func_08A978D4, Word);
