// Hot batch 186: twenty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_186 {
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


// Destructor: the vtable, the sub-object at +`offset` released by `release` (and a conditional member), base destructor `base`;
// the caller tail-calls the sized-array tail (0x08A5BC54).
// The virtual at +0x20 (a size in bytes) of the object, as a count above 0x80.
void excess_over_128(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 size = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x20u), {self});
    u32 result = 0u;
    if (size >= 0x81u) result = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x20u), {self}) - 0x80u;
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

void func_088056A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08AC2C50u); call_here(rt, ctx, 0x08805BC0u); call_here(rt, ctx, 0x088057A0u); call_here(rt, ctx, 0x08ABDF48u); call_here(rt, ctx, 0x08AC3340u); call_here(rt, ctx, 0x08ABCE64u); call_here(rt, ctx, 0x08805B80u); call_here(rt, ctx, 0x08805AF8u); } jump(ctx, 0x088057B0u); }
void func_08817DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4] + 4u;
    const u32 index = ctx.gpr[5];
    ctx.gpr[2] = 0u;
    if (static_cast<s32>(index) < 0) return;
    if (!(static_cast<s32>(index) < static_cast<s32>(word(rt, base + 0xCu)))) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 slot = word(rt, base + 8u) + index;
    if (slot >= 0x64u) slot -= 0x64u;
    ctx.gpr[2] = base + slot * 148u + 0x10u;
}
void func_08818210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xB0u);
    const u32 stack_0 = word(rt, frame.at(0xB0u));
    const u32 stack_1 = byte_at(rt, frame.at(0xB4u));
    const u32 stack_2 = byte_at(rt, frame.at(0xB8u));
    const u32 stack_3 = word(rt, frame.at(0xBCu));
    const u32 record = frame.at(0x0u);
    set_byte(rt, record + 4u, 3u);
    set_byte(rt, record + 5u, stack_0);
    put(rt, record, ctx.gpr[5]);
    put(rt, record + 8u, stack_1);
    set_byte(rt, record + 0xCu, stack_2);
    put(rt, record + 0x10u, ctx.gpr[6]);
    set_byte(rt, record + 0x14u, ctx.gpr[8]);
    put(rt, record + 0x18u, ctx.gpr[10]);
    put(rt, record + 0x1Cu, stack_3);
    call(rt, ctx, 0x08818168u, {ctx.gpr[4], record, ctx.gpr[6], stack_2, ctx.gpr[8], ctx.gpr[9], ctx.gpr[10]});
}
u32 registered_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    constexpr u32 kLock = 0x08CE2AE0u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {kLock});
    const u32 object = word(rt, slot);
    const u32 result = (object == 0u || word(rt, object + 4u) == 0u) ? 0u : object;
    call(rt, ctx, 0x08B3457Cu, {kLock});
    ctx.gpr[2] = result;
    return result;
}
void func_08820AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { registered_object(rt, ctx, 0x08CE2AD8u); }
void func_08820B14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { registered_object(rt, ctx, 0x08CE2ADCu); }
void func_0885D248(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 list = word(rt, ctx.gpr[4]);
    const s32 count = static_cast<s32>(word(rt, list + 4u));
    if (count <= 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 base = word(rt, list);
    u32 found = byte_at(rt, base + 0x15u) != 0u ? 1u : 0u;
    u32 cursor = base + 0x19Du;
    for (s32 index = 1; found == 0u && index != count; ++index, cursor += 0x188u)
        if (byte_at(rt, cursor) != 0u) found = 1u;
    ctx.gpr[2] = found;
}
void func_0885DAB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    u32 length = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        length = call(rt, ctx, 0x08B35F60u, {source});
        for (u32 offset = 0u; offset < 4u; ++offset) set_byte(rt, self + offset, 0u);
    }
    tail_call(ctx, 0x08B7C830u, {self, source, static_cast<s32>(length) < 3 ? length : 3u});
}
void func_0885DB04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    set_byte(rt, self + 0x17u, 1u);
    put(rt, self + 0x24u, 0xFFFFFFFFu);
    set_byte(rt, self + 0x16u, 1u);
    set_byte(rt, self + 0x15u, 0u);
    put(rt, self + 0x1Cu, 0xFFFFFFFFu);
    put(rt, self + 0x20u, 0xFFFFFFFFu);
    for (u32 index = 0u; index < 2u; ++index) {
        set_byte(rt, self + 0x40u + index, 0u);
        put(rt, self + 0x44u + index * 4u, 0xFFFFFFFFu);
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
}
void func_0885DD1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 first = self + 0x120u;
    call(rt, ctx, 0x088A6C18u, {first});
    ctx.gpr[2] = byte_at(rt, self + 0x16u);
    if (ctx.gpr[2] == 0u) {
        call(rt, ctx, 0x088A6C18u, {self + 0x50u, first});
        set_byte(rt, self + 0x16u, 1u);
    }
}
void func_0885DE94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    const u32 block = call(rt, ctx, 0x08B62344u, {0x60u});
    call(rt, ctx, 0x08894848u, {block, word(rt, owner + 0x5F4u), argument});
    ctx.gpr[2] = block;
}
void func_08884DA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4] + 0x198u;
    if ((ctx.gpr[5] & 0xFFu) != 0u) {
        for (u32 index = 0u; index < 0x1Fu; ++index) put(rt, base + index * 4u, 0xFFFFFFFFu);
        put(rt, base + 0x7Cu, 0xFFFFFFFFu);
        ctx.gpr[2] = base + 0x7Cu;
    } else {
        for (u32 index = 0u; index < 0x20u; ++index) put(rt, base + index * 4u, 0u);
        ctx.gpr[2] = 0x20u;
    }
}
void func_08894770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[6];
    const u32 size = call(rt, ctx, 0x08898230u);
    call(rt, ctx, 0x08B36018u, {destination, 0u, size});
    const u32 value = word(rt, self + 0x54u);
    for (u32 byte = 0u; byte < 4u; ++byte) set_byte(rt, destination + byte, value >> (8u * byte));
    ctx.gpr[2] = destination + call(rt, ctx, 0x08898230u);
}
void func_08896350(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, ctx.gpr[5], call(rt, ctx, 0x0892B918u, {word(rt, self + 0x68u)}));
    set_byte(rt, ctx.gpr[6], call(rt, ctx, 0x0892B940u, {word(rt, self + 0x68u)}));
    ctx.gpr[2] = 1u;
}
void func_088A155C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = ctx.gpr[4];
    const u32 limit = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 target = word(rt, owner + 0x54u);
    if (target == 0u || !(static_cast<s32>(limit) < static_cast<s32>(word(rt, owner + 0x14u)))) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x089591A0u, {target, limit, out, out + 4u, out + 8u, out + 0xCu, out + 0x10u, out + 0x14u});
}
void func_088A5748(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x4C0u);
    ctx.gpr[2] = object;
    if (object != 0u) {
        call(rt, ctx, 0x0892FBE0u, {object});
        const u32 current = word(rt, self + 0x4C0u);
        ctx.gpr[2] = current;
        if (current != 0u) call_indirect(rt, ctx, word(rt, word(rt, current) + 4u), {current});
        put(rt, self + 0x4C0u, 0u);
    }
}
void func_088E732C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 found = 0u;
    ctx.gpr[2] = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 group = word(rt, self + 8u);
        if (group != 0u) found = call(rt, ctx, 0x088DF13Cu, {group, word(rt, self + 4u)});
    }
    if (word(rt, self + 8u) != 0u) tail_call(ctx, 0x088D09A8u, {found, argument});
}
void func_088F5C8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 group = word(rt, self + 8u);
    if (group != 0u) {
        call(rt, ctx, 0x088F5C54u, {self, self + 8u, group});
        call(rt, ctx, 0x088F5BB8u, {self, self + 4u, group});
    }
    ctx.gpr[2] = group;
}
void first_of_two(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first_function, u32 second_function) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    u32 result = 0u;
    if (const u32 first = word(rt, self + 4u); first != 0u) result = call(rt, ctx, first_function, {first});
    else if (const u32 second = word(rt, self); second != 0u) result = call(rt, ctx, second_function, {second});
    ctx.gpr[2] = result;
}
void func_088FABD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { first_of_two(rt, ctx, 0x08903208u, 0x08905500u); }
void func_088FAC2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { first_of_two(rt, ctx, 0x089030ECu, 0x08904970u); }
void func_088FC080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x34u), {self});
    u32 result = 0u;
    if (object != 0u && word(rt, word(rt, object + 4u) + 0x2Cu) == 0u)
        result = call(rt, ctx, 0x08906398u, {object + 0x34u}) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
}
void func_08900D94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 record = word(rt, source + 0x88u) + word(rt, ctx.gpr[6]) * 20u;
    const u32 packed = word(rt, record + 0x10u);
    const u32 begin = word(rt, source + 0xA8u) + ((packed & 0xFFFFFFu) << 1);
    put(rt, out, word(rt, source + 0xA0u));
    put(rt, out + 8u, begin + ((packed >> 24) << 1));
    put(rt, out + 4u, begin);
    ctx.gpr[2] = out;
}
void func_0890610C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    if (self == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AF9010u, {self, 0u});
    }
    const u32 list = word(rt, self + 0x68u);
    tail_call(ctx, 0x08AF93DCu, {word(rt, list), list, 0x08C8A554u, 2u});
}
void func_08908F00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08BD5AF4u, {target, self + 0x1Cu});
        call(rt, ctx, 0x08BD5B6Cu, {target, self + 0x20u, half_at(rt, self + 2u)});
    }
    tail_call(ctx, 0x08BD5C04u, {target, self + 0x24u, half_at(rt, self + 4u)});
}
void func_0892991C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x20u, 0u);
        put(rt, self + 0x24u, 0u);
        put(rt, self + 0x28u, 0u);
        call(rt, ctx, 0x089298C0u, {self + 0x2Cu});
        put(rt, self + 0x34u, 0u);
        put(rt, self + 0x38u, 0u);
        call(rt, ctx, 0x0892B440u, {self});
    }
    tail_call(ctx, 0x089298A8u, {self + 0x2Cu});
}
// func_0892991C with other constants:
void func_089298C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x20u, 0u);
        put(rt, self + 0x24u, 0u);
        put(rt, self + 0x28u, 0u);
        call(rt, ctx, 0x089298C0u, {self + 0x2Cu});
        put(rt, self + 0x34u, 0u);
        put(rt, self + 0x38u, 0u);
        call(rt, ctx, 0x0892B440u, {self});
    }
    tail_call(ctx, 0x089298A8u, {self + 0x2Cu});
}
void func_0892A14C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = word(rt, ctx.gpr[4] + 4u);
    const u32 key = ctx.gpr[5];
    u32 found = 0u;
    for (u32 entry = word(rt, ctx.gpr[4]); entry != end; entry += 0x1Cu)
        if (word(rt, entry) == key) {
            found = entry;
            break;
        }
    ctx.gpr[2] = found;
}
// func_0892A14C with other constants:
void func_0892A0A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = word(rt, ctx.gpr[4] + 4u);
    const u32 key = ctx.gpr[5];
    u32 found = 0u;
    for (u32 entry = word(rt, ctx.gpr[4]); entry != end; entry += 0x1Cu)
        if (word(rt, entry) == key) {
            found = entry;
            break;
        }
    ctx.gpr[2] = found;
}
void func_0892A1A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = word(rt, ctx.gpr[4] + 4u);
    const u32 key = ctx.gpr[5];
    u32 found = 0u;
    for (u32 entry = word(rt, ctx.gpr[4]); entry != end; entry += 0x10u)
        if (half_at(rt, entry) == key) {
            found = entry;
            break;
        }
    ctx.gpr[2] = found;
}
// func_0892A1A0 with other constants:
void func_0892A0F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = word(rt, ctx.gpr[4] + 4u);
    const u32 key = ctx.gpr[5];
    u32 found = 0u;
    for (u32 entry = word(rt, ctx.gpr[4]); entry != end; entry += 0x10u)
        if (half_at(rt, entry) == key) {
            found = entry;
            break;
        }
    ctx.gpr[2] = found;
}
void func_0892A9E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 flags = ctx.gpr[6];
    const u32 handle = call(rt, ctx, 0x0892A958u, {ctx.gpr[5]});
    if (handle != 0u) {
        set_half(rt, self + 8u, handle);
        const u32 value = ((byte_at(rt, self) | 2u) & ~0x60u) | flags;
        set_byte(rt, self, value);
        ctx.gpr[2] = value;
    }
}
void func_0892AA78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 force = ctx.gpr[6] & 0xFFu;
    const u32 handle = call(rt, ctx, 0x0892A958u, {ctx.gpr[5]});
    if (force != 0u || handle != 0u) {
        set_half(rt, self + 0x10u, handle);
        const u32 value = byte_at(rt, self + 0x14u) | 1u;
        set_byte(rt, self + 0x14u, value);
        ctx.gpr[2] = value;
    }
}
void func_08965AC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x20u);
        put(rt, self, 0x08CC6970u);
        ctx.gpr[2] = 0x08CC6970u;
        if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
        call(rt, ctx, 0x089BA380u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x24u, 4u});
}
void func_08965B24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    const u32 text = frame.at(0x0u);
    call(rt, ctx, 0x08A69B3Cu, {text, 0x08CA24B0u});
    call(rt, ctx, 0x08A7BFD0u, {argument, self + 0x24u, text});
    call(rt, ctx, 0x08A69D68u, {text});
}
void func_0899CAF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBCAB0u);
        call(rt, ctx, 0x08A5B9ECu, {self + 0x28u});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x24u});
        const u32 member = word(rt, self + 0x20u);
        ctx.gpr[2] = member;
        if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
    }
    tail_call(ctx, 0x089BA380u, {self});
}
void func_089B1820(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0x0u);
    if (ctx.gpr[6] == 0u) {
        call(rt, ctx, 0x089AB370u, {slot});
        const u32 object = word(rt, slot);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA50C4u});
        call(rt, ctx, 0x089B17ACu, {object});
        call(rt, ctx, 0x08A5B9ECu, {slot});
    }
}
void func_089B4A84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x089E20D0u, {self});
    put(rt, self, 0x08CCB198u);
    put(rt, self + 0x38u, 0x08CCB3D4u);
    call(rt, ctx, 0x08A39198u, {self + 0x22Cu, 0x08CF6ED8u});
    put(rt, self + 0x234u, 0u);
    set_byte(rt, self + 0x230u, 0u);
}
// func_089B4A84 with other constants:
void func_089B4A30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x089E20D0u, {self});
    put(rt, self, 0x08CCB198u);
    put(rt, self + 0x38u, 0x08CCB3D4u);
    call(rt, ctx, 0x08A39198u, {self + 0x22Cu, 0x08CF6ED8u});
    put(rt, self + 0x234u, 0u);
    set_byte(rt, self + 0x230u, 0u);
}
void func_089B51D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    for (u32 object = word(rt, self + 0x84u); object != 0u; object = word(rt, object + 0x54u))
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1A0u), {object});
    ctx.gpr[2] = word(rt, self + 0x94u);
    put(rt, self + 0x9Cu, ctx.gpr[2]);
}
void func_089B9990(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCA7C8u);
        put(rt, self + 0x38u, 0x08CCA978u);
        call(rt, ctx, 0x089B8884u, {self + 0x64u});
        call(rt, ctx, 0x089BBAC8u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x80u, 4u});
}
void finish_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 out, u32 slot) {
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void replace_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 replacement = ctx.gpr[5];
    if (replacement != 0u) call(rt, ctx, 0x08A5BA08u, {replacement});
    const u32 previous = word(rt, self + offset);
    ctx.gpr[2] = previous;
    if (previous != 0u) call(rt, ctx, 0x08A5B930u, {previous});
    put(rt, self + offset, replacement);
}
void func_089BA708(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_reference(rt, ctx, 0x3Cu); }
void func_089D5B7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_reference(rt, ctx, 0x24u); }
// 0x089BF818: two guest calls on the object at a0: 0x08B344E0 on its +0x2B0 part, then 0x08A19BA0 on its +0x22C part with a1 = 1
// and a2 = the caller's a1; then a tail jump to 0x08B3457C on the +0x2B0 part.
void func_089BF818(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x2B0u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0x22Cu; G[6] = G[17]; G[5] = 1u; call_here(rt, ctx, 0x08A19BA0u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
void func_089CE964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    if (call(rt, ctx, 0x089CE03Cu, {self, key}) != 0u) set_half(rt, call(rt, ctx, 0x089CE1F4u, {self, key}) + 0x20u, value);
}
u32 record_bit(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, bool half, u32 shift, u32 mask) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    u32 result = 0u;
    if (call(rt, ctx, 0x089CE03Cu, {self, key}) != 0u) {
        const u32 record = call(rt, ctx, 0x089CEFE8u, {self, key});
        result = ((half ? half_at(rt, record + offset) : word(rt, record + offset)) >> shift) & mask;
    }
    ctx.gpr[2] = result;
    return result;
}
void func_089CF030(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { record_bit(rt, ctx, 0x20u, false, 20u, 1u); }
void func_089CF0E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { record_bit(rt, ctx, 0x20u, false, 19u, 1u); }
void func_089CF874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { record_bit(rt, ctx, 0x20u, false, 18u, 1u); }
void func_089CF924(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { record_bit(rt, ctx, 0x20u, false, 17u, 1u); }
void func_089CFBAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { record_bit(rt, ctx, 0x22u, true, 0u, 1u); }
void func_089FFDE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC73A8u);
        put(rt, self + 0x38u, 0x08CC7588u);
        call(rt, ctx, 0x089B8884u, {self + 0x78u});
        call(rt, ctx, 0x08A101F8u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x9Cu, 4u});
}
void copy_then_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 target = self + offset;
        if (target != source) {
            call(rt, ctx, 0x089641C4u, {target, source});
            put(rt, target + 0x10u, word(rt, source + 0x10u));
        }
    }
    tail_call(ctx, tail, {self});
}
void func_08A07660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_then_tail(rt, ctx, 0x180u, 0x08A0761Cu); }
void func_08A0888C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_then_tail(rt, ctx, 0x130u, 0x08A075E4u); }
void func_08A088E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_then_tail(rt, ctx, 0x160u, 0x08A0761Cu); }
void func_08A1A914(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AD023Cu, {self});
        put(rt, self, 0x08CD0698u);
        put(rt, self + 0x64u, 0u);
        call(rt, ctx, 0x08B28DCCu, {self + 0x68u});
        put(rt, self + 0x90u, 0u);
        call(rt, ctx, 0x08ABFF0Cu, {self + 0x44u, 1u});
    }
    tail_call(ctx, 0x08ABFF0Cu, {self + 0x30u, 1u});
}
void func_08A2159C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 first = word(rt, self + 0x18u);
    ctx.gpr[2] = first;
    if (first != 0u) {
        call(rt, ctx, 0x08ABBEF8u, {first, 0u});
        put(rt, self + 0x18u, 0u);
    }
    const u32 second = word(rt, self + 0x14u);
    ctx.gpr[2] = second;
    if (second != 0u) {
        call(rt, ctx, 0x08ABC584u, {second, 0u});
        put(rt, self + 0x14u, 0u);
    }
}
void func_08A25A48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    const u32 mode = call(rt, ctx, 0x08B49688u, {word(rt, 0x08D69524u)});
    call(rt, ctx, 0x08A85B1Cu, {slot, (mode ^ 1u) == 0u ? 1u : 0u});
    finish_holder(rt, ctx, out, slot);
}
void func_08A2AD60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    const u32 value = call(rt, ctx, 0x08B327ACu, {0x08D69170u, 0u});
    call(rt, ctx, 0x08A97A6Cu, {slot, value});
    finish_holder(rt, ctx, out, slot);
}
void func_08A2F494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    const GuestResult pair = call_guest(rt, ctx, 0x08B0A744u, {word(rt, 0x08CF6648u)}, {});
    ctx.gpr[2] = pair.v0;
    call(rt, ctx, 0x08A83160u, {slot, ctx.gpr[5], pair.v0, pair.v1});
    finish_holder(rt, ctx, out, slot);
}
void func_08A32A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CB8AC8u);
    call(rt, ctx, 0x08A431F8u, {self + 0x14u});
    call(rt, ctx, 0x08A32A14u, {self + 0x18u, self + 0x14u});
    put(rt, self + 0x42Cu, 0u);
}
void func_08A44598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A4455Cu);
    set_byte(rt, self + 0x1Cu, ctx.gpr[7] & 0xFFu);
    put(rt, self + 0x14u, ctx.gpr[5]);
    put(rt, self + 0x18u, ctx.gpr[6]);
}
void func_08A44C28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 handle = word(rt, source + 0x14u);
    if (handle == 0u) put(rt, out, 0x08D74FDCu);
    else call(rt, ctx, 0x08C00AD4u, {out, handle, word(rt, source + 0x18u), frame.at(0x0u)});
    ctx.gpr[2] = out;
}
void make_node(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 initialise) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, initialise, {node, 0u});
    put(rt, slot, node);
    call(rt, ctx, 0x08A76AB4u, {out, slot});
}
void func_08A5FBF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_node(rt, ctx, 0x08A5F3F8u); }
void func_08A734B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_node(rt, ctx, 0x08A72D38u); }
void func_08A85C88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_node(rt, ctx, 0x08A854CCu); }
void func_08A9622C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_node(rt, ctx, 0x08A95AACu); }
void func_08A97BDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_node(rt, ctx, 0x08A973BCu); }
void func_08AB0398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_node(rt, ctx, 0x08AAFBF8u); }
void func_08AB1B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { make_node(rt, ctx, 0x08AB137Cu); }
// `this->counter` (word, signed half or signed byte at +0x14) stepped by `delta`, then `target(out, old or new value)`
// into a holder that is moved to `out` (a1).
void counter_step(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, unsigned width, u32 delta, bool pass_new) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 old = width == 4u ? word(rt, self + 0x14u)
                  : width == 2u ? static_cast<u32>(signed_half_at(rt, self + 0x14u))
                                : static_cast<u32>(static_cast<std::int8_t>(byte_at(rt, self + 0x14u)));
    const u32 stepped = old + delta;
    if (width == 4u) put(rt, self + 0x14u, stepped);
    else if (width == 2u) set_half(rt, self + 0x14u, stepped);
    else set_byte(rt, self + 0x14u, stepped);
    call(rt, ctx, target, {slot, pass_new ? stepped : old});
    finish_holder(rt, ctx, out, slot);
}
void func_08A604CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { counter_step(rt, ctx, 0x08A5FA8Cu, 4u, 1u, true); }
void func_08A60520(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { counter_step(rt, ctx, 0x08A5FA8Cu, 4u, 0xFFFFFFFFu, true); }
void func_08A60574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { counter_step(rt, ctx, 0x08A5FA8Cu, 4u, 1u, false); }
void func_08A605C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { counter_step(rt, ctx, 0x08A5FA8Cu, 4u, 0xFFFFFFFFu, false); }
void func_08A73DDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { counter_step(rt, ctx, 0x08A85B1Cu, 2u, 1u, false); }
void func_08A73E30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { counter_step(rt, ctx, 0x08A85B1Cu, 2u, 0xFFFFFFFFu, false); }
void func_08A8654C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { counter_step(rt, ctx, 0x08A85B1Cu, 4u, 0xFFFFFFFFu, true); }
void func_08A96BA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { counter_step(rt, ctx, 0x08A85B1Cu, 1u, 0xFFFFFFFFu, false); }
void func_08A73298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, ctx.gpr[5]);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0BA8u});
    set_half(rt, self + 0x14u, call_indirect(rt, ctx, word(rt, word(rt, object) + 0x38u), {object}));
}
void toggled_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x30u), {self});
    call(rt, ctx, 0x08A97A6Cu, {slot, (value ^ 1u) & 0xFFu});
    finish_holder(rt, ctx, out, slot);
}
void func_08A88758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { toggled_virtual(rt, ctx); }
void func_08A8BA3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { toggled_virtual(rt, ctx); }
void func_08A8BA90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A8B098u, {slot, out, word(rt, self + 0x18u), word(rt, self + 0x1Cu) ^ 0x80000000u});
    finish_holder(rt, ctx, out, slot);
}
void func_08A99198(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0x0u);
    if (ctx.gpr[6] == 0u) {
        call(rt, ctx, 0x08A98674u, {slot});
        const u32 object = word(rt, slot);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB23CCu});
        call(rt, ctx, 0x08A990D4u, {object});
        call(rt, ctx, 0x08A5B9ECu, {slot});
    }
}
// 0x08835168: calls 0x08A0F560 with a0 = the target and a1 = the source; when the source is set, copies its float at +0x84 and its
// bytes at +0x80 and +0x81 into the target and clears the target's word at +0x78.
void func_08835168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 target = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    ctx.gpr[16] = source;
    ctx.gpr[17] = target;
    call_here(rt, ctx, 0x08A0F560u);
    if (source == 0u) return;
    ctx.fpr[0] = float_at(rt, source + 0x84u);
    ctx.gpr[2] = byte_at(rt, source + 0x80u);
    ctx.gpr[3] = byte_at(rt, source + 0x81u);
    put_float(rt, target + 0x84u, ctx.fpr[0]);
    set_byte(rt, target + 0x80u, ctx.gpr[2]);
    set_byte(rt, target + 0x81u, ctx.gpr[3]);
    put(rt, target + 0x78u, 0u);
}
// 0x088438D0: 0x088435A8 writes an object pointer to sp+0; that object (or 0x08C9C7CC when it is null, through 0x08A5BB7C) goes
// through 0x08843404 and then 0x088D43A8 (on the result); the frame goes to 0x08A5B9EC.
void func_088438D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[4] = G[2]; call_here(rt, ctx, 0x088D43A8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x08843924: as 0x088438D0, with 0x088D43E4 in place of 0x088D43A8.
void func_08843924(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[4] = G[2]; call_here(rt, ctx, 0x088D43E4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x08854B20: as 0x088438D0 with 0x088547C4 first, 0x08C9E188 as the fallback, 0x08854678 and then 0x088A627C on the result.
void func_08854B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A627Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x088A86BC: the vector of the source at a0 (its float at +0x10, and the words +4 and +8 as the next two arguments) goes through
// 0x08B4FC34 into a frame; the four words of that result are stored at the target a1 (+4, +0, +0xC, +8, in that order).
void func_088A86BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 source = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    ctx.gpr[16] = target;
    ctx.fpr[12] = float_at(rt, source + 0x10u);
    ctx.gpr[5] = word(rt, source + 4u);
    ctx.gpr[6] = word(rt, source + 8u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B4FC34u);
    ctx.fpr[2] = float_at(rt, frame.at(4u));
    ctx.fpr[3] = float_at(rt, frame.at(8u));
    ctx.fpr[1] = float_at(rt, frame.at(0xCu));
    ctx.fpr[0] = float_at(rt, frame.at(0u));
    put_float(rt, target + 4u, ctx.fpr[2]);
    put_float(rt, target, ctx.fpr[0]);
    put_float(rt, target + 0xCu, ctx.fpr[1]);
    put_float(rt, target + 8u, ctx.fpr[3]);
}
// 0x088BB3F8: a leaf. The state word at a1 gives (+0x1404 + +0x1408) / +0x13CC into the object's +0x44; when its byte at +0x140F is 7 the
// +0x141C float times 0.8 over +0x13CC goes to +0x48, otherwise +0x48 gets 0.
void func_088BB3F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 state = word(rt, ctx.gpr[5]);
    ctx.gpr[5] = state;
    ctx.fpr[1] = float_at(rt, state + 0x1408u);
    ctx.fpr[0] = float_at(rt, state + 0x1404u);
    ctx.fpr[2] = float_at(rt, state + 0x13CCu);
    ctx.gpr[2] = 7u;
    ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1];
    ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[2];
    put_float(rt, ctx.gpr[4] + 0x44u, ctx.fpr[0]);
    ctx.gpr[3] = byte_at(rt, state + 0x140Fu);
    ctx.fpr[1] = 0.0f;
    if (ctx.gpr[3] == ctx.gpr[2]) {
        ctx.fpr[0] = float_at(rt, state + 0x141Cu);
        ctx.fpr[1] = std::bit_cast<float>(0x3F4CCCCDu);
        ctx.fpr[2] = float_at(rt, state + 0x13CCu);
        ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]);
        ctx.fpr[1] = ctx.fpr[0] / ctx.fpr[2];
    }
    put_float(rt, ctx.gpr[4] + 0x48u, ctx.fpr[1]);
}
// 0x088D0A60: calls 0x088FB100 with a0 = a1 and a1 = 0, the object's two floats as f12 and f13. The byte at +0x3C of the object is 0 when
// the result is >= 0, else 1; v0 = 1 on exit.
void func_088D0A60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[16] = object;
    ctx.fpr[12] = float_at(rt, object);
    ctx.fpr[13] = float_at(rt, object + 4u);
    ctx.gpr[4] = ctx.gpr[5];
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x088FB100u);
    ctx.fpr[1] = 0.0f;
    ctx.gpr[2] = 1u;
    set_byte(rt, object + 0x3Cu, ctx.fpr[1] <= ctx.fpr[0] ? 0u : ctx.gpr[2]);
}
// 0x088F10BC: for a1 in 1..100 and a0 != 0, p = a0 * a1 (low 32 bits); q = p * 0x51EB851F >> 36 (a division by 50);
// the result is 500 * q, or 500 when that is 0. Otherwise 0. v0 and v1 both carry the result.
void func_088F10BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const u32 count = ctx.gpr[5];
    u32 result = 0u;
    if (count - 1u < 100u && ctx.gpr[4] != 0u) {
        const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(ctx.gpr[4])) * static_cast<std::int32_t>(count);
        ctx.lo = static_cast<std::uint32_t>(product);
        ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(product) >> 32);
        const std::uint64_t wide = static_cast<std::uint64_t>(ctx.lo) * 0x51EB851Fu;
        ctx.lo = static_cast<std::uint32_t>(wide);
        ctx.hi = static_cast<std::uint32_t>(wide >> 32);
        const u32 quotient = ctx.hi >> 4;
        result = quotient * 500u;
        if (result == 0u) result = 500u;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
