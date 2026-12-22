// Hot batch 191: twenty-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_191 {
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
// Fill `count` slots (`step` bytes apart, from dest) with copies of `source` through `construct(dest, source)`; null slots skipped.
void construct_copies(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 construct, u32 step) {
    u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) call(rt, ctx, construct, {dest, source});
        dest += step;
    } while (count != done);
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

void func_08B85A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x08A76ABCu, 4u);
}
void func_08C02760(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x08A1A718u, 4u);
}
void func_08C0282C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x08A1A718u, 4u);
}
void func_08C067F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x0896418Cu, 0x10u);
}
void func_08C068C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x0896418Cu, 0x10u);
}
void func_08C123F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x089FA280u, 0x10u);
}
void func_08C1251C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x089FA280u, 0x10u);
}
void func_08C25104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x08A6972Cu, 4u);
}
void func_08C30D44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    construct_copies(rt, ctx, 0x08B88F44u, 4u);
}
// 0x0886FAF8 (a0 = the object): a destructor: the owner at +0x0C is released through its own first virtual, called with the
// owner and the object's +0x0C word; both words are then cleared and the object's vtable set to the base's.
void func_0886FAF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 holder = object + 0xCu;
    put(rt, object, 0x08CBF840u);
    // beqz delay slot: a0 = the owner even when it is null
    const u32 owner = word(rt, holder + 0x4u);
    ctx.gpr[4] = owner;
    ctx.gpr[3] = owner;
    if (owner != 0u) {
        // v1 = the owner's vtable, v0 = its first slot, as the asm leaves them for the call
        const u32 vtable = word(rt, owner);
        const u32 release = word(rt, vtable);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = release;
        call_set(rt, ctx, release, {owner, word(rt, object + 0xCu)});
        put(rt, object + 0xCu, 0u);
        put(rt, holder + 0x4u, 0u);
    }
    put(rt, object, 0x08CBF428u);
    ctx.gpr[2] = 0x08CBF428u;
}
void func_0886FE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 holder = object + 0xCu;
    put(rt, object, 0x08CBF890u);
    const u32 owner = word(rt, holder + 0x4u);
    ctx.gpr[4] = owner;
    ctx.gpr[3] = owner;
    if (owner != 0u) {
        // v1 = the owner's vtable, v0 = its first slot, as the asm leaves them for the call
        const u32 vtable = word(rt, owner);
        const u32 release = word(rt, vtable);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = release;
        call_set(rt, ctx, release, {owner, word(rt, object + 0xCu)});
        put(rt, object + 0xCu, 0u);
        put(rt, holder + 0x4u, 0u);
    }
    put(rt, object, 0x08CBF428u);
    ctx.gpr[2] = 0x08CBF428u;
}
void func_0886FFFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 holder = object + 0xCu;
    put(rt, object, 0x08CBF8B8u);
    const u32 owner = word(rt, holder + 0x4u);
    ctx.gpr[4] = owner;
    ctx.gpr[3] = owner;
    if (owner != 0u) {
        // v1 = the owner's vtable, v0 = its first slot, as the asm leaves them for the call
        const u32 vtable = word(rt, owner);
        const u32 release = word(rt, vtable);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = release;
        call_set(rt, ctx, release, {owner, word(rt, object + 0xCu)});
        put(rt, object + 0xCu, 0u);
        put(rt, holder + 0x4u, 0u);
    }
    put(rt, object, 0x08CBF428u);
    ctx.gpr[2] = 0x08CBF428u;
}
void func_088701A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 holder = object + 0xCu;
    put(rt, object, 0x08CBF8E0u);
    const u32 owner = word(rt, holder + 0x4u);
    ctx.gpr[4] = owner;
    ctx.gpr[3] = owner;
    if (owner != 0u) {
        // v1 = the owner's vtable, v0 = its first slot, as the asm leaves them for the call
        const u32 vtable = word(rt, owner);
        const u32 release = word(rt, vtable);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = release;
        call_set(rt, ctx, release, {owner, word(rt, object + 0xCu)});
        put(rt, object + 0xCu, 0u);
        put(rt, holder + 0x4u, 0u);
    }
    put(rt, object, 0x08CBF428u);
    ctx.gpr[2] = 0x08CBF428u;
}
void func_08880980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 holder = object + 0xCu;
    put(rt, object, 0x08CC12A0u);
    const u32 owner = word(rt, holder + 0x4u);
    ctx.gpr[4] = owner;
    ctx.gpr[3] = owner;
    if (owner != 0u) {
        // v1 = the owner's vtable, v0 = its first slot, as the asm leaves them for the call
        const u32 vtable = word(rt, owner);
        const u32 release = word(rt, vtable);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = release;
        call_set(rt, ctx, release, {owner, word(rt, object + 0xCu)});
        put(rt, object + 0xCu, 0u);
        put(rt, holder + 0x4u, 0u);
    }
    put(rt, object, 0x08CBF428u);
    ctx.gpr[2] = 0x08CBF428u;
}
// 0x08BBB0DC (a0 = the object): the same destructor shape with its owner pair at +0x08 / +0x0C and the base vtable 0x08CBF518.
void func_08BBB0DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 holder = object + 0x8u;
    put(rt, object, 0x08CC3F38u);
    // beqz delay slot: a0 = the owner even when it is null
    const u32 owner = word(rt, holder + 0x4u);
    ctx.gpr[4] = owner;
    ctx.gpr[3] = owner;
    if (owner != 0u) {
        // v1 = the owner's vtable, v0 = its first slot, as the asm leaves them for the call
        const u32 vtable = word(rt, owner);
        const u32 release = word(rt, vtable);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = release;
        call_set(rt, ctx, release, {owner, word(rt, object + 0x8u)});
        put(rt, object + 0x8u, 0u);
        put(rt, holder + 0x4u, 0u);
    }
    put(rt, object, 0x08CBF518u);
    ctx.gpr[2] = 0x08CBF518u;
}
// 0x08B9FEE4 (a0 = the object): builds a 0x14-byte item through the allocator, constructs the item at +0x10, clears the
// object's +0x00 / +0x04 and +0x08 byte, initialises it and flags +0x08, returning the object.
void func_08B9FEE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 item = call_set(rt, ctx, 0x08B62344u, {0x14u});
    call_set(rt, ctx, 0x08B9FE44u, {item});
    put(rt, item + 0x10u, 0u);
    put(rt, object, 0u);
    put(rt, object + 0x4u, 0u);
    store8(object + 0x8u, 0u);
    call_set(rt, ctx, 0x08B9D5B4u, {object, item, 0u, ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
    store8(object + 0x8u, 1u);
    ctx.gpr[2] = object;
}
void func_08BA029C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 item = call_set(rt, ctx, 0x08B62344u, {0x8u});
    call_set(rt, ctx, 0x08BA0210u, {item});
    put(rt, item + 0x4u, 0u);
    put(rt, object, 0u);
    put(rt, object + 0x4u, 0u);
    store8(object + 0x8u, 0u);
    call_set(rt, ctx, 0x08B9E774u, {object, item, 0u, ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
    store8(object + 0x8u, 1u);
    ctx.gpr[2] = object;
}
void func_08BA3824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 item = call_set(rt, ctx, 0x08B62344u, {0x400u});
    call_set(rt, ctx, 0x0887CDA4u, {item});
    put(rt, item + 0x3FCu, 0u);
    put(rt, object, 0u);
    put(rt, object + 0x4u, 0u);
    store8(object + 0x8u, 0u);
    call_set(rt, ctx, 0x08B9BD70u, {object, item, 0u, ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
    store8(object + 0x8u, 1u);
    ctx.gpr[2] = object;
}
void func_08BBA134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 item = call_set(rt, ctx, 0x08B62344u, {0x14u});
    call_set(rt, ctx, 0x08BBA094u, {item});
    put(rt, item + 0x10u, 0u);
    put(rt, object, 0u);
    put(rt, object + 0x4u, 0u);
    store8(object + 0x8u, 0u);
    call_set(rt, ctx, 0x08BB9718u, {object, item, 0u, ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
    store8(object + 0x8u, 1u);
    ctx.gpr[2] = object;
}
void func_08BBA268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 item = call_set(rt, ctx, 0x08B62344u, {0x8u});
    call_set(rt, ctx, 0x08BBA1DCu, {item});
    put(rt, item + 0x4u, 0u);
    put(rt, object, 0u);
    put(rt, object + 0x4u, 0u);
    store8(object + 0x8u, 0u);
    call_set(rt, ctx, 0x08BB992Cu, {object, item, 0u, ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
    store8(object + 0x8u, 1u);
    ctx.gpr[2] = object;
}
// 0x08A81838 (a2 = a mode, a3 = a second argument): only in mode 1 does it fetch the value the first call leaves at sp,
// complain (with the literal 0x08CB15FC) when it is null, hand it and a3 to the body and release the temporary.
void func_08A81838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    if (mode == 1u) {
        call_here(rt, ctx, 0x08A810F4u);
        const u32 value = word(rt, frame.at(0u));
        if (value == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB15FCu});
        call_set(rt, ctx, 0x08A816C4u, {value, second});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}
void func_08A81E4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    if (mode == 1u) {
        call_here(rt, ctx, 0x08A810F4u);
        const u32 value = word(rt, frame.at(0u));
        if (value == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB15FCu});
        call_set(rt, ctx, 0x08A81C60u, {value, second});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}
void func_08A82014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    if (mode == 1u) {
        call_here(rt, ctx, 0x08A810F4u);
        const u32 value = word(rt, frame.at(0u));
        if (value == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB15FCu});
        call_set(rt, ctx, 0x08A81F80u, {value, second});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}
// 0x08A9AC60: the same mode-1 guard around a different fetch and body, with its own literal 0x08CB23CC.
void func_08A9AC60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    if (mode == 1u) {
        call_here(rt, ctx, 0x08A98674u);
        const u32 value = word(rt, frame.at(0u));
        if (value == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB23CCu});
        call_set(rt, ctx, 0x08A9ABA0u, {value, second});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}
// 0x08A69144 (a0 = the object): builds a pair of temporaries at sp (sp+4 the second), runs the body over them, drops the
// object into the first one only when they differ, then releases both.
void func_08A69144(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const u32 second = frame.at(4u);
    call_set(rt, ctx, 0x08A71E18u, {frame.at(0u), 0x08CF6ED8u});
    call_set(rt, ctx, 0x08A690E4u, {second, frame.at(0u)});
    if (object != second) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(4u))});
    call_set(rt, ctx, 0x08A5B9ECu, {second});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
void func_08AB2F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const u32 second = frame.at(4u);
    call_set(rt, ctx, 0x08A71E18u, {frame.at(0u), 0x08CF6ED8u});
    call_set(rt, ctx, 0x08AB2F10u, {second, frame.at(0u)});
    if (object != second) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(4u))});
    call_set(rt, ctx, 0x08A5B9ECu, {second});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
void func_08AB5A68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const u32 second = frame.at(4u);
    call_set(rt, ctx, 0x08A71E18u, {frame.at(0u), 0x08CF6ED8u});
    call_set(rt, ctx, 0x08AB5A08u, {second, frame.at(0u)});
    if (object != second) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(4u))});
    call_set(rt, ctx, 0x08A5B9ECu, {second});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
void func_08AB63AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const u32 second = frame.at(4u);
    call_set(rt, ctx, 0x08A71E18u, {frame.at(0u), 0x08CF6ED8u});
    call_set(rt, ctx, 0x08AB634Cu, {second, frame.at(0u)});
    if (object != second) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(4u))});
    call_set(rt, ctx, 0x08A5B9ECu, {second});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// 0x08996250 (a0 = the object, a1 = a source): reads the source's +0x120 word through the pair at sp+4 (the two words at
// sp are the temporary the pair is built with), hands the result to the body and returns the object.
void func_08996250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 pair = frame.at(4u);
    call_set(rt, ctx, 0x08B20920u, {pair, 0x08C8C1C4u});
    const u32 value = call_set(rt, ctx, 0x08B20968u, {pair, word(rt, source + 0x120u), ctx.gpr[6], ctx.gpr[7]});
    call_set(rt, ctx, 0x08B85EB8u, {object, value, frame.at(0u)});
    ctx.gpr[2] = object;
}
// Helpers defined further down (shared by the rewrites around them); declared here because two rewrite batches merged
// into this file put their callers above them.
void build_and_bind(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 table, u32 offset);
void release_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 slot, u32 finish);
void func_089D75D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { build_and_bind(rt, ctx, 0x08C8CFD8u, 0x8u); }
void func_089D7640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { build_and_bind(rt, ctx, 0x08C8CFE8u, 0x4u); }
void func_089D8BB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { build_and_bind(rt, ctx, 0x08C8D174u, 0x7Cu); }
void func_0887E290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_slot(rt, ctx, 0x08CC0FE8u, 0x70u, 0x0886A858u);
    jump(ctx, 0x08B64654u);
}
// func_0887E290 with other constants:
void func_08C3F0A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_slot(rt, ctx, 0x08CD7000u, 0x4u, 0x08AF20E8u);
    jump(ctx, 0x08B64654u);
}
void func_0887E2F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_slot(rt, ctx, 0x08CC1020u, 0x70u, 0x0886A858u);
    jump(ctx, 0x08B64654u);
}
// Shared body of 0x089D75D8, 0x089D7640 and 0x089D8BB8: a temp at sp+4 is set up by 0x08B20920 with `table` as a1; then 0x08B20968
// runs on it with the word at a1+`offset` (a1 = the source record); then 0x08B85EB8 gets this, that result and sp+0. Answers this.
void build_and_bind(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 table, u32 offset) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(4u);
    ctx.gpr[4] = temp;
    ctx.gpr[5] = table;
    call_here(rt, ctx, 0x08B20920u);
    ctx.gpr[4] = temp;
    ctx.gpr[5] = word(rt, source + offset);
    call_here(rt, ctx, 0x08B20968u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[2] = self;
}
// 0x089D75D8: builds a temp from the table 0x08C8CFD8 and binds it to this with the word at a1+0x8 (see build_and_bind).
// 0x089D7640: as 0x089D75D8, with the table 0x08C8CFE8 and the word at a1+0x4.
// 0x089D8BB8: as 0x089D75D8, with the table 0x08C8D174 and the word at a1+0x7C.
// Shared body of 0x0887E290, 0x0887E2F8, 0x0887E360, 0x0887E3C8 and 0x0892B974: stamps `vtable` on this, then releases the
// object held at this+slot+4 (if any): its slot-0 function runs on it with the word at this+slot as a1, and both fields are
// cleared. Then `finish` runs on this (a0 = this) inside a 0x10 frame. The caller tail-jumps to 0x08B64654.
void release_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 slot, u32 finish) {
    const u32 self = ctx.gpr[4];
    const u32 holder = self + slot;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, vtable);
    const u32 object = word(rt, holder + 4u);
    if (object != 0u) {
        const u32 release = word(rt, word(rt, object));
        ctx.gpr[4] = object;
        ctx.gpr[5] = word(rt, holder);
        call_here(rt, ctx, release);
        put(rt, holder + 4u, 0u);
        put(rt, holder, 0u);
    }
    ctx.gpr[4] = self;
    call_here(rt, ctx, finish);
    ctx.gpr[4] = self;
}
// 0x0887E290: stamps vtable 0x08CC0FE8 on this, releases the object at this+0x70 (see release_slot), then tail-jumps to 0x08B64654.
// 0x0887E2F8: as 0x0887E290, with vtable 0x08CC1020.
// 0x0887E360: as 0x0887E290, with vtable 0x08CC1058.
void func_0887E360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1058u; G[17] = G[4] + 0x70u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x0886A858u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// 0x0887E3C8: as 0x0887E290, with vtable 0x08CC1090.
void func_0887E3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_slot(rt, ctx, 0x08CC1090u, 0x70u, 0x0886A858u);
    jump(ctx, 0x08B64654u);
}
// 0x0892B974: as 0x0887E290, with vtable 0x08CC6740, the object at this+0x260 and `finish` 0x08B22550.
void func_0892B974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC6740u; G[17] = G[4] + 0x260u; G[16] = G[4]; put(rt, G[4], G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x260u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x260u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08B22550u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }

