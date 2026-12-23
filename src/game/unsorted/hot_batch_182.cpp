// Hot batch 182: seventeen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_182 {
namespace {

using namespace gt::game::hot;


using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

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

// A holder slot filled by `fill(slot, key)`, copied to `out` when that is another object, then released.
void assign_from_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 out, u32 slot, u32 fill, u32 key) {
    call(rt, ctx, fill, {slot, key});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// Base constructor, then the vtable; v0 is left holding the vtable.
void construct_then_vtable(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 base, u32 vtable) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, base, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}
// `fill(slot, key)`, `0x08A76ABC(self, slot)`, release the slot; returns self.
void convert_through_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 fill, u32 key) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, fill, {slot, key});
    call(rt, ctx, 0x08A76ABCu, {self, slot});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    ctx.gpr[2] = self;
}
u32 sign8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
u32 sign16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }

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

void release_owner(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = word(rt, self + 4u);
    if (owner == 0u) return;
    call_indirect(rt, ctx, word(rt, word(rt, owner)), {owner, word(rt, self)});
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
}
void func_0880BC34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CBA148u);
    put(rt, self + 0x38u, 0x08CBA380u);
    put(rt, self + 0xECu, 0u);
    put(rt, self + 0xE8u, 0u);
    ctx.gpr[2] = 0x08CBA148u;
    ctx.gpr[3] = 0x08CBA380u;
}
void func_08821514(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A85B1Cu, {slot, 0u});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08857618(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08A85B1Cu, {slot, 1u});
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void func_08821A98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x110u);
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 buffer = frame.at(0x0u);
    // s0 and ra live above the 0x80 half-word buffer: a text with no terminator in 128 items makes the assign's
    // strlen run into them, so they reach the string.
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x100u}, {31u, 0x104u}});
    ctx.gpr[16] = self;
    const u32 first = sext(byte_at(rt, text), 8u);
    ctx.gpr[2] = first;
    if (first != 0u) {
        call(rt, ctx, 0x08B1AEACu, {buffer, text, 0x80u});
        call(rt, ctx, 0x088219F8u, {self, buffer});
    }
}
void func_0885C848(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 table = word(rt, holder);
    const s32 count = static_cast<s32>(word(rt, table + 0x30u));
    const u32 slot = table + (static_cast<u32>(count) << 3);
    u32 stored = 0u;
    if (count < 8) {
        put(rt, slot + 0x38u, ctx.gpr[6]);
        stored = 1u;
        put(rt, slot + 0x3Cu, ctx.gpr[7]);
        const u32 again = word(rt, holder);
        put(rt, again + 0x30u, word(rt, again + 0x30u) + 1u);
    }
    ctx.gpr[2] = stored;
}
void func_0885CB60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    ctx.gpr[2] = 0xFFFFFFFFu;
    if (index < 0) return;
    const u32 list = word(rt, self);
    if (index < static_cast<s32>(word(rt, list + 4u)))
        ctx.gpr[2] = word(rt, word(rt, list) + static_cast<u32>(index) * 392u + 0x1Cu);
}
void func_0885D56C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 entry = 0u;
    if (byte_at(rt, self + 0x16u) != 0u && index >= 0 && index < 2) {
        if (byte_at(rt, self + static_cast<u32>(index) + 0x40u) != 0u) entry = self + static_cast<u32>(index) * 48u + 0x58u;
    }
    ctx.gpr[2] = entry;
}
void func_0885E31C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_owner(rt, ctx);
}
void func_0885E68C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 flag = ctx.gpr[7];
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08891644u, {word(rt, ctx.gpr[4]) + 0x3F80u});
    }
    tail_call(ctx, 0x08891854u, {object, count, flag});
}
void func_0885EE7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, out, call(rt, ctx, 0x08892138u, {word(rt, self) + 0x3F80u}));
    }
    tail_call(ctx, 0x088915E0u, {word(rt, self) + 0x3F80u});
}
void func_08881D40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 value = ctx.gpr[6] & 0xFFu;
    ctx.gpr[2] = index * 23u;
    if (index < 4u) {
        set_byte(rt, word(rt, self + 0xCu) + index * 184u + 0xDC4u, value);
        const u32 state = word(rt, self + 0xCu);
        const u32 flags = word(rt, state + 0x16E0u) | 0x20u;
        put(rt, state + 0x16E0u, flags);
        ctx.gpr[2] = flags;
    }
}
void func_0888832C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = self + 8u;
    put(rt, self, 0x08CC18E0u);
    for (const u32 offset : {4u, 8u}) put(rt, self + offset, 0u);
    for (const u32 offset : {4u, 8u}) put(rt, member + offset, 0u);
    put(rt, self + 0x14u, ctx.gpr[5]);
    put(rt, self + 0x24u, ctx.gpr[7]);
    put(rt, self + 0x20u, ctx.gpr[6]);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    ctx.gpr[2] = self;
    tail_call(ctx, 0x08BA81B4u, {member, 0x10u});
}
void func_08893AC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x120u, 0u);
    set_half(rt, self, 0u);
    set_byte(rt, self + 2u, 0u);
    put(rt, self + 8u, 0u);
    set_half(rt, self + 0xCu, 0u);
    set_half(rt, self + 0xEu, 0u);
    put(rt, self + 0x10u, 0u);
    set_half(rt, self + 0x14u, 0u);
    set_byte(rt, self + 0x138u, 0u);
    set_byte(rt, self + 0x139u, 0u);
    set_byte(rt, self + 0x124u, 0u);
    for (const u32 offset : {0x143u, 0x144u, 0x145u, 0x146u, 0x147u}) set_byte(rt, self + offset, 0u);
}
void func_08898E64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC2020u);
        call(rt, ctx, 0x088978B4u, {self + 0x20u});
        put(rt, self, 0x08CC3E60u);
        ctx.gpr[2] = 0x08CC3E60u;
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_0889D674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_owner(rt, ctx);
}
void func_088A9A0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 current = word(rt, self + 0xCu);
    ctx.gpr[2] = current;
    if (current == 0u) {
        const u32 owner = word(rt, self + 8u);
        if (owner != 0u) put(rt, self + 0xCu, call(rt, ctx, 0x0893C780u, {word(rt, owner + 0xCu), word(rt, self + 4u)}));
    }
}
// Negates the two floats at self+8 (f13) and self+0 (f12), calls 0x08B4A430 with them, scales its f0 result by the float 0x4622F983 (about 10425),
// truncates it to an int and returns it sign-extended from 16 bits.
void func_088B5DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.fpr[13] = float_at(rt, self + 8u);
    ctx.fpr[12] = float_at(rt, self);
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.fpr[13] = -ctx.fpr[13];
        ctx.fpr[12] = -ctx.fpr[12];
        call_here(rt, ctx, 0x08B4A430u);
        ctx.fpr[1] = std::bit_cast<float>(0x4622F983u);
        ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]);
    }
    const u32 truncated = static_cast<u32>(trunc_w_s(ctx.fpr[0]));
    ctx.fpr[0] = std::bit_cast<float>(truncated);
    ctx.gpr[2] = sext(truncated, 16u);
}
// Same as 0x088B5DE0 with the floats at self+4 (f13) and self+0 (f12).
void func_088B5E24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.fpr[13] = float_at(rt, self + 4u);
    ctx.fpr[12] = float_at(rt, self);
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.fpr[13] = -ctx.fpr[13];
        ctx.fpr[12] = -ctx.fpr[12];
        call_here(rt, ctx, 0x08B4A430u);
        ctx.fpr[1] = std::bit_cast<float>(0x4622F983u);
        ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]);
    }
    const u32 truncated = static_cast<u32>(trunc_w_s(ctx.fpr[0]));
    ctx.fpr[0] = std::bit_cast<float>(truncated);
    ctx.gpr[2] = sext(truncated, 16u);
}
void func_088E8518(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 ready = byte_at(rt, self + 0x30u + 0x26u);
        ctx.gpr[2] = ready;
        if (ready == 0u) call(rt, ctx, 0x088D08B8u, {self + 0x30u, flag});
    }
    tail_call(ctx, 0x088E84B8u, {self, flag, 0xFFFFFFFFu, 0xFFFFFFFFu});
}
void func_088F4A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    release_owner(rt, ctx);
}
void func_088F64D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { for (std::uint32_t offset = 0u; offset < 0xCu; offset += 4u) { ctx.fpr[0] = float_at(rt, G[4] + offset); if (ctx.fpr[12] < ctx.fpr[0]) put(rt, G[4] + offset, bits_of(ctx.fpr[12])); } }
void func_088F67C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[3] = float_at(rt, G[4] + 4u); ctx.fpr[0] = 0.0f; if (ctx.fpr[3] == ctx.fpr[0]) return; ctx.fpr[0] = float_at(rt, G[4]); ctx.fpr[1] = float_at(rt, G[4] + 8u); ctx.fpr[2] = float_at(rt, G[4] + 0xCu); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[12]); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[13]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[2]; ctx.fpr[0] = -ctx.fpr[0]; ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[3]; }
void func_089059D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        for (u32 offset = 0x58u; offset < 0x98u; offset += 0x10u) call(rt, ctx, 0x0890599Cu, {self + offset});
    }
    tail_call(ctx, 0x0890599Cu, {self + 0x98u});
}
void func_089060C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        for (u32 offset = 4u; offset < 0x14u; offset += 4u) call(rt, ctx, 0x089060A4u, {word(rt, self + offset)});
    }
    tail_call(ctx, 0x089060A4u, {word(rt, self + 0x14u)});
}
void func_089163C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[4] = 0x08CF205Cu; ctx.fpr[3] = float_at(rt, G[5] + 0xCu); ctx.fpr[0] = float_at(rt, G[5]); ctx.fpr[1] = float_at(rt, G[5] + 4u); ctx.fpr[2] = float_at(rt, G[5] + 8u); G[5] = frame.at(0u); put(rt, frame.at(0u), bits_of(ctx.fpr[0])); put(rt, frame.at(4u), bits_of(ctx.fpr[1])); put(rt, frame.at(8u), bits_of(ctx.fpr[2])); put(rt, frame.at(0xCu), bits_of(ctx.fpr[3])); call_here(rt, ctx, 0x0891635Cu); }
void func_08917C2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[5];
    const u32 key_low = ctx.gpr[6];
    const u32 key_high = ctx.gpr[7];
    const s32 count = static_cast<s32>(word(rt, table + 4u));
    u32 found = 0u;
    bool hit = false;
    if (count > 0) {
        u32 entry = word(rt, table);
        for (s32 index = 0; index != count; ++index, entry += 8u) {
            if (word(rt, entry) == key_low && word(rt, entry + 4u) == key_high) {
                found = static_cast<u32>(index);
                hit = true;
                break;
            }
        }
    }
    ctx.gpr[2] = hit ? found : word(rt, table + 8u);
}
void func_0892025C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 extra = ctx.gpr[6];
        call(rt, ctx, 0x08925FE4u, {self});
        put(rt, self, 0x08CC5F60u);
        put(rt, self + 8u, extra);
        ctx.gpr[2] = 0x08CC5F60u;
    }
    tail_call(ctx, 0x0892020Cu, {self});
}
void func_089202A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; ctx.fpr[0] = -ctx.fpr[15]; const bool below = ctx.fpr[12] < ctx.fpr[0]; ctx.fpr[2] = ctx.fpr[15] + ctx.fpr[12]; if (!below) { ctx.fpr[2] = ctx.fpr[12] - ctx.fpr[15]; if (!(ctx.fpr[15] < ctx.fpr[12])) { ctx.fpr[0] = ctx.fpr[14]; return; } } G[1] = 0x3F800000u; ctx.fpr[0] = 1.0f; ctx.fpr[1] = ctx.fpr[0] - ctx.fpr[15]; ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[1]; ctx.fpr[0] = psp_mul(ctx.fpr[2], ctx.fpr[0]); ctx.fpr[14] = psp_mul(ctx.fpr[0], ctx.fpr[13]); ctx.fpr[0] = ctx.fpr[14]; }
void func_089300CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 extra = ctx.gpr[5];
    u32 found;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = call(rt, ctx, 0x089363FCu, {self});
        found = call(rt, ctx, 0x089366ECu, {first, self});
    }
    tail_call(ctx, 0x089380D8u, {found, extra});
}
void func_08931044(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 first = call(rt, ctx, 0x089363FCu, {self});
    const u32 found = call(rt, ctx, 0x089366ECu, {first, self});
    u32 result = 0xFFFFFFFFu;
    if (found != 0u) {
        ctx.gpr[2] = word(rt, found + 4u);
        result = word(rt, ctx.gpr[2] + 4u);
    }
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}
// Sets the vtable 0x08CC67A8 at self, stores the result of 0x08937AF4(0xA0) at self+4, calls 0x0893168C(self), then tail-calls 0x08931B58 with self.
void func_08931B74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        ctx.gpr[2] = 0x08CC67A8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = 0xA0u;
        call_here(rt, ctx, 0x08937AF4u);
        put(rt, self + 4u, ctx.gpr[2]);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x0893168Cu);
    }
    tail_call(ctx, 0x08931B58u, {self});
}
// Sets the vtable 0x08CC67C8 at self, destroys the object at self+4 (0x08938E48) when there is one, then tail-calls 0x08B64654 with self.
void func_08937BB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        const u32 member = word(rt, self + 4u);
        ctx.gpr[2] = 0x08CC67C8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[3] = member;
        if (member != 0u) {
            ctx.gpr[4] = member;
            call_here(rt, ctx, 0x08938E48u);
        }
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// Sets the vtable 0x08CC67D8 at self, destroys the object at self+4 (0x08938E48) when there is one, then tail-calls 0x08B64654 with self.
void func_08937E78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        const u32 member = word(rt, self + 4u);
        ctx.gpr[2] = 0x08CC67D8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[3] = member;
        if (member != 0u) {
            ctx.gpr[4] = member;
            call_here(rt, ctx, 0x08938E48u);
        }
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// Reads the byte pair at table self+0x14 indexed by a1 (index * 2). When its second byte is 0 it calls 0x089382B0 and returns its result as a byte;
// otherwise it stores the first byte through a2 and returns the second byte.
void func_089383E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = word(rt, self + 0x14u) + ((index & 0xFFu) << 1);
    const u32 first = byte_at(rt, entry);
    const u32 second = byte_at(rt, entry + 1u);
    ctx.gpr[3] = first;
    if (second == 0u) {
        ctx.gpr[2] = call_set(rt, ctx, 0x089382B0u, {self, index, out}) & 0xFFu;
    } else {
        ctx.gpr[2] = second;
        set_byte(rt, out, first);
    }
}
// Sets the vtable 0x08CC67E8 at self, destroys the object at self+4 (0x08938E48) when there is one, then tail-calls 0x0893A068 with self+0x28.
void func_089385F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        const u32 member = word(rt, self + 4u);
        ctx.gpr[2] = 0x08CC67E8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[3] = member;
        if (member != 0u) {
            ctx.gpr[4] = member;
            call_here(rt, ctx, 0x08938E48u);
        }
    }
    tail_call(ctx, 0x0893A068u, {self + 0x28u});
}
void func_08938940(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x1F0u); G[17] = G[6]; G[6] = frame.at(0u); G[16] = G[4]; call_here(rt, ctx, 0x08938428u); G[4] = G[16]; G[5] = frame.at(0u); G[6] = G[17]; call_here(rt, ctx, 0x08938808u); } G[16] = s0; G[17] = s1; }
// Sets the vtable 0x08CC67F8 at self, constructs the sub-object at self+0xA0 (0x08939FA4), clears self+4, self+0x1C and the byte at self+0x20,
// then tail-calls 0x08938E50 with self.
void func_08938EAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        ctx.gpr[2] = 0x08CC67F8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self + 0xA0u;
        call_here(rt, ctx, 0x08939FA4u);
        put(rt, self + 4u, 0u);
        put(rt, self + 0x1Cu, 0u);
        set_byte(rt, self + 0x20u, 0u);
    }
    tail_call(ctx, 0x08938E50u, {self});
}
// Sets the vtable 0x08CC67F8 at self, calls 0x08938F18(self) and 0x08938F50(self) and 0x0893A068(self+0xA0), then tail-calls 0x08B64654 with self.
void func_08938F88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        ctx.gpr[2] = 0x08CC67F8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08938F18u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08938F50u);
        ctx.gpr[4] = self + 0xA0u;
        call_here(rt, ctx, 0x0893A068u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// Like 0x089383E4 with the table at self+0x10: a byte pair indexed by a1 * 2; a zero second byte calls 0x0893923C (result as a byte),
// otherwise the first byte is stored through a2 and the second is returned.
void func_08939370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = word(rt, self + 0x10u) + ((index & 0xFFu) << 1);
    const u32 first = byte_at(rt, entry);
    const u32 second = byte_at(rt, entry + 1u);
    ctx.gpr[3] = first;
    if (second == 0u) {
        ctx.gpr[2] = call_set(rt, ctx, 0x0893923Cu, {self, index, out}) & 0xFFu;
    } else {
        ctx.gpr[2] = second;
        set_byte(rt, out, first);
    }
}
// Same selection as 0x089398DC, but returns the word at +4 of the entry (or of the word that 0x08938EF0 returns).
void func_08939898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 info = word(rt, self + 4u);
    const u32 kind = word(rt, info + 8u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = kind;
    ctx.gpr[8] = index << 3;
    if (kind != 1u) {
        const u32 entry = call_set(rt, ctx, 0x08938EF0u, {self, index, info});
        ctx.gpr[2] = word(rt, entry + 4u);
    } else {
        ctx.gpr[2] = word(rt, (index << 3) + word(rt, self + 8u) + 4u);
    }
}
// Table lookup: the word at 0x08 of the object at self+4 selects the path. When it is 1, returns the word at (self+8 table) + (a1 * 8); otherwise
// calls 0x08938EF0 and returns the word that its result points to.
void func_089398DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 info = word(rt, self + 4u);
    const u32 kind = word(rt, info + 8u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = kind;
    ctx.gpr[8] = index << 3;
    if (kind != 1u) {
        const u32 entry = call_set(rt, ctx, 0x08938EF0u, {self, index, info});
        ctx.gpr[2] = word(rt, entry);
    } else {
        ctx.gpr[2] = word(rt, (index << 3) + word(rt, self + 8u));
    }
}
void func_0893B9C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 high = ctx.gpr[4];
    const u32 low = ctx.gpr[5];
    const u32 low_value = byte_at(rt, low);
    const u32 high_value = byte_at(rt, high);
    ctx.gpr[2] = 0xFFu;
    if (high_value < low_value) return;
    if (high_value != 0xFFu) {
        set_byte(rt, low, high_value + 1u);
        return;
    }
    const u32 result = low_value - 1u;
    set_byte(rt, high, result);
    ctx.gpr[2] = result;
}
// Leaf: f0 = f12 * factor, where factor is 49.0 when the int in a0 is below 101, else 0x47BA6236 / (float)a0 capped at 49.0.
void func_089479EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const s32 count = static_cast<s32>(ctx.gpr[4]);
    float factor = 49.0f;
    if (count >= 101) {
        factor = std::bit_cast<float>(0x47BA6236u) / static_cast<float>(count);
        if (49.0f < factor) factor = 49.0f;
    }
    ctx.fpr[0] = psp_mul(factor, ctx.fpr[12]);
}
// Calls 0x0894A520 on self, then stores (f(+0x6DC) * f(+0x6F8) * 4.0) / f0 at +0x6C0 of the object at self+8 (its float results live there).
void func_0894A5BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        const u32 owner = word(rt, self + 8u);
        ctx.gpr[16] = owner;
        call_here(rt, ctx, 0x0894A520u);
        ctx.fpr[3] = 4.0f;
        ctx.fpr[1] = float_at(rt, owner + 0x6DCu);
        ctx.fpr[2] = float_at(rt, owner + 0x6F8u);
        ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[2]);
        ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[3]);
        ctx.fpr[1] = ctx.fpr[1] / ctx.fpr[0];
        put(rt, owner + 0x6C0u, bits_of(ctx.fpr[1]));
    }
}
void func_08957AD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0xCu); ctx.fpr[1] = ctx.fpr[12]; ctx.fpr[0] = 0.0f; ctx.fpr[12] = float_at(rt, G[2] + 0x1410u); const bool low = ctx.fpr[1] <= ctx.fpr[12]; ctx.fpr[2] = float_at(rt, G[2] + 0x1414u); if (low) return; const bool high = ctx.fpr[2] <= ctx.fpr[1]; G[1] = 0x3F800000u; ctx.fpr[0] = 1.0f; ctx.fpr[2] = ctx.fpr[2] - ctx.fpr[12]; ctx.fpr[12] = ctx.fpr[1] - ctx.fpr[12]; if (high) return; ctx.fpr[0] = ctx.fpr[12] / ctx.fpr[2]; }
// Sets the vtable 0x08CC6970 at self, destroys the object at self+0x20 (0x08A5B930) when there is one, then tail-calls 0x089BA380 with self.
void func_08965A80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        const u32 member = word(rt, self + 0x20u);
        ctx.gpr[2] = 0x08CC6970u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[3] = member;
        if (member != 0u) {
            ctx.gpr[4] = member;
            call_here(rt, ctx, 0x08A5B930u);
        }
    }
    tail_call(ctx, 0x089BA380u, {self});
}
// Returns 1 when 0x08966168(self) is nonzero, else 1 when 0x08965CE8(self) is nonzero, else 0 (the flag is left in both v0 and v1).
void func_08966174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 found = 1u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        call_here(rt, ctx, 0x08966168u);
        if (ctx.gpr[2] == 0u) {
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x08965CE8u);
            found = ctx.gpr[2] != 0u ? 1u : 0u;
        }
    }
    ctx.gpr[2] = found;
    ctx.gpr[3] = found;
}
// Unless a1 is the slot itself (self+0x100), calls 0x089641C4(slot, a1) and then copies the word at a1+0x10 into slot+0x10.
void func_089899A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        const u32 slot = self + 0x100u;
        ctx.gpr[16] = slot;
        ctx.gpr[17] = ctx.gpr[5];
        ctx.gpr[4] = slot;
        if (ctx.gpr[5] != slot) {
            call_here(rt, ctx, 0x089641C4u);
            ctx.gpr[3] = word(rt, ctx.gpr[17] + 0x10u);
            put(rt, slot + 0x10u, ctx.gpr[3]);
        }
    }
}
// Calls 0x089FF16C(self), then installs the vtables 0x08CCC310 at self and 0x08CCC4F0 at self+0x38 and clears the words at self+0x9C and self+0xA0.
// Returns with v0 = 0x08CCC310 and v1 = 0x08CCC4F0.
void func_08991B54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        call_here(rt, ctx, 0x089FF16Cu);
    }
    put(rt, self, 0x08CCC310u);
    put(rt, self + 0x38u, 0x08CCC4F0u);
    put(rt, self + 0xA0u, 0u);
    put(rt, self + 0x9Cu, 0u);
    ctx.gpr[2] = 0x08CCC310u;
    ctx.gpr[3] = 0x08CCC4F0u;
}
void func_089B4D94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCB198u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CCB3D4u; G[4] += 0x22Cu; put(rt, G[16] + 0x38u, G[2]); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x089E2430u); }
// Calls 0x089BB804(self), installs the vtables 0x08CCA7C8 at self and 0x08CCA978 at self+0x38, then tail-calls 0x089B883C with a0 = self+0x64 and a1 = self.
void func_089B932C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        call_here(rt, ctx, 0x089BB804u);
        put(rt, self, 0x08CCA7C8u);
        put(rt, self + 0x38u, 0x08CCA978u);
    }
    tail_call(ctx, 0x089B883Cu, {self + 0x64u, self});
}
// Installs the vtables 0x08CCA7C8 at self and 0x08CCA978 at self+0x38, calls 0x089B8884(self+0x64), then tail-calls 0x089BBAC8 with self.
void func_089B994C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[16] = self;
        put(rt, self, 0x08CCA7C8u);
        ctx.gpr[2] = 0x08CCA978u;
        put(rt, self + 0x38u, ctx.gpr[2]);
        ctx.gpr[4] = self + 0x64u;
        call_here(rt, ctx, 0x089B8884u);
    }
    tail_call(ctx, 0x089BBAC8u, {self});
}
void func_089DA90C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 sub = ctx.gpr[4] + 0x170u;
    const u32 src = ctx.gpr[5];
    ctx.gpr[4] = sub;
    if (src != sub) {
        call_here(rt, ctx, 0x089641C4u);
        ctx.gpr[3] = word(rt, src + 0x10u);
        put(rt, sub + 0x10u, ctx.gpr[3]);
    }
}
// func_089DA90C with other constants:
void func_08C0810C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 sub = ctx.gpr[4] + 0x1C0u;
    const u32 src = ctx.gpr[5];
    ctx.gpr[4] = sub;
    if (src != sub) {
        call_here(rt, ctx, 0x089641C4u);
        ctx.gpr[3] = word(rt, src + 0x10u);
        put(rt, sub + 0x10u, ctx.gpr[3]);
    }
}
void func_089DB588(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 sub = ctx.gpr[4] + 0x190u;
    const u32 src = ctx.gpr[5];
    ctx.gpr[4] = sub;
    if (src != sub) {
        call_here(rt, ctx, 0x089641C4u);
        ctx.gpr[3] = word(rt, src + 0x10u);
        put(rt, sub + 0x10u, ctx.gpr[3]);
    }
}
void func_089F51E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    call_here(rt, ctx, 0x089E4AECu);
    ctx.gpr[2] = 0x08CCFB80u;
    put(rt, self, ctx.gpr[2]);
    ctx.gpr[3] = word(rt, src + 0x14Cu);
    put(rt, self + 0x20u, ctx.gpr[3]);
}
void func_089FFDA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CC73A8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[2] = 0x08CC7588u;
        ctx.gpr[4] = self + 0x78u;
        put(rt, self + 0x38u, ctx.gpr[2]);
        call_here(rt, ctx, 0x089B8884u);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08A101F8u);
}
void func_08A0761C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[1] = 1.0f;
    ctx.fpr[0] = float_at(rt, self + 0x16Cu);
    u32 both = 1u;
    if (!(ctx.fpr[0] == ctx.fpr[1])) {
        both = 0u;
    } else {
        ctx.fpr[0] = float_at(rt, self + 0x18Cu);
        if (!(ctx.fpr[0] == ctx.fpr[1])) both = 0u;
    }
    ctx.gpr[3] = both;
    ctx.gpr[2] = ins(word(rt, self + 0x1A0u), ctx.gpr[3], 4u);
    put(rt, self + 0x1A0u, ctx.gpr[2]);
}
void func_08A18088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[3] = word(rt, word(rt, ctx.gpr[4]));
    ctx.gpr[2] = third;
    ctx.gpr[4] = first;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    ctx.gpr[9] = fourth;
    ctx.gpr[10] = first;
    if (ctx.gpr[3] != 0u) {
        ctx.gpr[8] = third;
    } else {
        ctx.gpr[7] = third;
        ctx.gpr[8] = fourth;
    }
    jump(ctx, 0x0896A35Cu);
}
// Stores the word at src+0x10 into the sub-object at self+0x170 (src = a1), after the callee 0x089641C4 on that sub-object when src is not it. a0 ends as the sub-object.
// Same as 0x089DA90C with the sub-object at self+0x190.
// Calls 0x089E4AEC on self (a0 unchanged), stores vtable 0x08CCFB80 at self and copies the word at src+0x14C (a1) to self+0x20.
// Stores vtable 0x08CC73A8 at self, sets self+0x38 to 0x08CC7588, calls 0x089B8884 on self+0x78, then tail-calls 0x08A101F8.
// Sets bit 4 of the word at self+0x1A0 to 1 when the floats at self+0x16C and self+0x18C both equal 1.0 (at and f1 hold 1.0, as in the original), else to 0.
// Tail call to 0x0896A35C. Arguments: a0 = a1, a1 = a2 = 0, a2 = 0; the word at *(*a0) picks the rest: non-zero keeps a3 and sets t0 = a2, zero sets a3 = a2 and t0 = a3. v0 = a2, v1 = *(*a0).
void func_08A19020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[5] = G[6]; G[16] = G[4] + 0x14u; G[4] = frame.at(0u); call_here(rt, ctx, 0x089BB3A8u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_08A1F130(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4], frame.at(0x0u), 0x08A85B1Cu, 0u);
}
// Calls 0x08A76ACC on self, then sets self's vtable to 0x08CD0808, its float at +0x1C to 1.0 and the words at +0x14 and +0x18 to 0.
void func_08A21550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A76ACCu);
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[0] = 1.0f;
    ctx.gpr[2] = 0x08CD0808u;
    put(rt, self + 0x1Cu, ctx.gpr[1]);
    put(rt, self, ctx.gpr[2]);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
}
void func_08A215F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[17] = G[4]; call_here(rt, ctx, 0x08A2159Cu); G[4] = G[16]; G[5] = 1u; call_here(rt, ctx, 0x08ABC318u); put(rt, G[17] + 0x14u, G[2]); G[2] = G[2] != 0u ? 1u : 0u; } G[16] = s0; G[17] = s1; }
// Stores vtable 0x08CD0808 at self, calls 0x08A2159C and 0x08A780B0 on self, then tail-calls 0x08A5BC54 with a1 = 0x20, a2 = 4.
void func_08A21AB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CD0808u;
        put(rt, self, ctx.gpr[2]);
        call_here(rt, ctx, 0x08A2159Cu);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
        ctx.gpr[4] = self;
    }
    ctx.gpr[5] = 0x20u;
    ctx.gpr[6] = 4u;
    jump(ctx, 0x08A5BC54u);
}
// If the pointer at self+0x6C is set: calls 0x08AB9144 on self (a1 = a2 = 0), then 0x08B35254 on that pointer, and clears +0x6C.
void func_08A237A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    ctx.gpr[2] = word(rt, self + 0x6Cu);
    if (ctx.gpr[2] != 0u) {
        call_here(rt, ctx, 0x08AB9144u);
        ctx.gpr[4] = word(rt, self + 0x6Cu);
        call_here(rt, ctx, 0x08B35254u);
        put(rt, self + 0x6Cu, 0u);
    }
}
void func_08A2741C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4], frame.at(0x0u), 0x08A97A6Cu, 0u);
}
void func_08A29A94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4], frame.at(0x0u), 0x08A85B1Cu, 1u);
}
void func_08A29AD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4], frame.at(0x0u), 0x08A85B1Cu, 0u);
}
void func_08A30D18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4], frame.at(0x0u), 0x08A97A6Cu, 0u);
}
void func_08A30EE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4], frame.at(0x0u), 0x08A97A6Cu, 0u);
}
void func_08A31AC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4], frame.at(0x0u), 0x08A85B1Cu, 0u);
}
// Stores vtable 0x08CBB9A0 at self, calls 0x08A3A6FC on self, releases self+0x34 and self+0x30 (0x08A5B9EC), then tail-calls 0x08A780B0 on self.
void func_08A3AEA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CBB9A0u;
        put(rt, self, ctx.gpr[2]);
        call_here(rt, ctx, 0x08A3A6FCu);
        ctx.gpr[4] = self + 0x34u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self + 0x30u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08A780B0u);
}
// Calls 0x08A76ACC on self, stores vtable 0x08CD1190 at self, then tail-calls 0x08B215B8 on the sub-object at self+0x18 with a1..t0 = 0.
void func_08A3EB94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08A76ACCu);
        ctx.gpr[2] = 0x08CD1190u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self + 0x18u;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 0u;
        ctx.gpr[8] = 0u;
    }
    jump(ctx, 0x08B215B8u);
}
// Walks the table at 0x08CDF574 (count at 0x08CDF56C, 6-byte records): each record's halfword at +0 gets the running sum, and the sum grows by the difference of the two halfwords before it. With count <= 0 only v0 and a3 change.
void func_08A4F4D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[7] = word(rt, 0x08CDF56Cu);
    ctx.gpr[2] = high_half(0x08CDF574u);
    const s32 count = static_cast<s32>(ctx.gpr[7]);
    if (count <= 0) return;
    u32 entry = 0x08CDF574u;
    u32 sum = 0u;
    u32 done = 0u;
    u32 diff = 0u;
    u32 prev = 0u;
    do {
        diff = static_cast<u32>(load16(entry - 2u));
        prev = static_cast<u32>(load16(entry - 4u));
        done += 1u;
        set_half(rt, entry, sum);
        diff -= prev;
        sum += diff;
        entry += 6u;
    } while (done != ctx.gpr[7]);
    ctx.gpr[2] = diff;
    ctx.gpr[3] = prev;
    ctx.gpr[4] = entry;
    ctx.gpr[5] = done;
    ctx.gpr[6] = sum;
}
void func_08A50CB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, 0x08CF68E8u); { GuestFrame frame(ctx, 0x10u); G[4] = word(rt, G[3] + 0x6Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08B56940u); G[4] = 0x8002u; call_here(rt, ctx, 0x08B54FB8u); G[4] = 2u; call_here(rt, ctx, 0x08B54FB8u); G[4] = 0x6Du; } jump(ctx, 0x08B58874u); }
// Calls 0x08B71CE0 on the word at self+0x14; then, when that word is negative, calls 0x08B71328 with the results (a0 = v0, a1 = v1), a2 = 0 and a3 = 0x41F00000.
void func_08A5F5A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[4] = value;
    call_here(rt, ctx, 0x08B71CE0u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0x41F00000u;
    if (static_cast<s32>(value) < 0) call_here(rt, ctx, 0x08B71328u);
}
// Same as 0x08A5F5A0 with the signed byte at self+0x14 as the argument and a3 = 0x40700000.
void func_08A97534(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 value = sext(byte_at(rt, ctx.gpr[4] + 0x14u), 8u);
    ctx.gpr[4] = value;
    call_here(rt, ctx, 0x08B71CE0u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0x40700000u;
    if (static_cast<s32>(value) < 0) call_here(rt, ctx, 0x08B71328u);
}
void func_08A6D290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_then_vtable(rt, ctx, 0x08A76ACCu, 0x08CB7328u);
    }
    tail_call(ctx, 0x08B88F44u, {self + 0x14u, argument});
}
void func_08A73420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    convert_through_slot(rt, ctx, frame.at(0x0u), 0x08A7334Cu, sign16(load16(ctx.gpr[5] + 0x14u)));
}
void func_08A744AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_then_vtable(rt, ctx, 0x08A725A0u, 0x08CD3A18u);
    }
    tail_call(ctx, 0x08A76ABCu, {self + 0x14u, argument});
}
void func_08A74A08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_then_vtable(rt, ctx, 0x08A80214u, 0x08CD3A58u);
    }
    tail_call(ctx, 0x08A90480u, {self + 0x14u, argument});
}
void func_08A74EBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_then_vtable(rt, ctx, 0x08A86BDCu, 0x08CD3AA0u);
    }
    tail_call(ctx, 0x08A90480u, {self + 0x14u, argument});
}
void func_08A7B500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_then_vtable(rt, ctx, 0x08A5D5A0u, 0x08CD40C8u);
    }
    tail_call(ctx, 0x08A7C0F0u, {self + 0x14u, argument});
}
void func_08A7B604(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4] + 0x14u, frame.at(0x0u), 0x08A7C3A4u, ctx.gpr[6]);
}
// func_08A7B604 with other constants:
void func_08A91E1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4] + 0x14u, frame.at(0x0u), 0x08A92548u, ctx.gpr[6]);
}
// Calls 0x08A87EEC with f12 = the float at self+0x14 and a slot at sp; when the out pointer (a1) is not the slot, copies the slot into a1 and calls 0x08A5BAD8; then releases the slot (0x08A5B9EC).
void func_08A887F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0u);
    ctx.fpr[12] = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A87EECu);
    ctx.gpr[4] = out;
    if (out != slot) {
        ctx.gpr[5] = word(rt, slot);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Calls the function in slot 0x120 of *self (jalr), then 0x08B0C56C on self+0x20; returns v0 minus (word(self+0x13C) - word(self+0x140)).
void func_08A88D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x120u);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = method;
    call_set(rt, ctx, method, {self});
    const u32 total = call_set(rt, ctx, 0x08B0C56Cu, {self + 0x20u});
    const u32 subtrahend = word(rt, self + 0x140u);
    const u32 used = word(rt, self + 0x13Cu) - subtrahend;
    ctx.gpr[4] = subtrahend;
    ctx.gpr[3] = used;
    ctx.gpr[2] = total - used;
}
// Calls the function in slot 0x120 of *self (jalr), then 0x08B0C778 on self+0x20; sets self+0x14 to 2 and clears self+0x13C and self+0x140.
void func_08A88DA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = word(rt, self);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x120u);
    call_here(rt, ctx, ctx.gpr[3]);
    ctx.gpr[4] = self + 0x20u;
    call_here(rt, ctx, 0x08B0C778u);
    ctx.gpr[3] = 2u;
    put(rt, self + 0x14u, 2u);
    put(rt, self + 0x140u, 0u);
    put(rt, self + 0x13Cu, 0u);
}
void func_08A89528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4], frame.at(0x0u), 0x08A894C8u, 0u);
}
void func_08A89D64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_then_vtable(rt, ctx, 0x08A76ACCu, 0x08CB7218u);
    }
    tail_call(ctx, 0x08B88F44u, {self + 0x14u, argument});
}
void func_08A919F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_then_vtable(rt, ctx, 0x08A5D5A0u, 0x08CD43D8u);
    }
    tail_call(ctx, 0x08A92500u, {self + 0x14u, argument});
}
// Takes the object at self+0x1C (when it is null, releases the default 0x08CB208C through 0x08A5BB7C), then tail-jumps to its slot 0xD8 with a0 = the object.
void func_08A939B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, ctx.gpr[4] + 0x1Cu);
        ctx.gpr[4] = 0x08CB208Cu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[4] = object;
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xD8u);
        target = ctx.gpr[2];
    }
    ctx.gpr[25] = target;
    jump(ctx, target);
}
// Stores vtable 0x08CD3B28 at self, calls 0x08A93704 on self, releases self+0x20 and self+0x1C (0x08A5B9EC), then tail-calls 0x08A72308.
void func_08A942A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CD3B28u;
        put(rt, self, ctx.gpr[2]);
        call_here(rt, ctx, 0x08A93704u);
        ctx.gpr[4] = self + 0x20u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self + 0x1Cu;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08A72308u);
}
void func_08A955F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    assign_from_holder(rt, ctx, ctx.gpr[4], frame.at(0x0u), 0x08A951B8u, 0u);
}
void func_08A95680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CBE0E0u;
        ctx.gpr[3] = word(rt, self + 0x14u);
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = ctx.gpr[3];
        if (ctx.gpr[3] != 0u) call_here(rt, ctx, 0x08B35254u);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08A780B0u);
}
// Constructor: the base constructor, then the vtable at +0, +0x14 / +0x18 / +0x1C cleared and the byte at +0x20 cleared.
void func_08A98A2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        call(rt, ctx, 0x08A76ACCu, {self});
        put(rt, self, 0x08CB7108u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x1Cu, 0u);
        put(rt, self + 0x18u, 0u);
        set_byte(rt, self + 0x20u, 0u);
    }
    ctx.gpr[2] = 0x08CB7108u;
    ctx.gpr[3] = self + 0x14u;
}
// Constructor: the base constructor with the same argument, then the vtable at +0, the given value at +0x20 and +0x24 cleared.
void func_08A9E138(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        call(rt, ctx, 0x08A9E820u, {self});
        put(rt, self, 0x08CD48E0u);
        put(rt, self + 0x20u, value);
        put(rt, self + 0x24u, 0u);
    }
    ctx.gpr[2] = 0x08CD48E0u;
}
// Stores vtable 0x08CBE0E0 at self, calls 0x08B35254 on the pointer at self+0x14 when it is set, then tail-calls 0x08A780B0 on self.
void func_08AA2028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    convert_through_slot(rt, ctx, frame.at(0x0u), 0x08A7334Cu, sign16(ctx.gpr[5]));
}
void func_08AA206C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    convert_through_slot(rt, ctx, frame.at(0x0u), 0x08A960C0u, sign8(ctx.gpr[5]));
}
// Destroys the object at +0 (asserting it is there), then tail-calls its virtual at vtable + 0x58 with it.
void func_08AA2854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4] + 0x0u); G[4] = 0x08CB2B50u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[4] = G[16]; G[5] = word(rt, G[2] + 0x58u); G[25] = G[5]; } G[16] = s0; jump(ctx, G[25]); }
// Calls the virtual at vtable + 0x48 of the object at +0 (asserting it is there) with the object as argument.
void func_08AA2964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4]);
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[4] = 0x08CB2B50u; // the assert's message, set in the branch delay slot
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0x48u), {object});
    }
}
void func_08AA29A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4] + 0x0u); G[4] = 0x08CB2B50u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[16] = s0; }
void func_08AA29EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4] + 0x0u); G[4] = 0x08CB2B50u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x40u); G[25] = G[2]; } G[16] = s0; jump(ctx, G[25]); }
void func_08AA2B88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    convert_through_slot(rt, ctx, frame.at(0x0u), 0x08AB19B0u, ctx.gpr[5] & 0xFFu);
}
void func_08AA2BCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    convert_through_slot(rt, ctx, frame.at(0x0u), 0x08AB022Cu, ctx.gpr[5] & 0xFFFFu);
}
void func_08AAE2D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CDFA60u; G[6] = frame.at(0u); G[16] = G[4]; G[2] = (word(rt, G[5] + 0x14u) << 2) + G[3]; G[5] = word(rt, G[2]); call_here(rt, ctx, 0x08B85EB8u); G[2] = G[16]; } G[16] = s0; }
// Looks the signed half at +0x14 up through 0x08B71CE0 and hands its 64-bit result to 0x08B71328 when the half is negative.
void func_08AAFD80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(sext(load16(ctx.gpr[4] + 0x14u), 16u));
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[4] = static_cast<u32>(index);
        call_here(rt, ctx, 0x08B71CE0u);
        const u32 low = ctx.gpr[2];
        const u32 high = ctx.gpr[3];
        ctx.gpr[4] = low;
        ctx.gpr[5] = high;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 0x40F00000u; // 7.5, set in the branch delay slot
        if (index < 0) call_here(rt, ctx, 0x08B71328u);
    }
}
// The same through the signed byte at +0x14, with 3.75 in a3 instead of 7.5.
void func_08AB1504(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(sext(load8(ctx.gpr[4] + 0x14u), 8u));
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[4] = static_cast<u32>(index);
        call_here(rt, ctx, 0x08B71CE0u);
        const u32 low = ctx.gpr[2];
        const u32 high = ctx.gpr[3];
        ctx.gpr[4] = low;
        ctx.gpr[5] = high;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 0x40700000u; // 3.75, set in the branch delay slot
        if (index < 0) call_here(rt, ctx, 0x08B71328u);
    }
}
void func_08AB0300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    convert_through_slot(rt, ctx, frame.at(0x0u), 0x08AB022Cu, load16(ctx.gpr[5] + 0x14u));
}
void func_08AB1A84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    convert_through_slot(rt, ctx, frame.at(0x0u), 0x08AB19B0u, byte_at(rt, ctx.gpr[5] + 0x14u));
}
void func_08AB3E04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] += 0x24u; G[16] = G[5]; call_here(rt, ctx, 0x08B855E0u); G[4] = G[17] + 0x14u; G[5] = word(rt, G[16]); call_here(rt, ctx, 0x08B1EA48u); G[2] &= 0xFFu; } G[16] = s0; G[17] = s1; }
// Runs 0x08C3C654(self), then stores a3 at +0x10 and a2 at +0xC.
void func_08ABFC48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    call(rt, ctx, 0x08C3C654u, {self});
    put(rt, self + 0x10u, second);
    put(rt, self + 0xCu, first);
}
void func_08AC2460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[4] + 0x14u); G[18] = word(rt, G[2] + 0xCu); call_here(rt, ctx, 0x08AC26BCu); G[5] = G[2]; G[4] = G[16]; G[25] = G[18]; } G[16] = s0; G[18] = s2; jump(ctx, G[25]); }
// Releases the object at +0 when the flag byte at +4 says there is one (marking +5, clearing +4 and +0); answers 1.
void func_08AC322C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        if (byte_at(rt, self + 4u) != 0u) {
            const u32 object = word(rt, self);
            ctx.gpr[2] = 1u; // the byte stored at +5
            set_byte(rt, self + 5u, 1u);
            set_byte(rt, self + 4u, 0u);
            call(rt, ctx, 0x08B1B99Cu, {object});
            put(rt, self, 0u);
        }
        ctx.gpr[2] = 1u;
    }
}
// Destructor: vtable at 0, destroys the member at +8, swaps in the second vtable, then tail-calls the base destructor.
void func_08AC43FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        put(rt, self, 0x08CD6690u);
        call(rt, ctx, 0x08B0C808u, {self + 8u});
        put(rt, self, 0x08CD6718u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// Answers 1 when the object at +0 is there and its count at +4 is below what 0x08ACA3B0 returns for it; the null path
// answers 0x80001002.
void func_08ACA3F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 below = 0x80001002u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        const u32 object = word(rt, self);
        if (object != 0u) {
            const u32 limit = call(rt, ctx, 0x08ACA3B0u, {object});
            below = word(rt, self + 4u) < limit ? 1u : 0u;
        }
    }
    ctx.gpr[2] = below;
}
// Copies the 0x44 bytes at a1 to a0 + 0x60 (four words per turn, then the last one); answers that last word.
void func_08ACB788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = ctx.gpr[5] + 0x40u;
    u32 source = ctx.gpr[5];
    u32 destination = ctx.gpr[4] + 0x60u;
    do {
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 third = word(rt, source + 8u);
        const u32 fourth = word(rt, source + 0xCu);
        put(rt, destination, first);
        source += 0x10u;
        destination += 0x10u;
        put(rt, destination - 0xCu, second);
        put(rt, destination - 8u, third);
        put(rt, destination - 4u, fourth);
    } while (source != end);
    const u32 last = word(rt, source);
    put(rt, destination, last);
    ctx.gpr[2] = last;
}
// Calls the object's helper at 0x08AD5358, then, when the flag byte at +0xC is set, releases the pointer at +0x4 and
// clears the flag and the two words beside it.
void func_08AD5394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AD5358u, {self});
        ctx.gpr[16] = self;
        const u32 owned = byte_at(rt, self + 0xCu);
        ctx.gpr[2] = owned;
        if (owned != 0u) {
            call(rt, ctx, 0x08B35254u, {word(rt, self + 4u)});
            set_byte(rt, self + 0xCu, 0u);
            put(rt, self + 8u, 0u);
            put(rt, self + 4u, 0u);
        }
    }
    ctx.gpr[16] = saved_s0;
}
// Releases what two calls on the object yield, releases the pointer at +0x20 when set, then tail-calls 0x08C3E128 with
// the object.
void func_08AD690C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        const u32 handle = call(rt, ctx, 0x08B2B6F4u, {self});
        call(rt, ctx, 0x08B35254u, {handle});
        const u32 extra = word(rt, self + 0x20u);
        ctx.gpr[2] = extra;
        if (extra != 0u) call(rt, ctx, 0x08B64654u, {extra});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08C3E128u, {self});
}
// Bounded string copy: at most count-1 characters of src into dst, stopping at the first zero byte, then a terminator.
void func_08AD89EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    const s32 limit = static_cast<s32>(ctx.gpr[6]) - 1;
    u32 copied = 0u;
    u32 character = byte_at(rt, src);
    ctx.gpr[2] = character;
    if (character != 0u && limit > 0) {
        for (;;) {
            set_byte(rt, dst + copied, character);
            ++copied;
            character = byte_at(rt, src + copied);
            ctx.gpr[2] = character;
            if (character == 0u || static_cast<s32>(copied) >= limit) break;
        }
    }
    set_byte(rt, dst + copied, 0u);
}
// Looks a record up through a call and returns the smaller of its two gaps (+0x2C minus +0x38, +0x2C minus +0x40),
// compared signed; 0 when the lookup finds nothing.
void func_08ADAAC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 record;
    {
        GuestFrame frame(ctx, 0x10u);
        record = call(rt, ctx, 0x08AD9E74u, {ctx.gpr[4], 0x08C90CB4u});
    }
    ctx.gpr[2] = record;
    if (record == 0u) return;
    const u32 base = word(rt, record + 0x2Cu);
    const u32 first = base - word(rt, record + 0x38u);
    const u32 second = base - word(rt, record + 0x40u);
    ctx.gpr[2] = static_cast<s32>(second) < static_cast<s32>(first) ? second : first;
}
// Shifts the argument registers down (a2 = a1, a3 = a2, t0 = a3, t2 = t0, t3 = t1), zeroes a1 and t1, puts -1 on the
// stack, and calls the callee with all eight argument registers set.
void func_08AED98C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 arg0 = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];
    const u32 arg4 = ctx.gpr[8];
    const u32 arg5 = ctx.gpr[9];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 0xFFFFFFFFu);
    call(rt, ctx, 0x08AED688u, {arg0, 0u, arg1, arg2, arg3, 0u, arg4, arg5});
}
void func_08AF322C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = -2.0f; ctx.fpr[15] = psp_mul(ctx.fpr[15], ctx.fpr[0]); ctx.fpr[13] = psp_mul(ctx.fpr[13], ctx.fpr[0]); ctx.fpr[12] = ctx.fpr[12] + ctx.fpr[12]; ctx.fpr[14] = ctx.fpr[14] + ctx.fpr[14]; G[1] = 0x3F800000u; ctx.fpr[0] = 1.0f; ctx.fpr[15] = ctx.fpr[15] + ctx.fpr[0]; ctx.fpr[12] = ctx.fpr[12] - ctx.fpr[0]; ctx.fpr[13] = ctx.fpr[13] + ctx.fpr[0]; ctx.fpr[14] = ctx.fpr[14] - ctx.fpr[0]; put(rt, G[4] + 0x10u, bits_of(ctx.fpr[15])); put(rt, G[4] + 4u, bits_of(ctx.fpr[12])); put(rt, G[4] + 8u, bits_of(ctx.fpr[13])); put(rt, G[4] + 0xCu, bits_of(ctx.fpr[14])); }
// Releases the object the argument's first word points to (its +0x10 part first), then tail-calls 0x08B64654 with it;
// nothing when that word is null.
void func_08B088AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 object = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = object;
    if (object == 0u) return;
    ctx.gpr[16] = object;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B09290u, {object + 0x10u});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B64654u, {object});
}
// Allocates 0x1AC bytes, constructs the result's +0x10 part, stores the result in the out pointer at a0, then
// tail-calls 0x08B08AE0 with it.
void func_08B08B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 out = ctx.gpr[4];
    u32 block;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[17] = out;
        block = call(rt, ctx, 0x08B62344u, {0x1ACu});
        ctx.gpr[16] = block;
        call(rt, ctx, 0x08B09F98u, {block + 0x10u});
        put(rt, out, block);
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    tail_call(ctx, 0x08B08AE0u, {out});
}
// Clears 0x10 bytes at the object, then tail-calls with the same object, the second argument and 0x10.
void func_08B09660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[17] = argument;
        ctx.gpr[16] = self;
        call(rt, ctx, 0x08B36018u, {self, 0u, 0x10u});
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    tail_call(ctx, 0x08B7C830u, {self, argument, 0x10u});
}
// Installs the vtable, calls 0x08B0C778, releases the part at +0x20 and calls 0x08B0C1D8, then tail-calls 0x08B64654
// with the object.
void func_08B0C7C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD7B80u);
        call(rt, ctx, 0x08B0C778u, {self});
        call(rt, ctx, 0x08B0DDF0u, {self + 0x20u});
        call(rt, ctx, 0x08B0C1D8u, {self});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B64654u, {self});
}
// Installs both vtables, releases the part at +0xF8, then tail-calls 0x08B0DDDC with the object.
void func_08B0E8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD7C68u);
        put(rt, self + 0xF8u, 0x08CD7C98u);
        call(rt, ctx, 0x08B1FD74u, {self + 0xF8u});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B0DDDCu, {self});
}
// Installs both vtables, releases the part at +0xF8, then tail-calls 0x08B0DDDC with the object.
void func_08B0E920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD7C68u);
        put(rt, self + 0xF8u, 0x08CD7C98u);
        call(rt, ctx, 0x08B1FD74u, {self + 0xF8u});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B0DDDCu, {self});
}
// Calls the object's virtual slot +8 (its vtable reached through +0x54) and, when that returns nonzero, hands the
// result to the tail call; the slot's own address is v0 as it enters the callee.
void func_08B106AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bool tail = false; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4] + 0x54u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[4] = G[2]; tail = G[2] != 0u; } } if (tail) jump(ctx, 0x08B0C290u); }
// Installs both vtables, releases the part at +0xA0, then tail-calls 0x08B11918 with the object.
void func_08B17CBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD91C8u);
        put(rt, self + 0xA0u, 0x08CD7C98u);
        call(rt, ctx, 0x08B1FD74u, {self + 0xA0u});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B11918u, {self});
}
// When the byte at +0x60 is set, clears it, calls 0x08B28C74, releases the pointer at +0x5C and clears it.
void func_08B19F60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        const u32 flag = byte_at(rt, self + 0x60u);
        ctx.gpr[2] = flag;
        if (flag != 0u) {
            set_byte(rt, self + 0x60u, 0u);
            call(rt, ctx, 0x08B28C74u, {self});
            call(rt, ctx, 0x08B1B99Cu, {word(rt, self + 0x5Cu)});
            put(rt, self + 0x5Cu, 0u);
        }
    }
    ctx.gpr[16] = saved_s0;
}
// Initialises the block's counters: a 0x411A limit at +0x48, mode 2 at +0, +4 and +0xC set to 1, the rest zeroed.
void func_08B1BB00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x48u, 0x411Au);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x44u, 0u);
    put(rt, self, 2u);
    put(rt, self + 0xCu, 1u);
    put(rt, self + 4u, 1u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    ctx.gpr[2] = 2u;
}
// func_08B1BB00 with other constants:
void func_08B1BABC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x48u, 0x411Au);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x44u, 0u);
    put(rt, self, 2u);
    put(rt, self + 0xCu, 1u);
    put(rt, self + 4u, 1u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    ctx.gpr[2] = 2u;
}
// Installs the vtable, calls 0x08B1C68C with the second argument and a2 = a3 = -1, calls 0x08B34DA0 on +0x4, then
// tail-calls 0x08B64654 with the object.
void func_08B1C764(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD9340u);
        call(rt, ctx, 0x08B1C68Cu, {self, argument, 0xFFFFFFFFu, 0xFFFFFFFFu});
        call(rt, ctx, 0x08B34DA0u, {self + 4u});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B64654u, {self});
}
// Installs both vtables, releases the part at +0x2C, then tail-calls 0x08B28DC4 on +0x4.
void func_08B22AF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD9588u);
        put(rt, self + 0x2Cu, 0x08CD95A0u);
        call(rt, ctx, 0x08B1FD74u, {self + 0x2Cu});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B28DC4u, {self + 4u});
}
void func_08B32350(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, 0x08CE0C88u); G[4] = G[3]; if (static_cast<std::int32_t>(G[3]) >= 0) call_here(rt, ctx, 0x08C7AF28u); call_here(rt, ctx, 0x08C7AF40u); call_here(rt, ctx, 0x08C7AF58u); G[4] = 0x08D690FCu; } jump(ctx, 0x08B2EE2Cu); }
// Installs a vtable, calls 0x08B3252C on the object and 0x08B31918 on +0x18, then installs the derived vtable; v0
// ends holding that last vtable.
void func_08B32994(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDA730u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B3252Cu); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08B31918u); G[2] = 0x08CDA7A8u; put(rt, G[16], G[2]); } G[16] = s0; }
// Clears two 0x320-byte blocks at the object and the two words at +0x640 and +0x644.
void func_08B3E8B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        call(rt, ctx, 0x08B36018u, {self, 0u, 0x320u});
        call(rt, ctx, 0x08B36018u, {self + 0x320u, 0u, 0x320u});
        put(rt, self + 0x644u, 0u);
        put(rt, self + 0x640u, 0u);
    }
    ctx.gpr[16] = saved_s0;
}
// Calls 0x08B3F838 on the object, then 0x08B3FA3C with the low half of a2, then tail-calls 0x08B3F7A8 with a1 = 2.
void func_08B3FF44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 raw = ctx.gpr[6];
    const u32 masked = raw & 0xFFFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = masked;
        call(rt, ctx, 0x08B3F838u, {self, argument, raw});
        call(rt, ctx, 0x08B3FA3Cu, {self, masked});
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    tail_call(ctx, 0x08B3F7A8u, {self, 2u});
}
// Releases the member at +0xCC when its +4 word is set, then clears +0xC8 when that is set; answers the old +0xC8.
void func_08B404C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        if (word(rt, self + 0xD0u) != 0u) call(rt, ctx, 0x08B2C4DCu, {self + 0xCCu});
        const u32 value = word(rt, self + 0xC8u);
        if (value != 0u) put(rt, self + 0xC8u, 0u);
        ctx.gpr[2] = value;
    }
}
// Destructor: vtable at 0, releases the member at 0, the one at +0x12C and the one at +0xCC, then tail-calls the base.
void func_08B44818(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        put(rt, self, 0x08CDA9A0u);
        call(rt, ctx, 0x08B404C8u, {self});
        call(rt, ctx, 0x08B28DC4u, {self + 0x12Cu});
        call(rt, ctx, 0x08B2C3BCu, {self + 0xCCu});
    }
    tail_call(ctx, 0x08B08420u, {self});
}
// Stores what 0x08B497A0 answers for `key` at +0 and answers 1 when that is below 0xE (unsigned); otherwise 0.
void func_08B49814(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    u32 found;
    u32 accepted = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        found = call(rt, ctx, 0x08B497A0u, {key});
        if (found < 0xEu) {
            put(rt, self, found);
            accepted = 1u;
        }
    }
    ctx.gpr[2] = accepted;
    ctx.gpr[3] = found;
}
// Two dot products against a2: a1.x * a2.x + a1.z * a2.y at a0 + 0, a1.y * a2.x + a1.w * a2.y at a0 + 4.
void func_08B4AC9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const float a2x = float_at(rt, second);
    const float a2y = float_at(rt, second + 4u);
    const float sum_x = psp_mul(float_at(rt, first), a2x);
    const float sum_z = psp_mul(float_at(rt, first + 8u), a2y);
    put(rt, out, bits_of(sum_x + sum_z));
    // The second row reads both vectors again, after the store above (out may be one of them).
    const float sum_w = psp_mul(float_at(rt, first + 0xCu), float_at(rt, second + 4u));
    const float sum_y = psp_mul(float_at(rt, first + 4u), float_at(rt, second));
    put(rt, out + 4u, bits_of(sum_y + sum_w));
}
// Unlinks the entry at a1[0] from the ring it names: the free-list byte at a1[0] takes the slot a3 (stored at a1[1] when
// it is 0xFF, else in the entry's +2 byte), and the entry for a3 gets a2 at +0, 0xFF at +2, the old byte at +3.
void func_08B59B38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = load8(G[5]); G[8] = (G[3] << 4) + G[4]; G[2] = 0xFFu; G[9] = G[7] & 0xFFu; if (G[3] == G[2]) store8(G[5] + 1u, G[9]); else store8(G[8] + 2u, G[9]); G[2] = (G[7] << 4) + G[4]; store8(G[2] + 3u, G[3]); G[3] = 0xFFFFFFFFu; store8(G[2], G[6]); store8(G[2] + 2u, G[3]); store8(G[5], G[9]); }
// The mirror of the unlink above through a1[1]: a3's slot goes to a1[0] when the byte is 0xFF, else to the entry's +3;
// the entry for a3 then gets a2 at +0, the old byte at +2 and 0xFF at +3.
void func_08B59B7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = load8(G[5] + 1u); G[3] = (G[8] << 4) + G[4]; G[2] = 0xFFu; G[9] = G[7] & 0xFFu; if (G[8] == G[2]) store8(G[5], G[9]); else store8(G[3] + 3u, G[9]); G[2] = (G[7] << 4) + G[4]; G[3] = 0xFFFFFFFFu; store8(G[2] + 3u, G[3]); store8(G[2], G[6]); store8(G[2] + 2u, G[8]); store8(G[5] + 1u, G[9]); }
// Constructor: the vtable at 0, whether a1 was non-zero as a flag at +4, then the value 0x08B5C230 returns at +8 (also v0).
void func_08B6475C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDC110u);
    put(rt, self + 8u, call(rt, ctx, 0x08B5C230u, {self}));
}
// Creates the accessor at 0x08B796C4 when the slot at its +0x38 is still empty, then answers the signed half at self + 0xE.
void func_08B7831C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        if (word(rt, call(rt, ctx, 0x08B796C4u) + 0x38u) == 0u) call(rt, ctx, 0x08B78430u, {call(rt, ctx, 0x08B796C4u)});
    }
    ctx.gpr[2] = sext(load16(self + 0xEu), 16u);
}
// Releases the object at +0x14 (asserting it is there) through its virtual at vtable + 0x18.
void func_08B853DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x14u);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        ctx.gpr[4] = 0x08C97B80u; // the assert's message, set in the branch delay slot
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        target = word(rt, word(rt, object) + 0x18u);
    }
    tail_call(ctx, target, {object});
}
void func_08B86D74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x14u);
    if (object == 0u) {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = 0x08C97DC4u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 vtable = word(rt, object);
    const u32 method = word(rt, vtable + 0x120u);
    ctx.gpr[3] = vtable;
    ctx.gpr[4] = object;
    ctx.gpr[2] = method;
    ctx.gpr[25] = method;
    jump(ctx, method);
}
void func_08B87440(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CB8400u);
        ctx.gpr[4] = self + 0x38u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[2] = 0x08CB7440u;
        put(rt, self, ctx.gpr[2]);
    }
    tail_call(ctx, 0x08A7D4E4u, {self});
}
void func_08B886C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[4] + 0x100u;
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = slot;
    if (source != slot) {
        call_here(rt, ctx, 0x089641C4u);
        const u32 value = word(rt, source + 0x10u);
        ctx.gpr[3] = value;
        put(rt, slot + 0x10u, value);
    }
}
void func_08B8E67C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x0890AFC0u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
// func_08B8E67C with other constants:
void func_08B8D3B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08931C38u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
// func_08B8D3B4 with other constants:
void func_08B88F00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x0880BEF8u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08B8DB00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x088D435Cu);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08B8DBFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08893CC0u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08B8DCF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08894028u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08B8DDF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x088D5CF0u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08B8DEF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x088978B4u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08B8E160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x088A7548u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08B8E25C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x088A5160u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08B939A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x0886A804u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08BA458C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08880980u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08BA50F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08880BACu);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08BA542C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x088829A0u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08BB85E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x088D1E0Cu);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08BDBEC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08913570u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08C190A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08A1B380u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08C1926C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08ACB500u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08C1A8AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08B09290u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08C1B6D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08B0B0FCu);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08C3DB24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08AD6950u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9AE20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBFF08u);
        ctx.gpr[4] = self + 0x4u;
        call_here(rt, ctx, 0x0887C8E8u);
        ctx.gpr[2] = 0x08CD7118u;
        put(rt, self, ctx.gpr[2]);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08BABEFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC2020u);
        ctx.gpr[4] = self + 0x20u;
        call_here(rt, ctx, 0x088978B4u);
        ctx.gpr[2] = 0x08CC3E60u;
        put(rt, self, ctx.gpr[2]);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08BB9298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x088F40CCu);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBBF50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { for (std::uint32_t offset = 0u; offset < 0x10u; offset += 4u) { ctx.fpr[0] = psp_mul(float_at(rt, G[5] + offset), float_at(rt, G[6] + offset)); put(rt, G[4] + offset, bits_of(ctx.fpr[0])); } }