void func_088F73EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = load8(G[4] + 0x100u); G[2] = 0x08CDD79Cu; G[3] = (G[3] << 3) + G[2]; G[25] = word(rt, G[3]); G[3] = word(rt, G[3] + 4u); if (G[25] == 0u) { G[2] = word(rt, G[4] + 0x100u); G[2] &= ~0x100u; put(rt, G[4] + 0x100u, G[2]); return; } G[7] = sra(G[3], 1u); G[3] &= 1u; G[4] += G[7]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[25]; G[25] = word(rt, G[2]); } jump(ctx, G[25]); }
// 0x088F7878: wraps the angle f12 - f13 into [-180, 180) by 360 (f0 and f12 both carry it on exit).
void func_088F7878(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    float angle = ctx.fpr[12] - ctx.fpr[13];
    if (180.0f < angle) angle -= 360.0f;
    if (angle < -180.0f) angle += 360.0f;
    ctx.fpr[12] = angle;
    ctx.fpr[0] = angle;
}
// 0x08925A90: initialises the object at a0: the vtable 0x08CC6078 at +0, 0.1f at +0x20, and zero at +0x2C, +4, +8, +0xC, +0x10,
// +0x14, +0x18, +0x30, +0x34, +0x38, +0x1C, +0x24 and +0x28 (in that order); v0 = the vtable.
void func_08925A90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr u32 zeroed[] = {0x2Cu, 0x8u, 0x4u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u, 0x38u, 0x1Cu, 0x24u, 0x28u};
    const u32 object = ctx.gpr[4];
    ctx.gpr[2] = 0x08CC6078u;
    ctx.fpr[0] = std::bit_cast<float>(0x3DCCCCCDu);
    put(rt, object, ctx.gpr[2]);
    put_float(rt, object + 0x20u, ctx.fpr[0]);
    for (const u32 offset : zeroed) put(rt, object + offset, 0u);
}
// 0x08925AF4: the same as 0x08925A90 (the object at a0 reset to the vtable 0x08CC6078, 0.1f at +0x20 and zeroes).
void func_08925AF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr u32 zeroed[] = {0x2Cu, 0x8u, 0x4u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u, 0x38u, 0x1Cu, 0x24u, 0x28u};
    const u32 object = ctx.gpr[4];
    ctx.gpr[2] = 0x08CC6078u;
    ctx.fpr[0] = std::bit_cast<float>(0x3DCCCCCDu);
    put(rt, object, ctx.gpr[2]);
    put_float(rt, object + 0x20u, ctx.fpr[0]);
    for (const u32 offset : zeroed) put(rt, object + offset, 0u);
}
// 0x0894BFA0: when the flag byte at 0x08CDE690 is 0, f0 = the float at +0xD0 times f12. Otherwise the table entry (a0 + 4 * the halfword at
// a0) gives a rational term over the float at +0xD0. v0 = that entry (or the flag's high half on the first path); v1 = the flag.
void func_0894BFA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = high_half(0x08CDE690u);
    ctx.gpr[3] = byte_at(rt, 0x08CDE690u);
    if (ctx.gpr[3] == 0u) {
        ctx.fpr[0] = float_at(rt, ctx.gpr[4] + 0xD0u);
        ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[12]);
        return;
    }
    const u32 entry = (static_cast<u32>(signed_half_at(rt, ctx.gpr[4])) << 2) + ctx.gpr[4];
    ctx.gpr[2] = entry;
    ctx.fpr[0] = std::bit_cast<float>(0x3DE38E3Au);
    ctx.fpr[2] = psp_mul(ctx.fpr[12], ctx.fpr[12]);
    ctx.fpr[1] = float_at(rt, entry + 8u);
    ctx.fpr[3] = float_at(rt, ctx.gpr[4] + 0xD0u);
    ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[1]);
    ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]);
    ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[0];
    ctx.fpr[3] = psp_mul(ctx.fpr[3], ctx.fpr[2]);
    ctx.fpr[0] = ctx.fpr[3] / ctx.fpr[1];
}
// 0x08965D34: d = f12 - the float at a0. When d <= -1 or d >= 1 the float at a0 moves to its value + d * f13 (v0 = 0); otherwise it is
// set to f12 and v0 = 1.
void func_08965D34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.fpr[3] = float_at(rt, ctx.gpr[4]);
    ctx.fpr[1] = ctx.fpr[12] - ctx.fpr[3];
    ctx.fpr[2] = psp_mul(ctx.fpr[1], ctx.fpr[13]);
    ctx.gpr[2] = 0u;
    const float delta = ctx.fpr[1];
    if (delta <= -1.0f || 1.0f <= delta) {
        ctx.fpr[0] = ctx.fpr[3] + ctx.fpr[2];
        put_float(rt, ctx.gpr[4], ctx.fpr[0]);
        return;
    }
    ctx.fpr[0] = 1.0f;
    ctx.gpr[2] = 1u;
    put_float(rt, ctx.gpr[4], ctx.fpr[12]);
}
// 0x089897D0: 0x089896CC writes an object pointer to sp+0; that object (or 0x08CA39F0 through 0x08A5BB7C when it is null) gets
// 0x089833D0 on its +0xF0 part with a1 = a2 = 0, and the frame goes to 0x08A5B9EC.
void func_089897D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[4] = 0x08CA39F0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x089833D0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x089B7178: sets the vtable word 0x08CCAC10 at a0 and 0x08CCAE6C at +0x38, calls 0x08A5B9EC on the parts at +0x134, +0x130 and
// +0x12C, then tail-jumps to 0x089A29E4 on a0.
void func_089B7178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCAC10u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CCAE6Cu; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x134u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x130u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x12Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x089A29E4u); }
// 0x089BFDA0: sets the vtable word 0x08CCA568 at a0 and 0x08CCA7A8 at +0x38, calls 0x08B28DC4 on +0x2B0, 0x08A5B9EC on +0x264 and
// 0x08A19DD4 on +0x22C, then tail-jumps to 0x089E2430 on a0.
void func_089BFDA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCA568u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CCA7A8u; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x2B0u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[16] + 0x264u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x22Cu; call_here(rt, ctx, 0x08A19DD4u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x089E2430u); }
void func_089C1EAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = float_at(rt, G[5]); ctx.fpr[2] = float_at(rt, G[4]); ctx.fpr[1] = ctx.fpr[0] - ctx.fpr[2]; const bool same = ctx.fpr[2] == ctx.fpr[0]; ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[12]); if (same) return; ctx.fpr[0] = ctx.fpr[2] + ctx.fpr[0]; G[1] = 0x3C23D70Au; ctx.fpr[1] = std::bit_cast<float>(G[1]); put_float(rt, G[4], ctx.fpr[0]); ctx.fpr[2] = float_at(rt, G[5]); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[2]; ctx.fpr[0] = std::bit_cast<float>(bits_of(ctx.fpr[0]) & 0x7FFFFFFFu); if (ctx.fpr[0] < ctx.fpr[1]) put_float(rt, G[4], ctx.fpr[2]); }
// 0x08A2B650: 0x08B319FC (on 0x08D69170) gives v0 ^ 1; 0x08A97A6C gets that as a1 (1 when the result is 0) on the frame; when a0
// is not the frame it gets the frame's word through 0x08A5BAD8; the frame goes to 0x08A5B9EC.
void func_08A2B650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B319FCu); G[2] ^= 1u; G[4] = frame.at(0u); G[5] = G[2] == 0u ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x08A331D4: the byte at a0 +0x16 minus one, reduced mod 12 (0 when that is negative), indexes the word table at 0x08CDECFC; v1 is the
// entry's address and v0 its word.
void func_08A331D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 slot = static_cast<s32>(byte_at(rt, ctx.gpr[4] + 0x16u)) - 1;
    ctx.gpr[4] = static_cast<u32>(slot);
    const u32 index = slot >= 0 ? static_cast<u32>(slot) % 12u : 0u;
    ctx.gpr[3] = 0x08CDECFCu + (index << 2);
    ctx.gpr[2] = word(rt, ctx.gpr[3]);
}
// Calls 0x08A35114, then the sub-object at +0x1C of a0 (0x08A5BB7C asserts 0x08CACEC8 when it is null); tail-calls
// 0x08A3A73C(sub, a1, 0).
void func_08A35160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x08A35114u); G[4] = 0x08CACEC8u; G[16] = word(rt, G[16] + 0x1Cu); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[17]; G[6] = 0u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A3A73Cu); }
// Tests f12 against 0: when 0 < f12, tail-calls 0x08A3A480 with a0 unchanged. Otherwise releases the object at +0x18
// of a0 (its slot cleared first, 0x08ABCC1C) and clears the byte at +0x2C.
void func_08A3A4CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.fpr[0] = 0.0f;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = ctx.gpr[4];
        if (ctx.fpr[0] < ctx.fpr[12]) {
            tail = true;
        } else {
            ctx.gpr[2] = word(rt, owner + 0x18u);
            ctx.gpr[4] = ctx.gpr[2];
            if (ctx.gpr[2] != 0u) {
                put(rt, owner + 0x18u, 0u);
                call_here(rt, ctx, 0x08ABCC1Cu);
            }
            set_byte(rt, owner + 0x2Cu, 0u);
        }
    }
    if (tail) jump(ctx, 0x08A3A480u);
}
// Sets the vtable of a0 to 0x08CBB9A0, runs 0x08A3A6FC(a0), releases the sub-objects at +0x34 and +0x30 (0x08A5B9EC)
// and runs 0x08A780B0(a0); tail-calls 0x08A5BC54(a0, 0x38, 4).
void func_08A3AEE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBB9A0u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A3A6FCu); G[4] = G[16] + 0x34u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x38u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
// Calls the virtual at +0x11C of a0's vtable on a0, then 0x08B855E0(a0 + 0x1C, a1); sets +0x18 to 1 and +0x14 to 0; v0 = 1.
void func_08A6AD7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x11Cu); G[16] = G[4]; call_here(rt, ctx, G[2]); G[5] = G[17]; G[4] = G[16] + 0x1Cu; call_here(rt, ctx, 0x08B855E0u); G[3] = 1u; put(rt, G[16] + 0x18u, G[3]); G[2] = 1u; put(rt, G[16] + 0x14u, 0u); } G[16] = s0; G[17] = s1; }
// Runs 0x08A70338 on a local slot, then the virtual at +0x10C of the object the slot holds (0x08A5BB7C asserts 0x08CB0928 when it is null), then 0x08A5B9EC on the slot.
void func_08A704C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A70338u); G[4] = 0x08CB0928u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x10Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Runs 0x08A71E70 on a local slot, then the virtual at +0x120 of the object the slot holds (0x08A5BB7C asserts 0x08CB0A94 when it is null), then 0x08A5B9EC on the slot.
void func_08A71F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A71E70u); G[4] = 0x08CB0A94u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x120u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Calls 0x08A98CDC(a1, *a2, 0, (a1[+0x18] - a1[+0x14]) >> 2) and then 0x08A85B1C(a0, its result); v0 = a0.
void func_08A9A048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 range = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, range + 0x14u);
        const u32 last = word(rt, range + 0x18u);
        ctx.gpr[4] = range;
        ctx.gpr[5] = word(rt, ctx.gpr[6]);
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = sra(last - first, 2u);
        call_here(rt, ctx, 0x08A98CDCu);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[2] = owner;
    }
}
// Calls the virtual at +0x48 of the object at *a1 (0x08A5BB7C asserts 0x08CB3A78 when it is null) and stores its 16-bit result at +0x14 of a0.
void func_08AB0178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); store16(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
// Calls the virtual at +0x44 of the object at *a1 (0x08A5BB7C asserts 0x08CB3AF0 when it is null) and stores its byte result at +0x14 of a0.
void func_08AB18FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); store8(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
// Increments the 16-bit count at +0x14 of a0, calls 0x08A85B1C(slot, old) on a local slot, then releases the slot:
void func_08AB0CBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 slot = frame.at(0u);
        const u32 old = half_at(rt, self + 0x14u);
        set_half(rt, self + 0x14u, old + 1u);
        ctx.gpr[4] = slot;
        ctx.gpr[5] = old;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = target;
        if (target != slot) {
            ctx.gpr[5] = word(rt, slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Decrements the 16-bit count at +0x14 of a0, calls 0x08A85B1C(slot, old) on a local slot, then releases the slot:
void func_08AB0D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 slot = frame.at(0u);
        const u32 old = half_at(rt, self + 0x14u);
        set_half(rt, self + 0x14u, old - 1u);
        ctx.gpr[4] = slot;
        ctx.gpr[5] = old;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = target;
        if (target != slot) {
            ctx.gpr[5] = word(rt, slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Increments the byte count at +0x14 of a0, calls 0x08A85B1C(slot, old) on a local slot, then releases the slot:
void func_08AB2468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 slot = frame.at(0u);
        const u32 old = byte_at(rt, self + 0x14u);
        set_byte(rt, self + 0x14u, old + 1u);
        ctx.gpr[4] = slot;
        ctx.gpr[5] = old;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = target;
        if (target != slot) {
            ctx.gpr[5] = word(rt, slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Decrements the byte count at +0x14 of a0, calls 0x08A85B1C(slot, old) on a local slot, then releases the slot:
void func_08AB24BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 slot = frame.at(0u);
        const u32 old = byte_at(rt, self + 0x14u);
        set_byte(rt, self + 0x14u, old - 1u);
        ctx.gpr[4] = slot;
        ctx.gpr[5] = old;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = target;
        if (target != slot) {
            ctx.gpr[5] = word(rt, slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Runs 0x08ABB2E4, then calls the virtual at +0xC of the object of every node of the list at 0x08D77190
// (node: +0 next, +4 object).
void func_08ABCD8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08ABB2E4u); G[2] = high_half(0x08D77190u); G[16] = word(rt, 0x08D77190u); while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); } } G[16] = s0; }
// Stores the byte a2 at [a1] and calls 0x08AC287C(a0, a1, a2); when that returns 0, calls 0x08AC2894(a0) and stores
// its byte at [a1]. Returns 1 when the second call ran, else 0.
void func_08AC2910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        set_byte(rt, out, ctx.gpr[6]);
        call_here(rt, ctx, 0x08AC287Cu);
        ctx.gpr[4] = owner;
        u32 done = 0u;
        if (ctx.gpr[2] == 0u) {
            call_here(rt, ctx, 0x08AC2894u);
            set_byte(rt, out, ctx.gpr[2]);
            done = 1u;
        }
        ctx.gpr[3] = done;
        ctx.gpr[2] = done;
    }
}
// Calls 0x08B344E0 on the lock at +0x18C; when the flag at +0x1B4 is set, calls 0x08AC2CDC(a0) and clears the flag at
// +0x1B5. Then tail-calls 0x08B3457C(lock).
void func_08AC37C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 lock = owner + 0x18Cu;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = lock;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = owner;
        ctx.gpr[2] = byte_at(rt, owner + 0x1B4u);
        if (ctx.gpr[2] != 0u) {
            call_here(rt, ctx, 0x08AC2CDCu);
            set_byte(rt, owner + 0x1B5u, 0u);
        }
        ctx.gpr[4] = lock;
    }
    jump(ctx, 0x08B3457Cu);
}
// Zeroes f12, runs 0x08AC4ED4(a0) and 0x08AC5014(a0), clears the words at +0 and +4, then runs 0x08C3CC54(+0x25C0),
// 0x08AC64FC(+0x460) and 0x08B28BE0(+0x30); tail-calls 0x08B28DC4(+8).
void func_08AC653C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.fpr[12] = 0.0f;
    const u32 owner = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08AC4ED4u);
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x08AC5014u);
        ctx.gpr[4] = owner + 0x25C0u;
        put(rt, owner, 0u);
        put(rt, owner + 4u, 0u);
        call_here(rt, ctx, 0x08C3CC54u);
        ctx.gpr[4] = owner + 0x460u;
        call_here(rt, ctx, 0x08AC64FCu);
        ctx.gpr[4] = owner + 0x30u;
        call_here(rt, ctx, 0x08B28BE0u);
        ctx.gpr[4] = owner + 8u;
    }
    jump(ctx, 0x08B28DC4u);
}
// Zeroes f12, runs 0x08AC76E8(a0) and 0x08AC77B0(a0), clears the words at +0x5BC and +0x5C0 and runs 0x08AC718C(+0x5BC),
// then 0x08C3CCD0(+0x578) and 0x08B0C808(+0x438); tail-calls 0x08B28BE0(+8).
void func_08AC7820(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[12] = 0.0f; const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08AC76E8u); G[4] = G[16]; call_here(rt, ctx, 0x08AC77B0u); G[4] = G[16] + 0x5BCu; put(rt, G[16], 0u); put(rt, G[16] + 4u, 0u); call_here(rt, ctx, 0x08AC718Cu); G[4] = G[16] + 0x578u; call_here(rt, ctx, 0x08C3CCD0u); G[4] = G[16] + 0x438u; call_here(rt, ctx, 0x08B0C808u); G[4] = G[16] + 8u; } G[16] = s0; jump(ctx, 0x08B28BE0u); }
void func_08AC9240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1FC48u, {0x08D00114u, self});
        if (self != 0u) {
            call(rt, ctx, 0x08AD380Cu, {self});
            tail = true;
        }
    }
    if (tail) tail_call(ctx, 0x08B64654u, {self});
}
// Only for a0 == 1 and a1 == 0xFFFF: calls 0x08B2EE10(0x08D003E8, 2, 0x500), then tail-calls 0x08ACA4A4(0x08D001B4).
// Otherwise returns with v0 = 1 (a0 != 1) or 0xFFFF (a1 != 0xFFFF).
void func_08ACA9B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = ctx.gpr[5];
        if (ctx.gpr[4] == ctx.gpr[2]) {
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[5] = 2u;
            ctx.gpr[6] = 0x500u;
            ctx.gpr[4] = 0x08D003E8u;
            if (ctx.gpr[3] == ctx.gpr[2]) {
                call_here(rt, ctx, 0x08B2EE10u);
                ctx.gpr[4] = 0x08D001B4u;
                tail = true;
            }
        }
    }
    if (tail) jump(ctx, 0x08ACA4A4u);
}
void func_08ACB168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08ABFD0Cu, {self, 0x08D77204u, 0x08D771D0u});
    put(rt, self, 0x08CD6970u);
    call(rt, ctx, 0x08B28D34u, {self + 0x60u});
    put(rt, self + 0x90u, 0u);
    set_byte(rt, self + 0x8Cu, 0u);
    set_byte(rt, self + 0x8Du, 0u);
}
// func_08ACB168 with other constants:
void func_08ACB360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08ABFD0Cu, {self, 0x08D77204u, 0x08D771D0u});
    put(rt, self, 0x08CD6970u);
    call(rt, ctx, 0x08B28D34u, {self + 0x60u});
    put(rt, self + 0x90u, 0u);
    set_byte(rt, self + 0x8Cu, 0u);
    set_byte(rt, self + 0x8Du, 0u);
}
void func_08ACC93C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); jump(ctx, 0x08ACC8F0u); }
void func_08AD23E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[13] = psp_mul(ctx.fpr[13], ctx.fpr[13]); G[1] = 0x40800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = psp_mul(ctx.fpr[12], ctx.fpr[12]); ctx.fpr[2] = 0.0f; ctx.fpr[13] = psp_mul(ctx.fpr[13], ctx.fpr[0]); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[13]; ctx.fpr[1] = std::sqrt(ctx.fpr[1]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[1]; ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[0]); if (ctx.fpr[12] < ctx.fpr[2]) ctx.fpr[12] = ctx.fpr[2]; ctx.fpr[1] = float_at(rt, G[4] + 0x25Cu); ctx.fpr[0] = float_at(rt, G[4] + 0x258u); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[0] = psp_mul(ctx.fpr[12], ctx.fpr[0]); }
void func_08AD3BA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[4];
    const u32 head = word(rt, 0x08D404CCu);
    if (head == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 found;
    {
        GuestFrame frame(ctx, 0x10u);
        found = call(rt, ctx, 0x08AD3970u, {head, key});
    }
    tail_call(ctx, 0x08AD393Cu, {head, found});
}
void func_08AD78C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = psp_mul(ctx.fpr[13], ctx.fpr[14]); put(rt, frame.at(0x14u), bits_of(f21)); ctx.fpr[21] = ctx.fpr[12]; ctx.fpr[12] = ctx.fpr[13] / ctx.fpr[14]; ctx.fpr[20] = std::sqrt(ctx.fpr[20]); G[16] = G[4]; call_here(rt, ctx, 0x08B847A8u); ctx.fpr[14] = ctx.fpr[0]; ctx.fpr[12] = ctx.fpr[21]; ctx.fpr[13] = ctx.fpr[20]; G[4] = G[16]; } G[16] = s0; ctx.fpr[21] = f21; ctx.fpr[20] = f20; jump(ctx, 0x08AD77F0u); }
// Walks the list from a0 (node: +4 next, +8 a signed value; a negative value ends the walk). When a1 is set, stores each
// node's value at a1 + 4 * i. v0 = the number of nodes.
void func_08AD8C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 buffer = ctx.gpr[5];
    ctx.gpr[3] = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[4] = 0u;
    if (!(static_cast<s32>(word(rt, ctx.gpr[3] + 8u)) < 0)) ctx.gpr[4] = ctx.gpr[3];
    u32 count = 0u;
    if (ctx.gpr[4] != 0u) {
        ctx.gpr[6] = buffer;
        do {
            ++count;
            if (buffer != 0u) put(rt, ctx.gpr[6], word(rt, ctx.gpr[4] + 8u));
            ctx.gpr[3] = word(rt, ctx.gpr[4] + 4u);
            ctx.gpr[6] += 4u;
            if (static_cast<s32>(word(rt, ctx.gpr[3] + 8u)) < 0) ctx.gpr[3] = 0u;
            ctx.gpr[4] = ctx.gpr[3];
        } while (ctx.gpr[3] != 0u);
    }
    ctx.gpr[7] = count;
    ctx.gpr[2] = count;
}
void func_08ADFD8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 arg = ctx.gpr[6];
    u32 cursor = ctx.gpr[4];
    u32 remaining = ctx.gpr[5];
    if (static_cast<s32>(remaining) > 0) {
        do {
            ctx.gpr[4] = word(rt, cursor);
            ctx.gpr[5] = arg;
            remaining -= 1u;
            call_here(rt, ctx, 0x08ADFCECu);
            cursor += 4u;
        } while (remaining != 0u);
    }
}
void func_08AE2EB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kObject = 0x08D40930u;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[2] = high_half(kObject);
    ctx.gpr[3] = word(rt, kObject);
    if (ctx.gpr[3] != 0u) {
        ctx.gpr[4] = word(rt, kObject + 0x24u);
        call_here(rt, ctx, 0x08AD85C8u);
        ctx.gpr[4] = word(rt, kObject + 0x3Cu);
        call_here(rt, ctx, 0x08AD85C8u);
        ctx.gpr[4] = kObject;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0x48u;
        call_here(rt, ctx, 0x08B36018u);
    }
}
void func_08AE3568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 head = word(rt, ctx.gpr[4] + 0x18u);
    ctx.gpr[3] = head;
    ctx.gpr[2] = static_cast<s32>(word(rt, head + 8u)) < 0 ? 1u : 0u;
    u32 node = ctx.gpr[2] == 0u ? head : 0u;
    while (node != 0u) {
        u32 next = word(rt, node + 4u);
        if (static_cast<s32>(word(rt, next + 8u)) < 0) next = 0u;
        ctx.gpr[4] = node;
        call_here(rt, ctx, 0x08AE34A8u);
        node = next;
    }
}
// Calls 0x08ADFCEC once per word from a0 on, with that word as a0 and a2 as a1, a1 times (nothing when a1 <= 0).
// Once the word at 0x08D40930 is set: calls 0x08AD85C8 on the words at +0x24 and +0x3C of that object, then 0x08B36018 on the
// object (a1 = 0, a2 = 0x48). When it is zero, nothing is called and v0 is the high half of the object's address.
// Walks the list whose head is the word at a0+0x18 (no walk when the head's +8 word is negative) and calls 0x08AE34A8 on each
// node. A node whose successor's +8 word is negative is the last one called. v0 is the head test, then the last call's result.
// 0x08AE3C84: an index setter — an index of 0x28 or more does nothing (v0 = 0); below 0x20 the pair goes to
// 0x08ADEA5C(index, value); in between the value is stored at +0x30 of the entry `index` words into the table reached
// through a0's +0x10 (twice), and v0 keeps that entry's address.
void func_08AE3C84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 index = ctx.gpr[5], value = ctx.gpr[6];
    if (index >= 0x28u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (static_cast<s32>(index) < 0x20) {
        call_set(rt, ctx, 0x08ADEA5Cu, {index, value});
        return;
    }
    const u32 entry = word(rt, word(rt, ctx.gpr[4] + 0x10u) + 0x10u) + (index << 2);
    put(rt, entry + 0x30u, value);
    ctx.gpr[2] = entry;
}
// Builds a 3-word block on the stack: kind (9 when a2 is 0, else 6), a1, and 0. A nonzero a3 calls 0x08AE4568 with the block as
// a1 and a2 = a1; otherwise 0x08AE85E8 is called with a0 = the sign-extended halfword at a0+0x1A and a1 = the block.
void func_08AE4634(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 kind = ctx.gpr[6] == 0u ? 9u : 6u;
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x40u}});
    put(rt, frame.at(0u), kind);
    put(rt, frame.at(4u), source);
    put(rt, frame.at(8u), 0u);
    if (ctx.gpr[7] != 0u) {
        ctx.gpr[5] = frame.at(0u);
        ctx.gpr[6] = source;
        call_here(rt, ctx, 0x08AE4568u);
    } else {
        ctx.gpr[4] = sext(half_at(rt, self + 0x1Au), 16u);
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08AE85E8u);
    }
}
// Halfword table lookup. For a1 in 0xD..0x24 it returns the signed halfword at a0 + 2*a1 (v1 = that address). Otherwise it
// tests bit a1 of the halfword at a0+2 (v1 = the bit): set gives the halfword at a0 + 2*a1, clear gives the word at 0x08CDFD84 + 4*a1.
void func_08AE69A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 entry = table + (index << 1);
    if (index - 0xDu < 0x18u) {
        ctx.gpr[3] = entry;
        ctx.gpr[2] = sext(half_at(rt, entry), 16u);
        return;
    }
    const u32 flags = sext(half_at(rt, table + 2u), 16u);
    const u32 bit = sra(flags, index & 31u) & 1u;
    ctx.gpr[3] = bit;
    if (bit != 0u) ctx.gpr[2] = sext(half_at(rt, entry), 16u);
    else ctx.gpr[2] = word(rt, 0x08CDFD84u + (index << 2));
}
void func_08AFBAFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD7738u);
        put(rt, self + 0x28u, 0x08CD777Cu);
        call(rt, ctx, 0x08AFACA4u, {self});
        put(rt, self + 0x28u, 0x08CBF428u);
        call(rt, ctx, 0x08AFB02Cu, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// 0x08B0162C: appends a1 to the queue at a0+0x38. When its word at +4 equals the one at +8 (and after the same check
// for a null +4, which stores 4) 0x08C47468(queue, +4 word, &a1, queue) grows it; otherwise the word at +4 is written
// and the pointer advanced by 4. v0 is the queue's word at +8 (the grow call's result on that path).
void func_08B0162C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 queue = ctx.gpr[4] + 0x38u;
    const u32 value = ctx.gpr[5];
    put(rt, frame.at(0x0u), value);
    const u32 begin = word(rt, queue + 0x4u), capacity = word(rt, queue + 0x8u);
    if (begin == capacity) {
        call_set(rt, ctx, 0x08C47468u, {queue, begin, frame.at(0x0u), queue});
        return;
    }
    if (begin == 0u) {
        put(rt, queue + 0x4u, 4u);
        ctx.gpr[2] = capacity;
        return;
    }
    put(rt, begin, value);
    put(rt, queue + 0x4u, word(rt, queue + 0x4u) + 4u);
    ctx.gpr[2] = capacity;
}
// Calls the handlers of the 16-entry table at a0+0x20 (8 bytes each: function at +0xC, argument at +0x10) that are set.
void func_08B084F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    u32 entry = ctx.gpr[4] + 0x20u;
    u32 index = 0u;
    do {
        ctx.gpr[2] = word(rt, entry + 0xCu);
        index += 1u;
        if (ctx.gpr[2] != 0u) {
            const u32 handler = ctx.gpr[2];
            ctx.gpr[4] = word(rt, entry + 0x10u);
            call_here(rt, ctx, handler);
        }
        entry += 8u;
    } while (index != 0x10u);
}
// Calls 0x08B344E0 on the lock 0x08D473C0, then clears the byte at +0x28 of the sub-object at +0xD4 of the object at a0 when
// its +0x29 byte is set; then tail-calls 0x08B3457C with the same lock argument.
void func_08B09A7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kLock = 0x08D473C0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 object = ctx.gpr[4];
        ctx.gpr[4] = kLock;
        call_here(rt, ctx, 0x08B344E0u);
        const u32 sub = word(rt, object) + 0xD4u;
        ctx.gpr[3] = sub;
        ctx.gpr[2] = byte_at(rt, sub + 0x29u);
        ctx.gpr[4] = kLock;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = byte_at(rt, sub + 0x28u);
            if (ctx.gpr[2] != 0u) set_byte(rt, sub + 0x28u, 0u);
        }
    }
    jump(ctx, 0x08B3457Cu);
}
// Calls 0x08B0C43C on a0. An object returned there gets its vtable's virtual at +0x8C tail-called with a0 = the object and
// a1 = the original a0; a null result returns v0 = v1 = -1.
void func_08B0C56C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    bool tail = false;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call_here(rt, ctx, 0x08B0C43Cu);
        const u32 object = ctx.gpr[2];
        ctx.gpr[4] = object;
        ctx.gpr[5] = self;
        if (object != 0u) {
            ctx.gpr[3] = word(rt, object);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x8Cu);
            target = ctx.gpr[2];
            ctx.gpr[25] = target;
            tail = true;
        } else {
            ctx.gpr[2] = 0xFFFFFFFFu;
            ctx.gpr[3] = 0xFFFFFFFFu;
        }
    }
    if (tail) jump(ctx, target);
}
// Calls 0x08B34888 on the sub-object at +4, sets the flag byte at +0xE8 to 1, calls 0x08B34B24 on the sub-object, and returns
// v0 = 1 when the flag was 0 before, else 0.
void func_08B0DD88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 4u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = 1u; G[18] = load8(G[16] + 0xE8u); G[4] = G[17]; store8(G[16] + 0xE8u, G[2]); call_here(rt, ctx, 0x08B34B24u); G[2] = G[18] ^ 1u; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08B0CDC8 on the object at a0, then sets its words: 0x08B15FC0 at +0x18, 0x08CD9070 at +0, 0x08D4F8A8 at +0x34,
// 0x200 at +0x38 and 0 at +0x1C. v0 = 0x08D4F8A8, v1 = 0x200.
void func_08B15C30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08B0CDC8u);
    put(rt, self + 0x18u, 0x08B15FC0u);
    put(rt, self, 0x08CD9070u);
    put(rt, self + 0x34u, 0x08D4F8A8u);
    put(rt, self + 0x38u, 0x200u);
    put(rt, self + 0x1Cu, 0u);
    ctx.gpr[2] = 0x08D4F8A8u;
    ctx.gpr[3] = 0x200u;
}
void func_08B21484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5] << 1;
    const u32 low = call(rt, ctx, 0x08B21458u, {self, index});
    const u32 high = call(rt, ctx, 0x08B21458u, {self, index + 1u});
    ctx.gpr[2] = low | (high << 8);
}
// Calls 0x08B332DC into a 2-word block on the stack, then 0x08B34D40 on the sub-object at +4. Its block words go to +0x10
// (second) and +0xC (first) of the object, then 0x08B34D80 is called on the sub-object.
void func_08B33080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 sub = self + 4u;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B332DCu);
    ctx.gpr[4] = sub;
    call_here(rt, ctx, 0x08B34D40u);
    const u32 first = word(rt, frame.at(0u));
    const u32 second = word(rt, frame.at(4u));
    put(rt, self + 0x10u, second);
    put(rt, self + 0xCu, first);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
    ctx.gpr[4] = sub;
    call_here(rt, ctx, 0x08B34D80u);
}
// Looks a0 up in the table at 0x08D69220, whose length is the word at 0x08D6925C. v0 = -1 when the length is not positive or
// a0 is not found; 0 when a0 is the word at 0x08D6921C; otherwise the 1-based position of a0. v1 = the word at 0x08D6921C, or
// the address after the last entry read.
void func_08B33898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[4];
    const u32 count = word(rt, 0x08D6925Cu);
    if (static_cast<s32>(count) <= 0) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 first = word(rt, 0x08D6921Cu);
    if (key == first) {
        ctx.gpr[3] = first;
        ctx.gpr[2] = 0u;
        return;
    }
    u32 position = 0u;
    u32 pointer = 0x08D69220u;
    for (;;) {
        position += 1u;
        if (position == count) {
            position = 0xFFFFFFFFu;
            break;
        }
        const u32 value = word(rt, pointer);
        pointer += 4u;
        if (value == key) break;
    }
    ctx.gpr[3] = pointer;
    ctx.gpr[2] = position;
}
// Calls 0x08B36290 on the object at a0 (a1 and a2 unchanged), then sets its vtable to 0x08CDA980 and stores a1 at +0x20,
// a2 at +0x24 and 0 at +0x28. v0 = 0x08CDA980.
void func_08B3E0AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    call_here(rt, ctx, 0x08B36290u);
    put(rt, self, 0x08CDA980u);
    put(rt, self + 0x20u, first);
    put(rt, self + 0x24u, second);
    put(rt, self + 0x28u, 0u);
    ctx.gpr[2] = 0x08CDA980u;
}
// Calls 0x08B2CE7C with a1 = the word at +0x58 (a0 = the word at +0x5C) when that word is set; then, when the word at +4 is set,
// tail-calls 0x08B2CE7C with a1 = that word and a0 = the word at +0x5C.
void func_08B3E5F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[2] = word(rt, self + 0x58u);
        ctx.gpr[5] = ctx.gpr[2];
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = word(rt, self + 0x5Cu);
            call_here(rt, ctx, 0x08B2CE7Cu);
        }
        ctx.gpr[2] = word(rt, self + 4u);
        ctx.gpr[5] = ctx.gpr[2];
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = word(rt, self + 0x5Cu);
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B2CE7Cu);
}
// Two dot products written as floats to a0 and a0+4, with the vector at a1 and the pair of floats at a2:
// x = a1[0]*a2[0] + a1[0xC]*a2[4] + a1[0x18], then y = a1[4]*a2[0] + a1[0x10]*a2[4] + a1[0x1C] (the second is read after x
// is stored, as the original does). f0 = y.
void func_08B4AD10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 vec = ctx.gpr[5];
    const u32 mat = ctx.gpr[6];
    float x = psp_mul(float_at(rt, vec), float_at(rt, mat));
    x = x + psp_mul(float_at(rt, vec + 0xCu), float_at(rt, mat + 4u));
    x = x + float_at(rt, vec + 0x18u);
    put_float(rt, out, x);
    float y = psp_mul(float_at(rt, vec + 4u), float_at(rt, mat));
    y = y + psp_mul(float_at(rt, vec + 0x10u), float_at(rt, mat + 4u));
    y = y + float_at(rt, vec + 0x1Cu);
    put_float(rt, out + 4u, y);
    ctx.fpr[0] = y;
}
// Initialises the object at a0: the float 0x08CB619C at +8 and +0xC, zero words at +0, +0x10 and +0x14, the words i << 24 for
// i = 0xC0..0xCA at +0x18 onwards, the byte at +0x15 = 0xFF and at +0xD = 1. v0 = -1, v1 = 1, f0 = the float.
void func_08B547B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = self + 0x18u;
    const float constant = float_at(rt, 0x08CB619Cu);
    put_float(rt, self + 0xCu, constant);
    put(rt, self, 0u);
    put_float(rt, self + 8u, constant);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    u32 index = 0xC0u;
    u32 cell = table;
    do {
        put(rt, cell, index << 24);
        index += 1u;
        cell += 4u;
    } while (index != 0xCBu);
    ctx.fpr[0] = constant;
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = 1u;
    set_byte(rt, table + 0x15u, 0xFFFFFFFFu);
    set_byte(rt, table + 0xDu, 1u);
}
// Caches the index a1 at +0xD10. When it changes, the halfword of table 0x08C9566C (index 2*a1) goes to +0xD20 and +0xD22 and
// the word of table 0x08C9565C (index 4*a1) to +0xD24. v0 = that word (its address when unchanged), v1 = the halfword (or 0x08C9566C).
void func_08B569AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 cached = word(rt, self + 0xD10u);
    const u32 word_entry = (index << 2) + 0x08C9565Cu;
    const u32 half_entry = (index << 1) + 0x08C9566Cu;
    ctx.gpr[2] = word_entry;
    ctx.gpr[3] = 0x08C9566Cu;
    if (index != cached) {
        const u32 half = half_at(rt, half_entry);
        const u32 value = word(rt, word_entry);
        put(rt, self + 0xD10u, index);
        set_half(rt, self + 0xD20u, half);
        put(rt, self + 0xD20u + 4u, value);
        set_half(rt, self + 0xD20u + 2u, half);
        ctx.gpr[2] = value;
        ctx.gpr[3] = half;
    }
}
// The record r = a0 + 16*a2 holds two link bytes, first = r[2] and second = r[3] (0xFF = none). second goes to a1 (+0) when
// first is 0xFF, else to +3 of record `first`; first goes to a1+1 when second is 0xFF, else to +2 of record `second`; then
// r[0] = 0. v0 = r, v1 = second << 4.
void func_08B59BC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 record = table + (ctx.gpr[6] << 4);
    const u32 first = byte_at(rt, record + 2u);
    const u32 second = byte_at(rt, record + 3u);
    if (first == 0xFFu) set_byte(rt, out, second);
    else set_byte(rt, (first << 4) + table + 3u, second);
    ctx.gpr[3] = second << 4;
    if (second == 0xFFu) set_byte(rt, out + 1u, first);
    else set_byte(rt, (second << 4) + table + 2u, first);
    set_byte(rt, record, 0u);
    ctx.gpr[2] = record;
}
void func_08B646D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDC110u);
        call(rt, ctx, 0x08B61BC8u, {self + 8u});
        put(rt, self, 0x08CDB768u);
        call(rt, ctx, 0x08B5C280u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// Calls the virtual at +0x3C of the object at a1 (a0 = the object), stores its result at +0x14 of a0. A null object
// first calls 0x08A5BB7C with 0x08C97DA8.
void func_08B86B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08C97DA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
// Calls the virtual at +0x4C of the object at a1 (a0 = the object), stores its result at +0x14 of a0. A null object
// first calls 0x08A5BB7C with 0x08C98D34.
void func_08B89EFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08C98D34u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
void func_08B889D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08C9832Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x14u, ctx.fpr[0]); } G[16] = s0; G[17] = s1; }
void func_08B8718C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CB8400u);
        call(rt, ctx, 0x08A5B9ECu, {self + 0x38u});
        put(rt, self, 0x08CB7440u);
        call(rt, ctx, 0x08A7D4E4u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x44u, 4u});
}
// Allocates a 0x14-byte object (func_08B62344) and calls func_08B88CD4 on it with the word at a0+0xC and the word at a0+0x18;
// returns the object.
void func_08B88D14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const u32 owner = word(rt, self + 0xCu);
    ctx.gpr[18] = owner;
    ctx.gpr[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[17] = object;
    ctx.gpr[4] = object;
    ctx.gpr[5] = owner;
    ctx.gpr[6] = word(rt, self + 0x18u);
    call_here(rt, ctx, 0x08B88CD4u);
    ctx.gpr[2] = object;
}
void func_08B8C39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A5B9ECu, {object + 0xCu});
        call(rt, ctx, 0x08A5B9ECu, {object + 8u});
        call(rt, ctx, 0x0885E31Cu, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}