// Shared body of 0x089DA558, 0x089DA768 and 0x089DA7D0: when the byte at this+0x8C is set, slot 0x1C8 of this's vtable gives a
// count and the index becomes count - index - 1; then slot 0x1D0 runs on this with the index as a1, and the answer is the float
// at its result + `field`.
void float_slot_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 field) {
    const u32 self = ctx.gpr[4];
    u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 vtable = word(rt, self);
    const u32 reader = word(rt, vtable + 0x1D0u);
    if (load8(self + 0x8Cu) != 0u) {
        call_here(rt, ctx, word(rt, vtable + 0x1C8u));
        index = ctx.gpr[2] - index - 1u;
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = index;
    call_here(rt, ctx, reader);
    ctx.fpr[0] = float_at(rt, ctx.gpr[2] + field);
}
// 0x089DA558: see float_slot_field; the float at +0x14.
void func_089DA558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_slot_field(rt, ctx, 0x14u); }
// 0x089DA768: see float_slot_field; the float at +0x18.
void func_089DA768(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_slot_field(rt, ctx, 0x18u); }
// 0x089DA7D0: see float_slot_field; the float at +0x1C.
void func_089DA7D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_slot_field(rt, ctx, 0x1Cu); }

// Shared body of 0x08C3FE50 and 0x08C40D84: a0 = table base, a1 = entry count (8-byte entries), a2 = key, which is stored at sp+0.
// `search` finds the first entry in [base, end) for the key; if that entry is not the end and the callee 0x08B35FD8 (entry, key)
// answers 0, the entry is the answer, else 0.
void find_keyed_entry(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 search) {
    const u32 base = ctx.gpr[4];
    const u32 end = base + (ctx.gpr[5] << 3);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), ctx.gpr[6]);
    u32 result = 0u;
    if (base != 0u) {
        ctx.gpr[4] = base;
        ctx.gpr[5] = end;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, search);
        const u32 hit = ctx.gpr[2];
        if (hit != end) {
            ctx.gpr[4] = word(rt, hit);
            ctx.gpr[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08B35FD8u);
            if (ctx.gpr[2] == 0u) result = hit;
        }
    }
    ctx.gpr[2] = result;
}
// 0x08C3FE50: find_keyed_entry over 0x08C3FDC4.
void func_08C3FE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { find_keyed_entry(rt, ctx, 0x08C3FDC4u); }
// 0x08C40D84: find_keyed_entry over 0x08C40CF8.
void func_08C40D84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { find_keyed_entry(rt, ctx, 0x08C40CF8u); }

// 0x08B89238 (and 0x08C0D9E0, the same code): copies 0x20-byte records from a0 up to a1 to the buffer at a2 (a2 = 0 skips the
// call): each non-null destination gets 0x0896418C (dest, source) and the word at source+0x10 at dest+0x10. Answers the
// buffer's end.
void copy_records(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    u32 source = ctx.gpr[4];
    u32 dest = ctx.gpr[6];
    if (source != end) {
        do {
            if (dest != 0u) {
                ctx.gpr[4] = dest;
                ctx.gpr[5] = source;
                call_here(rt, ctx, 0x0896418Cu);
                put(rt, dest + 0x10u, word(rt, source + 0x10u));
            }
            source += 0x20u;
            dest += 0x20u;
        } while (end != source);
    }
    ctx.gpr[2] = dest;
}
// 0x08B89238: see copy_records.
void func_08B89238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_records(rt, ctx); }
// 0x08C0D9E0: see copy_records.
void func_08C0D9E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_records(rt, ctx); }

// Shared body of 0x08B08D84 and 0x08B08EB4: the lock is the word at this+0x1A8, taken as in the original's ll/sc (modelled as
// plain loads and stores, as the emitter does). If it was free, the low byte of a1 goes to this+`offset`, and the lock is
// released when it still reads 1. Answers 1.
void store_byte_under_lock(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 object = word(rt, ctx.gpr[4]);
    const u32 lock = object + 0x1A8u;
    const u32 value = ctx.gpr[5] & 0xFFu;
    if (word(rt, lock) == 0u) {
        put(rt, lock, 1u);
        store8(object + offset, value);
        if (word(rt, lock) == 1u) put(rt, lock, 0u);
    }
    ctx.gpr[2] = 1u;
}
// 0x08B08D84: store_byte_under_lock at +0x8.
void func_08B08D84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_byte_under_lock(rt, ctx, 0x8u); }
// func_08B08D84 with other constants:
void func_08B09110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_byte_under_lock(rt, ctx, 0xAu); }
// 0x08B08EB4: store_byte_under_lock at +0x9.
void func_08B08EB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_byte_under_lock(rt, ctx, 0x9u); }

// Shared body of 0x089F7CB4 and 0x089F7EFC: the index is the count at this+0xA4 (when the byte at this+0x8C is set, the slot-0x1C8
// result minus it, less one). The answer is the word at this+0xA8 plus index << 6 plus `tail`.
u32 record_address(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 tail) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 index = 0u;
    if (load8(self + 0x8Cu) != 0u) {
        call_here(rt, ctx, word(rt, word(rt, self) + 0x1C8u));
        index = ctx.gpr[2] - word(rt, self + 0xA4u) - 1u;
    } else {
        index = word(rt, self + 0xA4u);
    }
    ctx.gpr[3] = index << 6;
    return word(rt, self + 0xA8u) + ctx.gpr[3] + tail;
}
// 0x089F7CB4: record_address with tail 0x30.
void func_089F7CB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xA8u; G[16] = G[4]; G[2] = load8(G[4] + 0x8Cu); if (G[2] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 0xA4u); G[2] -= G[3]; G[3] = G[2] - 1u; } else G[3] = word(rt, G[4] + 0xA4u); G[2] = word(rt, G[17]); G[3] <<= 6; G[2] += G[3]; G[2] += 0x30u; } G[16] = s0; G[17] = s1; }
// 0x089F7EFC: record_address with tail 0x20.
void func_089F7EFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xA8u; G[16] = G[4]; G[2] = load8(G[4] + 0x8Cu); if (G[2] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 0xA4u); G[2] -= G[3]; G[3] = G[2] - 1u; } else G[3] = word(rt, G[4] + 0xA4u); G[2] = word(rt, G[17]); G[3] <<= 6; G[2] += G[3]; G[2] += 0x20u; } G[16] = s0; G[17] = s1; }

