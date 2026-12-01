// Hot batch 209: forty-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_209 {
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
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// Drops one reference of the counted string representation whose characters start at `data` (representation = data - 0xC):
// nothing for the shared empty one (0x08D74FD0); else 0x08B60804 decrements the count at data - 4 and, at zero or below, 0x08B8542C
// frees the representation (`frame_slot` is its second argument). v0 is `data` / the empty representation's address as the original leaves it.
void release_string_data(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 data, u32 frame_slot) {
    const u32 representation = data - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (representation != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_args(rt, ctx, 0x08B8542Cu, {representation, frame_slot});
    }
}
// `convert` (a0 = `first_argument`) answers an integer that is turned into a temporary string at frame + 4 (0x08B85EB8 with the
// scratch byte at frame + 1), copied into the one at frame + 8 (0x08A6D2D4), assigned to a0 unless a0 is that one (0x08A5BAD8), and
// both temporaries are released (0x08A5B9EC, then release_string_data).
void convert_and_assign_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 convert, u32 first_argument) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(8u);
    const u32 text = frame.at(4u);
    const u32 integer = call_args(rt, ctx, convert, {first_argument});
    call_args(rt, ctx, 0x08B85EB8u, {text, integer, frame.at(1u)});
    call_args(rt, ctx, 0x08A6D2D4u, {temp, text});
    ctx.gpr[4] = destination;
    if (destination != temp) call_args(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temp)});
    call_args(rt, ctx, 0x08A5B9ECu, {temp});
    release_string_data(rt, ctx, word(rt, text), frame.at(0u));
}
// Fourteen wrappers: a function-local static pair, built on first use. Under the guard byte at `guard` (0x08B6441C takes it,
// 0x08B64494 releases it) the object at `object` gets its two vtables (`inner` at +8, `outer` at +0) and zeros at the member offsets.
// Returns the object's address.
u32 static_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 guard, u32 object, u32 inner, u32 outer) {
    GuestFrame frame(ctx, 0x10u);
    const u32 flag = sext(rt.memory().load8(guard), 8u);
    if (flag == 0u) {
        const u32 acquired = call_args(rt, ctx, 0x08B6441Cu, {guard, flag});
        if (acquired != 0u) {
            const u32 first_list = object + 0xCu;
            const u32 second_list = object + 0x1Cu;
            put(rt, object + 8u, inner);
            put(rt, object + 4u, 0u);
            put(rt, first_list, 0u);
            put(rt, first_list + 8u, 0u);
            put(rt, second_list + 8u, 0u);
            put(rt, first_list + 4u, 0u);
            put(rt, second_list + 4u, 0u);
            put(rt, second_list, 0u);
            put(rt, object + 0x2Cu, 0u);
            put(rt, object, outer);
            put(rt, object + 0x30u, 0u);
            call_args(rt, ctx, 0x08B64494u, {guard, first_list});
        }
    }
    ctx.gpr[2] = object;
    return object;
}
// Frees the nodes of a singly linked chain from `node` (next at +8, a child chain at +0xC destroyed first by the function itself at
// 0x08B87AB0 with a0 = `context`, a counted string at +0x14 whose characters are at +0x10, a 0x18-byte block released by 0x08A5BC54).
void destroy_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 context = ctx.gpr[4];
    u32 node = ctx.gpr[5];
    if (node != 0u) {
        do {
            call_args(rt, ctx, 0x08B87AB0u, {context, word(rt, node + 0xCu)});
            const u32 next = word(rt, node + 8u);
            call_args(rt, ctx, 0x08A5B9ECu, {node + 0x14u});
            release_string_data(rt, ctx, word(rt, node + 0x10u), frame.at(0u));
            call_args(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
            node = next;
        } while (node != 0u);
    }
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

void func_0883A244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBDAB8u; put(rt, G[17], G[2]); G[4] = 0x20u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08931B74u); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D75170u), 8); G[16] = 0x08D75170u; G[18] = 0x08D75178u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D75178u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D75178u; G[2] = 0x08CBEBA8u; put(rt, 0x08D75178u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A261E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B48DCCu, 0x08D6950Cu);
}
void func_08B87AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_chain(rt, ctx);
}
void func_08B8E6C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[4]; G[18] = G[6]; if (G[5] == G[6]) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[2] += G[20]; } else { G[16] = word(rt, G[5] + 4u); G[2] = 0u; if (G[16] != 0u) { G[2] = word(rt, G[16]); G[17] = word(rt, G[5] + 8u); if (G[2] != 0u) { G[7] = word(rt, G[17]); for (;;) { G[5] = G[2]; G[4] = G[19]; G[7] += G[20]; G[6] = G[18]; call_here(rt, ctx, 0x08B8E6C0u); G[16] += 4u; G[17] += 4u; if (G[2] != 0u) break; G[2] = word(rt, G[16]); if (G[2] == 0u) break; G[7] = word(rt, G[17]); } } else G[2] = 0u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B9D090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D754B8u, 0x08D75928u, 0x08C89848u, 0x08CC0DC8u);
}
void func_08B9D2BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D75620u, 0x08D75960u, 0x08C89848u, 0x08CC0D08u);
}
void func_08B9D4E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D754D8u, 0x08D75998u, 0x08C89848u, 0x08CC0BF8u);
}
void func_08B9D714(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D754E0u, 0x08D759D0u, 0x08C89848u, 0x08CC07C8u);
}
void func_08B9D958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D75500u, 0x08D75A08u, 0x08C89848u, 0x08CC05C8u);
}
void func_08B9DB84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D75540u, 0x08D75A40u, 0x08C89848u, 0x08CC02D8u);
}
void func_08B9E47C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D75548u, 0x08D75AE8u, 0x08C89848u, 0x08CC0110u);
}
void func_08B9E6A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D75550u, 0x08D75B20u, 0x08C89848u, 0x08CC0028u);
}
void func_08BB964C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D76028u, 0x08D76090u, 0x08C8A384u, 0x08CC3D58u);
}
void func_08BB9860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D76020u, 0x08D760C8u, 0x08C8A384u, 0x08CC3C98u);
}
void func_08BC50AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D761F0u, 0x08D766D8u, 0x08C8A47Cu, 0x08CC4CD0u);
}
void func_08BC593C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D76208u, 0x08D76750u, 0x08C8A47Cu, 0x08CC4940u);
}
void func_08BC5DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D76260u, 0x08D767ACu, 0x08C8A47Cu, 0x08CC4560u);
}
void func_08BC6018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static_pair(rt, ctx, 0x08D761F8u, 0x08D767E4u, 0x08C8A47Cu, 0x08CC4428u);
}
void func_08843230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBD9A8u; put(rt, G[17], G[2]); G[4] = 0x8u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x0888EC10u); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D75180u), 8); G[16] = 0x08D75180u; G[18] = 0x08D75188u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D75188u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D75188u; G[2] = 0x08CBEBD8u; put(rt, 0x08D75188u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08844238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBD898u; put(rt, G[17], G[2]); G[4] = 0x88u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x088D441Cu); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D75190u), 8); G[16] = 0x08D75190u; G[18] = 0x08D75198u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D75198u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D75198u; G[2] = 0x08CBEC08u; put(rt, 0x08D75198u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08845394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBD788u; put(rt, G[17], G[2]); G[4] = 0x8u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08893F7Cu); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D751A0u), 8); G[16] = 0x08D751A0u; G[18] = 0x08D751A8u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D751A8u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D751A8u; G[2] = 0x08CBEC38u; put(rt, 0x08D751A8u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08846134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBD678u; put(rt, G[17], G[2]); G[4] = 0x8u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08894444u); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D751B0u), 8); G[16] = 0x08D751B0u; G[18] = 0x08D751B8u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D751B8u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D751B8u; G[2] = 0x08CBED68u; put(rt, 0x08D751B8u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08848B00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBD568u; put(rt, G[17], G[2]); G[4] = 0x8u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x088D65DCu); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D751C0u), 8); G[16] = 0x08D751C0u; G[18] = 0x08D751C8u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D751C8u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D751C8u; G[2] = 0x08CBED98u; put(rt, 0x08D751C8u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0884F37C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBD018u; put(rt, G[17], G[2]); G[4] = 0x30u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08897B8Cu); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D751D0u), 8); G[16] = 0x08D751D0u; G[18] = 0x08D751D8u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D751D8u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D751D8u; G[2] = 0x08CBEDC8u; put(rt, 0x08D751D8u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08858C90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBD128u; put(rt, G[17], G[2]); G[4] = 0x430u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x088A4D18u); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D751F0u), 8); G[16] = 0x08D751F0u; G[18] = 0x08D751F8u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D751F8u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D751F8u; G[2] = 0x08CBF308u; put(rt, 0x08D751F8u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08881248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x0887E1E0u); G[2] = 0x08CC12A0u; put(rt, G[17], G[2]); G[4] = 0x40u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x088811F8u); put(rt, G[17] + 0xCu, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D75E18u), 8); G[16] = 0x08D75E18u; G[18] = 0x08D75E20u; G[4] = G[16]; G[17] += 0xCu; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D75E20u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D75E20u; G[2] = 0x08CC1378u; put(rt, 0x08D75E20u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A1BF20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CD0C48u; put(rt, G[17], G[2]); G[4] = 0xCu; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08A1B34Cu); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D77108u), 8); G[16] = 0x08D77108u; G[18] = 0x08D77110u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D77110u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D77110u; G[2] = 0x08CD0D58u; put(rt, 0x08D77110u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A25158(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CD06F8u; put(rt, G[17], G[2]); G[4] = 0x8Cu; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08A24D04u); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D77138u), 8); G[16] = 0x08D77138u; G[18] = 0x08D77140u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D77140u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D77140u; G[2] = 0x08CD0DE8u; put(rt, 0x08D77140u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A2D9E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBE6A0u; put(rt, G[17], G[2]); G[4] = 0x28u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08B09F98u); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D77148u), 8); G[16] = 0x08D77148u; G[18] = 0x08D77150u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D77150u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D77150u; G[2] = 0x08CD1E00u; put(rt, 0x08D77150u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A3E5BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CD13B0u; put(rt, G[17], G[2]); G[4] = 0x1Cu; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08B0B06Cu); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D77170u), 8); G[16] = 0x08D77170u; G[18] = 0x08D77178u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D77178u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D77178u; G[2] = 0x08CD1E80u; put(rt, 0x08D77178u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A26290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B48CFCu, 0x08D6950Cu);
}
void func_08A263E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B48CB8u, 0x08D6950Cu);
}
void func_08A26498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B48C30u, 0x08D6950Cu);
}
void func_08A26548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B48BFCu, 0x08D6950Cu);
}
void func_08B93430(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[4]; G[18] = G[6]; if (G[5] == G[6]) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[2] += G[20]; } else { G[16] = word(rt, G[5] + 4u); G[2] = 0u; if (G[16] != 0u) { G[2] = word(rt, G[16]); G[17] = word(rt, G[5] + 8u); if (G[2] != 0u) { G[7] = word(rt, G[17]); for (;;) { G[5] = G[2]; G[4] = G[19]; G[7] += G[20]; G[6] = G[18]; call_here(rt, ctx, 0x08B8E6C0u); G[16] += 4u; G[17] += 4u; if (G[2] != 0u) break; G[2] = word(rt, G[16]); if (G[2] == 0u) break; G[7] = word(rt, G[17]); } } else G[2] = 0u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B9A4C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[4]; G[18] = G[6]; if (G[5] == G[6]) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[2] += G[20]; } else { G[16] = word(rt, G[5] + 4u); G[2] = 0u; if (G[16] != 0u) { G[2] = word(rt, G[16]); G[17] = word(rt, G[5] + 8u); if (G[2] != 0u) { G[7] = word(rt, G[17]); for (;;) { G[5] = G[2]; G[4] = G[19]; G[7] += G[20]; G[6] = G[18]; call_here(rt, ctx, 0x08B8E6C0u); G[16] += 4u; G[17] += 4u; if (G[2] != 0u) break; G[2] = word(rt, G[16]); if (G[2] == 0u) break; G[7] = word(rt, G[17]); } } else G[2] = 0u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08BA3AD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[4]; G[18] = G[6]; if (G[5] == G[6]) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[2] += G[20]; } else { G[16] = word(rt, G[5] + 4u); G[2] = 0u; if (G[16] != 0u) { G[2] = word(rt, G[16]); G[17] = word(rt, G[5] + 8u); if (G[2] != 0u) { G[7] = word(rt, G[17]); for (;;) { G[5] = G[2]; G[4] = G[19]; G[7] += G[20]; G[6] = G[18]; call_here(rt, ctx, 0x08B8E6C0u); G[16] += 4u; G[17] += 4u; if (G[2] != 0u) break; G[2] = word(rt, G[16]); if (G[2] == 0u) break; G[7] = word(rt, G[17]); } } else G[2] = 0u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08BA4830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[4]; G[18] = G[6]; if (G[5] == G[6]) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[2] += G[20]; } else { G[16] = word(rt, G[5] + 4u); G[2] = 0u; if (G[16] != 0u) { G[2] = word(rt, G[16]); G[17] = word(rt, G[5] + 8u); if (G[2] != 0u) { G[7] = word(rt, G[17]); for (;;) { G[5] = G[2]; G[4] = G[19]; G[7] += G[20]; G[6] = G[18]; call_here(rt, ctx, 0x08B8E6C0u); G[16] += 4u; G[17] += 4u; if (G[2] != 0u) break; G[2] = word(rt, G[16]); if (G[2] == 0u) break; G[7] = word(rt, G[17]); } } else G[2] = 0u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B87B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_chain(rt, ctx);
}
void func_08C01C34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_chain(rt, ctx);
}
void func_08A2F29C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B09974u, word(rt, 0x08CF6648u));
}
void func_08A2F6A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[5] = G[7]; G[18] = G[4]; G[4] = G[19]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A2D338u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CAC7A8u; G[2] = 0x08CF0000u; G[17] = word(rt, 0x08CF6648u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A2D1B8u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B09C78u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A3FB80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08A3F684u); G[4] = G[18]; call_here(rt, ctx, 0x08A3F8E8u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADA84u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADA70u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08B21C64u); G[5] = G[2]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B21858u); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A2F34C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08B09504u, word(rt, 0x08CF6648u));
}
void func_08A2F750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[5] = G[7]; G[18] = G[4]; G[4] = G[19]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A2D338u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CAC7A8u; G[2] = 0x08CF0000u; G[17] = word(rt, 0x08CF6648u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A2D1B8u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B09D50u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A3FD58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08A3F76Cu); G[4] = G[18]; call_here(rt, ctx, 0x08A3F8E8u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADA50u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADA70u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08B21C64u); G[5] = G[2]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B21858u); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0881A5B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBE1F0u; put(rt, G[17], G[2]); G[4] = 0x39E4u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2] + 4u; call_here(rt, ctx, 0x08B89CD4u); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D75118u), 8); G[16] = 0x08D75118u; G[18] = 0x08D75120u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D75120u; G[4] = G[16]; if (G[2] != 0u) { G[18] = 0x08D75120u; G[2] = 0x08CBE310u; put(rt, 0x08D75120u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0885FCA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = 0u; G[16] = G[4]; G[2] = word(rt, G[4]); G[18] = word(rt, G[2] + 0x5ACu); G[4] = G[18]; call_here(rt, ctx, 0x088D6AD0u); G[4] = G[18]; for (;;) { G[17] += 1u; call_here(rt, ctx, 0x088D6B38u); if (G[2] != 0u) { G[2] = 1u; break; } call_here(rt, ctx, 0x08B1A844u); if (G[2] != 0u) { G[2] = 0u; break; } G[2] = word(rt, G[16]); G[4] = word(rt, G[2] + 0x5ACu); G[4] += 4u; call_here(rt, ctx, 0x088D4C9Cu); G[4] = 0x186A0u; if (G[2] != 0u) { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x5ACu); G[5] = load8(G[3] + 0x5BCu); if (G[5] == 0u) { G[2] = 0u; break; } } call_here(rt, ctx, 0x08B2E2B8u); G[2] = 0x1C2u; G[4] = G[18]; if (G[17] == G[2]) { G[2] = 0u; break; } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0886E648(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF770u; G[18] = 3u; G[17] = G[4]; G[16] = 0u; put(rt, G[4], G[2]); G[5] = G[16]; do { G[4] = G[17]; G[16] += 1u; G[6] = 0u; call_here(rt, ctx, 0x0886A8B8u); G[5] = G[16]; } while (G[16] != G[18]); G[5] = 2u; G[4] = G[17]; call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[17]; G[5] = 5u; call_here(rt, ctx, 0x0886AA0Cu); G[16] = G[17] + 0x70u; G[4] = G[17]; G[5] = 6u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = word(rt, G[16] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[17] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[16] + 4u, 0u); put(rt, G[17] + 0x70u, 0u); } G[4] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x0886A858u); }
void func_08871614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; put_float(rt, frame.at(0x14u), ctx.fpr[21]); put_float(rt, frame.at(0x10u), ctx.fpr[20]); G[2] = word(rt, G[4] + 0xCu); ctx.fpr[0] = float_at(rt, G[2] + 0x1Cu); ctx.fpr[12] = float_at(rt, G[2] + 4u); ctx.fpr[1] = float_at(rt, G[2] + 0x40u); ctx.fpr[20] = float_at(rt, G[2] + 0x28u); ctx.fpr[12] = ctx.fpr[12] + ctx.fpr[0]; ctx.fpr[21] = float_at(rt, G[2] + 0x4Cu); ctx.fpr[0] = float_at(rt, G[2] + 0x64u); ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[1]; ctx.fpr[21] = ctx.fpr[21] + ctx.fpr[0]; call_here(rt, ctx, 0x08B70F28u); G[5] = 0x08C9F858u; G[4] = G[16]; G[6] = G[2]; G[7] = G[3]; call_here(rt, ctx, 0x08B96B54u); ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08B70F28u); G[5] = 0x08C9F868u; G[4] = G[16]; G[6] = G[2]; G[7] = G[3]; call_here(rt, ctx, 0x08B96B54u); ctx.fpr[12] = ctx.fpr[21]; call_here(rt, ctx, 0x08B70F28u); G[4] = G[16]; ctx.fpr[21] = float_at(rt, frame.at(0x14u)); ctx.fpr[20] = float_at(rt, frame.at(0x10u)); G[5] = 0x08C9F878u; G[6] = G[2]; G[7] = G[3]; } G[16] = s0; jump(ctx, 0x08B96B54u); }
void func_08878248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(0x10u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[6] = G[16]; G[7] = 3u; G[5] = G[18]; G[4] = G[17]; call_here(rt, ctx, 0x088755E4u); G[2] = word(rt, frame.at(0x18u)); G[2] = static_cast<std::int32_t>(G[2]) < 3 ? 1u : 0u; G[3] = word(rt, frame.at(0x10u)); if (G[2] == 0u) { G[4] = word(rt, G[17]); call_here(rt, ctx, 0x0886AFA8u); G[4] = G[2] + 4u; G[5] = G[18]; call_here(rt, ctx, 0x0887CB18u); G[3] = word(rt, frame.at(0x10u)); } G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088787F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[18] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BFCu); G[4] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BFCu); G[5] = G[2]; G[2] = word(rt, frame.at(0xCu)); G[6] = G[17]; if (static_cast<std::int32_t>(G[2]) > 0) { G[4] = word(rt, G[18]); call_here(rt, ctx, 0x0886CB54u); } G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08879670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[6] = G[2]; G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x088756F0u); G[4] = G[2]; G[5] = 4u; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A9A0u); G[4] = G[2]; ctx.fpr[12] = 0.0f; if (G[2] != 0u) { ctx.fpr[13] = ctx.fpr[12]; ctx.fpr[14] = ctx.fpr[12]; call_here(rt, ctx, 0x0887051Cu); } } G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; }
void func_0887FBE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC11C8u; G[5] = 5u; G[17] = G[4] + 0x74u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC1204u; put(rt, G[4] + 0x70u, G[2]); call_here(rt, ctx, 0x0886AA0Cu); static constexpr std::uint32_t ks[4] = {2u, 4u, 6u, 3u}; for (std::uint32_t k : ks) { G[4] = G[16]; G[5] = k; call_here(rt, ctx, 0x0886AA0Cu); } G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x74u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x74u, 0u); } G[2] = 0x08CC1180u; put(rt, G[16] + 0x70u, G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0886A858u); }
void func_0888CAFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[7] & 0xFFu; G[16] = G[6] & 0xFFu; G[2] = word(rt, G[4] + 4u); G[4] = G[2]; G[17] = word(rt, G[2] + 0x618u); call_here(rt, ctx, 0x088DA788u); G[5] = G[2]; G[2] = 1u; if (G[16] == G[2]) { G[9] = word(rt, G[17] + 0x214u); G[3] = word(rt, G[17] + 0x210u); G[4] = word(rt, G[5] + 0x70u); } else { G[2] = word(rt, G[5] + 0x30u); G[3] = G[2] << 4; G[2] <<= 2; G[3] -= G[2]; G[3] = G[17] + G[3]; G[2] += G[5]; G[9] = word(rt, G[3] + 0x14u); G[4] = word(rt, G[2] + 0x100u); G[3] = word(rt, G[3] + 0x10u); } G[8] = G[4] - G[3]; if (G[18] != 0u) { G[2] = word(rt, G[5] + 0x14u); G[8] = G[3] - G[4]; G[2] -= G[9]; } else { G[2] = word(rt, G[5] + 0x14u); G[2] = G[9] - G[2]; } G[7] = G[2]; G[3] = G[7]; G[2] = G[8]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08891B40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 1u; G[16] = G[4]; G[2] = load8(G[4] + 0x11u); if (G[2] == G[17]) { G[2] = load8(G[4] + 0x10u); G[4] += 0x14u; if (G[2] == 0u) { G[6] = word(rt, G[16] + 4u); G[2] = 0xCCCCCCCDu; { const std::uint64_t p = static_cast<std::uint64_t>(G[6]) * G[2]; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[5] = word(rt, G[16]); G[6] = ctx.hi; G[6] >>= 2; G[3] = G[6] << 1; G[2] = G[3] + 0x7Fu; G[2] &= ~0x7Fu; G[5] += G[2]; G[6] = G[3] + G[6]; put(rt, G[16] + 4u, G[2]); call_here(rt, ctx, 0x08891A74u); store8(G[16] + 0x10u, G[17]); store8(G[16] + 0x11u, 0u); } } else { G[2] = load8(G[16] + 0x10u); G[5] = 0u; G[4] = G[16] + 0x14u; G[6] = 0u; if (G[2] == G[17]) { G[2] = word(rt, G[16] + 4u); G[2] <<= 1; put(rt, G[16] + 4u, G[2]); call_here(rt, ctx, 0x08891A74u); store8(G[16] + 0x11u, 0u); store8(G[16] + 0x10u, 0u); } } } G[16] = s0; G[17] = s1; }
void func_088A1004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0xCu); G[8] = G[4]; if (G[2] != 0u) { put(rt, G[4] + 8u, G[2]); put(rt, G[4] + 0xCu, 0u); } G[2] = word(rt, G[8] + 8u); G[6] = G[2]; if (G[2] == 0u) return; G[7] = G[8] + 0x10u; G[9] = G[2] + 0x30u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[9]); G[2] = word(rt, G[6]); put(rt, G[7], G[2]); G[3] = load8(G[8] + 0x78u); G[9] = G[8] + 0x74u; if (G[3] == 0u) return; G[7] = word(rt, G[8] + 8u); store8(G[8] + 0x78u, 0u); G[6] = G[8] + 0x44u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[9]); G[2] = word(rt, G[6]); put(rt, G[7], G[2]); }
void func_088B3D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[4] = G[5]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08BB15E4u); G[3] = word(rt, G[16] + 4u); if (G[3] != 0u) { G[17] = 0u; G[5] = word(rt, G[16]); for (;;) { G[4] = G[18]; G[5] += G[17]; call_here(rt, ctx, 0x08BB1610u); G[3] = word(rt, G[16] + 4u); G[17] += 1u; G[3] = G[17] < G[3] ? 1u : 0u; if (G[3] == 0u) break; G[5] = word(rt, G[16]); } } G[6] = word(rt, G[16] + 0xCu); G[5] = word(rt, G[16] + 8u); G[4] = G[18]; G[6] += 0x1Fu; G[6] >>= 5; G[6] <<= 2; call_here(rt, ctx, 0x088BA424u); G[4] = G[18]; G[5] = G[16] + 0x12u; call_here(rt, ctx, 0x08BB1610u); G[4] = G[2]; G[5] = G[16] + 0x13u; call_here(rt, ctx, 0x08BB163Cu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088D1034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[18] = G[5]; G[17] = G[6]; G[16] = G[4]; G[2] = load8(G[4] + 0x34u); if (G[2] != 0u) { G[2] = word(rt, G[16] + 0x2Cu); G[6] = 0u; G[4] = G[17]; G[5] = G[2] - 1u; if (G[2] != 0u) { call_here(rt, ctx, 0x088FAE64u); ctx.fpr[12] = ctx.fpr[0]; ctx.fpr[13] = float_at(rt, G[16] + 4u); ctx.fpr[14] = float_at(rt, G[16]); G[4] = G[17]; call_here(rt, ctx, 0x088FB17Cu); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x088D0C80u); G[17] = G[2]; G[2] = load8(G[18]); G[5] = G[19]; G[4] = G[16]; G[6] = G[17]; if (G[2] != 0u) call_here(rt, ctx, 0x088D0934u); put(rt, G[16] + 0x140u, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088EC56C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[4]; G[2] = word(rt, G[6] + 0x538u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x74u); G[16] = G[6]; call_here(rt, ctx, G[2]); G[7] = G[2]; G[5] = G[2]; G[2] = word(rt, G[16] + 0xB4u); G[4] = G[16]; G[6] = frame.at(0u); if (G[2] != 0u) { G[3] = word(rt, G[16] + 0xC0u); G[2] = 1u; put(rt, frame.at(0u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(4u), G[3]); put(rt, frame.at(8u), 0u); G[3] = word(rt, G[7] + 0x10u); put(rt, frame.at(0x10u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x14u), 0u); store8(frame.at(0x18u), 0u); call_here(rt, ctx, 0x088EDD5Cu); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA0u); call_here(rt, ctx, G[2]); G[4] = G[16]; G[5] = G[17]; if (G[2] != 0u) call_here(rt, ctx, 0x088EE154u); } } G[16] = s0; G[17] = s1; }
void func_089116D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[5] = 0u; G[19] = 1u; G[17] = G[4] + 0x44u; G[16] = G[4]; G[18] = G[16] + 0x68u; G[4] = G[17]; G[2] = load8(G[16] + 0x29u); if (G[2] == 0u) { G[2] = word(rt, G[16] + 0x34u); store8(G[16] + 0x29u, G[19]); put(rt, G[17] + 4u, G[2]); put(rt, G[17] + 8u, 0u); store8(G[17] + 0xCu, 0u); call_here(rt, ctx, 0x08ABB984u); G[4] = G[18]; store8(G[17] + 0xDu, G[19]); G[5] = 0u; G[2] = word(rt, G[16] + 0x3Cu); put(rt, G[18] + 8u, 0u); put(rt, G[18] + 4u, G[2]); store8(G[18] + 0xCu, 0u); call_here(rt, ctx, 0x08ABB984u); G[4] = G[16]; store8(G[18] + 0xDu, G[19]); tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08911130u); }
void func_08928D74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[4] = G[5]; G[16] = G[5]; call_here(rt, ctx, 0x08927120u); G[4] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x08928D44u); G[2] = load8(G[16] + 0x2107u); G[1] = 0x41100000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[1] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[12] = ctx.fpr[0]; G[1] = 0x3FE38E39u; ctx.fpr[13] = std::bit_cast<float>(G[1]); G[4] = G[18]; if (G[2] != 0u) { G[1] = 0x3D800000u; ctx.fpr[12] = std::bit_cast<float>(G[1]); ctx.fpr[12] = psp_mul(ctx.fpr[1], ctx.fpr[12]); ctx.fpr[15] = float_at(rt, G[17] + 0x88u); ctx.fpr[14] = float_at(rt, G[17] + 0x84u); call_here(rt, ctx, 0x08B4E360u); } else { ctx.fpr[15] = float_at(rt, G[17] + 0x88u); ctx.fpr[14] = float_at(rt, G[17] + 0x84u); G[1] = 0x3FE38E39u; ctx.fpr[13] = std::bit_cast<float>(G[1]); G[4] = G[18]; call_here(rt, ctx, 0x08B4E360u); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0893A4AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[20] = G[7]; G[19] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x08939F4Cu); G[4] = G[16]; call_here(rt, ctx, 0x0893A210u); G[5] = G[2]; G[4] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x0893A0D0u); put(rt, G[2], G[18]); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x0893A3A4u); put(rt, G[2], G[19]); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x0893A104u); G[3] = 1u; G[5] = G[17]; G[4] = G[16]; put(rt, G[2], G[3]); call_here(rt, ctx, 0x0893A3DCu); G[4] = G[2]; G[6] = word(rt, G[16] + 4u); G[5] = G[20]; call_here(rt, ctx, 0x08B79A88u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08939F54u); }
void func_0896BABC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CB92F8u; G[3] = 0x08CB9530u; G[16] = G[4]; G[4] = word(rt, G[4] + 0x80u); put(rt, G[16], G[2]); put(rt, G[16] + 0x38u, G[3]); call_here(rt, ctx, 0x08965B78u); G[4] = word(rt, G[16] + 0xD0u); call_here(rt, ctx, 0x08968F98u); G[3] = word(rt, G[16] + 0xCCu); G[2] = 0x08D74FD0u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0xA0u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x84u; call_here(rt, ctx, 0x089B8884u); G[4] = G[16]; call_here(rt, ctx, 0x089BBAC8u); G[4] = G[16]; G[5] = 0xF0u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
// 0x0898D910 (a0 = the object, a1 = ?, a2 = a holder; v0 = 0 by default, else 2): the holder's code at +0x28 selects a step: 0xFF52 and 0xFF97 run
// 0x0898D854(object, 1), 0xFF54 and 0xFF99 run 0x0898D8A0(object, 1), 0xFF55 runs 0x0898D854(object, 0x10) and 0xFF56 runs 0x0898D8A0(object,
// 0x10); every one of them answers 2. Code 0xFF1B clears the object's word +0x4BC and byte +0x4C0 when that byte is set, also answering 2.
void func_0898D910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 code = word(rt, holder + 0x28u);
    u32 answer = 0u;
    if (code == 0xFF52u || code == 0xFF97u) {
        call_set(rt, ctx, 0x0898D854u, {object, 0x1u});
        answer = 0x2u;
    } else if (code == 0xFF54u || code == 0xFF99u) {
        call_set(rt, ctx, 0x0898D8A0u, {object, 0x1u});
        answer = 0x2u;
    } else if (code == 0xFF55u) {
        call_set(rt, ctx, 0x0898D854u, {object, 0x10u});
        answer = 0x2u;
    } else if (code == 0xFF56u) {
        call_set(rt, ctx, 0x0898D8A0u, {object, 0x10u});
        answer = 0x2u;
    } else if (code == 0xFF1Bu) {
        if (load8(object + 0x4C0u) != 0u) {
            put(rt, object + 0x4BCu, 0u);
            store8(object + 0x4C0u, 0u);
        }
        answer = 0x2u;
    }
    ctx.gpr[2] = answer;
}
void func_089A33F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = G[5]; G[2] = word(rt, G[4] + 0x150u); G[4] = G[2]; bool alt = false; if (G[2] != 0u) { G[5] = word(rt, G[5]); call_here(rt, ctx, 0x089F0B0Cu); if (G[2] != 0u) { G[17] = word(rt, G[17] + 0x150u); G[4] = 0x08CA4D10u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16]); G[4] = G[17]; call_here(rt, ctx, 0x089F0B28u); G[16] = G[2]; alt = true; } } if (!alt) { G[4] = frame.at(0u); call_here(rt, ctx, 0x089C9C34u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA4D1Cu; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x089C5AD8u); G[4] = frame.at(0u); G[16] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); } G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08A29BEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x120u); G[5] = 0x100u; G[16] = G[4]; G[4] = frame.at(0xCu); G[18] = frame.at(8u); call_here(rt, ctx, 0x08B2DE38u); G[17] = frame.at(4u); G[5] = G[2]; G[6] = frame.at(1u); G[4] = G[17]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[16]; if (G[16] != G[18]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A32174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08D70000u; G[5] = 4u; G[2] = word(rt, 0x08D77158u); G[18] = G[4]; G[4] = 0x14u; if (G[2] == 0u) { call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08A31D30u); G[4] = G[16]; put(rt, 0x08D77158u, G[16]); call_here(rt, ctx, 0x08A5BA28u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A9DD14u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CACB38u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = 0x08C1AA80u; G[4] = G[16]; call_here(rt, ctx, 0x08A9BACCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[2] = word(rt, 0x08D77158u); G[4] = G[18]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AB4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A38C1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A38BE0u); ctx.fpr[1] = ctx.fpr[0]; ctx.fpr[0] = float_at(rt, G[16] + 0xD4u); if (ctx.fpr[1] == ctx.fpr[0]) { G[1] = 0x3A83126Fu; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; } else put_float(rt, G[16] + 0xD4u, ctx.fpr[1]); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); const bool over = ctx.fpr[0] < ctx.fpr[1]; G[1] = 0x3E99999Au; ctx.fpr[13] = std::bit_cast<float>(G[1]); G[4] = G[16] + 0x24u; if (over) ctx.fpr[1] = ctx.fpr[0]; else if (ctx.fpr[1] < ctx.fpr[0]) { ctx.fpr[12] = ctx.fpr[1]; G[1] = 0x3C23D70Au; ctx.fpr[13] = std::bit_cast<float>(G[1]); } ctx.fpr[12] = ctx.fpr[1]; call_here(rt, ctx, 0x08B29034u); ctx.fpr[0] = float_at(rt, G[16] + 0x2Cu); } G[16] = s0; }
void func_08A3A5BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[6]; G[18] = G[5]; G[17] = G[7] & 0xFFu; G[16] = G[4]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[2] = word(rt, G[4] + 0x14u); ctx.fpr[20] = ctx.fpr[12]; if (G[2] != 0u) { ctx.fpr[12] = float_at(rt, G[4] + 0x28u); call_here(rt, ctx, 0x08A3A4CCu); ctx.fpr[1] = float_at(rt, G[16] + 0x28u); ctx.fpr[0] = 0.0f; ctx.fpr[13] = ctx.fpr[20]; ctx.fpr[12] = ctx.fpr[1]; const bool pos = ctx.fpr[0] < ctx.fpr[1]; G[5] = G[18]; G[6] = G[19]; G[7] = G[17]; if (pos) { G[4] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08ABC9D0u); } else { ctx.fpr[12] = ctx.fpr[20]; G[4] = word(rt, G[16] + 0x14u); G[5] = G[18]; G[6] = G[19]; G[7] = G[17]; call_here(rt, ctx, 0x08ABC990u); } put(rt, G[16] + 0x18u, G[2]); } ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A411A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[16] = word(rt, G[5]); G[4] = 0x08CADB98u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[3] = G[17] + 0x14u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = word(rt, G[17] + 0x14u); G[3] = word(rt, G[3] + 4u); G[4] = G[5] << 2; G[16] = G[2] + G[4]; G[3] -= G[2]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 2); G[3] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[18]; if (G[3] != 0u) { call_here(rt, ctx, 0x08A40E90u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A56DDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = G[5]; G[16] = word(rt, G[4] + 0x14u); G[4] = 0x08CAF798u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x164u); G[16] = 0u; call_here(rt, ctx, G[2]); if (G[2] != 0u) { G[16] = word(rt, G[17]); G[4] = 0x08CAF778u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = G[18]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A566A8u); G[4] = frame.at(0u); G[16] = G[2] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A69D68u); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A5E7BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = G[3] < G[19] ? 1u : 0u; G[5] = 0u; if (G[2] != 0u) G[5] = 1u; else if (G[3] == G[19]) { G[2] = G[6] < G[18] ? 1u : 0u; if (G[2] != 0u) G[5] = 1u; } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A5E86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = G[19] < G[3] ? 1u : 0u; G[5] = 0u; if (G[2] == 0u) { if (G[19] != G[3]) G[5] = 1u; else { G[2] = G[18] < G[6] ? 1u : 0u; if (G[2] == 0u) G[5] = 1u; } } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A5E9CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = G[3] < G[19] ? 1u : 0u; G[5] = 0u; if (G[2] == 0u) { if (G[3] != G[19]) G[5] = 1u; else { G[2] = G[6] < G[18] ? 1u : 0u; if (G[2] == 0u) G[5] = 1u; } } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A6FC50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[7] = frame.at(1u); G[18] = G[4]; G[17] = frame.at(4u); G[4] = G[17]; G[16] = frame.at(8u); G[2] = word(rt, G[5] + 0x14u); G[5] = 1u; G[2] += G[6]; G[6] = sext(load8(G[2]), 8); call_here(rt, ctx, 0x08C24838u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08A76ABCu); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A83960(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; G[5] = 0u; if (G[2] != 0u) G[5] = 1u; else if (G[3] == G[19]) { G[2] = G[6] < G[18] ? 1u : 0u; if (G[2] != 0u) G[5] = 1u; } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A83A10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = static_cast<std::int32_t>(G[19]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[5] = 0u; if (G[2] == 0u) { if (G[19] != G[3]) G[5] = 1u; else { G[2] = G[18] < G[6] ? 1u : 0u; if (G[2] == 0u) G[5] = 1u; } } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A83B70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; G[5] = 0u; if (G[2] == 0u) { if (G[3] != G[19]) G[5] = 1u; else { G[2] = G[6] < G[18] ? 1u : 0u; if (G[2] == 0u) G[5] = 1u; } } call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A840F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = word(rt, G[7]); G[16] = word(rt, G[4] + 0x18u); G[17] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[18]; call_here(rt, ctx, G[2]); G[3] = ~G[2]; G[4] = G[17] << 1; G[4] <<= (G[3] & 31u); G[6] = G[16] >> (G[2] & 31u); G[5] = G[2] & 0x20u; G[7] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> (G[2] & 31u)); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 31); G[6] = G[4] | G[6]; if (G[5] != 0u) G[6] = G[7]; G[4] = frame.at(0u); if (G[5] != 0u) G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08ABA264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D70000u; G[16] = word(rt, 0x08D77180u); G[17] = 0x08D00000u; if (G[16] != 0u) { G[2] = 0x08CFFA20u; do { G[6] = word(rt, G[16] + 4u); G[5] = word(rt, G[2] + 4u); G[4] = word(rt, G[6] + 0x18u); while (G[5] != 0u) { G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0x18u); G[2] = G[4] < G[2] ? 1u : 0u; if (G[2] != 0u) break; G[5] = word(rt, G[5] + 8u); } G[6] += 0xCu; G[4] = 0x08CFFA20u; call_here(rt, ctx, 0x08B1FC10u); G[16] = word(rt, G[16]); G[2] = 0x08CFFA20u; } while (G[16] != 0u); } G[2] = 0x08CFFA20u; G[16] = word(rt, G[2] + 4u); while (G[16] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 8u); G[16] = G[3]; } } G[16] = s0; G[17] = s1; }
void func_08AC223C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[3] = word(rt, G[4] + 0x20u); G[2] = G[3] & 1u; G[17] = G[4]; if (G[2] == 0u) { G[2] = word(rt, G[4] + 8u); if (G[2] != 0u) { G[5] = word(rt, G[4] + 0xCu); G[2] = G[3] | 1u; if (G[5] != 0u) { put(rt, G[4] + 0x20u, G[2]); G[2] = load16(G[5]); G[3] = load16(G[5] + 2u); G[16] = G[5] + G[2]; if (static_cast<std::int32_t>(G[3]) > 0) { G[18] = 0u; do { G[5] = G[16]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AC26A4u); G[4] = word(rt, G[17] + 8u); G[5] = frame.at(0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); G[18] += 1u; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08AC26B4u); G[3] = word(rt, G[17] + 0xCu); G[4] = load8(G[16] + 6u); G[2] = load16(G[3] + 2u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[16] += G[4]; } while (G[2] != 0u); } } } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AC7548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[18] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 0x2Cu); G[5] = G[16]; G[6] = G[18]; G[7] = frame.at(0u); G[8] = frame.at(4u); put(rt, frame.at(0u), 0u); G[16] = 0u; put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08C7AB40u); G[3] = 0x7F9CFFDDu; G[3] = G[2] + G[3]; G[3] = G[3] < 2u ? 1u : 0u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = word(rt, frame.at(0u)); G[2] = G[2] != 0u ? 1u : 0u; store8(G[17] + 0x29u, G[2]); } else { G[16] = 1u; if (G[3] == 0u) { G[2] = 1u; G[16] = 2u; store8(G[17] + 0x28u, G[2]); } else put(rt, G[18], 0u); } G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AC76E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[17]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B34888u); ctx.fpr[1] = 0.0f; ctx.fpr[0] = float_at(rt, G[16] + 0x558u); G[4] = G[16]; G[5] = 0u; int mode = 0; if (ctx.fpr[0] <= ctx.fpr[1]) mode = 1; else { G[2] = load8(G[16] + 0x565u); G[1] = 0x3C800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); const bool big = ctx.fpr[0] < ctx.fpr[20]; G[1] = 0x42800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); if (G[2] != 0u) { put(rt, G[16] + 0x558u, 0u); mode = 2; } else { put_float(rt, G[16] + 0x55Cu, ctx.fpr[1]); if (big) { G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[20]; } put_float(rt, G[16] + 0x560u, ctx.fpr[0]); } } if (mode != 0) { if (mode == 1) put(rt, G[16] + 0x558u, 0u); put(rt, G[16] + 0x55Cu, 0u); put(rt, G[16] + 0x560u, 0u); call_here(rt, ctx, 0x08AC766Cu); } G[4] = G[17]; ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B34B24u); }
void func_08AD6950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[16] + 0x94u); if (G[4] != 0u) call_here(rt, ctx, 0x08B64654u); G[4] = word(rt, G[16] + 0x84u); if (G[4] != 0u) call_here(rt, ctx, 0x08B64654u); G[4] = word(rt, G[16] + 0x74u); if (G[4] != 0u) call_here(rt, ctx, 0x08B64654u); G[4] = word(rt, G[16] + 0x64u); if (G[4] != 0u) call_here(rt, ctx, 0x08B64654u); G[4] = word(rt, G[16] + 0x54u); if (G[4] != 0u) call_here(rt, ctx, 0x08B64654u); G[4] = word(rt, G[16] + 0x44u); if (G[4] != 0u) call_here(rt, ctx, 0x08B64654u); G[4] = word(rt, G[16] + 0x34u); if (G[4] != 0u) call_here(rt, ctx, 0x08B64654u); G[4] = G[16] + 8u; } G[16] = s0; jump(ctx, 0x08AD690Cu); }
// 0x08AE21E8 (a0 = an index below 0x20, a1 / a2 = two signed values): the pair is stored at 0x08D40674 + 8 * index (the first at +0x134, the second at
// +0x138) when 0 <= a2 <= a1 <= word(0x08D40674 + 0x28) - 1; otherwise, with bit 0 of 0x08CDFB3C set, 0x08AD83B8(word(0x08CDFB40), 0x08C90FE4,
// 0xC8D, 0x08C913E0) logs it (t0-t3 hold a0, a1, a2 and a1 there, as the asm copies them).
void func_08AE21E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4], first = ctx.gpr[5], second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    bool bad = true;
    if (index < 0x20u) {
        const u32 state = 0x08D40674u;
        const u32 last = word(rt, state + 0x28u) - 0x1u;
        if (static_cast<s32>(first) >= 0 && !(static_cast<s32>(last) < static_cast<s32>(first))
            && static_cast<s32>(second) >= 0 && !(static_cast<s32>(last) < static_cast<s32>(second))
            && !(static_cast<s32>(second) < static_cast<s32>(first))) {
            const u32 entry = state + (index << 3);
            put(rt, entry + 0x138u, second);
            put(rt, entry + 0x134u, first);
            // the asm leaves the entry in v0 on this exit
            ctx.gpr[2] = entry;
            bad = false;
        }
    }
    if (bad && (word(rt, 0x08CDFB3Cu) & 0x1u) != 0u) {
        ctx.gpr[2] = call_set(rt, ctx, 0x08AD83B8u,
                              {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0xC8Du, 0x08C913E0u, index, first, second, first});
    } else if (bad) {
        // the asm's `lui v0` half still holds 0x08CDFB3C's high half
        ctx.gpr[2] = high_half(0x08CDFB3Cu);
    }
}
// 0x08AE942C (a0 = an index): clears the 0x08D40A38 record's table (0x108C bytes at 0x08D40A38 through 0x08B36018), stores the index at +8,
// allocates index * 0x38 bytes (0x08AD84B4) into +4 and, when that worked and the count at +8 is positive, writes 0, 1, 2... at the
// entries' +0 (stride 0x38), then sets the record's word to 1. v0 is 1 when the allocation worked, else 0.
void func_08AE942C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 record = 0x08D40A38u;
    call_args(rt, ctx, 0x08B36018u, {record, 0u, 0x108Cu});
    put(rt, record + 8u, index);
    const u32 block = call_args(rt, ctx, 0x08AD84B4u, {index * 0x38u, 1u});
    put(rt, record + 4u, block);
    u32 answer = 0u;
    if (block != 0u) {
        if (static_cast<s32>(word(rt, record + 8u)) > 0) {
            u32 number = 0u;
            u32 offset = 0u;
            do {
                put(rt, word(rt, record + 4u) + offset, number);
                number += 1u;
                offset += 0x38u;
            } while (static_cast<s32>(number) < static_cast<s32>(word(rt, record + 8u)));
        }
        put(rt, record, 1u);
        answer = 1u;
    }
    ctx.gpr[2] = answer;
}
// 0x08B057F0 (a0 = an output, a1 = an input, f12 = a scale kept in f20): 0x08C45EA8 on the input gives two words (v0 / v1) that are stored in
// a record in the frame and handed with the record to 0x08BBBECC, then 0x08C46508 writes the output from the record. The same again on the
// input + 0xC with f20 as f12, into the record's second half, ending with 0x08C46508 on the output + 0xC. v0 is that last call's result.
void func_08B057F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 input = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {52u, 0x40u}});
    ctx.fpr[20] = ctx.fpr[12];
    const u32 record = frame.at(0x10u);
    ctx.gpr[4] = input;
    call_here(rt, ctx, 0x08C45EA8u);
    const u32 first_v0 = ctx.gpr[2];
    const u32 first_v1 = ctx.gpr[3];
    put(rt, frame.at(0xCu), first_v1);
    put(rt, frame.at(0x20u), first_v0);
    put(rt, frame.at(0x24u), first_v1);
    put(rt, frame.at(8u), first_v0);
    ctx.gpr[4] = record;
    ctx.gpr[5] = first_v0;
    ctx.gpr[6] = frame.at(0xCu);
    call_here(rt, ctx, 0x08BBBECCu);
    ctx.gpr[4] = out;
    ctx.gpr[5] = record;
    call_here(rt, ctx, 0x08C46508u);
    ctx.fpr[12] = ctx.fpr[20];
    ctx.gpr[4] = input + 0xCu;
    call_here(rt, ctx, 0x08C45EA8u);
    const u32 second_v0 = ctx.gpr[2];
    const u32 second_v1 = ctx.gpr[3];
    ctx.gpr[5] = second_v0;
    put(rt, frame.at(4u), second_v1);
    put(rt, frame.at(0x20u), second_v0);
    put(rt, frame.at(0x24u), second_v1);
    put(rt, frame.at(0u), second_v0);
    ctx.gpr[4] = record;
    ctx.gpr[6] = frame.at(4u);
    call_here(rt, ctx, 0x08BBBECCu);
    ctx.gpr[4] = out + 0xCu;
    ctx.gpr[5] = record;
    call_here(rt, ctx, 0x08C46508u);
}
// 0x08B0AC14 (a0 = 1 or 0, a1 = 0xFFFF; anything else returns with v0 = 1): the a0 = 1 path runs 0x08B28DCC twice and 0x08B09738 on
// 0x08D473E8 / 0x08D473C0 / 0x08D4734C, then tail-calls 0x08C4C598 with a0 = 0x08D47414. The a0 = 0 path stores 0x08CD7B10 at 0x08D47414
// (after 0x08B1F878 on it), runs 0x08B28DC4 on 0x08D47394 and 0x08D473C0, then tail-calls 0x08B28DC4 with a0 = 0x08D473E8.
// A1 other than 0xFFFF returns early (v0 = 0xFFFF) on both paths.
void func_08B0AC14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[4] = 0x08D473E8u;
            ctx.gpr[2] = 0xFFFFu;
            if (ctx.gpr[5] != 0xFFFFu) return;
            call_here(rt, ctx, 0x08B28DCCu);
            ctx.gpr[4] = 0x08D473C0u;
            call_here(rt, ctx, 0x08B28DCCu);
            ctx.gpr[4] = 0x08D4734Cu;
            call_here(rt, ctx, 0x08B09738u);
            ctx.gpr[4] = 0x08D47414u;
            target = 0x08C4C598u;
        } else {
            ctx.gpr[3] = 0x08D40000u;
            if (ctx.gpr[4] != 0u) return;
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08D47414u;
            if (ctx.gpr[5] != 0xFFFFu) return;
            ctx.gpr[2] = 0x08CD7B10u;
            put(rt, 0x08D47414u, ctx.gpr[2]);
            call_here(rt, ctx, 0x08B1F878u);
            ctx.gpr[4] = 0x08D47394u;
            call_here(rt, ctx, 0x08B28DC4u);
            ctx.gpr[4] = 0x08D473C0u;
            call_here(rt, ctx, 0x08B28DC4u);
            ctx.gpr[4] = 0x08D473E8u;
            target = 0x08B28DC4u;
        }
    }
    jump(ctx, target);
}
// 0x08B0F840 (a2 = a 2-word value, a3 = a pair of ranges, t0 = a byte): 0x08B0EA48 returns an object (v0); when it is set, the object's
// vtable slot +8 builds the new item (a0 = word +0x54 of the object), which takes the byte at +0x14, the value at +0x28 / +0x2C and
// clears +0x30. The record's +0x7C clears, and each non-empty range of the pair is copied into +0x6C/+0x70 and +0x74/+0x78.
// v0 is the record (0 when 0x08B0EA48 finds none).
void func_08B0F840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[8] & 0xFFu;
    const u32 value = ctx.gpr[6];
    const u32 ranges = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}});
    call_here(rt, ctx, 0x08B0EA48u);
    const u32 record = ctx.gpr[2];
    if (record != 0u) {
        ctx.gpr[4] = word(rt, record + 0x54u);
        const u32 vtable = word(rt, ctx.gpr[4]);
        ctx.gpr[3] = vtable;
        const u32 builder = word(rt, vtable + 8u);
        ctx.gpr[2] = builder;
        call_here(rt, ctx, builder);
        const u32 item = ctx.gpr[2];
        store8(item + 0x30u, 0u);
        const u32 value_low = word(rt, value);
        const u32 value_high = word(rt, value + 4u);
        store8(item + 0x14u, mode);
        put(rt, item + 0x28u, value_low);
        put(rt, item + 0x2Cu, value_high);
        put(rt, record + 0x7Cu, 0u);
        if (word(rt, ranges) != 0u) {
            put(rt, record + 0x6Cu, word(rt, ranges));
            put(rt, record + 0x70u, word(rt, ranges + 4u));
        }
        if (word(rt, ranges + 8u) != 0u) {
            put(rt, record + 0x74u, word(rt, ranges + 8u));
            put(rt, record + 0x78u, word(rt, ranges + 0xCu));
        }
    }
    ctx.gpr[2] = record;
}
// 0x08B272D4 (a0 = an object, a1 = a byte value): takes the next free slot (the 15-bit counter at +0x1C, plus one) for the value. Its
// index entry (a half pair at table + 4 * slot, table = word +0x18) and the value-to-slot half (at values + 2 * value, values = word +0x14)
// are rewired: a counted free list (+0x1E) is used first; else an old slot that the value's table points to is cleared. The slot's byte
// (at word +0x10 + slot) takes the value. Always returns -1.
void func_08B272D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5] & 0xFFu;
    const u32 table = word(rt, object + 0x18u);
    const u32 values = word(rt, object + 0x14u);
    const u32 slot = (load16(object + 0x1Cu) + 1u) & 0x7FFFu;
    const u32 bytes = word(rt, object + 0x10u) + slot;
    const u32 entry = table + (slot << 2);
    const u32 value_half = values + (value << 1);
    const u32 free_count = load16(object + 0x1Eu);
    store16(object + 0x1Cu, slot);
    if (free_count != 0u) {
        store16(object + 0x1Eu, free_count - 1u);
    } else {
        const u32 linked = sext(load16(entry + 2u), 16);
        if (static_cast<s32>(linked) >= 0) {
            store16(table + (linked << 2), 0xFFFFu);
        } else {
            store16(values + (load8(bytes) << 1), 0xFFFFu);
        }
    }
    const u32 moved = sext(load16(value_half), 16);
    const u32 slot_short = sext(slot & 0xFFFFu, 16);
    if (static_cast<s32>(moved) >= 0) {
        store16(table + (moved << 2) + 2u, slot_short);
    }
    store16(entry + 2u, 0xFFFFu);
    store16(entry, moved);
    store8(bytes, value);
    store16(value_half, slot_short);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