// Calls func_08B79998 on the buffer at *a0 from offset a2 (its length is the word at -0xC) with the signed byte a1; returns the
// callee's pointer as an offset from the buffer, or -1 when a2 is past the end or the callee returns 0.
void func_08B93BCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 offset = ctx.gpr[6];
    const u32 base = word(rt, ctx.gpr[4]);
    const u32 length = word(rt, base - 0xCu);
    const u32 byte = sext(ctx.gpr[5] & 0xFFu, 8u);
    ctx.gpr[16] = base;
    u32 result = 0xFFFFFFFFu;
    if (offset < length) {
        ctx.gpr[4] = base + offset;
        ctx.gpr[5] = byte;
        ctx.gpr[6] = length - offset;
        call_here(rt, ctx, 0x08B79998u);
        const u32 found = ctx.gpr[2];
        if (found != 0u) result = found - base;
    }
    ctx.gpr[2] = result;
}
void func_08B9737C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    excess_over_128(rt, ctx);
}
// Last position of the byte a1 in the buffer at *a0 at or before offset a2 (its length is the word at -0xC), searching down:
// returns that position + 1, or -1 when there is none or the buffer is empty. v1 mirrors v0.
void func_08B99550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); G[2] = word(rt, G[4] - 0xCu); G[5] = sext(G[5] & 0xFFu, 8u); if (G[2] == 0u) { G[3] = 0xFFFFFFFFu; G[2] = G[3]; return; } G[2] -= 1u; G[3] = G[6] < G[2] ? 1u : 0u; if (G[3] != 0u) G[2] = G[6]; G[7] = G[2] + 1u; G[4] += G[7]; G[3] = G[7]; G[6] = 0u; for (;;) { const bool more = G[7] != G[6]; G[3] -= 1u; if (!more) { G[3] = 0xFFFFFFFFu; break; } G[2] = sext(load8(G[4] - 1u), 8u); G[6] += 1u; G[4] -= 1u; if (G[2] == G[5]) break; } G[2] = G[3]; }
// Allocates a 0x14-byte object (func_08B62344) with vtable 0x08CC0DF8, copies the words at +8, +4, +0xC and the byte at +0x10
// of a0 into it and returns it.
void func_08B9EB34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 source = ctx.gpr[4];
    ctx.gpr[16] = source;
    ctx.gpr[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = ctx.gpr[2];
    put(rt, object, 0x08CC0DF8u);
    const u32 word8 = word(rt, source + 8u);
    const u32 word4 = word(rt, source + 4u);
    const u32 wordC = word(rt, source + 0xCu);
    put(rt, object + 8u, word8);
    put(rt, object + 4u, word4);
    put(rt, object + 0xCu, wordC);
    set_byte(rt, object + 0x10u, byte_at(rt, source + 0x10u));
}
// Allocates a 0x14-byte object (func_08B62344) with vtable 0x08CC4D00, copies the words at +8, +4, +0xC and the byte at +0x10
// of a0 into it and returns it.
void func_08BC32D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 source = ctx.gpr[4];
    ctx.gpr[16] = source;
    ctx.gpr[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = ctx.gpr[2];
    put(rt, object, 0x08CC4D00u);
    const u32 word8 = word(rt, source + 8u);
    const u32 word4 = word(rt, source + 4u);
    const u32 wordC = word(rt, source + 0xCu);
    put(rt, object + 8u, word8);
    put(rt, object + 4u, word4);
    put(rt, object + 0xCu, wordC);
    set_byte(rt, object + 0x10u, byte_at(rt, source + 0x10u));
}
// Allocates a 0x14-byte object (func_08B62344) with vtable 0x08CC0C28, copies the words at +0x10, +4, +8 and +0xC of a0
// into it and returns it.
void func_08B9EC60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 source = ctx.gpr[4];
    ctx.gpr[16] = source;
    ctx.gpr[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = ctx.gpr[2];
    put(rt, object, 0x08CC0C28u);
    const u32 word10 = word(rt, source + 0x10u);
    const u32 word4 = word(rt, source + 4u);
    const u32 word8 = word(rt, source + 8u);
    const u32 wordC = word(rt, source + 0xCu);
    put(rt, object + 0x10u, word10);
    put(rt, object + 4u, word4);
    put(rt, object + 8u, word8);
    put(rt, object + 0xCu, wordC);
}
// Allocates a 0x14-byte object (func_08B62344) with vtable 0x08CC3D88, copies the words at +0x10, +4, +8 and +0xC of a0
// into it and returns it.
void func_08BB9A54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 source = ctx.gpr[4];
    ctx.gpr[16] = source;
    ctx.gpr[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = ctx.gpr[2];
    put(rt, object, 0x08CC3D88u);
    const u32 word10 = word(rt, source + 0x10u);
    const u32 word4 = word(rt, source + 4u);
    const u32 word8 = word(rt, source + 8u);
    const u32 wordC = word(rt, source + 0xCu);
    put(rt, object + 0x10u, word10);
    put(rt, object + 4u, word4);
    put(rt, object + 8u, word8);
    put(rt, object + 0xCu, wordC);
}
// Allocates a 0x14-byte object (func_08B62344) with vtable 0x08CC4458, copies the words at +0x10, +4, +8 and +0xC of a0
// into it and returns it.
void func_08BC31FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 source = ctx.gpr[4];
    ctx.gpr[16] = source;
    ctx.gpr[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = ctx.gpr[2];
    put(rt, object, 0x08CC4458u);
    const u32 word10 = word(rt, source + 0x10u);
    const u32 word4 = word(rt, source + 4u);
    const u32 word8 = word(rt, source + 8u);
    const u32 wordC = word(rt, source + 0xCu);
    put(rt, object + 0x10u, word10);
    put(rt, object + 4u, word4);
    put(rt, object + 8u, word8);
    put(rt, object + 0xCu, wordC);
}
// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
void func_08BAF680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 control = word(rt, source + 0x24u);
    put(rt, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(rt, control + 4u);
            if (uses == 0u) break;
            if (word(rt, control + 4u) == uses) {
                put(rt, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(rt, source + 0x20u);
    put(rt, out, object);
    ctx.gpr[2] = out;
    ctx.gpr[3] = object;
}
// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
void func_08BD0310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 control = word(rt, source + 0x24u);
    put(rt, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(rt, control + 4u);
            if (uses == 0u) break;
            if (word(rt, control + 4u) == uses) {
                put(rt, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(rt, source + 0x20u);
    put(rt, out, object);
    ctx.gpr[2] = out;
    ctx.gpr[3] = object;
}
// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
void func_08BD7468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 control = word(rt, source + 0x24u);
    put(rt, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(rt, control + 4u);
            if (uses == 0u) break;
            if (word(rt, control + 4u) == uses) {
                put(rt, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(rt, source + 0x20u);
    put(rt, out, object);
    ctx.gpr[2] = out;
    ctx.gpr[3] = object;
}
// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
void func_08BD7828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 control = word(rt, source + 0x24u);
    put(rt, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(rt, control + 4u);
            if (uses == 0u) break;
            if (word(rt, control + 4u) == uses) {
                put(rt, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(rt, source + 0x20u);
    put(rt, out, object);
    ctx.gpr[2] = out;
    ctx.gpr[3] = object;
}
// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
void func_08BE13DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 control = word(rt, source + 0x24u);
    put(rt, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(rt, control + 4u);
            if (uses == 0u) break;
            if (word(rt, control + 4u) == uses) {
                put(rt, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(rt, source + 0x20u);
    put(rt, out, object);
    ctx.gpr[2] = out;
    ctx.gpr[3] = object;
}
// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
void func_08BE1528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 control = word(rt, source + 0x24u);
    put(rt, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(rt, control + 4u);
            if (uses == 0u) break;
            if (word(rt, control + 4u) == uses) {
                put(rt, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(rt, source + 0x20u);
    put(rt, out, object);
    ctx.gpr[2] = out;
    ctx.gpr[3] = object;
}
void func_08BE7420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC9628u);
        const u32 member = word(rt, self + 0x24u);
        if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
        call(rt, ctx, 0x08965A3Cu, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x3Cu, 4u});
}
// Looks up the key at *a1 in the tree at a0+8 (nodes: left +8, right +0xC, key +0x10): the lower-bound node when its key equals it,
// else the header a0+4 (the end).
void func_08BFE8D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 header = ctx.gpr[4];
    const u32 end = header + 4u;
    u32 best = end;
    u32 node = word(rt, header + 8u);
    u32 key = 0u;
    if (node != 0u) {
        key = word(rt, ctx.gpr[5]);
        while (node != 0u) {
            if (word(rt, node + 0x10u) < key) {
                node = word(rt, node + 0xCu);
            } else {
                best = node;
                node = word(rt, node + 8u);
            }
        }
    }
    const bool found = best != end && !(key < word(rt, best + 0x10u));
    ctx.gpr[2] = found ? best : end;
}
// Allocates a 0x14-byte object (func_08B62344) and calls func_08C19CEC on it with the word at a0+0xC and the byte at a0+0x18;
// returns the object.
void func_08C1A70C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const u32 owner = word(rt, self + 0xCu);
    ctx.gpr[18] = owner;
    ctx.gpr[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[17] = object;
    ctx.gpr[4] = object;
    ctx.gpr[5] = owner;
    ctx.gpr[6] = byte_at(rt, self + 0x18u);
    call_here(rt, ctx, 0x08C19CECu);
    ctx.gpr[2] = object;
}
// Allocates a 0x14-byte object (func_08B62344) and calls func_08C1A5EC on it with the word at a0+0xC and the float at a0+0x18 in f12;
// returns the object.
void func_08C1A760(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const u32 owner = word(rt, self + 0xCu);
    ctx.gpr[18] = owner;
    ctx.gpr[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[17] = object;
    ctx.gpr[4] = object;
    ctx.gpr[5] = owner;
    ctx.fpr[12] = float_at(rt, self + 0x18u);
    call_here(rt, ctx, 0x08C1A5ECu);
    ctx.gpr[2] = object;
}
void func_08C1E04C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CAF6D0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); store16(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
void func_08C1E458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CAFA78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); store8(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
// 0x08C24790: calls the virtual at +0x48 of the object *a1 and stores its result as a halfword at +0x14 of a0 (v0 = the result).
// A null object first passes the string 0x08CB06B8 to 0x08A5BB7C.
void func_08C24790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CB06B8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); store16(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
// 0x08C247E4: as 0x08C24790 with the virtual at +0x44 and a byte stored at +0x14 of a0 (v0 = the result).
void func_08C247E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CB06B8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); store8(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
namespace {
// The tree search of 0x08C2AFBC and 0x08C2B010: the tree's root is the word at a0+8, a node's children are at +8 (left) and +0xC
// (right), its key at +0x10. Returns the first node whose key is not below the key at *a1, or a0+4 when there is none;
// v1 = that node's key (0 when none).
u32 tree_lower_bound(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = ctx.gpr[4] + 4u;
    const u32 key = word(rt, ctx.gpr[5]);
    u32 node = word(rt, ctx.gpr[4] + 8u);
    u32 best = end;
    while (node != 0u) {
        if (word(rt, node + 0x10u) < key) {
            node = word(rt, node + 0xCu);
        } else {
            best = node;
            node = word(rt, node + 8u);
        }
    }
    ctx.gpr[3] = 0u;
    if (best == end) return end;
    const u32 best_key = word(rt, best + 0x10u);
    ctx.gpr[3] = best_key;
    return key < best_key ? end : best;
}
} // namespace
// 0x08C2AFBC: the lower bound of the key at *a1 in the tree at a0 (see tree_lower_bound); v0 = the node, or a0+4.
// Looks up the key at *a1 in the tree at a0+8 (nodes: left +8, right +0xC, key +0x10): the lower-bound node when its key equals it,
// else the header a0+4 (the end).
void func_08C2AFBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 header = ctx.gpr[4];
    const u32 end = header + 4u;
    u32 best = end;
    u32 node = word(rt, header + 8u);
    u32 key = 0u;
    if (node != 0u) {
        key = word(rt, ctx.gpr[5]);
        while (node != 0u) {
            if (word(rt, node + 0x10u) < key) {
                node = word(rt, node + 0xCu);
            } else {
                best = node;
                node = word(rt, node + 8u);
            }
        }
    }
    const bool found = best != end && !(key < word(rt, best + 0x10u));
    ctx.gpr[2] = found ? best : end;
}
// 0x08C2B010: the same tree search as 0x08C2AFBC (a copy of it); v0 = the node, or a0+4.
// Looks up the key at *a1 in the tree at a0+8 (nodes: left +8, right +0xC, key +0x10): the lower-bound node when its key equals it,
// else the header a0+4 (the end).
void func_08C2B010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 header = ctx.gpr[4];
    const u32 end = header + 4u;
    u32 best = end;
    u32 node = word(rt, header + 8u);
    u32 key = 0u;
    if (node != 0u) {
        key = word(rt, ctx.gpr[5]);
        while (node != 0u) {
            if (word(rt, node + 0x10u) < key) {
                node = word(rt, node + 0xCu);
            } else {
                best = node;
                node = word(rt, node + 8u);
            }
        }
    }
    const bool found = best != end && !(key < word(rt, best + 0x10u));
    ctx.gpr[2] = found ? best : end;
}
// 0x08C3DAA0: resets the table at a0: the halfwords +0, +2, +6 to -1 and +4, +8 to 0; the 0x80 records of 0x7C bytes from a0
// (record k at a0+0x7C*k) get k+1 at +0x14 and -1 at +0x10, +0x12, +0x18, +0x1A and 0 at +0x16; -1 at +0x3D98. v0 = -1, v1 = the
// address after the last record.
void func_08C3DAA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    set_half(rt, table + 6u, 0xFFFFFFFFu);
    set_half(rt, table, 0xFFFFFFFFu);
    set_half(rt, table + 2u, 0xFFFFFFFFu);
    set_half(rt, table + 4u, 0u);
    set_half(rt, table + 8u, 0u);
    u32 record = table;
    for (u32 id = 1u; id != 0x81u; ++id, record += 0x7Cu) {
        set_half(rt, record + 0x14u, id);
        set_half(rt, record + 0x10u, 0xFFFFFFFFu);
        set_half(rt, record + 0x12u, 0xFFFFFFFFu);
        set_half(rt, record + 0x18u, 0xFFFFFFFFu);
        set_half(rt, record + 0x1Au, 0xFFFFFFFFu);
        set_half(rt, record + 0x16u, 0u);
    }
    set_half(rt, table + 0x3D98u, 0xFFFFFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = record;
}
void func_08C5201C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[5];
    const u32 first = word(rt, object);
    call(rt, ctx, 0x08B5C094u, {object});
    const u32 member = word(rt, object + 0x14u);
    if (member != 0u) call(rt, ctx, 0x08B61FC0u, {member});
    call(rt, ctx, 0x08B35254u, {object});
    ctx.gpr[2] = first;
}
// 0x08C55090: stores the low byte of a1 (sign-extended) as the signed byte at +0x74 of a0 and returns the byte it replaced.
// While the flag at +0x75 is clear, the first call runs 0x08C5477C(a0, 0x20), sets the flag and keeps the call's v0 as the byte.
void func_08C55090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 value = sext(ctx.gpr[5] & 0xFFu, 8u);
    if (byte_at(rt, self + 0x75u) == 0u) {
        call_set(rt, ctx, 0x08C5477Cu, {self, 0x20u});
        ctx.gpr[3] = 1u;
        set_byte(rt, self + 0x75u, 1u);
        set_byte(rt, self + 0x74u, ctx.gpr[2]);
    }
    ctx.gpr[2] = signed_byte(rt, self + 0x74u);
    set_byte(rt, self + 0x74u, value);
}
// 0x08C5541C: links the 0xC-byte record at a0 to the two entries of the table at 0x08CDB0E0 (their pointers are the table's
// words, relative to the entries' own +-0xC), sets the vtable 0x08CDB088 at +0xC, and tail-calls 0x08B6543C(a0+0xC, linked a1, linked a2, a3).
void func_08C5541C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = 0x08CDB0E0u;
    const u32 link_a = word(rt, table + 0xCu);
    const u32 link_b = word(rt, table + 4u);
    const u32 link_c = word(rt, table + 8u);
    const u32 a1 = self + word(rt, link_a - 0xCu);
    const u32 a2 = self + word(rt, link_b - 0xCu);
    const u32 t0 = word(rt, table + 0x10u);
    put(rt, self + 8u, link_a);
    put(rt, a1 + 8u, t0);
    put(rt, self + 4u, 0u);
    put(rt, self, link_b);
    put(rt, a2, link_c);
    put(rt, self + 0xCu, 0x08CDB088u);
    ctx.gpr[2] = 0x08CDB088u;
    tail_call(ctx, 0x08B6543Cu, {self + 0xCu, a1, a2, link_a});
}
// 0x08C59BE8: builds the two-word record (word(a1), byte at a1+4) on the frame and dispatches to the vtable entry at +0xC
// of the object a0's word points at, with a0 = the object, a1 = the record, a2 unchanged and a3 sign-extended to a byte
// (t1 and t2 keep word(a0) and word(a1), as the asm leaves them). The callee's v1 goes through sp+0x14 into the byte
// at sp+4, whose word the function returns in v1 beside the call's v0.
void func_08C59BE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x20u}});
    const u32 flag = sext(ctx.gpr[7] & 0xFFu, 8u);
    const u32 object = ctx.gpr[4];
    const u32 vtable = word(rt, object);
    const u32 tag = load8(ctx.gpr[5] + 0x4u);
    const u32 value = word(rt, ctx.gpr[5]);
    put(rt, frame.at(0x8u), value);
    store8(frame.at(0xCu), tag);
    ctx.gpr[3] = tag;  // v1: a callee that returns no second word leaves the tag
    const u32 result = call_set(rt, ctx, word(rt, vtable + 0xCu), {object, frame.at(0x8u), ctx.gpr[6], flag, ctx.gpr[8], vtable, value, ctx.gpr[11]});
    put(rt, frame.at(0x14u), ctx.gpr[3]);
    store8(frame.at(0x4u), load8(frame.at(0x14u)));
    ctx.gpr[2] = result;
    ctx.gpr[3] = word(rt, frame.at(0x4u));
}
namespace {
// The 0x08C59C3C family: calls the virtual at +`slot` of the object a0 with a1 = a frame record {the word at *a1, the byte at a1+4}
// and a3 sign-extended from a byte. The callee's v1 is stored as a word at the frame's +0x14 and its low byte copied to +4; the
// result is v0 = the callee's v0 and v1 = the word at frame+4.
void call_record_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 slot) {
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x20u}});
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    set_byte(rt, frame.at(0xCu), byte_at(rt, source + 4u));
    put(rt, frame.at(8u), word(rt, source));
    const u32 target = word(rt, word(rt, object) + slot);
    call_indirect(rt, ctx, target, {object, frame.at(8u), ctx.gpr[6], sext(ctx.gpr[7] & 0xFFu, 8u)});
    put(rt, frame.at(0x14u), ctx.gpr[3]);
    set_byte(rt, frame.at(4u), byte_at(rt, frame.at(0x14u)));
    ctx.gpr[3] = word(rt, frame.at(4u));
}
} // namespace
// 0x08C59C3C: calls the virtual at +0x10 of a0 on the record at a1 (see call_record_virtual);
// v0 = its result, v1 = the frame word described there.
void func_08C59C3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[9] = word(rt, G[4]); G[3] = load8(G[5] + 4u); G[10] = word(rt, G[5]); G[2] = word(rt, G[9] + 0x10u); G[5] = frame.at(8u); store8(frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[10]); call_here(rt, ctx, G[2]); G[4] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[4]; G[5] = word(rt, frame.at(4u)); } G[3] = G[5]; }
// 0x08C59C90: calls the virtual at +0x14 of a0 on the record at a1 (see call_record_virtual);
// v0 = its result, v1 = the frame word described there.
void func_08C59C90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[10] = word(rt, G[4]); G[3] = load8(G[5] + 4u); G[11] = word(rt, G[5]); G[2] = word(rt, G[10] + 0x14u); G[5] = frame.at(8u); store8(frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[11]); call_here(rt, ctx, G[2]); G[4] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[4]; G[5] = word(rt, frame.at(4u)); } G[3] = G[5]; }
// 0x08C59CE4: calls the virtual at +0x18 of a0 on the record at a1 (see call_record_virtual);
// v0 = its result, v1 = the frame word described there.
void func_08C59CE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[10] = word(rt, G[4]); G[3] = load8(G[5] + 4u); G[11] = word(rt, G[5]); G[2] = word(rt, G[10] + 0x18u); G[5] = frame.at(8u); store8(frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[11]); call_here(rt, ctx, G[2]); G[4] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[4]; G[5] = word(rt, frame.at(4u)); } G[3] = G[5]; }
// 0x08C59D38: calls the virtual at +0x1C of a0 on the record at a1 (see call_record_virtual);
// v0 = its result, v1 = the frame word described there.
void func_08C59D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[10] = word(rt, G[4]); G[3] = load8(G[5] + 4u); G[11] = word(rt, G[5]); G[2] = word(rt, G[10] + 0x1Cu); G[5] = frame.at(8u); store8(frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[11]); call_here(rt, ctx, G[2]); G[4] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[4]; G[5] = word(rt, frame.at(4u)); } G[3] = G[5]; }
// 0x08C59D8C: calls the virtual at +0x20 of a0 on the record at a1 (see call_record_virtual);
// v0 = its result, v1 = the frame word described there.
void func_08C59D8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[10] = word(rt, G[4]); G[3] = load8(G[5] + 4u); G[11] = word(rt, G[5]); G[2] = word(rt, G[10] + 0x20u); G[5] = frame.at(8u); store8(frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[11]); call_here(rt, ctx, G[2]); G[4] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[4]; G[5] = word(rt, frame.at(4u)); } G[3] = G[5]; }
// 0x08C59DE0: calls the virtual at +0x24 of a0 on the record at a1 (see call_record_virtual);
// v0 = its result, v1 = the frame word described there.
void func_08C59DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[9] = word(rt, G[4]); G[3] = load8(G[5] + 4u); G[10] = word(rt, G[5]); G[2] = word(rt, G[9] + 0x24u); G[5] = frame.at(8u); store8(frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[10]); call_here(rt, ctx, G[2]); G[4] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[4]; G[5] = word(rt, frame.at(4u)); } G[3] = G[5]; }
// 0x08C5DB58: makes a0 a 0x08CDB7F0 object with the flag (a1 != 0) at +4 and 0 at +8; 0x08B5C274(a0, flag) sets +0x10 and
// 0x08B610C0(a0, 0) is the result (v0 and v1 from that call).
void func_08C5DB58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB7F0u);
    put(rt, self + 8u, 0u);
    call_set(rt, ctx, 0x08B5C274u, {self, flag});
    put(rt, self + 0x10u, ctx.gpr[2]);
    call_set(rt, ctx, 0x08B610C0u, {self, 0u});
}
// 0x08C5DBC0: the same as 0x08C5DB58.
void func_08C5DBC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB7F0u);
    put(rt, self + 8u, 0u);
    call_set(rt, ctx, 0x08B5C274u, {self, flag});
    put(rt, self + 0x10u, ctx.gpr[2]);
    call_set(rt, ctx, 0x08B610C0u, {self, 0u});
}
// 0x08C5DC28: makes a0 a 0x08CDB7F0 object with the flag (a2 != 0) at +4 and a1 at +8; 0x08B5C274(a0, a1, flag) sets +0x10 and
// 0x08B610C0(a0, 0) is the result (v0 and v1 from that call).
void func_08C5DC28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] != 0u ? 1u : 0u;
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB7F0u);
    put(rt, self + 8u, value);
    call_set(rt, ctx, 0x08B5C274u, {self, value, flag});
    put(rt, self + 0x10u, ctx.gpr[2]);
    call_set(rt, ctx, 0x08B610C0u, {self, 0u});
}
// 0x08C6F660: when a1 is -1, calls 0x08B7807C(word at a0+0x20, -1) and returns 0 if its v0 is 0, else -1; otherwise tail-calls
// 0x08B7A340(a1, word at a0+0x20) with v0 = -1.
void func_08C6F660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const bool tail = value != 0xFFFFFFFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (!tail) {
            const u32 result = call_set(rt, ctx, 0x08B7807Cu, {word(rt, self + 0x20u), value});
            ctx.gpr[2] = result == 0u ? 0u : value;
        }
    }
    if (tail) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        tail_call(ctx, 0x08B7A340u, {value, word(rt, self + 0x20u)});
    }
}
// 0x08C76D1C: when a0's word at +0x10 is below the one at +0x14 the object's vtable entry at +0x34 is called with
// (a0, -1) and -1 is returned when it returns -1 (0 otherwise); without that condition the function returns 0 at once.
void func_08C76D1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 object = ctx.gpr[4];
    if (word(rt, object + 0x10u) >= word(rt, object + 0x14u)) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 result = call_set(rt, ctx, word(rt, word(rt, object) + 0x34u), {object, 0xFFFFFFFFu});
    ctx.gpr[2] = result == 0xFFFFFFFFu ? 0xFFFFFFFFu : 0u;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_186
} // namespace gt::game

