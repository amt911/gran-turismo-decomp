// Hot batch 183: eighteen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_183 {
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

// Sized-array constructor tail: the member at +0x14 built by `member_init`, the base (0x08A780B0) built, then the caller tail-calls 0x08A5BC54.
void construct_members(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 member_init) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    call(rt, ctx, member_init, {self + 0x14u});
    call(rt, ctx, 0x08A780B0u, {self});
}
// The object at word(self + offset), `0x08A5BB7C(text)` first when it is null; the caller tail-calls with it.
u32 member_or_complain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 text) {
    const u32 member = word(rt, ctx.gpr[4] + offset);
    if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {text});
    return member;
}
// Allocate 0x14 bytes (0x08B62344), then `build(object, word(self + 0xC), 0)`; returns the object.
void allocate_and_build(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 build) {
    const u32 source = word(rt, ctx.gpr[4] + 0xCu);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, build, {object, source, 0u});
    ctx.gpr[2] = object;
}
// A vtable and two members, then 0x08B60DB8(self, 0, flag).
void construct_flagged(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 value_at_4, u32 value_at_8, u32 third) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 4u, value_at_4);
    put(rt, self, 0x08CDB798u);
    put(rt, self + 8u, value_at_8);
    call(rt, ctx, 0x08B60DB8u, {self, 0u, third});
}
// The vtable, the member at +8 built (0x08B61BC8) and the base (0x08B5C280); the caller tail-calls 0x08B64654.
void construct_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    call(rt, ctx, 0x08B61BC8u, {self + 8u});
    call(rt, ctx, 0x08B5C280u, {self});
}
// word(virtual +0x20 of self) minus the word at `field`; 0 when that field is zero.
void size_from_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 field) {
    const u32 self = ctx.gpr[4];
    u32 result = 0u;
    ctx.gpr[2] = word(rt, self + field);
    if (ctx.gpr[2] != 0u) {
        const u32 reported = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x20u), {self});
        result = reported - word(rt, self + field);
    }
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088095C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08808F2Cu, {slot, ctx.gpr[5], ctx.gpr[6], 1u, 0u});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_0881AE5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(call(rt, ctx, 0x0881AD9Cu, {self}));
    u32 done = 0u;
    if (index >= 0) {
        call(rt, ctx, 0x0881ACC0u, {self, static_cast<u32>(index) + 1u, 1u});
        done = 1u;
    }
    ctx.gpr[2] = done;
}
void func_0882A2D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0x0u);
    if (static_cast<s32>(ctx.gpr[6]) < 2) return;
    call(rt, ctx, 0x088297A8u, {slot, ctx.gpr[5], 0u});
    const u32 value = word(rt, slot);
    ctx.gpr[2] = value;
    if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_0882EA2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A85B1Cu, {slot, word(rt, 0x08CE0A00u)});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_0884C4E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    constexpr u32 kVtable = 0x08CBD348u;
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, kVtable);
    put(rt, self + 0x18u, 0xFFFFFFFFu);
    put(rt, self + 0x1Cu, 0xFFFFFFFFu);
    set_half(rt, self + 0x22u, 0u);
    set_half(rt, self + 0x20u, 0u);
    ctx.gpr[2] = kVtable;
}
// func_0884C4E4 with other constants:
void func_0884C49C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    constexpr u32 kVtable = 0x08CBD348u;
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, kVtable);
    put(rt, self + 0x18u, 0xFFFFFFFFu);
    put(rt, self + 0x1Cu, 0xFFFFFFFFu);
    set_half(rt, self + 0x22u, 0u);
    set_half(rt, self + 0x20u, 0u);
    ctx.gpr[2] = kVtable;
}
void func_0885E4DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 entry = word(rt, ctx.gpr[4]) + ctx.gpr[5] * 0x50u + 0x4120u;
    ctx.gpr[2] = (byte_at(rt, entry + 0x17u) != 0u && byte_at(rt, entry + 0x18u) == 0u && byte_at(rt, entry + 0x1Cu) != 0u) ? 1u : 0u;
}
void func_088663EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08B35254u, {word(rt, self)});
    put(rt, self, 0u);
    for (u32 slot = 1u; slot <= 0x40u; ++slot) put(rt, self + slot * 4u, 0xFFFFFFFFu);
    ctx.gpr[2] = 0x40u;
}
void func_0886AEDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 argument = ctx.gpr[5];
    u32 matched = 0u;
    if (argument != 0u) {
        const u32 found = call(rt, ctx, 0x0886A948u);
        matched = call(rt, ctx, 0x08B7B8C4u, {found, argument}) == 0u ? 1u : 0u;
    }
    ctx.gpr[2] = matched;
}
void func_08875878(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        target = call(rt, ctx, 0x0886B010u, {word(rt, self), 0u});
        if (target != 0u) {
            ctx.gpr[4] = word(rt, self);
            ctx.gpr[5] = 0u;
        }
    }
    if (target != 0u) tail_call(ctx, 0x0886B060u, {ctx.gpr[4], 0u});
}
void func_08875974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    u32 result = 1u;
    if (call(rt, ctx, 0x0886BAECu, {word(rt, self)}) == 0u)
        result = call(rt, ctx, 0x0886B120u, {word(rt, self)}) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
}
void func_088765D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, ctx.gpr[5]);
        put(rt, self + 4u, 0u);
        put(rt, self + 8u, 0u);
        call(rt, ctx, 0x08AD07B8u, {self + 0x10u});
        call(rt, ctx, 0x08AD04ACu, {self + 0x3E0u});
        call(rt, ctx, 0x0887BE64u, {self + 0x814u});
    }
    tail_call(ctx, 0x088763E8u, {self + 0x82Cu});
}
void func_08891708(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    tail_call(ctx, 0x088916C8u, {word(rt, ctx.gpr[4])});
}
void func_08893C78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self);
    const u32 payload = word(rt, object + 8u);
    ctx.gpr[2] = object;
    if (payload != 0u) {
        call(rt, ctx, 0x08B35254u, {payload});
        const u32 current = word(rt, self);
        ctx.gpr[2] = current;
        put(rt, current + 8u, 0u);
        put(rt, word(rt, self) + 4u, 0u);
    }
}
void func_08898EE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x088F8884u, {self});
    put(rt, self, 0x08CC2020u);
    call(rt, ctx, 0x08897B8Cu, {self + 0x20u});
    put(rt, self, 0x08CC2190u);
    set_byte(rt, self + 0x50u, 0u);
    ctx.gpr[2] = 0x08CC2190u;
}
void func_088A2544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 lock = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {word(rt, self + 4u) + 4u});
        lock = word(rt, self + 4u) + 4u;
        put(rt, self + 0xCu, ctx.gpr[5]);
        put(rt, self + 8u, 0u);
    }
    tail_call(ctx, 0x08B3457Cu, {lock});
}
void func_088A5AF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 destination = ctx.gpr[5];
    const u32 base = word(rt, word(rt, ctx.gpr[4]) + 0x4C8u);
    u32 first = 0u;
    for (u32 source = base + 0x1B30u; source != base + 0x1C30u; source += 0x10u, destination += 0x10u) {
        first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 third = word(rt, source + 8u);
        const u32 fourth = word(rt, source + 0xCu);
        put(rt, destination, first);
        put(rt, destination + 4u, second);
        put(rt, destination + 8u, third);
        put(rt, destination + 0xCu, fourth);
    }
    ctx.gpr[2] = first;
}
void func_088AC0C4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const float limit = std::bit_cast<float>(0x427B53D2u);
    const float value = ctx.fpr[12];
    ctx.fpr[1] = limit;
    if (std::fabs(value) < limit) {
        ctx.fpr[0] = value;
        return;
    }
    const bool negative = value < 0.0f;
    ctx.fpr[12] = negative ? std::bit_cast<float>(0xC27B53D2u) : limit;
    ctx.fpr[0] = ctx.fpr[12];
}
void func_088C6304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    put(rt, self + 4u, word(rt, source + 8u));
    ctx.fpr[0] = float_at(rt, source);
    put_float(rt, self + 8u, ctx.fpr[0]);
    const u32 result = call(rt, ctx, 0x088C5BF0u, {self, word(rt, source + 4u), word(rt, source + 0xCu), word(rt, source + 0x10u)});
    set_byte(rt, self + 0x14u, result);
}
void func_088E51D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    if (call(rt, ctx, 0x088E511Cu, {self, argument}) != 0u) call(rt, ctx, 0x088ECB44u, {word(rt, self), argument});
    const u32 owner = word(rt, self);
    ctx.gpr[2] = owner;
    set_byte(rt, owner + 0x514u, 0u);
}
void func_088E82E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    if (index != 0xFFFFFFFFu) {
        ctx.gpr[2] = word(rt, table + index * 4u + 0x2A4u);
        return;
    }
    u32 sum = 0u;
    for (u32 slot = 0u; slot < 3u; ++slot) sum += word(rt, table + slot * 4u + 0x2A4u);
    ctx.gpr[2] = sum;
}
void func_088E8688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 ready = word(rt, self + 0x2E4u);
    ctx.gpr[2] = ready;
    if (ready == 0u) return;
    const u32 target = word(rt, self + 0x24u);
    ctx.gpr[2] = target;
    if (target == 0u) return;
    const u32 busy = word(rt, self + 0x1Cu);
    ctx.gpr[2] = busy;
    if (busy != 0u) return;
    const u32 entry = call(rt, ctx, 0x088E7EA0u, {self});
    ctx.gpr[3] = 1u;
    set_byte(rt, entry + 5u, 1u);
}
void func_088EAA7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x088EAFA8u, {self, 0u});
    put(rt, self, 0x08CC3800u);
    const u32 handle = call(rt, ctx, 0x08B0979Cu, {self, 0u});
    put(rt, self + 0x538u, call(rt, ctx, 0x08B0A458u, {handle, 5u}));
}
void func_088F1310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        for (u32 offset = 4u; offset < 0x14u; offset += 4u) put(rt, self + offset, 0u);
        call(rt, ctx, 0x088F0FBCu, {self + 0x14u});
    }
    tail_call(ctx, 0x088F1308u, {self});
}
// func_088F1310 with other constants:
void func_088F1884(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        for (u32 offset = 4u; offset < 0x14u; offset += 4u) put(rt, self + offset, 0u);
        call(rt, ctx, 0x088F0FBCu, {self + 0x14u});
    }
    tail_call(ctx, 0x088F1308u, {self});
}
void func_088F77AC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const float limit = ctx.fpr[13];
    ctx.fpr[1] = -limit;
    if (!(ctx.fpr[12] < ctx.fpr[1])) {
        if (ctx.fpr[12] < 0.0f) ctx.fpr[12] = ctx.fpr[1];
        else if (ctx.fpr[12] < limit) ctx.fpr[12] = limit;
        ctx.fpr[0] = 0.0f;
    }
    ctx.fpr[0] = ctx.fpr[12];
}
void func_088F7BE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    if ((ctx.gpr[6] & 0xFFu) != 0u) set_byte(rt, self + 0xFDu, 0u);
    call(rt, ctx, 0x088F8734u, {self, self + 0xECu, argument});
    const u32 flags = word(rt, self + 0x100u) | 0x800u;
    ctx.gpr[2] = flags;
    put(rt, self + 0x100u, flags);
}
void func_0892981C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 destination = ctx.gpr[5];
    call(rt, ctx, 0x08928194u, {frame.at(0x0u), word(rt, ctx.gpr[4] + 8u)});
    ctx.fpr[2] = float_at(rt, frame.at(0x4u));
    ctx.fpr[1] = float_at(rt, frame.at(0x8u));
    ctx.fpr[0] = float_at(rt, frame.at(0x0u));
    put_float(rt, destination + 4u, ctx.fpr[2]);
    put_float(rt, destination, ctx.fpr[0]);
    put_float(rt, destination + 8u, ctx.fpr[1]);
}
void func_0893205C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 cached = word(rt, self + 0x18u);
    if (cached != 0u) {
        ctx.gpr[2] = word(rt, cached);
        return;
    }
    u32 result = 0xFFFFFFFFu;
    if (call(rt, ctx, 0x08931FF0u, {self, ctx.gpr[5], word(rt, self + 8u), word(rt, self + 0xCu)}) != 0u)
        result = word(rt, word(rt, self + 0x18u));
    ctx.gpr[2] = result;
}
void func_0886BD00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[5] = word(rt, G[5]) + 0x64u; G[4] = word(rt, G[4] + 4u) + 0x88u; call_here(rt, ctx, 0x0887D364u); G[4] = word(rt, G[16] + 4u); G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B1FC48u); }
void func_088A2A1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[5]; G[3] = word(rt, G[4] + 0xCu) + G[5]; G[7] = word(rt, G[4] + 4u); G[4] = sext(load8(G[3]), 8u); G[5] = G[6]; G[3] = ~G[4]; if (G[3] != 0u) G[2] = G[4]; G[4] = (G[2] << 7) - (G[2] << 2) + G[7]; G[2] <<= 2; call_with(rt, ctx, 0x088A2934u, 0x10u); }
void func_088A627C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4]); G[2] = load8(G[3] + 0x4CCu); G[16] = G[4]; if (G[2] != 0u) { store8(G[3] + 0x4CCu, 0u); call_here(rt, ctx, 0x088A5A0Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088A61A4u); G[3] = word(rt, G[16]); G[2] = 1u; store8(G[3] + 0x4CCu, 1u); } G[16] = s0; }
void func_0892A37C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] += 4u; G[16] = G[5]; G[2] = word(rt, G[5]); put(rt, G[17], G[2]); G[5] = word(rt, G[5] + 4u); call_here(rt, ctx, 0x0892A1F4u); G[5] = word(rt, G[16] + 8u); G[4] = G[17] + 0x10u; } G[16] = s0; G[17] = s1; jump(ctx, 0x0892A2C0u); }
// Table entry a2 (< 0x2C) at self + 0x13C: 1 when that object is set and 0x08938684 on it returns something other than -1, else 0.
void func_08936894(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[6];
    ctx.gpr[6] = index < 0x2Cu ? 1u : 0u;
    u32 result = 0u;
    if (index < 0x2Cu) {
        const u32 object = word(rt, self + (index << 2) + 0x13Cu);
        if (object != 0u) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x08938684u);
            result = ctx.gpr[2] + 1u != 0u ? 1u : 0u;
        }
    }
    ctx.gpr[2] = result;
}
// Constructor of the object at self: vtable 0x08CC6808, base 0x08B28DCC built on self + 0x14, then self + 0xC, 0x4 and 0x8 set to -1 and self + 0x10 to 0.
void func_08939FA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CC6808u);
    call(rt, ctx, 0x08B28DCCu, {self + 0x14u});
    constexpr u32 unset = 0xFFFFFFFFu;
    put(rt, self + 0xCu, unset);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 4u, unset);
    put(rt, self + 8u, unset);
    ctx.gpr[2] = unset;
}
// func_08939FA4 with other constants:
void func_08939F5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CC6808u);
    call(rt, ctx, 0x08B28DCCu, {self + 0x14u});
    constexpr u32 unset = 0xFFFFFFFFu;
    put(rt, self + 0xCu, unset);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 4u, unset);
    put(rt, self + 8u, unset);
    ctx.gpr[2] = unset;
}
void func_08947B50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CF2EC0u); ctx.fpr[1] = float_at(rt, 0x08CF2EC0u); G[3] = word(rt, G[4] + 8u); G[4] = 0x64u; ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[12]); G[6] = G[3] + 0x778u; G[2] = sext(load8(G[6] + 5u), 8u); G[3] = static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[1])); ctx.fpr[0] = std::bit_cast<float>(G[3]); G[2] += G[3]; G[3] = static_cast<std::int32_t>(G[2]) < 0x65 ? 1u : 0u; G[5] = sext(G[2], 8u); G[2] = static_cast<std::int32_t>(G[2]) < -0x64 ? 1u : 0u; if (G[3] != 0u) { G[4] = 0xFFFFFF9Cu; if (G[2] == 0u) G[4] = G[5]; } store8(G[6] + 5u, G[4]); }
// With a1 zero: 0x08A97A6C(slot), then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot); slot = sp + 0. Otherwise nothing.
void func_0896457C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0u);
    if (ctx.gpr[5] == 0u) {
        call(rt, ctx, 0x08A97A6Cu, {slot});
        if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
        call(rt, ctx, 0x08A5B9ECu, {slot});
    }
}
// 1 when 0x08966174 returns non-zero and the word at word(self + 0x80) + 0x30 has bit 0x400 set; else 0.
void func_0896716C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08966174u);
    u32 result = 0u;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[3] = word(rt, self + 0x80u);
        result = (word(rt, ctx.gpr[3] + 0x30u) & 0x400u) != 0u ? 1u : 0u;
    }
    ctx.gpr[4] = result;
    ctx.gpr[2] = result;
}
// 1 when 0x08966174 returns non-zero and the word at word(self + 0x80) + 0x30 has bit 0x800 set; else 0.
void func_089671B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08966174u);
    u32 result = 0u;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[3] = word(rt, self + 0x80u);
        result = (word(rt, ctx.gpr[3] + 0x30u) & 0x800u) != 0u ? 1u : 0u;
    }
    ctx.gpr[4] = result;
    ctx.gpr[2] = result;
}
// As 0896457C for the object at self + 0x24, with 0x08A76AAC(slot, 0x08CF6ED8) first (slot = sp + 0).
void func_0896D65C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4] + 0x24u;
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x08A76AACu, {slot, 0x08CF6ED8u});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08978574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x18Cu); G[5] = G[4] + 0x18Cu; G[6] = 0u; if (G[2] != G[5]) { G[3] = 0u; do { G[2] = word(rt, G[2]); G[3] += 1u; } while (G[5] != G[2]); G[6] = G[3]; } G[3] = word(rt, G[4] + 0x184u); G[4] += 0x184u; G[2] = 0u; if (G[3] != G[4]) { do { G[3] = word(rt, G[3]); G[2] += 1u; } while (G[3] != G[4]); } G[2] += G[6]; }
void func_0897E404(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x089BD4DCu); G[4] = G[2]; G[5] = G[16]; } G[16] = s0; if (G[2] != 0u) jump(ctx, 0x089A2BF8u); }
void func_0898949C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 second = ctx.gpr[5];
    u32 member;
    {
        GuestFrame frame(ctx, 0x10u);
        member = member_or_complain(rt, ctx, 0x1E0u, 0x08CA39B4u);
    }
    tail_call(ctx, 0x089CBFD4u, {member, second});
}
void func_089894E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = word(rt, G[4] + 0x1E0u); G[4] = 0x08CA39B4u; if (G[16] == 0u) { call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x089CC7A8u); }
// 0x08B344E0(0x08CF4994) with a1 kept, then self + 0x18 = a1, then tail-calls 0x08B3457C with a0 = 0x08CF4994.
void func_089A6EF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = 0x08CF4994u;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = 0x08CF4994u;
        put(rt, self + 0x18u, value);
    }
    jump(ctx, 0x08B3457Cu);
}
// As 089A6EF0 but the store goes to self + 0x1C.
void func_089A6F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = 0x08CF4994u;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = 0x08CF4994u;
        put(rt, self + 0x1Cu, value);
    }
    jump(ctx, 0x08B3457Cu);
}
// 0x08A87EEC(slot) with f12 = 60.0 (a1 = 0x42700000), then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot); slot = sp + 0.
void func_089ADF28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0u);
    ctx.gpr[1] = 0x42700000u;
    ctx.fpr[12] = 60.0f;
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A87EECu);
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_089B1CC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0x30u; G[7] = G[6]; G[6] = G[5]; G[17] = G[4]; G[5] = G[16]; call_here(rt, ctx, 0x089B1874u); G[4] = G[17]; G[5] = G[16]; G[6] = G[17] + 0x18u; } G[16] = s0; G[17] = s1; jump(ctx, 0x089AFA10u); }
void func_089B1FCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x30u; G[7] = G[5]; G[5] = G[17]; G[16] = G[4]; G[6] = 0u; call_here(rt, ctx, 0x089B1874u); G[4] = G[16]; G[5] = G[17]; G[6] = G[16] + 0x18u; } G[16] = s0; G[17] = s1; jump(ctx, 0x089AFA10u); }
// For each node of the list at self + 0xF4 (link at +0x54): 0x08BFD1D0(node, a1 & 0xFF). Leaves a0 = 0 when the list is non-empty.
void func_089B34B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 value = ctx.gpr[5] & 0xFFu;
    u32 node = word(rt, ctx.gpr[4] + 0xF4u);
    if (node != 0u) {
        do {
            ctx.gpr[4] = node;
            ctx.gpr[5] = value;
            call_here(rt, ctx, 0x08BFD1D0u);
            node = word(rt, node + 0x54u);
        } while (node != 0u);
        ctx.gpr[4] = node;
    }
}
void func_089C1FDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[1] = float_at(rt, G[4]); ctx.fpr[0] = float_at(rt, G[5]); const bool same = ctx.fpr[1] == ctx.fpr[0]; ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[13]); if (same) return; ctx.fpr[0] = ctx.fpr[1] + ctx.fpr[12]; ctx.fpr[1] = std::bit_cast<float>(bits_of(ctx.fpr[12]) & 0x7FFFFFFFu); put(rt, G[4], bits_of(ctx.fpr[0])); ctx.fpr[2] = float_at(rt, G[5]); ctx.fpr[0] = ctx.fpr[2] - ctx.fpr[0]; ctx.fpr[0] = std::bit_cast<float>(bits_of(ctx.fpr[0]) & 0x7FFFFFFFu); if (ctx.fpr[0] <= ctx.fpr[1]) put(rt, G[4], bits_of(ctx.fpr[2])); }
void func_089C6B90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCD190u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x188u; call_here(rt, ctx, 0x08AFB0F8u); G[4] = G[16]; call_here(rt, ctx, 0x089AE074u); G[4] = G[16]; G[5] = 0x260u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
// Initialises the object at self: 0x08A5B828(self) first, then vtable 0x08CCF240 and the member 0x08D74FDC at +0x14, +0xC and +0x10.
void func_089CC678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A5B828u);
    const u32 member = 0x08D74FDCu;
    put(rt, self + 0x14u, member);
    put(rt, self, 0x08CCF240u);
    put(rt, self + 0xCu, member);
    put(rt, self + 0x10u, member);
    ctx.gpr[3] = member;
    ctx.gpr[2] = 0x08CCF240u;
}
// Calls 0x0896A35C with a1 = a2 = 0, a3/t0 = sp + 0 (a3 when word(self + 0x120) is non-zero, else t0); returns the float at sp + 0 as f0.
void func_089CD978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 field = word(rt, ctx.gpr[4] + 0x120u);
    ctx.gpr[2] = field;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = field != 0u ? slot : 0u;
    ctx.gpr[8] = field != 0u ? 0u : slot;
    call_here(rt, ctx, 0x0896A35Cu);
    ctx.fpr[0] = float_at(rt, slot);
}
// Element of the array at word(self + entry) with index word(self + 0x178) << 2 (entry = self + 12 * count + 0x160), after 0x089CE170 (v0 = count << 2): word(word(entry) + (result << 2)).
void func_089CE1F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0x178u);
    const u32 entry = self + ((count << 4) - (count << 2) + 0x160u);
    ctx.gpr[2] = count << 2;
    call_here(rt, ctx, 0x089CE170u);
    ctx.gpr[3] = word(rt, entry) + (ctx.gpr[2] << 2);
    ctx.gpr[2] = word(rt, ctx.gpr[3]);
}
// Same as 089CE1F4 (a second registration of the same body).
void func_089CEFE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0x178u);
    const u32 entry = self + ((count << 4) - (count << 2) + 0x160u);
    ctx.gpr[2] = count << 2;
    call_here(rt, ctx, 0x089CE170u);
    ctx.gpr[3] = word(rt, entry) + (ctx.gpr[2] << 2);
    ctx.gpr[2] = word(rt, ctx.gpr[3]);
}
// 0x089F5948(slot, 0, 0) into a slot at sp + 0; then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot).
void func_089F59B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x089F5948u, {slot, 0u, 0u});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A0BE48(slot, 0, 0) into a slot at sp + 0; then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot).
void func_08A0BEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x08A0BE48u, {slot, 0u, 0u});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A76ACC(self), then self becomes an object with vtable 0x08CC6BD0, +0x18 = 1.0f, +0x14 = 0, bytes +0x1C and +0x1D = 0.
void func_08A0E8D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    ctx.gpr[2] = 0x08CC6BD0u;
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[0] = 1.0f;
    put(rt, self, ctx.gpr[2]);
    put(rt, self + 0x18u, ctx.gpr[1]);
    set_byte(rt, self + 0x1Du, 0u);
    put(rt, self + 0x14u, 0u);
    set_byte(rt, self + 0x1Cu, 0u);
}
// Virtual call of slot 0x1A4 on self; then tail-calls the slot 0x1A8 method (read before the call) with a0 = self, a1 = (result ^ 1) & 0xFF, v0 = result ^ 1.
void func_08A0F16C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 vtable = word(rt, self);
        tail = word(rt, vtable + 0x1A8u);
        const u32 answer = call_indirect(rt, ctx, word(rt, vtable + 0x1A4u), {self});
        ctx.gpr[2] = answer ^ 1u;
        ctx.gpr[4] = self;
        ctx.gpr[5] = ctx.gpr[2] & 0xFFu;
        ctx.gpr[25] = tail;
    }
    jump(ctx, tail);
}
// 0x08A11BF0(slot, 0, 0) into a slot at sp + 0; then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot).
void func_08A11C60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x08A11BF0u, {slot, 0u, 0u});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08A128FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 block = ctx.gpr[4];
    const u32 sum = word(rt, block + 0x8u) + word(rt, block + 0xCu);
    const u32 limit = word(rt, block + 0x10u);
    put(rt, block, word(rt, block) + 1u);
    put(rt, block + 0x8u, sum);
    ctx.gpr[3] = sum;
    if (sum < limit) {
        ctx.gpr[2] = 1u;
        return;
    }
    put(rt, block + 0x8u, sum - limit);
    ctx.gpr[2] = word(rt, block + 0x4u) + 1u;
    put(rt, block + 0x4u, ctx.gpr[2]);
}
// Two-word counter at self: word(self) += 1 and word(self+8) += word(self+0xC). When that sum is below
// word(self+0x10) it returns 1; otherwise word(self+8) takes sum - limit and word(self+4) += 1 (returned in v0).
void func_08A13654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x10u; G[17] = G[5] & 0xFFu; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = G[18]; store8(G[16] + 0x1F6u, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
void func_08A13B98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x10u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = G[18]; put(rt, G[16] + 0x784u, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
// Stores arg1 at self+0x64 after 0x08B344E0(self+0x68); then tail-calls 0x08B3457C with a0 = self+0x68.
void func_08A1AA24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 member = self + 0x68u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = member;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = member;
        put(rt, self + 0x64u, value);
    }
    jump(ctx, 0x08B3457Cu);
}
// Temporary at sp built by 0x08A983D8(temp, 0x08CF6ED8); when self is not the temporary, 0x08A5BAD8(self, word(temp)); then 0x08A5B9EC(temp).
void func_08A21A04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = 0x08CF6ED8u;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A983D8u);
    if (self != temp) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08A223C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_members(rt, ctx, 0x08CBE7F8u, 0x08AB86A8u);
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x18u, 4u});
}
// Temporary at sp built by 0x08A76AAC(temp, 0x08CF6ED8); when self is not the temporary, 0x08A5BAD8(self, word(temp)); then 0x08A5B9EC(temp).
void func_08A29A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = 0x08CF6ED8u;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A76AACu);
    if (self != temp) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Temporary at sp built by 0x08A85B1C(temp, word(0x08D69174)); when self is not the temporary, 0x08A5BAD8(self, word(temp)); then 0x08A5B9EC(temp).
