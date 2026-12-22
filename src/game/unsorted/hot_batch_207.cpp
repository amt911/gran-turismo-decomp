// Hot batch 207: forty-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_207 {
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
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// A `lw v0, slot(vtable); jalr v0` call: v0 holds the target when the callee starts.
u32 call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = target;
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// Calls `convert` with the registers as they stand; its answer is turned into a temporary string at frame + 4 (0x08B85EB8 with the
// scratch byte at frame + 1), copied into the one at frame + 8 (0x08A6D2D4), assigned to a0 unless a0 is that one (0x08A5BAD8),
// and both temporaries are released (0x08A5B9EC, then the string representation unless it is the shared empty one at 0x08D74FD0,
// where 0x08B60804 drops a reference and 0x08B8542C frees it at zero).
void convert_and_assign_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 convert) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(8u);
    call_here(rt, ctx, convert);
    const u32 text = frame.at(4u);
    call_args(rt, ctx, 0x08B85EB8u, {text, ctx.gpr[2], frame.at(1u)});
    call_args(rt, ctx, 0x08A6D2D4u, {temp, text});
    ctx.gpr[4] = destination;
    if (destination != temp) call_args(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temp)});
    call_args(rt, ctx, 0x08A5B9ECu, {temp});
    const u32 data = word(rt, text);
    const u32 representation = data - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (representation != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_args(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    }
}
// Destructor body of an object that shares a counted object at `offset`: the vtable becomes `first`, the use count (+4) drops,
// at zero its virtual +8 runs and the weak count (+8) drops, at zero its virtual `offset` runs; the vtable then becomes `last`.
void release_shared_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 first, u32 last) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 shared = word(rt, self + offset);
    put(rt, self, first);
    if (shared != 0u) {
        const u32 uses = word(rt, shared + 4u);
        put(rt, shared + 4u, uses - 1u);
        if (uses == 1u) {
            call_virtual(rt, ctx, word(rt, word(rt, shared) + 8u), {shared});
            const u32 weak = word(rt, shared + 8u);
            put(rt, shared + 8u, weak - 1u);
            if (weak == 1u) call_virtual(rt, ctx, word(rt, word(rt, shared) + 0xCu), {shared});
        }
    }
    ctx.gpr[2] = last;
    put(rt, self, last);
}

