// Hot batch 185: twenty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_185 {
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
s32 signed_half_at(psprecomp::Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Succeeds through `target(a1 + 0x22C)` when 0x08ACA4BC(a1) accepts a1, else v0 is the error code.
void checked_forward(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[2] = 0u;
    bool accepted = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) accepted = call(rt, ctx, 0x08ACA4BCu, {object}) != 0u;
    }
    if (accepted) {
        tail_call(ctx, target, {object + 0x22Cu});
        return;
    }
    ctx.gpr[2] = 0x80001000u;
}
// Release (0x08B61FC0) every non-null word of the 16-byte-stride range [a0, a1); v0 is the last word read or call result.
void release_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 cursor = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    while (cursor != end) {
        ctx.gpr[2] = word(rt, cursor);
        cursor += 0x10u;
        if (ctx.gpr[2] != 0u) call(rt, ctx, 0x08B61FC0u, {ctx.gpr[2]});
    }
}
// A lazily created global: nothing when either global word is set, else `0x08B1D7F0(a, b)` is stored at `second`.
void lazy_global(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first, u32 second, u32 a, u32 b) {
    ctx.gpr[2] = word(rt, first);
    if (ctx.gpr[2] == 0u) {
        ctx.gpr[2] = word(rt, second);
        if (ctx.gpr[2] == 0u) put(rt, second, call(rt, ctx, 0x08B1D7F0u, {a, b}));
    }
}

// Ask the virtual at `first` of the object; when it answers 0 ask the one at `second` and return its answer (else 1).
void try_virtuals(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first, u32 second) {
    const u32 self = ctx.gpr[4];
    u32 result = 1u;
    if (call_indirect(rt, ctx, word(rt, word(rt, self) + first), {self}) == 0u)
        result = call_indirect(rt, ctx, word(rt, word(rt, self) + second), {self});
    ctx.gpr[2] = result;
}
// Two sub-objects built with 0x08B1FD74 (the first at +0x2C, the second as the caller's tail call at +0xC).
void build_two_parts(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CDAB78u);
    put(rt, self + 0x2Cu, 0x08CDAC38u);
    call(rt, ctx, 0x08B1FD74u, {self + 0x2Cu});
    put(rt, self + 0xCu, 0x08CDAC48u);
    ctx.gpr[2] = 0x08CDAC48u;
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

// 0x08A8A888 and 0x08A82AF0: 0x08A76ACC with the caller's a0-a3, then the vtable word and the caller's a2 / a3 at +0x18 / +0x1C.
void construct_with_two_words(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 object = ctx.gpr[4];
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    ctx.gpr[18] = object;  // the callee sees s0-s2
    ctx.gpr[17] = second;
    ctx.gpr[16] = first;
    call_set(rt, ctx, 0x08A76ACCu, {object, ctx.gpr[5], first, second});
    put(rt, object + 0x18u, first);
    put(rt, object + 0x1Cu, second);
    put(rt, object, vtable);
    ctx.gpr[2] = vtable;
}

// 0x08BC30C4 and 0x08BC3074: an 8-byte block with `vtable` in its first word, its part at +4 made from the caller's a0 + 4 by `copy`.
void clone_into_new_block(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 copy) {
    const u32 source = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[17] = source;  // the callees see s0 and s1
    const u32 block = call_set(rt, ctx, 0x08B62344u, {8u});
    ctx.gpr[16] = block;
    put(rt, block, vtable);
    ctx.gpr[2] = vtable;
    call_set(rt, ctx, copy, {block + 4u, source + 4u});
    ctx.gpr[2] = block;
}

// 0x08C545EC and 0x08C5457C: the destructor of an object with parts at +0x24 and +0x1C (the last one by a tail call).
void destroy_two_parts(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[17] = self;  // the callees see s1
        put(rt, self, 0x08CDC298u);
        ctx.gpr[2] = 0x08CDC298u;
        call_set(rt, ctx, 0x08C78130u, {self});
        call_set(rt, ctx, 0x08B61708u, {self + 0x24u});
        put(rt, self, 0x08CDBDF0u);
        ctx.gpr[2] = 0x08CDBDF0u;
    }
    tail_call(ctx, 0x08B5D34Cu, {self + 0x1Cu});
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