void func_08A2B890(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[2] = high_half(0x08D69174u);
    ctx.gpr[5] = word(rt, 0x08D69174u);
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A85B1Cu);
    if (self != temp) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Temporary at sp built by 0x08A76AAC(temp, 0x08CF6ED8); when self is not the temporary, 0x08A5BAD8(self, word(temp)); then 0x08A5B9EC(temp).
void func_08A30E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = 0x08CF6ED8u;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A76AACu);
    if (self != temp) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Temporary at sp built by 0x08A6D2D4(temp, 0x08CFF348); when self is not the temporary, 0x08A5BAD8(self, word(temp)); then 0x08A5B9EC(temp).
void func_08A31B0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = 0x08CFF348u;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A6D2D4u);
    if (self != temp) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Keeps the float argument (f12) in f20 across a call: when word(self+0x1C) is null, 0x08A5BB7C(0x08CACEC8) runs first;
// then f12 and f20 are restored and 0x08A3A480 is tail-called with a0 = word(self+0x1C).
void func_08A35040(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float arg = ctx.fpr[12];
    const float saved = ctx.fpr[20];
    const u32 member = word(rt, ctx.gpr[4] + 0x1Cu);
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0x10u), bits_of(saved));
        if (member == 0u) {
            ctx.gpr[4] = 0x08CACEC8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.fpr[12] = arg;
    }
    ctx.fpr[20] = saved;
    ctx.gpr[4] = member;
    jump(ctx, 0x08A3A480u);
}
void func_08A352F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 second = ctx.gpr[5];
    u32 member;
    {
        GuestFrame frame(ctx, 0x10u);
        member = member_or_complain(rt, ctx, 0x18u, 0x08CACEC8u);
    }
    tail_call(ctx, 0x08A3A4A0u, {member, second & 0xFFu});
}
// Sets word(self) = vtable 0x08CD16E0; then 0x08A37DD0(1) and 0x08A780B0(self); then tail-calls
// 0x08A5BC54(self, 0x9DC, 4).
void func_08A38128(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD16E0u);
        ctx.gpr[4] = 1u;
        call_here(rt, ctx, 0x08A37DD0u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x9DCu;
    ctx.gpr[6] = 4u;
    jump(ctx, 0x08A5BC54u);
}
void func_08A39E1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_members(rt, ctx, 0x08CCC730u, 0x08C1B4A0u);
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x14Cu, 4u});
}
void func_08A3D188(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_members(rt, ctx, 0x08CD1A10u, 0x08B28BE0u);
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x40u, 4u});
}
void func_08A4CEDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[2] = float_at(rt, G[4] + 0x20u); ctx.fpr[1] = float_at(rt, G[4] + 0x50u); ctx.fpr[3] = float_at(rt, G[4] + 0x48u); G[1] = 0x41600000u; ctx.fpr[0] = 14.0f; ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[0]); ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[3]; ctx.fpr[0] = float_at(rt, G[4] + 0x28u); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[12]; ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[2]; put(rt, G[4] + 0x28u, bits_of(ctx.fpr[0])); G[2] = ctx.fpr[0] < ctx.fpr[1] ? 1u : 0u; }
// word(self) read before 0x08B1AC1C and again after it; the difference goes to *out (v1), v0 the callee's.
void func_08A4DF6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 before = word(rt, self);
    call(rt, ctx, 0x08B1AC1Cu);
    const u32 difference = word(rt, self) - before;
    ctx.gpr[3] = difference;
    put(rt, out, difference);
}
// vtable 0x08CB75B8, the member at +0x38 built by 0x08C1D728 from its own +8, vtable 0x08CB7440, then a tail call to
// 0x08A7D4E4(self).
void func_08A550A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    constexpr u32 kVtable = 0x08CB75B8u;
    constexpr u32 kBaseVtable = 0x08CB7440u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, kVtable);
        call(rt, ctx, 0x08C1D728u, {self + 0x38u, word(rt, self + 0x38u + 8u)});
        put(rt, self, kBaseVtable);
    }
    ctx.gpr[2] = kBaseVtable;
    tail_call(ctx, 0x08A7D4E4u, {self});
}
void func_08A5D3C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_members(rt, ctx, 0x08CCB870u, 0x08A69D68u);
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x18u, 4u});
}
// 0x08A5DEE8(slot, a1, word(self + 0x18), word(self + 0x1C)) fills the frame slot; then out is rebuilt from the slot
// (unless it is the slot) and the slot released.
void func_08A5EB24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A5DEE8u, {slot, out, word(rt, self + 0x18u), word(rt, self + 0x1Cu)});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A97A6C(slot, word(self + 0x14) == 0) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
void func_08A603F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = word(rt, self + 0x14u);
    call(rt, ctx, 0x08A97A6Cu, {slot, value < 1u ? 1u : 0u});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A5FA8C(slot, -word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
void func_08A6043C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = word(rt, self + 0x14u);
    call(rt, ctx, 0x08A5FA8Cu, {slot, 0u - value});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A5FA8C(slot, word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
void func_08A60484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = word(rt, self + 0x14u);
    call(rt, ctx, 0x08A5FA8Cu, {slot, value});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A5FA8C(slot, ~word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
void func_08A6089C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = word(rt, self + 0x14u);
    call(rt, ctx, 0x08A5FA8Cu, {slot, ~value});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// vtable 0x08CD2868, the member at +8 built by 0x08A69D68, vtable 0x08CD3638, then a tail call to
// 0x08A5BB84(self, 0xC).
void func_08A64C38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    constexpr u32 kVtable = 0x08CD2868u;
    constexpr u32 kBaseVtable = 0x08CD3638u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, kVtable);
        call(rt, ctx, 0x08A69D68u, {self + 8u});
        put(rt, self, kBaseVtable);
    }
    ctx.gpr[2] = kBaseVtable;
    tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}