// `string = <text>` (0x08B85EB8 writes the text at frame + 4 from `make_arg`, scratch byte at frame + 1; `copy` copies it to the
// temporary at frame + 8). a0 (the destination) takes the temporary unless it is that one (0x08A5BAD8 releases the old text);
// the temporary is released (0x08A5B9EC), and the text's representation too unless it is the shared empty one at 0x08D74FD0.
void assign_string_from(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 make_arg, u32 copy) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 temp = frame.at(8u);
    call_args(rt, ctx, 0x08B85EB8u, {text, make_arg, frame.at(1u)});
    call_args(rt, ctx, copy, {temp, text});
    if (destination != temp) call_args(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temp)});
    call_args(rt, ctx, 0x08A5B9ECu, {temp});
    const u32 data = word(rt, text);
    const u32 representation = data - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (representation != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_args(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    }
}
// Constructor-like body: `setup(a0, a2)` first (a0 = self, a1 = a2), then the vtable at self; the shared object at self + 8 is
// then released through 0x08B61BC8 and 0x08B61B90, after the two 0x08B35FD8 checks (a1 = other, names 0x08CB57E4 / 0x08CB57E8).
void finish_with_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 setup, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call_args(rt, ctx, setup, {self, ctx.gpr[6]});
    put(rt, self, vtable);
    call_args(rt, ctx, 0x08B35FD8u, {other, 0x08CB57E4u});
    if (ctx.gpr[2] != 0u) {
        call_args(rt, ctx, 0x08B35FD8u, {other, 0x08CB57E8u});
        if (ctx.gpr[2] != 0u) {
            call_args(rt, ctx, 0x08B61BC8u, {self + 8u});
            call_args(rt, ctx, 0x08B61B90u, {self + 8u, other, 0u});
        }
    }
}
// Empties the list whose head sentinel is at 0x08D75F5C (`end` word at +0, first link at +4): walking back from the end, each
// node's element goes to 0x08BB1534; then the sentinel is reset (0x08BB1324, 0x08BB1304 with link 0x08D75F68 and zeroed fields)
// and the old head is freed by 0x08B35254 when it is not null.
void rebuild_list(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 list = 0x08D75F5Cu;
    GuestFrame frame(ctx, 0x20u);
    u32 node = word(rt, list + 4u);
    ctx.gpr[5] = word(rt, list);
    while (node != ctx.gpr[5]) {
        ctx.gpr[4] = word(rt, node - 4u);
        node -= 4u;
        call_here(rt, ctx, 0x08BB1534u);
        ctx.gpr[5] = word(rt, list);
    }
    ctx.gpr[4] = list;
    ctx.gpr[6] = word(rt, list + 4u);
    call_here(rt, ctx, 0x08BB1324u);
    ctx.gpr[4] = word(rt, list);
    ctx.gpr[5] = word(rt, list + 4u);
    ctx.gpr[2] = 0x08D75F68u;
    ctx.gpr[6] = frame.at(0u);
    put(rt, list + 0xCu, ctx.gpr[2]);
    put(rt, list + 0x10u, 0u);
    put(rt, list + 0x1Cu, 0u);
    put(rt, list + 0x20u, 0u);
    put(rt, list + 0x24u, 0u);
    put(rt, list + 0x14u, 0u);
    call_here(rt, ctx, 0x08BB1304u);
    ctx.gpr[4] = word(rt, list);
    if (ctx.gpr[4] != 0u) call_here(rt, ctx, 0x08B35254u);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_0883BAA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x089311CCu);
}
// Assigns a0 the string made by 0x08B85EB8 from 0x08CAB280 (copied by 0x08A6D2D4), releasing the old text.
void func_08A26340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_string_from(rt, ctx, 0x08CAB280u, 0x08A6D2D4u);
}
// Clears the global list at 0x08D75F5C (see rebuild_list); identical body at each address.
void func_088B276C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08D70000u; G[2] = 0x08D75F5Cu; G[16] = word(rt, G[2] + 4u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; while (G[16] != G[5]) { G[4] = word(rt, G[2] - 4u); G[16] = G[2] - 4u; call_here(rt, ctx, 0x08BB1534u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; } G[16] = 0x08D75F5Cu; G[6] = word(rt, G[16] + 4u); G[4] = G[16]; call_here(rt, ctx, 0x08BB1324u); G[4] = word(rt, 0x08D75F5Cu); G[5] = word(rt, G[16] + 4u); G[2] = 0x08D75F68u; G[6] = frame.at(0u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x20u, 0u); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x14u, 0u); call_here(rt, ctx, 0x08BB1304u); G[4] = word(rt, 0x08D75F5Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); } G[16] = s0; G[17] = s1; }
void func_08BAD614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_shared_member(rt, ctx, 0xCu, 0x08CC2530u, 0x08CC2548u);
}
// Object setup: 0x08B6475C(self, a2), vtable 0x08CDBA68, then the shared member at +8 is released (see finish_with_member).
void func_08C5A7B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = G[6]; G[17] = G[4]; call_here(rt, ctx, 0x08B6475Cu); G[2] = 0x08CDBA68u; put(rt, G[17], G[2]); G[5] = 0x08CB57E4u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[17] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A281F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD5A8u);
}
void func_08A2829C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD820u);
}
void func_08A28344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD864u);
}
void func_08A283EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD8A8u);
}
void func_08A28494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD8ECu);
}
void func_08A2853C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD930u);
}
void func_08A285E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD974u);
}
void func_08A28734(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD9FCu);
}
void func_08A287DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDA40u);
}
void func_08A2899C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDAD4u);
}
void func_08A28A44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDB18u);
}
void func_08A28AEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDB5Cu);
}
void func_08A28B94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDBA0u);
}
void func_08A28C3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDBE4u);
}
void func_08A28EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDCF8u);
}
void func_08A28F68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDD54u);
}
void func_08A29010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDDB0u);
}
// Destructor body: vtable -> 0x08CC2FA8; releases the shared object at +0x14 (virtual +8, then virtual +0x14 at zero counts); vtable -> 0x08CBF488.
void func_08BB0360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_shared_member(rt, ctx, 0x14u, 0x08CC2FA8u, 0x08CBF488u);
}
// Destructor body: vtable -> 0x08CC2F90; releases the shared object at +0x14 (virtual +8, then virtual +0x14 at zero counts); vtable -> 0x08CBF488.
void func_08BB04B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_shared_member(rt, ctx, 0x14u, 0x08CC2F90u, 0x08CBF488u);
}
// Destructor body: vtable -> 0x08CC51D0; releases the shared object at +0x8 (virtual +8, then virtual +0x8 at zero counts); vtable -> 0x08CC2548.
void func_08BC0554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_shared_member(rt, ctx, 0x8u, 0x08CC51D0u, 0x08CC2548u);
}
// Destructor body: vtable -> 0x08CC4388; releases the shared object at +0x8 (virtual +8, then virtual +0x8 at zero counts); vtable -> 0x08CC2548.
void func_08BC06A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_shared_member(rt, ctx, 0x8u, 0x08CC4388u, 0x08CC2548u);
}
// Destructor body: vtable -> 0x08CC52B8; releases the shared object at +0x14 (virtual +8, then virtual +0x14 at zero counts); vtable -> 0x08CBF488.
void func_08BC7138(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_shared_member(rt, ctx, 0x14u, 0x08CC52B8u, 0x08CBF488u);
}
void func_08BC77F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_shared_member(rt, ctx, 0x14u, 0x08CC5258u, 0x08CBF488u);
}
// Assigns a0 the string made by 0x08B85EB8 from 0x08CAB500 (copied by 0x08A6D2D4), releasing the old text.
void func_08A27808(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_string_from(rt, ctx, 0x08CAB500u, 0x08A6D2D4u);
}
// Assigns a0 the string made by 0x08B85EB8 from 0x08C8E67C (copied by 0x08A6D2D4), releasing the old text.
void func_08A3119C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_string_from(rt, ctx, 0x08C8E67Cu, 0x08A6D2D4u);
}
// Assigns a0 the string made by 0x08B85EB8 from 0x08C8EDC4 (copied by 0x08A6B5E0), releasing the old text.
void func_08A6B640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_string_from(rt, ctx, 0x08C8EDC4u, 0x08A6B5E0u);
}
// Assigns a0 the string made by 0x08B85EB8 from 0x08C8F614 (copied by 0x08A89DA8), releasing the old text.
void func_08A89E08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_string_from(rt, ctx, 0x08C8F614u, 0x08A89DA8u);
}
// Clears the global list at 0x08D75F5C (see rebuild_list); identical body at each address.
void func_088B4E94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08D70000u; G[2] = 0x08D75F5Cu; G[16] = word(rt, G[2] + 4u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; while (G[16] != G[5]) { G[4] = word(rt, G[2] - 4u); G[16] = G[2] - 4u; call_here(rt, ctx, 0x08BB1534u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; } G[16] = 0x08D75F5Cu; G[6] = word(rt, G[16] + 4u); G[4] = G[16]; call_here(rt, ctx, 0x08BB1324u); G[4] = word(rt, 0x08D75F5Cu); G[5] = word(rt, G[16] + 4u); G[2] = 0x08D75F68u; G[6] = frame.at(0u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x20u, 0u); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x14u, 0u); call_here(rt, ctx, 0x08BB1304u); G[4] = word(rt, 0x08D75F5Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); } G[16] = s0; G[17] = s1; }
// Clears the global list at 0x08D75F5C (see rebuild_list); identical body at each address.
void func_088C3548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08D70000u; G[2] = 0x08D75F5Cu; G[16] = word(rt, G[2] + 4u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; while (G[16] != G[5]) { G[4] = word(rt, G[2] - 4u); G[16] = G[2] - 4u; call_here(rt, ctx, 0x08BB1534u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; } G[16] = 0x08D75F5Cu; G[6] = word(rt, G[16] + 4u); G[4] = G[16]; call_here(rt, ctx, 0x08BB1324u); G[4] = word(rt, 0x08D75F5Cu); G[5] = word(rt, G[16] + 4u); G[2] = 0x08D75F68u; G[6] = frame.at(0u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x20u, 0u); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x14u, 0u); call_here(rt, ctx, 0x08BB1304u); G[4] = word(rt, 0x08D75F5Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); } G[16] = s0; G[17] = s1; }
// Clears the global list at 0x08D75F5C (see rebuild_list); identical body at each address.
void func_088C4868(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08D70000u; G[2] = 0x08D75F5Cu; G[16] = word(rt, G[2] + 4u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; while (G[16] != G[5]) { G[4] = word(rt, G[2] - 4u); G[16] = G[2] - 4u; call_here(rt, ctx, 0x08BB1534u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; } G[16] = 0x08D75F5Cu; G[6] = word(rt, G[16] + 4u); G[4] = G[16]; call_here(rt, ctx, 0x08BB1324u); G[4] = word(rt, 0x08D75F5Cu); G[5] = word(rt, G[16] + 4u); G[2] = 0x08D75F68u; G[6] = frame.at(0u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x20u, 0u); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x14u, 0u); call_here(rt, ctx, 0x08BB1304u); G[4] = word(rt, 0x08D75F5Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); } G[16] = s0; G[17] = s1; }
// Object setup: 0x08B6475C(self, a2), vtable 0x08CDBA68, then the shared member at +8 is released (see finish_with_member).
void func_08C5A86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = G[6]; G[17] = G[4]; call_here(rt, ctx, 0x08B6475Cu); G[2] = 0x08CDBA68u; put(rt, G[17], G[2]); G[5] = 0x08CB57E4u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[17] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object setup: 0x08C5E0C8(self, a2), vtable 0x08CDBA48, then the shared member at +8 is released (see finish_with_member).
void func_08C5E120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = G[6]; G[17] = G[4]; call_here(rt, ctx, 0x08C5E0C8u); G[2] = 0x08CDBA48u; put(rt, G[17], G[2]); G[5] = 0x08CB57E4u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[17] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object setup: 0x08C5E0C8(self, a2), vtable 0x08CDBA48, then the shared member at +8 is released (see finish_with_member).
void func_08C5E1DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = G[6]; G[17] = G[4]; call_here(rt, ctx, 0x08C5E0C8u); G[2] = 0x08CDBA48u; put(rt, G[17], G[2]); G[5] = 0x08CB57E4u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[17] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Two temporaries are built by 0x08A3F684 (frame + 0) and 0x08A3F848 (frame + 4). Each must be non-null (checked against
// 0x08CADA84 and 0x08CADA5C through 0x08A5BB7C); 0x08B2171C links them; a0 takes the second unless it already is that one
// (0x08A5BAD8); both temporaries are released (0x08A5B9EC).
void func_08A3FAD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08A3F684u); G[4] = G[18]; call_here(rt, ctx, 0x08A3F848u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADA84u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADA5Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x14u; G[5] = G[17] + 0x1Cu; call_here(rt, ctx, 0x08B2171Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Heap-sort pass over 8-byte records {float key at +0, word at +4} in [a0, a1). While two or more records are left, the last
// one is copied to a frame temporary, the first record moves into the freed slot and the temporary is sifted into the
// heap of the records left by 0x08B92850. With fewer than two records, v0 = 1 and nothing moves.
void func_08B92DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 span = end - begin;
    ctx.gpr[2] = (static_cast<s32>(span) >> 3) < 2 ? 1u : 0u;
    if (ctx.gpr[2] == 0u) {
        s32 bytes = static_cast<s32>(span) - 8;
        u32 key_at = end - 4u;
        u32 slot = end;
        s32 count = 0;
        do {
            const u32 value = word(rt, key_at);
            const float key = float_at(rt, key_at - 4u);
            const u32 front_key = word(rt, begin);
            const u32 front_value = word(rt, begin + 4u);
            put(rt, frame.at(4u), value);
            count = bytes >> 3;
            slot -= 8u;
            put_float(rt, frame.at(0u), key);
            put(rt, slot, front_key);
            put(rt, slot + 4u, front_value);
            ctx.gpr[4] = begin;
            ctx.gpr[5] = 0u;
            ctx.gpr[6] = static_cast<u32>(count);
            ctx.gpr[7] = frame.at(0u);
            call_here(rt, ctx, 0x08B92850u);
            key_at -= 8u;
            bytes -= 8;
        } while (count >= 2);
    }
}
void func_08BE9B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    u32 node = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (node != 0u) {
        ctx.gpr[2] = 0x08D70000u;
        do {
            call_args(rt, ctx, 0x08BE9B60u, {owner, word(rt, node + 0xCu)});
            const u32 data = word(rt, node + 0x10u);
            const u32 next = word(rt, node + 8u);
            const u32 representation = data - 0xCu;
            if (representation != 0x08D74FD0u) {
                const s32 remaining = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
                if (remaining <= 0) call_args(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
            }
            call_args(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
            node = next;
        } while (node != 0u);
    }
}
// Destroys the list of nodes whose head is a1: each node's child list is destroyed first (this function again, same a0),
// its shared string (object at +0x10 - 0xC) is released unless it is the empty one at 0x08D74FD0, then the node is freed
// (0x08A5BC54, 0x18-byte nodes).
// Stores through the slot a2 (a pointer to an object pointer). An empty slot takes a new object built by 0x08C314D8 from the
// byte at frame+0 (released with 0x08A5B9EC); a filled slot has its object's vtable method at +0xF4 run on the built text.
void func_08C32494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[5] = frame.at(0u); G[16] = G[6]; G[19] = frame.at(8u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31BE0u); G[17] = word(rt, G[16]); G[4] = G[18]; if (G[17] == 0u) { G[5] = load8(frame.at(0u)); G[4] = G[19]; call_here(rt, ctx, 0x08C314D8u); G[4] = G[16]; if (G[16] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[5] = load8(frame.at(0u)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C314D8u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Virtual-base flag check on the sub-object at this+4 (its base found through the vtable at -0xC): when its flag 0x2000 is
// set, 0x08B62318 answers; on 0 the sub-object's +0x78 hook gets a virtual call, and when that answers -1 the sub-object
// is tail-called into 0x08C54CFC with its low flag bit set.
// Flagged sub-object (flag 0x2000) of a0: if the hook at 08B62318 returns 0, calls the member's method 0x18 on the member;
// when that returns -1, releases the sub-object's word +0x14 | 1 by tail-jumping to 08C54CFC.
void func_08C700E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[3]); G[4] = word(rt, G[2] - 0xCu); G[3] += G[4]; G[2] = word(rt, G[3] + 0xCu) & 0x2000u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B62318u); if (G[2] == 0u) { G[2] = word(rt, G[16] + 4u); G[3] = word(rt, G[2]); G[4] = word(rt, G[3] - 0xCu); G[2] += G[4]; G[3] = word(rt, G[2] + 0x78u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[3] = 0xFFFFFFFFu; if (G[2] == G[3]) { G[4] = word(rt, G[16] + 4u); G[2] = word(rt, G[4]); G[3] = word(rt, G[2] - 0xCu); G[4] += G[3]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 1u; tail = true; } } } } } G[16] = s0; if (tail) jump(ctx, 0x08C54CFCu); }
// The same list destruction as 0x08BE9B60, with 0x18-byte nodes, recursing on itself (asm: jal 0x08C301B0).
void func_08C301B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    u32 node = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (node != 0u) {
        ctx.gpr[2] = 0x08D70000u;
        do {
            call_args(rt, ctx, 0x08C301B0u, {owner, word(rt, node + 0xCu)});
            const u32 data = word(rt, node + 0x10u);
            const u32 next = word(rt, node + 8u);
            const u32 representation = data - 0xCu;
            if (representation != 0x08D74FD0u) {
                const s32 remaining = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
                if (remaining <= 0) call_args(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
            }
            call_args(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
            node = next;
        } while (node != 0u);
    }
}
// The same list destruction as 0x08BE9B60, with 0x1C-byte nodes, recursing on itself (asm: jal 0x08C345A8).
void func_08C345A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    u32 node = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (node != 0u) {
        ctx.gpr[2] = 0x08D70000u;
        do {
            call_args(rt, ctx, 0x08C345A8u, {owner, word(rt, node + 0xCu)});
            const u32 data = word(rt, node + 0x10u);
            const u32 next = word(rt, node + 8u);
            const u32 representation = data - 0xCu;
            if (representation != 0x08D74FD0u) {
                const s32 remaining = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
                if (remaining <= 0) call_args(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
            }
            call_args(rt, ctx, 0x08A5BC54u, {node, 0x1Cu, 4u});
            node = next;
        } while (node != 0u);
    }
}
// Two temporaries (sp and sp+4) are filled by 0x08A3F76C and 0x08A3F848; their objects' 0x08CADA50 / 0x08CADA5C checks
// (0x08A5BB7C when empty) come before 0x08B2171C links the second one's +0x14 with the first one's +0x1C; a0 is assigned
// from sp+4 unless it is that temporary (0x08A5BAD8), and both temporaries are released (0x08A5B9EC).
void func_08A3FCB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08A3F76Cu); G[4] = G[18]; call_here(rt, ctx, 0x08A3F848u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADA50u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADA5Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x14u; G[5] = G[17] + 0x1Cu; call_here(rt, ctx, 0x08B2171Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// The same slot store as 0x08C32494, with 0x08C31CE8 and 0x08B8C564 in place of its callees.
void func_08C327CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[5] = frame.at(0u); G[16] = G[6]; G[19] = frame.at(8u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31CE8u); G[17] = word(rt, G[16]); G[4] = G[18]; if (G[17] == 0u) { G[5] = load8(frame.at(0u)); G[4] = G[19]; call_here(rt, ctx, 0x08B8C564u); G[4] = G[16]; if (G[16] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[5] = load8(frame.at(0u)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08B8C564u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Virtual-base flag check on the sub-object at this+4 (its base found through the vtable at -0xC): when its flag 0x2000 is
// set, 0x08B62318 answers; on 0 the sub-object's +0x78 hook gets a virtual call, and when that answers -1 the sub-object
// is tail-called into 0x08C54CFC with its low flag bit set.
void func_08C70190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    bool tail = false;
    u32 tail_a0 = 0u;
    u32 tail_a1 = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, self + 4u);
        const u32 offset = word(rt, word(rt, object) - 0xCu);
        const u32 part = object + offset;
        ctx.gpr[3] = part;
        ctx.gpr[4] = offset;
        ctx.gpr[2] = word(rt, part + 0xCu) & 0x2000u;
        if (ctx.gpr[2] != 0u) {
            call_args(rt, ctx, 0x08B62318u, {offset});
            if (ctx.gpr[2] == 0u) {
                const u32 again = word(rt, self + 4u);
                const u32 base = again + word(rt, word(rt, again) - 0xCu);
                const u32 hook_owner = word(rt, base + 0x78u);
                ctx.gpr[2] = base;
                ctx.gpr[3] = hook_owner;
                ctx.gpr[4] = hook_owner;
                if (hook_owner != 0u) {
                    ctx.gpr[3] = word(rt, hook_owner);
                    const u32 hook = word(rt, ctx.gpr[3] + 0x18u);
                    call_virtual(rt, ctx, hook, {hook_owner});
                    ctx.gpr[3] = 0xFFFFFFFFu;
                    if (ctx.gpr[2] == 0xFFFFFFFFu) {
                        const u32 owner = word(rt, self + 4u);
                        ctx.gpr[2] = word(rt, owner);
                        ctx.gpr[3] = word(rt, ctx.gpr[2] - 0xCu);
                        ctx.gpr[4] = owner + ctx.gpr[3];
                        ctx.gpr[5] = word(rt, ctx.gpr[4] + 0x14u) | 1u;
                        tail_a0 = ctx.gpr[4];
                        tail_a1 = ctx.gpr[5];
                        tail = true;
                    }
                }
            }
        }
    }
    if (tail) {
        ctx.gpr[4] = tail_a0;
        ctx.gpr[5] = tail_a1;
        jump(ctx, 0x08C54CFCu);
    }
}
// Heap sort step over 8-byte records (an int key at +0, a float at +4) from a0 to a1, as std::__sort_heap: while at least
// two records remain, the last record is saved, the first one moves to its place, and the rest is sifted down by 0x08C3E6F0.
void func_08C3ED78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const s32 size = static_cast<s32>(last - first);
    const bool small = (size >> 3) < 2;
    ctx.gpr[2] = small ? 1u : 0u;
    if (!small) {
        u32 hole = last;
        u32 pivot = last - 4u;
        s32 rest = size - 8;
        bool more = true;
        do {
            const u32 key_value = word(rt, pivot - 4u);
            ctx.fpr[0] = float_at(rt, pivot);
            const u32 key = word(rt, first);
            put(rt, frame.at(0u), key_value);
            put_float(rt, frame.at(4u), ctx.fpr[0]);
            const s32 count = rest >> 3;
            hole -= 8u;
            const u32 second = word(rt, first + 4u);
            put(rt, hole, key);
            put(rt, hole + 4u, second);
            call_args(rt, ctx, 0x08C3E6F0u, {first, 0u, static_cast<u32>(count), frame.at(0u)});
            pivot -= 8u;
            rest -= 8;
            more = count >= 2;
        } while (more);
    }
}
// Stores two temporaries: 0x0880AD24 fills sp+4 when a2 > 0, its text goes to the object's +0xE8 member through
// 0x088297A8 and 0x0880AA54 (with 0x088294D0 on the sp temporary); both temporaries are released with 0x08A5B9EC.
void func_0880AD64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 temp = frame.at(0u);
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_args(rt, ctx, 0x0880AD24u, {text, ctx.gpr[5], ctx.gpr[6], extra});
        const u32 object = word(rt, text);
        if (object == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08C98334u});
        const u32 member = word(rt, object + 0xE8u);
        call_args(rt, ctx, 0x088297A8u, {temp, extra});
        const u32 value = word(rt, temp);
        if (value == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08C9834Cu});
        const u32 converted = call_args(rt, ctx, 0x088294D0u, {value});
        call_args(rt, ctx, 0x0880AA54u, {member, converted});
        call_args(rt, ctx, 0x08A5B9ECu, {temp});
        call_args(rt, ctx, 0x08A5B9ECu, {text});
    }
}
// Calls 0x0880B8F8 on the temporary at sp+4 when a2 > 0 (then 0x0880C0AC with the object's +0xE8 member and a3, and the
// temporary is released; the flag is 1), and passes the flag to 0x08A85B1C, which fills sp. a0 is assigned from sp (0x08A5BAD8)
// unless it is sp itself, and sp is released (0x08A5B9EC).
// Runs 0880B8F8 into a frame slot when a2 > 0 (asserting the object), 0880C0AC on the object's +0xE8 with a3, and releases
// the slot; then 08A85B1C stores the status (1 when the object ran), and a0 is released if it is not the frame slot.
void func_0880C134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[2] = 0u; G[18] = G[7]; G[17] = G[4]; G[4] = G[19]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x0880B8F8u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9848Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = word(rt, G[16] + 0xE8u); G[5] = G[18]; call_here(rt, ctx, 0x0880C0ACu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = 1u; } G[4] = frame.at(0u); G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Rebuilds the table at a0+4: when its tag (+0xC) is 0x64 the old contents are released (0x08B89DAC); then the
// 0x10-byte records from a1+0x90 back to a1 are copied into the table at its end (count from +4 sizes it), the last
// word is stored, and the result is tail-called into 0x08B89DD4 with a0 = the table and a1 = 1.
void func_08818168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4] + 4u;
    const u32 source = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0xCu) == 0x64u) call_args(rt, ctx, 0x08B89DACu, {self, 1u});
        const u32 count = word(rt, self + 4u);
        const u32 bytes = ((((count << 2) + (count << 5)) + count) << 2) + 0x10u;
        u32 from = source;
        u32 to = self + bytes;
        const u32 limit = source + 0x90u;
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
            ctx.gpr[3] = w1;
        } while (from != limit);
        ctx.gpr[2] = word(rt, from);
        put(rt, to, ctx.gpr[2]);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 1u;
    }
    jump(ctx, 0x08B89DD4u);
}
// Sets bit 0 of the word +0x638 of the object that a0's table returns (0x0885EDF8) from the virtual +0x3C of the
// object in a3, after the text at sp+0 is converted (0x088294D0) and released; the object's pointer may be 0x08C9A2B4-checked.
void func_0882BC68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_args(rt, ctx, 0x088297A8u, {temp, ctx.gpr[5], ctx.gpr[6], slot});
        const u32 text = word(rt, temp);
        if (text == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
        const u32 converted = call_args(rt, ctx, 0x088294D0u, {text});
        const u32 target = call_args(rt, ctx, 0x0885EDF8u, {converted});
        call_args(rt, ctx, 0x08A5B9ECu, {temp});
        const u32 object = word(rt, slot);
        if (object == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        const u32 method = word(rt, word(rt, object) + 0x3Cu);
        const u32 flag = call_virtual(rt, ctx, method, {object});
        const u32 bits = word(rt, target + 0x638u);
        put(rt, target + 0x638u, ins(bits, flag, 0u));
    }
}
// Sets bit 1 of the word +0x638 of the object that a0's table returns (0x0885EDF8) from the virtual +0x3C of the
// object in a3, after the text at sp+0 is converted (0x088294D0) and released; the object's pointer may be 0x08C9A2B4-checked.
// Runs 088297A8 into a frame slot when a2 > 0 and asserts the object; 088294D0 and 0885EDF8 on it give the owner, which
// is released after the slot. Then the record (a3) object's method 0x3C runs and bit 1 of the owner's word 0x638 takes bit 0
// of its result.
void func_0882BD10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C9A2F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[2]; call_here(rt, ctx, 0x0885EDF8u); G[4] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); G[4] = 0x08C9A2B4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x638u); G[3] = (G[3] & ~(1u << 1)) | ((G[2] & 1u) << 1); put(rt, G[17] + 0x638u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Sets bit 2 of the word +0x638 of the object that a0's table returns (0x0885EDF8) from the virtual +0x3C of the
// object in a3, after the text at sp+0 is converted (0x088294D0) and released; the object's pointer may be 0x08C9A2B4-checked.
void func_0882BDB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_args(rt, ctx, 0x088297A8u, {temp, ctx.gpr[5], ctx.gpr[6], slot});
        const u32 text = word(rt, temp);
        if (text == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
        const u32 converted = call_args(rt, ctx, 0x088294D0u, {text});
        const u32 target = call_args(rt, ctx, 0x0885EDF8u, {converted});
        call_args(rt, ctx, 0x08A5B9ECu, {temp});
        const u32 object = word(rt, slot);
        if (object == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        const u32 method = word(rt, word(rt, object) + 0x3Cu);
        const u32 flag = call_virtual(rt, ctx, method, {object});
        const u32 bits = word(rt, target + 0x638u);
        put(rt, target + 0x638u, ins(bits, flag, 2u));
    }
}
// Converts the value of a0's owner: 0x088547C4 makes the text at sp+4, 0x08854678 and 0x088A7618 turn its object into an
// int, which is scaled by the float 0x38D1B717 and passed to 0x08A87EEC (sp is the temporary); a0 is assigned from sp
// (0x08A5BAD8) unless it is sp, and sp is released (0x08A5B9EC).
void func_0885765C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A7618u); ctx.fpr[1] = std::bit_cast<float>(G[2]); G[1] = 0x38D1B717u; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[4] = frame.at(0u); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[2])); ctx.fpr[12] = psp_mul(ctx.fpr[0], ctx.fpr[12]); call_here(rt, ctx, 0x08A87EECu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Two text temporaries (0x08AB85F0 and 0x08AB856C on sp+4) feed 0x08B77BFC; a0's owner is then given the count at sp+0xC
// through 0x0886D3AC when positive, and the temporary at sp+4 is released (0x08B60804, 0x08B93554) unless it is the empty one.
void func_088788A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    call_args(rt, ctx, 0x08AB85F0u, {text});
    const u32 first = call_args(rt, ctx, 0x08AB856Cu, {text});
    const u32 second = call_args(rt, ctx, 0x08AB856Cu, {text});
    const u32 number = call_args(rt, ctx, 0x08B77BFCu, {second});
    ctx.gpr[5] = number;
    const s32 count = static_cast<s32>(word(rt, frame.at(0xCu)));
    if (count > 0) call_args(rt, ctx, 0x0886D3ACu, {word(rt, owner), number, first});
    const u32 node = word(rt, text);
    const u32 record = node - 0xCu;
    ctx.gpr[2] = 0x08D75298u;
    if (record != 0x08D75298u) {
        const s32 remaining = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {node - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_args(rt, ctx, 0x08B93554u, {record, frame.at(0u)});
    }
}
// Two text temporaries as in 0x088788A4, then 0x088757EC and 0x08876188 take the target and the argument; the
// count at sp+0xC is not used. The temporary at sp+4 is released as in 0x088788A4.
void func_08878A18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; G[18] = G[5]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088757ECu); G[4] = G[17]; G[5] = G[18]; G[6] = 0u; G[7] = 0u; call_here(rt, ctx, 0x08876188u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// The same as 0x08878A18 with the last argument of 0x08876188 set to 1.
void func_08878AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; G[18] = G[5]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088757ECu); G[4] = G[17]; G[5] = G[18]; G[6] = 1u; G[7] = 0u; call_here(rt, ctx, 0x08876188u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Copies a float into the object at +0x44 (its +0x1C): the value is the float at +0x164, or, when the object at +0x48 is
// there, what its virtual +0x14 answers and its +0x50 method runs with the argument; when bit 14 of +0x78 is set,
// 0x08B6728C runs first with the value and 1.0.
void func_08884BD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    u32 target = word(rt, self + 0x44u);
    if (target != 0u) {
        const u32 owner = word(rt, self + 0x48u);
        bool load = true;
        if (owner != 0u) {
            const u32 hook = word(rt, word(rt, owner) + 0x14u);
            const u32 ready = call_virtual(rt, ctx, hook, {owner});
            ctx.gpr[5] = arg;
            if (ready != 0u) {
                const u32 owner2 = word(rt, self + 0x48u);
                const u32 hook2 = word(rt, word(rt, owner2) + 0x50u);
                call_virtual(rt, ctx, hook2, {owner2, arg});
                load = false;
            }
            target = word(rt, self + 0x44u);
        }
        if (load) ctx.fpr[0] = float_at(rt, self + 0x164u);
        ctx.gpr[2] = word(rt, self + 0x78u);
        ctx.gpr[1] = 0x3F800000u;
        ctx.fpr[13] = std::bit_cast<float>(ctx.gpr[1]);
        ctx.gpr[2] = (ctx.gpr[2] >> 14) & 1u;
        ctx.fpr[12] = ctx.fpr[0];
        if (ctx.gpr[2] != 0u) call_here(rt, ctx, 0x08B6728Cu);
        put_float(rt, target + 0x1Cu, ctx.fpr[0]);
    }
}
// Object a0 (its +0x48 member): clears its count at +0x7A, then walks the list at 08C89A10 (values from its frame slots),
// calling the member's method 0x30 on each value and appending each non-negative result to the object's halfword array
// at +0x7C while the count at +0x7A grows.
void func_08884EF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    u32 owner = word(rt, self + 0x48u);
    store16(self + 0x7Au, 0u);
    if (owner != 0u) {
        u32 value = word(rt, 0x08C89A10u);
        put(rt, frame.at(4u), word(rt, 0x08C89A10u + 4u));
        put(rt, frame.at(0u), value);
        if (value != 0u) {
            u32 cursor = frame.at(4u);
            bool first = true;
            do {
                if (!first) owner = word(rt, self + 0x48u);
                first = false;
                const u32 method = word(rt, word(rt, owner) + 0x30u);
                ctx.gpr[4] = owner;
                ctx.gpr[5] = value;
                call_here(rt, ctx, method);
                if (static_cast<s32>(ctx.gpr[2]) >= 0) {
                    const u32 raw = load16(self + 0x7Au);
                    store16(self + (sext(raw, 16) << 1) + 0x7Cu, ctx.gpr[2]);
                    store16(self + 0x7Au, raw + 1u);
                }
                value = word(rt, cursor);
                cursor += 4u;
            } while (value != 0u);
        }
        ctx.gpr[2] = value;
    }
}
// Pending flush of the object at a0. When the byte at +0x6B is set it is cleared, 0x088963F0 runs on word(+0x24), then
// 0x08890D80 runs on the slot at self + 4 * word(+0x70) (its +0x44 word, the owner's +0xF4 word, +4, +0x18 and a1 & 0xFF),
// then 0x088DA788 on +4 and +0x18. If that result's byte at +0x199 is 0 and a1 & 0xFF is set, +0x6C becomes 1 (v0 = 1);
// otherwise the slot's +0x50 word becomes 0x481907FF (v0 = 0x481907FF). With the byte clear, v0 = 0.
void func_08891D60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 flag = G[5] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const u32 self = G[4];
    G[2] = load8(self + 0x6Bu);
    if (G[2] != 0u) {
        store8(self + 0x6Bu, 0u);
        call_args(rt, ctx, 0x088963F0u, {word(rt, self + 0x24u)});
        const u32 owner = word(rt, self + 0x24u);
        const u32 index = word(rt, self + 0x70u);
        call_args(rt, ctx, 0x08890D80u,
                  {word(rt, self + 4u * index + 0x44u), word(rt, owner + 0xF4u), word(rt, self + 4u),
                   word(rt, self + 0x18u), flag});
        const u32 link = call_args(rt, ctx, 0x088DA788u, {word(rt, self + 4u), word(rt, self + 0x18u)});
        G[3] = load8(link + 0x199u);
        if (G[3] == 0u && flag != 0u) {
            store8(self + 0x6Cu, 1u);
            G[2] = 1u;
        } else {
            const u32 at = self + 4u * word(rt, self + 0x70u);
            G[3] = at;
            put(rt, at + 0x50u, 0x481907FFu);
            G[2] = 0x481907FFu;
        }
    }
}
void func_08896BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1F60u; G[16] = G[4]; G[18] = G[16] + 0x8Cu; G[17] = G[16] + 0xD0u; put(rt, G[4], G[2]); G[4] = G[4] + 0xDCu; call_here(rt, ctx, 0x08B1C950u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xD0u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xD0u, 0u); } G[4] = G[16] + 0x98u; call_here(rt, ctx, 0x08B1C950u); G[3] = word(rt, G[18] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x8Cu); call_here(rt, ctx, G[2]); put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x8Cu, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08898F78u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B64654u); }
// Table reset and copy: clears the three halfwords of each of the 12 slots at a1 (+4, +0x1C, +0x34), stores the table count
// (word at *a0 + 0x4C8 + 0x1C30) at a1, then, while count + 1 is positive, converts each table float (x 3.6, toward zero)
// into the halfwords at a1 + 4, + 0x1C and + 0x34, advancing a1 by 2 per entry. v0 = count + 1 without a copy, else 0.
// Fills the 12-entry table at a1 with zeros (three halfword fields per entry), then converts the float table at
// word(a0)+0x4C8+0x1C30 into the halfword fields at a1 (x3.6, truncated) while the count is positive. Returns 0 when done.
void func_088A5C18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[6] = 0u; G[4] = G[5]; G[3] = word(rt, G[2] + 0x4C8u); G[7] = 0xCu; G[8] = G[3] + 0x1C30u; do { G[6] += 1u; store16(G[4] + 4u, 0u); store16(G[4] + 0x1Cu, 0u); store16(G[4] + 0x34u, 0u); G[4] += 2u; } while (G[6] != G[7]); G[3] = word(rt, G[8]); put(rt, G[5], G[3]); G[2] = word(rt, G[8]) + 1u; G[6] = G[8]; if (static_cast<std::int32_t>(G[2]) <= 0) return; G[4] = G[8]; G[7] = 0u; G[1] = 0x40666666u; ctx.fpr[1] = std::bit_cast<float>(G[1]); do { ctx.fpr[0] = float_at(rt, G[6] + 0x54u); G[7] += 1u; G[6] += 4u; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); G[2] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[2]); store16(G[5] + 4u, G[2]); G[3] = load16(G[4] + 4u); store16(G[5] + 0x1Cu, G[3]); G[2] = load16(G[4] + 0x18u); G[4] += 2u; store16(G[5] + 0x34u, G[2]); G[2] = word(rt, G[8]) + 1u; G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[5] += 2u; } while (G[2] != 0u); }
// Pending pair at +0x328: when that byte is set, 0x08BB0C98 runs on words +0x2E4 and +0x2EC with the record 0x088B46A8 at
// sp+0x10 (sp+0x14 = 0); the results are kept at sp+0x18..0x24. Then the virtual +0x14 of word(+8) runs on that object,
// 0x088B243C on the object, and 0x08BB0C98 again on words +0x2EC / +0x2E4 with the record 0x088B4640 at sp.
// The last call's v0 / v1 stay. With the byte clear, v0 = 0.
void func_088B260C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x40u);
    G[6] = frame.at(0x10u);
    G[2] = load8(self + 0x328u);
    if (G[2] != 0u) {
        put(rt, frame.at(0x10u), 0x088B46A8u);
        put(rt, frame.at(0x14u), 0u);
        G[4] = word(rt, self + 0x2E4u);
        G[5] = word(rt, self + 0x2ECu);
        call_here(rt, ctx, 0x08BB0C98u);
        put(rt, frame.at(0x18u), G[2]);
        put(rt, frame.at(0x1Cu), G[3]);
        put(rt, frame.at(0x20u), G[2]);
        put(rt, frame.at(0x24u), G[3]);
        const u32 object = word(rt, self + 8u);
        G[5] = object;
        G[2] = word(rt, object);
        G[3] = word(rt, G[2] + 0x14u);
        G[4] = object;
        call_here(rt, ctx, G[3]);
        ctx.fpr[12] = ctx.fpr[0];
        G[4] = self;
        call_here(rt, ctx, 0x088B243Cu);
        G[5] = word(rt, self + 0x2ECu);
        G[4] = word(rt, self + 0x2E4u);
        G[2] = 0x088B4640u;
        G[6] = frame.at(0u);
        put(rt, frame.at(0u), G[2]);
        put(rt, frame.at(4u), 0u);
        call_here(rt, ctx, 0x08BB0C98u);
        put(rt, frame.at(8u), G[2]);
        put(rt, frame.at(0xCu), G[3]);
        put(rt, frame.at(0x20u), G[2]);
        put(rt, frame.at(0x24u), G[3]);
    }
}
// Resets two record tables of the object at a0: word +0x2C = -1; 36 records of 0x28 bytes from +0x30 (words +8..+0x1C
// zeroed, then the record's words +0x50, +0x54 and +0x58 zeroed); then 36 records of 0x24 bytes from +0x64C (words -0xC..+8
// zeroed, float 1.0 at +0x65C, words +0x658 and +0x660 zeroed); word +0x63C = 0.
void func_088CBBC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    put(rt, self + 0x2Cu, 0xFFFFFFFFu);
    u32 record = self;
    u32 slot = self + 0x30u;
    for (u32 n = 0u; n != 36u; ++n) {
        for (u32 off = 8u; off <= 0x1Cu; off += 4u) put(rt, slot + off, 0u);
        slot += 0x28u;
        put(rt, record + 0x50u, 0u);
        put(rt, record + 0x54u, 0u);
        put(rt, record + 0x58u, 0u);
        record += 0x28u;
    }
    ctx.fpr[0] = std::bit_cast<float>(0x3F800000u);
    record = self;
    u32 slot2 = self + 0x64Cu;
    for (u32 n = 0u; n != 36u; ++n) {
        put(rt, slot2 - 0xCu, 0u);
        put(rt, slot2 - 8u, 0u);
        put(rt, slot2 - 4u, 0u);
        put(rt, slot2, 0u);
        put(rt, slot2 + 4u, 0u);
        put(rt, slot2 + 8u, 0u);
        slot2 += 0x24u;
        put_float(rt, record + 0x65Cu, ctx.fpr[0]);
        put(rt, record + 0x660u, 0u);
        put(rt, record + 0x658u, 0u);
        record += 0x24u;
    }
    put(rt, self + 0x63Cu, 0u);
    G[2] = slot2;
    G[3] = record;
}
void func_088DE348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4] + 0x640u); call_here(rt, ctx, 0x088E4AA8u); if (G[2] != 0u) { G[4] = word(rt, G[17] + 0x640u); call_here(rt, ctx, 0x088E59A0u); } G[4] = G[17]; call_here(rt, ctx, 0x088DA168u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = word(rt, G[17] + 0x148u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x70u); G[16] = word(rt, G[17] + 0x640u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x088E49D0u); G[16] = word(rt, G[17] + 0x640u); G[5] = 1u; G[6] = 0u; G[4] = G[17]; call_here(rt, ctx, 0x088DE24Cu); G[4] = G[16]; call_here(rt, ctx, 0x088E57CCu); G[4] = G[17]; G[5] = 1u; G[6] = 0u; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x088D9BBCu); }
// Float shift for a1 = n (n < 4: nothing, v0 = 1). top = a2 + 12n. Copies 3n - 9 floats downwards (source top-16-4k,
// destination top-4-4k), stores f1 = [top-4], f2 = [top-12], f3 = [top-8] at a2 +0x20, +0x18, +0x1C. Then with
// base = a3 + 8n it copies 2n - 6 floats downwards (source base-12-4k, destination base-4-4k) and stores [base-4] and
// [base-8] at a3 +0x14 and +0x10. Left in the registers: v0 = a3 + 24, t0 = a3 + 16 (the a3 + 8n base has moved).
// Leaf: for n = a1 >= 4, shifts two float windows (at a2 + 12n and a3 + 8n) by 3n-9 and 2n-6 entries and stores the four
// window-end floats. v0 is n << 2 when n < 4, else the last window address.
void func_088F3564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5];
    const u32 base = ctx.gpr[6];
    const u32 aux = ctx.gpr[7];
    ctx.gpr[2] = count << 2;
    if (static_cast<s32>(count) < 4) return;
    u32 cursor = base + count * 12u;
    const s32 shifts = static_cast<s32>(count * 3u) - 9;
    float f1 = float_at(rt, cursor - 4u);
    float f3 = float_at(rt, cursor - 8u);
    u32 g2 = cursor - 0xCu;
    float f2 = float_at(rt, cursor - 0xCu);
    if (shifts > 0) {
        u32 k = 0u;
        do {
            g2 -= 4u;
            const float f0 = float_at(rt, g2);
            cursor -= 4u;
            k += 1u;
            put_float(rt, cursor, f0);
        } while (k != static_cast<u32>(shifts));
    }
    g2 = (count << 3) + aux;
    put_float(rt, base + 0x20u, f1);
    const s32 shifts2 = static_cast<s32>(count * 2u) - 6;
    u32 g8 = g2 - 8u;
    put_float(rt, base + 0x18u, f2);
    put_float(rt, base + 0x1Cu, f3);
    f1 = float_at(rt, g2 - 4u);
    f2 = float_at(rt, g2 - 8u);
    if (shifts2 > 0) {
        u32 k = 0u;
        do {
            g8 -= 4u;
            const float f0 = float_at(rt, g8);
            g2 -= 4u;
            k += 1u;
            put_float(rt, g2, f0);
        } while (k != static_cast<u32>(shifts2));
    }
    put_float(rt, aux + 0x14u, f1);
    put_float(rt, aux + 0x10u, f2);
    ctx.gpr[2] = g2;
}
// Entry lookup: count = 0x088FAF74(word(a0)). For index a1 with 0 <= index < count, 0x088FAF9C(word(a0), index) gives the
// entry; its three words are copied to a2, a3 gets 0 at +0 and +8 and (fourth float of the entry + pi) at +4.
// Returns 1; otherwise nothing is written and 0 is returned.
void func_088FE470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 list = G[4];
    const s32 index = static_cast<s32>(G[5]);
    const u32 out = G[6];
    const u32 pad = G[7];
    const s32 count = static_cast<s32>(call_args(rt, ctx, 0x088FAF74u, {word(rt, list)}));
    if (index >= 0 && index < count) {
        const u32 entry = call_args(rt, ctx, 0x088FAF9Cu, {word(rt, list), static_cast<u32>(index)});
        put(rt, out, word(rt, entry));
        put(rt, out + 4u, word(rt, entry + 4u));
        put(rt, out + 8u, word(rt, entry + 8u));
        put(rt, pad, 0u);
        const float pi = std::bit_cast<float>(0x40490FDBu);
        const float fourth = float_at(rt, entry + 0xCu);
        put(rt, pad + 8u, 0u);
        ctx.fpr[1] = pi;
        ctx.fpr[0] = fourth + pi;
        put_float(rt, pad + 4u, ctx.fpr[0]);
        G[2] = 1u;
    } else {
        G[2] = 0u;
    }
}
// Binary search over the 0x28-byte entries of the table at word(a0+0x58) (key float at +0x24, relative to the first key).
// f12 is shifted by the float at +0x14 when negative; a key that is negative is shifted the same way. The search runs for
// the first entry whose key is not below f12. Fewer than two entries: v0 = 0. Otherwise v0 = the last low index - 1.
void func_08900F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 table = word(rt, self + 0x58u);
    G[8] = table;
    const s32 count = static_cast<s32>(word(rt, self + 0x54u));
    G[6] = static_cast<u32>(count);
    ctx.fpr[1] = 0.0f;
    ctx.fpr[2] = float_at(rt, table + 0x24u);
    float x = ctx.fpr[12] - ctx.fpr[2];
    if (x < ctx.fpr[1]) {
        ctx.fpr[0] = float_at(rt, self + 0x14u);
        x += ctx.fpr[0];
    }
    if (count < 2) {
        G[2] = 0u;
        G[3] = 0u;
    } else {
        s32 high = count;
        s32 low = 1;
        s32 mid = 0;
        ctx.fpr[3] = ctx.fpr[1];
        do {
            mid = (high + low) / 2;
            ctx.fpr[0] = float_at(rt, table + 40u * static_cast<u32>(mid) + 0x24u);
            ctx.fpr[1] = ctx.fpr[0] - ctx.fpr[2];
            if (ctx.fpr[1] < ctx.fpr[3]) {
                ctx.fpr[0] = float_at(rt, self + 0x14u);
                ctx.fpr[1] += ctx.fpr[0];
            }
            if (ctx.fpr[1] < x) {
                low = mid + 1;
            } else {
                high = mid;
            }
        } while (low < high);
        G[2] = static_cast<u32>(low - 1);
        G[3] = G[2];
        G[5] = static_cast<u32>(mid);
        G[6] = static_cast<u32>(high);
        G[7] = static_cast<u32>(low);
    }
    ctx.fpr[12] = x;
}
// Releases a member of the object at a0 (a1 passed on): 0x0894CFF8 gives the info of a0; unless its tag at word(+8)+3
// is 4 and the owner at +0x1C is set, the owner's virtual +8 runs with a0 = owner, a1 = a1, a2 = a 13-word block at
// sp (word 0 = -1, the rest 0). Then 0x089593DC runs on a0 and a1.
void func_08958D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x50u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x0894CFF8u); G[3] = word(rt, G[2] + 8u); G[2] = 4u; G[4] = sext(load8(G[3] + 3u), 8); G[5] = G[17]; if (G[4] != G[2]) { G[3] = word(rt, G[16] + 0x1Cu); G[6] = frame.at(0u); G[4] = G[3]; if (G[3] != 0u) { G[2] = 0xFFFFFFFFu; put(rt, frame.at(0u), G[2]); for (std::uint32_t off = 4u; off <= 0x30u; off += 4u) put(rt, frame.at(off), 0u); G[2] = word(rt, G[3]); G[3] = word(rt, G[2] + 8u); call_here(rt, ctx, G[3]); } } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089593DCu); } G[16] = s0; G[17] = s1; }
// Init of the object at a0: 0x0896BDF8 on it, vtable 0x08CBC030 at +0 and 0x08CBC26C at +0x38, 0x08984824 on +0xF0 and
// 0x089CC6C0 on +0x1E0, then +0x1F4 = 0x08D74FDC, zeroes at +0x1E4, +0x1EC, +0x1F0 (words) and +0x1E8..+0x1EB (bytes).
// Last, 0x0896A9C4 runs on the object with a1 = a2 = 0, a3 = &256.0f and a4 = &24.0f (both in the frame); its v0 is returned.
void func_0898D484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    call_args(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CBC030u);
    put(rt, self + 0x38u, 0x08CBC26Cu);
    call_args(rt, ctx, 0x08984824u, {self + 0xF0u});
    call_args(rt, ctx, 0x089CC6C0u, {self + 0x1E0u});
    put(rt, self + 0x1F4u, 0x08D74FD0u + 0xCu);
    put(rt, self + 0x1E4u, 0u);
    store8(self + 0x1E8u, 0u);
    store8(self + 0x1E9u, 0u);
    store8(self + 0x1EAu, 0u);
    store8(self + 0x1EBu, 0u);
    put(rt, self + 0x1ECu, 0u);
    put(rt, self + 0x1F0u, 0u);
    put_float(rt, frame.at(4u), 256.0f);
    put_float(rt, frame.at(0u), 24.0f);
    call_args(rt, ctx, 0x0896A9C4u, {self, 0u, 0u, frame.at(4u), frame.at(0u)});
}
// Calls 08BF6204 on a0+0x154 (a2 as the key). When its result is not a0+0x158 and its link chain holds a value, runs
// 089FE2E0 on that value into a frame slot, releases a1 through 08A5BAD8 when it differs from the slot, and returns 1; else 0.
void func_089A41A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 keep = ctx.gpr[5];
    ctx.gpr[4] = self + 0x154u;
    ctx.gpr[5] = ctx.gpr[6];
    call_here(rt, ctx, 0x08BF6204u);
    const u32 end = self + 0x158u;
    bool ok = false;
    if (end != ctx.gpr[2]) {
        const u32 entry = ctx.gpr[2];
        const u32 link = word(rt, entry + 0x14u);
        if (link != 0u && word(rt, link + 4u) != 0u) {
            const u32 value = word(rt, entry + 0x14u);
            if (value != 0u) {
                const u32 temp = frame.at(4u);
                put(rt, frame.at(0u), value);
                ctx.gpr[4] = temp;
                ctx.gpr[5] = frame.at(0u);
                call_here(rt, ctx, 0x089FE2E0u);
                ctx.gpr[5] = word(rt, frame.at(4u));
                if (keep != temp) {
                    ctx.gpr[4] = keep;
                    call_here(rt, ctx, 0x08A5BAD8u);
                }
                ctx.gpr[4] = temp;
                call_here(rt, ctx, 0x08A5B9ECu);
                ok = true;
            }
        }
    }
    ctx.gpr[2] = ok ? 1u : 0u;
}
// Object a0: fetches 08CF4ACC through 08B344E0; when its flag byte 0x6C is set, calls its method 0x108 on a frame record
// (flag 1.0f at +0xC) and runs 089AC0A0 on it; then 089A73B8 on the +0x68 member when set; then 08B3457C on 08CF4ACC.
void func_089AC200(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[4] = 0x08CF4ACCu;
    call_here(rt, ctx, 0x08B344E0u);
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[4] = self;
    if (load8(self + 0x6Cu) != 0u) {
        const u32 object = word(rt, self);
        const u32 method = word(rt, object + 0x108u);
        ctx.fpr[0] = 1.0f;
        put_float(rt, frame.at(0xCu), ctx.fpr[0]);
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(8u), 0u);
        call_here(rt, ctx, method);
        ctx.fpr[12] = 0.0f;
        ctx.fpr[13] = ctx.fpr[12];
        ctx.fpr[14] = float_at(rt, 0x08CDE764u);
        ctx.fpr[15] = float_at(rt, 0x08CDE760u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x089AC0A0u);
    }
    const u32 member = word(rt, self + 0x68u);
    ctx.gpr[5] = self;
    ctx.gpr[4] = member;
    if (member != 0u) call_here(rt, ctx, 0x089A73B8u);
    ctx.gpr[4] = 0x08CF4ACCu;
    call_here(rt, ctx, 0x08B3457Cu);
}
// When a2 == 1: runs 089BB3A8 into a frame slot (asserting the object and the a3 record), calls the record's method 0x5C
// on the object, then 089BD694 and 08A69D68 on the frame value and releases the slot. Returns 1 (v0) on the other path.
void func_089BD844(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(4u);
    const u32 record_arg = ctx.gpr[7];
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = scratch;
    if (ctx.gpr[6] == 1u) {
        call_here(rt, ctx, 0x089BB3A8u);
        const u32 object = word(rt, scratch);
        if (object == 0u) {
            ctx.gpr[4] = 0x08CA5CB0u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 record = word(rt, record_arg);
        if (record == 0u) {
            ctx.gpr[4] = 0x08CA5CA8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 method = word(rt, word(rt, record) + 0x5Cu);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = record;
        call_here(rt, ctx, method);
        ctx.gpr[4] = object;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x089BD694u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A69D68u);
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// When a2 > 0: 08A85940 fills a frame slot from a3, 089BEE4C runs on it with a1 (asserting both results), then 08A855E8
// and 089BEA14 link them and both slots are released.
void func_089BFA78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(4u);
    const u32 arg1 = ctx.gpr[5];
    ctx.gpr[4] = scratch;
    ctx.gpr[5] = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_here(rt, ctx, 0x08A85940u);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = arg1;
        call_here(rt, ctx, 0x089BEE4Cu);
        const u32 object = word(rt, frame.at(0u));
        if (object == 0u) {
            ctx.gpr[4] = 0x08CA5EB4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 owner = word(rt, scratch);
        if (owner == 0u) {
            ctx.gpr[4] = 0x08CA5EACu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x08A855E8u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x089BEA14u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Sets a0's vtable to 08D74FDC, then walks the list 089F9E54 gives (node + 0x10 links) up to its end: a node whose +4 link
// is a1 is released through 08B855E0 and the walk stops; other nodes are released through 08B5F100. Returns a0.
void func_089F9ED4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08D74FDCu; G[19] = G[4]; G[18] = G[5]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x089F9E54u); G[16] = word(rt, G[2] + 0xCu); call_here(rt, ctx, 0x089F9E54u); G[17] = G[2] + 4u; G[5] = G[16] + 0x10u; while (G[16] != G[17]) { G[2] = word(rt, G[5] + 4u); if (G[18] == G[2]) { G[4] = G[19]; call_here(rt, ctx, 0x08B855E0u); break; } G[4] = G[16]; call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; G[5] = G[2] + 0x10u; } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Initialises the object at a0 (its +0x10 and +0x34 links are inserted through 08AB9270 and 08AB9284), sets its vtable
// (08D74FDC) and fields, runs 08ABB9E8 (its result is stored at +0x58), then links both to the object.
void func_08A24D04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 head = self + 0x10u;
    const u32 tail = self + 0x34u;
    call_here(rt, ctx, 0x08AB9270u);
    ctx.gpr[4] = head;
    call_here(rt, ctx, 0x08AB9284u);
    ctx.gpr[4] = tail;
    call_here(rt, ctx, 0x08AB9284u);
    const u32 vtable = 0x08D74FDCu;
    ctx.fpr[0] = 1.0f;
    put(rt, self + 0x68u, vtable);
    put_float(rt, self + 0x88u, ctx.fpr[0]);
    put(rt, self + 0x58u, 0u);
    put(rt, self + 0x5Cu, 0u);
    put(rt, self + 0x60u, 0u);
    put(rt, self + 0x64u, vtable);
    put(rt, self + 0x6Cu, 0u);
    put(rt, self + 0x70u, 0u);
    put_float(rt, self + 0x74u, ctx.fpr[0]);
    put(rt, self + 0x78u, 0u);
    put_float(rt, self + 0x7Cu, ctx.fpr[0]);
    put_float(rt, self + 0x80u, ctx.fpr[0]);
    put(rt, self + 0x84u, 0u);
    ctx.gpr[4] = 0u;
    call_here(rt, ctx, 0x08ABB9E8u);
    put(rt, self + 0x58u, ctx.gpr[2]);
    put(rt, head + 0x10u, self);
    put(rt, tail + 0x10u, self);
}
// Quantises the float at a0+0x40, truncated to an int n (result in v0): n >= 601 to a multiple of 60, 61..600 to a
// multiple of 10, 31..60 to a multiple of 5, below 31 unchanged. Each divide is the asm's mult/mfhi/sra with the sign fix.
void func_08A38B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.fpr[0] = float_at(rt, ctx.gpr[4] + 0x40u);
    const s32 n = trunc_w_s(ctx.fpr[0]);
    const u32 sign = static_cast<u32>(n >> 31);
    const auto mulhi = [](s32 a, u32 magic) -> u32 {
        return static_cast<u32>(static_cast<s32>((static_cast<std::int64_t>(a) * static_cast<std::int32_t>(magic)) >> 32));
    };
    u32 result = static_cast<u32>(n);
    if (n >= 0x259) {
        const u32 q = sra(mulhi(n, 0x88888889u) + static_cast<u32>(n), 5u) - sign;
        result = (q << 6) - (q << 2);
    } else if (n >= 0x3D) {
        const u32 q = sra(mulhi(n, 0x66666667u), 2u) - sign;
        result = (q << 3) + (q << 1);
    } else if (n >= 0x1F) {
        const u32 q = sra(mulhi(n, 0x66666667u), 1u) - sign;
        result = (q << 2) + q;
    }
    ctx.gpr[2] = result;
}
// When a2 > 0: 08A6C410 fills a frame slot from a3, 08A40E90 fills the second slot from a1; both objects are asserted,
// 08A6BF80 runs on the second, 08B855E0 links the first's +0x44 member, and both slots are released.
void func_08A41824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 pair = frame.at(4u);
    const u32 self_arg = ctx.gpr[5];
    ctx.gpr[4] = pair;
    ctx.gpr[5] = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_here(rt, ctx, 0x08A6C410u);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = self_arg;
        call_here(rt, ctx, 0x08A40E90u);
        const u32 first = word(rt, frame.at(0u));
        if (first == 0u) {
            ctx.gpr[4] = 0x08CADBFCu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 second = word(rt, frame.at(4u));
        if (second == 0u) {
            ctx.gpr[4] = 0x08CADC64u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = second;
        call_here(rt, ctx, 0x08A6BF80u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = first + 0x44u;
        call_here(rt, ctx, 0x08B855E0u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = pair;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Fills a scratch record at the frame from `this` and `other` (0x08A4DEC8), then either has 0x08A4E198 build the object the
// +0x58 flag word's 0x1000 bit selects or measures `other` (0x08B35F60) into 0x08A4E084; passes that object to 0x08A4E6F4
// (a1 = 0, a2 = the inverted byte flag) and drops the scratch record with 0x08A4DF28. v0 = the object either path built.
void func_08A4E58C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x40u);
        const u32 self = G[4];
        const u32 other = G[5];
        const u32 inverted = (G[6] & 0xFFu) ^ 1u;
        G[18] = inverted;
        G[17] = self;
        G[16] = other;
        G[4] = frame.at(0u);
        G[5] = self;
        G[6] = inverted;
        call_here(rt, ctx, 0x08A4DEC8u);
        u32 built;
        if ((word(rt, self + 0x58u) & 0x1000u) != 0u) {
            G[4] = frame.at(0u);
            G[5] = other;
            G[6] = inverted;
            call_here(rt, ctx, 0x08A4E198u);
            built = G[2];
        } else {
            G[4] = other;
            call_here(rt, ctx, 0x08B35F60u);
            G[4] = frame.at(0u);
            G[5] = other;
            G[6] = G[2];
            call_here(rt, ctx, 0x08A4E084u);
            built = G[2];
        }
        G[4] = self;
        G[5] = 0u;
        G[6] = inverted;
        call_here(rt, ctx, 0x08A4E6F4u);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A4DF28u);
        G[2] = built;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Releases the four children a container keeps at +0xC, +8, +4 and +0: the first through 0x08A514DC and then 0x08B28BE0 on
// its +0x30 plus 0x08B64654, the second through 0x08A4FC60 and 0x08B64654, the last two through 0x08C7AC88. The child at
// +0 is released by a tail call, so the frame is closed before it.
// Object a0 (fields +0xC, +8, +4, +0): releases the +0xC part (08A514DC, then 08B28BE0 and 08B64654 on its +0x30 when set),
// the +8 part (08A4FC60 and 08B64654), then the +4 part through 08C7AC88 as a call; the +0 part is tail-jumped to 08C7AC88.
void func_08A5058C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A514DCu); G[16] = word(rt, G[17] + 0xCu); G[4] = G[16] + 0x30u; if (G[16] != 0u) { call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } } G[16] = word(rt, G[17] + 8u); G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08A4FC60u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[2] = word(rt, G[17] + 4u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08C7AC88u); G[2] = word(rt, G[17]); G[4] = G[2]; tail = G[2] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08C7AC88u); }
// Forwards `count = end - begin` to 0x08A98C1C (a0 = self, a1 = count) and, when the signed range ascends, hands each of
// the `count` elements at begin..end-1 of the array at `other`+0x14 to 0x08A5BAD8 at the matching slot of the array at
// self's head object +0x14, skipping the slots that already hold it. v0 = self on every path.
void func_08A99728(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7] - G[6]; G[17] = G[6]; G[16] = G[7]; G[16] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[16]) ? 1u : 0u; G[20] = G[5]; G[5] = G[19]; G[18] = G[4]; call_here(rt, ctx, 0x08A98C1Cu); G[2] = G[18]; if (G[16] != 0u) { G[16] = G[17] << 2; G[17] = 0u; G[3] = word(rt, G[18]); for (;;) { G[4] = word(rt, G[20] + 0x14u); G[5] = G[17] << 2; G[2] = word(rt, G[3] + 0x14u); G[3] = G[16] + G[4]; G[17] += 1u; G[2] += G[5]; G[16] += 4u; G[4] = G[2]; if (G[2] != G[3]) { G[5] = word(rt, G[3]); call_here(rt, ctx, 0x08A5BAD8u); } if (G[19] == G[17]) break; G[3] = word(rt, G[18]); } G[2] = G[18]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// With `object` set and its +0xA8 still zero, asks the vtable +8 of the object at object+0x54 for a slot, clears the slot's
// +0x30 byte, copies self+0x10's two words at +8/+0xC into the slot's +0x28/+0x2C and gives it to 0x08AB9168 with the
// size at object+0xB8 rounded up to 16. Then, when self+0x14 holds a callback, tail-calls it with a0 = self+0x18 and
// a1 = object.
// Object a1 whose +0xA8 is zero: calls the vtable method +8 of its +0x54 member, fills the result's fields from the record
// at a0+0x10 and calls 08AB9168 with the +0xB8 size rounded up to 16. Then tail-jumps (asm `jr t9`) to the a0 record's
// +0x14 target when it is set, with the +0x14 member's +4 as a0.
void func_08AB930C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; bool chk = true; if (G[5] != 0u) { G[2] = word(rt, G[5] + 0xA8u); if (G[2] == 0u) { G[4] = word(rt, G[5] + 0x54u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x10u); store8(G[2] + 0x30u, 0u); G[4] = G[3]; G[5] = word(rt, G[3] + 8u); G[8] = word(rt, G[3] + 0xCu); put(rt, G[2] + 0x28u, G[5]); put(rt, G[2] + 0x2Cu, G[8]); G[2] = word(rt, G[16] + 0xB8u); G[6] = G[2] + 0xFu; G[6] &= ~0xFu; G[5] = G[6]; call_here(rt, ctx, 0x08AB9168u); } } (void)chk; G[25] = word(rt, G[17] + 0x14u); G[5] = G[16]; G[4] = G[17] + 0x14u; if (G[25] != 0u) { G[4] = word(rt, G[4] + 4u); tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, G[25]); }
// Looks `key` up in the character-table whose header the call 0x08AC26C8 returns the entry count of: entries start at the
// table's +8 and each one's byte +2 is the stride to the next, a byte +0 equal to `key` being a hit. The entry found (or 0)
// goes to 0x08AC26D4 as a1 with a0 = self; v0 = self.
void func_08AC2730(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 table = G[5];
        const u32 key = G[6];
        G[18] = self;
        G[16] = key;
        G[4] = table;
        G[17] = word(rt, table);
        call_here(rt, ctx, 0x08AC26C8u);
        const s32 count = static_cast<s32>(G[2]);
        u32 entry = 0u;
        if (count > 0) {
            entry = G[17] + 8u;
            if (load8(entry) != key) {
                bool found = false;
                u32 index = 0u;
                for (;;) {
                    entry += load8(entry + 2u);
                    ++index;
                    if (index == static_cast<u32>(count)) break;
                    if (load8(entry) == key) {
                        found = true;
                        break;
                    }
                }
                if (!found) entry = 0u;
            }
        }
        G[4] = self;
        G[5] = entry;
        call_here(rt, ctx, 0x08AC26D4u);
        G[2] = self;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Locks self's head object +0xA8, marks it (0x08ACBC10), and when its +0xA5 and +0xA4 bytes are both clear calls
// 0x08ACB788 on it, runs its virtual +0x1C and sets +0xA5; then unlocks and returns 1 or, when either byte was set, 0.
void func_08ACBC78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0u; G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4]); G[18] = G[2] + 0xA8u; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08ACBC10u); G[3] = word(rt, G[16]); G[2] = load8(G[3] + 0xA5u); G[5] = G[17]; if (G[2] == 0u) { G[2] = load8(G[3] + 0xA4u); G[4] = G[3]; if (G[2] == 0u) { G[19] = 1u; call_here(rt, ctx, 0x08ACB788u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1Cu); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[2] = 1u; store8(G[3] + 0xA5u, G[2]); } } G[4] = G[18]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Looks up slot `index` in the table at 0x08D40674 (count at +0x28, base at +0x24, 0x100 bytes per slot): a valid index
// whose slot's +0xC bit 0 is set and whose +0x8B byte lacks bit 1 owns the slot, which is returned; anything else reports
// through 0x08AD83B8 when `report` is set (0x08CDFB3C bit 1 selects it) and gives 0.
void func_08ADDD88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 index = G[4];
    const u32 report = G[5];
    const u32 table = 0x08D40674u;
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(word(rt, table + 0x28u) - 1u) >= static_cast<s32>(index)) {
        const u32 slot = word(rt, table + 0x24u) + (index << 8);
        if ((word(rt, slot + 0xCu) & 1u) != 0u && (load8(slot + 0x8Bu) & 2u) == 0u) {
            G[2] = slot;
            return;
        }
    }
    if (report != 0u) {
        G[2] = 0x08CE0000u;
        G[5] = 0x08C90FE4u;
        G[6] = 0x6Au;
        G[7] = 0x08C90FF0u;
        G[9] = index;
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
            G[4] = word(rt, 0x08CDFB44u);
            call_here(rt, ctx, 0x08AD83B8u);
        }
    }
    G[5] = 0u;
    G[2] = 0u;
}
// Under the lock at self+4, adds the f0 of every node reached through self+0xFC's +8 link (each node's virtual +0x14) onto
// the count at self+0x108 converted to float, then divides by the count at self+0x104 (1.0 when it is zero) and unlocks.
// f0 = the ratio; f20 / f21 are kept in the frame across the calls, as the original spills them.
void func_08B0E4B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 4u; G[17] = G[4]; G[4] = G[18]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); put_float(rt, frame.at(0x14u), ctx.fpr[21]); call_here(rt, ctx, 0x08B34888u); ctx.fpr[0] = float_at(rt, G[17] + 0x108u); G[16] = word(rt, G[17] + 0xFCu); ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); while (G[16] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x14u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 8u); ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0]; G[16] = G[3]; } G[4] = word(rt, G[17] + 0x104u); G[1] = 0x3F800000u; ctx.fpr[21] = std::bit_cast<float>(G[1]); ctx.fpr[1] = std::bit_cast<float>(G[4]); if (G[4] != 0u) { ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[4])); ctx.fpr[21] = ctx.fpr[20] / ctx.fpr[0]; } G[4] = G[18]; call_here(rt, ctx, 0x08B34B24u); ctx.fpr[0] = ctx.fpr[21]; ctx.fpr[21] = float_at(rt, frame.at(0x14u)); ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Takes the handle at `owner`+0x10: with none, records 0x15 at owner+4 and returns -1; otherwise hands the object behind it
// to 0x08B33A24 after clearing the handle (the table at 0x08D477F0 locked around it, 0x08B2B800 on 0x08D477D4 with the
// object) and, when 0x08B33A24 answers a value, passes it to 0x08B1830C, stores the answer at owner+4 and returns -1.
void func_08B12CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 owner = G[5];
        G[18] = owner;
        call_here(rt, ctx, 0x08B104F8u);
        G[4] = 0x08D477F0u;
        const u32 handle = word(rt, owner + 0x10u);
        s32 result = -1;
        if (handle == 0u) {
            put(rt, owner + 4u, 0x15u);
        } else {
            const u32 object = word(rt, handle);
            call_here(rt, ctx, 0x08B344E0u);
            G[4] = 0x08D477D4u;
            G[5] = handle;
            call_here(rt, ctx, 0x08B2B800u);
            G[4] = 0x08D477F0u;
            call_here(rt, ctx, 0x08B3457Cu);
            G[4] = object;
            put(rt, owner + 0x10u, 0u);
            call_here(rt, ctx, 0x08B33A24u);
            result = 0;
            if (G[2] != 0u) {
                G[4] = G[2];
                call_here(rt, ctx, 0x08B1830Cu);
                put(rt, owner + 4u, G[2]);
                result = -1;
            }
        }
        G[2] = static_cast<u32>(result);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Constructor: runs the base 0x08B26AD4, sets the vtable 0x08CD9270, builds the sub-object at +0x182C (0x08B28D34),