void func_08BBC0A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4]); if (G[4] != G[17]) { do { G[16] = word(rt, G[4]); call_here(rt, ctx, 0x08B35254u); G[4] = G[16]; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
void func_08BC3328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = 0x10u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 block = ctx.gpr[2];
    ctx.gpr[3] = 0x08CC5190u;
    put(rt, block, ctx.gpr[3]);
    put(rt, block + 8u, word(rt, self + 8u));
    put(rt, block + 0xCu, word(rt, self + 0xCu));
}
void func_08BC336C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = 0x10u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 block = ctx.gpr[2];
    ctx.gpr[3] = 0x08CC5148u;
    put(rt, block, ctx.gpr[3]);
    put(rt, block + 8u, word(rt, self + 8u));
    put(rt, block + 0xCu, word(rt, self + 0xCu));
}
void func_08BCF5D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08BBD250u);
    ctx.gpr[5] = slot;
    ctx.gpr[4] = word(rt, self);
    call_here(rt, ctx, 0x08BCE37Cu);
    const u32 result = ctx.gpr[2];
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08B18A98u);
    ctx.gpr[2] = result;
}
void func_08BDBDA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08910D2Cu);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08BDBF9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08916AB8u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08BE571C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[4] + 0x100u;
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = slot;
    if (source != slot) {
        call_here(rt, ctx, 0x089641C4u);
        const u32 value = word(rt, source + 0x10u);
        ctx.gpr[3] = value;
        put(rt, slot + 0x10u, value);
    }
}
void func_08BE6200(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[4] + 0x140u;
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = slot;
    if (source != slot) {
        call_here(rt, ctx, 0x089641C4u);
        const u32 value = word(rt, source + 0x10u);
        ctx.gpr[3] = value;
        put(rt, slot + 0x10u, value);
    }
}
void func_08BE73DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x24u);
        ctx.gpr[2] = 0x08CC9628u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[3] = member;
        ctx.gpr[4] = member;
        if (member != 0u) call_here(rt, ctx, 0x08A5B930u);
    }
    tail_call(ctx, 0x08965A3Cu, {self});
}
void func_08BE8B34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x24u);
        ctx.gpr[2] = 0x08CC9628u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[3] = member;
        ctx.gpr[4] = member;
        if (member != 0u) call_here(rt, ctx, 0x08A5B930u);
    }
    tail_call(ctx, 0x08965A3Cu, {self});
}
void func_08BE8BCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x24u);
        ctx.gpr[2] = 0x08CC9628u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[3] = member;
        ctx.gpr[4] = member;
        if (member != 0u) call_here(rt, ctx, 0x08A5B930u);
    }
    tail_call(ctx, 0x08965A3Cu, {self});
}
void func_08C19BA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[4] = object;
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08A24B9Cu);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08C1A4B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float saved_f20 = ctx.fpr[20];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.fpr[20] = ctx.fpr[12];
        ctx.gpr[6] = 1u;
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08C1A47Cu);
        ctx.gpr[2] = 0x08CD1DD0u;
        put(rt, self + 0x18u, bits_of(ctx.fpr[20]));
        put(rt, self, ctx.gpr[2]);
    }
    ctx.fpr[20] = saved_f20;
}
void func_08C1A538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[6] = 1u;
        call_here(rt, ctx, 0x08C1A4FCu);
        ctx.gpr[2] = 0x08CD1DE8u;
        set_byte(rt, self + 0x18u, flag);
        put(rt, self, ctx.gpr[2]);
    }
}
// Stores 0x08CD1F18 at the object, calls 0x08A5B9EC on object+8, then stores 0x08CD1F30 at the object and
// tail-calls 0x08A5B9EC on object+4.
void func_08C1DD08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CD1F18u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self + 8u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[2] = 0x08CD1F30u;
        put(rt, self, ctx.gpr[2]);
    }
    tail_call(ctx, 0x08A5B9ECu, {self + 4u});
}
// Stores 0x08CD22B8 at the object, calls 0x08A5B9EC on object+8, then stores 0x08CD1F30 at the object and
// tail-calls 0x08A5B9EC on object+4.
void func_08C1EB1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CD22B8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self + 8u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[2] = 0x08CD1F30u;
        put(rt, self, ctx.gpr[2]);
    }
    tail_call(ctx, 0x08A5B9ECu, {self + 4u});
}
// Tail-calls the method at +0x120 of the vtable of the object at self+0x14. When that slot is null, 08A5BB7C is called first (with 0x08C97DC4); the null object is then read as it is in the original.
// Sets the vtable at self to 0x08CB8400, calls 08A5B9EC on self+0x38, then sets the vtable to 0x08CB7440 and tail-calls 08A7D4E4 with self.
// Copies the word at +0x10 of the object in a1 into this object's slot at +0x100, after 089641C4 on the slot, unless a1 is that slot.
// Calls 0890AFC0 on the argument when it is non-null, then tail-calls 08B64654 with it; returns at once when it is null.
// Sets the vtable at self to 0x08CBFF08, calls 0887C8E8 on self+4, then sets the vtable to 0x08CD7118 and tail-calls 08B64654 with self.
// Sets the vtable at self to 0x08CC2020, calls 088978B4 on self+0x20, then sets the vtable to 0x08CC3E60 and tail-calls 08B64654 with self.
// Calls 088F40CC on the argument when it is non-null, then tail-calls 08B64654 with it; returns at once when it is null.
// Allocates 0x10 bytes (08B62344, returned in v0) and fills them: vtable 0x08CC5190, then the words at self+8 and self+0xC.
// Allocates 0x10 bytes (08B62344, returned in v0) and fills them: vtable 0x08CC5148, then the words at self+8 and self+0xC.
// Calls 08BBD250 on a stack slot, then 08BCE37C on the word at self and the slot, then 08B18A98 on the slot; returns the result of 08BCE37C.
// Calls 08910D2C on the argument when it is non-null, then tail-calls 08B64654 with it; returns at once when it is null.
// Calls 08916AB8 on the object at +0xC when it is non-null, then tail-calls 08B64654 with it; returns at once when it is null.
// Copies the word at +0x10 of the object in a1 into this object's slot at +0x140, after 089641C4 on the slot, unless a1 is that slot.
// Sets the vtable at self to 0x08CC9628, calls 08A5B930 on the object at +0x24 when it is non-null, then tail-calls 08965A3C with self.
// Calls 08A24B9C on the argument when it is non-null, then tail-calls 08B64654 with it; returns at once when it is null.
// Calls 08C1A47C with the float argument f12 and a2 = 1, then stores that float at self+0x18 and sets the vtable to 0x08CD1DD0. f20 is kept as the caller had it.
// Calls 08C1A4FC on the object with a2 = 1, then stores the low byte of a2 at self+0x18 and sets the vtable to 0x08CD1DE8.
void func_08C211D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[2] = word(rt, G[4] + 8u); G[4] = frame.at(0u); G[5] = G[2]; call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_08C21258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[6] = word(rt, G[4] + 8u); G[7] = word(rt, G[4] + 0xCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A8B098u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Stores 0x08CD4168 at the object, calls 0x08A5B9EC on object+8, then stores 0x08CD1F30 at the object and
// tail-calls 0x08A5B9EC on object+4.
void func_08C28558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CD4168u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self + 8u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[2] = 0x08CD1F30u;
        put(rt, self, ctx.gpr[2]);
    }
    tail_call(ctx, 0x08A5B9ECu, {self + 4u});
}
// Stores 0x08CD41C8 at the object, calls 0x08A5B9EC on object+8, then stores 0x08CD1F30 at the object and
// tail-calls 0x08A5B9EC on object+4.
void func_08C29860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CD41C8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self + 8u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[2] = 0x08CD1F30u;
        put(rt, self, ctx.gpr[2]);
    }
    tail_call(ctx, 0x08A5B9ECu, {self + 4u});
}
void func_08C2AD44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; if (G[4] != G[5]) { G[4] = G[16] + 0u; do { call_here(rt, ctx, 0x08A5B9ECu); G[16] += 4u; G[4] = G[16] + 0u; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
void func_08C2ADCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; if (G[4] != G[5]) { G[4] = G[16] + 4u; do { call_here(rt, ctx, 0x08A5B9ECu); G[16] += 0xCu; G[4] = G[16] + 4u; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// Stores 0x08CD48A8 at the object, calls 0x08A5B9EC on object+4, then stores 0x08CBE7C8 at the object and
// tail-calls 0x08B64654 on the object.
void func_08C2DE90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CD48A8u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self + 4u;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[2] = 0x08CBE7C8u;
        put(rt, self, ctx.gpr[2]);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// Calls 0x08A5B9EC on element+4 for each 12-byte element from a0 up to a1 (exclusive); a0 ends at a1+4.
void func_08C35198(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 element = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (element != end) {
            ctx.gpr[4] = element + 4u;
            do {
                call_here(rt, ctx, 0x08A5B9ECu);
                element += 0xCu;
                ctx.gpr[4] = element + 4u;
            } while (element != end);
        }
    }
}
// Releases each 4-byte element of [first, last) in order.
void func_08C351DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; if (G[4] != G[5]) { G[4] = G[16] + 0u; do { call_here(rt, ctx, 0x08A5B9ECu); G[16] += 4u; G[4] = G[16] + 0u; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// The same release loop over [first, last) (a second copy of it).
void func_08C3BACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; if (G[4] != G[5]) { G[4] = G[16] + 0u; do { call_here(rt, ctx, 0x08A5B9ECu); G[16] += 4u; G[4] = G[16] + 0u; } while (G[17] != G[16]); } } G[16] = s0; G[17] = s1; }
// Installs the vtables at +0 and +0xF8, constructs the member at +0xF8, then tail-calls the base destructor with self.
void func_08C3C740(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        put(rt, self, 0x08CD64B8u);
        put(rt, self + 0xF8u, 0x08CD64E8u);
        call(rt, ctx, 0x08B0C23Cu, {self + 0xF8u});
    }
    tail_call(ctx, 0x08B0DDDCu, {self});
}
// Allocates 0x10 bytes and fills a copy of the two words at self + 8 / + 0xC under the vtable at 0x08CD92C8.
void func_08C4D06C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 object;
    u32 low;
    u32 high;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        object = call(rt, ctx, 0x08B62344u, {0x10u});
        put(rt, object, 0x08CD92C8u);
        low = word(rt, self + 8u);
        high = word(rt, self + 0xCu);
    }
    put(rt, object + 8u, low);
    put(rt, object + 0xCu, high);
    ctx.gpr[3] = 0x08CD92C8u;
    ctx.gpr[2] = object;
}
// Destroys the object at self + 0xC when there is one, then tail-calls the release with it; without one v0 is untouched.
void func_08C4E810(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0xCu);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        call(rt, ctx, 0x08B28BE0u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}
// Lazily initialises: on the first call runs 0x08C5477C(self, 0x20), keeps its byte at +0x74 and marks +0x75 done;
// returns the signed byte at +0x74.
void func_08C54880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        if (byte_at(rt, self + 0x75u) == 0u) {
            const u32 value = call(rt, ctx, 0x08C5477Cu, {self, 0x20u});
            ctx.gpr[3] = 1u;
            set_byte(rt, self + 0x75u, 1u);
            set_byte(rt, self + 0x74u, value);
        }
        ctx.gpr[2] = sext(byte_at(rt, self + 0x74u), 8u);
    }
}
// Constructor: vtable at 0, the boolean flag (a3) at +4, +8 cleared, then the base constructor.
void func_08C5D3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[7] = ctx.gpr[7] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[7]);
        put(rt, self, 0x08CDB838u);
        put(rt, self + 8u, 0u);
        call(rt, ctx, 0x08B60910u, {self});
    }
}
// The same constructor (vtable 0x08CDB838, base 0x08B60910).
void func_08C5D420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[7] = ctx.gpr[7] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[7]);
        put(rt, self, 0x08CDB838u);
        put(rt, self + 8u, 0u);
        call(rt, ctx, 0x08B60910u, {self});
    }
}
// Constructor: vtable 0x08CDB800 at 0, the boolean flag (a3) at +4, +8 cleared, then the base at 0x08B60C98.
void func_08C5D5F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[7] = ctx.gpr[7] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[7]);
        put(rt, self, 0x08CDB800u);
        put(rt, self + 8u, 0u);
        call(rt, ctx, 0x08B60C98u, {self});
    }
}
// The same constructor (vtable 0x08CDB800, base 0x08B60C98).
void func_08C5D650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[7] = ctx.gpr[7] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[7]);
        put(rt, self, 0x08CDB800u);
        put(rt, self + 8u, 0u);
        call(rt, ctx, 0x08B60C98u, {self});
    }
}
// Constructor: vtable 0x08CDB798 at 0, the boolean flag (a2) at +4, +8 cleared, then the base at 0x08B60DB8.
void func_08C5D9C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[6] = ctx.gpr[6] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[6]);
        put(rt, self, 0x08CDB798u);
        put(rt, self + 8u, 0u);
        call(rt, ctx, 0x08B60DB8u, {self});
    }
}
// The same constructor (vtable 0x08CDB798, base 0x08B60DB8).
void func_08C5DA20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[6] = ctx.gpr[6] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[6]);
        put(rt, self, 0x08CDB798u);
        put(rt, self + 8u, 0u);
        call(rt, ctx, 0x08B60DB8u, {self});
    }
}
// Constructor: vtable 0x08CDB870 at 0, the boolean flag (a1) at +4, then the base at 0x08B5C230 whose result goes at +8.
void func_08C5E0C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[5] = ctx.gpr[5] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[5]);
        put(rt, self, 0x08CDB870u);
        const u32 member = call(rt, ctx, 0x08B5C230u, {self});
        put(rt, self + 8u, member);
    }
}
// The same constructor (vtable 0x08CDB870, base 0x08B5C230), flag in a3.
void func_08C5E2F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[7] = ctx.gpr[7] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[7]);
        put(rt, self, 0x08CDB870u);
        const u32 member = call(rt, ctx, 0x08B5C230u, {self});
        put(rt, self + 8u, member);
    }
}
// The same constructor (vtable 0x08CDB870, base 0x08B5C230), flag in a3.
void func_08C5E348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[7] = ctx.gpr[7] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[7]);
        put(rt, self, 0x08CDB870u);
        const u32 member = call(rt, ctx, 0x08B5C230u, {self});
        put(rt, self + 8u, member);
    }
}
// Constructor: vtable 0x08CDB7C0 at 0, the boolean flag (a1) at +4, then the base at 0x08B5C230 whose result goes at +8.
void func_08C5E3A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[5] = ctx.gpr[5] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[5]);
        put(rt, self, 0x08CDB7C0u);
        const u32 member = call(rt, ctx, 0x08B5C230u, {self});
        put(rt, self + 8u, member);
    }
}
// The same constructor (vtable 0x08CDB7C0, base 0x08B5C230).
void func_08C5E3F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[5] = ctx.gpr[5] != 0u ? 1u : 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        put(rt, self + 4u, ctx.gpr[5]);
        put(rt, self, 0x08CDB7C0u);
        const u32 member = call(rt, ctx, 0x08B5C230u, {self});
        put(rt, self + 8u, member);
    }
}
// Copies the two-word pair at `pair` into the sub-object at self + first[-3] (first = pair[0]), then calls
// 0x08C54A7C with that sub-object and the third argument.
void func_08C7089C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 first = word(rt, pair);
    const u32 second = word(rt, pair + 4u);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, first);
        put(rt, self + word(rt, first - 0xCu), second);
        const u32 inner = self + word(rt, word(rt, self) - 0xCu);
        call(rt, ctx, 0x08C54A7Cu, {inner, argument});
    }
}
// Installs the vtables at +0 and +4, constructs the member at +4, then tail-calls the base destructor with self.
void func_08C709F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
        put(rt, self, 0x08CDBD94u);
        put(rt, self + 4u, 0x08CDB088u);
        call(rt, ctx, 0x08B6543Cu, {self + 4u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// Calls 0x08C5477C(self + self->vtoff, 0xA), passes that result to 0x08C72194(self), then tail-calls 0x08C7030C with it.
void func_08C723C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0xAu; G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu) + G[16]; call_here(rt, ctx, 0x08C5477Cu); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08C72194u); G[4] = G[2]; } G[16] = s0; jump(ctx, 0x08C7030Cu); }
void func_08C73F80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D77498u; G[16] = G[4]; if (G[4] != G[2]) { G[4] += 8u; G[5] = 1u; call_here(rt, ctx, 0x08B6085Cu); } G[2] = G[16] + 0xCu; } G[16] = s0; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_182
} // namespace gt::game