// vtable 0x08CD2E08, the member at +8 built by 0x08A75A88, vtable 0x08CD3638, then a tail call to
// 0x08A5BB84(self, 0x14).
void func_08A66D24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD2E08u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 8u; call_here(rt, ctx, 0x08A75A88u); G[2] = 0x08CD3638u; put(rt, G[16], G[2]); G[4] = G[16]; G[5] = 0x14u; } G[16] = s0; jump(ctx, 0x08A5BB84u); }
// 0x08A6D2D4(slot, 0x08CFF348) fills the frame slot; then out is rebuilt from the slot (unless it is the slot) and
// the slot released.
void func_08A6D378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A6D2D4u, {slot, 0x08CFF348u});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// The byte argument goes into the frame slot and to the virtual at vtable +0x10C with a2 = 1; unless that returns 1,
// self +0x14 becomes 2 (v0 = 2 and v1 = 1 either way).
void func_08A71AB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    set_byte(rt, slot, ctx.gpr[5]);
    call_indirect(rt, ctx, word(rt, word(rt, self) + 0x10Cu), {self, slot, 1u});
    const bool accepted = ctx.gpr[2] == 1u;
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = 2u;
    if (!accepted) put(rt, self + 0x14u, 2u);
}
// 0x08A97A6C(slot, half(self + 0x14) == 0) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
void func_08A73C54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = sext(load16(self + 0x14u), 16u);
    call(rt, ctx, 0x08A97A6Cu, {slot, value < 1u ? 1u : 0u});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A85B1C(slot, -half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
void func_08A73C9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = sext(load16(self + 0x14u), 16u);
    call(rt, ctx, 0x08A85B1Cu, {slot, 0u - value});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A85B1C(slot, half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
void func_08A73CE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = sext(load16(self + 0x14u), 16u);
    call(rt, ctx, 0x08A85B1Cu, {slot, value});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A85B1C(slot, ~half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
void func_08A74104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = sext(load16(self + 0x14u), 16u);
    call(rt, ctx, 0x08A85B1Cu, {slot, ~value});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A83160(slot, a1, word(self + 0x18), word(self + 0x1C)) fills the frame slot; then out is rebuilt from the slot
// (unless it is the slot) and the slot released.
void func_08A83CC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A83160u, {slot, out, word(rt, self + 0x18u), word(rt, self + 0x1Cu)});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A85B1C(slot, word(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
void func_08A864B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = word(rt, self + 0x14u);
    call(rt, ctx, 0x08A85B1Cu, {slot, value});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A8B098(slot, a1, word(a1 + 0x18), word(a1 + 0x1C)) fills the frame slot, 0x08A76ABC(self, slot) builds self from
// it, the slot is released and self is returned.
void func_08A8B180(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A8B098u, {slot, source, word(rt, source + 0x18u), word(rt, source + 0x1Cu)});
    call(rt, ctx, 0x08A76ABCu, {self, slot});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    ctx.gpr[2] = self;
}
// 0x08A8B098(slot, a1, word(self + 0x18), word(self + 0x1C)) fills the frame slot; then out is rebuilt from the slot
// (unless it is the slot) and the slot released.
void func_08A8BAE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A8B098u, {slot, out, word(rt, self + 0x18u), word(rt, self + 0x1Cu)});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x08A8B098(slot, a1, 0, 0) fills the frame slot; then out is rebuilt from the slot (unless it is the slot) and the
// slot released.
void func_08A8BD1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A8B098u, {slot, ctx.gpr[5], 0u, 0u});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// Array at self+0x14 with end pointer word(self+0x18). When the last slot (end-4) is not self+0x20, 0x08A5BAD8(self+0x20,
// word(end-4)) runs; then the end pointer steps back by 4 and 0x08A5B9EC is tail-called (a0 = new end, a1 = old end).
void func_08A8C174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x14u;
    const u32 first = ctx.gpr[4] + 0x20u;
    const u32 last = word(rt, member + 4u) - 4u;
    ctx.gpr[2] = first;
    ctx.gpr[3] = last;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = first;
        if (first != last) {
            ctx.gpr[5] = word(rt, last);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        const u32 end = word(rt, member + 4u);
        ctx.gpr[5] = end;
        ctx.gpr[4] = end - 4u;
        put(rt, member + 4u, ctx.gpr[4]);
    }
    jump(ctx, 0x08A5B9ECu);
}
// Temporary at sp built by 0x08A76AB4(temp, 0x08CF6ED8); when self is not the temporary, 0x08A5BAD8(self, word(temp)); then 0x08A5B9EC(temp).
void func_08A8C6E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = 0x08CF6ED8u;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A76AB4u);
    if (self != temp) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Calls 0x08A719F0(self); sets word(self) = vtable 0x08CD3B28; 0x08A76AA0(self+0x1C); 0x08A94CE8(self+0x20);
