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

void func_088246C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBD458u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x30u});
    call(rt, ctx, 0x0885C5C0u, {block});
    put(rt, self + 0x14u, block);
}
void func_08886A60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x0887E1E0u, {self});
    put(rt, self, 0x08CC16E8u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x320u});
    call(rt, ctx, 0x08886814u, {block});
    put(rt, self + 0xCu, block);
}
void func_0882AF64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 object = word(rt, ctx.gpr[7]);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
        put(rt, 0x08CE0A00u, value);
    }
}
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
void func_0886A950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { compare_with_virtual(rt, ctx, 0u); }
void func_0886AE8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { compare_with_virtual(rt, ctx, 1u); }
void func_088811F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x38u, word(rt, self + 0x38u) & ~3u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x20u, 0x08CC13C0u);
    for (const u32 offset : {0x0u, 0x4u, 0x8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u}) put(rt, self + offset, 0u);
    ctx.gpr[2] = 0x08CC13C0u;
}
// func_088811F8 with other constants:
void func_088811A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x38u, word(rt, self + 0x38u) & ~3u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x20u, 0x08CC13C0u);
    for (const u32 offset : {0x0u, 0x4u, 0x8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u}) put(rt, self + offset, 0u);
    ctx.gpr[2] = 0x08CC13C0u;
}
void func_08885558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 found = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        found = call(rt, ctx, 0x0886A9A0u, {word(rt, self + 4u), 5u});
    }
    if (found != 0u) tail_call(ctx, 0x0886F8ECu, {found, self});
}
void func_08894A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    const u32 pair = frame.at(0x0u);
    call(rt, ctx, 0x088F8914u, {self, flag});
    put(rt, pair, word(rt, self + 0x54u));
    put(rt, pair + 4u, word(rt, self + 0x58u));
    call(rt, ctx, 0x088B13CCu, {pair, flag});
}
void func_088B6698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 first = byte_at(rt, key);
    u32 result = table + 0x90u;
    if (first != 0xFFu) result = table + 0xA4u + first * 0x48u + (byte_at(rt, key + 1u) << 3);
    else if ((half_at(rt, key) ^ 0x1FFu) != 0u) result = table + 0x88u;
    ctx.gpr[2] = result;
}
void func_088C5658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 destination = ctx.gpr[6];
    put(rt, destination, call(rt, ctx, 0x088C547Cu));
    put(rt, destination + 4u, call(rt, ctx, 0x088C5494u, {ctx.gpr[4], ctx.gpr[5]}));
}
void func_088CD5DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    for (u32 index = 0u; index != 0x24u; ++index) call(rt, ctx, 0x088CD2FCu, {self, index});
}
void func_088D6A50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 entry = word(rt, table + 0x598u) + (index << 3);
    const u32 first = half_at(rt, source), second = half_at(rt, source + 2u), third = half_at(rt, source + 4u), fourth = half_at(rt, source + 6u);
    set_half(rt, entry, first);
    set_half(rt, entry + 2u, second);
    set_half(rt, entry + 4u, third);
    set_half(rt, entry + 6u, fourth);
    set_byte(rt, entry, 0u);
    ctx.gpr[2] = entry;
    const u32 listener = word(rt, table + 0x640u);
    if (listener != 0u) tail_call(ctx, 0x088E4B6Cu, {listener, index, entry});
}
void func_088DB4A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 listener = word(rt, self + 0x640u);
    ctx.gpr[2] = listener;
    if (listener != 0u && call(rt, ctx, 0x088E50F4u, {listener, argument}) != 0u) {
        const u32 owner = word(rt, self + 0x130u);
        ctx.gpr[2] = owner;
        set_byte(rt, owner + 0x1Au, argument);
    }
}
void func_088EB30C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    u32 result = 0u;
    if (call(rt, ctx, 0x088EB300u, {self}) != 0u) {
        const u32 object = word(rt, self + 0x538u);
        result = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xA4u), {object}) != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = result;
}
void func_088ECEEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x110u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    const u32 message = frame.at(0x0u);
    set_byte(rt, message + 1u, byte_at(rt, source));
    set_byte(rt, message, ctx.gpr[5]);
    set_byte(rt, message + 2u, ctx.gpr[7]);
    set_byte(rt, message + 3u, 1u);
    const u32 object = word(rt, self + 0x538u);
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xF4u), {object, 2u, byte_at(rt, source + 2u), 9u, message, 0xF4u});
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
void func_088F29EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_listener(rt, ctx, 0x08BB9194u, 0x08CA0B70u); }
void func_088F4104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_listener(rt, ctx, 0x08BB9194u, 0x08CA0B88u); }
void func_089062A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_listener(rt, ctx, 0x08BBD4A4u, 0x08CA1660u); }
void func_08905A94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08905A18u, {word(rt, self + 0x48u)});
    }
    if (flag != 0u) tail_call(ctx, 0x089059D4u, {self});
}
void func_08911130(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 destination = ctx.gpr[4] + 0x8Cu;
    const u32 source = call(rt, ctx, 0x08ABB924u, {0x08CA18D8u});
    if (source != 0u) {
        const u32 first = word(rt, source + 4u);
        const u32 flag = byte_at(rt, source + 0xDu);
        const u32 second = word(rt, source + 8u);
        put(rt, destination + 4u, first);
        set_byte(rt, destination + 0xDu, flag);
        put(rt, destination + 8u, second);
        ctx.gpr[2] = flag;
    }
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
void func_0891A5B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_member_then_base(rt, ctx, 0x08CC5BF0u, 0x1F8u, 0x08925FF8u); }
void func_0891A724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_member_then_base(rt, ctx, 0x08CC5C48u, 0x1F8u, 0x08925FF8u); }
void func_0892629C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_member_then_base(rt, ctx, 0x08CC6110u, 4u, 0x08B64654u); }
void func_08940BA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    for (u32 index = 0u; index != 4u; ++index) call(rt, ctx, 0x08940A98u, {self, index});
}
void func_08949A18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    if (call(rt, ctx, 0x089499F8u, {self}) != 0u) {
        ctx.gpr[2] = byte_at(rt, self + 0x3Cu);
        if (ctx.gpr[2] == 0u) {
            const u32 limit = byte_at(rt, 0x08CDE092u);
            ctx.gpr[2] = byte_at(rt, self + 0x28u) < limit ? 1u : 0u;
            if (ctx.gpr[2] != 0u) set_byte(rt, self + 0x3Cu, limit);
        }
    }
}
void func_089798C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 destination = ctx.gpr[4] + ctx.gpr[5] * 4u + 0x19Cu;
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A76AACu, {slot, 0x08CF6ED8u});
    if (destination != slot) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_0898944C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 name = word(rt, ctx.gpr[5] + 0x1E0u);
    if (name == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA39B4u});
    call(rt, ctx, 0x089CBFE4u, {self, name});
    ctx.gpr[2] = self;
}
void func_08996200(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kLock = 0x08CF4598u;
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {kLock});
        const u32 flags = (word(rt, self + 0x12Cu) & ~0x18u) | ((mode & 3u) << 3);
        ctx.gpr[2] = flags;
        put(rt, self + 0x12Cu, flags);
    }
    tail_call(ctx, 0x08B3457Cu, {kLock});
}
void func_0899639C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kLock = 0x08CF4598u;
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08B344E0u, {kLock});
    const u32 flags = word(rt, self + 0x12Cu);
    call(rt, ctx, 0x08B3457Cu, {kLock});
    ctx.gpr[2] = (flags >> 3) & 3u;
}
void func_089A2FCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        block = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
        ctx.gpr[2] = block + 8u;
        if (block + 8u != 0u) put(rt, block + 8u, argument);
    }
    tail_call(ctx, 0x08B5C078u, {block, self + 0x13Cu});
}
void func_089A5360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = word(rt, self + 0x138u) & 1u;
    if (ctx.gpr[2] == 0u) {
        call(rt, ctx, 0x089A5314u, {self});
        call(rt, ctx, 0x089A30D4u, {self});
        call(rt, ctx, 0x089A4DB8u, {self});
        ctx.gpr[2] = word(rt, self + 0x138u) | 1u;
        put(rt, self + 0x138u, ctx.gpr[2]);
    }
}
void func_089CC7A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kLock = 0x08CF4F40u;
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {kLock});
        call(rt, ctx, 0x08B864ECu, {self + 0x14u, argument});
    }
    tail_call(ctx, 0x08B3457Cu, {kLock});
}
void func_089CF7C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 result = 0u;
    if (call(rt, ctx, 0x089CE03Cu, {self, argument}) != 0u) {
        const u32 found = call(rt, ctx, 0x089CEFE8u, {self, argument});
        result = static_cast<u32>(signed_half_at(rt, found + 0x20u));
    }
    ctx.gpr[2] = result;
}
void func_089D7530(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 text = frame.at(0x0u);
    call(rt, ctx, 0x08B20920u, {text, 0x08C8CFD8u});
    put(rt, self + 8u, call(rt, ctx, 0x08B20A54u, {text, word(rt, source), 0u}));
}
void func_08875D60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08875AD8u); G[17] = G[2]; G[2] = word(rt, G[16] + 4u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 8u); call_here(rt, ctx, G[3]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_088A9DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[5] <<= 5; put(rt, frame.at(0u), G[6]); put(rt, frame.at(4u), G[7]); G[2] = word(rt, G[4] + 8u); G[4] = frame.at(0u); G[16] = word(rt, G[2] + 0x32Cu); G[16] += G[5]; G[5] = G[16]; call_here(rt, ctx, 0x08BAD978u); G[4] = frame.at(4u); G[5] = G[16] + 0x10u; call_here(rt, ctx, 0x08BAD950u); G[2] = load8(G[16] + 0x1Cu); } G[16] = s0; }
void func_088B1418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[2] = 6u; G[3] = 0xFFFFFFFFu; G[5] = word(rt, G[4]); put(rt, frame.at(4u), G[2]); G[2] = 0x08CC3040u; put(rt, frame.at(0u), G[2]); G[8] = G[4]; G[4] = G[5]; put(rt, frame.at(8u), G[3]); G[6] = frame.at(0u); G[7] = word(rt, G[5]); G[2] = word(rt, G[7] + 0x30u); G[5] = word(rt, G[8] + 4u); call_here(rt, ctx, G[2]); } }
// Reads the halfword at a0+0x68: v0 = bits 8-14 (`ext`), v1 = the low byte; f0 = ((high / 2) + (low / 256) - 1) * 2 * f12.
void func_088BB5EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 half = half_at(rt, ctx.gpr[4] + 0x68u);
    const u32 low = half & 0xFFu;
    const u32 high = (half >> 8) & 127u;
    const float scaled_high = psp_mul(static_cast<float>(static_cast<s32>(high)), std::bit_cast<float>(0x3C000000u));
    const float scaled_low = psp_mul(static_cast<float>(static_cast<s32>(low)), std::bit_cast<float>(0x3B800000u));
    const float centred = (scaled_high + scaled_low) - 1.0f;
    ctx.fpr[0] = psp_mul(centred + centred, ctx.fpr[12]);
    ctx.gpr[2] = high;
    ctx.gpr[3] = low;
}
// Calls 0x088C49F0(a0) and returns 0.01 * byte 0 of table entry (v0 + 4 * byte at 0x96 of the record at +0x18), as a float.
void func_088C4A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0u}});
        ctx.gpr[16] = self;
        call_here(rt, ctx, 0x088C49F0u);
        ctx.gpr[4] = word(rt, ctx.gpr[16] + 0x18u);
    }
    const u32 index = (byte_at(rt, ctx.gpr[4] + 0x96u) << 2) + ctx.gpr[2];
    const u32 value = byte_at(rt, index + 0u);
    ctx.gpr[3] = value;
    ctx.fpr[0] = psp_mul(static_cast<float>(static_cast<s32>(value)), std::bit_cast<float>(0x3C23D70Au));
}
// Calls 0x088C49F0(a0) and returns 0.01 * byte 1 of table entry (v0 + 4 * byte at 0x96 of the record at +0x18), as a float.
void func_088C4A90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0u}});
        ctx.gpr[16] = self;
        call_here(rt, ctx, 0x088C49F0u);
        ctx.gpr[4] = word(rt, ctx.gpr[16] + 0x18u);
    }
    const u32 index = (byte_at(rt, ctx.gpr[4] + 0x96u) << 2) + ctx.gpr[2];
    const u32 value = byte_at(rt, index + 1u);
    ctx.gpr[3] = value;
    ctx.fpr[0] = psp_mul(static_cast<float>(static_cast<s32>(value)), std::bit_cast<float>(0x3C23D70Au));
}
// Calls 0x088C49F0(a0) and returns 0.01 * byte 2 of table entry (v0 + 4 * byte at 0x96 of the record at +0x18), as a float.
void func_088C4AE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0u}});
        ctx.gpr[16] = self;
        call_here(rt, ctx, 0x088C49F0u);
        ctx.gpr[4] = word(rt, ctx.gpr[16] + 0x18u);
    }
    const u32 index = (byte_at(rt, ctx.gpr[4] + 0x96u) << 2) + ctx.gpr[2];
    const u32 value = byte_at(rt, index + 2u);
    ctx.gpr[3] = value;
    ctx.fpr[0] = psp_mul(static_cast<float>(static_cast<s32>(value)), std::bit_cast<float>(0x3C23D70Au));
}
// Divides the value of 0x088CEF88 by f20, then by 0.2f. f20 is the float at +0x13C when the word at +0x12C is below 2, else
// the float at +0xE8; the caller's f20 is saved in the frame and restored.
void func_088CEF98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float saved_f20 = ctx.fpr[20];
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0x10u), bits_of(saved_f20));
        const bool short_mode = static_cast<s32>(word(rt, ctx.gpr[4] + 0x12Cu)) < 2;
        ctx.fpr[20] = short_mode ? float_at(rt, ctx.gpr[4] + 0x13Cu) : float_at(rt, ctx.gpr[4] + 0xE8u);
        call_here(rt, ctx, 0x088CEF88u);
        const float ratio = ctx.fpr[0] / ctx.fpr[20];
        ctx.fpr[0] = ratio / std::bit_cast<float>(0x3E4CCCCDu);
    }
    ctx.fpr[20] = saved_f20;
}
// Returns 0 unless the word at a0+0x14 is set and the byte at a0+0x1E is not. Then 0x088FE518(a0+0x14) gives the result: a non-zero
// result is tail-called into 0x088FB028 with it as a0, and a zero result returns 0 in v0 and f0.
void func_088DA460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[2] = self;
        ctx.gpr[4] = word(rt, self + 0x14u);
        ctx.fpr[0] = 0.0f;
        if (ctx.gpr[4] != 0u) {
            ctx.gpr[2] = byte_at(rt, self + 0x1Eu);
            if (ctx.gpr[2] != 0u) {
                call_here(rt, ctx, 0x088FE518u);
                ctx.gpr[4] = ctx.gpr[2];
                if (ctx.gpr[2] != 0u) tail = true;
                else ctx.fpr[0] = 0.0f;
            }
        }
    }
    if (tail) jump(ctx, 0x088FB028u);
}
void func_088E47B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[4] = word(rt, G[4]) + 0x1C8u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17]); G[16] += G[4]; G[17] = sext(load8(G[16] + 0x4B0u), 8u); G[4] += 0x1C8u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Reorders the six floats at a1+0x18..0x2C (+0x18 <- +0x24, +0x1C <- +0x28, +0x20 <- +0x2C, +0x24 <- +0x18, +0x28 <- +0x1C,
// +0x2C <- +0x20), sets a2 = 0x08C8A2A0 + (a3 << 5), a3 = t0 = the old a2 and t1 = 4, then tail-jumps into 0x088F2F90.
void func_088F3254(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[5];
    const float at_18 = float_at(rt, record + 0x18u);
    const float at_1c = float_at(rt, record + 0x1Cu);
    const float at_20 = float_at(rt, record + 0x20u);
    const float at_24 = float_at(rt, record + 0x24u);
    const float at_28 = float_at(rt, record + 0x28u);
    const float at_2c = float_at(rt, record + 0x2Cu);
    const u32 old_a2 = ctx.gpr[6];
    const u32 stride = ctx.gpr[7] << 5;
    ctx.gpr[3] = stride;
    ctx.gpr[7] = old_a2;
    ctx.gpr[6] = stride + 0x08C8A2A0u;
    ctx.gpr[8] = old_a2;
    ctx.gpr[9] = 4u;
    put_float(rt, record + 0x2Cu, at_20);
    put_float(rt, record + 0x18u, at_24);
    put_float(rt, record + 0x1Cu, at_28);
    put_float(rt, record + 0x20u, at_2c);
    put_float(rt, record + 0x24u, at_18);
    put_float(rt, record + 0x28u, at_1c);
    jump(ctx, 0x088F2F90u);
}
// Dispatch through the 8-byte entry 0x08CDD794 + 8 * (byte at a0+0x100): a zero first word returns; else the first word is the
// target, unless the second word's bit 0 is set: then a0 moves by (second word >> 1) and the target is the word at (the word
// at the new a0) + target. Tail-jumps to the target.
void func_088F7440(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kTable = 0x08CDD794u;
    const u32 entry = kTable + (byte_at(rt, ctx.gpr[4] + 0x100u) << 3);
    ctx.gpr[2] = kTable;
    ctx.gpr[6] &= 0xFFu;
    u32 destination = word(rt, entry);
    const u32 flags = word(rt, entry + 4u);
    ctx.gpr[25] = destination;
    ctx.gpr[3] = flags;
    if (destination == 0u) return;
    ctx.gpr[8] = sra(flags, 1u);
    ctx.gpr[3] = flags & 1u;
    ctx.gpr[4] += ctx.gpr[8];
    if (ctx.gpr[3] != 0u) {
        ctx.gpr[2] = word(rt, ctx.gpr[4]) + destination;
        destination = word(rt, ctx.gpr[2]);
        ctx.gpr[25] = destination;
    }
    jump(ctx, destination);
}
void func_08925C2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[3] = 0x268u; G[2] = word(rt, G[4] + 4u); G[6] = word(rt, G[4] + 0xCu); ctx.lo = G[2]; const std::uint64_t accumulator = (static_cast<std::uint64_t>(ctx.hi) << 32 | ctx.lo) + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[6])) * static_cast<std::int32_t>(G[3])); ctx.lo = static_cast<std::uint32_t>(accumulator); ctx.hi = static_cast<std::uint32_t>(accumulator >> 32); G[2] = ctx.lo; G[4] = word(rt, G[2] + 0x60u) + 4u; call_here(rt, ctx, 0x08B21590u); } G[2] -= 0x80u; ctx.fpr[0] = std::bit_cast<float>(G[2]); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(G[2])); G[1] = 0x3C000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]); }
void func_08938088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 4u); G[6] <<= 3; G[3] = word(rt, G[2] + 4u); G[6] += G[2]; G[4] = word(rt, G[6] + 0x10u); G[3] <<= 3; G[2] += 0x10u; G[2] += G[3]; G[2] += G[4]; G[3] = load16(G[2]); G[4] = G[5]; G[5] = G[2] + 2u; G[3] -= 1u; G[6] = G[3]; G[2] = G[7] - G[3]; if (G[3] == G[7]) jump(ctx, 0x08B36170u); }
// Calls 0x0893C780(a0, 0) for the buffer it returns, then writes three floats of the record at a0+8: +0 <- +0x10,
// +4 <- +0x18 + 0.5, +8 <- -(+0x14). s0 holds the record during the call and is restored.
void func_0893E0A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0u}});
    const u32 record = word(rt, ctx.gpr[4] + 8u);
    ctx.gpr[16] = record;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x0893C780u);
    ctx.fpr[0] = std::bit_cast<float>(0x3F000000u);
    const float negated = -float_at(rt, record + 0x14u);
    const float shifted = float_at(rt, record + 0x18u) + ctx.fpr[0];
    put_float(rt, ctx.gpr[2], float_at(rt, record + 0x10u));
    put_float(rt, ctx.gpr[2] + 8u, negated);
    put_float(rt, ctx.gpr[2] + 4u, shifted);
}
void func_089401AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[1] = 0x40855556u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[13] = ctx.fpr[0] - ctx.fpr[13]; ctx.fpr[1] = 0.0f; ctx.fpr[13] = ctx.fpr[13] / ctx.fpr[0]; if (!(ctx.fpr[13] < ctx.fpr[1])) { G[1] = 0x3E99999Au; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = psp_mul(ctx.fpr[13], ctx.fpr[0]); } G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[12]); ctx.fpr[0] = ctx.fpr[1] + ctx.fpr[0]; }
void func_08952550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[1] = 0x40747645u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[12], ctx.fpr[0]); G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); G[1] = 0xBF800000u; ctx.fpr[2] = std::bit_cast<float>(G[1]); if (ctx.fpr[1] < ctx.fpr[0]) { ctx.fpr[0] = ctx.fpr[1]; return; } if (ctx.fpr[0] < ctx.fpr[2]) ctx.fpr[0] = ctx.fpr[2]; }
// Calls 0x0896A35C(a0, 0, 0, 0, t0 = the frame's slot); f0 = this+0xC0 / that slot when the slot is positive, else 0.
void func_0896B700(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_set(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, frame.at(0u)});
    const float total = float_at(rt, frame.at(0u));
    ctx.fpr[0] = 0.0f;
    ctx.fpr[1] = total;
    if (ctx.fpr[0] < ctx.fpr[1]) ctx.fpr[0] = float_at(rt, self + 0xC0u) / ctx.fpr[1];
}
// Calls 0x0896A35C(a0, 0, 0, a3 = the frame's slot, 0); f0 = this+0xBC / that slot when the slot is positive, else 0.
void func_0896B97C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_set(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, frame.at(0u), 0u});
    const float total = float_at(rt, frame.at(0u));
    ctx.fpr[0] = 0.0f;
    ctx.fpr[1] = total;
    if (ctx.fpr[0] < ctx.fpr[1]) ctx.fpr[0] = float_at(rt, self + 0xBCu) / ctx.fpr[1];
}
void func_08993F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = 0x08CC89D0u; G[5] = 0x08CC8C28u; G[16] = G[4]; G[2] = word(rt, G[4] + 0x144u); put(rt, G[16], G[3]); G[4] = G[2]; put(rt, G[16] + 0x38u, G[5]); if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A0DD40u); }
void func_0899A490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = 0x08CCBBA8u; G[5] = 0x08CCBE00u; G[16] = G[4]; G[2] = word(rt, G[4] + 0x138u); put(rt, G[16], G[3]); G[4] = G[2]; put(rt, G[16] + 0x38u, G[5]); if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x089FC750u); }
// Calls 0x089952D8 on the word at a0+0x124 (0 gives f0 = 0). A non-zero result is passed to a second call on the same word, and
// f0 is the float at +0x18 of that result; a zero first result gives f0 = 0.
void func_089996B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    ctx.gpr[2] = word(rt, self + 0x124u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.fpr[0] = 0.0f;
    if (ctx.gpr[2] != 0u) {
        call_here(rt, ctx, 0x089952D8u);
        if (ctx.gpr[2] == 0u) {
            ctx.fpr[0] = 0.0f;
        } else {
            ctx.gpr[4] = word(rt, self + 0x124u);
            call_here(rt, ctx, 0x089952D8u);
            ctx.fpr[0] = float_at(rt, ctx.gpr[2] + 0x18u);
        }
    }
}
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
// Writes at a0 the point at a1 plus (1 - t) * pair / 2, with pair = (a1+8, a1+0xC) and t = f12, and t * pair at a0+8
// and a0+0xC. Returns a0. All loads happen before the stores, as in the original.
void func_089B30A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[5];
    const u32 out = ctx.gpr[4];
    const float t = ctx.fpr[12];
    const float pair_x = float_at(rt, base + 8u);
    const float pair_y = float_at(rt, base + 0xCu);
    const float point_x = float_at(rt, base);
    const float point_y = float_at(rt, base + 4u);
    const float half = std::bit_cast<float>(0x3F000000u);
    const float scaled_x = psp_mul(pair_x, t);
    const float scaled_y = psp_mul(pair_y, t);
    const float out_x = psp_mul(pair_x - scaled_x, half) + point_x;
    const float out_y = psp_mul(pair_y - scaled_y, half) + point_y;
    put_float(rt, out + 8u, scaled_x);
    put_float(rt, out + 0xCu, scaled_y);
    put_float(rt, out, out_x);
    put_float(rt, out + 4u, out_y);
    ctx.gpr[2] = out;
    ctx.fpr[0] = out_x;
    ctx.fpr[1] = out_y;
    ctx.fpr[2] = scaled_x;
    ctx.fpr[3] = half;
    ctx.fpr[4] = point_x;
    ctx.fpr[5] = point_y;
    ctx.fpr[12] = scaled_y;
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
// Calls 0x08B20920(scratch, 0x08C8D174), then 0x08B20A54(scratch, word at a1, 0), where scratch is the frame's first
// slot, and stores the second result at self+0x7C.
void func_089D86E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[5] = 0x08C8D174u; G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B20920u); G[4] = frame.at(0u); G[5] = word(rt, G[16]); G[6] = 0u; call_here(rt, ctx, 0x08B20A54u); put(rt, G[17] + 0x7Cu, G[2]); } G[16] = s0; G[17] = s1; }
// Calls 0x0896A35C(self, 0, 0, 0, out) to fill the float out, then returns out minus the integer sum of the
// signed halves at self+0x124 and self+0x126 (v0 = the sum, v1 = the +0x126 half).
void func_089E4E3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    float out = 0.0f;
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 0u;
        ctx.gpr[8] = frame.at(0u);
        call_here(rt, ctx, 0x0896A35Cu);
        out = float_at(rt, frame.at(0u));
    }
    const s32 hi = signed_half_at(rt, self + 0x126u);
    const s32 lo = signed_half_at(rt, self + 0x124u);
    const u32 sum = static_cast<u32>(lo + hi);
    const float whole = static_cast<float>(static_cast<std::int32_t>(sum));
    ctx.gpr[2] = sum;
    ctx.gpr[3] = static_cast<u32>(hi);
    ctx.fpr[1] = whole;
    ctx.fpr[0] = out - whole;
}
// Calls 0x0896A35C(self, 0, 0, out, 0) to fill the float out, then returns out minus the integer sum of the
// signed halves at self+0x120 and self+0x122 (v0 = the sum, v1 = the +0x122 half).
void func_089E56D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    float out = 0.0f;
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = frame.at(0u);
        ctx.gpr[8] = 0u;
        call_here(rt, ctx, 0x0896A35Cu);
        out = float_at(rt, frame.at(0u));
    }
    const s32 hi = signed_half_at(rt, self + 0x122u);
    const s32 lo = signed_half_at(rt, self + 0x120u);
    const u32 sum = static_cast<u32>(lo + hi);
    const float whole = static_cast<float>(static_cast<std::int32_t>(sum));
    ctx.gpr[2] = sum;
    ctx.gpr[3] = static_cast<u32>(hi);
    ctx.fpr[1] = whole;
    ctx.fpr[0] = out - whole;
}
// Stores a1 at self+0x78, then calls 0x08A06E14(self, a1) and 0x08A76F20(a1, v0). If the second result is nonzero,
// copies self+0x78 to self+0x9C and returns it in v0; otherwise v0 is that second result.
void func_089F6218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; put(rt, G[17] + 0x78u, G[5]); call_here(rt, ctx, 0x08A06E14u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A76F20u); if (G[2] != 0u) { G[2] = word(rt, G[17] + 0x78u); put(rt, G[17] + 0x9Cu, G[2]); } } G[16] = s0; G[17] = s1; }
void func_089FCA20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089BD1E0u, {self, other});
    }
    if (other != 0u) tail_call(ctx, 0x08B855E0u, {self + 0x64u, other + 0x64u});
}
// func_089FCA20 with other constants:
void func_08A6C5D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A7A3D4u, {self, other});
    }
    if (other != 0u) tail_call(ctx, 0x08B855E0u, {self + 0x14u, other + 0x14u});
}
// Calls 0x08A5BA28(a1), then 0x089B8BAC and 0x089B8F30 with (self+0xE8, a1), then tail-jumps to 0x08A5B970(a1).
void func_08A003F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4] + 0xE8u; G[4] = G[5]; call_here(rt, ctx, 0x08A5BA28u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089B8BACu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089B8F30u); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5B970u); }
// Gets three floats from 0x08A0AD9C(self, out) and calls 0x08A0AF00(self, x, y, f12 as it came in).
void func_08A0AF60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float scale = ctx.fpr[12];
    {
        GuestFrame frame(ctx, 0x30u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = frame.at(0u);
        ctx.gpr[6] = frame.at(4u);
        ctx.gpr[7] = frame.at(8u);
        call_here(rt, ctx, 0x08A0AD9Cu);
        const float x = float_at(rt, frame.at(0u));
        const float y = float_at(rt, frame.at(4u));
        const float z = float_at(rt, frame.at(8u));
        ctx.fpr[12] = x;
        ctx.fpr[13] = y;
        ctx.fpr[14] = scale;
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A0AF00u);
    }
}
// Gets three floats from 0x08A0AD9C(self, out) and calls 0x08A0AF00(self, x, f12 as it came in, z).
void func_08A0AFB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float scale = ctx.fpr[12];
    {
        GuestFrame frame(ctx, 0x30u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = frame.at(0u);
        ctx.gpr[6] = frame.at(4u);
        ctx.gpr[7] = frame.at(8u);
        call_here(rt, ctx, 0x08A0AD9Cu);
        const float x = float_at(rt, frame.at(0u));
        const float y = float_at(rt, frame.at(4u));
        const float z = float_at(rt, frame.at(8u));
        ctx.fpr[12] = x;
        ctx.fpr[13] = scale;
        ctx.fpr[14] = z;
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A0AF00u);
    }
}
// Gets three floats from 0x08A0AD9C(self, out) and calls 0x08A0AF00(self, f12 as it came in, y, z).
void func_08A0B000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float scale = ctx.fpr[12];
    {
        GuestFrame frame(ctx, 0x30u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = frame.at(0u);
        ctx.gpr[6] = frame.at(4u);
        ctx.gpr[7] = frame.at(8u);
        call_here(rt, ctx, 0x08A0AD9Cu);
        const float x = float_at(rt, frame.at(0u));
        const float y = float_at(rt, frame.at(4u));
        const float z = float_at(rt, frame.at(8u));
        ctx.fpr[12] = scale;
        ctx.fpr[13] = y;
        ctx.fpr[14] = z;
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A0AF00u);
    }
}
// Calls 0x08B34888(self+0x10), stores the flag a1 & 0xFF at self+0x1F4 (clearing self+0x1F5 when it is 0), then
// tail-jumps to 0x08B34B24(self+0x10).
void func_08A13604(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0x10u; G[18] = G[4]; G[4] = G[16]; G[17] = G[5] & 0xFFu; call_here(rt, ctx, 0x08B34888u); G[4] = G[16]; store8(G[18] + 0x1F4u, G[17]); if (G[17] == 0u) store8(G[18] + 0x1F5u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
// Calls 0x08A153C4(self, a1, a1+4, a1+8, a1+0xC), then tail-jumps to 0x08A153C4(self, a2, a2+4, a2+8, a2+0xC).
void func_08A154E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = first;
        ctx.gpr[6] = first + 4u;
        ctx.gpr[7] = first + 8u;
        ctx.gpr[8] = first + 0xCu;
        call_here(rt, ctx, 0x08A153C4u);
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = second;
    ctx.gpr[6] = second + 4u;
    ctx.gpr[7] = second + 8u;
    ctx.gpr[8] = second + 0xCu;
    jump(ctx, 0x08A153C4u);
}
// Gets X = 0x08AC32A4(self), Y = 0x08AC3308(X), calls 0x08A97A6C(scratch, Y), then destroys self's object with 0x08A5BAD8
// (unless self is the scratch) and 0x08A5B9EC(scratch).
void func_08A2055C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08AC32A4u);
        ctx.gpr[4] = ctx.gpr[2];
        call_here(rt, ctx, 0x08AC3308u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0u);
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
// Gets X = 0x08AC32A4(self), Y = 0x08AC3324(X), calls 0x08A97A6C(scratch, Y), then destroys self's object with 0x08A5BAD8
// (unless self is the scratch) and 0x08A5B9EC(scratch).
void func_08A205AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; call_here(rt, ctx, 0x08AC32A4u); G[4] = G[2]; call_here(rt, ctx, 0x08AC3324u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Gets Y = 0x08B325E0(0x08D69170), calls 0x08A97A6C(scratch, Y), then destroys self's object with 0x08A5BAD8
// (unless self is the scratch) and 0x08A5B9EC(scratch).
void func_08A2B6A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B325E0u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Gets Y = 0x08B31A64(0x08D69170), calls 0x08A97A6C(scratch, Y), then destroys self's object with 0x08A5BAD8
// (unless self is the scratch) and 0x08A5B9EC(scratch).
void func_08A2B8D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B31A64u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Gets Y = 0x08B09818(word at 0x08CF6648), calls 0x08A97A6C(scratch, Y), then destroys self's object with 0x08A5BAD8
// (unless self is the scratch) and 0x08A5B9EC(scratch).
void func_08A2F858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[2] = high_half(0x08CF6648u);
        ctx.gpr[4] = word(rt, 0x08CF6648u);
        call_here(rt, ctx, 0x08B09818u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0u);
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
// Gets Y = 0x08B09A04(word at 0x08CF6648), then calls 0x08A85B1C(scratch, word at Y+0x12A8), then destroys self's
// object with 0x08A5BAD8 (unless self is the scratch) and 0x08A5B9EC(scratch).
void func_08A30418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[2] = high_half(0x08CF6648u);
        ctx.gpr[4] = word(rt, 0x08CF6648u);
        call_here(rt, ctx, 0x08B09A04u);
        ctx.gpr[5] = word(rt, ctx.gpr[2] + 0x12A8u);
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
// Gets Y = 0x08B09A04(word at 0x08CF6648), calls 0x08A97A6C(scratch, byte at Y+5), then destroys self's object with
// 0x08A5BAD8 (unless self is the scratch) and 0x08A5B9EC(scratch).
void func_08A30870(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[2] = high_half(0x08CF6648u);
        ctx.gpr[4] = word(rt, 0x08CF6648u);
        call_here(rt, ctx, 0x08B09A04u);
        ctx.gpr[5] = byte_at(rt, ctx.gpr[2] + 5u);
        ctx.gpr[4] = frame.at(0u);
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
void func_08A30918(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    ctx.gpr[16] = self;
    ctx.gpr[2] = high_half(0x08CF6648u);
    ctx.gpr[4] = word(rt, 0x08CF6648u);
    call_here(rt, ctx, 0x08B09A04u);
    ctx.gpr[5] = byte_at(rt, ctx.gpr[2] + 6u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A97A6Cu);
    ctx.gpr[4] = self;
    if (self != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08A30D5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    ctx.gpr[16] = self;
    ctx.gpr[4] = 0x08D69170u;
    call_here(rt, ctx, 0x08B31AB4u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A97A6Cu);
    ctx.gpr[4] = self;
    if (self != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08A340DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x08B2E924u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AA0u);
    ctx.gpr[2] = word(rt, self);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + 0xCCu);
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    call_here(rt, ctx, ctx.gpr[3]);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08A350C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        ctx.gpr[16] = self;
        ctx.gpr[17] = second;
        call_here(rt, ctx, 0x08A35088u);
        object = word(rt, self + 0x1Cu);
        ctx.gpr[16] = object;
        ctx.gpr[4] = 0x08CACEC8u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    }
    tail_call(ctx, 0x08A3A66Cu, {object, second});
}
void func_08A3A348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    ctx.gpr[16] = self;
    ctx.gpr[4] = word(rt, self + 0x14u);
    if (ctx.gpr[4] == 0u) return;
    ctx.gpr[2] = word(rt, self + 0x18u);
    if (ctx.gpr[2] != 0u) return;
    ctx.gpr[6] = word(rt, self + 0x1Cu);
    ctx.fpr[12] = float_at(rt, self + 0x20u);
    ctx.gpr[7] = byte_at(rt, self + 0x24u);
    call_here(rt, ctx, 0x08ABC990u);
    put(rt, self + 0x18u, ctx.gpr[2]);
    set_byte(rt, self + 0x2Cu, 0u);
}
void func_08A3A3E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    ctx.gpr[16] = self;
    ctx.gpr[4] = word(rt, self + 0x14u);
    if (ctx.gpr[4] == 0u) return;
    ctx.gpr[2] = word(rt, self + 0x18u);
    if (ctx.gpr[2] != 0u) return;
    ctx.gpr[6] = word(rt, self + 0x1Cu);
    ctx.fpr[13] = float_at(rt, self + 0x20u);
    ctx.gpr[7] = byte_at(rt, self + 0x24u);
    call_here(rt, ctx, 0x08ABC9D0u);
    put(rt, self + 0x18u, ctx.gpr[2]);
    set_byte(rt, self + 0x2Cu, 0u);
}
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
// Calls 0x08B36290(self) with the arguments as they came in; then self gets the byte (a2 & 0xFF) at +0x24, the vtable 0x08CD1EF8
// and the word a1 at +0x20.
void func_08A4DEC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    ctx.gpr[16] = self;
    ctx.gpr[17] = flag;
    ctx.gpr[18] = value;
    call_here(rt, ctx, 0x08B36290u);
    ctx.gpr[2] = 0x08CD1EF8u;
    set_byte(rt, self + 0x24u, flag);
    put(rt, self, ctx.gpr[2]);
    put(rt, self + 0x20u, value);
}
void func_08A4F6EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 next;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 0xCu);
        ctx.gpr[2] = first;
        if (first != 0u) call(rt, ctx, 0x08B61FC0u, {first});
        next = word(rt, self + 8u);
        ctx.gpr[2] = next;
    }
    if (next != 0u) tail_call(ctx, 0x08B35254u, {next});
}
// Loads the object at +0x14 of self (created by 0x08A5BB7C(0x08CAF798) when null), then tail-calls the virtual at +0x154 of its
// vtable with (object, self).
void func_08A56974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 object = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        ctx.gpr[17] = self;
        object = word(rt, self + 0x14u);
        ctx.gpr[16] = object;
        ctx.gpr[4] = 0x08CAF798u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[2] = word(rt, object);
        ctx.gpr[4] = object;
        ctx.gpr[5] = self;
        target = word(rt, ctx.gpr[2] + 0x154u);
        ctx.gpr[25] = target;
    }
    tail_call(ctx, target, {object, self});
}
// Sets the vtable 0x08CB7730 at self; calls 0x08A5B9EC on self+0x18 and self+0x14, and 0x08A780B0 on self; then tail-calls
// 0x08A5BC54(self, 0x20, 4).
void func_08A58054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        ctx.gpr[2] = 0x08CB7730u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self + 0x18u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self + 0x14u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x20u, 4u});
}
// Sets the vtable 0x08CD2468 at self; calls 0x08C1F510 on self+0x18, 0x08A5B9EC on self+0x14 and 0x08A780B0 on self; then
// tail-calls 0x08A5BC54(self, 0x20, 4).
void func_08A612C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD2468u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x18u; call_here(rt, ctx, 0x08C1F510u); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x20u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
// Calls 0x08A97A6C(frame, 1 when the words at +0x18 and +0x1C are both 0, else 0); then 0x08A5BAD8(a1, the frame word)
// unless a1 is the frame's address, and 0x08A5B9EC(frame).
void func_08A5EA7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    ctx.gpr[16] = value;
    ctx.gpr[3] = word(rt, object + 0x1Cu);
    ctx.gpr[2] = word(rt, object + 0x18u);
    ctx.gpr[2] |= ctx.gpr[3];
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = ctx.gpr[2] == 0u ? 1u : 0u;
    call_here(rt, ctx, 0x08A97A6Cu);
    ctx.gpr[4] = value;
    if (value != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Calls 0x08A5DEE8(frame, a1, ~word(object +0x18), ~word(object +0x1C)); then 0x08A5BAD8(a1, the frame word) unless a1 is the
// frame's address, and 0x08A5B9EC(frame).
void func_08A5F054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    ctx.gpr[16] = value;
    ctx.gpr[6] = ~word(rt, object + 0x18u);
    ctx.gpr[7] = ~word(rt, object + 0x1Cu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5DEE8u);
    ctx.gpr[4] = value;
    if (value != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Sets the vtable 0x08CD29A8 at self; calls 0x08A5B9EC on self+0x18, 0x08A75A88 on self+0xC and 0x08A69D68 on self+8; then
// sets the vtable 0x08CD3638 at self.
void func_08A65494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD29A8u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x18u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0xCu; call_here(rt, ctx, 0x08A75A88u); G[4] = G[16] + 8u; call_here(rt, ctx, 0x08A69D68u); G[2] = 0x08CD3638u; put(rt, G[16], G[2]); } G[16] = s0; }
// Sets the vtable 0x08CD2A48 at self; calls 0x08A69D68 on self+0x18 and self+0x14 and 0x08A75A88 on self+8; then sets the
// vtable 0x08CD3638 at self.
void func_08A65894(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD2A48u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x18u; call_here(rt, ctx, 0x08A69D68u); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A69D68u); G[4] = G[16] + 8u; call_here(rt, ctx, 0x08A75A88u); G[2] = 0x08CD3638u; put(rt, G[16], G[2]); } G[16] = s0; }
// Calls 0x08A719F0(self, value); sets the vtable 0x08CD2338 at self; calls 0x08B88F44(self+0x1C, value); clears the words at
// +0x14 and +0x20.
void func_08A6B590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    ctx.gpr[16] = self;
    ctx.gpr[17] = value;
    call_here(rt, ctx, 0x08A719F0u);
    ctx.gpr[2] = 0x08CD2338u;
    put(rt, self, ctx.gpr[2]);
    ctx.gpr[5] = value;
    ctx.gpr[4] = self + 0x1Cu;
    call_here(rt, ctx, 0x08B88F44u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x20u, 0u);
}
// Calls 0x08A76ACC with the caller's a0-a3 (the object is a0); then the object gets the vtable 0x08CBBD00 and the words a2 (+0x18) and a3 (+0x1C).
void func_08A82AF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    ctx.gpr[18] = object;
    ctx.gpr[17] = ctx.gpr[7];
    ctx.gpr[16] = ctx.gpr[6];
    call_here(rt, ctx, 0x08A76ACCu);
    ctx.gpr[2] = 0x08CBBD00u;
    put(rt, ctx.gpr[18] + 0x18u, ctx.gpr[16]);
    put(rt, ctx.gpr[18] + 0x1Cu, ctx.gpr[17]);
    put(rt, ctx.gpr[18], ctx.gpr[2]);
}
// Calls 0x08A76ACC with the caller's a0-a3 (the object is a0); then the object gets the vtable 0x08CD3300 and the words a2 (+0x18) and a3 (+0x1C).
void func_08A8A888(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    ctx.gpr[18] = object;
    ctx.gpr[17] = ctx.gpr[7];
    ctx.gpr[16] = ctx.gpr[6];
    call_here(rt, ctx, 0x08A76ACCu);
    ctx.gpr[2] = 0x08CD3300u;
    put(rt, ctx.gpr[18] + 0x18u, ctx.gpr[16]);
    put(rt, ctx.gpr[18] + 0x1Cu, ctx.gpr[17]);
    put(rt, ctx.gpr[18], ctx.gpr[2]);
}
// Calls 0x08A97A6C(frame, 1 when the words at +0x18 and +0x1C are both 0, else 0); then 0x08A5BAD8(a1, the frame word)
// unless a1 is the frame's address, and 0x08A5B9EC(frame).
void func_08A83C20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}});
    ctx.gpr[16] = value;
    ctx.gpr[3] = word(rt, object + 0x1Cu);
    ctx.gpr[2] = word(rt, object + 0x18u);
    ctx.gpr[2] |= ctx.gpr[3];
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = ctx.gpr[2] == 0u ? 1u : 0u;
    call_here(rt, ctx, 0x08A97A6Cu);
    ctx.gpr[4] = value;
    if (value != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08A841A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    const u32 record = frame.at(0u);
    call(rt, ctx, 0x08A83160u, {record, argument, ~word(rt, self + 0x18u), ~word(rt, self + 0x1Cu)});
    if (argument != record) call(rt, ctx, 0x08A5BAD8u, {argument, word(rt, record)});
    call(rt, ctx, 0x08A5B9ECu, {record});
}
void func_08A86F58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = word(rt, ctx.gpr[5]);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB18B4u});
    const u32 other = word(rt, object + 0x14u);
    ctx.gpr[2] = (word(rt, self + 0x14u) ^ other) == 0u ? 1u : 0u;
    ctx.gpr[3] = other;
}
// 0x08A841A4: builds a stack record at sp and hands it to 0x08A83160(sp, a1, ~word(a0+0x18), ~word(a0+0x1C)); then releases
// the passed a1 when it is not the record itself (with the record's first word) and releases the record.
// 0x08A86F58: whether the object at a1's first word (checked non-null against 0x08CB18B4) has the same word at +0x14 as a0.
// 0x08AA8F38: the word of the table at 0x08CFF7D8 indexed by 0x08A71C1C(the word at +4 of a0) (checked non-null against 0x08CB30B0).
void func_08AA8F38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4] + 4u); G[4] = 0x08CB30B0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A71C1Cu); G[3] = high_half(0x08CFF7D8u); G[2] <<= 2; G[3] = 0x08CFF7D8u; G[2] += G[3]; G[2] = word(rt, G[2]); } G[16] = s0; }
// 0x08AAB760: formats a1's sign-extended byte with 0x08B37640(sp, 0x08CB3190, it) and 0x08B35F60(sp), passes the text to
// 0x08BEED1C(a0, sp, text) and returns a0.
void func_08AAB760(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {16u, 0x20u}});
    const u32 buffer = frame.at(0u);
    call(rt, ctx, 0x08B37640u, {buffer, 0x08CB3190u, sext(ctx.gpr[5] & 0xFFu, 8u)});
    const u32 text = call(rt, ctx, 0x08B35F60u, {buffer});
    call(rt, ctx, 0x08BEED1Cu, {self, buffer, text});
    ctx.gpr[2] = self;
}
// 0x08AAB7B0: the same with a1's low byte zero-extended and 0x08CB3194.
void func_08AAB7B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {16u, 0x20u}});
    const u32 buffer = frame.at(0u);
    call(rt, ctx, 0x08B37640u, {buffer, 0x08CB3194u, ctx.gpr[5] & 0xFFu});
    const u32 text = call(rt, ctx, 0x08B35F60u, {buffer});
    call(rt, ctx, 0x08BEED1Cu, {self, buffer, text});
    ctx.gpr[2] = self;
}
// 0x08AAB800: the same with a1's sign-extended half and 0x08CB3190.
void func_08AAB800(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {16u, 0x20u}});
    const u32 buffer = frame.at(0u);
    call(rt, ctx, 0x08B37640u, {buffer, 0x08CB3190u, sext(ctx.gpr[5] & 0xFFFFu, 16u)});
    const u32 text = call(rt, ctx, 0x08B35F60u, {buffer});
    call(rt, ctx, 0x08BEED1Cu, {self, buffer, text});
    ctx.gpr[2] = self;
}
// 0x08AAB850: the same with a1's low half zero-extended and 0x08CB3194.
void func_08AAB850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {16u, 0x20u}});
    const u32 buffer = frame.at(0u);
    call(rt, ctx, 0x08B37640u, {buffer, 0x08CB3194u, ctx.gpr[5] & 0xFFFFu});
    const u32 text = call(rt, ctx, 0x08B35F60u, {buffer});
    call(rt, ctx, 0x08BEED1Cu, {self, buffer, text});
    ctx.gpr[2] = self;
}
// 0x08AAB8F0: the same with a1 unchanged and 0x08CB3194.
void func_08AAB8F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {16u, 0x20u}});
    const u32 buffer = frame.at(0u);
    call(rt, ctx, 0x08B37640u, {buffer, 0x08CB3194u, ctx.gpr[5]});
    const u32 text = call(rt, ctx, 0x08B35F60u, {buffer});
    call(rt, ctx, 0x08BEED1Cu, {self, buffer, text});
    ctx.gpr[2] = self;
}
// 0x08AB6F7C: passes the word at +0xC of a1 (checked non-null against 0x08CB4250) to 0x08AAECB0(a0, it) and returns a0.
void func_08AB6F7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = word(rt, G[5] + 0xCu); G[4] = 0x08CB4250u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08AAECB0u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AB7004: the same forwarding to 0x08AAE224.
void func_08AB7004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 argument = word(rt, ctx.gpr[5] + 0xCu);
    if (argument == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB4250u});
    call(rt, ctx, 0x08AAE224u, {self, argument});
    ctx.gpr[2] = self;
}
// 0x08AB7054: the same forwarding to 0x08AAE2D4.
void func_08AB7054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = word(rt, G[5] + 0xCu); G[4] = 0x08CB4250u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08AAE2D4u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08ABA914: runs 0x08ABA404(a0) under the 0x08CFFA2C lock: locked with 0x08B344E0, then 0x08B2B800(0x08CFFA54, a0),
// and the lock released by tail-calling 0x08B3457C(0x08CFFA2C).
void func_08ABA914(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    call(rt, ctx, 0x08B344E0u, {0x08CFFA2Cu});
    call(rt, ctx, 0x08ABA404u, {self});
    call(rt, ctx, 0x08B2B800u, {0x08CFFA54u, self});
    tail_call(ctx, 0x08B3457Cu, {0x08CFFA2Cu});
}
void func_08ABDCF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    lazy_global(rt, ctx, 0x08CFFB3Cu, 0x08CFFB40u, 0x08CB45B4u, 0x08CB45C8u);
}
void func_08ABDDB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    lazy_global(rt, ctx, 0x08CFFB4Cu, 0x08CFFB50u, 0x08CB45F8u, 0x08CB460Cu);
}
// 0x08AC2FE0: the byte the virtual at +0x40 of word(a0) leaves in the frame: it is called with word(a0+4), sp, 0 and 0
// (v0 is 0 when word(a0+4) is zero).
void func_08AC2FE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 argument = word(rt, self + 0x4u);
    const u32 result = frame.at(0u);
    u32 value = 0u;
    if (argument != 0u) {
        const u32 object = word(rt, self);
        set_byte(rt, result, 0u);
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0x40u), {object, argument, result, 0u, 0u});
        value = byte_at(rt, result);
    }
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}
// 0x08AC508C: adds a1 to the word at +0x25E4 of a0 between 0x08B344E0 and a tail call to 0x08B3457C, both on the
// sub-object at +8.
void func_08AC508C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 amount = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = self + 0x8u;
    call(rt, ctx, 0x08B344E0u, {object});
    put(rt, self + 0x25E4u, word(rt, self + 0x25E4u) + amount);
    tail_call(ctx, 0x08B3457Cu, {object});
}
// 0x08AC646C: sets the vtable at +0 of a0, builds the part at +8 with 0x08B0CC04, zeroes +0x120..+0x12C and +0x130;
// v0 is 0.
void func_08AC646C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    put(rt, self, 0x08CD6690u);
    call(rt, ctx, 0x08B0CC04u, {self + 0x8u});
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
    for (const u32 offset : {0x120u, 0x124u, 0x128u, 0x12Cu, 0x130u}) put(rt, self + offset, 0u);
}
// func_08AC646C with other constants:
void func_08AC641C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    put(rt, self, 0x08CD6690u);
    call(rt, ctx, 0x08B0CC04u, {self + 0x8u});
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
    for (const u32 offset : {0x120u, 0x124u, 0x128u, 0x12Cu, 0x130u}) put(rt, self + offset, 0u);
}
// 0x08AC99A4: the node of the list headed at 0x08D00118 whose word at +0x10 is a0 and whose word at +0x14 is a1; 0 if none.
void func_08AC99A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    u32 found = 0u;
    for (u32 entry = word(rt, 0x08D00118u); entry != 0u; entry = word(rt, entry + 0x8u)) {
        const u32 node = word(rt, entry);
        if (word(rt, node + 0x10u) == first && word(rt, node + 0x14u) == second) {
            found = node;
            break;
        }
    }
    ctx.gpr[3] = found;
    ctx.gpr[2] = found;
}
void func_08ACA584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    checked_forward(rt, ctx, 0x08ACA3D4u);
}
void func_08ACA5D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    checked_forward(rt, ctx, 0x08ACA3E0u);
}
void func_08ACA624(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    checked_forward(rt, ctx, 0x08ACA3F4u);
}
// 0x08AD8464 (a0 = the format, a1-a3 and t0-t3 = its arguments): the seven argument registers are spilled at sp + 0x414 as a variadic argument
// list, 0x08B373EC(sp, format, sp + 0x414) formats them and the function pointer at 0x08CDFB30 is called with the buffer sp.
void func_08AD8464(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 format = ctx.gpr[4];
    GuestFrame frame(ctx, 0x430u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x400u}});
    const u32 arguments = frame.at(0x414u);
    put(rt, arguments, ctx.gpr[5]);
    put(rt, arguments + 0x4u, ctx.gpr[6]);
    put(rt, arguments + 0x8u, ctx.gpr[7]);
    put(rt, arguments + 0xCu, ctx.gpr[8]);
    put(rt, arguments + 0x10u, ctx.gpr[9]);
    put(rt, arguments + 0x14u, ctx.gpr[10]);
    put(rt, arguments + 0x18u, ctx.gpr[11]);
    call_set(rt, ctx, 0x08B373ECu, {frame.at(0u), format, arguments});
    call_set(rt, ctx, word(rt, 0x08CDFB30u), {frame.at(0u)});
}
// 0x08ADA4D8: looks a0 up as 0x08AD9E74(a0, 0x08C90C3C); when it answers, 0x08AEB808 and 0x08AEB82C bracket an increment of
// the half at +0x10 and v0 is 1; otherwise v0 is 0.
void func_08ADA4D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = call(rt, ctx, 0x08AD9E74u, {ctx.gpr[4], 0x08C90C3Cu});
    ctx.gpr[2] = 0u;
    if (object != 0u) {
        call(rt, ctx, 0x08AEB808u);
        set_half(rt, object + 0x10u, half_at(rt, object + 0x10u) + 1u);
        call(rt, ctx, 0x08AEB82Cu);
        ctx.gpr[2] = 1u;
    }
}
// 0x08ADB938: 0x08ADB278(a0, 0x08C90DD0) answers an object: +0x8C becomes 1, +0x94 a1 and +0x90 0, then 0x08C7AAE0 runs;
// v0 is 1 (0 when nothing was found).
void func_08ADB938(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = call(rt, ctx, 0x08ADB278u, {ctx.gpr[4], 0x08C90DD0u});
    ctx.gpr[3] = object;
    ctx.gpr[2] = 0u;
    if (object != 0u) {
        put(rt, object + 0x8Cu, 1u);
        put(rt, object + 0x94u, argument);
        put(rt, object + 0x90u, 0u);
        call(rt, ctx, 0x08C7AAE0u);
        ctx.gpr[2] = 1u;
    }
}
// 0x08AE44C8 (a0 = the object, a1-a3 and t0-t3 = the values of a message): a 1 goes at sp + 0, the object's word +0x24 supplies
// the signed half at +0 of its target for sp + 8, and the register arguments a1, a2, a3, t0, t1, t2, t3 fill sp + 4, 0xC, 0x10, 0x14, 0x18, 0x1C and
// 0x20; 0x08AE85E8 is then called with the object's signed half at +0x1A and the message at sp.
void func_08AE44C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x40u}});
    const u32 message = frame.at(0u);
    const u32 kind = signed_half(rt, word(rt, object + 0x24u));
    put(rt, message, 0x1u);
    put(rt, message + 0x4u, ctx.gpr[5]);
    put(rt, message + 0x8u, kind);
    put(rt, message + 0xCu, ctx.gpr[6]);
    put(rt, message + 0x10u, ctx.gpr[7]);
    put(rt, message + 0x14u, ctx.gpr[8]);
    put(rt, message + 0x18u, ctx.gpr[9]);
    put(rt, message + 0x1Cu, ctx.gpr[10]);
    put(rt, message + 0x20u, ctx.gpr[11]);
    call_set(rt, ctx, 0x08AE85E8u, {signed_half(rt, object + 0x1Au), message});
}
// 0x08AE4518 (a0 = the object, a1-a3 and t0-t3 = the values of a message): a 4 goes at sp + 0, the object's word +0x24 supplies
// the signed half at +0 of its target for sp + 8, and the register arguments a1, a2, a3, t0, t1, t2, t3 fill sp + 4, 0xC, 0x10, 0x14, 0x18, 0x1C and
// 0x20; 0x08AE85E8 is then called with the object's signed half at +0x1A and the message at sp.
void func_08AE4518(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x40u}});
    const u32 message = frame.at(0u);
    const u32 kind = signed_half(rt, word(rt, object + 0x24u));
    put(rt, message, 0x4u);
    put(rt, message + 0x4u, ctx.gpr[5]);
    put(rt, message + 0x8u, kind);
    put(rt, message + 0xCu, ctx.gpr[6]);
    put(rt, message + 0x10u, ctx.gpr[7]);
    put(rt, message + 0x14u, ctx.gpr[8]);
    put(rt, message + 0x18u, ctx.gpr[9]);
    put(rt, message + 0x1Cu, ctx.gpr[10]);
    put(rt, message + 0x20u, ctx.gpr[11]);
    call_set(rt, ctx, 0x08AE85E8u, {signed_half(rt, object + 0x1Au), message});
}
void func_08AE47C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x40u}});
    put(rt, frame.at(0x0u), 0xFu);
    put(rt, frame.at(0x4u), ctx.gpr[5]);
    put(rt, frame.at(0x8u), ctx.gpr[6]);
    put(rt, frame.at(0xCu), ctx.gpr[7]);
    if (ctx.gpr[8] != 0u) {
        call_set(rt, ctx, 0x08AE4568u, {ctx.gpr[4], frame.at(0x0u)});
        return;
    }
    call_set(rt, ctx, 0x08AE85E8u, {signed_half(rt, ctx.gpr[4] + 0x1Au), frame.at(0x0u)});
}
// 0x08AE47C4: like 0x08AE4778 with a four-word record on the frame (0xF, a1, a2, a3): when t0 is set it goes to
// 0x08AE4568(a0, record), otherwise 0x08AE85E8(sign-extended half at a0+0x1A, record) runs.
// 0x08AED9D0: shifts a1-t3 up one argument register (a1 becomes 1), t3 going on the stack, and runs
// 0x08AED688(a0, 1, a1, a2, a3, t0, t1, t2).
void func_08AED9D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    put(rt, frame.at(0u), ctx.gpr[11]);
    call(rt, ctx, 0x08AED688u,
         {ctx.gpr[4], 1u, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10]});
}
// 0x08AF6FE0: initialises the record at a0: the half at +4 (is it below 2, negated) goes to +0xE, the float at word(a0+8)
// (is it negative) to +0x14, +0xC and +0x10 become 0 and the bytes +0x16/+0x17 are 1.
// Sets up the record at a0: the halfword at +0xE is 1 when the halfword at +4 is at least 2, bytes +0x16 and +0x17 are 1, the
// halfword at +0xC and the word at +0x10 are 0, and the halfword at +0x14 is 1 when the float at the word at +8 is negative.
// Returns that negative flag in v0 (v1 = 1). Leaf.
void func_08AF6FE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 source = word(rt, record + 8u);
    const u32 kind = half_at(rt, record + 4u);
    ctx.gpr[5] = record;
    ctx.gpr[4] = source;
    set_half(rt, record + 0xEu, kind >= 2u ? 1u : 0u);
    ctx.fpr[0] = 0.0f;
    set_byte(rt, record + 0x17u, 1u);
    set_half(rt, record + 0xCu, 0u);
    put(rt, record + 0x10u, 0u);
    set_byte(rt, record + 0x16u, 1u);
    ctx.fpr[1] = float_at(rt, source);
    const u32 negative = ctx.fpr[1] < ctx.fpr[0] ? 1u : 0u;
    set_half(rt, record + 0x14u, negative);
    ctx.gpr[2] = negative;
    ctx.gpr[3] = 1u;
}
void func_08B0B87C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B0B34Cu);
    const u32 object = ctx.gpr[2];
    ctx.gpr[4] = object;
    ctx.gpr[2] = 0u;
    if (object != 0u) {
        call_here(rt, ctx, 0x08B0B104u);
        if (ctx.gpr[2] == 0u) {
            ctx.gpr[2] = word(rt, frame.at(0u));
        } else {
            const u32 value = byte_at(rt, object + 4u) | (byte_at(rt, object + 5u) << 8u) | (byte_at(rt, object + 6u) << 16u) |
                              (byte_at(rt, object + 7u) << 24u);
            ctx.gpr[2] = 0u - value;
        }
    }
}
void func_08B0C4B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 self = ctx.gpr[4];
        call_here(rt, ctx, 0x08B0C43Cu);
        const u32 object = ctx.gpr[2];
        ctx.gpr[4] = object;
        ctx.gpr[5] = self;
        if (object != 0u) {
            ctx.gpr[3] = word(rt, object);
            target = word(rt, ctx.gpr[3] + 0x94u);
            ctx.gpr[2] = target;
            tail = true;
        } else {
            ctx.gpr[2] = 0xFFFFFFFFu;
        }
    }
    if (tail) {
        ctx.gpr[25] = target;
        jump(ctx, target);
    }
}
// Signed value for the object 0x08B0B34C returns (0 for none): when 0x08B0B104 answers 0 it is the word at the frame slot,
// otherwise the negated word of the object's bytes +4..+7.
// Calls 0x08B0C43C on a0; when it returns an object, tail-calls the object's virtual at +0x94 with a0 = the object and
// a1 = a0 of this call; otherwise v0 = -1.
void func_08B0CEFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    try_virtuals(rt, ctx, 0x34u, 0x54u);
}
void func_08B0CF4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    try_virtuals(rt, ctx, 0x38u, 0x58u);
}
void func_08B0CF9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    try_virtuals(rt, ctx, 0x3Cu, 0x5Cu);
}
// Creates the block 0x08B1B900 makes for the sub-object at +0x94 (value from the virtual at +0x10 of the object's vtable),
// links it: the block's pointer at +0x90, its back pointer at +8, and its first word 0x08B102D0 at +4.
void func_08B1039C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = ctx.gpr[4];
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x10u), {self});
    ctx.gpr[4] = self + 0x94u;
    ctx.gpr[5] = value;
    call_here(rt, ctx, 0x08B1B900u);
    const u32 block = ctx.gpr[2];
    put(rt, self + 0x90u, block);
    put(rt, block + 8u, self);
    ctx.gpr[3] = block;
    put(rt, block + 4u, 0x08B102D0u);
    ctx.gpr[2] = 0x08B102D0u;
}
// Clears the word at +0xC of a1; when it held an object, calls the object's virtual at +0x14 and tail-calls 0x08B18088
// with a0 = the object.
void func_08B104F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 object = word(rt, holder + 0xCu);
        put(rt, holder + 0xCu, 0u);
        ctx.gpr[4] = object;
        if (object != 0u) {
            ctx.gpr[2] = word(rt, object);
            ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x14u);
            call_here(rt, ctx, ctx.gpr[3]);
            ctx.gpr[4] = object;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B18088u);
}
// Builds the two sub-objects of the object at a0: the one at +0x14 through 0x08B34888, then the one at +0x40 through
// 0x08B1FCD4 with the argument's +0x3C; tail-calls 0x08B34B24 with a0 = the +0x14 part.
void func_08B10C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x14u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = G[16] + 0x40u; G[5] = G[17] + 0x3Cu; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
// Builds the two sub-objects of the object at a0: the one at +4 through 0x08B344E0, then the one at +0x2C through
// 0x08B1FCD4 with the argument's +0x34; tail-calls 0x08B3457C with a0 = the +4 part.
void func_08B2235C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x4u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0x2Cu; G[5] = G[17] + 0x34u; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// Calls 0x08B104F8 on a1, then 0x08B33A24 on the word at a1+0x10; a negative result goes through 0x08B1830C and is
// stored at a1+4. Returns the first result.
void func_08B15360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; call_here(rt, ctx, 0x08B104F8u); G[4] = word(rt, G[17] + 0x10u); call_here(rt, ctx, 0x08B33A24u); G[16] = G[2]; G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) < 0) { call_here(rt, ctx, 0x08B1830Cu); put(rt, G[17] + 4u, G[2]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// Stores the vtable 0x08CD9538 at a0; calls 0x08B2235C on the child at +0x30 when there is one, then 0x08C4FB20 on
// +0x40, and tail-calls 0x08B28DC4 with a0 = +4.
void func_08B2246C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 self = ctx.gpr[4];
        const u32 child = word(rt, self + 0x30u);
        put(rt, self, 0x08CD9538u);
        ctx.gpr[5] = self;
        if (child != 0u) {
            ctx.gpr[4] = child;
            call_here(rt, ctx, 0x08B2235Cu);
        }
        ctx.gpr[4] = self + 0x40u;
        call_here(rt, ctx, 0x08C4FB20u);
        ctx.gpr[4] = self + 4u;
    }
    jump(ctx, 0x08B28DC4u);
}
// Stores the vtable 0x08CD9538 at a0; calls 0x08B2235C on the child at +0x30 when there is one, then 0x08C4FB20 on
// +0x40, and tail-calls 0x08B28DC4 with a0 = +4.
void func_08B224BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 self = ctx.gpr[4];
        const u32 child = word(rt, self + 0x30u);
        put(rt, self, 0x08CD9538u);
        ctx.gpr[5] = self;
        if (child != 0u) {
            ctx.gpr[4] = child;
            call_here(rt, ctx, 0x08B2235Cu);
        }
        ctx.gpr[4] = self + 0x40u;
        call_here(rt, ctx, 0x08C4FB20u);
        ctx.gpr[4] = self + 4u;
    }
    jump(ctx, 0x08B28DC4u);
}
// Stores the vtable 0x08CD9600 at a0 and runs the sub-object initialisers 0x08B28BE0 (at +0x70 and +0x44), 0x08B28DC4
// (+0x1C) and 0x08B24A0C (+0); tail-calls 0x08B64654 with a0 = the object.
void func_08B241E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 self = ctx.gpr[4];
        put(rt, self, 0x08CD9600u);
        ctx.gpr[4] = self + 0x70u;
        call_here(rt, ctx, 0x08B28BE0u);
        ctx.gpr[4] = self + 0x44u;
        call_here(rt, ctx, 0x08B28BE0u);
        ctx.gpr[4] = self + 0x1Cu;
        call_here(rt, ctx, 0x08B28DC4u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B24A0Cu);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Packs the six halfwords of the record at a0 into an 8-byte stack buffer (the first as a halfword, the next five as bytes,
// then a zero byte) and calls 0x08B1B668 with the buffer as a0.
void func_08B2DE94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 record = ctx.gpr[4];
    const u32 h0 = half_at(rt, record);
    const u32 h2 = half_at(rt, record + 2u);
    const u32 h4 = half_at(rt, record + 4u);
    const u32 h6 = half_at(rt, record + 6u);
    const u32 h8 = half_at(rt, record + 8u);
    const u32 hA = half_at(rt, record + 0xAu);
    const u32 buffer = frame.at(0u);
    set_half(rt, buffer, h0);
    set_byte(rt, buffer + 2u, h2);
    set_byte(rt, buffer + 3u, h4);
    set_byte(rt, buffer + 4u, h6);
    set_byte(rt, buffer + 5u, h8);
    set_byte(rt, buffer + 6u, hA);
    set_byte(rt, buffer + 7u, 0u);
    ctx.gpr[4] = buffer;
    call_here(rt, ctx, 0x08B1B668u);
}
// Returns a0 + 0xB0 + a1 * 0x1A8 (a0 the table, a1 the index) when 0x08B2F5AC(a0, a1) answers non-zero, else 0.
void func_08B2F854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 table = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    call_here(rt, ctx, 0x08B2F5ACu);
    ctx.gpr[5] = 0u;
    if (ctx.gpr[2] != 0u) ctx.gpr[5] = table + (index * 0x1A8u + 0xB0u);
    ctx.gpr[2] = ctx.gpr[5];
}
// 1 unless 0x08B319FC(a0) answers 3; then 1 when the word at +0x18 is positive, else 0. That word is made once, through
// 0x08B318E4(0x2C00), when it is still zero.
void func_08B31A64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B319FCu); G[3] = 3u; G[4] = 1u; if (G[2] == G[3]) { G[2] = word(rt, G[16] + 0x18u); G[4] = 0x2C00u; if (G[2] == 0u) { call_here(rt, ctx, 0x08B318E4u); put(rt, G[16] + 0x18u, G[2]); } G[4] = static_cast<std::int32_t>(G[2]) > 0 ? 1u : 0u; } G[2] = G[4]; } G[16] = s0; }
// Calls 0x08B34D40 and 0x08B34D80 on the global 0x08D69214 around 0x08B33898(a0): returns 1 when 0x08B33898's
// result is non-negative, else 0.
void func_08B33A7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[4] = 0x08D69214u;
    call_here(rt, ctx, 0x08B34D40u);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08B33898u);
    const u32 inverted = ~ctx.gpr[2];
    ctx.gpr[4] = 0x08D69214u;
    call_here(rt, ctx, 0x08B34D80u);
    ctx.gpr[2] = inverted >> 31;
}
// Index of the first 16-byte element (of the array at a0+0x14, its end at +0x18) whose byte +9 is non-zero, else -1.
// Index of the first 16-byte entry of the array that starts at the word at a0+0x14 (length (word at a0+0x18 - start) >> 4) with a
// zero byte at +9; -1 when there is none. Returns through v0 (v1 is the last loop offset, as the asm leaves it).
void func_08B38074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 begin = word(rt, ctx.gpr[4] + 0x14u);
    const u32 end = word(rt, ctx.gpr[4] + 0x14u + 4u);
    const u32 count = sra(end - begin, 4u);
    u32 index = 0u;
    while (index < count) {
        ctx.gpr[3] = byte_at(rt, begin + (index << 4) + 9u);
        if (ctx.gpr[3] == 0u) {
            ctx.gpr[2] = index;
            return;
        }
        ++index;
    }
    ctx.gpr[3] = index << 4;
    ctx.gpr[2] = 0xFFFFFFFFu;
}
// While the word at 0x08D69500 is non-zero: calls 0x08B40148 on a0, then 0x08B2E2B8(0x3E80). v0 ends as that word.
void func_08B40860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    u32 pending = word(rt, 0x08D69500u);
    while (pending != 0u) {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B40148u);
        ctx.gpr[4] = 0x3E80u;
        call_here(rt, ctx, 0x08B2E2B8u);
        pending = word(rt, 0x08D69500u);
    }
    ctx.gpr[2] = pending;
}
void func_08B47C00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 length = ctx.gpr[6];
    u32 ok = 0u;
    if (length >= 0x1Cu) {
        call(rt, ctx, 0x08B79A88u, {self, ctx.gpr[5], length});
        set_half(rt, self, length - 0x1Cu);
        ok = 1u;
    }
    ctx.gpr[2] = ok;
}
void func_08B486A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        build_two_parts(rt, ctx);
    }
    tail_call(ctx, 0x08B1FD74u, {self + 0xCu});
}
void func_08B486F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        build_two_parts(rt, ctx);
    }
    tail_call(ctx, 0x08B1FD74u, {self + 0xCu});
}
// Halves f12 and calls 0x08B498AC for two floats; the object gets them at +0 (f1) and +0xC (f0), zeros at +4 and +8.
void func_08B4BDB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[1] = 0x3F000000u;
    ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
    ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[0]);
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
        const u32 object = ctx.gpr[4];
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = frame.at(4u);
        call_here(rt, ctx, 0x08B498ACu);
        ctx.fpr[1] = float_at(rt, frame.at(0u));
        ctx.fpr[0] = float_at(rt, frame.at(4u));
        put(rt, object + 4u, 0u);
        put_float(rt, object + 0xCu, ctx.fpr[0]);
        put_float(rt, object + 0u, ctx.fpr[1]);
        put(rt, object + 8u, 0u);
    }
}
// Halves f12 and calls 0x08B498AC for two floats; the object gets 0 at +0, f0 at +0xC, f1 at +4, and 0 at +8.
void func_08B4BEC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[1] = 0x3F000000u;
    ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
    ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[0]);
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
        const u32 object = ctx.gpr[4];
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = frame.at(4u);
        call_here(rt, ctx, 0x08B498ACu);
        ctx.fpr[1] = float_at(rt, frame.at(0u));
        ctx.fpr[0] = float_at(rt, frame.at(4u));
        put(rt, object + 0u, 0u);
        put_float(rt, object + 0xCu, ctx.fpr[0]);
        put_float(rt, object + 4u, ctx.fpr[1]);
        put(rt, object + 8u, 0u);
    }
}
// Halves f12 and calls 0x08B498AC for two floats; the object gets 0 at +0, f0 at +0xC, f1 at +8, and 0 at +4.
void func_08B4BFE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[1] = 0x3F000000u;
    ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
    ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[0]);
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
        const u32 object = ctx.gpr[4];
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = frame.at(4u);
        call_here(rt, ctx, 0x08B498ACu);
        ctx.fpr[1] = float_at(rt, frame.at(0u));
        ctx.fpr[0] = float_at(rt, frame.at(4u));
        put(rt, object + 0u, 0u);
        put_float(rt, object + 0xCu, ctx.fpr[0]);
        put_float(rt, object + 8u, ctx.fpr[1]);
        put(rt, object + 4u, 0u);
    }
}
// Takes the next byte of the range [base, base + length) at +0x18 / +0x1C with the cursor at +0x20: when one is left, sets
// the flag at +0xC, the byte at +8, its bit 7 inverted at +0x10, advances the cursor and returns 1; else 0.
void func_08B51EE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 base = word(rt, object + 0x18u);
    const u32 length = word(rt, object + 0x1Cu);
    const u32 cursor = word(rt, object + 0x20u);
    ctx.gpr[3] = length;
    u32 result = 0u;
    if (cursor < base + length) {
        put(rt, object + 0xCu, 1u);
        result = 1u;
        ctx.gpr[3] = byte_at(rt, cursor);
        set_byte(rt, object + 8u, ctx.gpr[3]);
        put(rt, object + 0x20u, cursor + 1u);
        set_byte(rt, object + 0x10u, (~byte_at(rt, cursor) >> 7u) & 1u);
    }
    ctx.gpr[2] = result;
}
void func_08B520F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = sext(ctx.gpr[5], 8u);
        call_here(rt, ctx, 0x08B51F38u);
        const u32 record = ctx.gpr[2];
        ctx.gpr[3] = record;
        u32 result = 1u;
        if (record == 0u) {
            result = 0u;
        } else {
            const u32 flag = byte_at(rt, record + 0xCu);
            ctx.gpr[2] = flag;
            ctx.gpr[4] = 0u;
            if (flag != 0u) ctx.gpr[4] = sext(byte_at(rt, ctx.gpr[3] + 4u), 8u);
            if (ctx.gpr[4] != ctx.gpr[16]) result = 0u;
        }
        ctx.gpr[5] = result;
        ctx.gpr[2] = result;
    }
    ctx.gpr[16] = saved_s0;
}
// Calls 0x08B51F38 with s0 = the sign-extended low byte of a1; v0 = 1 unless the returned record is null, or its byte at +0xC
// is set and its sign-extended byte at +4 differs from s0.
void func_08B57F14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    tail_call(ctx, 0x08B57EDCu, {word(rt, self), word(rt, self + 4u), word(rt, self + 8u), word(rt, self + 0xCu)});
}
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
// Copies the 8-byte records of [a0, a1) to the cursor in a2 (two words each; a non-null second word's target gets its word
// incremented); the cursor advances 8 per record. v0 = v1 = the cursor after the loop, a2 = the last record copied, a0 = a1.
void func_08BA8074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[6]; if (G[4] != G[5]) { do { G[6] = G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); put(rt, G[3], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[3] + 4u, G[2]); if (G[2] != 0u) { G[4] = G[2] + 4u; G[2] = word(rt, G[4]) + 1u; put(rt, G[4], G[2]); G[2] = 1u; } } G[4] = G[6] + 8u; G[3] += 8u; } while (G[4] != G[5]); } G[2] = G[3]; }
// Copies the 8-byte records of [a0, a1) to the cursor in a2 (two words each; a non-null second word's target gets its word
// incremented); the cursor advances 8 per record. v0 = v1 = the cursor after the loop, a2 = the last record copied, a0 = a1.
void func_08BA90B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 source = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 cursor = ctx.gpr[6];
    u32 last = cursor;
    if (source != end) {
        do {
            last = source;
            if (cursor != 0u) {
                put(rt, cursor, word(rt, source));
                const u32 link = word(rt, source + 4u);
                put(rt, cursor + 4u, link);
                if (link != 0u) put(rt, link + 4u, word(rt, link + 4u) + 1u);
            }
            source = last + 8u;
            cursor += 8u;
        } while (source != end);
    }
    ctx.gpr[2] = cursor;
    ctx.gpr[3] = cursor;
    ctx.gpr[4] = end;
    ctx.gpr[6] = last;
}
// Copies the 8-byte records of [a0, a1) to the cursor in a2 (two words each; a non-null second word's target gets its word
// incremented); the cursor advances 8 per record. v0 = v1 = the cursor after the loop, a2 = the last record copied, a0 = a1.
void func_08BA9248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[6]; if (G[4] != G[5]) { do { G[6] = G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); put(rt, G[3], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[3] + 4u, G[2]); if (G[2] != 0u) { G[4] = G[2] + 4u; G[2] = word(rt, G[4]) + 1u; put(rt, G[4], G[2]); G[2] = 1u; } } G[4] = G[6] + 8u; G[3] += 8u; } while (G[4] != G[5]); } G[2] = G[3]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BA7F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BA7FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 source = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 cursor = ctx.gpr[6];
    u32 scratch = ctx.gpr[3];
    if (end != source) {
        do {
            if (cursor == 0u) {
                source += 8u;
            } else {
                put(rt, cursor, word(rt, source));
                const u32 link = word(rt, source + 4u);
                put(rt, cursor + 4u, link);
                if (link != 0u) {
                    scratch = link + 4u;
                    put(rt, scratch, word(rt, scratch) + 1u);
                }
                source += 8u;
            }
            cursor += 8u;
        } while (end != source);
    }
    ctx.gpr[2] = cursor;
    ctx.gpr[3] = scratch;
    ctx.gpr[4] = source;
    ctx.gpr[7] = cursor;
}
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BA8114(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BA8164(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BA9158(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BA91A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BA92E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BA9338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Like the copy above, but a null cursor only skips the source record. v0 = the cursor after the loop, a0 = a1, v1 = the
// link pointer of the last non-null link (unchanged when there was none).
void func_08BC099C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Copies the 8-byte pairs [a0, a1) to a2 onward; a pair whose destination is 0 is skipped. A non-null second word is a
// reference whose count at +4 goes up by one. v0 = a3 = the destination after the last pair, a0 = a1, v1 = the last count address (unchanged if none).
void func_08BDBFE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[5] != G[4]) { do { if (G[7] == 0u) G[4] += 8u; else { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[4] += 8u; } G[7] += 8u; } while (G[5] != G[4]); } G[2] = G[7]; }
// Copies the 8-byte pairs [a0, a1) to a2 onward, like func_08BDBFE0 (the end is tested first); a pair whose destination is 0
// is skipped, a non-null second word has its count at +4 raised by one. v0 = the destination after the last pair.
void func_08BDC1D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 source = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 destination = ctx.gpr[6];
    u32 count_address = ctx.gpr[3];
    while (source != end) {
        if (destination == 0u) {
            source += 8u;
        } else {
            put(rt, destination, word(rt, source));
            const u32 second = word(rt, source + 4u);
            put(rt, destination + 4u, second);
            if (second != 0u) {
                count_address = second + 4u;
                put(rt, count_address, word(rt, count_address) + 1u);
            }
            source += 8u;
        }
        destination += 8u;
    }
    ctx.gpr[2] = destination;
    ctx.gpr[3] = count_address;
    ctx.gpr[4] = source;
    ctx.gpr[7] = destination;
}
// Copies the 8-byte pairs [a0, a1) to a2 onward, like func_08BDBFE0 but with a2 kept as the source of the last pair and
// v0 = v1 = the destination after the last pair (the destination is a2 itself when the range is empty). A null destination skips the copy;
// a non-null second word has its count at +4 raised by one.
void func_08BDC080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 source = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 destination = ctx.gpr[6];
    u32 current = ctx.gpr[6];
    if (source != end) {
        do {
            current = source;
            if (destination != 0u) {
                put(rt, destination, word(rt, source));
                const u32 second = word(rt, source + 4u);
                put(rt, destination + 4u, second);
                if (second != 0u) {
                    const u32 count_address = second + 4u;
                    put(rt, count_address, word(rt, count_address) + 1u);
                }
            }
            source = current + 8u;
            destination += 8u;
        } while (source != end);
    }
    ctx.gpr[2] = destination;
    ctx.gpr[3] = destination;
    ctx.gpr[4] = source;
    ctx.gpr[6] = current;
}
// Makes an 8-byte block (0x08B62344), sets its first word to 0x08CC4F50 and initialises its part at +4 with 0x08C7464C,
// with a1 = the caller's a0 + 4. Returns the block.
void func_08BC30C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[17] = ctx.gpr[4];
    ctx.gpr[4] = 8u;
    call_here(rt, ctx, 0x08B62344u);
    ctx.gpr[16] = ctx.gpr[2];
    ctx.gpr[2] = 0x08CC4F50u;
    put(rt, ctx.gpr[16], ctx.gpr[2]);
    ctx.gpr[5] = ctx.gpr[17] + 4u;
    ctx.gpr[4] = ctx.gpr[16] + 4u;
    call_here(rt, ctx, 0x08C7464Cu);
    ctx.gpr[2] = ctx.gpr[16];
}
// func_08BC30C4 with other constants:
void func_08BC3074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[17] = ctx.gpr[4];
    ctx.gpr[4] = 8u;
    call_here(rt, ctx, 0x08B62344u);
    ctx.gpr[16] = ctx.gpr[2];
    ctx.gpr[2] = 0x08CC4F08u;
    put(rt, ctx.gpr[16], ctx.gpr[2]);
    ctx.gpr[5] = ctx.gpr[17] + 4u;
    ctx.gpr[4] = ctx.gpr[16] + 4u;
    call_here(rt, ctx, 0x08B9432Cu);
    ctx.gpr[2] = ctx.gpr[16];
}
// Allocates 0xC bytes (0x08AF1060). When that gives a block: word +0 = 0x08CC54C8, +4 = the caller's a0, +8 = the word at the caller's a1. Returns the block.
void func_08BD2EB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[17] = ctx.gpr[4];
    ctx.gpr[4] = 0xCu;
    ctx.gpr[16] = ctx.gpr[5];
    call_here(rt, ctx, 0x08AF1060u);
    ctx.gpr[3] = high_half(0x08CC54C8u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = word(rt, ctx.gpr[16]);
        ctx.gpr[3] = 0x08CC54C8u;
        put(rt, ctx.gpr[2], ctx.gpr[3]);
        put(rt, ctx.gpr[2] + 8u, ctx.gpr[4]);
        put(rt, ctx.gpr[2] + 4u, ctx.gpr[17]);
    }
}
// Allocates 0xC bytes (0x08AF1060). When that gives a block: word +0 = 0x08CC5500, +4 = the caller's a0, halfword +8 = the halfword at the caller's a1.
// Returns the block.
void func_08BD32A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[17] = ctx.gpr[4];
    ctx.gpr[4] = 0xCu;
    ctx.gpr[16] = ctx.gpr[5];
    call_here(rt, ctx, 0x08AF1060u);
    ctx.gpr[3] = high_half(0x08CC5500u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = half_at(rt, ctx.gpr[16]);
        ctx.gpr[3] = 0x08CC5500u;
        put(rt, ctx.gpr[2], ctx.gpr[3]);
        set_half(rt, ctx.gpr[2] + 8u, ctx.gpr[4]);
        put(rt, ctx.gpr[2] + 4u, ctx.gpr[17]);
    }
}
// Calls 0x08B5C094 on a1 (the word at a1 is kept), 0x08A5B9EC on a1 + 8, then 0x08A5BC54 on a1 with a1 = 0xC and a2 = 4.
// Returns the kept word.
void func_08BEDE24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[4] = ctx.gpr[5];
    ctx.gpr[16] = ctx.gpr[5];
    ctx.gpr[17] = word(rt, ctx.gpr[5]);
    call_here(rt, ctx, 0x08B5C094u);
    ctx.gpr[4] = ctx.gpr[16] + 8u;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = ctx.gpr[16];
    ctx.gpr[5] = 0xCu;
    ctx.gpr[6] = 4u;
    call_here(rt, ctx, 0x08A5BC54u);
    ctx.gpr[2] = ctx.gpr[17];
}
// For each 16-byte element from a0 up to a1, calls 0x089641C4(element, a2). s2 keeps a2 for every call.
void func_08C06634(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    ctx.gpr[18] = argument;
    ctx.gpr[17] = end;
    if (end != begin) {
        u32 element = begin;
        do {
            ctx.gpr[16] = element;
            ctx.gpr[4] = element;
            ctx.gpr[5] = argument;
            call_here(rt, ctx, 0x089641C4u);
            element = ctx.gpr[16] + 0x10u;
            ctx.gpr[4] = element;
            ctx.gpr[16] = element;
        } while (end != element);
    }
}
// For each 16-byte element from a0 up to a1, calls 0x089FB570(element, a2). s2 keeps a2 for every call.
void func_08C1222C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    ctx.gpr[18] = argument;
    ctx.gpr[17] = end;
    if (end != begin) {
        u32 element = begin;
        do {
            ctx.gpr[16] = element;
            ctx.gpr[4] = element;
            ctx.gpr[5] = argument;
            call_here(rt, ctx, 0x089FB570u);
            element = ctx.gpr[16] + 0x10u;
            ctx.gpr[4] = element;
            ctx.gpr[16] = element;
        } while (end != element);
    }
}
// For each 4-byte element from a0 up to a1, calls 0x08A6A23C(element, a2). s2 keeps a2 for every call.
void func_08C24F48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; if (G[5] != G[4]) { G[16] = G[4]; do { G[5] = G[18]; call_here(rt, ctx, 0x08A6A23Cu); G[4] = G[16] + 0x4u; G[16] = G[4]; } while (G[17] != G[4]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// For each 4-byte element from a0 up to a1, calls 0x08B855E0(element, a2). s2 keeps a2 for every call.
void func_08C30ED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    ctx.gpr[18] = argument;
    ctx.gpr[17] = end;
    if (end != begin) {
        u32 element = begin;
        do {
            ctx.gpr[16] = element;
            ctx.gpr[4] = element;
            ctx.gpr[5] = argument;
            call_here(rt, ctx, 0x08B855E0u);
            element = ctx.gpr[16] + 0x4u;
            ctx.gpr[4] = element;
            ctx.gpr[16] = element;
        } while (end != element);
    }
}
// Sets the object at a0 to vtable 0x08CD4108 and its part at +0xC with 0x08C00860 (a1 = the word at +8 of that part),
// calls 0x08A5B9EC on its +8 part, sets the vtable to 0x08CD1F30 and tail-calls 0x08A5B9EC on its +4 part.
void func_08C2815C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[2] = 0x08CD4108u;
        ctx.gpr[16] = ctx.gpr[4];
        ctx.gpr[4] += 0xCu;
        put(rt, ctx.gpr[16], ctx.gpr[2]);
        ctx.gpr[5] = word(rt, ctx.gpr[4] + 8u);
        call_here(rt, ctx, 0x08C00860u);
        ctx.gpr[4] = ctx.gpr[16] + 8u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[2] = 0x08CD1F30u;
        put(rt, ctx.gpr[16], ctx.gpr[2]);
        ctx.gpr[4] = ctx.gpr[16] + 4u;
    }
    tail_call(ctx, 0x08A5B9ECu, {});
}
// Leaf, no frame. Rounds the word at +4 of the struct at a0 up to 128 bytes and the word at +0xC the same way. Adds a1 (signed)
// times the rounded +0xC to the rounded +4 in the 64-bit hi:lo accumulator. Returns the low word when it is below the sum of the
// unrounded +4 and +8 words, else 0. a0 = 1 or 0 accordingly, a1 = the word at +8.
void func_08C3C3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 multiplier = ctx.gpr[5];
    ctx.gpr[6] = multiplier;
    ctx.gpr[3] = object;
    if (static_cast<s32>(multiplier) < 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 first = word(rt, object + 4u);
    const u32 second = word(rt, object + 0xCu);
    const u32 third = word(rt, object + 8u);
    const u32 rounded_first = (first + 0x7Fu) & ~0x7Fu;
    const u32 rounded_second = (second + 0x7Fu) & ~0x7Fu;
    const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(multiplier)) * static_cast<s32>(rounded_second);
    const std::uint64_t accumulator =
        ((static_cast<std::uint64_t>(ctx.hi) << 32) | rounded_first) + static_cast<std::uint64_t>(product);
    ctx.lo = static_cast<std::uint32_t>(accumulator);
    ctx.hi = static_cast<std::uint32_t>(accumulator >> 32);
    const u32 low = ctx.lo;
    const bool below = low < first + third;
    ctx.gpr[5] = third;
    ctx.gpr[3] = low;
    ctx.gpr[4] = below ? 1u : 0u;
    ctx.gpr[2] = below ? low : 0u;
}
void func_08C4F218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_range(rt, ctx);
}
// Releases (0x08B61FC0) every non-null word of the 16-byte-stride range [a0, a1). a0 is left as the last word read.
void func_08C50744(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; while (G[16] != G[17]) { G[2] = word(rt, G[16]); G[16] += 0x10u; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); } } G[16] = s0; G[17] = s1; }
// Sets the object at a0 to vtable 0x08CDC298, calls 0x08C78130 on it and 0x08B61708 on its +0x24 part, then sets the vtable to
// 0x08CDBDF0 and tail-calls 0x08B5D34C on its +0x1C part.
void func_08C5457C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[2] = 0x08CDC298u;
        ctx.gpr[17] = ctx.gpr[4];
        put(rt, ctx.gpr[4], ctx.gpr[2]);
        call_here(rt, ctx, 0x08C78130u);
        ctx.gpr[4] = ctx.gpr[17] + 0x24u;
        call_here(rt, ctx, 0x08B61708u);
        ctx.gpr[2] = 0x08CDBDF0u;
        put(rt, ctx.gpr[17], ctx.gpr[2]);
        ctx.gpr[4] = ctx.gpr[17] + 0x1Cu;
    }
    tail_call(ctx, 0x08B5D34Cu, {});
}
// Sets the object at a0 to vtable 0x08CDC298, calls 0x08C78130 on it and 0x08B61708 on its +0x24 part, then sets the vtable to
// 0x08CDBDF0 and tail-calls 0x08B5D34C on its +0x1C part (same as func_08C5457C).
void func_08C545EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[2] = 0x08CDC298u;
        ctx.gpr[17] = ctx.gpr[4];
        put(rt, ctx.gpr[4], ctx.gpr[2]);
        call_here(rt, ctx, 0x08C78130u);
        ctx.gpr[4] = ctx.gpr[17] + 0x24u;
        call_here(rt, ctx, 0x08B61708u);
        ctx.gpr[2] = 0x08CDBDF0u;
        put(rt, ctx.gpr[17], ctx.gpr[2]);
        ctx.gpr[4] = ctx.gpr[17] + 0x1Cu;
    }
    tail_call(ctx, 0x08B5D34Cu, {});
}
// Calls 0x08C5F3E4 with a0 = a3, a1 = a1's low byte sign-extended, a2 = a4, a3 = a5, t0 = a2, t1 = the word at t2 and t2 = 1.
// Then stores a2 at the address that t2 held on entry.
void func_08C5F858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 out_pointer = ctx.gpr[10];
    const u32 value = ctx.gpr[6];
    const u32 pointed_word = word(rt, out_pointer);
    ctx.gpr[17] = out_pointer;
    ctx.gpr[16] = value;
    ctx.gpr[4] = ctx.gpr[7];
    ctx.gpr[7] = ctx.gpr[9];
    ctx.gpr[5] = sext(ctx.gpr[5], 8u);  // seb: the low byte, sign-extended
    ctx.gpr[6] = ctx.gpr[8];
    ctx.gpr[8] = value;
    ctx.gpr[9] = pointed_word;
    ctx.gpr[10] = 1u;
    call_here(rt, ctx, 0x08C5F3E4u);
    put(rt, out_pointer, value);
}
// 0x08C6A670: copies a1's two words to sp+0x10/sp+0x14 and a2's two words to sp+8/sp+0xC (s0 and s1 are saved but unused)
// and calls 0x08C699FC(a0, sp+0x10, sp+8); v0 is that call's result.
void func_08C6A670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}});
    const u32 left_low = word(rt, ctx.gpr[5]), left_high = word(rt, ctx.gpr[5] + 0x4u);
    const u32 right_low = word(rt, ctx.gpr[6]), right_high = word(rt, ctx.gpr[6] + 0x4u);
    put(rt, frame.at(0x10u), left_low);
    put(rt, frame.at(0x14u), left_high);
    put(rt, frame.at(0x8u), right_low);
    put(rt, frame.at(0xCu), right_high);
    call_set(rt, ctx, 0x08C699FCu, {ctx.gpr[4], frame.at(0x10u), frame.at(0x8u), ctx.gpr[7], ctx.gpr[8], ctx.gpr[9]});
}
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
// 0x08C6EDBC: the same pair forwarding as func_08C6E03C, calling 0x08C6E08C.
void func_08C6EDBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); G[11] = word(rt, G[6]); G[2] = word(rt, G[5] + 4u); G[3] = word(rt, G[5]); G[10] = word(rt, G[6] + 4u); G[5] = frame.at(0x10u); G[6] = frame.at(8u); put(rt, frame.at(0x14u), G[2]); put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0xCu), G[10]); put(rt, frame.at(8u), G[11]); call_here(rt, ctx, 0x08C6E08Cu); } }
// 0x08C73CA4: calls 0x08B35F60(a1, a1, a2), then tail-calls 0x08C735D0(a0, a1, a2, result) with the caller's own arguments.
void func_08C73CA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    u32 derived = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        derived = call(rt, ctx, 0x08B35F60u, {first, first, third});
    }
    tail_call(ctx, 0x08C735D0u, {self, first, third, derived});
}
// 0x08C7546C: calls 0x08B35F60(a2, a1, a2), then tail-calls 0x08C752BC(a0, a1, a2, result) with the caller's own arguments.
void func_08C7546C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[4] = G[6]; G[16] = G[6]; call_here(rt, ctx, 0x08B35F60u); G[7] = G[2]; G[4] = G[17]; G[5] = G[18]; G[6] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08C752BCu); }
// 0x08C751C8: 0x08C74B68(a0, a1 - *a0, a2 - a1, 0); then stores -1 before the new *a0 and returns the new *a0 plus that offset.
void func_08C751C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5] - G[2]; G[6] -= G[5]; G[5] = G[16]; G[17] = G[4]; G[7] = 0u; call_here(rt, ctx, 0x08C74B68u); G[3] = 0xFFFFFFFFu; G[2] = word(rt, G[17]); put(rt, G[2] - 4u, G[3]); G[2] += G[16]; } G[16] = s0; G[17] = s1; }
// 0x08C75218: like func_08C751C8 but with the length argument fixed at 1: 0x08C74B68(a0, a1 - *a0, 1, 0).
void func_08C75218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5] - G[2]; G[6] = 1u; G[5] = G[16]; G[17] = G[4]; G[7] = 0u; call_here(rt, ctx, 0x08C74B68u); G[3] = 0xFFFFFFFFu; G[2] = word(rt, G[17]); put(rt, G[2] - 4u, G[3]); G[2] += G[16]; } G[16] = s0; G[17] = s1; }
// 0x08C755F8: stores *a1 into *a0, first letting 0x08C75524(a1) refresh it when the word before *a1 is not negative; v0 is a0.
void func_08C755F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    ctx.gpr[3] = word(rt, source);
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<s32>(word(rt, ctx.gpr[3] - 0x4u)) >= 0) {
            call(rt, ctx, 0x08C75524u, {source});
            ctx.gpr[3] = word(rt, source);
        }
    }
    put(rt, destination, ctx.gpr[3]);
    ctx.gpr[2] = destination;
}
// 0x08C786B4: destructor-shaped — puts 0x08CDC298 at *a0, runs 0x08C78130(a0), releases a0+0x24, replaces the word with
// 0x08CDBDF0 and tail-calls 0x08B5D34C(a0+0x1C).
void func_08C786B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDC298u);
        call(rt, ctx, 0x08C78130u, {self});
        call(rt, ctx, 0x08B61708u, {self + 0x24u});
        put(rt, self, 0x08CDBDF0u);
    }
    ctx.gpr[2] = 0x08CDBDF0u;
    tail_call(ctx, 0x08B5D34Cu, {self + 0x1Cu});
}
// 0x08C787F8: the same destructor shape as func_08C786B4, calling the same helpers.
void func_08C787F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDC298u);
        call(rt, ctx, 0x08C78130u, {self});
        call(rt, ctx, 0x08B61708u, {self + 0x24u});
        put(rt, self, 0x08CDBDF0u);
    }
    ctx.gpr[2] = 0x08CDBDF0u;
    tail_call(ctx, 0x08B5D34Cu, {self + 0x1Cu});
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_185
} // namespace gt::game