// 0x08B2BDB8 (a0 = an owner, a1 = a size): first-fit allocation from the free list at owner + 0x38 (nodes: size at +0, next at +4, in
// address order). A node at least a1 + 8 bytes big is split: the block is taken from its front and the rest stays listed after it. Otherwise
// the whole node is unlinked. v0 is the node, or 0 when no node is big enough.
void func_08B2BDB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 size = ctx.gpr[5];
    u32 node = word(rt, owner + 0x38u);
    if (node == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 node_size = word(rt, node);
    u32 next = word(rt, node + 4u);
    u32 prev = 0u;
    if (node_size < size) {
        // skip the nodes too small for the block; `prev` is the last one passed
        u32 cursor = next;
        for (;;) {
            if (next == 0u) {
                ctx.gpr[2] = 0u;
                return;
            }
            node_size = word(rt, cursor);
            const bool too_small = node_size < size;
            next = word(rt, next + 4u);
            if (!too_small) {
                prev = node;
                node = cursor;
                break;
            }
            node = cursor;
            cursor = next;
        }
    }
    if (node_size >= size + 8u) {
        const u32 remainder_size = node_size - size - 4u;
        const u32 rest = node + 4u + (size & ~3u);
        put(rt, rest + 4u, next);
        next = rest;
        put(rt, node, size);
        put(rt, rest, remainder_size);
    }
    ctx.gpr[2] = node;
    if (prev == 0u) put(rt, owner + 0x38u, next);
    else put(rt, prev + 4u, next);
}
// 0x08B40FD4 (a0 = an object): 0x4E9C is passed to the virtual slot +0x54 of the pointer at the object's +0xB0 (its class's method).
// When that returns a non-negative value, the object's +0xB0 pointer gets 0x08B47AB8 on a stack record (its word +0x14 = 5), 0x08B47BC0 and
// 0x08B47BB4 on the record, then its virtual slot +0x58 with 0x4E9B, and 0x08B47ACC on the record. v0 is 1 when that last call's result is not zero.
void func_08B40FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x540u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x530u}, {17u, 0x534u}, {18u, 0x538u}});
    const u32 owner = word(rt, object + 0xB0u);
    ctx.gpr[4] = owner;
    ctx.gpr[5] = 0x4E9Cu;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    ctx.gpr[3] = word(rt, owner);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x54u);
    call_here(rt, ctx, ctx.gpr[2]);
    u32 answer = 0u;
    ctx.gpr[4] = frame.at(0u);
    if (static_cast<s32>(ctx.gpr[2]) >= 0) {
        call_here(rt, ctx, 0x08B47AB8u);
        const u32 target_owner = word(rt, object + 0xB0u);
        put(rt, frame.at(0x14u), 5u);
        ctx.gpr[2] = word(rt, target_owner);
        ctx.gpr[5] = 0u;
        ctx.gpr[4] = frame.at(0u);
        const u32 method = word(rt, ctx.gpr[2] + 0x58u);
        call_here(rt, ctx, 0x08B47BC0u);
        const u32 range = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08B47BB4u);
        const u32 pair = ctx.gpr[2];
        ctx.gpr[4] = target_owner;
        ctx.gpr[5] = range;
        ctx.gpr[6] = pair;
        ctx.gpr[7] = 0x4E9Bu;
        call_here(rt, ctx, method);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08B47ACCu);
        answer = ctx.gpr[2] != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = answer;
}
// 0x08B471FC (a0 = an object, a1 = a pointer to a pointer, a2 = a flag byte): 0x08B3FA98 on a record in the frame, then 0x08B3F8A0 for
// the object's +0x8D value; 0x08C7AE50 takes the record and both results. When that is not negative and the flag is zero, the object's
// vtable slot +0xB0 is called on the object (a1 = the record, a2 = the value, a3 = the frame word +4). v0 is 0x08C7AE50's result.
void func_08B471FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x40u); G[19] = frame.at(8u); G[18] = G[4]; G[4] = G[19]; G[16] = G[5]; G[20] = G[6] & 0xFFu; call_here(rt, ctx, 0x08B3FA98u); G[4] = G[19]; G[17] = word(rt, G[16]); G[2] = 0x2400u; put(rt, frame.at(4u), G[2]); G[16] = G[18] + 0x8Du; call_here(rt, ctx, 0x08B3F8A0u); G[5] = G[2]; G[4] = G[17]; G[6] = frame.at(0u); G[7] = G[16]; G[8] = frame.at(4u); G[9] = 0u; G[10] = 1u; call_here(rt, ctx, 0x08C7AE50u); G[4] = G[18]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[5] = G[19]; G[6] = G[16]; if (G[20] == 0u) { G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0xB0u); G[7] = word(rt, frame.at(4u)); call_here(rt, ctx, G[2]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08B48258 (a0 = an object, a1 / a2 / a3 = three values): a 0x570-byte frame whose record (sp + 0x18) is filled by 0x08B47AB8 and 0x08B47AE8
// (the third value, the first value on the stack at +0x2C). 0x08B3FA98 runs on the frame's other slot; then the object's vtable slot +0xB0
// gives the method, which gets the object, the frame slot, and the results of 0x08B47BC0 and 0x08B47BB4 on the record. Ends with 0x08B47ACC on
// the record and returns its result.
void func_08B48258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    GuestFrame frame(ctx, 0x570u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x550u}, {17u, 0x554u}, {18u, 0x558u}, {19u, 0x55Cu}, {20u, 0x560u}});
    const u32 record = frame.at(0x18u);
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08B47AB8u);
    put(rt, frame.at(0x2Cu), first);
    ctx.gpr[4] = record;
    ctx.gpr[5] = second;
    ctx.gpr[6] = third;
    call_here(rt, ctx, 0x08B47AE8u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B3FA98u);
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    ctx.gpr[5] = 0u;
    ctx.gpr[4] = record;
    const u32 method = word(rt, vtable + 0xB0u);
    call_here(rt, ctx, 0x08B47BC0u);
    const u32 range = ctx.gpr[2];
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08B47BB4u);
    const u32 pair = ctx.gpr[2];
    ctx.gpr[4] = object;
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[6] = range;
    ctx.gpr[7] = pair;
    call_here(rt, ctx, method);
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08B47ACCu);
}
// 0x08B4BB74 (a0 = an output of 12 bytes, a1 = a 3-float vector): the vector's length comes from 0x08B4A720 (sqrt of its result). A length
// below 0x358637BE (about 1e-6) writes the output (1.0 at +0xC, zeros at +0 / +4 / +8). Otherwise the vector is scaled by 1 / length into the frame
// (0x08B4A5E8 on it, with the length as f12) and 0x08B4BB00 writes the output from it. f20 (the length) is kept across the calls.
void func_08B4BB74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {52u, 0x20u}});
    call_args(rt, ctx, 0x08B4A720u, {vector});
    ctx.fpr[20] = std::sqrt(ctx.fpr[0]);
    ctx.fpr[0] = std::bit_cast<float>(0x358637BEu);
    ctx.gpr[4] = frame.at(0u);
    if (ctx.fpr[20] < ctx.fpr[0]) {
        ctx.fpr[0] = std::bit_cast<float>(0x3F800000u);
        put_float(rt, out + 0xCu, ctx.fpr[0]);
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        put(rt, out + 8u, 0u);
    } else {
        ctx.fpr[12] = std::bit_cast<float>(0x3F800000u);
        ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[20];
        ctx.fpr[0] = float_at(rt, vector + 8u);
        ctx.fpr[1] = float_at(rt, vector);
        ctx.fpr[2] = float_at(rt, vector + 4u);
        put_float(rt, frame.at(8u), ctx.fpr[0]);
        put_float(rt, frame.at(0u), ctx.fpr[1]);
        put_float(rt, frame.at(4u), ctx.fpr[2]);
        call_here(rt, ctx, 0x08B4A5E8u);
        ctx.fpr[12] = ctx.fpr[20];
        ctx.gpr[4] = out;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08B4BB00u);
    }
}
// 0x08B61010 (a0 = an object, a1 = the byte address, a2 / a3 / t0 = three values): two lookups through 0x08B79794 (the second on the object's
// word +0x10), 0x08B7BBF4 on the first result, 0x08B7BC8C on a1..t0 and the byte address, then 0x08B35254 on the second lookup. The byte at the
// address is cleared when the last lookup gave zero. (The routine's own v0 is the one 0x08B35254 leaves.)
void func_08B61010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[5]; G[5] = 0u; G[16] = G[4]; G[4] = 0u; G[20] = G[8]; G[19] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x08B79794u); G[4] = G[2]; call_here(rt, ctx, 0x08B7BBF4u); G[5] = word(rt, G[16] + 0x10u); G[4] = 0u; G[17] = G[2]; call_here(rt, ctx, 0x08B79794u); G[4] = G[21]; G[5] = G[18]; G[6] = G[19]; G[7] = G[20]; call_here(rt, ctx, 0x08B7BC8Cu); G[4] = 0u; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08B79794u); G[4] = G[17]; call_here(rt, ctx, 0x08B35254u); if (G[16] == 0u) store8(G[21], 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// 0x08BC1E90 (a0 = an object): sets its vtable to 0x08CC5270. When its inner member at +4 is set, 0x08B93CD8 takes the string at +8
// into a local with 0x08BC1CB4 on the member (the local is the first argument's address), then the local's counted string is released
// (0x08B60804, and 0x08B93554 at zero or below, unless it is the static empty one 0x08D75298). Ends with vtable 0x08CC5288 and 0x08B64654.
void func_08BC1E90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC5270u; G[18] = frame.at(4u); G[16] = G[4]; G[6] = frame.at(1u); G[4] = G[18]; G[17] = word(rt, G[16] + 4u); put(rt, G[16], G[2]); if (G[17] != 0u) { G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08B93CD8u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08BC1CB4u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[2] = 0x08CC5288u; put(rt, G[16], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08BE3BD0 (a1 = a list node, a2 = an amount): allocates a 0x1C-byte record (0x08B62344), copies the node's +0xC and +0x14 links into it
// with the amount at +0x18, moves the amount from the node's +0x18 to its +0x14, and links the record in as the node's new first entry
// (the node's list head at +0, and the record's owner at +0x10). v0 is the record, or 0 when the allocation failed.
void func_08BE3BD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 node = ctx.gpr[5];
    const u32 amount = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    const u32 record = call_args(rt, ctx, 0x08B62344u, {0x1Cu});
    if (record != 0u) {
        put(rt, record + 0x18u, amount);
        put(rt, record + 0x14u, word(rt, node + 0x14u));
        put(rt, record + 0xCu, word(rt, node + 0xCu));
        const u32 owner_link = word(rt, node + 0xCu);
        put(rt, node + 0x14u, word(rt, node + 0x14u) + amount);
        put(rt, node + 0x18u, word(rt, node + 0x18u) - amount);
        put(rt, record + 0x10u, node);
        if (owner_link != 0u) put(rt, owner_link + 0x10u, record);
        const u32 head = word(rt, node);
        put(rt, node + 0xCu, record);
        if (head == 0u) {
            put(rt, record, 0u);
        } else {
            put(rt, record + 4u, 0u);
            put(rt, record, head);
            put(rt, record + 8u, word(rt, head));
            const u32 head_next = word(rt, head);
            if (head_next != 0u) put(rt, head_next + 4u, record);
            put(rt, head, record);
        }
    }
    ctx.gpr[2] = record;
}
// 0x08C20F98 (a0 = an object, a1 = a source pointer): 0x08A6158C and 0x08A6159C on the source (the second also gets the object's word +8)
// give two results. 0x08A61BC0 takes the source (from a stack slot) and the text slot. The pointer that the first result addresses (its word)
// is used when not zero; else 0x08A5BB7C runs first on 0x08CB0284. The pointer's vtable slot +0xD0 is called with that pointer, the text slot,
// the object's word +8 and the second result, then 0x08A5B9EC releases the text.
void func_08C20F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = G[5]; G[18] = frame.at(4u); G[16] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[5] = word(rt, G[19] + 8u); G[4] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x08A6159Cu); G[4] = G[18]; G[5] = frame.at(0u); G[20] = G[2]; put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A61BC0u); G[4] = 0x08CB0284u; G[17] = word(rt, G[17]); if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[17]); G[6] = word(rt, G[19] + 8u); G[4] = G[17]; G[3] = word(rt, G[2] + 0xD0u); G[7] = G[20]; G[5] = G[18]; call_here(rt, ctx, G[3]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08C2268C (a0 = an object): sets its vtable to 0x08CD36C0, releases the counted strings at +0x1C and then +0x18 (release_string_data,
// with the frame's two scratch slots), and sets the vtable to 0x08CD3680, which v0 returns.
void func_08C2268C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}});
    put(rt, object, 0x08CD36C0u);
    release_string_data(rt, ctx, word(rt, object + 0x1Cu), frame.at(1u));
    release_string_data(rt, ctx, word(rt, object + 0x18u), frame.at(0u));
    put(rt, object, 0x08CD3680u);
    ctx.gpr[2] = 0x08CD3680u;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_209
} // namespace gt::game