// word(self+0x24) = 0; then tail-calls 0x08A93DD4(self).
void func_08A9402C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08A719F0u);
        put(rt, self, 0x08CD3B28u);
        ctx.gpr[4] = self + 0x1Cu;
        call_here(rt, ctx, 0x08A76AA0u);
        ctx.gpr[4] = self + 0x20u;
        call_here(rt, ctx, 0x08A94CE8u);
        put(rt, self + 0x24u, 0u);
    }
    ctx.gpr[4] = self;
    jump(ctx, 0x08A93DD4u);
}
// Temporary at sp built by 0x08A85B1C(temp, -(signed byte at arg0+0x14)); the target (arg1) is released as in 0x08A5BAD8/0x08A5B9EC.
void func_08A96A10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = 0u - sext(byte_at(rt, self + 0x14u), 8u);
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = target;
    if (target != temp) {
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Temporary at sp built by 0x08A85B1C(temp, signed byte at arg0+0x14); the target (arg1) is released as in 0x08A5BAD8/0x08A5B9EC.
void func_08A96A58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = sext(byte_at(rt, self + 0x14u), 8u);
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = target;
    if (target != temp) {
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Temporary at sp built by 0x08A85B1C(temp, ~(signed byte at arg0+0x14)); the target (arg1) is released as in 0x08A5BAD8/0x08A5B9EC.
void func_08A96E78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = ~sext(byte_at(rt, self + 0x14u), 8u);
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = target;
    if (target != temp) {
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Calls 0x08B85EB8(self, text, &temp): text is 0x08CB22F8 when the byte at arg1+0x14 is non-zero, else 0x08CB2300; returns self in v0.
void func_08A97728(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 flag = byte_at(rt, ctx.gpr[5] + 0x14u);
        ctx.gpr[5] = flag != 0u ? 0x08CB22F8u : 0x08CB2300u;
        ctx.gpr[4] = self;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08B85EB8u);
    }
    ctx.gpr[2] = self;
}
// func_08A97728 with other constants:
void func_08A976E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 flag = byte_at(rt, ctx.gpr[5] + 0x14u);
        ctx.gpr[5] = flag != 0u ? 0x08CB22F8u : 0x08CB2300u;
        ctx.gpr[4] = self;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08B85EB8u);
    }
    ctx.gpr[2] = self;
}
// Temporary at sp built by 0x08A97A6C(temp, byte at arg0+0x14 == 0); the target (arg1) is released as in 0x08A5BAD8/0x08A5B9EC.
void func_08A97F54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = byte_at(rt, self + 0x14u) < 1u ? 1u : 0u;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A97A6Cu);
    ctx.gpr[4] = target;
    if (target != temp) {
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08AA634C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[5] = frame.at(0u); G[6] = 4u; call_here(rt, ctx, 0x08AA61D8u); G[3] = load8(frame.at(1u)); G[2] = load8(frame.at(0u)); G[4] = load8(frame.at(2u)); G[5] = load8(frame.at(3u)); G[3] <<= 8; G[2] |= G[3]; G[4] <<= 16; G[2] |= G[4]; G[5] <<= 24; G[2] |= G[5]; }
void func_08AA9070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[16] = word(rt, G[4] + 4u); G[4] = 0x08CB30B0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; } G[16] = s0; ctx.fpr[20] = f20; jump(ctx, 0x08C31394u); }
void func_08AA9360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] & 0xFFFFu; G[16] = word(rt, G[4] + 4u); G[4] = 0x08CB30B0u; if (G[16] == 0u) { call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08C3132Cu); }
void func_08AA9480(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 second = ctx.gpr[5];
    u32 member;
    {
        GuestFrame frame(ctx, 0x10u);
        member = member_or_complain(rt, ctx, 4u, 0x08CB30B0u);
    }
    tail_call(ctx, 0x08C31314u, {member, second & 0xFFu});
}
void func_08AA95A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] & 0xFFu; G[16] = word(rt, G[4] + 4u); G[4] = 0x08CB30B0u; if (G[16] == 0u) { call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08C312F4u); }
// Object word(arg1+0xC), or null when that is null or its word(+4) is 0, is stored in a temp slot at sp and passed
// as a1 to 0x08AAE320 (a0 = self); returns self in v0.
void func_08AAE358(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    u32 object = word(rt, ctx.gpr[5] + 0xCu);
    if (object != 0u && word(rt, object + 4u) == 0u) object = 0u;
    put(rt, temp, object);
    ctx.gpr[5] = temp;
    call_here(rt, ctx, 0x08AAE320u);
    ctx.gpr[2] = self;
}
// Temporary at sp built by 0x08A97A6C(temp, halfword at arg0+0x14 == 0); the target (arg1) is released as in 0x08A5BAD8/0x08A5B9EC.
void func_08AB0B34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = static_cast<u32>(load16(self + 0x14u)) < 1u ? 1u : 0u;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A97A6Cu);
    ctx.gpr[4] = target;
    if (target != temp) {
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Temporary at sp built by 0x08A85B1C(temp, -(halfword at arg0+0x14)); the target (arg1) is released as in 0x08A5BAD8/0x08A5B9EC.
void func_08AB0B7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    ctx.gpr[5] = 0u - static_cast<u32>(load16(self + 0x14u));
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = target;
    if (target != temp) {
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08AB0BC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A85B1Cu, {slot, half_at(rt, self + 0x14u)});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08AB0FE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A85B1Cu, {slot, ~half_at(rt, self + 0x14u)});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08AB22E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A97A6Cu, {slot, byte_at(rt, self + 0x14u) < 1u ? 1u : 0u});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08AB2328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A85B1Cu, {slot, 0u - byte_at(rt, self + 0x14u)});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08AB2370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A85B1Cu, {slot, byte_at(rt, self + 0x14u)});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08AB2790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A85B1Cu, {slot, ~byte_at(rt, self + 0x14u)});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08AB481C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    constexpr u32 kMemberVtable = 0x08D74FD0u + 0xCu;
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD4A58u);
    call(rt, ctx, 0x08B1E97Cu, {self + 0x14u});
    put(rt, self + 0x24u, kMemberVtable);
    ctx.gpr[2] = kMemberVtable;
}
// 0x08A85B1C(slot, half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
// 0x08A85B1C(slot, ~half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// 0x08A97A6C(slot, byte(self + 0x14) == 0) fills the frame slot; then out is rebuilt from the slot (unless it is the
// 0x08A85B1C(slot, -byte(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// 0x08A85B1C(slot, byte(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// 0x08A85B1C(slot, ~byte(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// Base constructor: 0x08A76ACC(self), the vtable at +0, the member at +0x14 built by 0x08B1E97C, and the vtable at
// +0x24; returns that vtable address.
void func_08AB70A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = word(rt, G[4] + 0xCu); G[4] = 0x08CB4250u; if (G[16] == 0u) { call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08AAE4E4u); }
// Base constructor 0x08ABCD64 plus a vtable, then self is linked at the head of the global list at 0x08D77184; v0 is
// the list's old head.
void func_08ABB250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    constexpr u32 kListHead = 0x08D77184u;
    call(rt, ctx, 0x08ABCD64u, {self});
    put(rt, self, 0x08CD60C8u);
    const u32 previous = word(rt, kListHead);
    const u32 link = self + 0xCu;
    put(rt, link + 4u, self);
    put(rt, self + 0xCu, previous);
    put(rt, kListHead, link);
    ctx.gpr[2] = previous;
}
void func_08ACA4F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; if (G[5] != 0u) { call_here(rt, ctx, 0x08ACA4BCu); G[4] = 0x08D003E8u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B2EEB8u); G[2] = 0u; return; } } G[2] = 0x80001000u; }
void func_08ACA53C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; if (G[5] != 0u) { call_here(rt, ctx, 0x08ACA4BCu); G[4] = 0x08D003E8u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B2EE2Cu); G[2] = 0u; return; } } G[2] = 0x80001000u; }
void func_08ACC0F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08ACC0ECu); G[3] = word(rt, G[16] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16]); call_here(rt, ctx, G[2]); put(rt, G[16], 0u); put(rt, G[16] + 4u, 0u); } } G[16] = s0; }
void func_08ACC5DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x60u; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); call_here(rt, ctx, 0x08C7B180u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16] < 1u ? 1u : 0u; } G[16] = s0; G[17] = s1; }
void func_08ACC6BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08ACC6B4u); G[3] = word(rt, G[16] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16]); call_here(rt, ctx, G[2]); put(rt, G[16], 0u); put(rt, G[16] + 4u, 0u); } } G[16] = s0; }
void func_08ACD4A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] + 0x84u; G[4] = G[17]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[2] = 1u; G[4] = G[17]; store8(G[16] + 0xE2u, 1u); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16] + 0x58u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B28C44u); }
void func_08ACD86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] + 0x80u; G[4] = G[17]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[2] = 1u; G[4] = G[17]; store8(G[16] + 0xCAu, 1u); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16] + 0x54u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B28C44u); }
// 0x08AD5EC8(word(self + 0x29C)), then 0x08AD203C(self, a1, 0); the same member is reloaded and tail-called through
// 0x08AD5ED0.
void func_08AD2060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AD5EC8u, {word(rt, self + 0x29Cu)});
        call(rt, ctx, 0x08AD203Cu, {self, argument, 0u});
    }
    tail_call(ctx, 0x08AD5ED0u, {word(rt, self + 0x29Cu)});
}
// Clears the header at self (two halfwords) and the 24 halfwords from +0x1A, then fills four 0xC-byte entries from
// self with (0x1000, 0x3E8) at +0x22/+0x24.
void func_08AE68D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    set_half(rt, self, 0u);
    set_half(rt, self + 2u, 0u);
    u32 slot = self + 0x1Au;
    for (s32 left = 0x17; left >= 0; --left) {
        set_half(rt, slot, 0u);
        slot += 2u;
    }
    u32 entry = self;
    for (s32 left = 3; left >= 0; --left) {
        set_half(rt, entry + 0x22u, 0x1000u);
        set_half(rt, entry + 0x24u, 0x3E8u);
        entry += 0xCu;
    }
    ctx.gpr[2] = 0x3E8u;
    ctx.gpr[3] = 0xFFFFFFFFu;
}
void func_08AE6E4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[16] + 4u); for (;;) { G[2] = static_cast<std::int32_t>(word(rt, G[3] + 8u)) < 0 ? 1u : 0u; if (G[2] != 0u) G[3] = 0u; G[4] = G[3]; if (G[3] == 0u) break; call_here(rt, ctx, 0x08AE6DCCu); G[3] = word(rt, G[16] + 4u); } } G[16] = s0; }
// Walks the list at word(self + 0x18) + 4: an entry whose word +8 is negative becomes null and stops it, otherwise
// 0x08AE740C(entry) runs and the next head is reloaded; v0 = 1 when the walk stopped on that negative word.
void func_08AE74F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 list = ctx.gpr[4] + 0x18u;
    u32 result = 0u;
    for (;;) {
        u32 entry = word(rt, list + 4u);
        const bool negative = static_cast<s32>(word(rt, entry + 8u)) < 0;
        if (negative) entry = 0u;
        ctx.gpr[4] = entry;
        result = negative ? 1u : 0u;
        if (entry == 0u) break;
        call(rt, ctx, 0x08AE740Cu, {entry});
    }
    ctx.gpr[2] = result;
}
// 0x08AEB808(self), then the counter at +0x3C is decremented when it was above zero, then 0x08AEB82C.
void func_08AEFD48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08AEB808u, {self});
    u32 remaining = 0u;
    if (static_cast<s32>(word(rt, self + 0x3Cu)) - 1 > 0) remaining = word(rt, self + 0x3Cu) - 1u;
    put(rt, self + 0x3Cu, remaining);
    call(rt, ctx, 0x08AEB82Cu, {self});
}
void func_08B084A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); store8(G[4] + 0xACu, 0u); for (std::uint32_t offset = 4u; offset < 0x2Cu; offset += 4u) put(rt, G[4] + offset, 0u); call_here(rt, ctx, 0x08B08450u); G[2] = 1u; }
void func_08B094AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08D4744Cu); G[3] = word(rt, 0x08D4744Cu); const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[3]; G[16] = high_half(0x08D47448u); put(rt, 0x08D4744Cu, 0u); if (G[3] != 0u) { call_here(rt, ctx, 0x08B1B99Cu); G[4] = word(rt, 0x08D47448u); call_here(rt, ctx, 0x08B35254u); put(rt, 0x08D47448u, 0u); } } G[16] = s0; }
// Locks the member at +0x1E0 (0x08B344E0), sets +0x25C to -1, unlocks it (0x08B3457C) and returns 1.
void func_08B125A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 member = self + 0x1E0u;
    call(rt, ctx, 0x08B344E0u, {member});
    put(rt, self + 0x25Cu, 0xFFFFFFFFu);
    call(rt, ctx, 0x08B3457Cu, {member});
    ctx.gpr[2] = 1u;
}
// 0x08B34888(0x08D62BEC), then 0x08B1FBEC(0x08D62C78, self + 0x3C), then 0x08D62BEC is tail-called through
// 0x08B34B24.
void func_08B17A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {0x08D62BECu});
        call(rt, ctx, 0x08B1FBECu, {0x08D62C78u, self + 0x3Cu});
    }
    tail_call(ctx, 0x08B34B24u, {0x08D62BECu});
}
// Copies the a1 object into the frame slot through its virtual at +0xC, then builds self from the slot and releases
// it; returns self.
void func_08B19244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    const u32 object = word(rt, ctx.gpr[5]);
    ctx.gpr[2] = object;
    call(rt, ctx, word(rt, object + 0xCu), {slot});
    call(rt, ctx, 0x08B18A58u, {self, slot});
    call(rt, ctx, 0x08B18A98u, {slot});
    ctx.gpr[2] = self;
}
// (signed a0 * 0x15180 + a1 - 0xA8C0) as a 64-bit value in v0 (low) / v1 (high): the `mult`/`mflo`/`mfhi` pair of the
// original, with the carries of both 32-bit adds.
void func_08B1B620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(ctx.gpr[4])) * 0x15180;
    const u32 low = static_cast<u32>(static_cast<std::uint64_t>(product));
    const u32 high = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
    ctx.lo = low;
    ctx.hi = high;
    const u32 addend = ctx.gpr[5];
    const u32 sign = sra(addend, 31u);
    const u32 sum_low = low + addend;
    const u32 carry = sum_low < low ? 1u : 0u;
    const u32 sum_high = high + sign + carry;
    ctx.gpr[2] = sum_low + 0xFFFF5740u;
    const u32 borrow = ctx.gpr[2] < sum_low ? 1u : 0u;
    ctx.gpr[3] = sum_high - 1u + borrow;
}
// Sets the vtable at self and calls 0x08B1FA64(0x08D68C8C, self + 0x2C) and 0x08B28DC4(self + 4), then tail-calls
// 0x08B64654(self).
void func_08B23BA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD95E0u);
        call(rt, ctx, 0x08B1FA64u, {0x08D68C8Cu, self + 0x2Cu});
        call(rt, ctx, 0x08B28DC4u, {self + 4u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// Writes a four-byte tag (0xC5, 0xEE, 0xF7, 0xFF) at a1, then the negated flags word at self + 0x6C big-endian at
// a1 + 4; v0 is that negated value.
void func_08B286BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    set_byte(rt, out, 0xFFFFFFC5u);
    set_byte(rt, out + 1u, 0xFFFFFFEEu);
    set_byte(rt, out + 2u, 0xFFFFFFF7u);
    set_byte(rt, out + 3u, 0xFFFFFFFFu);
    const u32 value = 0u - word(rt, ctx.gpr[4] + 0x6Cu);
    set_byte(rt, out + 4u, value);
    set_byte(rt, out + 5u, value >> 8);
    set_byte(rt, out + 6u, value >> 16);
    set_byte(rt, out + 7u, value >> 24);
    ctx.gpr[2] = value;
}
// 0x08B2B118(self); when it returns a non-null object, its vtable's +0x18 is tail-called with (object, self), otherwise
// the function returns that null.
void func_08B2B188(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B2B118u); G[4] = G[2]; G[5] = G[16]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 0x18u); tail = true; } } G[16] = s0; if (tail) jump(ctx, G[25]); }
// 0x08B34888(0x08D68CC8), then the counter at 0x08D68CF4 grows by a0 and 0x08D68CC8 is tail-called through 0x08B34B24.
void func_08B2B490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 amount = ctx.gpr[4];
    constexpr u32 kCounter = 0x08D68CF4u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {0x08D68CC8u});
    }
    put(rt, kCounter, word(rt, kCounter) + amount);
    tail_call(ctx, 0x08B34B24u, {0x08D68CC8u});
}
void func_08B2D2CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[5] = 0x03416102u; G[6] = frame.at(0u); G[7] = 4u; G[8] = 0u; G[9] = 0u; put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08C7A828u); if (static_cast<std::int32_t>(G[2]) >= 0) return; G[4] = 7u; G[3] = high_half(0x08D68CF8u); put(rt, 0x08D68CF8u, 7u); }
void func_08B32598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDA730u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B3252Cu); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08B31918u); G[2] = 0x08CDA7A8u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
void func_08B33294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08D691D8u); G[16] = 0x08D691D8u; G[3] = word(rt, G[16] + 8u); G[4] = G[3]; if (G[3] != 0u) { G[2] = 1u; store8(G[16] + 0xCu, 1u); call_here(rt, ctx, 0x08B2E224u); G[4] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08B2E28Cu); put(rt, G[16] + 8u, 0u); } } G[16] = s0; }
// Runs 0x08B34DA8 and 0x08B34D40 on the frame, stores the negated word at 0x08D69270 into 0x08CE0DA0, then runs 0x08B34D80 and 0x08B34DA0 on the frame.
void func_08B34228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B34DA8u);
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B34D40u);
    const std::uint32_t negated = 0u - word(rt, 0x08D69270u);
    G[3] = negated;
    G[2] = high_half(0x08CE0DA0u);
    put(rt, 0x08CE0DA0u, negated);
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B34D80u);
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B34DA0u);
}
// Runs 0x08B3E0AC on the object with a1 = a2 and a2 = a3, then stores the value passed in a1 at object+0x2C and the vtable 0x08CDA960 at object.
void func_08B3DFD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[5] = G[6]; G[6] = G[7]; G[16] = G[4]; call_here(rt, ctx, 0x08B3E0ACu); G[2] = 0x08CDA960u; put(rt, G[16] + 0x2Cu, G[17]); put(rt, G[16], G[2]); } G[16] = s0; G[17] = s1; }
// Runs 0x08B2E05C, then 0x08B6F518(lo, hi, 1000, 0) where (hi:lo) is its 64-bit result minus the 64-bit field at +0x4890 (borrow into the high word).
void func_08B46270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t object = G[4];
    call_here(rt, ctx, 0x08B2E05Cu);
    const std::uint32_t low = G[2];
    const std::uint32_t high = G[3];
    const std::uint32_t field_low = word(rt, object + 0x4890u);
    const std::uint32_t field_high = word(rt, object + 0x4894u);
    const std::uint32_t diff_low = low - field_low;
    const std::uint32_t borrow = low < diff_low ? 1u : 0u;
    G[4] = diff_low;
    G[5] = high - field_high - borrow;
    G[6] = 1000u;
    G[7] = 0u;
    call_here(rt, ctx, 0x08B6F518u);
}
// Leaf on the float array at a0: arr[a1] += f12 * arr[a2] and arr[a1 + 2] += f12 * arr[a2 + 2]. v0 is the address of arr[a1]; f0 ends as the new arr[a1 + 2].
void func_08B4D1BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t array = G[4];
    const std::uint32_t src = array + (G[6] << 2);
    const std::uint32_t dst = array + (G[5] << 2);
    const std::uint32_t dst2 = array + ((G[5] + 2u) << 2);
    const float scale = ctx.fpr[12];
    ctx.fpr[1] = psp_mul(float_at(rt, src), scale);
    ctx.fpr[0] = float_at(rt, dst) + ctx.fpr[1];
    put(rt, dst, bits_of(ctx.fpr[0]));
    ctx.fpr[1] = float_at(rt, src + 8u);
    ctx.fpr[0] = float_at(rt, dst2);
    ctx.fpr[12] = psp_mul(scale, ctx.fpr[1]);
    ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[12];
    put(rt, dst2, bits_of(ctx.fpr[0]));
    G[2] = dst;
    G[5] = dst2;
    G[6] = src;
}
// Runs 0x08C53CC4(a1, self); then the word at self: non-null tail-calls 0x08B5314C with it as a0, null returns 0.
void func_08B531B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = G[4];
    std::uint32_t head = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        G[4] = G[5];
        G[5] = self;
        call_here(rt, ctx, 0x08C53CC4u);
        head = word(rt, self);
        G[2] = head;
        G[4] = head;
    }
    if (head != 0u) jump(ctx, 0x08B5314Cu);
}
void func_08B55630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[2] = (G[4] & 7u) << 14; G[5] = (G[5] & 3u) << 9; G[6] = (G[6] & 3u) << 7; G[7] = (G[7] & 3u) << 5; G[8] = ((G[8] & 3u) | 4u) << 2; G[9] &= 3u; G[2] |= G[5] | G[6] | G[7] | G[8] | G[9]; }
// Leaf: packs the low bytes of a0, a1, a2 into the word at 0x08D6CE00+0x104 (a2:a1:a0); if the word at +0xF8 is 0x30A, sets 0x800 in the word at +0x6C. v0 is 0x30A, or the new +0x6C word when set.
void func_08B584F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t base = 0x08D6CE00u;
    const std::uint32_t packed = ((G[6] & 0xFFu) << 16) | ((G[5] & 0xFFu) << 8) | (G[4] & 0xFFu);
    const std::uint32_t state = word(rt, base + 0xF8u);
    put(rt, base + 0x104u, packed);
    G[2] = 0x30Au;
    G[3] = state;
    if (state != 0x30Au) return;
    const std::uint32_t flags = word(rt, base + 0x6Cu) | 0x800u;
    put(rt, base + 0x6Cu, flags);
    G[2] = flags;
}
void func_08B64188(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08CE1F30u); G[16] = word(rt, 0x08CE1F30u); if (G[16] != 0u) { do { G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08C7AAB8u); G[16] = word(rt, G[16] + 4u); } while (G[16] != 0u); put(rt, 0x08CE1F30u, 0u); } } G[16] = s0; G[17] = s1; }
void func_08B6F4D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; if (!(ctx.fpr[12] < ctx.fpr[0])) { jump(ctx, 0x08B6F37Cu); return; } GuestFrame frame(ctx, 0x10u); ctx.fpr[12] = -ctx.fpr[12]; call_here(rt, ctx, 0x08B6F37Cu); G[2] = 0u - G[2]; G[6] = G[2] != 0u ? 1u : 0u; G[3] = 0u - G[3] - G[6]; }
// Runs 0x08B35F60(a0) first, then 0x08B79074(a1, &record) with a0 = the caller's a1 and record = {v0, sp, 1, v0} on the frame.
void func_08B78808(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t target = G[5];
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0u), G[4]);
    call_here(rt, ctx, 0x08B35F60u);
    const std::uint32_t first = G[2];
    G[4] = target;
    G[5] = frame.at(8u);
    G[3] = 1u;
    put(rt, frame.at(4u), first);
    put(rt, frame.at(8u), frame.at(0u));
    put(rt, frame.at(0xCu), 1u);
    put(rt, frame.at(0x10u), first);
    call_here(rt, ctx, 0x08B79074u);
}
// Recursive: while the word at a1 is non-null, calls itself on it (a0 kept); then tail-calls 0x08B354A4 with a0 and a1 as they came in.
void func_08B7ADCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = G[4];
    const std::uint32_t target = G[5];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t inner = word(rt, target);
        G[2] = inner;
        G[5] = inner;
        if (inner != 0u) call_here(rt, ctx, 0x08B7ADCCu);
        G[4] = object;
        G[5] = target;
    }
    jump(ctx, 0x08B354A4u);
}
// Runs 0x08A9B748(&local, 0x08CF6ED8) with local = sp+0; if this+0x14 is not &local, runs 0x08A5BAD8(this+0x14, word(local)); then 0x08A5B9EC(&local).
void func_08B85394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t member = G[4] + 0x14u;
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t local = frame.at(0u);
    G[5] = 0x08CF6ED8u;
    G[4] = local;
    call_here(rt, ctx, 0x08A9B748u);
    G[4] = member;
    if (member != local) {
        G[5] = word(rt, local);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    G[4] = local;
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08B85C70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_members(rt, ctx, 0x08CB6ED0u, 0x08A5B9ECu);
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x18u, 4u});
}
void func_08B88E10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    allocate_and_build(rt, ctx, 0x08B88CD4u);
}
void func_08B97408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    size_from_virtual(rt, ctx, 0x48u);
}
void func_08BA5F14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    size_from_virtual(rt, ctx, 0x94u);
}
void func_08BDAFF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    allocate_and_build(rt, ctx, 0x08BDAFB4u);
}
// Stores the vtable 0x08CCFC90 at self, runs 0x089F9B74 on self+0x30 and on self+0x20, runs 0x089D6684 on self, then tail-calls 0x08B64654 with self.
void func_08C0C2C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = G[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCFC90u);
        G[4] = self + 0x30u;
        call_here(rt, ctx, 0x089F9B74u);
        G[4] = self + 0x20u;
        call_here(rt, ctx, 0x089F9B74u);
        G[4] = self;
        call_here(rt, ctx, 0x089D6684u);
    }
    G[4] = self;
    jump(ctx, 0x08B64654u);
}
void func_08C16084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; if (G[4] == G[5]) return; do { G[3] = G[4] + 0x10u; if (G[2] != 0u) { ctx.fpr[3] = float_at(rt, G[4] + 0xCu); ctx.fpr[0] = float_at(rt, G[4]); ctx.fpr[1] = float_at(rt, G[4] + 4u); ctx.fpr[2] = float_at(rt, G[4] + 8u); put(rt, G[2], bits_of(ctx.fpr[0])); put(rt, G[2] + 4u, bits_of(ctx.fpr[1])); put(rt, G[2] + 8u, bits_of(ctx.fpr[2])); put(rt, G[2] + 0xCu, bits_of(ctx.fpr[3])); } G[4] = G[3]; G[2] += 0x10u; } while (G[5] != G[3]); }
// Allocates 0x14 bytes (0x08B62344), runs 0x08C1A5EC(object, word(self+0xC), 0.0f) on it and returns the object.
void func_08C1A62C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t source = word(rt, G[4] + 0xCu);
    GuestFrame frame(ctx, 0x10u);
    G[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const std::uint32_t object = G[2];
    G[4] = object;
    G[5] = source;
    ctx.fpr[12] = 0.0f;
    call_here(rt, ctx, 0x08C1A5ECu);
    G[2] = object;
}
void func_08C1A7B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    allocate_and_build(rt, ctx, 0x08B84C84u);
}
void func_08C1A7FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    allocate_and_build(rt, ctx, 0x08B84C34u);
}
void func_08C1A844(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    allocate_and_build(rt, ctx, 0x08B84E84u);
}
void func_08C23038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = G[5]; G[16] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A7C3A4u); G[5] = word(rt, frame.at(0u)); G[4] = G[16]; call_here(rt, ctx, 0x08A62C54u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// The vtable 0x08CD5E30 at self, the member at self + 0xC built (0x08A5B9EC), the base (0x08A5BB5C), then the
// caller tail-calls 0x08A5BC54(self, 0x14, 4).
void func_08C3BDB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD5E30u);
        ctx.gpr[4] = self + 0xCu;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A5BB5Cu);
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08A5BC54u, {self, 0x14u, 4u});
}
void func_08C3D02C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    allocate_and_build(rt, ctx, 0x08B84ED4u);
}
// Copies the pair at a1 (+0 and +4) into self (+0 and its own header offset), clears self + 4, then calls
// 0x08C54A7C(self + word(self[0] - 0xC), third argument, word(self)).
void func_08C55C24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[4]; G[7] = word(rt, G[5]); G[8] = word(rt, G[5] + 4u); G[5] = G[6]; G[2] = word(rt, G[7] - 0xCu); put(rt, G[4], G[7]); G[2] += G[4]; put(rt, G[2], G[8]); G[6] = word(rt, G[4]); put(rt, G[4] + 4u, 0u); G[4] = word(rt, G[6] - 0xCu) + G[3]; call_with(rt, ctx, 0x08C54A7Cu, 0x10u); }
// The vtable 0x08CDB174 at self, 0x08CDB088 at self + 8, self + 4 cleared, self + 8 built (0x08B6543C), then the
// caller tail-calls 0x08B64654(self).
void func_08C55D88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CDB174u);
        put(rt, self + 8u, 0x08CDB088u);
        put(rt, self + 4u, 0u);
        ctx.gpr[4] = self + 8u;
        call_here(rt, ctx, 0x08B6543Cu);
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08C5A69C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_pair(rt, ctx, 0x08CDB870u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08C5AADC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_pair(rt, ctx, 0x08CDB7C0u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08C5D858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_flagged(rt, ctx, ctx.gpr[5] != 0u ? 1u : 0u, 0u, ctx.gpr[6]);
}
void func_08C5D8B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_flagged(rt, ctx, ctx.gpr[5] != 0u ? 1u : 0u, 0u, ctx.gpr[6]);
}
void func_08C5D910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_flagged(rt, ctx, ctx.gpr[6] != 0u ? 1u : 0u, ctx.gpr[5], ctx.gpr[6] != 0u ? 1u : 0u);
}
void func_08C5D96C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_flagged(rt, ctx, ctx.gpr[6] != 0u ? 1u : 0u, ctx.gpr[5], ctx.gpr[6] != 0u ? 1u : 0u);
}
void func_08C5FB50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_pair(rt, ctx, 0x08CDB7C0u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// When the count word in front of the object's header is non-negative, calls 0x08C75524(self); returns
// word(self) + the second argument, word(self) re-read after the call.
void func_08C756C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5];
    u32 base = word(rt, self);
    ctx.gpr[3] = base;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = offset;
        if (static_cast<s32>(word(rt, base - 4u)) >= 0) {
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x08C75524u);
            base = word(rt, self);
        }
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[3] = base;
    ctx.gpr[2] = base + offset;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_183
} // namespace gt::game