#define HOT186(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_186::name, gt::ReturnKind::kind)
// HOT186(0x088056A4u, func_088056A4, Word);  // no comparable synthetic case yet
HOT186(0x08817DD0u, func_08817DD0, Word);
HOT186(0x08818210u, func_08818210, Word);
HOT186(0x08820AC0u, func_08820AC0, Word);
HOT186(0x08820B14u, func_08820B14, Word);
HOT186(0x08835168u, func_08835168, Word);
// HOT186(0x088438D0u, func_088438D0, Word);  // no comparable synthetic case yet
// HOT186(0x08843924u, func_08843924, Word);  // no comparable synthetic case yet
// HOT186(0x08854B20u, func_08854B20, Word);  // no comparable synthetic case yet
HOT186(0x0885D248u, func_0885D248, Word);
HOT186(0x0885DAB0u, func_0885DAB0, Word);
HOT186(0x0885DB04u, func_0885DB04, Word);
HOT186(0x0885DD1Cu, func_0885DD1C, Word);
HOT186(0x0885DE94u, func_0885DE94, Word);
HOT186(0x08884DA0u, func_08884DA0, Word);
HOT186(0x08894770u, func_08894770, Word);
HOT186(0x08896350u, func_08896350, Word);
HOT186(0x088A155Cu, func_088A155C, Word);
HOT186(0x088A5748u, func_088A5748, Word);
HOT186(0x088A86BCu, func_088A86BC, Word);
HOT186(0x088BB3F8u, func_088BB3F8, Word);
HOT186(0x088D0A60u, func_088D0A60, Word);
HOT186(0x088E732Cu, func_088E732C, Word);
HOT186(0x088F10BCu, func_088F10BC, Word);
HOT186(0x088F5C8Cu, func_088F5C8C, Word);
HOT186(0x088F73ECu, func_088F73EC, Word);
HOT186(0x088F7878u, func_088F7878, Float);
HOT186(0x088FABD8u, func_088FABD8, Word);
HOT186(0x088FAC2Cu, func_088FAC2C, Word);
HOT186(0x088FC080u, func_088FC080, Word);
HOT186(0x08900D94u, func_08900D94, Word);
HOT186(0x0890610Cu, func_0890610C, Word);
HOT186(0x08908F00u, func_08908F00, Word);
HOT186(0x08925A90u, func_08925A90, Word);
HOT186(0x08925AF4u, func_08925AF4, Word);
HOT186(0x0892991Cu, func_0892991C, Word);
HOT186(0x089298C8u, func_089298C8, Word);
HOT186(0x0892A14Cu, func_0892A14C, Word);
HOT186(0x0892A0A4u, func_0892A0A4, Word);
HOT186(0x0892A1A0u, func_0892A1A0, Word);
HOT186(0x0892A0F8u, func_0892A0F8, Word);
HOT186(0x0892A9E4u, func_0892A9E4, Word);
HOT186(0x0892AA78u, func_0892AA78, Word);
HOT186(0x0894BFA0u, func_0894BFA0, Float);
HOT186(0x08965AC4u, func_08965AC4, Word);
HOT186(0x08965B24u, func_08965B24, Word);
HOT186(0x08965D34u, func_08965D34, Word);
// HOT186(0x089897D0u, func_089897D0, Word);  // no comparable synthetic case yet
HOT186(0x0899CAF0u, func_0899CAF0, Word);
HOT186(0x089B1820u, func_089B1820, Word);
HOT186(0x089B4A84u, func_089B4A84, Word);
HOT186(0x089B4A30u, func_089B4A30, Word);
HOT186(0x089B51D8u, func_089B51D8, Word);
// HOT186(0x089B7178u, func_089B7178, Word);  // no comparable synthetic case yet
HOT186(0x089B9990u, func_089B9990, Word);
HOT186(0x089BA708u, func_089BA708, Word);
HOT186(0x089BF818u, func_089BF818, Word);
// HOT186(0x089BFDA0u, func_089BFDA0, Word);  // no comparable synthetic case yet
HOT186(0x089C1EACu, func_089C1EAC, Word);
HOT186(0x089CE964u, func_089CE964, Word);
HOT186(0x089CF030u, func_089CF030, Word);
HOT186(0x089CF0E0u, func_089CF0E0, Word);
HOT186(0x089CF874u, func_089CF874, Word);
HOT186(0x089CF924u, func_089CF924, Word);
HOT186(0x089CFBACu, func_089CFBAC, Word);
HOT186(0x089D5B7Cu, func_089D5B7C, Word);
HOT186(0x089FFDE4u, func_089FFDE4, Word);
HOT186(0x08A07660u, func_08A07660, Word);
HOT186(0x08A0888Cu, func_08A0888C, Word);
HOT186(0x08A088E0u, func_08A088E0, Word);
HOT186(0x08A1A914u, func_08A1A914, Word);
HOT186(0x08A2159Cu, func_08A2159C, Word);
HOT186(0x08A25A48u, func_08A25A48, Word);
HOT186(0x08A2AD60u, func_08A2AD60, Word);
// HOT186(0x08A2B650u, func_08A2B650, Word);  // no comparable synthetic case yet
HOT186(0x08A2F494u, func_08A2F494, Word);
HOT186(0x08A32A40u, func_08A32A40, Word);
HOT186(0x08A331D4u, func_08A331D4, Word);
// HOT186(0x08A35160u, func_08A35160, Word);  // no comparable synthetic case yet
HOT186(0x08A3A4CCu, func_08A3A4CC, Word);
// HOT186(0x08A3AEE8u, func_08A3AEE8, Word);  // no comparable synthetic case yet
HOT186(0x08A44598u, func_08A44598, Word);
HOT186(0x08A44C28u, func_08A44C28, Word);
HOT186(0x08A5FBF8u, func_08A5FBF8, Word);
HOT186(0x08A604CCu, func_08A604CC, Word);
HOT186(0x08A60520u, func_08A60520, Word);
HOT186(0x08A60574u, func_08A60574, Word);
HOT186(0x08A605C8u, func_08A605C8, Word);
// HOT186(0x08A6AD7Cu, func_08A6AD7C, Word);  // no comparable synthetic case yet
// HOT186(0x08A704C8u, func_08A704C8, Word);  // no comparable synthetic case yet
// HOT186(0x08A71F1Cu, func_08A71F1C, Word);  // no comparable synthetic case yet
HOT186(0x08A73298u, func_08A73298, Word);
HOT186(0x08A734B8u, func_08A734B8, Word);
HOT186(0x08A85C88u, func_08A85C88, Word);
HOT186(0x08A9622Cu, func_08A9622C, Word);
HOT186(0x08A73DDCu, func_08A73DDC, Word);
HOT186(0x08A73E30u, func_08A73E30, Word);
HOT186(0x08A8654Cu, func_08A8654C, Word);
HOT186(0x08A88758u, func_08A88758, Word);
HOT186(0x08A8BA3Cu, func_08A8BA3C, Word);
HOT186(0x08A8BA90u, func_08A8BA90, Word);
HOT186(0x08A96BA4u, func_08A96BA4, Word);
HOT186(0x08A97BDCu, func_08A97BDC, Word);
HOT186(0x08AB0398u, func_08AB0398, Word);
HOT186(0x08AB1B1Cu, func_08AB1B1C, Word);
HOT186(0x08A99198u, func_08A99198, Word);
HOT186(0x08A9A048u, func_08A9A048, Word);
// HOT186(0x08AB0178u, func_08AB0178, Word);  // no comparable synthetic case yet
// HOT186(0x08AB18FCu, func_08AB18FC, Word);  // no comparable synthetic case yet
HOT186(0x08AB0CBCu, func_08AB0CBC, Word);
HOT186(0x08AB0D10u, func_08AB0D10, Word);
HOT186(0x08AB2468u, func_08AB2468, Word);
HOT186(0x08AB24BCu, func_08AB24BC, Word);
// HOT186(0x08ABCD8Cu, func_08ABCD8C, Word);  // no comparable synthetic case yet
HOT186(0x08AC2910u, func_08AC2910, Word);
HOT186(0x08AC37C8u, func_08AC37C8, Word);
HOT186(0x08AC653Cu, func_08AC653C, Word);
// HOT186(0x08AC7820u, func_08AC7820, Word);  // no comparable synthetic case yet
HOT186(0x08AC9240u, func_08AC9240, Word);
HOT186(0x08ACA9B4u, func_08ACA9B4, Word);
HOT186(0x08ACB168u, func_08ACB168, Word);
HOT186(0x08ACB360u, func_08ACB360, Word);
// HOT186(0x08ACC93Cu, func_08ACC93C, Word);  // no comparable synthetic case yet
HOT186(0x08AD23E4u, func_08AD23E4, Float);
HOT186(0x08AD3BA4u, func_08AD3BA4, Word);
HOT186(0x08AD78C8u, func_08AD78C8, Word);
HOT186(0x08AD8C5Cu, func_08AD8C5C, Word);
HOT186(0x08ADFD8Cu, func_08ADFD8C, Word);
HOT186(0x08AE2EB4u, func_08AE2EB4, Word);
HOT186(0x08AE3568u, func_08AE3568, Word);
HOT186(0x08AE3C84u, func_08AE3C84, Word);
HOT186(0x08AE4634u, func_08AE4634, Word);
HOT186(0x08AE69A0u, func_08AE69A0, Word);
HOT186(0x08AFBAFCu, func_08AFBAFC, Word);
HOT186(0x08B0162Cu, func_08B0162C, Word);
HOT186(0x08B084F0u, func_08B084F0, Word);
HOT186(0x08B09A7Cu, func_08B09A7C, Word);
HOT186(0x08B0C56Cu, func_08B0C56C, DoubleWord);
// HOT186(0x08B0DD88u, func_08B0DD88, Word);  // no comparable synthetic case yet
HOT186(0x08B15C30u, func_08B15C30, Word);
HOT186(0x08B21484u, func_08B21484, Word);
HOT186(0x08B33080u, func_08B33080, Word);
HOT186(0x08B33898u, func_08B33898, Word);
HOT186(0x08B3E0ACu, func_08B3E0AC, Word);
HOT186(0x08B3E5F8u, func_08B3E5F8, Word);
HOT186(0x08B4AD10u, func_08B4AD10, Word);
HOT186(0x08B547B4u, func_08B547B4, Word);
HOT186(0x08B569ACu, func_08B569AC, Word);
HOT186(0x08B59BC0u, func_08B59BC0, Word);
HOT186(0x08B646D8u, func_08B646D8, Word);
// HOT186(0x08B86B68u, func_08B86B68, Word);  // no comparable synthetic case yet
// HOT186(0x08B89EFCu, func_08B89EFC, Word);  // no comparable synthetic case yet
// HOT186(0x08B889D4u, func_08B889D4, Word);  // no comparable synthetic case yet
HOT186(0x08B8718Cu, func_08B8718C, Word);
HOT186(0x08B88D14u, func_08B88D14, Word);
HOT186(0x08B8C39Cu, func_08B8C39C, Word);
HOT186(0x08B93BCCu, func_08B93BCC, Word);
HOT186(0x08B9737Cu, func_08B9737C, Word);
HOT186(0x08B99550u, func_08B99550, Word);
HOT186(0x08B9EB34u, func_08B9EB34, Word);
HOT186(0x08BC32D4u, func_08BC32D4, Word);
HOT186(0x08B9EC60u, func_08B9EC60, Word);
HOT186(0x08BB9A54u, func_08BB9A54, Word);
HOT186(0x08BC31FCu, func_08BC31FC, Word);
HOT186(0x08BAF680u, func_08BAF680, Word);
HOT186(0x08BD0310u, func_08BD0310, Word);
HOT186(0x08BD7468u, func_08BD7468, Word);
HOT186(0x08BD7828u, func_08BD7828, Word);
HOT186(0x08BE13DCu, func_08BE13DC, Word);
HOT186(0x08BE1528u, func_08BE1528, Word);
HOT186(0x08BE7420u, func_08BE7420, Word);
HOT186(0x08BFE8D8u, func_08BFE8D8, Word);
HOT186(0x08C1A70Cu, func_08C1A70C, Word);
HOT186(0x08C1A760u, func_08C1A760, Word);
// HOT186(0x08C1E04Cu, func_08C1E04C, Word);  // no comparable synthetic case yet
// HOT186(0x08C1E458u, func_08C1E458, Word);  // no comparable synthetic case yet
// HOT186(0x08C24790u, func_08C24790, Word);  // no comparable synthetic case yet
// HOT186(0x08C247E4u, func_08C247E4, Word);  // no comparable synthetic case yet
HOT186(0x08C2AFBCu, func_08C2AFBC, Word);
HOT186(0x08C2B010u, func_08C2B010, Word);
HOT186(0x08C3DAA0u, func_08C3DAA0, Word);
HOT186(0x08C5201Cu, func_08C5201C, Word);
HOT186(0x08C55090u, func_08C55090, Word);
HOT186(0x08C5541Cu, func_08C5541C, Word);
HOT186(0x08C59BE8u, func_08C59BE8, DoubleWord);
HOT186(0x08C59C3Cu, func_08C59C3C, DoubleWord);
HOT186(0x08C59C90u, func_08C59C90, DoubleWord);
HOT186(0x08C59CE4u, func_08C59CE4, DoubleWord);
HOT186(0x08C59D38u, func_08C59D38, DoubleWord);
HOT186(0x08C59D8Cu, func_08C59D8C, DoubleWord);
HOT186(0x08C59DE0u, func_08C59DE0, DoubleWord);
HOT186(0x08C5DB58u, func_08C5DB58, Word);
HOT186(0x08C5DBC0u, func_08C5DBC0, Word);
HOT186(0x08C5DC28u, func_08C5DC28, Word);
HOT186(0x08C6F660u, func_08C6F660, Word);
HOT186(0x08C76D1Cu, func_08C76D1C, Word);