// 0x089EFEB4: calls 0x08B855E0 on this+0x238, then 0x089E4C14 on a local at sp+0 (a1 = 0x08CF6ED8); if this+0x240 is not that local,
// 0x08A5BAD8 runs on it with the word at the local; then 0x08A5B9EC runs on the local. Finally bit 7 of the word at this+0x60 is cleared.
void func_089EFEB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 object = ctx.gpr[4];
        const u32 slot = frame.at(0u);      // the scratch word at sp+0
        const u32 entry = object + 0x240u;
        G[17] = object;
        ctx.gpr[4] = object + 0x238u;
        call_here(rt, ctx, 0x08B855E0u);
        ctx.gpr[4] = slot;
        ctx.gpr[5] = 0x08CF6ED8u;
        G[16] = entry;
        call_here(rt, ctx, 0x089E4C14u);
        if (entry != slot) {
            ctx.gpr[4] = entry;
            ctx.gpr[5] = word(rt, slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[2] = word(rt, object + 0x60u) & ~0x80u;
        put(rt, object + 0x60u, ctx.gpr[2]);
    }
    G[16] = s0;
    G[17] = s1;
}
// 0x089F0054 (a0 = the object): 0x08B855E0 on the object's +0x23C part; then 0x089E4C14 with a scratch slot (sp+0) and 0x08CF6ED8;
// 0x08A5BAD8 releases the +0x244 entry unless it is the slot itself (a1 = the slot's word); 0x08A5B9EC on the slot; bit 7 of the
// object's word at +0x60 is cleared.
void func_089F0054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {31u, 0x18u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 slot = frame.at(0u);
    ctx.gpr[17] = object;
    call_set(rt, ctx, 0x08B855E0u, {object + 0x23Cu});
    const u32 entry = object + 0x244u;
    ctx.gpr[16] = entry;
    call_set(rt, ctx, 0x089E4C14u, {slot, 0x08CF6ED8u});
    if (entry != slot) call_set(rt, ctx, 0x08A5BAD8u, {entry, word(rt, slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 flags = ins(word(rt, object + 0x60u), 0u, 7u);
    put(rt, object + 0x60u, flags);
    ctx.gpr[2] = flags;
}
// 0x088EEEB8 (a0 = the object): 0x08B344E0 on the object's +0x8 part; then 0x088EED18 on each of the four 0x90-byte entries of the
// table at the word at +0x4 (a0 = that word plus the entry offset); last 0x08B3457C is tail-called with a0 = the +0x8 part.
void func_088EEEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 8u; G[17] = G[4]; G[4] = G[19]; G[18] = 0x240u; G[16] = 0u; call_here(rt, ctx, 0x08B344E0u); do { G[4] = word(rt, G[17] + 4u); G[4] += G[16]; G[16] += 0x90u; call_here(rt, ctx, 0x088EED18u); } while (G[16] != G[18]); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// 0x088EF0A8 (a0 = the object): 0x08B344E0 on the object's +0x8 part; then 0x088EEDD8 on each of the four 0x90-byte entries of the
// table at the word at +0x4 (a0 = that word plus the entry offset); last 0x08B3457C is tail-called with a0 = the +0x8 part.
void func_088EF0A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 8u; G[17] = G[4]; G[4] = G[19]; G[18] = 0x240u; G[16] = 0u; call_here(rt, ctx, 0x08B344E0u); do { G[4] = word(rt, G[17] + 4u); G[4] += G[16]; G[16] += 0x90u; call_here(rt, ctx, 0x088EEDD8u); } while (G[16] != G[18]); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// 0x0885E430 (a0 = the object): 0x08916474 on the object, 0x08916194 on its result, then 0x088C7F64 (a0 = the first result) and
// 0x088C78B4 on that result; 0x088D7214 (a1 = 1) and 0x088DAFBC (a1 = 0) take the word at (the object's word at +0x0) +0x5AC; last
// the word at +0x7C of the word at +0x3F50 of the object's word is passed to 0x088D4D24, tail-called.
void func_0885E430(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08916474u); G[4] = G[2]; call_here(rt, ctx, 0x08916194u); call_here(rt, ctx, 0x088C7F64u); G[4] = G[2]; call_here(rt, ctx, 0x088C78B4u); G[2] = word(rt, G[16]); G[5] = 1u; G[4] = word(rt, G[2] + 0x5ACu); call_here(rt, ctx, 0x088D7214u); G[3] = word(rt, G[16]); G[5] = 0u; G[4] = word(rt, G[3] + 0x5ACu); call_here(rt, ctx, 0x088DAFBCu); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x3F50u); G[4] = word(rt, G[3] + 0x7Cu); } G[16] = s0; jump(ctx, 0x088D4D24u); }
// 0x08869D70 (a0 = the object): 0x08869CCC(object, 0) and 0x08869CE8(object, 0); then 0x0886BFC0 and 0x0886BF44 (a1 = 0) on the object's
// word at +0x4 plus 0x4238; then 0x0886B600(that address, 0) four times.
void func_08869D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x08869CCCu); G[5] = 0u; G[4] = G[16]; call_here(rt, ctx, 0x08869CE8u); G[4] = word(rt, G[16] + 4u); G[17] = 4u; G[4] += 0x4238u; call_here(rt, ctx, 0x0886BFC0u); G[4] = word(rt, G[16] + 4u); G[5] = 0u; G[4] += 0x4238u; call_here(rt, ctx, 0x0886BF44u); do { G[17] -= 1u; call_here(rt, ctx, 0x0886B600u); } while (G[17] != 0u); } G[16] = s0; G[17] = s1; }
// 0x08875658 (a1 = the destination words, a2 = a source, a3 = the count): for each of the a3 slots, 0x08AB856C(a2) and then 0x08B77BFC on
// its result, stored in the slot (a count of zero or less does nothing).
void func_08875658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}, {31u, 0x10u}});
    const u32 dest = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 count = ctx.gpr[7];
    ctx.gpr[19] = source;
    ctx.gpr[18] = count;
    if (static_cast<s32>(count) > 0) {
        u32 slot = dest;
        u32 index = 0u;
        do {
            ctx.gpr[16] = slot;
            ctx.gpr[17] = index;
            const u32 made = call_set(rt, ctx, 0x08AB856Cu, {source});
            const u32 value = call_set(rt, ctx, 0x08B77BFCu, {made});
            ++index;
            put(rt, slot, value);
            slot += 4u;
        } while (index != count);
    }
}
// 0x0887E9B4 (a0 = the object): stores 0x08CC10C8 as the object's word at +0x0 and calls 0x0886AA0C(object, 2); then, if the handle at
// +0x74 is set, calls its vtable's first method with (handle, the word at +0x70) and clears the handle and the word at +0x70; last
// 0x0886A858 is tail-called with a0 = the object.
void func_0887E9B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        const u32 object = ctx.gpr[4];
        const u32 slot = object + 0x70u;
        ctx.gpr[17] = slot;
        ctx.gpr[16] = object;
        put(rt, object, 0x08CC10C8u);
        ctx.gpr[2] = 0x08CC10C8u;
        call_set(rt, ctx, 0x0886AA0Cu, {object, 2u});
        const u32 handle = word(rt, slot + 0x4u);
        ctx.gpr[3] = handle;
        if (handle != 0u) {
            const u32 vtable = word(rt, handle);
            ctx.gpr[3] = vtable;
            const u32 method = word(rt, vtable);
            ctx.gpr[2] = method;
            call_set(rt, ctx, method, {handle, word(rt, object + 0x70u)});
            put(rt, slot + 0x4u, 0u);
            put(rt, object + 0x70u, 0u);
        }
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x0886A858u);
}
// 0x08885E48 (a0 = the object): stores 0x08CC16E8 as the object's word at +0x0 and calls 0x0888598C(object); if the handle at +0xC is
// set, 0x08885CEC and then 0x08B64654 are called on it; then the handle is cleared, the word at +0x0 becomes 0x08CBF428, and
// 0x08B64654 is tail-called with a0 = the object.
void func_08885E48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC16E8u; G[17] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0888598Cu); G[16] = word(rt, G[17] + 0xCu); G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08885CECu); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[2] = 0x08CBF428u; put(rt, G[17] + 0xCu, 0u); G[4] = G[17]; put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// 0x08894E24 (a0 = the object): stores 0x20 at +0xC and 0 at +0x8; 0x08894B60 on the word at +0x0; the word at +0x14 of its result,
// byte-swapped, is stored at +0x14; 0x0892B440 on the word at +0x1C and on that address + 0x20; then the word at +0x40 of the +0x1C
// part is cleared, the byte at +0x18 and the word at +0x24 are cleared.
void func_08894E24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[16] = object;
    put(rt, object + 0xCu, 0x20u);
    put(rt, object + 0x8u, 0u);
    const u32 first = call_set(rt, ctx, 0x08894B60u, {word(rt, object)});
    const u32 raw = word(rt, first + 0x14u);
    const u32 swapped = (raw >> 24) | ((raw >> 8) & 0xFF00u) | ((raw << 8) & 0xFF0000u) | (raw << 24);
    ctx.gpr[3] = swapped;
    put(rt, object + 0x14u, swapped);
    const u32 field = word(rt, object + 0x1Cu);
    ctx.gpr[17] = field;
    call_set(rt, ctx, 0x0892B440u, {field});
    call_set(rt, ctx, 0x0892B440u, {field + 0x20u});
    put(rt, field + 0x40u, 0u);
    store8(object + 0x18u, 0u);
    put(rt, object + 0x24u, 0u);
}
// 0x088984E4 (a0 = the object, a1 = a second argument, a2 = an 8-byte source, a3 = a byte): the bytes 3, 0, 6, 7 and 5 of the source and a3 are
// laid out in the 12-byte structure at sp as three four-byte groups — (source[3], source[3], source[3], 0), (source[0], source[0], source[0], 0)
// and (source[6], source[7], a3, source[5]) — and the object's virtual +0x14 is called with (object, a1, sp, a3).
void func_088984E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], second = ctx.gpr[5], source = ctx.gpr[6], alpha = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    // every byte is read before the first store, as the asm does
    const u32 byte3 = load8(source + 0x3u), byte0 = load8(source);
    const u32 byte5 = load8(source + 0x5u), byte6 = load8(source + 0x6u), byte7 = load8(source + 0x7u);
    const u32 built = frame.at(0u);
    for (unsigned group = 0; group < 2u; ++group) {
        const u32 base = built + 0x4u * group;
        const u32 value = group == 0u ? byte3 : byte0;
        store8(base + 0x0u, value);
        store8(base + 0x1u, value);
        store8(base + 0x2u, value);
        store8(base + 0x3u, 0u);
    }
    store8(built + 0x8u, byte6);
    store8(built + 0x9u, byte7);
    store8(built + 0xAu, alpha);
    store8(built + 0xBu, byte5);
    const u32 handler = word(rt, word(rt, object) + 0x14u);
    call_set(rt, ctx, handler, {object, second, built, alpha});
}
// 0x08899AB0 (a0 = the object, a1 = a new value): if the word at +0xB88 differs, and the new value is not zero, 0x08AF94CC(new, 0x08CA0880)
// is stored at +0xB8C and 0x08AF94CC(new, 0x08CA088C) at +0xB90; then the word at +0xB88 becomes the new value.
void func_08899AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    ctx.gpr[17] = object;
    ctx.gpr[16] = value;
    const u32 current = word(rt, object + 0xB88u);
    ctx.gpr[2] = current;
    if (current != value) {
        if (value != 0u) {
            const u32 first = call_set(rt, ctx, 0x08AF94CCu, {value, 0x08CA0880u});
            put(rt, object + 0xB8Cu, first);
            const u32 second = call_set(rt, ctx, 0x08AF94CCu, {value, 0x08CA088Cu});
            put(rt, object + 0xB90u, second);
        }
        put(rt, object + 0xB88u, value);
    }
}
// 0x088A5D50 (a0 = the object): 0x08B62344(0x18), then 0x0892F820 on that result, kept as the object's word at +0x4C0; 0x08932558 on
// object + 0x38 + 384 * (the signed byte at +0x8); last 0x0892FCE0 is tail-called with a0 = the kept result and a2 = the result of 0x08932558.
void func_088A5D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 object = ctx.gpr[4];
        ctx.gpr[16] = object;
        const u32 made = call_set(rt, ctx, 0x08B62344u, {0x18u});
        ctx.gpr[17] = made;
        call_set(rt, ctx, 0x0892F820u, {made});
        put(rt, object + 0x4C0u, made);
        const u32 base = object + 0x38u + signed_byte(rt, object + 0x8u) * 384u;
        const u32 result = call_set(rt, ctx, 0x08932558u, {base});
        ctx.gpr[2] = result;
        ctx.gpr[6] = result;
        ctx.gpr[4] = made;
        ctx.gpr[7] = ctx.gpr[3];
    }
    jump(ctx, 0x0892FCE0u);
}
// 0x088AFB3C (a0 = the object): walks the list that starts at the word at +0x14 (sentinel: the object + 0xC): a node whose next node
// (its word at +0x18) is null, or whose next node's word at +0x4 is null, ends the walk; otherwise 0x08B5F100(node, node) gives the
// next node, and the sentinel ends it too. The result is the last node, or the sentinel.
void func_088AFB3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = ctx.gpr[4];
    const u32 sentinel = object + 0xCu;
    ctx.gpr[16] = sentinel;
    u32 result = sentinel;
    u32 node = word(rt, object + 0x14u);
    if (node != sentinel) {
        for (;;) {
            const u32 next = word(rt, node + 0x18u);
            if (next == 0u || word(rt, next + 0x4u) == 0u) {
                result = node;
                break;
            }
            node = call_set(rt, ctx, 0x08B5F100u, {node, node});
            if (node == sentinel) break;
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// 0x088D4508 (a0 = the object, a1 = a second argument): 0x08B09F98 on the object and on its next two 0x28-byte blocks; then 0x088D43E4
// on the object, and the last 0x088D44BC is tail-called with a0 = the object and a1 = the second argument.
void func_088D4508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}, {31u, 0x10u}});
        const u32 object = ctx.gpr[4];
        const u32 second = ctx.gpr[5];
        ctx.gpr[19] = second;
        ctx.gpr[18] = object;
        for (u32 index = 0u; index < 3u; ++index) {
            const u32 block = object + 0x28u * index;
            ctx.gpr[16] = block + 0x28u;
            ctx.gpr[17] = 2u - index;
            call_set(rt, ctx, 0x08B09F98u, {block});
        }
        ctx.gpr[16] = object + 0x78u;
        call_set(rt, ctx, 0x088D43E4u, {object});
        ctx.gpr[4] = object;
        ctx.gpr[5] = second;
    }
    jump(ctx, 0x088D44BCu);
}
// 0x088D6294 (a0 = the object, a1 = a key): 0x088D4D88 on the object; if it returns a table, the key is searched in its first four
// halfwords, read big-endian and sign-extended; the result is the index of the first match, -1 if none, or the key when the table is null.
void func_088D6294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 key = ctx.gpr[5];
    ctx.gpr[16] = key;
    call_here(rt, ctx, 0x088D4D88u);
    const u32 table = ctx.gpr[2];
    if (table == 0u) {
        ctx.gpr[2] = key;
        return;
    }
    auto swap32 = [](u32 v) { return (v >> 24) | ((v >> 8) & 0xFF00u) | ((v << 8) & 0xFF0000u) | (v << 24); };
    u32 cursor = table;
    u32 result = 0xFFFFFFFFu;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 raw = load16(cursor);
        const bool hit = key == static_cast<u32>(static_cast<s32>(swap32(raw)) >> 16);
        cursor += 2u;
        if (hit) {
            result = index;
            break;
        }
    }
    ctx.gpr[3] = cursor;
    ctx.gpr[2] = result;
}
// 0x088D6AD0 (a0 = the object): if the word at +0x640 is set, 0x088E5218 on it; when that returns non-zero, the byte at +0x1B of the
// word at +0x130 is incremented. Then the byte at +0x1B of the word at +0x130 is passed with the word at +0x640 to 0x088E51D0, tail-called.
// With no word at +0x640 the function returns 0.
void func_088D6AD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 object = ctx.gpr[4];
        ctx.gpr[16] = object;
        const u32 target = word(rt, object + 0x640u);
        ctx.gpr[2] = target;
        if (target == 0u) return;
        const u32 accepted = call_set(rt, ctx, 0x088E5218u, {target});
        if (accepted != 0u) {
            const u32 record = word(rt, object + 0x130u);
            ctx.gpr[3] = record;
            const u32 bumped = load8(record + 0x1Bu) + 1u;
            ctx.gpr[2] = bumped;
            store8(record + 0x1Bu, bumped);
        }
        const u32 record = word(rt, object + 0x130u);
        ctx.gpr[2] = record;
        ctx.gpr[4] = word(rt, object + 0x640u);
        ctx.gpr[5] = load8(record + 0x1Bu);
    }
    jump(ctx, 0x088E51D0u);
}
// 0x088D6D58 (a0 = the object, a1 = an index): 0x088D9F80(object, index) and 0x088DAA8C(object) are compared as signed values; when the
// first is above the second, the result is whether the record at object + 8 * index has a non-zero word at +0x58 or +0x5C; otherwise 1.
void func_088D6D58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    ctx.gpr[16] = object;
    ctx.gpr[17] = index;
    call_here(rt, ctx, 0x088D9F80u);
    const u32 limit = ctx.gpr[2];
    ctx.gpr[18] = limit;
    ctx.gpr[4] = object;
    const u32 count = call_set(rt, ctx, 0x088DAA8Cu, {object});
    const u32 record = object + (index << 3);
    ctx.gpr[17] = record;
    const bool below = static_cast<s32>(count) < static_cast<s32>(limit);
    ctx.gpr[18] = below ? 1u : 0u;
    u32 result = 1u;
    if (below) {
        const u32 high = word(rt, record + 0x5Cu);
        ctx.gpr[3] = high;
        result = (word(rt, record + 0x58u) | high) != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = result;
}
// 0x088E0C50 (a0 = the object): when the word at +0x5D0 and the word at +0x5D4 are both set, 0x08B344E0 on the object's +0x5E8 part, then
// 0x088F9F00 on the word at +0x5D4; the part is tail-called into 0x08B3457C. Otherwise returns the first word that was zero (0).
void func_088E0C50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 object = ctx.gpr[4];
        ctx.gpr[16] = object;
        const u32 first = word(rt, object + 0x5D0u);
        ctx.gpr[2] = first;
        if (first == 0u) return;
        const u32 second = word(rt, object + 0x5D4u);
        ctx.gpr[2] = second;
        if (second == 0u) return;
        const u32 part = object + 0x5E8u;
        ctx.gpr[17] = part;
        call_set(rt, ctx, 0x08B344E0u, {part});
        call_set(rt, ctx, 0x088F9F00u, {word(rt, object + 0x5D4u)});
        ctx.gpr[4] = part;
    }
    jump(ctx, 0x08B3457Cu);
}
// 0x088E65E0 (a0 = the object, a1 = a byte, a2 = an argument): 0x088E511C(object, a1) is called with the register as it is; when it
// returns non-zero, 0x088E6548(object) and then the method at +0x68 of the vtable of the object's word at +0x0 are called with
// (that word, a1 & 0xFF, a2). The result is 1 either way.
void func_088E65E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5] & 0xFFu;
    const u32 extra = ctx.gpr[6];
    ctx.gpr[18] = extra;
    ctx.gpr[17] = value;
    ctx.gpr[16] = object;
    call_here(rt, ctx, 0x088E511Cu);
    if (ctx.gpr[2] != 0u) {
        call_set(rt, ctx, 0x088E6548u, {object});
        const u32 inner = word(rt, object);
        const u32 method = word(rt, word(rt, inner) + 0x68u);
        call_set(rt, ctx, method, {inner, value, extra});
    }
    ctx.gpr[2] = 1u;
}
// 0x088E855C (a0 = the object, a2 = x, a3 = y): a leaf that returns the pair (v0, v1) of the range it computes: the bounds are the object's
// words at +0x2D8 (lo) and +0x2DC (hi), or the bounds of the node at +0x2E4 (its words at +0x18 and +0x1C) when that node exists and the
// word at +0x1C is 1. A lo of -1 is "unset": both unset gives (-1, -1). Otherwise v0 = x - lo, and v1 = y - hi - (x < v0), with
// (v0, v1) = (0, 0) when v1 is negative.
void func_088E855C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 x = ctx.gpr[6];
    const u32 y = ctx.gpr[7];
    const u32 unset = 0xFFFFFFFFu;
    const u32 node = word(rt, object + 0x2E4u);
    u32 lo = word(rt, object + 0x2D8u);
    u32 hi = word(rt, object + 0x2DCu);
    if (node != 0u && word(rt, object + 0x1Cu) == 1u) {
        lo = word(rt, node + 0x18u);
        hi = word(rt, node + 0x1Cu);
    }
    const u32 span = x - lo;
    if (lo == unset) {
        ctx.gpr[2] = unset;
        ctx.gpr[3] = unset;
        if (hi == unset) return;
    }
    const u32 borrow = x < span ? 1u : 0u;
    const u32 rest = y - hi - borrow;
    ctx.gpr[3] = rest;
    ctx.gpr[2] = span;
    if (static_cast<s32>(rest) >= 0) return;
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
}
// 0x088EC3C4 (a0 = an index, a2 = a base): slot = base + 4 * index; 0x08B0979C(index, a1, base) gives a node; 0x08B0A340(node, the word at
// +0x5A8 of the slot + 0xB, the word at +0x38 of that word) is called; 0x08B344E0(base + 0xEC) is called; the slot's word at +0x598 is
// set to -1 and its word at +0x5A8 cleared; last 0x08B3457C is tail-called with a0 = base + 0xEC.
void func_088EC3C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] << 2; G[17] = G[6]; G[16] += G[17]; call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; G[5] = word(rt, G[16] + 0x5A8u); G[17] += 0xECu; G[6] = word(rt, G[5] + 0x38u); G[5] += 0xBu; call_here(rt, ctx, 0x08B0A340u); G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x598u, G[2]); G[4] = G[17]; put(rt, G[16] + 0x5A8u, 0u); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
// 0x088FB2D0 (a0 = float array A, a1 = float array B, a2 = first index, below 3): a leaf that builds a 2-bit code over the indices
// from a2 up to 2. Per index: bit 0 when B[i] < A[i], else bit 1 when A[i + 3] < B[i]; the code is shifted left by 2 per index.
// Returns the code in v0 and v1.
void func_088FB2D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[6];
    u32 code = 0u;
    if (static_cast<s32>(first) < 3) {
        u32 a = ctx.gpr[4] + (first << 2);
        u32 b = ctx.gpr[5] + (first << 2);
        u32 index = first;
        do {
            const float b_value = float_at(rt, b);
            const float a_value = float_at(rt, a);
            code <<= 2;
            if (b_value < a_value) {
                code |= 1u;
            } else if (float_at(rt, a + 0xCu) < b_value) {
                code |= 2u;
            }
            ++index;
            a += 4u;
            b += 4u;
        } while (index != 3u);
    }
    ctx.gpr[2] = code;
    ctx.gpr[3] = code;
}
// 0x0891635C (a0 = the object, a1 = a float[4] source): calls 0x08B344E0 on the object's +0x38 sub-object, then copies the four
// floats of the source to the object's +0x28 vector; v0 = that vector. Tail-calls 0x08B3457C.
void func_0891635C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 vector = object + 0x28u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = object + 0x38u;
        call_here(rt, ctx, 0x08B344E0u);
        for (u32 i = 0u; i < 4u; ++i) put_float(rt, vector + 4u * i, float_at(rt, source + 4u * i));
        ctx.gpr[2] = vector;
    }
    jump(ctx, 0x08B3457Cu);
}
// 0x08920064 (a1 = the object, a2 = an index): when the index is not negative, calls 0x088DC90C(object, index); when that returns 1,
// tail-calls 0x088DCD90(object, index). Otherwise (or when it returns anything else) returns 0.
void func_08920064(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = index;
        if (static_cast<s32>(index) >= 0) {
            call_here(rt, ctx, 0x088DC90Cu);
            ctx.gpr[3] = 1u;
            tail = ctx.gpr[2] == 1u;
        }
    }
    if (tail) {
        jump(ctx, 0x088DCD90u);
    } else {
        ctx.gpr[2] = 0u;
    }
}
// 0x08938AA4 (a0 = the object, a1 = a record): stores the record at obj+4 and its base (record + 0x10) at obj+0xC, then the entry at
// base + 8 * word(record + 8). When bit 0 of the record's half-word at +4 is set, obj+0x10..0x20 get the entry pointers and the
// chained address (v0 = entry + word(entry), then + word of that, stored at +0x24); otherwise v0 = 0 and obj+0x24 = the entry.
void func_08938AA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    put(rt, object + 4u, record);
    const u32 base = record + 0x10u;
    const u32 count = word(rt, record + 8u);
    put(rt, object + 0xCu, base);
    const u32 entry = base + (count << 3);
    if ((load16(record + 4u) & 1u) != 0u) {
        put(rt, object + 0x14u, entry + 8u);
        put(rt, object + 0x18u, entry + 0x208u);
        put(rt, object + 0x10u, entry);
        const u32 chain = entry + word(rt, entry);
        put(rt, object + 0x1Cu, chain);
        put(rt, object + 0x20u, chain + 8u);
        ctx.gpr[3] = word(rt, chain);
        ctx.gpr[2] = chain + ctx.gpr[3];
        put(rt, object + 0x24u, ctx.gpr[2]);
    } else {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = count;
        put(rt, object + 0x24u, entry);
    }
}
// 0x08939D50 (a0 = the object): when its +4 pointer is empty, takes a block from 0x08939178 into +4 and, when the block's first
// word is the 0x54535447 tag, runs 0x08939AE8(object) and 0x08939BC0(object). v0 = 1 when they ran, else 0.
void func_08939D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    bool done = false;
    if (word(rt, object + 4u) == 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08939178u);
        put(rt, object + 4u, ctx.gpr[2]);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[3] = word(rt, ctx.gpr[2]);
            if (ctx.gpr[3] == 0x54535447u) {
                ctx.gpr[4] = object;
                call_here(rt, ctx, 0x08939AE8u);
                ctx.gpr[4] = object;
                call_here(rt, ctx, 0x08939BC0u);
                done = true;
            }
        }
    }
    ctx.gpr[2] = done ? 1u : 0u;
}
// 0x08968770: walks the chain 0x08965BCC() returns while the word at +0xE0 of a node has bit 0x1000 set, and returns
// the first node without it (0 when the chain ends).
void func_08968770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 node = call_set(rt, ctx, 0x08965BCCu, {ctx.gpr[4]});
    // every later call takes the previous answer as its argument (`addu $a0, $v0, $zero` before the loop), so the list is walked
    while (node != 0u && (word(rt, node + 0xE0u) & 0x1000u) != 0u) node = call_set(rt, ctx, 0x08965BCCu, {node});
    ctx.gpr[2] = node;
}
// 0x08989060 (a0 = the object, f12 / f13 = scale factors x, y): calls 0x0896ABF4 with f20 = x and f21 = y; then, with self = object + 0xF0,
// y * [self+0x44] and x * [self+0x40] go to self+0x40 (x) / +0x44 (y) and to self+0xBC (x) / +0xC0 (y); [self+0xC4] = 1 and v0 = 1.
void func_08989060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const float entry_f20 = ctx.fpr[20];
    const float entry_f21 = ctx.fpr[21];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4] + 0xF0u;
        const float x = ctx.fpr[12];
        const float y = ctx.fpr[13];
        G[16] = self;
        put(rt, frame.at(0x14u), bits_of(entry_f21));
        put(rt, frame.at(0x10u), bits_of(entry_f20));
        ctx.fpr[21] = y;                     // the callee reads the factors in f20 / f21
        ctx.fpr[20] = x;
        call_here(rt, ctx, 0x0896ABF4u);
        ctx.gpr[2] = 1u;
        ctx.fpr[0] = float_at(rt, self + 0x44u);
        ctx.fpr[1] = float_at(rt, self + 0x40u);
        store8(self + 0xC4u, ctx.gpr[2]);
        const float scaled_y = ctx.fpr[21] * ctx.fpr[0];
        const float scaled_x = ctx.fpr[20] * ctx.fpr[1];
        put_float(rt, self + 0xC0u, scaled_y);
        put_float(rt, self + 0xBCu, scaled_x);
        put_float(rt, self + 0x40u, scaled_x);
        put_float(rt, self + 0x44u, scaled_y);
    }
    G[16] = s0;
    ctx.fpr[20] = entry_f20;
    ctx.fpr[21] = entry_f21;
}
// 0x0898952C (a0 = the object, a1 = a second argument): clears the word at obj+0x19C, then calls 0x089CC2C4(p, a1) with
// p = word(obj+0x1E0); when p is null it first calls 0x08A5BB7C(0x08CA39B4, a1). Sets the byte at obj+0x1B4 = 1; v0 = 1.
void func_0898952C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 sub = object + 0xF0u;
    put(rt, sub + 0xACu, 0u);
    const u32 pointer = word(rt, object + 0x1E0u);
    if (pointer == 0u) {
        ctx.gpr[4] = 0x08CA39B4u;
        ctx.gpr[5] = second;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = pointer;
    ctx.gpr[5] = second;
    call_here(rt, ctx, 0x089CC2C4u);
    ctx.gpr[2] = 1u;
    store8(sub + 0xC4u, 1u);
}
// 0x089A7E14 (a0 = the object, a1 = an argument): when 0x089A717C(object, a1) is nonzero, calls 0x089A7C80(object, a1); then
// calls 0x089A6EA4(object) and, while it returns 2, 0x08B1A844() and 0x089C4558(1) and calls it again. v0 = its last result.
void func_089A7E14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    call_here(rt, ctx, 0x089A717Cu);
    ctx.gpr[5] = second;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x089A7C80u);
        for (;;) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x089A6EA4u);
            if (ctx.gpr[2] != 2u) break;
            call_here(rt, ctx, 0x08B1A844u);
            ctx.gpr[4] = 1u;
            call_here(rt, ctx, 0x089C4558u);
        }
    }
}
// 0x089BF568 (a0 = the object, f12 = a value): calls 0x08B344E0 on the object's +0x2B0 sub-object with f12 and stores the value
// at +0x244; when the pointer at +0x264 is set, calls its vtable slot +0x6C with that pointer (and f12). Tail-calls 0x08B3457C.
void func_089BF568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x2B0u; G[16] = G[4]; G[4] = G[17]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B344E0u); ctx.fpr[12] = ctx.fpr[20]; G[2] = word(rt, G[16] + 0x264u); put_float(rt, G[16] + 0x244u, ctx.fpr[20]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x6Cu); call_here(rt, ctx, G[3]); } G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x08B3457Cu); }
// 0x089C4BB0 (a0 = the object): calls 0x089C4BB0 (itself) on every item of every group in the object's +0x44 list (groups link
// through +0x18, the items of a group start at its +0xC and link through +0x54), then tail-calls 0x08A7D24C(object).
void func_089C4BB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        for (u32 group = word(rt, object + 0x44u); group != 0u; group = word(rt, group + 0x18u)) {
            for (u32 item = word(rt, group + 0xCu); item != 0u; item = word(rt, item + 0x54u)) {
                ctx.gpr[4] = item;
                call_here(rt, ctx, 0x089C4BB0u);
            }
        }
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x08A7D24Cu);
}
// 0x089CD910 (a0 = the object): calls 0x0896A35C(object, 0, 0, a3, t0) with the frame's first word as the out pointer: a3 when
// word(obj+0x120) is zero, t0 otherwise (the other one is 0). Returns out + (-2.0f) * float(obj+0x124) as a float (f0).
void func_089CD910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = ctx.gpr[4];
    const u32 out = frame.at(0u);
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    if (word(rt, object + 0x120u) == 0u) {
        ctx.gpr[7] = out;
        ctx.gpr[8] = 0u;
    } else {
        ctx.gpr[7] = 0u;
        ctx.gpr[8] = out;
    }
    call_here(rt, ctx, 0x0896A35Cu);
    ctx.fpr[0] = float_at(rt, object + 0x124u);
    ctx.fpr[1] = std::bit_cast<float>(0xC0000000u);
    ctx.fpr[2] = float_at(rt, out);
    ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[1];
    ctx.fpr[0] = ctx.fpr[2] + ctx.fpr[0];
}
// 0x089EDEDC (a0 = the object, a1 = a point count): sets the byte at obj+0xA68 to 1, then for each pair of neighbouring 8-byte
// points from obj+0x268 (count - 1 pairs) stores the distance between them at obj+0xA6C + 4 * i; then clears the byte.
// v0 = the address of the last point (obj+0x268 when there are no pairs).
void func_089EDEDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const s32 pairs = static_cast<s32>(ctx.gpr[5]) - 1;
    store8(object + 0xA68u, 1u);
    const u32 base = object + 0x268u;
    ctx.gpr[2] = base;
    if (pairs > 0) {
        u32 point = base;
        u32 dest = object + 0xA6Cu;
        for (s32 i = 0; i < pairs; ++i) {
            const u32 next = point + 8u;
            const float x0 = float_at(rt, point);
            const float y0 = float_at(rt, point + 4u);
            const float dx = float_at(rt, next) - x0;
            const float dy = float_at(rt, next + 4u) - y0;
            const float dx_sq = dx * dx;
            const float dy_sq = dy * dy;
            ctx.fpr[0] = __builtin_sqrtf(dx_sq + dy_sq);
            put_float(rt, dest, ctx.fpr[0]);
            point = next;
            dest += 4u;
        }
        ctx.gpr[2] = point;
        ctx.gpr[3] = point;
    }
    store8(object + 0xA68u, 0u);
}
// 0x08A0D51C (a0 = the object, a1 / a2 / a3 / t0 = four arguments): calls 0x08A0D4B0(object, a1), 0x08A0D4D4(object, a2) and
// 0x08A0D4F8(object, a3), then tail-calls 0x08A0D024(object, t0).
void func_08A0D51C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 fourth = ctx.gpr[8];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = first;
        call_here(rt, ctx, 0x08A0D4B0u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = second;
        call_here(rt, ctx, 0x08A0D4D4u);
        ctx.gpr[4] = object;
        ctx.gpr[5] = third;
        call_here(rt, ctx, 0x08A0D4F8u);
    }
    ctx.gpr[4] = object;
    ctx.gpr[5] = fourth;
    jump(ctx, 0x08A0D024u);
}
// 0x08A1371C (a0 = the object): calls 0x08B34888(object + 0x10). When word(obj+0xC) is 1, stores that 1 at obj+0x40; when it is 2,
// calls 0x08B28C74(object + 0x200). Tail-calls 0x08B34B24(object + 0x10).
void func_08A1371C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 sub = object + 0x10u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = sub;
        call_here(rt, ctx, 0x08B34888u);
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = word(rt, object + 0xCu);
        if (ctx.gpr[3] == ctx.gpr[2]) {
            store8(object + 0x40u, ctx.gpr[3]);
        } else {
            ctx.gpr[2] = 2u;
            if (ctx.gpr[3] == 2u) {
                ctx.gpr[4] = object + 0x200u;
                call_here(rt, ctx, 0x08B28C74u);
            }
        }
    }
    ctx.gpr[4] = sub;
    jump(ctx, 0x08B34B24u);
}
// 0x08A1C11C (a0 = the object): classifies 0x08B2D2B4(): 0 gives 2, any other value except 1 gives -1; for 1, calls 0x08B2D2C0()
// and gives 0 when it returns 1, 1 when it returns 5 or 0, and -2 otherwise. The result is returned in v0 and v1.
void func_08A1C11C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08B2D2B4u);
    const u32 first = ctx.gpr[2];
    s32 value;
    if (first == 0u) {
        value = 2;
    } else if (first != 1u) {
        value = -1;
    } else {
        call_here(rt, ctx, 0x08B2D2C0u);
        const u32 second = ctx.gpr[2];
        ctx.gpr[4] = second;
        if (second == 1u) {
            value = 0;
        } else if (second == 5u || second == 0u) {
            value = 1;
        } else {
            value = -2;
        }
    }
    ctx.gpr[2] = static_cast<u32>(value);
    ctx.gpr[3] = static_cast<u32>(value);
}
// 0x08A23838 (a0 = the object): when the pointer at obj+0x58 is set, and the one at obj+0x5C is set, calls 0x08ABB678(p) and
// 0x08ABB5F0(p) with p = that pointer, then clears it. The same for the pointer at obj+0x60. v0 = the last value read.
void func_08A23838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    ctx.gpr[2] = word(rt, object + 0x58u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[2] = word(rt, object + 0x5Cu);
        ctx.gpr[4] = ctx.gpr[2];
        if (ctx.gpr[2] != 0u) {
            call_here(rt, ctx, 0x08ABB678u);
            ctx.gpr[4] = word(rt, object + 0x5Cu);
            call_here(rt, ctx, 0x08ABB5F0u);
            put(rt, object + 0x5Cu, 0u);
        }
        ctx.gpr[2] = word(rt, object + 0x60u);
        ctx.gpr[4] = ctx.gpr[2];
        if (ctx.gpr[2] != 0u) {
            call_here(rt, ctx, 0x08ABB678u);
            ctx.gpr[4] = word(rt, object + 0x60u);
            call_here(rt, ctx, 0x08ABB5F0u);
            put(rt, object + 0x60u, 0u);
        }
    }
}
// 0x08A2703C (a0 = the object): status = the result of the callback at obj+0x30 (called with the object) when it is set, else 0.
// Calls 0x08B344E0(object), stores status as a byte at obj+0x2D; when status is nonzero sets the word at obj+0x34 to 1000000.
// Sets the byte at obj+0x2C to 1 and tail-calls 0x08B3457C.
void func_08A2703C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0u; G[2] = word(rt, G[4] + 0x30u); G[16] = G[4]; if (G[2] != 0u) { call_here(rt, ctx, G[2]); G[17] = G[2]; } G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; store8(G[16] + 0x2Du, G[17]); if (G[17] != 0u) { G[2] = 0xF4240u; put(rt, G[16] + 0x34u, G[2]); G[2] = 1u; store8(G[16] + 0x2Cu, G[2]); } } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
// 0x08A341A4 (a0 = the object): when word(obj+0x14) is set, calls 0x08B2E28C(that). Then builds a 16-byte record at sp:
// (0x08A340DC, word(obj+0x18), 0, word(obj+0x1C)); calls 0x08B2E7DC(sp, sp+8, word(obj+0x20), word(obj+0x1C)) and stores
// its result at obj+0x14 (v0 = that result).
void func_08A341A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = ctx.gpr[4];
    const u32 previous = word(rt, object + 0x14u);
    ctx.gpr[2] = previous;
    if (previous != 0u) call_set(rt, ctx, 0x08B2E28Cu, {previous});
    const u32 data = word(rt, object + 0x18u);
    const u32 size = word(rt, object + 0x1Cu);
    const u32 extra = word(rt, object + 0x20u);
    ctx.gpr[2] = data;
    put(rt, frame.at(0u), 0x08A340DCu);
    put(rt, frame.at(4u), data);
    put(rt, frame.at(0xCu), size);
    put(rt, frame.at(8u), 0u);
    put(rt, object + 0x14u, call_set(rt, ctx, 0x08B2E7DCu, {frame.at(0u), frame.at(8u), extra, size}));
}
// 0x08A35594 (a0 = the object): calls 0x08A76ACC(object), stores the word 0x08CCE588 at obj+0, calls 0x08A3AB20(obj+0x14) and
// 0x08A3AB20(obj+0x18), calls 0x08A3A91C(obj+0x1C, obj+0x14), then stores 1.0f at obj+0x24 and 0 at obj+0x20.
void func_08A35594(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 sub = object + 0x14u;
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, object, 0x08CCE588u);
    ctx.gpr[4] = sub;
    call_here(rt, ctx, 0x08A3AB20u);
    ctx.gpr[4] = object + 0x18u;
    call_here(rt, ctx, 0x08A3AB20u);
    ctx.gpr[4] = object + 0x1Cu;
    ctx.gpr[5] = sub;
    call_here(rt, ctx, 0x08A3A91Cu);
    ctx.fpr[0] = std::bit_cast<float>(0x3F800000u);
    put_float(rt, object + 0x24u, ctx.fpr[0]);
    put(rt, object + 0x20u, 0u);
}
// 0x08A3AAB8 (a0 = the object): calls 0x08A76ACC(object), then stores the word 0x08CBB9A0 at obj+0, -1 at obj+0x1C, 1.0f at
// obj+0x20, the byte 1 at obj+0x24, zeros at obj+0x14, obj+0x18, obj+0x28 and the byte at obj+0x2C; calls 0x08A76AA0(obj+0x30),
// then tail-calls 0x08A76AA0(obj+0x34).
void func_08A3AAB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08A76ACCu);
        put(rt, object, 0x08CBB9A0u);
        put(rt, object + 0x1Cu, 0xFFFFFFFFu);
        ctx.fpr[0] = std::bit_cast<float>(0x3F800000u);
        put_float(rt, object + 0x20u, ctx.fpr[0]);
        store8(object + 0x24u, 1u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x28u, 0u);
        store8(object + 0x2Cu, 0u);
        ctx.gpr[4] = object + 0x30u;
        call_here(rt, ctx, 0x08A76AA0u);
        ctx.gpr[4] = object + 0x34u;
    }
    jump(ctx, 0x08A76AA0u);
}
void func_08A3D720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    G[16] = object;
    const u32 found = call_set(rt, ctx, 0x08B0B36Cu, {G[5], G[6], frame.at(0u), frame.at(4u)});
    if (found != 0u) {
        call_set(rt, ctx, 0x08A44D9Cu, {object, found, word(rt, frame.at(4u)), load8(frame.at(0u))});
    } else {
        call_set(rt, ctx, 0x08A44960u, {object, 0x08CF6ED8u});
    }
    G[2] = object;
}
// 0x08A3D720 (a0 = the object, a1 and a2 = two arguments): calls 0x08B0B36C(a1, a2, sp, sp+4). A nonzero result goes to
// 0x08A44D9C(object, result, the word at sp+4, the byte at sp); zero goes to 0x08A44960(object, 0x08CF6ED8). Returns the object.
// 0x08A3DB74 (a0 = the object): sets its first word to 0x08CD13B0 and calls 0x08A3D718 with its +0x14 word. When the link at
// +0x14 +4 is set, its vtable's first method is called with (link, the +0x14 word); the link and the +0x14 word are then cleared.
// Tail-calls 0x08A780B0(object).
void func_08A3DB74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD13B0u; G[16] = G[4]; G[17] = G[4] + 0x14u; G[4] = word(rt, G[4] + 0x14u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08A3D718u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x14u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A780B0u); }
// 0x08A41348 (a0 = the object, a1 = a pointer-sized argument): calls 0x08A4101C(sp), which fills the word at sp. A zero result calls
// 0x08A40C14(object, 0x08CF6ED8, 0); otherwise 0x08A41258(object, result, 0). Then 0x08A5B9EC(sp). Returns the object.
void func_08A41348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    G[16] = object;
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A4101Cu);
    const u32 result = word(rt, frame.at(0u));
    G[5] = 0x08CF6ED8u;
    G[4] = object;
    G[6] = 0u;
    if (result == 0u) {
        call_here(rt, ctx, 0x08A40C14u);
    } else {
        G[5] = result;
        call_here(rt, ctx, 0x08A41258u);
    }
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    G[2] = object;
}
// 0x08A4DFB4 (a1 = a pointer to a string pointer): reads up to eight hex digits from the string, advancing the pointer stored
// at *a1 after each byte, and returns their value (a non-hex byte contributes 0xF). Leaf; no frame.
void func_08A4DFB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 cursor = word(rt, G[5]);
    u32 value = 0u;
    for (unsigned digits = 0; digits < 8u; ++digits) {
        const u32 c = load8(cursor);
        cursor += 1u;
        put(rt, G[5], cursor);
        u32 nibble = 0xFu;
        if (c - 0x30u < 10u) nibble = (c - 0x30u) & 0xFu;
        else if (c - 0x61u < 6u) nibble = (c - 0x57u) & 0xFu;
        else if (c - 0x41u < 6u) nibble = (c - 0x37u) & 0xFu;
        value = (value << 4) | nibble;
    }
    G[7] = cursor;
    G[2] = value;
    G[3] = value;
}
// 0x08A4E01C (a1 = a pointer to a string pointer): reads three decimal digits (a non-digit adds 0) advancing the pointer stored at
// *a1 after each byte; returns the value masked to 16 bits, v1 = 2.
void func_08A4E01C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 cursor = word(rt, G[5]);
    u32 value = 0u;
    for (unsigned i = 0; i < 3u; ++i) {
        const u32 c = load8(cursor);
        const u32 digit = (c - 0x30u) < 10u ? c - 0x30u : 0u;
        value = digit + value * 10u;
        cursor += 1u;
        put(rt, G[5], cursor);
    }
    value &= 0xFFFFu;
    G[7] = cursor;
    G[2] = value;
    G[3] = 2u;
}
// 0x08A50634 (a0 = the object, a1 = a record whose halfword +4 chooses the link, a2 and a3 = two byte outputs): the link is the
// object's +0xC word when the halfword is nonzero, else its +0x10 word; the bytes are link+8 and +9 for +0xC, link+4 and +5 otherwise.
// A missing link falls back to the object's +8 word, read as link+4 and +5.
void func_08A50634(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const bool wide = load16(G[5] + 4u) != 0u;
    const u32 link = word(rt, object + (wide ? 0xCu : 0x10u));
    if (link != 0u) {
        const u32 offset = wide ? 8u : 4u;
        G[2] = load8(link + offset);
        put(rt, G[6], G[2]);
        G[3] = link;
        G[2] = load8(link + offset + 1u);
        put(rt, G[7], G[2]);
        return;
    }
    const u32 fallback = word(rt, object + 8u);
    G[2] = load8(fallback + 4u);
    put(rt, G[6], G[2]);
    G[2] = fallback;
    G[3] = load8(fallback + 5u);
    put(rt, G[7], G[3]);
}
// 0x08A562F0 (a0 = an object, a1 = a record whose word +0x14 is a handle): when the handle is zero, calls 0x08A5BB7C(0x08CAF798)
// first. Then calls the handle's vtable +0x128 method with (handle, record) and object as its a0. Returns the object.
void func_08A562F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[4] = 0x08CAF798u; G[16] = word(rt, G[5] + 0x14u); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[6] = G[17]; G[2] = word(rt, G[3] + 0x128u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A60FB0 (a0 = an object): calls 0x08A60D90(buffer), whose word at the buffer is the handle (a zero handle first calls
// 0x08A5BB7C(0x08CB01D8)). Then 0x08A60BF4(handle); when its result is not the object, calls 0x08A5BAD8(object, word at the result).
// Last calls 0x08A5B9EC(buffer). The buffer is a 0x20-byte local frame.
void func_08A60FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A60D90u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CB01D8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A60BF4u); G[4] = G[17]; if (G[2] != G[17]) { G[5] = word(rt, G[2]); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// 0x08A76D00 (a0 = the object): calls the object's vtable +0x78 method. A nonzero result returns the word at 0x08CDF7CC; zero calls
// vtable +0x90 and returns the word at 0x08CDF804 if that is zero, else the word at 0x08CDF7C8.
void func_08A76D00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    G[16] = object;
    call_here(rt, ctx, word(rt, word(rt, object) + 0x78u));
    if (G[2] != 0u) {
        G[2] = word(rt, 0x08CDF7CCu);
    } else {
        G[4] = object;
        call_here(rt, ctx, word(rt, word(rt, object) + 0x90u));
        G[2] = word(rt, G[2] == 0u ? 0x08CDF804u : 0x08CDF7C8u);
    }
}
// 0x08AB370C (a0 = the object): f0 = 0. Takes the element at index +0x2C of the array at +0x28; when it is set and the index is below
// the object's +0x24 limit, its vtable +0x54 method is called. Then the index at +0x2C is incremented; v0 = the old index + 1.
void func_08AB370C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    G[16] = object;
    ctx.fpr[0] = 0.0f;
    u32 index = word(rt, object + 0x2Cu);
    const u32 element = word(rt, word(rt, object + 0x28u) + (index << 2));
    G[3] = element;
    if (element != 0u && static_cast<s32>(index) < static_cast<s32>(word(rt, object + 0x24u))) {
        G[4] = element;
        call_here(rt, ctx, word(rt, word(rt, element) + 0x54u));
        index = word(rt, object + 0x2Cu);
    }
    G[2] = index + 1u;
    put(rt, object + 0x2Cu, G[2]);
}
// 0x08ABD724: calls 0x08ABD78C, then 0x08B0E9B8 (with a0 = 0). Returns the pair (v0, v1) of the smaller result: the second call's
// result replaces the first when its v1 is lower, or equal with a lower v0 (unsigned compares).
void func_08ABD724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    u32 low = call_set(rt, ctx, 0x08ABD78Cu, {});
    u32 high = ctx.gpr[3];
    const u32 otherLow = call_set(rt, ctx, 0x08B0E9B8u, {0u});
    const u32 otherHigh = ctx.gpr[3];
    const bool keepFirst = otherHigh < high || (otherHigh == high && otherLow < low);
    if (!keepFirst) {
        low = otherLow;
        high = otherHigh;
    }
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}
// 0x08ACBC10 (a0 = the object): region = object + 0xA8. Calls 0x08B34888(region); while the byte at +0xA4 is nonzero calls
// 0x08B34B2C(region). Then calls the object's vtable +0x20 method with the object, and tail-calls 0x08B34B24(region).
void func_08ACBC10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xA8u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0xA4u); while (G[2] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0xA4u); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x20u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B34B24u); }
// 0x08AD5834 (a0 = the object): for each of 32 words at +0x84, in order: when the word is not negative, calls 0x08ADBA04(word) and then
// stores -1 in it. v0 is the last word read (or the callee's v0 after its call).
void func_08AD5834(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
    G[19] = 0xFFFFFFFFu;
    G[18] = 0x20u;
    G[17] = 0u;
    G[16] = G[4];
    for (unsigned i = 0; i < 32u; ++i) {
        G[17] = i + 1u;
        const u32 value = word(rt, G[16] + 0x84u);
        G[2] = value;
        if (static_cast<s32>(value) >= 0) {
            G[4] = value;
            call_here(rt, ctx, 0x08ADBA04u);
            put(rt, G[16] + 0x84u, G[19]);
        }
        G[16] += 4u;
    }
}
// 0x08AD98F0 (a0 = a flag word, a1 = a callback, a2 = an object, a3 = an argument): a nonzero a0 returns it with a0 = a2. Otherwise calls
// 0x08AE0968(a2) and, when its result has bit 0 set, calls the callback with (a2, a3); the result is then the callback's v0. A clear bit
// returns 0.
void func_08AD98F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = G[4];
    const u32 callback = G[5];
    const u32 object = G[6];
    const u32 argument = G[7];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    G[16] = object;
    G[17] = argument;
    G[18] = callback;
    G[2] = first;
    G[4] = object;
    if (first != 0u) return;
    call_here(rt, ctx, 0x08AE0968u);
    G[2] &= 1u;
    if (G[2] == 0u) return;
    G[4] = object;
    G[5] = argument;
    call_here(rt, ctx, callback);
}
// 0x08AE0CD8 (a0 = the object, a1 = an argument): calls 0x08ADDCD4(object, 0). A zero result returns 0. Otherwise the word at +0xD0 of
// that result is the next object: a zero one returns 0, a nonzero one tail-calls 0x08AD9A04(0, 0, it, object, argument) and returns its v0.
void func_08AE0CD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const u32 argument = G[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    G[16] = object;
    G[17] = argument;
    G[5] = 0u;
    call_here(rt, ctx, 0x08ADDCD4u);
    if (G[2] == 0u) return;
    const u32 inner = word(rt, G[2] + 0xD0u);
    G[2] = inner;
    G[6] = inner;
    G[7] = object;
    G[8] = argument;
    G[4] = 0u;
    G[5] = 0u;
    if (inner == 0u) return;
    call_here(rt, ctx, 0x08AD9A04u);
}
// 0x08AE0F64 (a0 = a table of words, a1 = its count, a2 = an argument, f12 = a float): for each of the count entries in order, calls
// 0x08AE0EB0(entry, a2, f12, 0). The float is kept in f20 across the calls.
void func_08AE0F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = G[4];
    const u32 count = G[5];
    const u32 argument = G[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}, {52u, 0x10u}});
    G[18] = argument;
    ctx.fpr[20] = ctx.fpr[12];
    if (static_cast<s32>(count) <= 0) return;
    G[17] = table;
    G[16] = count;
    do {
        G[4] = word(rt, G[17]);
        G[5] = G[18];
        ctx.fpr[12] = ctx.fpr[20];
        G[6] = 0u;
        G[16] -= 1u;
        call_here(rt, ctx, 0x08AE0EB0u);
        G[17] += 4u;
    } while (G[16] != 0u);
}
// 0x08AEEE50 (a0 = an object, a1 and a2 = two arguments): calls 0x08AEEEF4 with its arguments unchanged, then 0x08AEED10(object, 1,
// a1, a2, 0, 0, 0), then 0x08AEEFD4(object, 1). Returns the v0 of the last call.
void func_08AEEE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08AEEEF4u); G[6] = G[16]; G[7] = G[17]; G[4] = G[18]; G[8] = 0u; G[9] = 0u; G[10] = 0u; G[5] = 1u; call_here(rt, ctx, 0x08AEED10u); G[4] = G[18]; G[5] = 1u; call_here(rt, ctx, 0x08AEEFD4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AF0910 (a0 = an argument): for each index i below the count word at +0x544 of the table at 0x08D41AD0 (read again after each
// call), calls 0x08AF07C8(i, argument). The count is read first, so none is called when it is not positive.
void func_08AF0910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D41AD0u; G[17] = G[4]; G[3] = word(rt, G[2] + 0x544u); G[16] = 0u; if (static_cast<std::int32_t>(G[3]) > 0) { G[18] = G[2]; G[4] = G[16]; do { G[5] = G[17]; call_here(rt, ctx, 0x08AF07C8u); G[2] = word(rt, G[18] + 0x544u); G[16] += 1u; G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[16]; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AF4294 (a0 = an object, a1 = a record whose word +4 or +8 names a call target): when the word at +4 is nonzero, calls the vtable +8
// method of it with (object, it). Otherwise, when the word at +8 is nonzero, does the same with it; when both are zero, calls
// 0x08B4E648(buffer) and 0x08B4E734(object, buffer) with a 0x50-byte local buffer. Returns the object.
void func_08AF4294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[2] = G[5]; G[5] = word(rt, G[5] + 4u); G[16] = G[4]; if (G[5] == 0u) G[5] = word(rt, G[2] + 8u); if (G[5] != 0u) { G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08B4E648u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B4E734u); } G[2] = G[16]; } G[16] = s0; }
// 0x08B09040 (a0 = a pointer to the object, a1 = a byte): takes the flag at *object + 0x1A8 when it is clear (set to 1), stores the byte
// into the word at *object, then clears the flag again when it is 1. The ll/sc pairs are plain loads and stores here, as the emitter
// has them. Returns 1 (v0); v1 is the flag address when the flag was taken, unchanged otherwise.
void func_08B09040(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const u32 value = G[5] & 0xFFu;
    const u32 flag = word(rt, object) + 0x1A8u;
    G[2] = 1u;
    G[5] = value;
    G[6] = flag;
    G[7] = 1u;
    if (word(rt, flag) != 0u) return;
    put(rt, flag, 1u);
    put(rt, word(rt, object), value);
    G[3] = word(rt, object) + 0x1A8u;
    if (word(rt, G[3]) == 1u) put(rt, G[3], 0u);
}
void func_08B090A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (ctx.gpr[5] != 0u) return;
    const u32 object = ctx.gpr[4], half = ctx.gpr[6];
    const u32 lock = word(rt, object) + 0x1A8u;
    ctx.gpr[2] = 1u;
    if (word(rt, lock) != 0u) return;
    put(rt, lock, 1u);
    store16(word(rt, object) + 0x3Cu, half);
    const u32 again = word(rt, object) + 0x1A8u;
    if (word(rt, again) != 1u) return;
    put(rt, again, 0u);
}
void func_08AFA410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], first = ctx.gpr[5], second = ctx.gpr[6], third = ctx.gpr[7], fourth = ctx.gpr[8];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x14u}});
        call_set(rt, ctx, 0x08AFA3F0u, {object, first, second, third, fourth});
        ctx.gpr[4] = object + 0x2Cu;
        ctx.gpr[5] = first;
        ctx.gpr[6] = second;
        ctx.gpr[7] = third;
        ctx.gpr[8] = fourth;
    }
    jump(ctx, 0x08B5293Cu);
}
void func_08B05788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], entry = ctx.gpr[5], value = ctx.gpr[6];
    const s32 current = static_cast<std::int16_t>(load16(entry + 0xE4u));
    if (current >= 0) { ctx.gpr[2] = static_cast<u32>(current); return; }
    const u32 index = word(rt, object + 0x34u);
    put(rt, object + 0x34u, index + 1u);
    store16(entry + 0xE4u, index);
    store16(word(rt, object + 0x24u) + (index << 1), value);
    const u32 record = word(rt, object + 0xCu) + index * 24u;
    put(rt, record, 0u);
    put(rt, record + 0x4u, 0u);
    put(rt, record + 0x8u, 0u);
    put(rt, record + 0xCu, 0u);
    put(rt, record + 0x10u, 0u);
    put(rt, record + 0x14u, 0u);
    ctx.gpr[2] = index;
}
void func_08B16C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], target = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        const u32 first_entry = word(rt, word(rt, object) + 0xA0u);
        const u32 created = call_set(rt, ctx, first_entry, {object});
        const u32 converted = call_set(rt, ctx, 0x08B17A98u, {created});
        const u32 second_entry = word(rt, word(rt, object) + 0xB0u);
        put(rt, target + 0xA8u, call_set(rt, ctx, second_entry, {object, converted}));
        ctx.gpr[4] = created;
    }
    jump(ctx, 0x08B17AA8u);
}
void func_08B171D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        put(rt, object, 0x08CD91A0u);
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x19B0u});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x1984u});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x1958u});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x192Cu});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x1900u});
        call_set(rt, ctx, 0x08B28BE0u, {object + 0x18D4u});
        call_set(rt, ctx, 0x08B17FD8u, {object});
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x08B64654u);
}
// 0x08B090A8 (a0 = an object, a1 = a bypass flag, a2 = a half word): with the flag set nothing happens and v0 is left alone. Otherwise it takes
// the lock word at *(a0) + 0x1A8 (`ll`/`sc` modelled as one attempt, which leaves a taken lock alone): the word becomes 1, the half goes to
// *(a0) + 0x3C, and when the lock still reads 1 it is cleared again; v0 = 1 on every path that reached the lock.
// 0x08AFA410 (a0 = an object, a1-a3 and t0 = four words): passes them to 0x08AFA3F0, then tail-calls 0x08B5293C with a0 = a0 + 0x2C and the
// same four words in a1-a3 and t0.
// 0x08B05788 (a0 = an object, a1 = an entry, a2 = a half word): with the signed half at a1 + 0xE4 already non-negative it is only returned.
// Otherwise the next index comes from a0 + 0x34 (which becomes one more) and is written into that half, the half at table[a0 + 0x24] + 2 * index
// is set to a2 and the 24-byte record at a0 + 0xC + 24 * index is cleared; v0 = the index.
// 0x08B16C5C (a0 = an object with a vtable, a1 = a target object): calls vtable entry 0xA0(object), hands its answer to 0x08B17A98, then calls
// vtable entry 0xB0(object, converted) and stores the answer at a1 + 0xA8; the tail call to 0x08B17AA8 gets the converted value in a0.
// 0x08B171D8 (a0 = an object): installs the vtable at 0x08CD91A0 and destroys the six members at a0 + 0x19B0, 0x1984, 0x1958, 0x192C, 0x1900
// and 0x18D4 through 0x08B28BE0; then calls 0x08B17FD8 on the object and tail-calls 0x08B64654 with a0 = the object.
// 0x08B174D4: registers 0x08D6112C through 0x08B1728C, then releases the two allocations at 0x08D62B40 and 0x08D62B3C through 0x08B1B99C,
// clearing each pointer as it is released.
void func_08B174D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = 0x08D6112Cu; call_here(rt, ctx, 0x08B1728Cu); G[2] = word(rt, 0x08D62B40u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B1B99Cu); put(rt, 0x08D62B40u, 0u); } G[2] = word(rt, 0x08D62B3Cu); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B1B99Cu); put(rt, 0x08D62B3Cu, 0u); } } G[16] = s0; G[17] = s1; }
// 0x08B238C0 (a0 = a string, a1 = forwarded to 0x08B1CB80): with the string non-empty, the last '/' from its last byte back to its second byte
// is overwritten with a zero byte; v0 = the string's end word and a1 = the byte count, or the slash address when one was found, for the tail call.
void func_08B238C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 text = ctx.gpr[4];
    const u32 begin = word(rt, text);
    const u32 end = begin + word(rt, text + 0x8u);
    ctx.gpr[2] = end;
    if (begin != end) {
        ctx.gpr[2] = 0x2Fu;
        const u32 last = end - 1u;
        if (load8(last) == 0x2Fu) {
            store8(last, 0u);
            ctx.gpr[5] = last;
            jump(ctx, 0x08B1CB80u);
            return;
        }
        const u32 count = last - begin;
        u32 cursor = last;
        for (u32 steps = 0u; steps != count; ++steps) {
            --cursor;
            if (load8(cursor) == 0x2Fu) {
                store8(cursor, 0u);
                ctx.gpr[5] = cursor;
                jump(ctx, 0x08B1CB80u);
                return;
            }
        }
        ctx.gpr[5] = count;
    }
    jump(ctx, 0x08B1CB80u);
}
// 0x08B2C780 (a0 = a descriptor, a1 = a candidate pointer, which must sit on a 16-byte boundary): v0 = 1 when the candidate is at or above the
// descriptor's first word and below its second, its own first word is below its second, and its words at +8 and +0xC are both -1.
void func_08B2C780(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 descriptor = ctx.gpr[4], candidate = ctx.gpr[5];
    u32 answer = 0u;
    if ((candidate & 0xFu) == 0u && word(rt, descriptor + 0x4u) <= candidate && candidate < word(rt, descriptor + 0x8u)
        && word(rt, candidate) < word(rt, candidate + 0x4u)) {
        const u32 marker = word(rt, candidate + 0x8u);
        if (marker == 0xFFFFFFFFu && word(rt, candidate + 0xCu) == marker) answer = 1u;
    }
    ctx.gpr[2] = answer;
}
// 0x08B2F70C (a0 = an object, a1 = a word): builds the six-word record at sp (a1 then zeros) and passes it, with the member at a0 + 0x8FC, to
// 0x08B344E0; then gives the record (a0 = sp) and *(a0 + 0x18) (a1) to the callback at *(a0 + 0x14) when there is one, and calls 0x08B3457C.
void func_08B2F70C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {31u, 0x28u}});
    const u32 member = object + 0x8FCu, record = frame.at(0u);
    put(rt, record, value);
    put(rt, record + 0x4u, 0u);
    put(rt, record + 0x8u, 0u);
    put(rt, record + 0xCu, 0u);
    put(rt, record + 0x10u, 0u);
    put(rt, record + 0x14u, 0u);
    call_set(rt, ctx, 0x08B344E0u, {member, value});
    const u32 callback = word(rt, object + 0x14u);
    if (callback != 0u) call_set(rt, ctx, callback, {record, word(rt, object + 0x18u)});
    call_set(rt, ctx, 0x08B3457Cu, {member});
}
// 0x08B319FC (no arguments; v0 = a state code): asks 0x08C7AEF0 for a state in a 0x20-byte frame; a negative answer maps to 3 when it is
// 0x80410B08 and 0 otherwise, and a non-negative one maps the frame's word to 1, 2, 0 or 4 when it is 1, 2, 0 or anything else.
void func_08B319FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08C7AEF0u); G[3] = G[2]; if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = 0x80410B08u; G[4] = G[3] == G[2] ? 3u : 0u; } else { G[3] = word(rt, frame.at(0u)); G[2] = 1u; G[4] = 1u; if (G[3] != G[2]) { G[2] = 2u; G[4] = 2u; if (G[3] != G[2]) G[4] = G[3] != 0u ? 4u : 0u; } } G[2] = G[4]; } }
// 0x08B328E8 (a0 = an object): installs the vtable at 0x08CDA730, clears the words at +4 and +8, takes 0x2C00 bytes from 0x08B318E4 and stores
// the pointer at +0x18, and clears the nine bytes at +0xC through +0x14 (v1 = the object + 0xC).
void func_08B328E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = ctx.gpr[4];
        G[16] = object;
        ctx.gpr[2] = 0x08CDA730u;            // the vtable
        put(rt, object, ctx.gpr[2]);
        ctx.gpr[4] = 0x2C00u;
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        call_here(rt, ctx, 0x08B318E4u);
        ctx.gpr[3] = object + 0xCu;
        store8(object + 0xCu, 0u);
        put(rt, object + 0x18u, ctx.gpr[2]);
        for (u32 offset = 1u; offset <= 8u; ++offset) store8(object + 0xCu + offset, 0u);
    }
    G[16] = s0;
}
// 0x08B3A710 (a0 = an object, a1 = a word): builds a 0x80-byte block, asking 0x08B3DFD0 for 1 entry of 0x40 bytes at sp + 0x30 into it, adds
// the object and a1 through 0x08B36358, releases the block with 0x08B3E06C and 0x08B3E028, and returns 0x08B36358's answer.
void func_08B3A710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x80u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x74u}, {16u, 0x70u}, {31u, 0x78u}});
    const u32 block = frame.at(0u);
    call_set(rt, ctx, 0x08B3DFD0u, {block, 1u, frame.at(0x30u), 0x40u});
    const u32 answer = call_set(rt, ctx, 0x08B36358u, {block, object, value});
    call_set(rt, ctx, 0x08B3E06Cu, {block});
    call_set(rt, ctx, 0x08B3E028u, {block});
    ctx.gpr[2] = answer;
}
// 0x08B3F360 (a0 = an object): v0 = the first word whose flag byte is set, the flags running from a0 + 0x20 for the count at a0 + 0x24; 0 when
// there is none or the count is zero.
void func_08B3F360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = word(rt, object + 0x24u);
    for (u32 index = 0u; index < count; ++index) {
        if (load8(object + 0x20u + index) != 0u) {
            ctx.gpr[2] = word(rt, object + (index << 2));
            return;
        }
    }
    ctx.gpr[2] = 0u;
}
// 0x08B426A8 (a0 = an object, a1 = a key, a2 = a word, a3 = a byte): looks the key up in the table at a0 + 0x8DC through 0x08B3EE18 and, only
// when it is found, passes the entry with the object, a2 and the byte to 0x08B42618 and returns its answer; otherwise v0 = 0.
void func_08B426A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], key = ctx.gpr[5], argument = ctx.gpr[6], flags = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}});
    const u32 found = call_set(rt, ctx, 0x08B3EE18u, {object + 0x8DCu, key});
    u32 answer = 0u;
    if (found != 0u) answer = call_set(rt, ctx, 0x08B42618u, {object, found, argument, flags});
    ctx.gpr[2] = answer;
}
// 0x08B4D650 (a0 = a float array, a1 / a2 = element indices, f12 = a scale): adds the scaled element a2, its word at +3 and its word at +6 to
// the elements a1, a1 + 3 and a1 + 6; f0 ends as the last sum and v0 as the address of the a1 + 3 element.
void func_08B4D650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 source = (ctx.gpr[6] << 2) + base;
    const u32 target = (ctx.gpr[5] << 2) + base;
    const u32 third = ((ctx.gpr[5] + 3u) << 2) + base;
    const u32 sixth = ((ctx.gpr[5] + 6u) << 2) + base;
    ctx.fpr[1] = float_at(rt, source) * ctx.fpr[12];
    ctx.fpr[0] = float_at(rt, target);
    ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1];
    put_float(rt, target, ctx.fpr[0]);
    ctx.fpr[0] = float_at(rt, source + 0xCu);
    ctx.fpr[1] = float_at(rt, third);
    ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[0];
    ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0];
    put_float(rt, third, ctx.fpr[1]);
    ctx.fpr[2] = float_at(rt, source + 0x18u);
    ctx.fpr[0] = float_at(rt, sixth);
    ctx.fpr[12] = ctx.fpr[12] * ctx.fpr[2];
    ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[12];
    put_float(rt, sixth, ctx.fpr[0]);
    ctx.gpr[2] = third;
}
// 0x08B5314C (a0 = an object with a 16-bit count at +4): walks the count entries from a0 + 0x20, 0x20 bytes apart, calling 0x08B52F58 on each
// with a1 = a0 - *(a0 + 0x1C), and finally stores a0 at a0 + 0x1C; v0 = the count when the walk is skipped and 0 after it.
void func_08B5314C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = load16(object + 0x4u);
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}});
    ctx.gpr[2] = count;
    if (static_cast<s32>(count) > 0) {
        u32 entry = object + 0x20u;
        s32 done = 0;
        u32 more = 1u;
        while (more != 0u) {
            call_set(rt, ctx, 0x08B52F58u, {entry, object - word(rt, object + 0x1Cu)});
            ++done;
            entry += 0x20u;
            more = done < static_cast<s32>(load16(object + 0x4u)) ? 1u : 0u;
        }
        ctx.gpr[2] = 0u;
    }
    put(rt, object + 0x1Cu, object);
}
// 0x08B5E1DC (a0 = an object): clears the object's first word, calls 0x08B5DE48 on it, records 0x08C7A888's answer at 0x08D6E134, calls
// 0x08B6085C(*(0x08D6E120), 1), copies *(0x08D6E120) to the object and finally calls 0x08C7A8A8 with 0x08D6E134's word.
void func_08B5E1DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = ctx.gpr[4];
        G[16] = object;
        put(rt, object, 0u);
        call_here(rt, ctx, 0x08B5DE48u);
        call_here(rt, ctx, 0x08C7A888u);
        put(rt, 0x08D6E134u, ctx.gpr[2]);   // the answer of 0x08C7A888
        ctx.gpr[5] = 1u;
        ctx.gpr[4] = word(rt, 0x08D6E120u);
        call_here(rt, ctx, 0x08B6085Cu);
        ctx.gpr[2] = word(rt, 0x08D6E120u);
        put(rt, object, ctx.gpr[2]);
        ctx.gpr[4] = word(rt, 0x08D6E134u);
        call_here(rt, ctx, 0x08C7A8A8u);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// 0x08B64F08 (a0 = an object): installs the vtable at 0x08CDC170, initialises the member at a0 + 8 through 0x08B61BC8, releases the pointer at