u32 compare_with_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 absent) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    u32 result = absent;
    if (other != 0u) {
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, self) + 0xCu), {self});
        result = call(rt, ctx, 0x08B7B8C4u, {value, other}) == 0u ? 1u : 0u;
    }
    ctx.gpr[2] = result;
    return result;
}
u32 make_listener(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 factory, u32 vtable) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 1u;
    if (ctx.gpr[4] == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (ctx.gpr[5] == 0xFFFFu) {
            const u32 object = call(rt, ctx, factory);
            put(rt, object + 8u, call(rt, ctx, 0x08B9BF48u));
            put(rt, object + 4u, vtable);
            ctx.gpr[2] = vtable;
        }
    }
    return ctx.gpr[2];
}
void destroy_member_then_base(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 member_offset, u32 base) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + member_offset);
        put(rt, self, vtable);
        ctx.gpr[2] = vtable;
        if (member != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, member) + 4u), {member});
            put(rt, self + member_offset, 0u);
        }
    }
    tail_call(ctx, base, {self});
}
void func_08875D60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08875AD8u); G[17] = G[2]; G[2] = word(rt, G[16] + 4u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 8u); call_here(rt, ctx, G[3]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_088A9DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[5] <<= 5; put(rt, frame.at(0u), G[6]); put(rt, frame.at(4u), G[7]); G[2] = word(rt, G[4] + 8u); G[4] = frame.at(0u); G[16] = word(rt, G[2] + 0x32Cu); G[16] += G[5]; G[5] = G[16]; call_here(rt, ctx, 0x08BAD978u); G[4] = frame.at(4u); G[5] = G[16] + 0x10u; call_here(rt, ctx, 0x08BAD950u); G[2] = load8(G[16] + 0x1Cu); } G[16] = s0; }
void func_088B1418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[2] = 6u; G[3] = 0xFFFFFFFFu; G[5] = word(rt, G[4]); put(rt, frame.at(4u), G[2]); G[2] = 0x08CC3040u; put(rt, frame.at(0u), G[2]); G[8] = G[4]; G[4] = G[5]; put(rt, frame.at(8u), G[3]); G[6] = frame.at(0u); G[7] = word(rt, G[5]); G[2] = word(rt, G[7] + 0x30u); G[5] = word(rt, G[8] + 4u); call_here(rt, ctx, G[2]); } }
void func_088E47B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[4] = word(rt, G[4]) + 0x1C8u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17]); G[16] += G[4]; G[17] = sext(load8(G[16] + 0x4B0u), 8u); G[4] += 0x1C8u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08925C2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[3] = 0x268u; G[2] = word(rt, G[4] + 4u); G[6] = word(rt, G[4] + 0xCu); ctx.lo = G[2]; const std::uint64_t accumulator = (static_cast<std::uint64_t>(ctx.hi) << 32 | ctx.lo) + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[6])) * static_cast<std::int32_t>(G[3])); ctx.lo = static_cast<std::uint32_t>(accumulator); ctx.hi = static_cast<std::uint32_t>(accumulator >> 32); G[2] = ctx.lo; G[4] = word(rt, G[2] + 0x60u) + 4u; call_here(rt, ctx, 0x08B21590u); } G[2] -= 0x80u; ctx.fpr[0] = std::bit_cast<float>(G[2]); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(G[2])); G[1] = 0x3C000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]); }
void func_08938088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 4u); G[6] <<= 3; G[3] = word(rt, G[2] + 4u); G[6] += G[2]; G[4] = word(rt, G[6] + 0x10u); G[3] <<= 3; G[2] += 0x10u; G[2] += G[3]; G[2] += G[4]; G[3] = load16(G[2]); G[4] = G[5]; G[5] = G[2] + 2u; G[3] -= 1u; G[6] = G[3]; G[2] = G[7] - G[3]; if (G[3] == G[7]) jump(ctx, 0x08B36170u); }
void func_08993F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = 0x08CC89D0u; G[5] = 0x08CC8C28u; G[16] = G[4]; G[2] = word(rt, G[4] + 0x144u); put(rt, G[16], G[3]); G[4] = G[2]; put(rt, G[16] + 0x38u, G[5]); if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A0DD40u); }
void func_0899A490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = 0x08CCBBA8u; G[5] = 0x08CCBE00u; G[16] = G[4]; G[2] = word(rt, G[4] + 0x138u); put(rt, G[16], G[3]); G[4] = G[2]; put(rt, G[16] + 0x38u, G[5]); if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x089FC750u); }
// Adds the 64-bit result (v1:v0) of 0x08B6F37C to the 64-bit counter at self+0x108 (low) and +0x10C (high), after
// scaling f12 by 60.0f. self is a0 as it came in.
void func_089A8920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float sixty = std::bit_cast<float>(0x42700000u);
    ctx.fpr[0] = sixty;
    ctx.fpr[12] = psp_mul(ctx.fpr[12], sixty);
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08B6F37Cu);
    }
    const u32 low = word(rt, self + 0x108u);
    const u32 high = word(rt, self + 0x10Cu);
    const u32 sum = low + ctx.gpr[2];
    const u32 carry = sum < low ? 1u : 0u;
    put(rt, self + 0x108u, sum);
    put(rt, self + 0x10Cu, high + ctx.gpr[3] + carry);
}
// Stores 0x08CCA250 at self and the float pair the call received (f12 at self+0x24, f13 at self+0x28), after
// 0x08965984(self), which runs with f12 and f13 as they came in. Returns 0x08CCA250 in v0.
void func_089C3684(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float x = ctx.fpr[12];
    const float y = ctx.fpr[13];
    {
        GuestFrame frame(ctx, 0x20u);
        call_here(rt, ctx, 0x08965984u);
    }
    ctx.gpr[2] = 0x08CCA250u;
    put_float(rt, self + 0x28u, y);
    put(rt, self, ctx.gpr[2]);
    put_float(rt, self + 0x24u, x);
}
// func_089C3684 with other constants:
void func_089C3634(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float x = ctx.fpr[12];
    const float y = ctx.fpr[13];
    {
        GuestFrame frame(ctx, 0x20u);
        call_here(rt, ctx, 0x08965984u);
    }
    ctx.gpr[2] = 0x08CCA250u;
    put_float(rt, self + 0x28u, y);
    put(rt, self, ctx.gpr[2]);
    put_float(rt, self + 0x24u, x);
}
// Calls 0x08A5BA28(a1), then 0x089B8BAC and 0x089B8F30 with (self+0xE8, a1), then tail-jumps to 0x08A5B970(a1).
void func_08A003F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4] + 0xE8u; G[4] = G[5]; call_here(rt, ctx, 0x08A5BA28u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089B8BACu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089B8F30u); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5B970u); }
// Gets X = 0x08AC32A4(self), Y = 0x08AC3324(X), calls 0x08A97A6C(scratch, Y), then destroys self's object with 0x08A5BAD8
// (unless self is the scratch) and 0x08A5B9EC(scratch).
void func_08A205AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; call_here(rt, ctx, 0x08AC32A4u); G[4] = G[2]; call_here(rt, ctx, 0x08AC3324u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Gets Y = 0x08B325E0(0x08D69170), calls 0x08A97A6C(scratch, Y), then destroys self's object with 0x08A5BAD8
// (unless self is the scratch) and 0x08A5B9EC(scratch).
void func_08A2B6A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B325E0u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Gets Y = 0x08B31A64(0x08D69170), calls 0x08A97A6C(scratch, Y), then destroys self's object with 0x08A5BAD8
// (unless self is the scratch) and 0x08A5B9EC(scratch).
void func_08A2B8D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B31A64u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Calls 0x08B09A04 with the word at 0x08CF6648 and passes the byte at +6 of its result, with the frame's address, to 0x08A97A6C.
// Then 0x08A5BAD8(self, frame word) runs unless self is the frame's address, and 0x08A5B9EC(frame) closes it.
// Calls 0x08B31AB4(0x08D69170) and passes its result to 0x08A97A6C with the frame's address; then 0x08A5BAD8(self, frame word)
// unless self is the frame's address, and 0x08A5B9EC(frame).
// Calls 0x08B2E924(self) and 0x08A76AA0(frame); then the vtable slot +0xCC of self's vtable is called with (self, frame, 0, 0),
// and 0x08A5B9EC(frame) closes the frame.
// Calls 0x08A35088(self, second) and loads self's +0x1C object; when that is null 0x08A5BB7C(0x08CACEC8) runs. The object and
// second then tail-call 0x08A3A66C.
// Fills the object at +0x18 of self once: when self's +0x14 word is set and +0x18 is still 0, 0x08ABC990(+0x14 word, a1, +0x1C word,
// the float at +0x20, the byte at +0x24) is stored at +0x18 and the byte at +0x2C is cleared.
// Fills the object at +0x18 of self once: when self's +0x14 word is set and +0x18 is still 0, 0x08ABC9D0(+0x14 word, a1, +0x1C word,
// Calls 0x08A3D8B0 with the frame as its out pointer and reads the word it stored there; when that is 0, 0x08A5BB7C(0x08CAD8CC)
// runs. Then 0x08A5B9EC(frame) closes the frame and 0x08B0B120 is called with the word at +0x14 of that object.
void func_08A3D8F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A3D8B0u); G[4] = 0x08CAD8CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08B0B120u); } G[16] = s0; }
// When the count in a1 is positive: object = word(a2); a null object reaches 0x08A5BB7C(0x08CAED38); the virtual at +0x3C of
// object's vtable is called with object. Its result, or 0x3E8 when nothing was called, is the argument of the tail call to 0x08B2E2B8.
void func_08A4A350(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x3E8u; if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); G[4] = 0x08CAED38u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[4] = G[2]; } G[16] = s0; jump(ctx, 0x08B2E2B8u); }
// Sets the vtable 0x08CD2468 at self; calls 0x08C1F510 on self+0x18, 0x08A5B9EC on self+0x14 and 0x08A780B0 on self; then
// tail-calls 0x08A5BC54(self, 0x20, 4).
void func_08A612C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD2468u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x18u; call_here(rt, ctx, 0x08C1F510u); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x20u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
// 0x08A841A4: builds a stack record at sp and hands it to 0x08A83160(sp, a1, ~word(a0+0x18), ~word(a0+0x1C)); then releases
// the passed a1 when it is not the record itself (with the record's first word) and releases the record.
// 0x08A86F58: whether the object at a1's first word (checked non-null against 0x08CB18B4) has the same word at +0x14 as a0.
// 0x08AA8F38: the word of the table at 0x08CFF7D8 indexed by 0x08A71C1C(the word at +4 of a0) (checked non-null against 0x08CB30B0).
void func_08AA8F38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4] + 4u); G[4] = 0x08CB30B0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A71C1Cu); G[3] = high_half(0x08CFF7D8u); G[2] <<= 2; G[3] = 0x08CFF7D8u; G[2] += G[3]; G[2] = word(rt, G[2]); } G[16] = s0; }
// 0x08AB6F7C: passes the word at +0xC of a1 (checked non-null against 0x08CB4250) to 0x08AAECB0(a0, it) and returns a0.
void func_08AB6F7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = word(rt, G[5] + 0xCu); G[4] = 0x08CB4250u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08AAECB0u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AB7054: the same forwarding to 0x08AAE2D4.
void func_08AB7054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = word(rt, G[5] + 0xCu); G[4] = 0x08CB4250u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08AAE2D4u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Builds the two sub-objects of the object at a0: the one at +0x14 through 0x08B34888, then the one at +0x40 through
// 0x08B1FCD4 with the argument's +0x3C; tail-calls 0x08B34B24 with a0 = the +0x14 part.
void func_08B10C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x14u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = G[16] + 0x40u; G[5] = G[17] + 0x3Cu; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
// Builds the two sub-objects of the object at a0: the one at +4 through 0x08B344E0, then the one at +0x2C through
// 0x08B1FCD4 with the argument's +0x34; tail-calls 0x08B3457C with a0 = the +4 part.
void func_08B2235C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x4u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0x2Cu; G[5] = G[17] + 0x34u; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// Calls 0x08B104F8 on a1, then 0x08B33A24 on the word at a1+0x10; a negative result goes through 0x08B1830C and is
// stored at a1+4. Returns the first result.
void func_08B15360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; call_here(rt, ctx, 0x08B104F8u); G[4] = word(rt, G[17] + 0x10u); call_here(rt, ctx, 0x08B33A24u); G[16] = G[2]; G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) < 0) { call_here(rt, ctx, 0x08B1830Cu); put(rt, G[17] + 4u, G[2]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// 1 unless 0x08B319FC(a0) answers 3; then 1 when the word at +0x18 is positive, else 0. That word is made once, through
// 0x08B318E4(0x2C00), when it is still zero.
void func_08B31A64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B319FCu); G[3] = 3u; G[4] = 1u; if (G[2] == G[3]) { G[2] = word(rt, G[16] + 0x18u); G[4] = 0x2C00u; if (G[2] == 0u) { call_here(rt, ctx, 0x08B318E4u); put(rt, G[16] + 0x18u, G[2]); } G[4] = static_cast<std::int32_t>(G[2]) > 0 ? 1u : 0u; } G[2] = G[4]; } G[16] = s0; }
// Stores `vtable` at a0 and, when the object at a0 + 8 exists, calls its virtual at +4 with that object in a0 (v1 = its vtable);
// then a0 = the first object, s0/s1 are restored and the code tail-jumps to 0x08B5C280.
void set_vtable_then_child(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[17] = self;
        ctx.gpr[2] = vtable;
        ctx.gpr[4] = word(rt, self + 8u);
        put(rt, self, vtable);
        if (ctx.gpr[4] != 0u) {
            ctx.gpr[3] = word(rt, ctx.gpr[4]);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 4u);
            call_here(rt, ctx, ctx.gpr[2]);
        }
        ctx.gpr[4] = ctx.gpr[17];
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    jump(ctx, 0x08B5C280u);
}
// Stores vtable 0x08CDB800u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
void func_08B60A30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_vtable_then_child(rt, ctx, 0x08CDB800u); }
// Stores vtable 0x08CDB800u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
void func_08B60A94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_vtable_then_child(rt, ctx, 0x08CDB800u); }
// Stores vtable 0x08CDB838u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
void func_08B60B64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_vtable_then_child(rt, ctx, 0x08CDB838u); }
// Stores vtable 0x08CDB838u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
void func_08B60BC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_vtable_then_child(rt, ctx, 0x08CDB838u); }
// Stores vtable 0x08CDB798u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
void func_08B60EDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_vtable_then_child(rt, ctx, 0x08CDB798u); }
// Stores vtable 0x08CDB798u at a0 and calls the virtual at +4 of the object at a0 + 8, when it exists; then tail-jumps to 0x08B5C280.
void func_08B60F40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_vtable_then_child(rt, ctx, 0x08CDB798u); }
// Copies the 8-byte records of [a0, a1) to the cursor in a2 (two words each; a non-null second word's target gets its word
// incremented); the cursor advances 8 per record. v0 = v1 = the cursor after the loop, a2 = the last record copied, a0 = a1.
void func_08BA7EE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[6]; if (G[4] != G[5]) { do { G[6] = G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); put(rt, G[3], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[3] + 4u, G[2]); if (G[2] != 0u) { G[4] = G[2] + 4u; G[2] = word(rt, G[4]) + 1u; put(rt, G[4], G[2]); G[2] = 1u; } } G[4] = G[6] + 8u; G[3] += 8u; } while (G[4] != G[5]); } G[2] = G[3]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BA8114(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BA8164(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BC099C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// For each 4-byte element from a0 up to a1, calls 0x08A6A23C(element, a2). s2 keeps a2 for every call.
void func_08C24F48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; if (G[5] != G[4]) { G[16] = G[4]; do { G[5] = G[18]; call_here(rt, ctx, 0x08A6A23Cu); G[4] = G[16] + 0x4u; G[16] = G[4]; } while (G[17] != G[4]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Releases (0x08B61FC0) every non-null word of the 16-byte-stride range [a0, a1). a0 is left as the last word read.
void func_08C50744(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; while (G[16] != G[17]) { G[2] = word(rt, G[16]); G[16] += 0x10u; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); } } G[16] = s0; G[17] = s1; }
// Copies the two words at a1 and the two at a2 into the frame (a1 copy at sp+0x10, a2 copy at sp+8), then calls 0x08C6AC7C with
// a1 = sp+0x10 and a2 = sp+8. s0 and s1 are saved but unused.
void func_08C6B8AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); G[11] = word(rt, G[6]); G[2] = word(rt, G[5] + 4u); G[3] = word(rt, G[5]); G[10] = word(rt, G[6] + 4u); G[5] = frame.at(0x10u); G[6] = frame.at(8u); put(rt, frame.at(0x14u), G[2]); put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0xCu), G[10]); put(rt, frame.at(8u), G[11]); call_here(rt, ctx, 0x08C6AC7Cu); } }
// Copies the two words at a1 and the two at a2 into the frame (a1 copy at sp+0x10, a2 copy at sp+8), then calls 0x08C6B8FC with
// a1 = sp+0x10 and a2 = sp+8. s0 and s1 are saved but unused.
void func_08C6C51C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); G[11] = word(rt, G[6]); G[2] = word(rt, G[5] + 4u); G[3] = word(rt, G[5]); G[10] = word(rt, G[6] + 4u); G[5] = frame.at(0x10u); G[6] = frame.at(8u); put(rt, frame.at(0x14u), G[2]); put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0xCu), G[10]); put(rt, frame.at(8u), G[11]); call_here(rt, ctx, 0x08C6B8FCu); } }
// Copies the two words at a1 and the two at a2 into the frame (a1 copy at sp+0x10, a2 copy at sp+8), then calls 0x08C6C56C with
// a1 = sp+0x10 and a2 = sp+8. s0 and s1 are saved but unused.
void func_08C6D258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); G[11] = word(rt, G[6]); G[2] = word(rt, G[5] + 4u); G[3] = word(rt, G[5]); G[10] = word(rt, G[6] + 4u); G[5] = frame.at(0x10u); G[6] = frame.at(8u); put(rt, frame.at(0x14u), G[2]); put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0xCu), G[10]); put(rt, frame.at(8u), G[11]); call_here(rt, ctx, 0x08C6C56Cu); } }
// 0x08C6E03C: forwards two pairs of words — {a1[0], a1[4]} at sp+0x10 and {a2[0], a2[4]} at sp+8 — to 0x08C6D2A8 as
// its second and third arguments; a0 is kept. v0 / v1 / f0 are that call's.
void func_08C6E03C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); G[11] = word(rt, G[6]); G[2] = word(rt, G[5] + 4u); G[3] = word(rt, G[5]); G[10] = word(rt, G[6] + 4u); G[5] = frame.at(0x10u); G[6] = frame.at(8u); put(rt, frame.at(0x14u), G[2]); put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0xCu), G[10]); put(rt, frame.at(8u), G[11]); call_here(rt, ctx, 0x08C6D2A8u); } }
// 0x08C751C8: 0x08C74B68(a0, a1 - *a0, a2 - a1, 0); then stores -1 before the new *a0 and returns the new *a0 plus that offset.
void func_08C751C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5] - G[2]; G[6] -= G[5]; G[5] = G[16]; G[17] = G[4]; G[7] = 0u; call_here(rt, ctx, 0x08C74B68u); G[3] = 0xFFFFFFFFu; G[2] = word(rt, G[17]); put(rt, G[2] - 4u, G[3]); G[2] += G[16]; } G[16] = s0; G[17] = s1; }
// 0x08C75218: like func_08C751C8 but with the length argument fixed at 1: 0x08C74B68(a0, a1 - *a0, 1, 0).
void func_08C75218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5] - G[2]; G[6] = 1u; G[5] = G[16]; G[17] = G[4]; G[7] = 0u; call_here(rt, ctx, 0x08C74B68u); G[3] = 0xFFFFFFFFu; G[2] = word(rt, G[17]); put(rt, G[2] - 4u, G[3]); G[2] += G[16]; } G[16] = s0; G[17] = s1; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_185
} // namespace gt::game