#define HOT185(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_185::name, gt::ReturnKind::kind)
HOT185(0x088246C0u, func_088246C0, Word);
HOT185(0x08886A60u, func_08886A60, Word);
HOT185(0x0882AF64u, func_0882AF64, Word);
HOT185(0x0886A950u, func_0886A950, Word);
HOT185(0x0886AE8Cu, func_0886AE8C, Word);
// HOT185(0x08875D60u, func_08875D60, Word);  // a synthetic case mismatched: to fix
HOT185(0x088811F8u, func_088811F8, Word);
HOT185(0x088811A8u, func_088811A8, Word);
HOT185(0x08885558u, func_08885558, Word);
HOT185(0x08894A38u, func_08894A38, Word);
// HOT185(0x088A9DF8u, func_088A9DF8, Word);  // no comparable synthetic case yet
// HOT185(0x088B1418u, func_088B1418, Word);  // no comparable synthetic case yet
HOT185(0x088B6698u, func_088B6698, Word);
HOT185(0x088BB5ECu, func_088BB5EC, Float);
HOT185(0x088C4A40u, func_088C4A40, Float);
HOT185(0x088C4A90u, func_088C4A90, Float);
HOT185(0x088C4AE0u, func_088C4AE0, Float);
HOT185(0x088C5658u, func_088C5658, Word);
HOT185(0x088CD5DCu, func_088CD5DC, Word);
HOT185(0x088CEF98u, func_088CEF98, Float);
HOT185(0x088D6A50u, func_088D6A50, Word);
HOT185(0x088DA460u, func_088DA460, Float);
HOT185(0x088DB4A8u, func_088DB4A8, Word);
// HOT185(0x088E47B4u, func_088E47B4, Word);  // no comparable synthetic case yet
HOT185(0x088EB30Cu, func_088EB30C, Word);
HOT185(0x088ECEECu, func_088ECEEC, Word);
HOT185(0x088F29ECu, func_088F29EC, Word);
HOT185(0x088F4104u, func_088F4104, Word);
HOT185(0x088F3254u, func_088F3254, Word);
HOT185(0x088F7440u, func_088F7440, Word);
HOT185(0x08905A94u, func_08905A94, Word);
HOT185(0x089062A8u, func_089062A8, Word);
HOT185(0x08911130u, func_08911130, Word);
HOT185(0x0891A5B8u, func_0891A5B8, Word);
HOT185(0x0891A724u, func_0891A724, Word);
HOT185(0x0892629Cu, func_0892629C, Word);
// HOT185(0x08925C2Cu, func_08925C2C, Float);  // no comparable synthetic case yet
// HOT185(0x08938088u, func_08938088, Word);  // no comparable synthetic case yet
HOT185(0x0893E0A4u, func_0893E0A4, Word);
HOT185(0x089401ACu, func_089401AC, Float);
HOT185(0x08940BA8u, func_08940BA8, Word);
HOT185(0x08949A18u, func_08949A18, Word);
HOT185(0x08952550u, func_08952550, Float);
HOT185(0x0896B700u, func_0896B700, Float);
HOT185(0x0896B97Cu, func_0896B97C, Float);
HOT185(0x089798C0u, func_089798C0, Word);
HOT185(0x0898944Cu, func_0898944C, Word);
// HOT185(0x08993F1Cu, func_08993F1C, Word);  // no comparable synthetic case yet
// HOT185(0x0899A490u, func_0899A490, Word);  // no comparable synthetic case yet
HOT185(0x08996200u, func_08996200, Word);
HOT185(0x0899639Cu, func_0899639C, Word);
HOT185(0x089996B8u, func_089996B8, Float);
HOT185(0x089A2FCCu, func_089A2FCC, Word);
HOT185(0x089A5360u, func_089A5360, Word);
HOT185(0x089A8920u, func_089A8920, Word);
HOT185(0x089B30A8u, func_089B30A8, Word);
HOT185(0x089C3684u, func_089C3684, Word);
HOT185(0x089C3634u, func_089C3634, Word);
HOT185(0x089CC7A8u, func_089CC7A8, Word);
HOT185(0x089CF7C8u, func_089CF7C8, Word);
HOT185(0x089D7530u, func_089D7530, Word);
HOT185(0x089D86E8u, func_089D86E8, Word);
HOT185(0x089E4E3Cu, func_089E4E3C, Float);
HOT185(0x089E56D4u, func_089E56D4, Float);
HOT185(0x089F6218u, func_089F6218, Word);
HOT185(0x089FCA20u, func_089FCA20, Word);
HOT185(0x08A6C5D0u, func_08A6C5D0, Word);
// HOT185(0x08A003F8u, func_08A003F8, Word);  // no comparable synthetic case yet
HOT185(0x08A0AF60u, func_08A0AF60, Word);
HOT185(0x08A0AFB0u, func_08A0AFB0, Word);
HOT185(0x08A0B000u, func_08A0B000, Word);
HOT185(0x08A13604u, func_08A13604, Word);
HOT185(0x08A154E4u, func_08A154E4, Word);
HOT185(0x08A2055Cu, func_08A2055C, Word);
// HOT185(0x08A205ACu, func_08A205AC, Word);  // no comparable synthetic case yet
// HOT185(0x08A2B6A4u, func_08A2B6A4, Word);  // no comparable synthetic case yet
// HOT185(0x08A2B8D8u, func_08A2B8D8, Word);  // no comparable synthetic case yet
HOT185(0x08A2F858u, func_08A2F858, Word);
HOT185(0x08A30418u, func_08A30418, Word);
HOT185(0x08A30870u, func_08A30870, Word);
HOT185(0x08A30918u, func_08A30918, Word);
HOT185(0x08A30D5Cu, func_08A30D5C, Word);
HOT185(0x08A340DCu, func_08A340DC, Word);
HOT185(0x08A350C4u, func_08A350C4, Word);
HOT185(0x08A3A348u, func_08A3A348, Word);
HOT185(0x08A3A3E4u, func_08A3A3E4, Word);
// HOT185(0x08A3D8F0u, func_08A3D8F0, Word);  // no comparable synthetic case yet
// HOT185(0x08A4A350u, func_08A4A350, Word);  // no comparable synthetic case yet
HOT185(0x08A4DEC8u, func_08A4DEC8, Word);
HOT185(0x08A4F6ECu, func_08A4F6EC, Word);
HOT185(0x08A56974u, func_08A56974, Word);
HOT185(0x08A58054u, func_08A58054, Word);
// HOT185(0x08A612C0u, func_08A612C0, Word);  // no comparable synthetic case yet
HOT185(0x08A5EA7Cu, func_08A5EA7C, Word);
HOT185(0x08A5F054u, func_08A5F054, Word);
HOT185(0x08A65494u, func_08A65494, Word);
HOT185(0x08A65894u, func_08A65894, Word);
HOT185(0x08A6B590u, func_08A6B590, Word);
HOT185(0x08A82AF0u, func_08A82AF0, Word);
HOT185(0x08A8A888u, func_08A8A888, Word);
HOT185(0x08A83C20u, func_08A83C20, Word);
HOT185(0x08A841A4u, func_08A841A4, Word);
HOT185(0x08A86F58u, func_08A86F58, Word);
// HOT185(0x08AA8F38u, func_08AA8F38, Word);  // no comparable synthetic case yet
HOT185(0x08AAB760u, func_08AAB760, Word);
HOT185(0x08AAB7B0u, func_08AAB7B0, Word);
HOT185(0x08AAB800u, func_08AAB800, Word);
HOT185(0x08AAB850u, func_08AAB850, Word);
HOT185(0x08AAB8F0u, func_08AAB8F0, Word);
// HOT185(0x08AB6F7Cu, func_08AB6F7C, Word);  // no comparable synthetic case yet
HOT185(0x08AB7004u, func_08AB7004, Word);
// HOT185(0x08AB7054u, func_08AB7054, Word);  // no comparable synthetic case yet
HOT185(0x08ABA914u, func_08ABA914, Word);
HOT185(0x08ABDCF8u, func_08ABDCF8, Word);
HOT185(0x08ABDDB0u, func_08ABDDB0, Word);
HOT185(0x08AC2FE0u, func_08AC2FE0, Word);
HOT185(0x08AC508Cu, func_08AC508C, Word);
HOT185(0x08AC646Cu, func_08AC646C, Word);
HOT185(0x08AC641Cu, func_08AC641C, Word);
HOT185(0x08AC99A4u, func_08AC99A4, Word);
HOT185(0x08ACA584u, func_08ACA584, Word);
HOT185(0x08ACA5D4u, func_08ACA5D4, Word);
HOT185(0x08ACA624u, func_08ACA624, Word);
HOT185(0x08AD8464u, func_08AD8464, Word);
HOT185(0x08ADA4D8u, func_08ADA4D8, Word);
HOT185(0x08ADB938u, func_08ADB938, Word);
HOT185(0x08AE44C8u, func_08AE44C8, Word);
HOT185(0x08AE4518u, func_08AE4518, Word);
HOT185(0x08AE47C4u, func_08AE47C4, Word);
HOT185(0x08AED9D0u, func_08AED9D0, Word);
HOT185(0x08AF6FE0u, func_08AF6FE0, Word);
HOT185(0x08B0B87Cu, func_08B0B87C, Word);
HOT185(0x08B0C4B8u, func_08B0C4B8, Word);
HOT185(0x08B0CEFCu, func_08B0CEFC, Word);
HOT185(0x08B0CF4Cu, func_08B0CF4C, Word);
HOT185(0x08B0CF9Cu, func_08B0CF9C, Word);
HOT185(0x08B1039Cu, func_08B1039C, Word);
HOT185(0x08B104F8u, func_08B104F8, Word);
// HOT185(0x08B10C74u, func_08B10C74, Word);  // no comparable synthetic case yet
// HOT185(0x08B2235Cu, func_08B2235C, Word);  // no comparable synthetic case yet
// HOT185(0x08B15360u, func_08B15360, Word);  // no comparable synthetic case yet
HOT185(0x08B2246Cu, func_08B2246C, Word);
HOT185(0x08B224BCu, func_08B224BC, Word);
HOT185(0x08B241E8u, func_08B241E8, Word);
HOT185(0x08B2DE94u, func_08B2DE94, Word);
HOT185(0x08B2F854u, func_08B2F854, Word);
// HOT185(0x08B31A64u, func_08B31A64, Word);  // no comparable synthetic case yet
HOT185(0x08B33A7Cu, func_08B33A7C, Word);
HOT185(0x08B38074u, func_08B38074, Word);
HOT185(0x08B40860u, func_08B40860, Word);
HOT185(0x08B47C00u, func_08B47C00, Word);
HOT185(0x08B486A8u, func_08B486A8, Word);
HOT185(0x08B486F8u, func_08B486F8, Word);
HOT185(0x08B4BDB0u, func_08B4BDB0, Word);
HOT185(0x08B4BEC8u, func_08B4BEC8, Word);
HOT185(0x08B4BFE0u, func_08B4BFE0, Word);
HOT185(0x08B51EE8u, func_08B51EE8, Word);
HOT185(0x08B520F8u, func_08B520F8, Word);
HOT185(0x08B57F14u, func_08B57F14, Word);
HOT185(0x08B60A30u, func_08B60A30, Word);
HOT185(0x08B60A94u, func_08B60A94, Word);
HOT185(0x08B60B64u, func_08B60B64, Word);
HOT185(0x08B60BC8u, func_08B60BC8, Word);
HOT185(0x08B60EDCu, func_08B60EDC, Word);
HOT185(0x08B60F40u, func_08B60F40, Word);
// HOT185(0x08BA7EE4u, func_08BA7EE4, Word);  // no comparable synthetic case yet
HOT185(0x08BA8074u, func_08BA8074, Word);
HOT185(0x08BA90B8u, func_08BA90B8, Word);
HOT185(0x08BA9248u, func_08BA9248, Word);
HOT185(0x08BA7F84u, func_08BA7F84, Word);
HOT185(0x08BA7FD4u, func_08BA7FD4, Word);
// HOT185(0x08BA8114u, func_08BA8114, Word);  // no comparable synthetic case yet
// HOT185(0x08BA8164u, func_08BA8164, Word);  // no comparable synthetic case yet
HOT185(0x08BA9158u, func_08BA9158, Word);
HOT185(0x08BA91A8u, func_08BA91A8, Word);
HOT185(0x08BA92E8u, func_08BA92E8, Word);
HOT185(0x08BA9338u, func_08BA9338, Word);
// HOT185(0x08BC099Cu, func_08BC099C, Word);  // no comparable synthetic case yet
HOT185(0x08BDBFE0u, func_08BDBFE0, Word);
HOT185(0x08BDC1D8u, func_08BDC1D8, Word);
HOT185(0x08BDC080u, func_08BDC080, Word);
HOT185(0x08BC30C4u, func_08BC30C4, Word);
HOT185(0x08BC3074u, func_08BC3074, Word);
HOT185(0x08BD2EB4u, func_08BD2EB4, Word);
HOT185(0x08BD32A8u, func_08BD32A8, Word);
HOT185(0x08BEDE24u, func_08BEDE24, Word);
HOT185(0x08C06634u, func_08C06634, Word);
HOT185(0x08C1222Cu, func_08C1222C, Word);
// HOT185(0x08C24F48u, func_08C24F48, Word);  // no comparable synthetic case yet
HOT185(0x08C30ED8u, func_08C30ED8, Word);
HOT185(0x08C2815Cu, func_08C2815C, Word);
HOT185(0x08C3C3C8u, func_08C3C3C8, Word);
HOT185(0x08C4F218u, func_08C4F218, Word);
// HOT185(0x08C50744u, func_08C50744, Word);  // no comparable synthetic case yet
HOT185(0x08C5457Cu, func_08C5457C, Word);
HOT185(0x08C545ECu, func_08C545EC, Word);
HOT185(0x08C5F858u, func_08C5F858, Word);
HOT185(0x08C6A670u, func_08C6A670, Word);
// HOT185(0x08C6B8ACu, func_08C6B8AC, Word);  // no comparable synthetic case yet
// HOT185(0x08C6C51Cu, func_08C6C51C, Word);  // no comparable synthetic case yet
// HOT185(0x08C6D258u, func_08C6D258, Word);  // no comparable synthetic case yet
// HOT185(0x08C6E03Cu, func_08C6E03C, Word);  // no comparable synthetic case yet
HOT185(0x08C6EDBCu, func_08C6EDBC, Word);
HOT185(0x08C73CA4u, func_08C73CA4, Word);
HOT185(0x08C7546Cu, func_08C7546C, Word);
// HOT185(0x08C751C8u, func_08C751C8, Word);  // no comparable synthetic case yet
// HOT185(0x08C75218u, func_08C75218, Word);  // no comparable synthetic case yet
HOT185(0x08C755F8u, func_08C755F8, Word);
HOT185(0x08C786B4u, func_08C786B4, Word);
HOT185(0x08C787F8u, func_08C787F8, Word);