// a0 + 0x18 through 0x08B61FC0 when the byte at a0 + 0xC is set and the pointer is there, calls 0x08B5C280 on the object and tail-calls
// 0x08B64654 with a0 = the object.
void func_08B64F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        put(rt, object, 0x08CDC170u);
        call_set(rt, ctx, 0x08B61BC8u, {object + 0x8u});
        if (load8(object + 0xCu) != 0u) {
            const u32 pointer = word(rt, object + 0x18u);
            if (pointer != 0u) call_set(rt, ctx, 0x08B61FC0u, {pointer});
        }
        call_set(rt, ctx, 0x08B5C280u, {object});
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x08B64654u);
}
// 0x08B6594C (a0 = an object, a1 = a structure, a2 = a word): passes the object and the structure's member at a1 + 0x6C to 0x08B5C450, that
// member and a2 to 0x08B5D1E0, and the structure with 1 to 0x08B6534C; v0 = a0.
void func_08B6594C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5] + 0x6Cu; G[18] = G[5]; G[5] = G[16]; G[17] = G[6]; G[19] = G[4]; call_here(rt, ctx, 0x08B5C450u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B5D1E0u); G[4] = G[18]; G[5] = 1u; call_here(rt, ctx, 0x08B6534Cu); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08B82EC4 (a0 = an index, a1 / a2 = two unsigned bounds; v0 = a state word): with the index above 3, or either bound above 0x8000, the answer is
// the constant 0x80440010 (index out of range) or 0x8044000A; otherwise the entry of the table at 0x08D740EC indexed by a0 is passed to
// 0x08C7ABD0 and its result is the answer.
void func_08B82EC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4], first_bound = ctx.gpr[5], second_bound = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 result = 0x80440010u;
    if (index < 4u) {
        result = 0x8044000Au;
        if (first_bound <= 0x8000u && second_bound <= 0x8000u) result = call_set(rt, ctx, 0x08C7ABD0u, {word(rt, 0x08D740ECu + 4u * index)});
    }
    ctx.gpr[2] = result;
}
// 0x08B82F94 (a0 = an index, a1 / a2 = two unsigned bounds; v0 = a state word): with the index above 3, or either bound above 0x8000, the answer is
// the constant 0x80440010 (index out of range) or 0x8044000A; otherwise the entry of the table at 0x08D740EC indexed by a0 is passed to
// 0x08C7ABA8 and its result is the answer.
void func_08B82F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4], first_bound = ctx.gpr[5], second_bound = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 result = 0x80440010u;
    if (index < 4u) {
        result = 0x8044000Au;
        if (first_bound <= 0x8000u && second_bound <= 0x8000u) result = call_set(rt, ctx, 0x08C7ABA8u, {word(rt, 0x08D740ECu + 4u * index)});
    }
    ctx.gpr[2] = result;
}
// 0x08B85860 (a0 = an object, a1 = a pointer to a value): reads the value; when it is missing it reports through 0x08A5BB7C(0x08C97BA4),
// then has the value's vtable entry 0x5C fill the 0x20-byte buffer at sp, appends that buffer to a0 + 0x14 through 0x08A6A23C and releases it
// through 0x08A69D68.
void func_08B85860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x14u; G[4] = 0x08C97BA4u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A6A23Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; }
// 0x08B88374 (a0 = the object): stores the vtable word 0x08CBAF98 at +0, calls 0x08A5B9EC on the members at +0x34, +0x30, +0x2C,
// +0x28, +0x24, +0x20 and +0x14 (in that order, a0 = the member's address), then tail-calls 0x08A780B0 with a0 = the object.
void func_08B88374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[16] = object;
        ctx.gpr[2] = 0x08CBAF98u;
        put(rt, object, ctx.gpr[2]);
        for (const u32 offset : {0x34u, 0x30u, 0x2Cu, 0x28u, 0x24u, 0x20u, 0x14u}) {
            ctx.gpr[4] = object + offset;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x08A780B0u);
}
// 0x08B92A3C (a0 = one past the last slot of an ascending run of 8-byte (float key, word tag) pairs, a1 = the pair to insert):
// walks down from a0 - 8; each pair that sorts after the new one (larger key, or equal key and a larger signed tag) moves up one slot.
// The new pair goes into the hole: key as a float, tag at +4. v0, v1, a1 and f0 are left as the walk's last loads and compares set them.
void func_08B92A3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float key = float_at(rt, ctx.gpr[5]);
    const u32 tag = word(rt, ctx.gpr[5] + 4u);
    ctx.fpr[1] = key;
    ctx.gpr[6] = tag;
    u32 hole = ctx.gpr[4];
    u32 scan = hole - 8u;
    u32 scan_tag = ctx.gpr[5];
    u32 v0 = ctx.gpr[2];
    float scan_key = 0.0f;
    for (;;) {
        scan_key = float_at(rt, scan);
        bool stop = false;
        if (key < scan_key) {
            scan_tag = word(rt, scan + 4u);
            v0 = word(rt, scan);
        } else if (scan_key < key) {
            stop = true;
        } else {
            scan_tag = word(rt, scan + 4u);
            v0 = static_cast<s32>(tag) < static_cast<s32>(scan_tag) ? 1u : 0u;
            stop = v0 == 0u;
            if (!stop) v0 = word(rt, scan);
        }
        if (stop) {
            put_float(rt, hole, key);
            break;
        }
        put(rt, hole + 4u, scan_tag);
        put(rt, hole, v0);
        hole = scan;
        scan -= 8u;
    }
    put(rt, hole + 4u, tag);
    ctx.gpr[2] = v0;
    ctx.gpr[3] = scan;
    ctx.gpr[4] = hole;
    ctx.gpr[5] = scan_tag;
    ctx.fpr[0] = scan_key;
}
// 0x08BA6000 (a0 = an object, a1 = a callback): when bit 0 of the halfword at +0xE is set, v0 = the word at +0x68. Otherwise the
// callback is called on the result of 0x08AF802C(object), and the callback's result is tail-called into 0x08AF7FF8 with a0 = the object
// and a1 = that result.
void func_08BA6000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 callback = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = object;
        ctx.gpr[17] = callback;
        if ((load16(object + 0xEu) & 1u) != 0u) {
            ctx.gpr[2] = word(rt, object + 0x68u);
        } else {
            call_here(rt, ctx, 0x08AF802Cu);
            ctx.gpr[4] = ctx.gpr[2];
            call_here(rt, ctx, callback);
            ctx.gpr[5] = ctx.gpr[2];
            ctx.gpr[4] = object;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08AF7FF8u);
}
// 0x08BAC3C0 (a0 = first 0x20-byte slot, a1 = one past the last slot, a2 = a 0x20-byte source): copies the source into every slot from a0
// up to (not including) a1: seven words, then the byte at +0x1C. v0 = that byte and v1 = the source's word at +4 afterwards.
void func_08BAC3C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    if (end == first) return;
    u32 slot = first;
    do {
        u32 block[7];
        for (u32 i = 0; i < 7u; ++i) block[i] = word(rt, source + 4u * i);
        const u32 last = load8(source + 0x1Cu);
        for (u32 i = 0; i < 7u; ++i) put(rt, slot + 4u * i, block[i]);
        store8(slot + 0x1Cu, last);
        ctx.gpr[2] = last;
        ctx.gpr[3] = block[1];
        slot += 0x20u;
    } while (end != slot);
}
// 0x08BBA77C (a0 = first 0x20-byte slot, a1 = one past the last slot, a2 = a 0x20-byte source): copies the source's eight words into every
// slot from a0 up to (not including) a1. v1 = the source's first word and v0 = its last word afterwards.
void func_08BBA77C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[13] = G[5]; G[11] = G[6]; if (G[5] != G[4]) { G[10] = G[4]; G[12] = G[4]; do { G[3] = word(rt, G[11]); G[4] = word(rt, G[11] + 4u); G[5] = word(rt, G[11] + 8u); G[6] = word(rt, G[11] + 0xCu); G[7] = word(rt, G[11] + 0x10u); G[8] = word(rt, G[11] + 0x14u); G[9] = word(rt, G[11] + 0x18u); G[2] = word(rt, G[11] + 0x1Cu); put(rt, G[10], G[3]); put(rt, G[10] + 0x1Cu, G[2]); put(rt, G[10] + 4u, G[4]); put(rt, G[10] + 8u, G[5]); put(rt, G[10] + 0xCu, G[6]); put(rt, G[10] + 0x10u, G[7]); put(rt, G[10] + 0x14u, G[8]); put(rt, G[10] + 0x18u, G[9]); G[10] = G[12] + 0x20u; G[12] = G[10]; } while (G[13] != G[10]); } }
// 0x08C49E50 (a0 = the first 0x54-byte record, a1 = one past the last, a2 = the first destination record): for each record from a0 up to a1,
// its 0x54 bytes (five 16-byte blocks, then one word) are copied to the destination when that is not null; both advance by 0x54.
// v0 = the last destination pointer.
void func_08C49E50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = G[4]; G[11] = G[5]; G[9] = G[6]; if (G[4] != G[5]) for (;;) { G[6] = G[8]; if (G[9] != 0u) { G[7] = G[9]; G[10] = G[8] + 0x50u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[10]); G[2] = word(rt, G[6]); put(rt, G[7], G[2]); } G[8] += 0x54u; G[9] += 0x54u; if (G[11] == G[8]) break; } G[2] = G[9]; }
// 0x08C4F62C (a0 = the source object, a1 = a one-byte result, a2 = the growable array): clears the byte at a1, then appends the word at a0 + 8 to
// the array: with the current element (a2 + 4) equal to the end (a2 + 8) the append goes through 0x08C4F48C(array, current, sp, value) with the
// value twice in an 8-byte slot on the frame; otherwise the word and a copy of it are stored at the current element (before it and at +4) and the
// array's current pointer becomes either that element + 8, or 8 when the element is null (the branch-likely's delay slot adds 8 to the null).
void func_08C4F62C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], appended = ctx.gpr[5], array = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 value = word(rt, object + 0x8u);
    const u32 slot = frame.at(0u);
    store8(appended, 0u);
    const u32 current = word(rt, array + 0x4u), end = word(rt, array + 0x8u);
    put(rt, slot, value);
    put(rt, slot + 0x4u, value);
    if (current == end) {
        call_set(rt, ctx, 0x08C4F48Cu, {array, current, slot, value});
        return;
    }
    u32 next;
    if (current == 0u) {
        next = current + 0x8u;
    } else {
        put(rt, current + 0x4u, value);
        put(rt, current, value);
        next = word(rt, array + 0x4u) + 0x8u;
    }
    put(rt, array + 0x4u, next);
    // the asm returns with v0 still holding the array's end word
    ctx.gpr[2] = end;
}
namespace {
// Shared body of 0x08C66D44 and 0x08C6843C: a1 points at a record (a word, then a byte at +4). The record is copied into the frame (the word
// at +8, the byte at +0xC) and the callee gets a1 = that copy, a3 = its low byte sign-extended, t0 = `t0`, t2 / t3 = the old t0 / t1.
// The callee's v0 is the answer; v1 becomes the frame's word at +4, whose low byte is the callee's v1 (stored at +0x14, byte copied to +4).
void record_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, u32 t0) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    ctx.gpr[10] = ctx.gpr[8];
    ctx.gpr[7] = sext(ctx.gpr[7], 8u);
    ctx.gpr[11] = ctx.gpr[9];
    ctx.gpr[8] = t0;
    const u32 record_byte = load8(ctx.gpr[5] + 4u);
    const u32 record_word = word(rt, ctx.gpr[5]);
    ctx.gpr[2] = record_byte;
    ctx.gpr[3] = record_word;
    store8(frame.at(0xCu), record_byte);
    put(rt, frame.at(8u), record_word);
    ctx.gpr[5] = frame.at(8u);
    call_here(rt, ctx, target);
    const u32 answer = ctx.gpr[2];
    put(rt, frame.at(0x14u), ctx.gpr[3]);
    store8(frame.at(4u), load8(frame.at(0x14u)));
    ctx.gpr[16] = answer;
    ctx.gpr[2] = answer;
    ctx.gpr[3] = word(rt, frame.at(4u));
}
} // namespace