#define HOT185(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_185::name, gt::ReturnKind::kind)
// HOT185(0x08875D60u, func_08875D60, Word);  // a synthetic case mismatched: to fix
// HOT185(0x088A9DF8u, func_088A9DF8, Word);  // no comparable synthetic case yet
// HOT185(0x088B1418u, func_088B1418, Word);  // no comparable synthetic case yet
// HOT185(0x088E47B4u, func_088E47B4, Word);  // no comparable synthetic case yet
// HOT185(0x08925C2Cu, func_08925C2C, Float);  // no comparable synthetic case yet
// HOT185(0x08938088u, func_08938088, Word);  // no comparable synthetic case yet
// HOT185(0x08993F1Cu, func_08993F1C, Word);  // no comparable synthetic case yet
// HOT185(0x0899A490u, func_0899A490, Word);  // no comparable synthetic case yet
HOT185(0x089A8920u, func_089A8920, Word);
HOT185(0x089C3684u, func_089C3684, Word);
HOT185(0x089C3634u, func_089C3634, Word);
// HOT185(0x08A003F8u, func_08A003F8, Word);  // no comparable synthetic case yet
// HOT185(0x08A205ACu, func_08A205AC, Word);  // no comparable synthetic case yet
// HOT185(0x08A2B6A4u, func_08A2B6A4, Word);  // no comparable synthetic case yet
// HOT185(0x08A2B8D8u, func_08A2B8D8, Word);  // no comparable synthetic case yet
// HOT185(0x08A3D8F0u, func_08A3D8F0, Word);  // no comparable synthetic case yet
// HOT185(0x08A4A350u, func_08A4A350, Word);  // no comparable synthetic case yet
// HOT185(0x08A612C0u, func_08A612C0, Word);  // no comparable synthetic case yet
// HOT185(0x08AA8F38u, func_08AA8F38, Word);  // no comparable synthetic case yet
// HOT185(0x08AB6F7Cu, func_08AB6F7C, Word);  // no comparable synthetic case yet
// HOT185(0x08AB7054u, func_08AB7054, Word);  // no comparable synthetic case yet
// HOT185(0x08B10C74u, func_08B10C74, Word);  // no comparable synthetic case yet
// HOT185(0x08B2235Cu, func_08B2235C, Word);  // no comparable synthetic case yet
// HOT185(0x08B15360u, func_08B15360, Word);  // no comparable synthetic case yet
// HOT185(0x08B31A64u, func_08B31A64, Word);  // no comparable synthetic case yet
HOT185(0x08B60A30u, func_08B60A30, Word);
HOT185(0x08B60A94u, func_08B60A94, Word);
HOT185(0x08B60B64u, func_08B60B64, Word);
HOT185(0x08B60BC8u, func_08B60BC8, Word);
HOT185(0x08B60EDCu, func_08B60EDC, Word);
HOT185(0x08B60F40u, func_08B60F40, Word);
// HOT185(0x08BA7EE4u, func_08BA7EE4, Word);  // no comparable synthetic case yet
// HOT185(0x08BA8114u, func_08BA8114, Word);  // no comparable synthetic case yet
// HOT185(0x08BA8164u, func_08BA8164, Word);  // no comparable synthetic case yet
// HOT185(0x08BC099Cu, func_08BC099C, Word);  // no comparable synthetic case yet
// HOT185(0x08C24F48u, func_08C24F48, Word);  // no comparable synthetic case yet
// HOT185(0x08C50744u, func_08C50744, Word);  // no comparable synthetic case yet
// HOT185(0x08C6B8ACu, func_08C6B8AC, Word);  // no comparable synthetic case yet
// HOT185(0x08C6C51Cu, func_08C6C51C, Word);  // no comparable synthetic case yet
// HOT185(0x08C6D258u, func_08C6D258, Word);  // no comparable synthetic case yet
// HOT185(0x08C6E03Cu, func_08C6E03C, Word);  // no comparable synthetic case yet
// HOT185(0x08C751C8u, func_08C751C8, Word);  // no comparable synthetic case yet
// HOT185(0x08C75218u, func_08C75218, Word);  // no comparable synthetic case yet