#define HOT209(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_209::name, gt::ReturnKind::kind)
HOT209(0x0883A244u, func_0883A244, Word);
HOT209(0x08A261E0u, func_08A261E0, Word);
HOT209(0x08B87AB0u, func_08B87AB0, Word);
HOT209(0x08B8E6C0u, func_08B8E6C0, Word);
HOT209(0x08B9D090u, func_08B9D090, Word);
HOT209(0x08B9D2BCu, func_08B9D2BC, Word);
HOT209(0x08B9D4E8u, func_08B9D4E8, Word);
HOT209(0x08B9D714u, func_08B9D714, Word);
HOT209(0x08B9D958u, func_08B9D958, Word);
HOT209(0x08B9DB84u, func_08B9DB84, Word);
HOT209(0x08B9E47Cu, func_08B9E47C, Word);
HOT209(0x08B9E6A8u, func_08B9E6A8, Word);
HOT209(0x08BB964Cu, func_08BB964C, Word);
HOT209(0x08BB9860u, func_08BB9860, Word);
HOT209(0x08BC50ACu, func_08BC50AC, Word);
HOT209(0x08BC593Cu, func_08BC593C, Word);
HOT209(0x08BC5DA8u, func_08BC5DA8, Word);
HOT209(0x08BC6018u, func_08BC6018, Word);
HOT209(0x08843230u, func_08843230, Word);
HOT209(0x08844238u, func_08844238, Word);
HOT209(0x08845394u, func_08845394, Word);
HOT209(0x08846134u, func_08846134, Word);
HOT209(0x08848B00u, func_08848B00, Word);
HOT209(0x0884F37Cu, func_0884F37C, Word);
HOT209(0x08858C90u, func_08858C90, Word);
HOT209(0x08881248u, func_08881248, Word);
HOT209(0x08A1BF20u, func_08A1BF20, Word);
HOT209(0x08A25158u, func_08A25158, Word);
HOT209(0x08A2D9E8u, func_08A2D9E8, Word);
HOT209(0x08A3E5BCu, func_08A3E5BC, Word);
HOT209(0x08A26290u, func_08A26290, Word);
HOT209(0x08A263E8u, func_08A263E8, Word);
HOT209(0x08A26498u, func_08A26498, Word);
HOT209(0x08A26548u, func_08A26548, Word);
HOT209(0x08B93430u, func_08B93430, Word);
HOT209(0x08B9A4C4u, func_08B9A4C4, Word);
HOT209(0x08BA3AD4u, func_08BA3AD4, Word);
HOT209(0x08BA4830u, func_08BA4830, Word);
HOT209(0x08B87B60u, func_08B87B60, Word);
HOT209(0x08C01C34u, func_08C01C34, Word);
HOT209(0x08A2F29Cu, func_08A2F29C, Word);
HOT209(0x08A2F6A0u, func_08A2F6A0, Word);
// HOT209(0x08A3FB80u, func_08A3FB80, Word);  // no comparable synthetic case yet
HOT209(0x08A2F34Cu, func_08A2F34C, Word);
HOT209(0x08A2F750u, func_08A2F750, Word);
// HOT209(0x08A3FD58u, func_08A3FD58, Word);  // no comparable synthetic case yet
HOT209(0x0881A5B4u, func_0881A5B4, Word);
// HOT209(0x0885FCA4u, func_0885FCA4, Word);  // no comparable synthetic case yet
// HOT209(0x0886E648u, func_0886E648, Word);  // no comparable synthetic case yet
HOT209(0x08871614u, func_08871614, Word);
HOT209(0x08878248u, func_08878248, Word);
HOT209(0x088787F4u, func_088787F4, Word);
HOT209(0x08879670u, func_08879670, Word);
HOT209(0x0887FBE0u, func_0887FBE0, Word);
// HOT209(0x0888CAFCu, func_0888CAFC, DoubleWord);  // no comparable synthetic case yet
HOT209(0x08891B40u, func_08891B40, Word);
HOT209(0x088A1004u, func_088A1004, Word);
// HOT209(0x088B3D38u, func_088B3D38, Word);  // no comparable synthetic case yet
HOT209(0x088D1034u, func_088D1034, Word);
// HOT209(0x088EC56Cu, func_088EC56C, Word);  // no comparable synthetic case yet
HOT209(0x089116D0u, func_089116D0, Word);
HOT209(0x08928D74u, func_08928D74, Word);
// HOT209(0x0893A4ACu, func_0893A4AC, Word);  // no comparable synthetic case yet
// HOT209(0x0896BABCu, func_0896BABC, Word);  // no comparable synthetic case yet
HOT209(0x0898D910u, func_0898D910, Word);
HOT209(0x089A33F0u, func_089A33F0, Word);
HOT209(0x08A29BECu, func_08A29BEC, Word);
HOT209(0x08A32174u, func_08A32174, Word);
HOT209(0x08A38C1Cu, func_08A38C1C, Float);
HOT209(0x08A3A5BCu, func_08A3A5BC, Word);
// HOT209(0x08A411A8u, func_08A411A8, Word);  // no comparable synthetic case yet
HOT209(0x08A56DDCu, func_08A56DDC, Word);
// HOT209(0x08A5E7BCu, func_08A5E7BC, Word);  // no comparable synthetic case yet
// HOT209(0x08A5E86Cu, func_08A5E86C, Word);  // no comparable synthetic case yet
// HOT209(0x08A5E9CCu, func_08A5E9CC, Word);  // no comparable synthetic case yet
HOT209(0x08A6FC50u, func_08A6FC50, Word);
// HOT209(0x08A83960u, func_08A83960, Word);  // no comparable synthetic case yet
// HOT209(0x08A83A10u, func_08A83A10, Word);  // no comparable synthetic case yet
// HOT209(0x08A83B70u, func_08A83B70, Word);  // no comparable synthetic case yet
// HOT209(0x08A840F4u, func_08A840F4, Word);  // no comparable synthetic case yet
HOT209(0x08ABA264u, func_08ABA264, Word);
HOT209(0x08AC223Cu, func_08AC223C, Word);
// HOT209(0x08AC7548u, func_08AC7548, Word);  // no comparable synthetic case yet
HOT209(0x08AC76E8u, func_08AC76E8, Word);
HOT209(0x08AD6950u, func_08AD6950, Word);
HOT209(0x08AE21E8u, func_08AE21E8, Word);
HOT209(0x08AE942Cu, func_08AE942C, Word);
HOT209(0x08B057F0u, func_08B057F0, Word);
HOT209(0x08B0AC14u, func_08B0AC14, Word);
HOT209(0x08B0F840u, func_08B0F840, Word);
HOT209(0x08B272D4u, func_08B272D4, Word);
HOT209(0x08B2BDB8u, func_08B2BDB8, Word);
HOT209(0x08B40FD4u, func_08B40FD4, Word);
// HOT209(0x08B471FCu, func_08B471FC, Word);  // no comparable synthetic case yet
HOT209(0x08B48258u, func_08B48258, Word);
HOT209(0x08B4BB74u, func_08B4BB74, Word);
HOT209(0x08B61010u, func_08B61010, Word);
HOT209(0x08BC1E90u, func_08BC1E90, Word);
HOT209(0x08BE3BD0u, func_08BE3BD0, Word);
// HOT209(0x08C20F98u, func_08C20F98, Word);  // no comparable synthetic case yet
HOT209(0x08C2268Cu, func_08C2268C, Word);