// 0x08C66D44: see record_call (the callee is 0x08C66844 with t0 = 0x4C).
void func_08C66D44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[10] = G[8]; G[7] = sext(G[7] % 0x100u, 8u); G[11] = G[9]; G[8] = 0x4Cu; G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C66844u); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[17] = word(rt, frame.at(4u)); G[3] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08C6843C: the same as 0x08C66D44 (see record_call) with the callee 0x08C67F3C and t0 = 0.
void func_08C6843C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[10] = G[8]; G[7] = sext(G[7] % 0x100u, 8u); G[11] = G[9]; G[8] = 0u; G[2] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[5] = frame.at(8u); store8(frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08C67F3Cu); G[16] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[16]; G[17] = word(rt, frame.at(4u)); G[3] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08C6FF80 (a0 = an object): calls 0x08B65660 on the sub-object at +4, then sets the object's vtable words (0x08CDBD94 at +0,
// 0x08CDBDA8 at +4) and clears the sub-object's fields at +0x70, +0x74, +0x75, +0x78, +0x7C, +0x80 and +0x84. v0 = 0x08CDBD94 on return.
void func_08C6FF80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 object = ctx.gpr[4];
    const u32 sub = object + 4u;
    ctx.gpr[16] = sub;
    ctx.gpr[17] = object;
    ctx.gpr[4] = sub;
    call_here(rt, ctx, 0x08B65660u);
    put(rt, object + 4u, 0x08CDBDA8u);
    ctx.gpr[2] = 0x08CDBD94u;
    store8(sub + 0x74u, 0u);
    put(rt, sub + 0x84u, 0u);
    put(rt, object, ctx.gpr[2]);
    put(rt, sub + 0x70u, 0u);
    store8(sub + 0x75u, 0u);
    put(rt, sub + 0x78u, 0u);
    put(rt, sub + 0x7Cu, 0u);
    put(rt, sub + 0x80u, 0u);
}
// 0x08C74B00 (a0 = an object, a1 = an argument): unless the object is 0x08D77498 (then v0 = that address and the call is skipped),
// calls 0x08B60804 on (object + 8, -1); if its result is positive it is returned, else the object and a1 are tail-called into 0x08C74884.
void func_08C74B00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[2] = 0x08D77498u;
        ctx.gpr[16] = object;
        ctx.gpr[4] = object + 8u;
        ctx.gpr[17] = argument;
        ctx.gpr[5] = 0xFFFFFFFFu;
        if (object != 0x08D77498u) {
            call_here(rt, ctx, 0x08B60804u);
            ctx.gpr[4] = object;
            ctx.gpr[5] = argument;
            tail = static_cast<s32>(ctx.gpr[2]) <= 0;
        }
    }
    if (tail) jump(ctx, 0x08C74884u);
}
// 0x08C76AFC (a0 = an object): when the byte at +0x80 is set, calls 0x08B61FC0 on the word at +0x78 (if not null) and clears +0x78 and +0x80.
// Then calls 0x08B61FC0 on the word at +0x94 (if not null) and clears +0xA0, +0x94, +0x98 and +0x9C. v0 = the word at +0x94 (or its call's result).
void func_08C76AFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[16] = object;
    if (load8(object + 0x80u) != 0u) {
        const u32 first = word(rt, object + 0x78u);
        ctx.gpr[4] = first;
        if (first != 0u) call_here(rt, ctx, 0x08B61FC0u);
        put(rt, object + 0x78u, 0u);
        store8(object + 0x80u, 0u);
    }
    const u32 second = word(rt, object + 0x94u);
    ctx.gpr[2] = second;
    ctx.gpr[4] = second;
    if (second != 0u) call_here(rt, ctx, 0x08B61FC0u);
    put(rt, object + 0xA0u, 0u);
    put(rt, object + 0x94u, 0u);
    put(rt, object + 0x98u, 0u);
    put(rt, object + 0x9Cu, 0u);
}
// 0x08C7978C (a0 = this, a1 = a source object with two base sub-objects): this+0 gets the source's first vtable word and the word at
// (source + 0xC) is stored at this + (that vtable's word at -0xC), then 0x08C786B4 is called on (this + 8, that word). Then the same for
// the source's second vtable (+4) and word (+8), with this+4 cleared.
void func_08C7978C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[5]); G[5] = word(rt, G[5] + 0xCu); G[3] = word(rt, G[2] - 0xCu); put(rt, G[4], G[2]); G[4] += 8u; G[3] = G[16] + G[3]; put(rt, G[3], G[5]); call_here(rt, ctx, 0x08C786B4u); G[2] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); G[3] = word(rt, G[2] - 0xCu); put(rt, G[16], G[2]); G[3] = G[16] + G[3]; put(rt, G[16] + 4u, 0u); put(rt, G[3], G[4]); } G[16] = s0; G[17] = s1; }
// 0x08C7A688 (a0 = this, a1 = a source object): this+0 gets the source's vtable word; this + (that vtable's word at -0xC) gets the source's
// word at +0x20; this+8 gets the source's word at +0x24; then 0x08C786B4 is called on (this + 0xC, the +0x20 word), and 0x08C553B0 on
// (this, source + 4). v0 and v1 are the last callee's.
void func_08C7A688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x24u); G[5] = word(rt, G[5] + 0x20u); G[2] = word(rt, G[3] - 0xCu); put(rt, G[4], G[3]); G[2] = G[4] + G[2]; put(rt, G[2], G[5]); G[4] += 0xCu; put(rt, G[16] + 8u, G[6]); call_here(rt, ctx, 0x08C786B4u); G[4] = G[16]; G[5] = G[17] + 4u; call_here(rt, ctx, 0x08C553B0u); } G[16] = s0; G[17] = s1; G[18] = s2; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_191
} // namespace gt::game