#define HOT182(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_182::name, gt::ReturnKind::kind)
HOT182(0x0880BC34u, func_0880BC34, Word);
HOT182(0x08821514u, func_08821514, Word);
HOT182(0x08857618u, func_08857618, Word);
HOT182(0x08821A98u, func_08821A98, Word);
HOT182(0x0885C848u, func_0885C848, Word);
HOT182(0x0885CB60u, func_0885CB60, Word);
HOT182(0x0885D56Cu, func_0885D56C, Word);
HOT182(0x0885E31Cu, func_0885E31C, Word);
HOT182(0x0885E68Cu, func_0885E68C, Word);
HOT182(0x0885EE7Cu, func_0885EE7C, Word);
HOT182(0x08881D40u, func_08881D40, Word);
HOT182(0x0888832Cu, func_0888832C, Word);
HOT182(0x08893AC8u, func_08893AC8, Word);
HOT182(0x08898E64u, func_08898E64, Word);
HOT182(0x0889D674u, func_0889D674, Word);
HOT182(0x088A9A0Cu, func_088A9A0C, Word);
HOT182(0x088B5DE0u, func_088B5DE0, Word);
HOT182(0x088B5E24u, func_088B5E24, Word);
HOT182(0x088E8518u, func_088E8518, Word);
HOT182(0x088F4A40u, func_088F4A40, Word);
HOT182(0x088F64D4u, func_088F64D4, Word);
HOT182(0x088F67C0u, func_088F67C0, Float);
HOT182(0x089059D4u, func_089059D4, Word);
HOT182(0x089060C8u, func_089060C8, Word);
HOT182(0x089163C4u, func_089163C4, Word);
HOT182(0x08917C2Cu, func_08917C2C, Word);
HOT182(0x0892025Cu, func_0892025C, Word);
HOT182(0x089202A0u, func_089202A0, Float);
HOT182(0x089300CCu, func_089300CC, Word);
HOT182(0x08931044u, func_08931044, Word);
HOT182(0x08931B74u, func_08931B74, Word);
HOT182(0x08937BB8u, func_08937BB8, Word);
HOT182(0x08937E78u, func_08937E78, Word);
HOT182(0x089383E4u, func_089383E4, Word);
HOT182(0x089385F4u, func_089385F4, Word);
// HOT182(0x08938940u, func_08938940, Word);  // no comparable synthetic case yet
HOT182(0x08938EACu, func_08938EAC, Word);
HOT182(0x08938F88u, func_08938F88, Word);
HOT182(0x08939370u, func_08939370, Word);
HOT182(0x08939898u, func_08939898, Word);
HOT182(0x089398DCu, func_089398DC, Word);
HOT182(0x0893B9C8u, func_0893B9C8, Word);
HOT182(0x089479ECu, func_089479EC, Float);
HOT182(0x0894A5BCu, func_0894A5BC, Word);
HOT182(0x08957AD4u, func_08957AD4, Float);
HOT182(0x08965A80u, func_08965A80, Word);
HOT182(0x08966174u, func_08966174, Word);
HOT182(0x089899A8u, func_089899A8, Word);
HOT182(0x08991B54u, func_08991B54, Word);
// HOT182(0x089B4D94u, func_089B4D94, Word);  // no comparable synthetic case yet
HOT182(0x089B932Cu, func_089B932C, Word);
HOT182(0x089B994Cu, func_089B994C, Word);
HOT182(0x089DA90Cu, func_089DA90C, Word);
HOT182(0x08C0810Cu, func_08C0810C, Word);
HOT182(0x089DB588u, func_089DB588, Word);
HOT182(0x089F51E4u, func_089F51E4, Word);
HOT182(0x089FFDA0u, func_089FFDA0, Word);
HOT182(0x08A0761Cu, func_08A0761C, Word);
HOT182(0x08A18088u, func_08A18088, Word);
// HOT182(0x08A19020u, func_08A19020, Word);  // no comparable synthetic case yet
HOT182(0x08A1F130u, func_08A1F130, Word);
HOT182(0x08A21550u, func_08A21550, Word);
// HOT182(0x08A215F0u, func_08A215F0, Word);  // no comparable synthetic case yet
HOT182(0x08A21AB4u, func_08A21AB4, Word);
HOT182(0x08A237A8u, func_08A237A8, Word);
HOT182(0x08A2741Cu, func_08A2741C, Word);
HOT182(0x08A29A94u, func_08A29A94, Word);
HOT182(0x08A29AD8u, func_08A29AD8, Word);
HOT182(0x08A30D18u, func_08A30D18, Word);
HOT182(0x08A30EE0u, func_08A30EE0, Word);
HOT182(0x08A31AC8u, func_08A31AC8, Word);
HOT182(0x08A3AEA4u, func_08A3AEA4, Word);
HOT182(0x08A3EB94u, func_08A3EB94, Word);
HOT182(0x08A4F4D8u, func_08A4F4D8, Word);
HOT182(0x08A50CB0u, func_08A50CB0, Word);
HOT182(0x08A5F5A0u, func_08A5F5A0, DoubleWord);
HOT182(0x08A97534u, func_08A97534, DoubleWord);
HOT182(0x08A6D290u, func_08A6D290, Word);
HOT182(0x08A73420u, func_08A73420, Word);
HOT182(0x08A744ACu, func_08A744AC, Word);
HOT182(0x08A74A08u, func_08A74A08, Word);
HOT182(0x08A74EBCu, func_08A74EBC, Word);
HOT182(0x08A7B500u, func_08A7B500, Word);
HOT182(0x08A7B604u, func_08A7B604, Word);
HOT182(0x08A91E1Cu, func_08A91E1C, Word);
HOT182(0x08A887F4u, func_08A887F4, Word);
HOT182(0x08A88D0Cu, func_08A88D0C, Word);
HOT182(0x08A88DA4u, func_08A88DA4, Word);
HOT182(0x08A89528u, func_08A89528, Word);
HOT182(0x08A89D64u, func_08A89D64, Word);
HOT182(0x08A919F4u, func_08A919F4, Word);
HOT182(0x08A939B0u, func_08A939B0, Word);
HOT182(0x08A942A0u, func_08A942A0, Word);
HOT182(0x08A955F8u, func_08A955F8, Word);
HOT182(0x08A95680u, func_08A95680, Word);
HOT182(0x08A98A2Cu, func_08A98A2C, Word);
HOT182(0x08A9E138u, func_08A9E138, Word);
HOT182(0x08AA2028u, func_08AA2028, Word);
HOT182(0x08AA206Cu, func_08AA206C, Word);
HOT182(0x08AA2854u, func_08AA2854, Word);
HOT182(0x08AA2964u, func_08AA2964, Word);
HOT182(0x08AA29A8u, func_08AA29A8, Word);
HOT182(0x08AA29ECu, func_08AA29EC, Word);
HOT182(0x08AA2B88u, func_08AA2B88, Word);
HOT182(0x08AA2BCCu, func_08AA2BCC, Word);
HOT182(0x08AAE2D4u, func_08AAE2D4, Word);
HOT182(0x08AAFD80u, func_08AAFD80, DoubleWord);
HOT182(0x08AB1504u, func_08AB1504, DoubleWord);
HOT182(0x08AB0300u, func_08AB0300, Word);
HOT182(0x08AB1A84u, func_08AB1A84, Word);
// HOT182(0x08AB3E04u, func_08AB3E04, Word);  // no comparable synthetic case yet
HOT182(0x08ABFC48u, func_08ABFC48, Word);
HOT182(0x08AC2460u, func_08AC2460, Word);
HOT182(0x08AC322Cu, func_08AC322C, Word);
HOT182(0x08AC43FCu, func_08AC43FC, Word);
HOT182(0x08ACA3F4u, func_08ACA3F4, Word);
HOT182(0x08ACB788u, func_08ACB788, Word);
HOT182(0x08AD5394u, func_08AD5394, Word);
HOT182(0x08AD690Cu, func_08AD690C, Word);
HOT182(0x08AD89ECu, func_08AD89EC, Word);
HOT182(0x08ADAAC8u, func_08ADAAC8, Word);
HOT182(0x08AED98Cu, func_08AED98C, Word);
HOT182(0x08AF322Cu, func_08AF322C, Word);
HOT182(0x08B088ACu, func_08B088AC, Word);
HOT182(0x08B08B1Cu, func_08B08B1C, Word);
HOT182(0x08B09660u, func_08B09660, Word);
HOT182(0x08B0C7C4u, func_08B0C7C4, Word);
HOT182(0x08B0E8DCu, func_08B0E8DC, Word);
HOT182(0x08B0E920u, func_08B0E920, Word);
HOT182(0x08B106ACu, func_08B106AC, Word);
HOT182(0x08B17CBCu, func_08B17CBC, Word);
HOT182(0x08B19F60u, func_08B19F60, Word);
HOT182(0x08B1BB00u, func_08B1BB00, Word);
HOT182(0x08B1BABCu, func_08B1BABC, Word);
HOT182(0x08B1C764u, func_08B1C764, Word);
HOT182(0x08B22AF0u, func_08B22AF0, Word);
// HOT182(0x08B32350u, func_08B32350, Word);  // no comparable synthetic case yet
// HOT182(0x08B32994u, func_08B32994, Word);  // no comparable synthetic case yet
HOT182(0x08B3E8B4u, func_08B3E8B4, Word);
HOT182(0x08B3FF44u, func_08B3FF44, Word);
HOT182(0x08B404C8u, func_08B404C8, Word);
HOT182(0x08B44818u, func_08B44818, Word);
HOT182(0x08B49814u, func_08B49814, Word);
HOT182(0x08B4AC9Cu, func_08B4AC9C, Word);
HOT182(0x08B59B38u, func_08B59B38, Word);
HOT182(0x08B59B7Cu, func_08B59B7C, Word);
HOT182(0x08B6475Cu, func_08B6475C, Word);
HOT182(0x08B7831Cu, func_08B7831C, Word);
HOT182(0x08B853DCu, func_08B853DC, Word);
HOT182(0x08B86D74u, func_08B86D74, Word);
HOT182(0x08B87440u, func_08B87440, Word);
HOT182(0x08B886C4u, func_08B886C4, Word);
HOT182(0x08B8E67Cu, func_08B8E67C, Word);
HOT182(0x08B8D3B4u, func_08B8D3B4, Word);
HOT182(0x08B88F00u, func_08B88F00, Word);
HOT182(0x08B8DB00u, func_08B8DB00, Word);
HOT182(0x08B8DBFCu, func_08B8DBFC, Word);
HOT182(0x08B8DCF8u, func_08B8DCF8, Word);
HOT182(0x08B8DDF4u, func_08B8DDF4, Word);
HOT182(0x08B8DEF0u, func_08B8DEF0, Word);
HOT182(0x08B8E160u, func_08B8E160, Word);
HOT182(0x08B8E25Cu, func_08B8E25C, Word);
HOT182(0x08B939A8u, func_08B939A8, Word);
HOT182(0x08BA458Cu, func_08BA458C, Word);
HOT182(0x08BA50F0u, func_08BA50F0, Word);
HOT182(0x08BA542Cu, func_08BA542C, Word);
HOT182(0x08BB85E0u, func_08BB85E0, Word);
HOT182(0x08BDBEC4u, func_08BDBEC4, Word);
HOT182(0x08C190A0u, func_08C190A0, Word);
HOT182(0x08C1926Cu, func_08C1926C, Word);
HOT182(0x08C1A8ACu, func_08C1A8AC, Word);
HOT182(0x08C1B6D0u, func_08C1B6D0, Word);
HOT182(0x08C3DB24u, func_08C3DB24, Word);
HOT182(0x08B9AE20u, func_08B9AE20, Word);
HOT182(0x08BABEFCu, func_08BABEFC, Word);
HOT182(0x08BB9298u, func_08BB9298, Word);
HOT182(0x08BBBF50u, func_08BBBF50, Word);
// HOT182(0x08BBC0A0u, func_08BBC0A0, Word);  // no comparable synthetic case yet
HOT182(0x08BC3328u, func_08BC3328, Word);
HOT182(0x08BC336Cu, func_08BC336C, Word);
HOT182(0x08BCF5D8u, func_08BCF5D8, Word);
HOT182(0x08BDBDA8u, func_08BDBDA8, Word);
HOT182(0x08BDBF9Cu, func_08BDBF9C, Word);
HOT182(0x08BE571Cu, func_08BE571C, Word);
HOT182(0x08BE6200u, func_08BE6200, Word);
HOT182(0x08BE73DCu, func_08BE73DC, Word);
HOT182(0x08BE8B34u, func_08BE8B34, Word);
HOT182(0x08BE8BCCu, func_08BE8BCC, Word);
HOT182(0x08C19BA8u, func_08C19BA8, Word);
HOT182(0x08C1A4B8u, func_08C1A4B8, Word);
HOT182(0x08C1A538u, func_08C1A538, Word);
HOT182(0x08C1DD08u, func_08C1DD08, Word);
HOT182(0x08C1EB1Cu, func_08C1EB1C, Word);
HOT182(0x08C211D0u, func_08C211D0, Word);
// HOT182(0x08C21258u, func_08C21258, Word);  // no comparable synthetic case yet
HOT182(0x08C28558u, func_08C28558, Word);
HOT182(0x08C29860u, func_08C29860, Word);
HOT182(0x08C2AD44u, func_08C2AD44, Word);
HOT182(0x08C2ADCCu, func_08C2ADCC, Word);
HOT182(0x08C2DE90u, func_08C2DE90, Word);
HOT182(0x08C35198u, func_08C35198, Word);
HOT182(0x08C351DCu, func_08C351DC, Word);
HOT182(0x08C3BACCu, func_08C3BACC, Word);
HOT182(0x08C3C740u, func_08C3C740, Word);
HOT182(0x08C4D06Cu, func_08C4D06C, Word);
HOT182(0x08C4E810u, func_08C4E810, Word);
HOT182(0x08C54880u, func_08C54880, Word);
HOT182(0x08C5D3C8u, func_08C5D3C8, Word);
HOT182(0x08C5D420u, func_08C5D420, Word);
HOT182(0x08C5D5F8u, func_08C5D5F8, Word);
HOT182(0x08C5D650u, func_08C5D650, Word);
HOT182(0x08C5D9C8u, func_08C5D9C8, Word);
HOT182(0x08C5DA20u, func_08C5DA20, Word);
HOT182(0x08C5E0C8u, func_08C5E0C8, Word);
HOT182(0x08C5E2F0u, func_08C5E2F0, Word);
HOT182(0x08C5E348u, func_08C5E348, Word);
HOT182(0x08C5E3A0u, func_08C5E3A0, Word);
HOT182(0x08C5E3F8u, func_08C5E3F8, Word);
HOT182(0x08C7089Cu, func_08C7089C, Word);
HOT182(0x08C709F0u, func_08C709F0, Word);
// HOT182(0x08C723C8u, func_08C723C8, Word);  // no comparable synthetic case yet
HOT182(0x08C73F80u, func_08C73F80, Word);