#define HOT183(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_183::name, gt::ReturnKind::kind)
HOT183(0x088095C0u, func_088095C0, Word);
HOT183(0x0881AE5Cu, func_0881AE5C, Word);
HOT183(0x0882A2D8u, func_0882A2D8, Word);
HOT183(0x0882EA2Cu, func_0882EA2C, Word);
HOT183(0x0884C4E4u, func_0884C4E4, Word);
HOT183(0x0884C49Cu, func_0884C49C, Word);
HOT183(0x0885E4DCu, func_0885E4DC, Word);
HOT183(0x088663ECu, func_088663EC, Word);
HOT183(0x0886AEDCu, func_0886AEDC, Word);
// HOT183(0x0886BD00u, func_0886BD00, Word);  // no comparable synthetic case yet
HOT183(0x08875878u, func_08875878, Word);
HOT183(0x08875974u, func_08875974, Word);
HOT183(0x088765D4u, func_088765D4, Word);
HOT183(0x08891708u, func_08891708, Word);
HOT183(0x08893C78u, func_08893C78, Word);
HOT183(0x08898EE8u, func_08898EE8, Word);
HOT183(0x088A2544u, func_088A2544, Word);
// HOT183(0x088A2A1Cu, func_088A2A1C, Word);  // no comparable synthetic case yet
HOT183(0x088A5AF4u, func_088A5AF4, Word);
// HOT183(0x088A627Cu, func_088A627C, Word);  // no comparable synthetic case yet
HOT183(0x088AC0C4u, func_088AC0C4, Float);
HOT183(0x088C6304u, func_088C6304, Word);
HOT183(0x088E51D0u, func_088E51D0, Word);
HOT183(0x088E82E4u, func_088E82E4, Word);
HOT183(0x088E8688u, func_088E8688, Word);
HOT183(0x088EAA7Cu, func_088EAA7C, Word);
HOT183(0x088F1310u, func_088F1310, Word);
HOT183(0x088F1884u, func_088F1884, Word);
HOT183(0x088F77ACu, func_088F77AC, Float);
HOT183(0x088F7BE8u, func_088F7BE8, Word);
HOT183(0x0892981Cu, func_0892981C, Word);
// HOT183(0x0892A37Cu, func_0892A37C, Word);  // no comparable synthetic case yet
HOT183(0x0893205Cu, func_0893205C, Word);
HOT183(0x08936894u, func_08936894, Word);
HOT183(0x08939FA4u, func_08939FA4, Word);
HOT183(0x08939F5Cu, func_08939F5C, Word);
HOT183(0x08947B50u, func_08947B50, Word);
HOT183(0x0896457Cu, func_0896457C, Word);
HOT183(0x0896716Cu, func_0896716C, Word);
HOT183(0x089671B4u, func_089671B4, Word);
HOT183(0x0896D65Cu, func_0896D65C, Word);
// HOT183(0x08978574u, func_08978574, Word);  // no comparable synthetic case yet
HOT183(0x0897E404u, func_0897E404, Word);
HOT183(0x0898949Cu, func_0898949C, Word);
// HOT183(0x089894E4u, func_089894E4, Word);  // no comparable synthetic case yet
HOT183(0x089A6EF0u, func_089A6EF0, Word);
HOT183(0x089A6F84u, func_089A6F84, Word);
HOT183(0x089ADF28u, func_089ADF28, Word);
// HOT183(0x089B1CC8u, func_089B1CC8, Word);  // no comparable synthetic case yet
// HOT183(0x089B1FCCu, func_089B1FCC, Word);  // no comparable synthetic case yet
HOT183(0x089B34B0u, func_089B34B0, Word);
HOT183(0x089C1FDCu, func_089C1FDC, Word);
// HOT183(0x089C6B90u, func_089C6B90, Word);  // no comparable synthetic case yet
HOT183(0x089CC678u, func_089CC678, Word);
HOT183(0x089CD978u, func_089CD978, Float);
HOT183(0x089CE1F4u, func_089CE1F4, Word);
HOT183(0x089CEFE8u, func_089CEFE8, Word);
HOT183(0x089F59B8u, func_089F59B8, Word);
HOT183(0x08A0BEB8u, func_08A0BEB8, Word);
HOT183(0x08A0E8D0u, func_08A0E8D0, Word);
HOT183(0x08A0F16Cu, func_08A0F16C, Word);
HOT183(0x08A11C60u, func_08A11C60, Word);
HOT183(0x08A128FCu, func_08A128FC, Word);
// HOT183(0x08A13654u, func_08A13654, Word);  // no comparable synthetic case yet
// HOT183(0x08A13B98u, func_08A13B98, Word);  // no comparable synthetic case yet
HOT183(0x08A1AA24u, func_08A1AA24, Word);
HOT183(0x08A21A04u, func_08A21A04, Word);
HOT183(0x08A223C4u, func_08A223C4, Word);
HOT183(0x08A29A4Cu, func_08A29A4C, Word);
HOT183(0x08A2B890u, func_08A2B890, Word);
HOT183(0x08A30E98u, func_08A30E98, Word);
HOT183(0x08A31B0Cu, func_08A31B0C, Word);
HOT183(0x08A35040u, func_08A35040, Word);
HOT183(0x08A352F4u, func_08A352F4, Word);
HOT183(0x08A38128u, func_08A38128, Word);
HOT183(0x08A39E1Cu, func_08A39E1C, Word);
HOT183(0x08A3D188u, func_08A3D188, Word);
HOT183(0x08A4CEDCu, func_08A4CEDC, Word);
HOT183(0x08A4DF6Cu, func_08A4DF6C, Word);
HOT183(0x08A550A0u, func_08A550A0, Word);
HOT183(0x08A5D3C4u, func_08A5D3C4, Word);
HOT183(0x08A5EB24u, func_08A5EB24, Word);
HOT183(0x08A603F4u, func_08A603F4, Word);
HOT183(0x08A6043Cu, func_08A6043C, Word);
HOT183(0x08A60484u, func_08A60484, Word);
HOT183(0x08A6089Cu, func_08A6089C, Word);
HOT183(0x08A64C38u, func_08A64C38, Word);
HOT183(0x08A66D24u, func_08A66D24, Word);
HOT183(0x08A6D378u, func_08A6D378, Word);
HOT183(0x08A71AB8u, func_08A71AB8, Word);
HOT183(0x08A73C54u, func_08A73C54, Word);
HOT183(0x08A73C9Cu, func_08A73C9C, Word);
HOT183(0x08A73CE4u, func_08A73CE4, Word);
HOT183(0x08A74104u, func_08A74104, Word);
HOT183(0x08A83CC8u, func_08A83CC8, Word);
HOT183(0x08A864B0u, func_08A864B0, Word);
HOT183(0x08A8B180u, func_08A8B180, Word);
HOT183(0x08A8BAE4u, func_08A8BAE4, Word);
HOT183(0x08A8BD1Cu, func_08A8BD1C, Word);
HOT183(0x08A8C174u, func_08A8C174, Word);
HOT183(0x08A8C6E4u, func_08A8C6E4, Word);
HOT183(0x08A9402Cu, func_08A9402C, Word);
HOT183(0x08A96A10u, func_08A96A10, Word);
HOT183(0x08A96A58u, func_08A96A58, Word);
HOT183(0x08A96E78u, func_08A96E78, Word);
HOT183(0x08A97728u, func_08A97728, Word);
HOT183(0x08A976E0u, func_08A976E0, Word);
HOT183(0x08A97F54u, func_08A97F54, Word);
// HOT183(0x08AA634Cu, func_08AA634C, Word);  // no comparable synthetic case yet
// HOT183(0x08AA9070u, func_08AA9070, Word);  // no comparable synthetic case yet
// HOT183(0x08AA9360u, func_08AA9360, Word);  // no comparable synthetic case yet
HOT183(0x08AA9480u, func_08AA9480, Word);
// HOT183(0x08AA95A0u, func_08AA95A0, Word);  // no comparable synthetic case yet
HOT183(0x08AAE358u, func_08AAE358, Word);
HOT183(0x08AB0B34u, func_08AB0B34, Word);
HOT183(0x08AB0B7Cu, func_08AB0B7C, Word);
HOT183(0x08AB0BC4u, func_08AB0BC4, Word);
HOT183(0x08AB0FE4u, func_08AB0FE4, Word);
HOT183(0x08AB22E0u, func_08AB22E0, Word);
HOT183(0x08AB2328u, func_08AB2328, Word);
HOT183(0x08AB2370u, func_08AB2370, Word);
HOT183(0x08AB2790u, func_08AB2790, Word);
HOT183(0x08AB481Cu, func_08AB481C, Word);
// HOT183(0x08AB70A4u, func_08AB70A4, Word);  // no comparable synthetic case yet
HOT183(0x08ABB250u, func_08ABB250, Word);
HOT183(0x08ACA4F4u, func_08ACA4F4, Word);
HOT183(0x08ACA53Cu, func_08ACA53C, Word);
// HOT183(0x08ACC0F4u, func_08ACC0F4, Word);  // no comparable synthetic case yet
// HOT183(0x08ACC5DCu, func_08ACC5DC, Word);  // no comparable synthetic case yet
// HOT183(0x08ACC6BCu, func_08ACC6BC, Word);  // no comparable synthetic case yet
// HOT183(0x08ACD4A8u, func_08ACD4A8, Word);  // no comparable synthetic case yet
// HOT183(0x08ACD86Cu, func_08ACD86C, Word);  // no comparable synthetic case yet
HOT183(0x08AD2060u, func_08AD2060, Word);
HOT183(0x08AE68D8u, func_08AE68D8, Word);
HOT183(0x08AE6E4Cu, func_08AE6E4C, Word);
HOT183(0x08AE74F4u, func_08AE74F4, Word);
HOT183(0x08AEFD48u, func_08AEFD48, Word);
HOT183(0x08B084A8u, func_08B084A8, Word);
// HOT183(0x08B094ACu, func_08B094AC, Word);  // no comparable synthetic case yet
HOT183(0x08B125A8u, func_08B125A8, Word);
HOT183(0x08B17A38u, func_08B17A38, Word);
HOT183(0x08B19244u, func_08B19244, Word);
HOT183(0x08B1B620u, func_08B1B620, DoubleWord);
HOT183(0x08B23BA8u, func_08B23BA8, Word);
HOT183(0x08B286BCu, func_08B286BC, Word);
HOT183(0x08B2B188u, func_08B2B188, Word);
HOT183(0x08B2B490u, func_08B2B490, Word);
// HOT183(0x08B2D2CCu, func_08B2D2CC, Word);  // no comparable synthetic case yet
// HOT183(0x08B32598u, func_08B32598, Word);  // no comparable synthetic case yet
// HOT183(0x08B33294u, func_08B33294, Word);  // no comparable synthetic case yet
HOT183(0x08B34228u, func_08B34228, Word);
HOT183(0x08B3DFD0u, func_08B3DFD0, Word);
HOT183(0x08B46270u, func_08B46270, DoubleWord);
HOT183(0x08B4D1BCu, func_08B4D1BC, Word);
HOT183(0x08B531B4u, func_08B531B4, Word);
HOT183(0x08B55630u, func_08B55630, Word);
HOT183(0x08B584F4u, func_08B584F4, Word);
// HOT183(0x08B64188u, func_08B64188, Word);  // no comparable synthetic case yet
HOT183(0x08B6F4D0u, func_08B6F4D0, DoubleWord);
HOT183(0x08B78808u, func_08B78808, Word);
HOT183(0x08B7ADCCu, func_08B7ADCC, Word);
HOT183(0x08B85394u, func_08B85394, Word);
HOT183(0x08B85C70u, func_08B85C70, Word);
HOT183(0x08B88E10u, func_08B88E10, Word);
HOT183(0x08B97408u, func_08B97408, Word);
HOT183(0x08BA5F14u, func_08BA5F14, Word);
HOT183(0x08BDAFF4u, func_08BDAFF4, Word);
HOT183(0x08C0C2C4u, func_08C0C2C4, Word);
// HOT183(0x08C16084u, func_08C16084, Word);  // no comparable synthetic case yet
HOT183(0x08C1A62Cu, func_08C1A62C, Word);
HOT183(0x08C1A7B4u, func_08C1A7B4, Word);
HOT183(0x08C1A7FCu, func_08C1A7FC, Word);
HOT183(0x08C1A844u, func_08C1A844, Word);
HOT183(0x08C23038u, func_08C23038, Word);
HOT183(0x08C3BDB0u, func_08C3BDB0, Word);
HOT183(0x08C3D02Cu, func_08C3D02C, Word);
// HOT183(0x08C55C24u, func_08C55C24, Word);  // no comparable synthetic case yet
HOT183(0x08C55D88u, func_08C55D88, Word);
HOT183(0x08C5A69Cu, func_08C5A69C, Word);
HOT183(0x08C5AADCu, func_08C5AADC, Word);
HOT183(0x08C5D858u, func_08C5D858, Word);
HOT183(0x08C5D8B4u, func_08C5D8B4, Word);
HOT183(0x08C5D910u, func_08C5D910, Word);
HOT183(0x08C5D96Cu, func_08C5D96C, Word);
HOT183(0x08C5FB50u, func_08C5FB50, Word);
HOT183(0x08C756C4u, func_08C756C4, Word);