#define HOT191(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_191::name, gt::ReturnKind::kind)
HOT191(0x08B85A28u, func_08B85A28, Word);
HOT191(0x08C02760u, func_08C02760, Word);
HOT191(0x08C0282Cu, func_08C0282C, Word);
HOT191(0x08C067F4u, func_08C067F4, Word);
HOT191(0x08C068C0u, func_08C068C0, Word);
HOT191(0x08C123F0u, func_08C123F0, Word);
HOT191(0x08C1251Cu, func_08C1251C, Word);
HOT191(0x08C25104u, func_08C25104, Word);
HOT191(0x08C30D44u, func_08C30D44, Word);
HOT191(0x0886FAF8u, func_0886FAF8, Word);
HOT191(0x0886FE50u, func_0886FE50, Word);
HOT191(0x0886FFFCu, func_0886FFFC, Word);
HOT191(0x088701A8u, func_088701A8, Word);
HOT191(0x08880980u, func_08880980, Word);
HOT191(0x08BBB0DCu, func_08BBB0DC, Word);
HOT191(0x08B9FEE4u, func_08B9FEE4, Word);
HOT191(0x08BA029Cu, func_08BA029C, Word);
HOT191(0x08BA3824u, func_08BA3824, Word);
HOT191(0x08BBA134u, func_08BBA134, Word);
HOT191(0x08BBA268u, func_08BBA268, Word);
HOT191(0x08A81838u, func_08A81838, Word);
HOT191(0x08A81E4Cu, func_08A81E4C, Word);
HOT191(0x08A82014u, func_08A82014, Word);
HOT191(0x08A9AC60u, func_08A9AC60, Word);
HOT191(0x08A69144u, func_08A69144, Word);
HOT191(0x08AB2F70u, func_08AB2F70, Word);
HOT191(0x08AB5A68u, func_08AB5A68, Word);
HOT191(0x08AB63ACu, func_08AB63AC, Word);
HOT191(0x08996250u, func_08996250, Word);
HOT191(0x089D75D8u, func_089D75D8, Word);
HOT191(0x089D7640u, func_089D7640, Word);
HOT191(0x089D8BB8u, func_089D8BB8, Word);
HOT191(0x0887E290u, func_0887E290, Word);
HOT191(0x08C3F0A0u, func_08C3F0A0, Word);
HOT191(0x0887E2F8u, func_0887E2F8, Word);
HOT191(0x0887E360u, func_0887E360, Word);
HOT191(0x0887E3C8u, func_0887E3C8, Word);
// HOT191(0x0892B974u, func_0892B974, Word);  // no comparable synthetic case yet
// HOT191(0x089DA558u, func_089DA558, Float);  // no comparable synthetic case yet
// HOT191(0x089DA768u, func_089DA768, Float);  // no comparable synthetic case yet
HOT191(0x089DA7D0u, func_089DA7D0, Float);
HOT191(0x08C3FE50u, func_08C3FE50, Word);
HOT191(0x08C40D84u, func_08C40D84, Word);
// HOT191(0x08B89238u, func_08B89238, Word);  // no comparable synthetic case yet
HOT191(0x08C0D9E0u, func_08C0D9E0, Word);
HOT191(0x08B08D84u, func_08B08D84, Word);
HOT191(0x08B09110u, func_08B09110, Word);
HOT191(0x08B08EB4u, func_08B08EB4, Word);
HOT191(0x089F7CB4u, func_089F7CB4, Word);
HOT191(0x089F7EFCu, func_089F7EFC, Word);
HOT191(0x089EFEB4u, func_089EFEB4, Word);
HOT191(0x089F0054u, func_089F0054, Word);
// HOT191(0x088EEEB8u, func_088EEEB8, Word);  // no comparable synthetic case yet
HOT191(0x088EF0A8u, func_088EF0A8, Word);
// HOT191(0x0885E430u, func_0885E430, Word);  // no comparable synthetic case yet
// HOT191(0x08869D70u, func_08869D70, Word);  // no comparable synthetic case yet
HOT191(0x08875658u, func_08875658, Word);
HOT191(0x0887E9B4u, func_0887E9B4, Word);
// HOT191(0x08885E48u, func_08885E48, Word);  // no comparable synthetic case yet
HOT191(0x08894E24u, func_08894E24, Word);
HOT191(0x088984E4u, func_088984E4, Word);
HOT191(0x08899AB0u, func_08899AB0, Word);
HOT191(0x088A5D50u, func_088A5D50, Word);
HOT191(0x088AFB3Cu, func_088AFB3C, Word);
HOT191(0x088D4508u, func_088D4508, Word);
HOT191(0x088D6294u, func_088D6294, Word);
HOT191(0x088D6AD0u, func_088D6AD0, Word);
HOT191(0x088D6D58u, func_088D6D58, Word);
HOT191(0x088E0C50u, func_088E0C50, Word);
HOT191(0x088E65E0u, func_088E65E0, Word);
HOT191(0x088E855Cu, func_088E855C, DoubleWord);
HOT191(0x088EC3C4u, func_088EC3C4, Word);
HOT191(0x088FB2D0u, func_088FB2D0, Word);
HOT191(0x0891635Cu, func_0891635C, Word);
HOT191(0x08920064u, func_08920064, Word);
HOT191(0x08938AA4u, func_08938AA4, Word);
HOT191(0x08939D50u, func_08939D50, Word);
HOT191(0x08968770u, func_08968770, Word);
HOT191(0x08989060u, func_08989060, Word);
HOT191(0x0898952Cu, func_0898952C, Word);
HOT191(0x089A7E14u, func_089A7E14, Word);
// HOT191(0x089BF568u, func_089BF568, Word);  // no comparable synthetic case yet
HOT191(0x089C4BB0u, func_089C4BB0, Word);
HOT191(0x089CD910u, func_089CD910, Float);
HOT191(0x089EDEDCu, func_089EDEDC, Word);
HOT191(0x08A0D51Cu, func_08A0D51C, Word);
HOT191(0x08A1371Cu, func_08A1371C, Word);
HOT191(0x08A1C11Cu, func_08A1C11C, Word);
HOT191(0x08A23838u, func_08A23838, Word);
// HOT191(0x08A2703Cu, func_08A2703C, Word);  // no comparable synthetic case yet
HOT191(0x08A341A4u, func_08A341A4, Word);
HOT191(0x08A35594u, func_08A35594, Word);
HOT191(0x08A3AAB8u, func_08A3AAB8, Word);
HOT191(0x08A3D720u, func_08A3D720, Word);
// HOT191(0x08A3DB74u, func_08A3DB74, Word);  // no comparable synthetic case yet
HOT191(0x08A41348u, func_08A41348, Word);
HOT191(0x08A4DFB4u, func_08A4DFB4, Word);
HOT191(0x08A4E01Cu, func_08A4E01C, DoubleWord);
HOT191(0x08A50634u, func_08A50634, Word);
// HOT191(0x08A562F0u, func_08A562F0, Word);  // no comparable synthetic case yet
// HOT191(0x08A60FB0u, func_08A60FB0, Word);  // no comparable synthetic case yet
HOT191(0x08A76D00u, func_08A76D00, Word);
HOT191(0x08AB370Cu, func_08AB370C, Word);
HOT191(0x08ABD724u, func_08ABD724, DoubleWord);
HOT191(0x08ACBC10u, func_08ACBC10, Word);
HOT191(0x08AD5834u, func_08AD5834, Word);
HOT191(0x08AD98F0u, func_08AD98F0, Word);
HOT191(0x08AE0CD8u, func_08AE0CD8, Word);
HOT191(0x08AE0F64u, func_08AE0F64, Word);
// HOT191(0x08AEEE50u, func_08AEEE50, Word);  // no comparable synthetic case yet
// HOT191(0x08AF0910u, func_08AF0910, Word);  // no comparable synthetic case yet
// HOT191(0x08AF4294u, func_08AF4294, Word);  // no comparable synthetic case yet
HOT191(0x08B09040u, func_08B09040, Word);
HOT191(0x08B090A8u, func_08B090A8, Word);
HOT191(0x08AFA410u, func_08AFA410, Word);
HOT191(0x08B05788u, func_08B05788, Word);
HOT191(0x08B16C5Cu, func_08B16C5C, Word);
HOT191(0x08B171D8u, func_08B171D8, Word);
// HOT191(0x08B174D4u, func_08B174D4, Word);  // no comparable synthetic case yet
HOT191(0x08B238C0u, func_08B238C0, Word);
HOT191(0x08B2C780u, func_08B2C780, Word);
HOT191(0x08B2F70Cu, func_08B2F70C, Word);
// HOT191(0x08B319FCu, func_08B319FC, Word);  // no comparable synthetic case yet
HOT191(0x08B328E8u, func_08B328E8, Word);
HOT191(0x08B3A710u, func_08B3A710, Word);
HOT191(0x08B3F360u, func_08B3F360, Word);
HOT191(0x08B426A8u, func_08B426A8, Word);
HOT191(0x08B4D650u, func_08B4D650, Word);
HOT191(0x08B5314Cu, func_08B5314C, Word);
HOT191(0x08B5E1DCu, func_08B5E1DC, Word);
HOT191(0x08B64F08u, func_08B64F08, Word);
// HOT191(0x08B6594Cu, func_08B6594C, Word);  // no comparable synthetic case yet
HOT191(0x08B82EC4u, func_08B82EC4, Word);
HOT191(0x08B82F94u, func_08B82F94, Word);
// HOT191(0x08B85860u, func_08B85860, Word);  // no comparable synthetic case yet
HOT191(0x08B88374u, func_08B88374, Word);
HOT191(0x08B92A3Cu, func_08B92A3C, Word);
HOT191(0x08BA6000u, func_08BA6000, Word);
HOT191(0x08BAC3C0u, func_08BAC3C0, Word);
HOT191(0x08BBA77Cu, func_08BBA77C, Word);
HOT191(0x08C49E50u, func_08C49E50, Word);
HOT191(0x08C4F62Cu, func_08C4F62C, Word);
// HOT191(0x08C66D44u, func_08C66D44, DoubleWord);  // no comparable synthetic case yet
// HOT191(0x08C6843Cu, func_08C6843C, DoubleWord);  // no comparable synthetic case yet
HOT191(0x08C6FF80u, func_08C6FF80, Word);
HOT191(0x08C74B00u, func_08C74B00, Word);
HOT191(0x08C76AFCu, func_08C76AFC, Word);
// HOT191(0x08C7978Cu, func_08C7978C, Word);  // no comparable synthetic case yet
// HOT191(0x08C7A688u, func_08C7A688, Word);  // no comparable synthetic case yet