// copies the two words at `source` +0/+4 into +0x185C/+0x1860, clears the two 8-byte entries at +0x1864, then sets the
// +0x28 byte, zeroes +0x1874 and derives +0x1868/+0x1870 (the count at +0x1860 halved) and +0x186C (that base plus the
// second entry's). v0 ends as that sum, as the original leaves it.
void func_08B18264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 source = G[5];
        G[17] = self;
        G[16] = source;
        call_here(rt, ctx, 0x08B26AD4u);
        put(rt, self, 0x08CD9270u);
        G[4] = self + 0x182Cu;
        call_here(rt, ctx, 0x08B28D34u);
        put(rt, self + 0x1858u, 0u);
        const u32 entries = self + 0x1864u;
        put(rt, self + 0x1860u, word(rt, source + 4u));
        put(rt, self + 0x185Cu, word(rt, source));
        u32 cursor = entries;
        for (u32 remaining = 2u; remaining != 0u; --remaining) {
            put(rt, cursor, 0u);
            put(rt, cursor + 4u, 0u);
            cursor += 8u;
        }
        const u32 half = word(rt, self + 0x1860u) >> 1;
        store8(self + 0x28u, 1u);
        put(rt, self + 0x1874u, 0u);
        put(rt, self + 0x1868u, half);
        put(rt, self + 0x1870u, half);
        const u32 base = word(rt, self + 0x185Cu);
        G[2] = base + word(rt, entries + 4u);
        put(rt, self + 0x186Cu, G[2]);
        put(rt, self + 0x1864u, base);
    }
    G[16] = s0;
    G[17] = s1;
}
// func_08B18264 with other constants:
void func_08B17F30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 source = G[5];
        G[17] = self;
        G[16] = source;
        call_here(rt, ctx, 0x08B26AD4u);
        put(rt, self, 0x08CD9270u);
        G[4] = self + 0x182Cu;
        call_here(rt, ctx, 0x08B28D34u);
        put(rt, self + 0x1858u, 0u);
        const u32 entries = self + 0x1864u;
        put(rt, self + 0x1860u, word(rt, source + 4u));
        put(rt, self + 0x185Cu, word(rt, source));
        u32 cursor = entries;
        for (u32 remaining = 2u; remaining != 0u; --remaining) {
            put(rt, cursor, 0u);
            put(rt, cursor + 4u, 0u);
            cursor += 8u;
        }
        const u32 half = word(rt, self + 0x1860u) >> 1;
        store8(self + 0x28u, 1u);
        put(rt, self + 0x1874u, 0u);
        put(rt, self + 0x1868u, half);
        put(rt, self + 0x1870u, half);
        const u32 base = word(rt, self + 0x185Cu);
        G[2] = base + word(rt, entries + 4u);
        put(rt, self + 0x186Cu, G[2]);
        put(rt, self + 0x1864u, base);
    }
    G[16] = s0;
    G[17] = s1;
}
// Two startup paths selected by `mode` and guarded by `argument` being 0xFFFF: mode 1 clears 0x08D68A0C / 0x08CB5344 and
// logs 0x08D689E4 (0x08C19C20, 0x08B28DCC) before tail-calling 0x08C19CEC with 0x08D689D0 / 0x08CB5354 / 0; mode 0
// does the same through 0x08C19DB8, 0x08B28DC4 and a tail call to 0x08C19C60. Otherwise v0 = 0xFFFF when mode is 1 or 0
// and 1 for any other mode.
void func_08B1A904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 mode = G[4];
        const u32 argument = G[5];
        G[2] = 1u;
        if (mode == 1u) {
            G[5] = 0x08CB5344u;
            G[4] = 0x08D68A0Cu;
            G[2] = 0xFFFFu;
            if (argument != 0xFFFFu) return;
            call_here(rt, ctx, 0x08C19C20u);
            G[4] = 0x08D689E4u;
            call_here(rt, ctx, 0x08B28DCCu);
            G[4] = 0x08D689D0u;
            G[5] = 0x08CB5354u;
            G[6] = 0u;
            target = 0x08C19CECu;
        } else {
            if (mode != 0u) return;
            G[2] = 0xFFFFu;
            G[4] = 0x08D689D0u;
            if (argument != 0xFFFFu) return;
            call_here(rt, ctx, 0x08C19DB8u);
            G[4] = 0x08D689E4u;
            call_here(rt, ctx, 0x08B28DC4u);
            G[4] = 0x08D68A0Cu;
            target = 0x08C19C60u;
        }
    }
    jump(ctx, target);
}
// Advances a five-slot ring cursor: the cursor (+0) moves into +0xC, the number it displaced (+0xC) into +0x10, then the
// cursor steps on and keeps stepping while it names one of the three remembered slots (+4, +8, the old +0xC). The bit of
// the slot it stops on is cleared in the +0x14 mask; v0 = the complement mask the original leaves behind.
void func_08B1BB44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 cursor = word(rt, self);
    const u32 remembered = word(rt, self + 0xCu);
    const u32 skip_a = word(rt, self + 4u);
    const u32 skip_b = word(rt, self + 8u);
    // The compiler's signed division by 5: `mult` by 0x66666667, `mfhi`, `sra 1`, minus the sign.
    const auto divided_by_five = [](u32 value) {
        const s32 signed_value = static_cast<s32>(value);
        const std::int64_t product = static_cast<std::int64_t>(signed_value) * 0x66666667LL;
        const s32 high = static_cast<s32>(static_cast<std::uint64_t>(product) >> 32);
        return static_cast<u32>((high >> 1) - (signed_value >> 31));
    };
    put(rt, self + 0xCu, cursor);
    put(rt, self + 0x10u, remembered);
    u32 index = (cursor + 1u) - 5u * divided_by_five(cursor + 1u);
    put(rt, self, index);
    for (;;) {
        const u32 next = index + 1u;
        if (skip_a != index && skip_b != index && remembered != index) break;
        index = next - 5u * divided_by_five(next);
        put(rt, self, index);
    }
    G[2] = ~(1u << (index & 31u));
    put(rt, self + 0x14u, word(rt, self + 0x14u) & G[2]);
}
// Under self+4's lock, checks the entry (a2 unsigned count, a3 signed bound) against the bounds a container keeps at
// self+0x38 (+0x44 signed, +0x40 unsigned): when the signed bound is below a3, or equals it and the unsigned count is
// below a2, asks 0x08B23FA0 (a0 = a1) and returns 1 for a non-zero answer. 0 otherwise; the lock is released first.
void func_08B23DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    const u32 s4 = G[20];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const u32 argument = G[5];
        const u32 count = G[6];
        const u32 bound = G[7];
        const u32 lock = self + 4u;
        G[20] = lock;
        G[18] = self;
        G[19] = argument;
        G[17] = bound;
        G[16] = count;
        G[4] = lock;
        call_here(rt, ctx, 0x08B344E0u);
        u32 result = 0u;
        G[5] = word(rt, self + 0x38u);  // a1 of 0x08B23FA0 below
        if (G[5] != 0u) {
            const u32 limit = word(rt, self + 0x44u);
            if (static_cast<s32>(limit) < static_cast<s32>(bound) || (limit == bound && word(rt, self + 0x40u) < count)) {
                G[4] = argument;
                call_here(rt, ctx, 0x08B23FA0u);
                result = G[2] != 0u ? 1u : 0u;
            }
        }
        G[4] = lock;
        call_here(rt, ctx, 0x08B3457Cu);
        G[2] = result;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
    G[20] = s4;
}
// Zeroes the `+0x14 + +0x18` bytes at `buffer` (the count re-read each round, as the original does), then walks the list at
// self+0x10 marking, with 1, the byte at `buffer` plus each node's virtual +0x10 answer (virtual called with a0 = self,
// a1 = node). v0 ends as the terminating link (0).
// Object a0 with a byte buffer a1: zeroes the bytes it covers (count +0x14 + +0x18), then calls the record's method 0x10
// for each node of the list at +0x10 (node-link walk) and sets the byte at the returned index to 1.
void func_08B2B828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = ctx.gpr[5];
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = word(rt, self + 0x18u) + word(rt, self + 0x14u);
    if (ctx.gpr[2] != 0u) {
        u32 k = 0u;
        do {
            store8(buffer + k, 0u);
            k += 1u;
            ctx.gpr[2] = word(rt, self + 0x14u) + word(rt, self + 0x18u);
        } while (k < ctx.gpr[2]);
        ctx.gpr[2] = buffer + k;
    }
    u32 node = word(rt, self + 0x10u);
    while (node != 0u) {
        const u32 method = word(rt, word(rt, self) + 0x10u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = node;
        call_here(rt, ctx, method);
        store8(ctx.gpr[2] + buffer, 1u);
        ctx.gpr[2] = word(rt, node);
        node = ctx.gpr[2];
    }
}
// Looks the element `key` belongs to up in the table at self: the count at +0x24 bounds the scan of the presence bytes at
// +0x20, the first set one selects the bucket at self + 4*index, whose chain nodes keep the element at +0 and the next node
// at +8; the element matches when its +8 word is `key`. v0 = the element, or 0 when the table or the chain has none.
void func_08B3F210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 key = G[5];
    const u32 count = word(rt, self + 0x24u);
    if (count == 0u) {
        G[2] = 0u;
        return;
    }
    u32 index = 0u;
    if (load8(self + 0x20u) == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                G[2] = 0u;
                return;
            }
            if (load8(self + 0x20u + index) != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            G[2] = 0u;
            return;
        }
    }
    u32 node = word(rt, self + (index << 2));
    while (node != 0u) {
        const u32 element = word(rt, node);
        if (word(rt, element + 8u) == key) {
            G[2] = element;
            return;
        }
        node = word(rt, node + 8u);
    }
    G[2] = 0u;
}
// Same bucket scan as the lookup beside it (count at +0x24, presence bytes at +0x20, bucket at self + 4*index, chain nodes
// with the element at +0 and the next node at +8), but the first element whose +4 byte is set is returned, whatever a1
// holds. v0 = that element, or 0.
void func_08B3F2B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 count = word(rt, self + 0x24u);
    if (count == 0u) {
        G[2] = 0u;
        return;
    }
    u32 index = 0u;
    if (load8(self + 0x20u) == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                G[2] = 0u;
                return;
            }
            if (load8(self + 0x20u + index) != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            G[2] = 0u;
            return;
        }
    }
    u32 node = word(rt, self + (index << 2));
    while (node != 0u) {
        const u32 element = word(rt, node);
        if (load8(element + 4u) != 0u) {
            G[2] = element;
            return;
        }
        node = word(rt, node + 8u);
    }
    G[2] = 0u;
}
// Gives the greatest 16-bit id (plus one) held by the elements of the first occupied bucket of the table at self: state at
// +0x28 must not be 4, the count at +0x24 bounds the scan of the presence bytes at +0x20, the bucket at self + 4*index
// starts a chain of nodes (element at +0, next at +8) and each element's +0 halfword is its id (unsigned, as `lhu`).
// v0 = the id plus one, or -1 when the state, the table or the bucket gives nothing.
void func_08B3F3D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    if (word(rt, self + 0x28u) == 4u) {
        G[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 count = word(rt, self + 0x24u);
    if (count == 0u) {
        G[2] = 0xFFFFFFFFu;
        return;
    }
    u32 index = 0u;
    if (load8(self + 0x20u) == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                G[2] = 0xFFFFFFFFu;
                return;
            }
            if (load8(self + 0x20u + index) != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            G[2] = 0xFFFFFFFFu;
            return;
        }
    }
    u32 node = word(rt, self + (index << 2));
    s32 greatest = -1;
    while (node != 0u) {
        const u32 element = word(rt, node);
        node = word(rt, node + 8u);
        const s32 id = static_cast<s32>(load16(element));
        if (id > greatest) greatest = id;
    }
    G[2] = greatest >= 0 ? static_cast<u32>(greatest + 1) : 0xFFFFFFFFu;
}
// Resolves a4/a5 through the two globals at 0x08CB6910 and 0x08CB6914: 0x08B71B30(a0, a1, low, high) answers a code that
// is negative for the failure path, where 0x08B71DC8(self, a1) is returned as it is; otherwise 0x08B712B0's offset pair is
// handed to 0x08B71DC8 and the address returned is its result plus 0x80000000.
void func_08B6F110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const u32 argument = G[5];
        const u32 low = word(rt, 0x08CB6910u);
        const u32 high = word(rt, 0x08CB6914u);
        G[17] = high;
        G[16] = low;
        G[19] = argument;
        G[18] = self;
        G[6] = low;
        G[7] = high;
        call_here(rt, ctx, 0x08B71B30u);
        G[6] = low;
        G[7] = high;
        G[4] = self;
        G[5] = argument;
        if (static_cast<s32>(G[2]) < 0) {
            call_here(rt, ctx, 0x08B71DC8u);
        } else {
            call_here(rt, ctx, 0x08B712B0u);
            G[4] = G[2];
            G[5] = G[3];
            call_here(rt, ctx, 0x08B71DC8u);
            G[2] += 0x80000000u;
        }
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
// Compares two keys a1 and a2 under the sequence this object carries at +0x10 (its field at bits 3..10): 0x08B75EDC maps
// that field, 0x08B75DA0 writes each key's +8 word into the frame (sp+0 for a1, sp+4 for a2), and the two words decide:
// 1 when the second is below the first, 0 when the first is below the second, -1 when they are equal.
// Compares the two keys (words at frame slots) of the sub-blocks of a0 and a2: 08B75EDC gives the key of a0, 08B75DA0
// writes each side's value; returns 1 when the first is smaller, -1 when larger, 0 when equal.
void func_08B760A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 span = ctx.gpr[5];
    const u32 record_b = ctx.gpr[6];
    const u32 self = ctx.gpr[4];
    ctx.gpr[5] = self;
    ctx.gpr[4] = (word(rt, self + 0x10u) >> 3) & 0xFFu;
    call_here(rt, ctx, 0x08B75EDCu);
    const u32 key = ctx.gpr[2];
    ctx.gpr[4] = (word(rt, self + 0x10u) >> 3) & 0xFFu;
    ctx.gpr[5] = key;
    ctx.gpr[6] = span + 8u;
    ctx.gpr[7] = frame.at(0u);
    call_here(rt, ctx, 0x08B75DA0u);
    ctx.gpr[4] = (word(rt, self + 0x10u) >> 3) & 0xFFu;
    ctx.gpr[5] = key;
    ctx.gpr[6] = record_b + 8u;
    ctx.gpr[7] = frame.at(4u);
    call_here(rt, ctx, 0x08B75DA0u);
    const u32 b = word(rt, frame.at(0u));
    const u32 a = word(rt, frame.at(4u));
    if (a < b) {
        ctx.gpr[2] = 1u;
    } else if (b < a) {
        ctx.gpr[2] = 0xFFFFFFFFu;
    } else {
        ctx.gpr[2] = 0u;
    }
}
// The range a0..a1-1 stepped by 4 with the two words of a2: the callable at a2+0 and a2+4, whose bit 0 selects the indirect
// form (the word at a0 + (a2+4 >> 1) read as an offset into the offset table and added to the callable, then called) or the
// callable itself. v0 = the callable and v1 = the second word, as the original returns them.
void func_08BBB790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[22] = G[5]; G[16] = G[4]; G[17] = word(rt, G[6]); G[23] = word(rt, G[6] + 4u); if (G[4] != G[5]) { G[19] = G[23] & 1u; G[18] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[23]) >> 1); G[3] = G[4]; do { G[4] = G[3] + G[18]; G[2] = G[17]; if (G[19] != 0u) { G[2] = word(rt, G[4]); G[2] += G[17]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[3] = G[16] + 4u; G[16] = G[3]; } while (G[22] != G[3]); } G[2] = G[17]; G[3] = G[23]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[22] = s6; G[23] = s7; }
// Destroys a holder: its vtable becomes 0x08CC5270, and when +4 holds an object, that object is moved into a temporary (frame+4)
// through 08B93CD8 and 08BC1CB4. The temporary's object is then released through 08B60804 (unless its vtable is 0x08D75298),
// and 08B93554 runs when 08B60804 returns <= 0. The vtable ends as 0x08CC5288.
void func_08BC1F40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(4u);
    const u32 held = word(rt, self + 4u);
    put(rt, self, 0x08CC5270u);
    if (held != 0u) {
        ctx.gpr[4] = temp;
        ctx.gpr[5] = word(rt, self + 8u);
        ctx.gpr[6] = frame.at(1u);
        call_here(rt, ctx, 0x08B93CD8u);
        ctx.gpr[4] = held;
        ctx.gpr[5] = temp;
        call_here(rt, ctx, 0x08BC1CB4u);
        const u32 object = word(rt, temp);
        ctx.gpr[3] = object;
        const u32 inner = object - 0xCu;
        if (inner != 0x08D75298u) {
            ctx.gpr[4] = object - 4u;
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            ctx.gpr[4] = inner;
            ctx.gpr[5] = frame.at(0u);
            if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B93554u);
        }
    }
    ctx.gpr[2] = 0x08CC5288u;
    put(rt, self, ctx.gpr[2]);
}
// Walks the circular list whose sentinel is a0. For each node: 08C2AA40 runs on [+0xC] (with [+0x10] as second argument);
// then 08A5BC54 frees [+0xC] with size ([+0x14] - [+0xC], rounded down to a multiple of 4) when [+0xC] is non-zero;
// 08A69D68 runs on node+8; and 08A5BC54 frees the node (0x18 bytes). The loop ends when the next node is the sentinel.
void func_08C2B458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = word(rt, G[4]); G[19] = G[4]; if (G[17] != G[4]) { G[16] = G[17] + 0xCu; do { G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[17] + 0xCu); G[6] = frame.at(0u); G[18] = word(rt, G[17]); call_here(rt, ctx, 0x08C2AA40u); G[5] = word(rt, G[16] + 8u); G[2] = word(rt, G[17] + 0xCu); G[6] = 4u; G[16] = G[17] + 8u; G[5] -= G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 2); G[4] = G[2]; G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; call_here(rt, ctx, 0x08A69D68u); G[4] = G[17]; G[5] = 0x18u; G[6] = 4u; G[17] = G[18]; call_here(rt, ctx, 0x08A5BC54u); G[16] = G[17] + 0xCu; } while (G[18] != G[19]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Keyed release through the slot at a2. 08C31AD8 prepares frame+4 from a1, and the 16-bit key at frame+0 is read after it.
// Empty slot: 08C31490 fills frame+8 with the key, the slot takes it (08A5BAD8 unless the slot is that temporary), and frame+8
// is released (08A5B9EC). Full slot: 08C31490 fills frame+4 and the object's virtual +0xF4 runs on (object, frame+4); frame+4 is released.
void func_08C323EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[5] = frame.at(0u); G[16] = G[6]; G[19] = frame.at(8u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31AD8u); G[17] = word(rt, G[16]); G[4] = G[18]; if (G[17] == 0u) { G[5] = load16(frame.at(0u)); G[4] = G[19]; call_here(rt, ctx, 0x08C31490u); G[4] = G[16]; if (G[16] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[5] = load16(frame.at(0u)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C31490u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Same as 08C323EC for a signed 16-bit key (lh): prepared by 08C31B5C, filled by 08C31550.
void func_08C3267C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[5] = frame.at(0u); G[16] = G[6]; G[19] = frame.at(8u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31B5Cu); G[17] = word(rt, G[16]); G[4] = G[18]; if (G[17] == 0u) { G[5] = sext(load16(frame.at(0u)), 16); G[4] = G[19]; call_here(rt, ctx, 0x08C31550u); G[4] = G[16]; if (G[16] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[5] = sext(load16(frame.at(0u)), 16); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C31550u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Same as 08C323EC for a signed 8-bit key (lb): prepared by 08C31C64, filled by 08C31598.
void func_08C32724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[5] = frame.at(0u); G[16] = G[6]; G[19] = frame.at(8u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31C64u); G[17] = word(rt, G[16]); G[4] = G[18]; if (G[17] == 0u) { G[5] = sext(load8(frame.at(0u)), 8); G[4] = G[19]; call_here(rt, ctx, 0x08C31598u); G[4] = G[16]; if (G[16] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[5] = sext(load8(frame.at(0u)), 8); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C31598u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Calls 08A950D0 into a temporary at sp (its +0x14 field is then read), then the virtual at +0x110 of the object at [a1+4]
// with (object, that field, [a0+8]). A null object first goes through 08A5BB7C with 0x08CB30B0. The temporary is released
// through 08A5B9EC, and a2 (unless it is the temporary) through 08A5BAD8 first.
void func_08C328B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[6]; G[7] = 0x10u; G[17] = G[4]; G[16] = G[5]; G[5] = 0u; G[6] = word(rt, G[4] + 8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A950D0u); G[2] = word(rt, frame.at(0u)); G[16] = word(rt, G[16] + 4u); G[4] = 0x08CB30B0u; G[18] = word(rt, G[17] + 8u); G[17] = word(rt, G[2] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = G[17]; G[2] = word(rt, G[3] + 0x110u); G[6] = G[18]; call_here(rt, ctx, G[2]); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// a3 = 08C5250C(f[+4]), then 08B499B8 on it. A zero result sets a1 = 0 and a2 = 08B4A430(f[+0x18], f[+0x20]); otherwise
// a1 = 08B4A430(-f[+0x1C], f[+0x10]) and a2 = 08B4A430(-f[+8], f[+0]). The record is at a0.
void func_08C52670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 record = ctx.gpr[4];
    const u32 first_out = ctx.gpr[5];
    const u32 second_out = ctx.gpr[6];
    const u32 magnitude_out = ctx.gpr[7];
    ctx.fpr[12] = float_at(rt, record + 4u);
    call_here(rt, ctx, 0x08C5250Cu);
    ctx.fpr[12] = ctx.fpr[0];
    put_float(rt, magnitude_out, ctx.fpr[0]);
    call_here(rt, ctx, 0x08B499B8u);
    ctx.fpr[1] = 0.0f;
    if (ctx.fpr[0] == ctx.fpr[1]) {
        put_float(rt, first_out, ctx.fpr[1]);
        ctx.fpr[13] = float_at(rt, record + 0x20u);
        ctx.fpr[12] = float_at(rt, record + 0x18u);
        call_here(rt, ctx, 0x08B4A430u);
        put_float(rt, second_out, ctx.fpr[0]);
    } else {
        ctx.fpr[12] = float_at(rt, record + 0x1Cu);
        ctx.fpr[13] = float_at(rt, record + 0x10u);
        ctx.fpr[12] = -ctx.fpr[12];
        call_here(rt, ctx, 0x08B4A430u);
        put_float(rt, first_out, ctx.fpr[0]);
        ctx.fpr[12] = float_at(rt, record + 8u);
        ctx.fpr[13] = float_at(rt, record);
        ctx.fpr[12] = -ctx.fpr[12];
        call_here(rt, ctx, 0x08B4A430u);
        put_float(rt, second_out, ctx.fpr[0]);
    }
}
// a2 = 08C5250C(-f[+8]), then 08B499B8 on it. A zero result sets a1 = 0 and a3 = 08B4A430(-f[+0xC], f[+0x10]); otherwise
// a1 = 08B4A430(f[+0x14], f[+0x20]) and a3 = 08B4A430(f[+0], f[+4]). The record is at a0.
void func_08C52718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 record = ctx.gpr[4];
    const u32 zero_out = ctx.gpr[5];
    const u32 angle_out = ctx.gpr[6];
    const u32 other_out = ctx.gpr[7];
    ctx.fpr[12] = float_at(rt, record + 8u);
    ctx.fpr[12] = -ctx.fpr[12];
    call_here(rt, ctx, 0x08C5250Cu);
    ctx.fpr[12] = ctx.fpr[0];
    put_float(rt, angle_out, ctx.fpr[0]);
    call_here(rt, ctx, 0x08B499B8u);
    ctx.fpr[1] = 0.0f;
    if (ctx.fpr[0] == ctx.fpr[1]) {
        put_float(rt, zero_out, ctx.fpr[1]);
        ctx.fpr[12] = float_at(rt, record + 0xCu);
        ctx.fpr[13] = float_at(rt, record + 0x10u);
        ctx.fpr[12] = -ctx.fpr[12];
        call_here(rt, ctx, 0x08B4A430u);
        put_float(rt, other_out, ctx.fpr[0]);
    } else {
        ctx.fpr[12] = float_at(rt, record + 0x14u);
        ctx.fpr[13] = float_at(rt, record + 0x20u);
        call_here(rt, ctx, 0x08B4A430u);
        put_float(rt, zero_out, ctx.fpr[0]);
        ctx.fpr[13] = float_at(rt, record);
        ctx.fpr[12] = float_at(rt, record + 4u);
        call_here(rt, ctx, 0x08B4A430u);
        put_float(rt, other_out, ctx.fpr[0]);
    }
}
// Constructor of the object at a0: its sub-object at +0xC is set up through 08B65660, the two base objects found through the
// offset tables at 0x08CDB0E0 and 0x08CDB10C hold 0x08CDB120 and 0x08CDB134 as vtables, and the fields after them are zeroed.
void func_08C550E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 base = self + 0xCu;
    ctx.gpr[4] = base;
    call_here(rt, ctx, 0x08B65660u);
    const u32 table = 0x08CDB0E0u;
    store8(base + 0x74u, 0u);
    const u32 offset_a = word(rt, word(rt, table + 4u) - 0xCu);
    put(rt, self + 4u, 0u);
    const u32 object_a = self + offset_a;
    const u32 offset_b = word(rt, word(rt, table + 0xCu) - 0xCu);
    const u32 object_b = self + offset_b;
    put(rt, object_a, word(rt, table + 8u));
    put(rt, object_b + 8u, word(rt, table + 0x10u));
    put(rt, self + 8u, 0x08CDB120u);
    put(rt, base + 0x84u, 0u);
    ctx.gpr[2] = 0x08CDB10Cu;
    put(rt, self, ctx.gpr[2]);
    ctx.gpr[3] = 0x08CDB134u;
    put(rt, self + 0xCu, ctx.gpr[3]);
    put(rt, base + 0x70u, 0u);
    store8(base + 0x75u, 0u);
    put(rt, base + 0x78u, 0u);
    put(rt, base + 0x7Cu, 0u);
    put(rt, base + 0x80u, 0u);
}
// Calls 08C55FDC(&frame byte, a0). The flag is missing when the byte is 0 and a1 is 0, or when the byte is set and a1 is 0;
// otherwise 08B6065C runs on the sub-object at self + [vtable - 0xC] (+0x78 as its first argument) and the flag is missing when it
// returns 0. A missing flag sets bit 2 (|= 4) of the field at +0x14 of the same sub-object through 08C54CFC. Returns a0.
// Object a0, other a1: 08C55FDC fills a flag byte. Fail = (flag clear ? a1 == 0 : a1 == 0 or 08B6065C on a0's member
// +0x78 returns 0). On failure, 08C54CFC runs on the sub-object with its +0x14 | 4. Returns a0.
void func_08C575B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[6] = 0u; G[4] = frame.at(0u); G[16] = G[5]; G[5] = G[17]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); bool fail; if (G[2] == 0u) fail = G[16] == 0u; else if (G[16] == 0u) fail = true; else { G[3] = word(rt, G[17]); G[5] = G[16]; G[2] = word(rt, G[3] - 0xCu); G[2] = G[17] + G[2]; G[4] = word(rt, G[2] + 0x78u); call_here(rt, ctx, 0x08B6065Cu); fail = G[2] == 0u; } if (fail) { G[2] = word(rt, G[17]); G[4] = word(rt, G[2] - 0xCu); G[4] += G[17]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 4u; call_here(rt, ctx, 0x08C54CFCu); } G[2] = G[17]; } G[16] = s0; G[17] = s1; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_207
} // namespace gt::game

#define HOT207(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_207::name, gt::ReturnKind::kind)
HOT207(0x0883BAA0u, func_0883BAA0, Word);
HOT207(0x08A26340u, func_08A26340, Word);
// HOT207(0x088B276Cu, func_088B276C, Word);  // no comparable synthetic case yet
HOT207(0x08BAD614u, func_08BAD614, Word);
// HOT207(0x08C5A7B0u, func_08C5A7B0, Word);  // no comparable synthetic case yet
HOT207(0x08A281F4u, func_08A281F4, Word);
HOT207(0x08A2829Cu, func_08A2829C, Word);
HOT207(0x08A28344u, func_08A28344, Word);
HOT207(0x08A283ECu, func_08A283EC, Word);
HOT207(0x08A28494u, func_08A28494, Word);
HOT207(0x08A2853Cu, func_08A2853C, Word);
HOT207(0x08A285E4u, func_08A285E4, Word);
HOT207(0x08A28734u, func_08A28734, Word);
HOT207(0x08A287DCu, func_08A287DC, Word);
HOT207(0x08A2899Cu, func_08A2899C, Word);
HOT207(0x08A28A44u, func_08A28A44, Word);
HOT207(0x08A28AECu, func_08A28AEC, Word);
HOT207(0x08A28B94u, func_08A28B94, Word);
HOT207(0x08A28C3Cu, func_08A28C3C, Word);
HOT207(0x08A28EC0u, func_08A28EC0, Word);
HOT207(0x08A28F68u, func_08A28F68, Word);
HOT207(0x08A29010u, func_08A29010, Word);
HOT207(0x08BB0360u, func_08BB0360, Word);
HOT207(0x08BB04B4u, func_08BB04B4, Word);
HOT207(0x08BC0554u, func_08BC0554, Word);
HOT207(0x08BC06A8u, func_08BC06A8, Word);
HOT207(0x08BC7138u, func_08BC7138, Word);
HOT207(0x08BC77F4u, func_08BC77F4, Word);
HOT207(0x08A27808u, func_08A27808, Word);
HOT207(0x08A3119Cu, func_08A3119C, Word);
HOT207(0x08A6B640u, func_08A6B640, Word);
HOT207(0x08A89E08u, func_08A89E08, Word);
// HOT207(0x088B4E94u, func_088B4E94, Word);  // no comparable synthetic case yet
// HOT207(0x088C3548u, func_088C3548, Word);  // no comparable synthetic case yet
// HOT207(0x088C4868u, func_088C4868, Word);  // no comparable synthetic case yet
// HOT207(0x08C5A86Cu, func_08C5A86C, Word);  // no comparable synthetic case yet
// HOT207(0x08C5E120u, func_08C5E120, Word);  // no comparable synthetic case yet
// HOT207(0x08C5E1DCu, func_08C5E1DC, Word);  // no comparable synthetic case yet
// HOT207(0x08A3FAD8u, func_08A3FAD8, Word);  // no comparable synthetic case yet
HOT207(0x08B92DB0u, func_08B92DB0, Word);
HOT207(0x08BE9B60u, func_08BE9B60, Word);
// HOT207(0x08C32494u, func_08C32494, Word);  // no comparable synthetic case yet
HOT207(0x08C700E8u, func_08C700E8, Word);
HOT207(0x08C301B0u, func_08C301B0, Word);
HOT207(0x08C345A8u, func_08C345A8, Word);
// HOT207(0x08A3FCB0u, func_08A3FCB0, Word);  // no comparable synthetic case yet
// HOT207(0x08C327CCu, func_08C327CC, Word);  // no comparable synthetic case yet
HOT207(0x08C70190u, func_08C70190, Word);
HOT207(0x08C3ED78u, func_08C3ED78, Word);
HOT207(0x0880AD64u, func_0880AD64, Word);
HOT207(0x0880C134u, func_0880C134, Word);
HOT207(0x08818168u, func_08818168, Word);
HOT207(0x0882BC68u, func_0882BC68, Word);
HOT207(0x0882BD10u, func_0882BD10, Word);
HOT207(0x0882BDB8u, func_0882BDB8, Word);
// HOT207(0x0885765Cu, func_0885765C, Word);  // no comparable synthetic case yet
HOT207(0x088788A4u, func_088788A4, Word);
// HOT207(0x08878A18u, func_08878A18, Word);  // no comparable synthetic case yet
// HOT207(0x08878AC0u, func_08878AC0, Word);  // no comparable synthetic case yet
HOT207(0x08884BD8u, func_08884BD8, Word);
HOT207(0x08884EF8u, func_08884EF8, Word);
HOT207(0x08891D60u, func_08891D60, Word);
// HOT207(0x08896BE0u, func_08896BE0, Word);  // no comparable synthetic case yet
HOT207(0x088A5C18u, func_088A5C18, Word);
HOT207(0x088B260Cu, func_088B260C, Word);
HOT207(0x088CBBC8u, func_088CBBC8, Word);
// HOT207(0x088DE348u, func_088DE348, Word);  // no comparable synthetic case yet
HOT207(0x088F3564u, func_088F3564, Word);
HOT207(0x088FE470u, func_088FE470, Word);
HOT207(0x08900F94u, func_08900F94, Word);
// HOT207(0x08958D50u, func_08958D50, Word);  // no comparable synthetic case yet
HOT207(0x0898D484u, func_0898D484, Word);
HOT207(0x089A41A8u, func_089A41A8, Word);
HOT207(0x089AC200u, func_089AC200, Word);
HOT207(0x089BD844u, func_089BD844, Word);
HOT207(0x089BFA78u, func_089BFA78, Word);
HOT207(0x089F9ED4u, func_089F9ED4, Word);
HOT207(0x08A24D04u, func_08A24D04, Word);
HOT207(0x08A38B2Cu, func_08A38B2C, Word);
HOT207(0x08A41824u, func_08A41824, Word);
HOT207(0x08A4E58Cu, func_08A4E58C, Word);
HOT207(0x08A5058Cu, func_08A5058C, Word);
// HOT207(0x08A99728u, func_08A99728, Word);  // no comparable synthetic case yet
HOT207(0x08AB930Cu, func_08AB930C, Word);
HOT207(0x08AC2730u, func_08AC2730, Word);
// HOT207(0x08ACBC78u, func_08ACBC78, Word);  // no comparable synthetic case yet
HOT207(0x08ADDD88u, func_08ADDD88, Word);
// HOT207(0x08B0E4B8u, func_08B0E4B8, Float);  // no comparable synthetic case yet
HOT207(0x08B12CA8u, func_08B12CA8, Word);
HOT207(0x08B18264u, func_08B18264, Word);
HOT207(0x08B17F30u, func_08B17F30, Word);
HOT207(0x08B1A904u, func_08B1A904, Word);
HOT207(0x08B1BB44u, func_08B1BB44, Word);
HOT207(0x08B23DA8u, func_08B23DA8, Word);
HOT207(0x08B2B828u, func_08B2B828, Word);
HOT207(0x08B3F210u, func_08B3F210, Word);
HOT207(0x08B3F2B8u, func_08B3F2B8, Word);
HOT207(0x08B3F3D0u, func_08B3F3D0, Word);
HOT207(0x08B6F110u, func_08B6F110, Word);
HOT207(0x08B760A8u, func_08B760A8, Word);
// HOT207(0x08BBB790u, func_08BBB790, DoubleWord);  // no comparable synthetic case yet
HOT207(0x08BC1F40u, func_08BC1F40, Word);
// HOT207(0x08C2B458u, func_08C2B458, Word);  // no comparable synthetic case yet
// HOT207(0x08C323ECu, func_08C323EC, Word);  // no comparable synthetic case yet
// HOT207(0x08C3267Cu, func_08C3267C, Word);  // no comparable synthetic case yet
// HOT207(0x08C32724u, func_08C32724, Word);  // no comparable synthetic case yet
// HOT207(0x08C328B4u, func_08C328B4, Word);  // no comparable synthetic case yet
HOT207(0x08C52670u, func_08C52670, Word);
HOT207(0x08C52718u, func_08C52718, Word);
HOT207(0x08C550E4u, func_08C550E4, Word);
HOT207(0x08C575B8u, func_08C575B8, Word);
