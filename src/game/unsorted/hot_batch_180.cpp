// Hot batch 180: fifteen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_180 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
void construct_with_two_vtables(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 base, u32 vtable, u32 vtable_38) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, base, {self});
    put(rt, self + 0x38u, vtable_38);
    put(rt, self, vtable);
    ctx.gpr[2] = vtable_38;
}
// `fetch(out)` into a frame slot; when the slot is still empty `report(default_text)` runs; the slot is then released.
void release_slot_with_default(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 fetch, u32 default_text) {
    call(rt, ctx, fetch, {slot});
    if (word(rt, slot) == 0u) call(rt, ctx, 0x08A5BB7Cu, {default_text});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// A vtable store, two calls on `self`, then the base destructor (0x08B64654) as the caller's tail call.
void destroy_through_two(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 first, u32 second) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    call(rt, ctx, first, {self});
    call(rt, ctx, second, {self});
}
// A vtable store and one call on `self`; the caller tail-calls 0x08A5BC54(self, size, 4).
void construct_sized_array(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 init) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    call(rt, ctx, init, {self});
}
// Base constructor 0x08A76ACC, then the vtable; the caller tail-calls the fill (0x08B36018) of `size` bytes at self + 0x14.
void construct_zeroed_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}
// `fill(self, 0, size)` (0x08B36018) of the whole object, then the caller's own fields.
void clear_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 size) {
    call(rt, ctx, 0x08B36018u, {ctx.gpr[4], 0u, size});
}
// Base constructor 0x08A76ACC and a vtable; the caller zeroes its own three fields.
void construct_with_vtable(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}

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

// A vtable store and `first(arg1)`, `second(arg2)`; the caller tail-calls its destructor tail.
void construct_two(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 first, u32 first_argument, u32 second, u32 second_argument) {
    put(rt, ctx.gpr[4], vtable);
    call(rt, ctx, first, {first_argument});
    call(rt, ctx, second, {second_argument});
}
// Allocate 8 bytes (0x08B62344) holding `vtable` and a copy of the member at +4 of self (a word, or a byte when `byte_member`).
void clone_small(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, bool byte_member) {
    const u32 self = ctx.gpr[4];
    const u32 object = call(rt, ctx, 0x08B62344u, {8u});
    ctx.gpr[3] = vtable;
    put(rt, object, vtable);
    if (byte_member) set_byte(rt, object + 4u, byte_at(rt, self + 4u));
    else put(rt, object + 4u, word(rt, self + 4u));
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

void func_0880A574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_with_two_vtables(rt, ctx, 0x0896BDF8u, 0x08CB9EF0u, 0x08CBA128u);
}
// func_0880A574 with other constants:
void func_0880A538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_with_two_vtables(rt, ctx, 0x0896BDF8u, 0x08CB9EF0u, 0x08CBA128u);
}
void func_0880D670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_with_two_vtables(rt, ctx, 0x0896BDF8u, 0x08CB9550u, 0x08CB9788u);
}
void func_0880D6AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_with_two_vtables(rt, ctx, 0x0896BDF8u, 0x08CB9550u, 0x08CB9788u);
}
void func_089A2564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_with_two_vtables(rt, ctx, 0x08A0D658u, 0x08CBAAA8u, 0x08CBAD00u);
}
void func_0881FC44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[2] = high_half(0x08CE2ACCu); G[3] = high_half(0x08CE2AD0u); G[5] = word(rt, 0x08CE2ACCu); G[6] = word(rt, 0x08CE2AD0u); G[4] = frame.at(0u); G[8] = 0x0881FB5Cu; G[7] = 0x10u; put(rt, frame.at(8u), bits_of(ctx.fpr[12])); call_here(rt, ctx, 0x0881FB90u); }
void func_0883A49C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = high_half(0x08CE2C20u); G[2] = load8(0x08CE2C20u); if (G[2] != 0u) { call_here(rt, ctx, 0x08930908u); call_here(rt, ctx, 0x08930910u); store8(0x08CE2C20u, 0u); } } G[16] = s0; }
void func_08858870(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    release_slot_with_default(rt, ctx, frame.at(0x0u), 0x08858830u, 0x08C9E5D0u);
}
void func_08858958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    release_slot_with_default(rt, ctx, frame.at(0x0u), 0x08858830u, 0x08C9E5D0u);
}
// 0x0885BE34: clears the object's +0x78 word; the byte flag (a1) goes to +0x16. A nonzero flag clears +0x15 and sets +0x17 to 1;
// a zero flag clears +0x17.
void func_0885BE34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 flag = ctx.gpr[5] & 0xFFu;
    const u32 object = word(rt, ctx.gpr[4]);
    put(rt, object + 0x78u, 0u);
    set_byte(rt, object + 0x16u, flag);
    if (flag != 0u) {
        set_byte(rt, object + 0x17u, 1u);
        set_byte(rt, object + 0x15u, 0u);
        ctx.gpr[4] = object;
        ctx.gpr[3] = 1u;
    } else {
        set_byte(rt, object + 0x17u, 0u);
        ctx.gpr[3] = object;
    }
    ctx.gpr[2] = object;
    ctx.gpr[5] = flag;
}
// 0x0886B130: fills the record at self->[4] + 0x15C (the base): clears +0xC, stores f0 (its old +0x18) at +8, f14 at +0x1C,
// f12 at +0x10 and f13 at +0x14; when f13 <= f14 the +0x18 word becomes f12. Then bit 1 and bit 0 of +0x20 are set.
void func_0886B130(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 4u) + 0x15Cu;
    ctx.fpr[0] = float_at(rt, base + 0x18u);
    put(rt, base + 0xCu, 0u);
    put_float(rt, base + 0x8u, ctx.fpr[0]);
    put_float(rt, base + 0x1Cu, ctx.fpr[14]);
    put_float(rt, base + 0x10u, ctx.fpr[12]);
    put_float(rt, base + 0x14u, ctx.fpr[13]);
    if (ctx.fpr[13] <= ctx.fpr[14]) put_float(rt, base + 0x18u, ctx.fpr[12]);
    const u32 flags = word(rt, base + 0x20u) | 3u;
    put(rt, base + 0x20u, flags);
    ctx.gpr[2] = flags;
    ctx.gpr[3] = base;
}
// func_0886B130 with other constants:
void func_088712FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 12u) + 0x4Cu;
    ctx.fpr[0] = float_at(rt, base + 0x18u);
    put(rt, base + 0xCu, 0u);
    put_float(rt, base + 0x8u, ctx.fpr[0]);
    put_float(rt, base + 0x1Cu, ctx.fpr[14]);
    put_float(rt, base + 0x10u, ctx.fpr[12]);
    put_float(rt, base + 0x14u, ctx.fpr[13]);
    if (ctx.fpr[13] <= ctx.fpr[14]) put_float(rt, base + 0x18u, ctx.fpr[12]);
    const u32 flags = word(rt, base + 0x20u) | 3u;
    put(rt, base + 0x20u, flags);
    ctx.gpr[2] = flags;
    ctx.gpr[3] = base;
}
void func_088715D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 12u) + 0x28u;
    ctx.fpr[0] = float_at(rt, base + 0x18u);
    put(rt, base + 0xCu, 0u);
    put_float(rt, base + 0x8u, ctx.fpr[0]);
    put_float(rt, base + 0x1Cu, ctx.fpr[14]);
    put_float(rt, base + 0x10u, ctx.fpr[12]);
    put_float(rt, base + 0x14u, ctx.fpr[13]);
    if (ctx.fpr[13] <= ctx.fpr[14]) put_float(rt, base + 0x18u, ctx.fpr[12]);
    const u32 flags = word(rt, base + 0x20u) | 3u;
    put(rt, base + 0x20u, flags);
    ctx.gpr[2] = flags;
    ctx.gpr[3] = base;
}
void func_088757B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = G[5]; G[5] = 0x08C9FF90u; { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x088756F0u); G[4] = G[2]; G[5] = 2u; } if (G[2] == 0u) return; jump(ctx, 0x0886A9A0u); }
// 0x088758C0: the slot at self + 0x10 + 8 * byte(self + 0x25) holds a pointer P (0 = none). With P set,
// self->[0x28] = P->[8] and self->[0x2C] = P->[8] + P->[4]; v0 is that sum, or 0 when P is 0.
void func_088758C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 slot = self + ((byte_at(rt, self + 0x25u) << 3) + 0x10u);
    const u32 entry = word(rt, slot + 4u);
    ctx.gpr[5] = self;
    if (entry == 0u) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = slot;
        return;
    }
    const u32 base = word(rt, entry + 8u);
    const u32 part = word(rt, entry + 4u);
    put(rt, self + 0x28u, base);
    const u32 sum = base + part;
    put(rt, self + 0x2Cu, sum);
    ctx.gpr[2] = sum;
    ctx.gpr[3] = entry;
    ctx.gpr[4] = part;
}
void func_0887BE64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08CBFE58u; put(rt, G[4], G[2]); G[3] = 0u; G[2] = G[4]; put(rt, G[4] + 0x14u, 0u); G[1] = 0x3F800000u; ctx.fpr[0] = 1.0f; G[4] = 4u; do { G[3] += 1u; put(rt, G[2] + 4u, G[1]); G[2] += 4u; } while (G[3] != G[4]); }
// func_0887BE64 with other constants:
void func_0887BF44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08CBFE58u; put(rt, G[4], G[2]); G[3] = 0u; G[2] = G[4]; put(rt, G[4] + 0x14u, 0u); G[1] = 0x3F800000u; ctx.fpr[0] = 1.0f; G[4] = 4u; do { G[3] += 1u; put(rt, G[2] + 4u, G[1]); G[2] += 4u; } while (G[3] != G[4]); }
void func_0887E978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[16] = G[4]; G[4] += 0x64u; call_here(rt, ctx, 0x0887C5A4u); ctx.fpr[12] = ctx.fpr[20]; G[4] = word(rt, G[16] + 0x70u); } G[16] = s0; ctx.fpr[20] = f20; jump(ctx, 0x0888119Cu); }
void func_0888FE78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x0888F550u); G[3] = word(rt, G[2] + 0xDCu); G[16] <<= 5; G[3] = __builtin_bswap32(G[3]) + G[16]; G[2] = __builtin_bswap32(word(rt, G[3] + 0x10u)); } G[16] = s0; }
// 0x08891140: when the byte at self + 0xAC is set, takes the pair at self + 0xA4 / 0xA8 (clearing both) into self's first two
// words and tail-calls 0x0888F53C(self + 8, first, second). Otherwise it only returns with a0 = self + 8.
void func_08891140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = load8(G[4] + 0xACu); G[7] = G[4]; G[4] += 8u; if (G[2] == 0u) return; G[2] = word(rt, G[7] + 0xA4u); G[3] = word(rt, G[7] + 0xA8u); put(rt, G[7] + 0xA4u, 0u); G[5] = G[2]; G[6] = G[3]; put(rt, G[7], G[2]); put(rt, G[7] + 4u, G[3]); put(rt, G[7] + 0xA8u, 0u); jump(ctx, 0x0888F53Cu); }
// 0x08891290: when the byte at self + 0x6C is 1, the word at self + 0x50 + 4 * self->[0x74] is compared with 0x481907FF;
// the result is 1 when it differs, and 0 otherwise (also 0 for every other type byte).
void func_08891290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 type = byte_at(rt, self + 0x6Cu);
    u32 result = 0u;
    ctx.gpr[3] = type;
    if (type == 1u) {
        const u32 cell = word(rt, self + ((word(rt, self + 0x74u) << 2) + 0x50u));
        ctx.gpr[3] = 0x481907FFu;
        ctx.gpr[4] = cell;
        result = cell != 0x481907FFu ? 1u : 0u;
    }
    ctx.gpr[5] = result;
    ctx.gpr[2] = result;
}
void func_08892BA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    clear_object(rt, ctx, 0x26D0u);
    ctx.gpr[3] = 0xFFFFFFFFu;
    put(rt, self + 0x22A8u, 0xFFFFFFFFu);
    put(rt, self + 0x22ACu, 0xFFFFFFFFu);
}
void func_08895544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, word(rt, self + 0x14u) == 1u ? 0x088950E0u : 0x088951FCu, {self});
}
void func_08895A88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, word(rt, self + 0x14u) == 1u ? 0x08894F64u : 0x088955D4u, {self});
}
void func_0889968C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[6] = word(rt, G[5] + 0xB04u); G[5] = 1u; G[3] = word(rt, G[6]); G[2] = word(rt, G[3] + 0x74u); G[4] = G[6]; call_here(rt, ctx, G[2]); put(rt, G[16], bits_of(ctx.fpr[0])); } G[16] = s0; }
void func_0889A054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[6] = word(rt, G[5] + 0xB04u); G[5] = 0u; G[3] = word(rt, G[6]); G[2] = word(rt, G[3] + 0x74u); G[4] = G[6]; call_here(rt, ctx, G[2]); put(rt, G[16], bits_of(ctx.fpr[0])); } G[16] = s0; }
void func_088D43A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    clear_object(rt, ctx, 0x78u);
    ctx.gpr[3] = 0xFFFFFFFFu;
    set_byte(rt, self + 0x7Au, 0xFFu);
    set_byte(rt, self + 0x78u, 0u);
    set_byte(rt, self + 0x79u, 0u);
}
// 0x088D59B8: clears the byte at object + 0x4E and sets the four halfwords at object + 0x40, 0x42, 0x44 and 0x46 to 0xFFFF.
void func_088D59B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4]);
    set_byte(rt, object + 0x4Eu, 0u);
    ctx.gpr[6] = 0xFFFFFFFFu;
    for (u32 offset = 0x40u; offset != 0x40u + 2u * 4u; offset += 2u) set_half(rt, object + offset, ctx.gpr[6]);
    ctx.gpr[2] = object + 0x40u + 2u * 3u;
    ctx.gpr[3] = 0x40u + 2u * 4u;
    ctx.gpr[5] = 4u;
    ctx.gpr[7] = 4u;
}
void func_088DC784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[5]; G[8] = G[4]; if (static_cast<std::int32_t>(G[5]) < 0) return; G[6] = 0u; G[9] = 1u; do { G[5] = word(rt, G[8] + 0x130u); G[2] = 1u << (G[6] & 31u); G[6] += 1u; G[3] = load8(G[5] + 0xEu); G[4] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[2] |= G[3]; store8(G[5] + 0xEu, G[2]); } while (G[4] == 0u); }
// 0x088E4B80: count = self->[0x124] (through object = *self); when it is set, 0x08B79A88(a1, object->[0x120], 2 * count).
// Returns count.
void func_088E4B80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 arg = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[4]);
    const u32 count = word(rt, object + 0x124u);
    if (count != 0u) {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B79A88u, {arg, word(rt, object + 0x120u), count << 1});
    }
    ctx.gpr[2] = count;
}
void func_088EBCFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[6] + 0x538u); put(rt, G[6] + 0x55Cu, G[5]); G[4] = G[2]; G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 0x74u); G[16] = G[6]; call_here(rt, ctx, G[2]); put(rt, G[16] + 0x11Cu, G[2]); } G[16] = s0; }
// 0x088ECAD0: value = a1; r = 0x08B0979C(self), then 0x08B0980C(r), then 0x08B08AC0(r); tail-calls 0x088D5028(value, last result).
void func_088ECAD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    u32 last;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = call(rt, ctx, 0x08B0979Cu, {self});
        const u32 second = call(rt, ctx, 0x08B0980Cu, {first});
        last = call(rt, ctx, 0x08B08AC0u, {second});
    }
    tail_call(ctx, 0x088D5028u, {value, last});
}
void func_088F0FBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    clear_object(rt, ctx, 0x40u);
    ctx.gpr[3] = 0xFFFFFFFFu;
    for (const u32 offset : {0x34u, 0x1Cu, 0x1Eu}) set_half(rt, self + offset, 0xFFFFu);
}
void func_0891352C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; call_here(rt, ctx, 0x08912F40u); G[4] = G[16] + 0xB0u; call_here(rt, ctx, 0x08AB93B4u); store8(G[16] + 0x29u, 0u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B3457Cu); }
// 0x0891FF58: clears self->[0xAC]; when the index at self->[0x1FC] is below 0x1E and its bit is in the mask 0x3003C198,
// the word becomes 0x500. v0 is 0x500 then, else the mask; a0 is 1 when the index is in range.
void func_0891FF58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[4]; G[4] = word(rt, G[4] + 0x1FCu); G[3] = (1u << (G[4] & 31u)) & 0x3003C198u; G[2] = 0x3003C198u; G[4] = G[4] < 0x1Eu ? 1u : 0u; put(rt, G[5] + 0xACu, 0u); if (G[4] == 0u) return; G[2] = 0x500u; if (G[3] == 0u) return; put(rt, G[5] + 0xACu, G[2]); }
void func_08930074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x089363FCu, {self});
    }
    tail_call(ctx, 0x089364ACu, {result, second, self});
}
void func_08931BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC67A8u);
        call(rt, ctx, 0x08931B20u, {self});
        call(rt, ctx, 0x08937B04u, {word(rt, self + 4u)});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08938FCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC67F8u);
        call(rt, ctx, 0x08938F18u, {self});
        call(rt, ctx, 0x08938F50u, {self});
    }
    tail_call(ctx, 0x0893A068u, {self + 0xA0u});
}
void func_0893A02C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC6808u);
        call(rt, ctx, 0x08939FECu, {self});
        call(rt, ctx, 0x08B28DC4u, {self + 0x14u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// 0x0895064C: searches the 8-byte signed table at 0x08CDE0A0 for the signed byte a0; v0 is the index found, or else a0.
void func_0895064C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 wanted = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(ctx.gpr[4])));
    const u32 table = 0x08CDE0A0u;
    ctx.gpr[4] = wanted;
    ctx.gpr[6] = 8u;
    for (u32 index = 0u; index < 8u; ++index) {
        if (signed_byte(rt, table + index) == wanted) {
            ctx.gpr[2] = index;
            ctx.gpr[3] = table + index + 1u;
            ctx.gpr[5] = index;
            return;
        }
    }
    ctx.gpr[2] = wanted;
    ctx.gpr[3] = table + 8u;
    ctx.gpr[5] = 8u;
}
void func_0898D8D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[2] = 0u; if (G[5] == 0u) return; if (static_cast<std::int32_t>(G[5]) >= 0) { call_here(rt, ctx, 0x0898D8A0u); return; } G[5] = 0u - G[5]; call_here(rt, ctx, 0x0898D854u); }
// 0x0899D06C: f1 = max(self->[0x124], f12); f0 = min(self->[0x128], f1) stored at +0x120; the flag word +0x13C gets bits 0x60.
void func_0899D06C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    float high = float_at(rt, self + 0x124u);
    if (!(ctx.fpr[12] < high)) high = ctx.fpr[12];
    float value = float_at(rt, self + 0x128u);
    if (!(value < high)) value = high;
    put_float(rt, self + 0x120u, value);
    const u32 flags = word(rt, self + 0x13Cu) | 0x60u;
    put(rt, self + 0x13Cu, flags);
    ctx.fpr[0] = value;
    ctx.fpr[1] = high;
    ctx.gpr[2] = flags;
}
// 0x0899D108: the same clamp as 0x0899D06C, the result stored at self + 0x14C; the flag word +0x13C gets bit 0x40.
void func_0899D108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    float high = float_at(rt, self + 0x124u);
    if (!(ctx.fpr[12] < high)) high = ctx.fpr[12];
    float value = float_at(rt, self + 0x128u);
    if (!(value < high)) value = high;
    put_float(rt, self + 0x14Cu, value);
    const u32 flags = word(rt, self + 0x13Cu) | 0x40u;
    put(rt, self + 0x13Cu, flags);
    ctx.fpr[0] = value;
    ctx.fpr[1] = high;
    ctx.gpr[2] = flags;
}
void func_089AB3B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    release_slot_with_default(rt, ctx, frame.at(0x0u), 0x089AB370u, 0x08CA50C4u);
}
void func_089C1674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_sized_array(rt, ctx, 0x08CCEFF8u, 0x08A5BB5Cu);
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0xCu, 4u});
}
// 0x089C4180: 0x0897B108(self); self->[0] = 0x08CCD338; 0x08B22A74(self + 0x208); tail-calls 0x08A187BC(self + 0x240).
void func_089C4180(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0897B108u, {self});
        put(rt, self, 0x08CCD338u);
        call(rt, ctx, 0x08B22A74u, {self + 0x208u});
    }
    tail_call(ctx, 0x08A187BCu, {self + 0x240u});
}
// func_089C4180 with other constants:
void func_089C4144(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0897B108u, {self});
        put(rt, self, 0x08CCD338u);
        call(rt, ctx, 0x08B22A74u, {self + 0x208u});
    }
    tail_call(ctx, 0x08A187BCu, {self + 0x240u});
}
// 0x089C4AA0: first = 0x08B55100(self), stored at *a1; second = 0x08B55108(self), stored at *a2; returns second.
void func_089C4AA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first_out = ctx.gpr[5];
    const u32 second_out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 first = call(rt, ctx, 0x08B55100u, {self});
    put(rt, first_out, first);
    const u32 second = call(rt, ctx, 0x08B55108u, {self});
    put(rt, second_out, second);
}
void func_089D027C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x089BD668u, {self});
    }
    tail_call(ctx, 0x089CFE68u, {self, result, second});
}
// 0x089D7294: virtual dispatch. The index at +4 selects a handler from the 12-byte-stride table at 0x08CDE8CC
// (a1 = the selected entry) and the handler runs as a tail call (`jr $t9`) with f13 = 0, f14 = 1,
// f15 = self->[0x18], f16 = self->[0x1C].
// 0x089D7294: virtual dispatch. The index at self + 4 selects a 12-byte entry of the table at 0x08CDE8CC; its handler is
// tail-called with a0 = self, a1 = the entry, f13 = 0, f14 = 1, f15 = self->[0x18] and f16 = self->[0x1C].
void func_089D7294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = 0x08CDE8CCu;
    const u32 entry = table + word(rt, self + 4u) * 12u;
    const u32 handler = word(rt, entry);
    ctx.fpr[13] = 0.0f;
    ctx.fpr[14] = 1.0f;
    ctx.fpr[15] = float_at(rt, self + 0x18u);
    ctx.fpr[16] = float_at(rt, self + 0x1Cu);
    ctx.gpr[2] = table;
    ctx.gpr[3] = handler;
    tail_call(ctx, handler, {self, entry});
}
void func_089E4B7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_sized_array(rt, ctx, 0x08CCF8B0u, 0x089FE3F4u);
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x20u, 4u});
}
// 0x089E556C: f0 = self->[0x160] plus a blend of the signed half at +0x128 and the count at +0x154; when the count
// is positive the blend is (base + (float)half) * (float)(count - 1), otherwise f0 = 0.
void func_089E556C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float base = float_at(rt, self + 0x160u);
    const s32 half = static_cast<s32>(static_cast<std::int16_t>(load16(self + 0x128u)));
    const s32 count = static_cast<s32>(word(rt, self + 0x154u));
    float result = 0.0f;
    const float blended = base + static_cast<float>(half);
    if (count > 0) result = base + psp_mul(blended, static_cast<float>(count - 1));
    ctx.fpr[0] = result;
}
// 0x089E55A8: the same blend as 0x089E556C on the second pair of fields — signed half at +0x12A, count at +0x158,
// base at +0x164.
void func_089E55A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float base = float_at(rt, self + 0x164u);
    const s32 half = static_cast<s32>(static_cast<std::int16_t>(load16(self + 0x12Au)));
    const s32 count = static_cast<s32>(word(rt, self + 0x158u));
    float result = 0.0f;
    const float blended = base + static_cast<float>(half);
    if (count > 0) result = base + psp_mul(blended, static_cast<float>(count - 1));
    ctx.fpr[0] = result;
}
void func_089FE390(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_sized_array(rt, ctx, 0x08CCFD98u, 0x08A5BB5Cu);
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x14u, 4u});
}
void func_08A035DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_with_two_vtables(rt, ctx, 0x08A02B98u, 0x08CBB0A8u, 0x08CBB300u);
}
// 0x08A1804C: tail call into 0x0896A35C. a0 = the original a1; a1/a2 are chosen by whether word(word(self)) is zero
// (zero: a1 = a2, a2 = a3; non-zero: a1 = a3, a2 = a2), with a3 = 0, t0 = 0, t1 = a3, t2 = a1.
void func_08A1804C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];
    const u32 flag = word(rt, word(rt, self));
    if (flag == 0u) {
        tail_call(ctx, 0x0896A35Cu, {arg1, arg2, arg3, 0u, 0u, arg3, arg1});
    } else {
        tail_call(ctx, 0x0896A35Cu, {arg1, arg3, arg2, 0u, 0u, arg3, arg1});
    }
}
void func_08A20A68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08CD0918u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
}
// 0x08A34F08: when self->[0x18] is null, report 0x08CACEC8 through 0x08A5BB7C; then run self->[0x18] through
// 0x08A3A788. v0 = that last call's.
void func_08A34F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 value = word(rt, self + 0x18u);
        ctx.gpr[4] = 0x08CACEC8u;
        if (value == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = value;
        call_here(rt, ctx, 0x08A3A788u);
    }
    ctx.gpr[16] = saved_s0;
}
// 0x08A35088: when self->[0x1C] is null, report 0x08CACEC8 through 0x08A5BB7C; then tail-call
// 0x08A3A4CC(self->[0x1C]) with f12 = 0.
void func_08A35088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 value = word(rt, self + 0x1Cu);
    {
        GuestFrame frame(ctx, 0x10u);
        if (value == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACEC8u});
    }
    ctx.gpr[16] = saved_s0;
    ctx.fpr[12] = 0.0f;
    tail_call(ctx, 0x08A3A4CCu, {value});
}
void func_08A37D94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76ACCu, {self});
        put(rt, self, 0x08CD16E0u);
        ctx.gpr[2] = 0x08CD16E0u;
    }
    tail_call(ctx, 0x08B1EDE0u, {self + 0x14u, 0x12345678u});
}
void func_08A38BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[2] = float_at(rt, G[4] + 0x14u); ctx.fpr[0] = float_at(rt, G[4] + 0x18u); G[1] = 0x3F800000u; ctx.fpr[1] = 1.0f; const bool empty = ctx.fpr[0] <= ctx.fpr[2]; ctx.fpr[3] = ctx.fpr[0] - ctx.fpr[2]; if (!empty) { ctx.fpr[1] = float_at(rt, G[4] + 0x1Cu); ctx.fpr[0] = float_at(rt, G[4] + 0x20u); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[2]; ctx.fpr[1] = ctx.fpr[0] / ctx.fpr[3]; } ctx.fpr[0] = ctx.fpr[1]; }
// 0x08A38F98: stores f12 to +0x14 and f13 to +0x18 (with f12 = 0 for the call), runs 0x08A38D28(self) and then
// 0x08A38BE0(self), and keeps that result's f0 at +0x2C.
void func_08A38F98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self + 0x14u, bits_of(ctx.fpr[12]));
        ctx.fpr[12] = 0.0f;
        put(rt, self + 0x18u, bits_of(ctx.fpr[13]));
        call_here(rt, ctx, 0x08A38D28u);
        ctx.gpr[4] = ctx.gpr[16];
        call_here(rt, ctx, 0x08A38BE0u);
        put(rt, ctx.gpr[16] + 0x2Cu, bits_of(ctx.fpr[0]));
    }
    ctx.gpr[16] = saved_s0;
}
void func_08A3EA24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_zeroed_tail(rt, ctx, 0x08CD0F70u);
    }
    tail_call(ctx, 0x08B36018u, {self + 0x14u, 0u, 0x82u});
}
void func_08A3EADC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_zeroed_tail(rt, ctx, 0x08CD1080u);
    }
    tail_call(ctx, 0x08B36018u, {self + 0x14u, 0u, 0x24u});
}
void func_08A44460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08CBE340u);
    set_byte(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
}
// func_08A44460 with other constants:
void func_08A44424(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08CBE340u);
    set_byte(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
}
// 0x08A4455C: when the flag at +0x1C is set, releases the member at +0x14 (0x08B35254) and clears the flag, the
// pointer at +0x14 and the word at +0x18.
void func_08A4455C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 flag = byte_at(rt, self + 0x1Cu);
        ctx.gpr[2] = flag;
        if (flag != 0u) {
            ctx.gpr[4] = word(rt, self + 0x14u);
            put(rt, self + 0x14u, 0u);
            call_here(rt, ctx, 0x08B35254u);
            set_byte(rt, self + 0x1Cu, 0u);
            put(rt, self + 0x18u, 0u);
        }
    }
    ctx.gpr[16] = saved_s0;
}
// 0x08A527E8: v0 = (a1 + (align - 1)) & ~(align - 1), where align is the virtual at vtable+0x124(self); rounds a1
// up to the alignment the object reports.
void func_08A527E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 vtable = word(rt, self);
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = offset;
        const u32 align = call_indirect(rt, ctx, word(rt, vtable + 0x124u), {self});
        const u32 mask = align - 1u;
        ctx.gpr[2] = (ctx.gpr[16] + mask) & ~mask;
    }
    ctx.gpr[16] = saved_s0;
}
// 0x08A68E00: runs the virtual at vtable+0x108(self, word(a1), word(word(a1) - 0xC)); then tail-calls
// 0x08A68D78(self, 0xA).
void func_08A68E00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 arg = word(rt, ctx.gpr[5]);
        const u32 target = word(rt, word(rt, self) + 0x108u);
        ctx.gpr[5] = arg;
        ctx.gpr[6] = word(rt, arg - 0xCu);
        call_indirect(rt, ctx, target, {self, arg, ctx.gpr[6]});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08A68D78u, {self, 0xAu});
}
// 0x08A7CB20: builds an object in a 0x20-byte frame — 0x08A91A38(slot), then 0x08A7C5C8(self, slot), then
// 0x08A5B9EC(slot) to drop it.
void func_08A7CB20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A91A38u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A7C5C8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x08A9AAD4: v0 = 1 (in range) or 0; when a1 is below the count at self+0x14 ((end - begin) / 4) it tail-calls
// 0x08C2E0AC(self + 0x14, begin + a1 * 4).
void func_08A9AAD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 begin = self + 0x14u;
    const u32 first = word(rt, begin);
    const u32 last = word(rt, begin + 4u);
    const u32 count = sra(last - first, 2u);
    const bool in_range = static_cast<s32>(index) < static_cast<s32>(count);
    ctx.gpr[2] = in_range ? 1u : 0u;
    if (!in_range) return;
    tail_call(ctx, 0x08C2E0ACu, {begin, first + (index << 2)});
}
// 0x08A9E268: passes the next word of the stream at a1+0x24 to 0x08B85EB8(self, word, sp); v0 = self.
void func_08A9E268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[6] = frame.at(0u);
        const u32 cursor = word(rt, ctx.gpr[5] + 0x24u);
        ctx.gpr[2] = cursor + 4u;
        put(rt, ctx.gpr[5] + 0x24u, cursor + 4u);
        ctx.gpr[5] = word(rt, cursor);
        call_here(rt, ctx, 0x08B85EB8u);
        ctx.gpr[2] = self;
    }
    ctx.gpr[16] = saved_s0;
}
// 0x08AA6298: 0x08AA623C(self) returns a 64-bit value; stores its two words at out[0] and out[4] and returns self.
void func_08AA6298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08AA623Cu); put(rt, G[16], G[2]); G[2] = G[17]; put(rt, G[16] + 4u, G[3]); } G[16] = s0; G[17] = s1; }
// 0x08ABDCBC: 0x08B7C830(0x08CFFB2C, self, 0x10) initialises the global command buffer and records its address at
// 0x08CFFB24.
void func_08ABDCBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = 0x08CFFB2Cu;
        call_set(rt, ctx, 0x08B7C830u, {0x08CFFB2Cu, self, 0x10u});
        ctx.gpr[2] = high_half(0x08CFFB24u);
        put(rt, 0x08CFFB24u, ctx.gpr[16]);
    }
    ctx.gpr[16] = saved_s0;
}
// 0x08AC0124: installs the vtable 0x08CD6450, runs 0x08AC00D8(self) and 0x08B28BE0(self + 4), then tail-calls the
// base destructor 0x08B64654(self).
void func_08AC0124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD6450u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08AC00D8u); G[4] = G[16] + 4u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
// 0x08ACA460: stores the tag 0x43554F56 at self, clears +4, runs 0x08ACA300(self + 8), then tail-calls
// 0x08ACA3B8(self + 0x22C).
void func_08ACA460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x43554F56u);
        ctx.gpr[2] = 0x43554F56u;
        put(rt, self + 4u, 0u);
        call_set(rt, ctx, 0x08ACA300u, {self + 8u});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08ACA3B8u, {self + 0x22Cu});
}
void func_08AD1DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 active = byte_at(rt, self + 0x5Cu);
    ctx.gpr[2] = active;
    if (active == 0u) call_indirect(rt, ctx, word(rt, word(rt, self) + 0x54u), {self});
    put(rt, self + 0x44u, 0u);
}
void func_08AD1DEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        destroy_through_two(rt, ctx, 0x08CD6C70u, 0x08AD1DB0u, 0x08AB8888u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// func_08AD1DEC with other constants:
void func_08AFB0BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        destroy_through_two(rt, ctx, 0x08CD77F0u, 0x08AFAC7Cu, 0x08AFB0ACu);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08AD5358(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 handle = word(rt, self + 0x10u);
    ctx.gpr[2] = handle;
    if (static_cast<s32>(handle) >= 0) {
        call(rt, ctx, 0x08ADBA04u, {handle});
        ctx.gpr[2] = 0xFFFFFFFFu;
        put(rt, self + 0x10u, 0xFFFFFFFFu);
    }
}
void func_08AD589C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        destroy_through_two(rt, ctx, 0x08CD6EA0u, 0x08AD5834u, 0x08AD7DF8u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// 0x08AE4B68: v0 = 3 unless 0x08AE35BC(self, 0x08AE4A7C(self)) returns 0, in which case v0 = 0.
void func_08AE4B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = call_set(rt, ctx, 0x08AE4A7Cu, {self});
        const u32 second = call_set(rt, ctx, 0x08AE35BCu, {self, first});
        ctx.gpr[3] = second;
        ctx.gpr[2] = (ctx.gpr[3] == 0u) ? 0u : 3u;
    }
    ctx.gpr[16] = saved_s0;
}
// 0x08AE9EFC: 64-bit difference (v1:v0) = (word(entry + 0x2C):word(entry + 0x28)) minus
// (word(entry + 0x34):word(entry + 0x30)), where entry = word(0x08D40A3C) + index * 56.
void func_08AE9EFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    const u32 base = word(rt, 0x08D40A3Cu);
    const u32 entry = (((index << 3) - index) << 3) + base;
    const u32 low_minuend = word(rt, entry + 0x28u);
    const u32 low_subtrahend = word(rt, entry + 0x30u);
    const u32 high_minuend = word(rt, entry + 0x2Cu);
    const u32 high_subtrahend = word(rt, entry + 0x34u);
    const u32 borrow = low_minuend < low_subtrahend ? 1u : 0u;
    ctx.gpr[2] = low_minuend - low_subtrahend;
    ctx.gpr[3] = high_minuend - high_subtrahend - borrow;
}
void func_08AEEEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; G[3] = G[7]; G[11] = G[8]; G[10] = G[9]; G[6] = G[5]; G[7] = G[2]; G[8] = G[3]; G[9] = G[11]; G[5] = 2u; call_with(rt, ctx, 0x08AEED10u, 0x10u); }
// 0x08AF569C: index = 0x08AF5668(self); v0 = 0 when the index is negative, else self->[0x9C] + index * 128.
void func_08AF569C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 index = call_set(rt, ctx, 0x08AF5668u, {self});
        if (static_cast<s32>(index) >= 0) result = word(rt, self + 0x9Cu) + (index << 7);
    }
    ctx.gpr[2] = result;
    ctx.gpr[16] = saved_s0;
}
void func_08AFB02C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD76F8u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08AFAC58u); G[2] = 0x08CBF428u; put(rt, G[16], G[2]); } G[16] = s0; }
// func_08AFB02C with other constants:
void func_08AFB2A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD76F8u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08AFAC58u); G[2] = 0x08CBF428u; put(rt, G[16], G[2]); } G[16] = s0; }
void func_08AFB160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        destroy_through_two(rt, ctx, 0x08CD78A0u, 0x08AFAC7Cu, 0x08AFB12Cu);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08AFB204(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        destroy_through_two(rt, ctx, 0x08CD7848u, 0x08AFAC7Cu, 0x08AFB12Cu);
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08AFB360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08CD7798u; G[1] = 0x3F800000u; ctx.fpr[0] = 1.0f; put(rt, G[4], G[2]); put(rt, G[4] + 0x24u, G[1]); for (std::uint32_t offset = 4u; offset < 0x24u; offset += 4u) put(rt, G[4] + offset, 0u); }
// func_08AFB360 with other constants:
void func_08AFB324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08CD7798u; G[1] = 0x3F800000u; ctx.fpr[0] = 1.0f; put(rt, G[4], G[2]); put(rt, G[4] + 0x24u, G[1]); for (std::uint32_t offset = 4u; offset < 0x24u; offset += 4u) put(rt, G[4] + offset, 0u); }
// 0x08B08AE0: clears 0x1AC bytes of the object (*self) at offset 0, then the word at +0x1A8; returns 0.
void func_08B08AE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B36018u, {word(rt, self), 0u, 0x1ACu});
    }
    const u32 object = word(rt, self);
    put(rt, object + 0x1A8u, 0u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = object;
}
void func_08B0E31C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 4u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[4] = G[17]; store8(G[16] + 0xE8u, 0u); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B34B24u); }
void func_08B0EC2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B17F10u); call_here(rt, ctx, 0x08B17F00u); call_here(rt, ctx, 0x08B10FE8u); call_here(rt, ctx, 0x08B17F08u); } jump(ctx, 0x08B17F18u); }
void func_08B10474(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[16] = G[4]; store8(G[4] + 0x9Cu, 1u); G[4] += 0x64u; call_here(rt, ctx, 0x08B28C74u); G[4] = word(rt, G[16] + 0x90u); call_here(rt, ctx, 0x08B2E224u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B103ECu); }
// 0x08B10A40: when self->[0xA8] is set, 0x08B106AC(self) runs first; then self's vtable slot at +0x20 is tail-called with a0 = self.
void func_08B10A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0xA8u) != 0u) call(rt, ctx, 0x08B106ACu, {self});
    }
    const u32 object = word(rt, self);
    ctx.gpr[2] = object;
    tail_call(ctx, word(rt, object + 0x20u), {self});
}
// 0x08B11E3C: fills the block at self->[0x268] with zeros (size self->[0x264]), then tail-calls the same fill for self->[0x26C].
void func_08B11E3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B36018u, {word(rt, self + 0x268u), 0u, word(rt, self + 0x264u)});
    }
    tail_call(ctx, 0x08B36018u, {word(rt, self + 0x26Cu), 0u, word(rt, self + 0x264u)});
}
// 0x08B1222C: for i < count (a2): dst[i] = table[src[i]] (bytes), table = 0x08C92BC0; t0 = dst, t1 = table.
void func_08B1222C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    ctx.gpr[8] = destination;
    if (count == 0u) return;
    const u32 table = 0x08C92BC0u;
    ctx.gpr[9] = table;
    u32 i = 0u;
    u32 index = 0u;
    u32 value = 0u;
    do {
        index = byte_at(rt, source + i);
        value = byte_at(rt, table + index);
        set_byte(rt, destination + i, value);
        ++i;
    } while (i != count);
    ctx.gpr[2] = value;
    ctx.gpr[3] = table + index;
    ctx.gpr[4] = destination + count - 1u;
    ctx.gpr[7] = count;
}
void func_08B19390(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 third = ctx.gpr[6];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x08B1935Cu, {self});
    }
    tail_call(ctx, 0x08B18BCCu, {self, result, third});
}
void func_08B19FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B34888u); G[2] = 1u; G[4] = G[16]; store8(G[16] + 0x2Cu, 1u); call_here(rt, ctx, 0x08B34CA0u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B34B24u); }
void func_08B1C104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = 1u << (G[5] & 31u); G[6] = word(rt, G[4]); G[3] = G[7] | G[6]; G[5] = 0u; put(rt, G[4], G[3]); G[2] = 1u; }
void func_08B1C324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = 1u << (G[5] & 31u); G[6] = word(rt, G[4]); G[3] = G[7] | G[6]; G[5] = 0u; put(rt, G[4], G[3]); G[2] = 1u; }
// 0x08B1C7A8: *self = 0x08CD9340; 0x08B1C68C(self, a1, -1, -1); then tail-calls 0x08B34DA0(self + 4).
void func_08B1C7A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD9340u);
        call(rt, ctx, 0x08B1C68Cu, {self, ctx.gpr[5], 0xFFFFFFFFu, 0xFFFFFFFFu});
    }
    tail_call(ctx, 0x08B34DA0u, {self + 4u});
}
void func_08B1EFBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), bits_of(f21)); ctx.fpr[21] = ctx.fpr[12]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[13]; call_here(rt, ctx, 0x08B1EF70u); ctx.fpr[20] = ctx.fpr[20] - ctx.fpr[21]; ctx.fpr[20] = psp_mul(ctx.fpr[20], ctx.fpr[0]); ctx.fpr[0] = ctx.fpr[21] + ctx.fpr[20]; } ctx.fpr[21] = f21; ctx.fpr[20] = f20; }
void func_08B2171C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B21710u, {self});
    }
    tail_call(ctx, 0x08B79A88u, {self, source, load16(source)});
}
void func_08B21858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B217A0u, {self});
    }
    tail_call(ctx, 0x08B79A88u, {self, source, load16(source)});
}
// Calls 0x08B215B8 on the record at 0x08D68B7C (a1-t0 zero) in a 16-byte frame with s0 = its high half, then tail-jumps to 0x08B21C74.
void func_08B21CA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = high_half(0x08D68B7Cu);
        ctx.gpr[4] = 0x08D68B7Cu;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 0u;
        ctx.gpr[8] = 0u;
        call_here(rt, ctx, 0x08B215B8u);
        ctx.gpr[4] = 0x08D68B7Cu;
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B21C74u, {});
}
// Damped step on the three floats at a0 (x, y, z), k = f12, damping = f13: x is cleared, s = y + x*k,
// y' = s - s*(k*f13) is stored at +4, z' = z + k*y' at +8. v0 = a0.
void func_08B28F50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const float k = ctx.fpr[12];
    const float x = float_at(rt, record);
    float y = float_at(rt, record + 4u);
    float z = float_at(rt, record + 8u);
    put(rt, record, 0u);
    const float xk = psp_mul(x, k);
    ctx.fpr[1] = xk;
    const float sum = y + xk;
    const float scale = psp_mul(k, ctx.fpr[13]);
    const float product = psp_mul(sum, scale);
    y = sum - product;
    ctx.fpr[12] = psp_mul(k, y);
    z = z + ctx.fpr[12];
    ctx.fpr[13] = product;
    ctx.fpr[0] = y;
    ctx.fpr[2] = z;
    ctx.gpr[2] = record;
    put(rt, record + 4u, bits_of(y));
    put(rt, record + 8u, bits_of(z));
}
void func_08B2C3F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDA710u);
        call(rt, ctx, 0x08B2C2E0u, {self});
        call(rt, ctx, 0x08B2C2D8u, {self + 0x58u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// Only when t0 is 0x18 does anything happen: calls 0x08B3F098 with a0 = a0 + 0x8DC, a2 and a3 read from the object in a3
// (+8, +0xC); a non-null result gets byte +5 set to 1 and is returned as 1. When t0 is not 0x18 it returns 0x18 at once.
void func_08B41320(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4] + 0x8DCu;
    const u32 second = ctx.gpr[5];
    const u32 source = ctx.gpr[7];
    const u32 kind = ctx.gpr[8];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 0x18u;
    ctx.gpr[4] = owner;
    if (kind != 0x18u) return;
    const u32 third = word(rt, source + 8u);
    const u32 fourth = word(rt, source + 0xCu);
    const u32 found = call_set(rt, ctx, 0x08B3F098u, {owner, second, third, fourth});
    ctx.gpr[3] = found;
    if (found == 0u) return;
    ctx.gpr[2] = 1u;
    set_byte(rt, found + 5u, 1u);
}
void func_08B41F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] & 0xFFFFu; G[5] = sext(G[17], 16u); G[16] = G[4]; call_here(rt, ctx, 0x08B41E58u); G[4] = G[16] + 0x8DCu; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3F4D0u); }
// When the word at +0x4898 of a0 is not negative: calls 0x08C7AEE8 with that word as a0, then stores -1 there.
void func_08B46880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 handle = word(rt, self + 0x4898u);
    ctx.gpr[2] = handle;
    ctx.gpr[4] = handle;
    if (static_cast<s32>(handle) >= 0) {
        call_set(rt, ctx, 0x08C7AEE8u, {handle});
        ctx.gpr[3] = 0xFFFFFFFFu;
        put(rt, self + 0x4898u, 0xFFFFFFFFu);
    }
}
// Calls 0x08B51EE8 on a0. A nonzero result returns a0 + 4; a zero one sets byte +0x24 to 1 and returns 0.
void func_08B51F38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = ctx.gpr[4];
        call_here(rt, ctx, 0x08B51EE8u);
        ctx.gpr[3] = ctx.gpr[16] + 4u;
        if (ctx.gpr[2] == 0u) {
            ctx.gpr[2] = 1u;
            set_byte(rt, ctx.gpr[16] + 0x24u, 1u);
            ctx.gpr[3] = 0u;
        }
        ctx.gpr[2] = ctx.gpr[3];
    }
    ctx.gpr[16] = saved_s0;
}
void func_08B56384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[4] + 0xD10u); G[2] = word(rt, G[4] + 0xD18u); G[3] = word(rt, G[4] + 0xD1Cu); G[5] <<= 2; G[8] = word(rt, G[4] + 0xD20u); G[9] = word(rt, G[4] + 0xD24u); G[5] += G[4]; G[6] = G[4]; G[4] = word(rt, G[5] + 0xD00u); G[2] |= G[8]; G[3] |= G[9]; put(rt, G[6] + 0xD18u, G[2]); G[5] = G[4]; put(rt, G[6] + 0xD1Cu, G[3]); jump(ctx, 0x08B57F2Cu); }
void func_08B5B48C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CDAE40u);
    call(rt, ctx, 0x08C7464Cu, {self + 4u});
}
void func_08B5B4F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CDAE40u);
    call(rt, ctx, 0x08C7464Cu, {self + 4u});
}
void func_08B5E9F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CDAEC8u);
    call(rt, ctx, 0x08C7464Cu, {self + 4u});
}
void func_08B5EA48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CDAEC8u);
    call(rt, ctx, 0x08C7464Cu, {self + 4u});
}
void func_08B5EE00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CDAEE0u);
    call(rt, ctx, 0x08C7464Cu, {self + 4u});
}
void func_08B5EE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CDAEE0u);
    call(rt, ctx, 0x08C7464Cu, {self + 4u});
}
void func_08B5C018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[4]; G[8] = G[5]; if (G[4] == G[6]) return; G[3] = word(rt, G[6] + 4u); G[5] = word(rt, G[5] + 4u); G[4] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[3]); G[2] = word(rt, G[8] + 4u); put(rt, G[3], G[7]); put(rt, G[6] + 4u, G[2]); put(rt, G[5], G[6]); put(rt, G[8] + 4u, G[4]); put(rt, G[4], G[8]); }
void func_08B617A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B61664u); G[4] = G[2]; G[5] = G[16]; G[6] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B61484u); }
void func_08B77A54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = high_half(0x08D72D08u); G[3] = word(rt, 0x08D72D08u); G[4] = G[3]; if (G[3] != 0u) { call_here(rt, ctx, 0x08C7A978u); put(rt, 0x08D72D08u, 0u); } } G[16] = s0; }
void func_08B78040(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x08B796C4u, {self});
    }
    tail_call(ctx, 0x08B77F84u, {result, self, second});
}
void func_08B78750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x08B796C4u, {self});
    }
    tail_call(ctx, 0x08B7865Cu, {result, self, second});
}
void func_08B79794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x08B796C4u, {self});
    }
    tail_call(ctx, 0x08B796E8u, {result, self, second});
}
// Table 0x08D740EC of words: when a0 < 4 (unsigned) calls 0x08C7ABC0 with a0 = table[a0], a2 = 1, a3 = 0x80440000 and
// v0 = 0x80440010; otherwise returns at once (a2 = 0).
void func_08B831BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    ctx.gpr[8] = 0x08D740ECu;
    ctx.gpr[3] = (index << 2) + ctx.gpr[8];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[7] = 0x80440000u;
        ctx.gpr[6] = index < 4u ? 1u : 0u;
        ctx.gpr[2] = 0x80440010u;
        if (ctx.gpr[6] == 0u) return;
        ctx.gpr[4] = word(rt, ctx.gpr[3]);
        call_here(rt, ctx, 0x08C7ABC0u);
    }
}
void func_08B842AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = high_half(0x08D740F8u); G[6] = word(rt, 0x08D740F8u); GuestFrame frame(ctx, 0x10u); G[3] = 0x80420000u; G[5] = G[4]; G[4] = 0x08D74100u; G[2] = 0x80420100u; if (G[6] == 0u) return; call_here(rt, ctx, 0x08C7B070u); }
// Clears a2 to a byte, calls 0x08B1E334 on the object (a0, kept in s0), sets its vtable to 0x08CBCD78 and the word at +0x14
// to 0, then tail-jumps to 0x08B1E1C0 with a0 = the object.
void func_08B88B64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        call_set(rt, ctx, 0x08B1E334u, {self, second, flag});
        ctx.gpr[2] = 0x08CBCD78u;
        put(rt, self, 0x08CBCD78u);
        put(rt, self + 0x14u, 0u);
    }
    tail_call(ctx, 0x08B1E1C0u, {self});
}
void func_08B9EE08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    clone_small(rt, ctx, 0x08CC0140u, false);
}
void func_08B9EE44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    clone_small(rt, ctx, 0x08CC0058u, false);
}
// Allocates 8 bytes (0x08B62344), sets its vtable to 0x08CC02C0 and copies the float at +4 of a0 to +4 of the new object;
// v0 = the new object.
void func_08B9EE80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = ctx.gpr[4];
        ctx.gpr[4] = 8u;
        call_here(rt, ctx, 0x08B62344u);
        ctx.gpr[3] = 0x08CC02C0u;
        put(rt, ctx.gpr[2], ctx.gpr[3]);
        ctx.fpr[0] = float_at(rt, ctx.gpr[16] + 4u);
        put(rt, ctx.gpr[2] + 4u, bits_of(ctx.fpr[0]));
    }
    ctx.gpr[16] = saved_s0;
}
void func_08B9EEBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    clone_small(rt, ctx, 0x08CC0010u, false);
}
void func_08B9EEF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    clone_small(rt, ctx, 0x08CC0EB8u, true);
}
// Allocates 8 bytes (0x08B62344) holding the vtable 0x08CC3CC8 and a copy of the float member at +4 of self.
void func_08BB9AA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {8u});
        put(rt, object, 0x08CC3CC8u);
        put(rt, object + 4u, bits_of(float_at(rt, self + 4u)));
    }
    ctx.gpr[16] = saved_s0;
}
void func_08BC33B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    clone_small(rt, ctx, 0x08CC4F98u, true);
}
void func_08BC33EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    clone_small(rt, ctx, 0x08CC5100u, false);
}
// Allocates 8 bytes (0x08B62344) holding the vtable 0x08CC5070 and a copy of the halfword member at +4 of self.
void func_08BC3428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {8u});
        put(rt, object, 0x08CC5070u);
        set_half(rt, object + 4u, load16(self + 4u));
    }
    ctx.gpr[16] = saved_s0;
}
// Allocates 8 bytes (0x08B62344) holding the vtable 0x08CC5028 and a copy of the byte member at +4 of self.
void func_08BC3464(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {8u});
        put(rt, object, 0x08CC5028u);
        set_byte(rt, object + 4u, load8(self + 4u));
    }
    ctx.gpr[16] = saved_s0;
}
// Allocates 8 bytes (0x08B62344) holding the vtable 0x08CC50B8 and a copy of the halfword member at +4 of self.
void func_08BC34A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {8u});
        put(rt, object, 0x08CC50B8u);
        set_half(rt, object + 4u, load16(self + 4u));
    }
    ctx.gpr[16] = saved_s0;
}
// Allocates 8 bytes (0x08B62344) holding the vtable 0x08CC4FE0 and a copy of the byte member at +4 of self.
void func_08BC34DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {8u});
        put(rt, object, 0x08CC4FE0u);
        set_byte(rt, object + 4u, load8(self + 4u));
    }
    ctx.gpr[16] = saved_s0;
}
// Stores the vtable 0x08CC6CE0 at self, calls 0x08965A3C(self), then tail-calls 0x08A5BC54(self, 0x34, 4).
void func_08BE72E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC6CE0u);
        call(rt, ctx, 0x08965A3Cu, {self});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08A5BC54u, {self, 0x34u, 4u});
}
// Copies the two floats at `source` into a stack pair and calls 0x089762F4(self, &pair); returns self.
void func_08BE90D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first = bits_of(float_at(rt, source));
        const u32 second = bits_of(float_at(rt, source + 4u));
        put(rt, frame.at(0x0u), first);
        put(rt, frame.at(0x4u), second);
        call(rt, ctx, 0x089762F4u, {self, frame.at(0u)});
        ctx.gpr[2] = self;
    }
    ctx.gpr[16] = saved_s0;
}
void func_08BE9218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[6] = G[16] + 4u; G[4] = G[5]; G[7] = 0u; G[5] = G[16]; G[8] = 0u; call_here(rt, ctx, 0x08969B98u); G[2] = G[16]; } G[16] = s0; }
void func_08BE93EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[7] = G[16]; G[4] = G[5]; G[8] = G[16] + 4u; G[6] = 0u; G[5] = 0u; call_here(rt, ctx, 0x0896A35Cu); G[2] = G[16]; } G[16] = s0; }
void func_08BE9428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[6] = G[16] + 4u; G[4] = G[5]; G[7] = 0u; G[5] = G[16]; G[8] = 0u; call_here(rt, ctx, 0x0896A35Cu); G[2] = G[16]; } G[16] = s0; }
// Base constructor 0x08B1E334(self, a1, a2 & 0xFF), vtable 0x08CD1D40 at self, self+0x14 = 0, then tail-call 0x08B1E1C0(self).
void func_08C1A47C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[6] &= 0xFFu;
        call(rt, ctx, 0x08B1E334u, {self});
        put(rt, self, 0x08CD1D40u);
        put(rt, self + 0x14u, 0u);
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B1E1C0u, {self});
}
// Base constructor 0x08B1E334(self, a1, a2 & 0xFF), vtable 0x08CD0E18 at self, self+0x14 = 0, then tail-call 0x08B1E1C0(self).
void func_08C1A4FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[6] &= 0xFFu;
        call(rt, ctx, 0x08B1E334u, {self});
        put(rt, self, 0x08CD0E18u);
        put(rt, self + 0x14u, 0u);
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B1E1C0u, {self});
}
// Stores the vtable 0x08CD4610 at self, calls 0x08A86D24(self), then tail-calls 0x08A5BC54(self, 0x14, 4).
void func_08C2D8E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD4610u);
        call(rt, ctx, 0x08A86D24u, {self});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08A5BC54u, {self, 0x14u, 4u});
}
// Stores the vtable 0x08CB7440 at self, calls 0x08A7D4E4(self), then tail-calls 0x08A5BC54(self, 0x38, 4).
void func_08C306D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CB7440u);
        call(rt, ctx, 0x08A7D4E4u, {self});
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08A5BC54u, {self, 0x38u, 4u});
}
// Base constructor 0x08B1E334(self, a1, a2 & 0xFF), vtable 0x08CD1DB8 at self, self+0x14 = 0, then tail-call 0x08B1E1C0(self).
void func_08C3C1F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[6] &= 0xFFu;
        call(rt, ctx, 0x08B1E334u, {self});
        put(rt, self, 0x08CD1DB8u);
        put(rt, self + 0x14u, 0u);
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B1E1C0u, {self});
}
// Base constructor 0x08B1E334(self, a1, a2 & 0xFF), vtable 0x08CD1D88 at self, self+0x14 = 0, then tail-call 0x08B1E1C0(self).
void func_08C3DF3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[6] &= 0xFFu;
        call(rt, ctx, 0x08B1E334u, {self});
        put(rt, self, 0x08CD1D88u);
        put(rt, self + 0x14u, 0u);
    }
    ctx.gpr[16] = saved_s0;
    tail_call(ctx, 0x08B1E1C0u, {self});
}
void func_08C5250C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; ctx.fpr[1] = -1.0f; G[1] = 0x3F800000u; ctx.fpr[0] = 1.0f; if (ctx.fpr[12] < ctx.fpr[1]) ctx.fpr[12] = ctx.fpr[1]; else if (ctx.fpr[0] < ctx.fpr[12]) ctx.fpr[12] = ctx.fpr[0]; jump(ctx, 0x08B49D98u); }
// Reads the word at *(self+8) + 0x30 and returns it assembled byte by byte (the original's byte-load idiom).
void func_08C58B24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 inner = word(rt, ctx.gpr[4] + 8u);
    put(rt, frame.at(0u), word(rt, inner + 0x30u));
    const u32 b0 = load8(frame.at(0u));
    const u32 b1 = load8(frame.at(1u));
    const u32 b2 = load8(frame.at(2u));
    const u32 b3 = load8(frame.at(3u));
    ctx.gpr[2] = b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}
// Reads the word at *(self+8) + 0x34 and returns it assembled byte by byte (the original's byte-load idiom).
void func_08C58B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 inner = word(rt, ctx.gpr[4] + 8u);
    put(rt, frame.at(0u), word(rt, inner + 0x34u));
    const u32 b0 = load8(frame.at(0u));
    const u32 b1 = load8(frame.at(1u));
    const u32 b2 = load8(frame.at(2u));
    const u32 b3 = load8(frame.at(3u));
    ctx.gpr[2] = b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}
// Reads the word at *(self+8) + 0x30 and returns it assembled byte by byte (the original's byte-load idiom).
void func_08C58DBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 inner = word(rt, ctx.gpr[4] + 8u);
    put(rt, frame.at(0u), word(rt, inner + 0x30u));
    const u32 b0 = load8(frame.at(0u));
    const u32 b1 = load8(frame.at(1u));
    const u32 b2 = load8(frame.at(2u));
    const u32 b3 = load8(frame.at(3u));
    ctx.gpr[2] = b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}
// Reads the word at *(self+8) + 0x34 and returns it assembled byte by byte (the original's byte-load idiom).
void func_08C58DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 inner = word(rt, ctx.gpr[4] + 8u);
    put(rt, frame.at(0u), word(rt, inner + 0x34u));
    const u32 b0 = load8(frame.at(0u));
    const u32 b1 = load8(frame.at(1u));
    const u32 b2 = load8(frame.at(2u));
    const u32 b3 = load8(frame.at(3u));
    ctx.gpr[2] = b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}
// If the signed word at *(self) - 4 is non-negative, calls 0x08C75524(self); returns the (reloaded) word at self.
void func_08C75648(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<s32>(word(rt, word(rt, self) - 4u)) >= 0) {
            call(rt, ctx, 0x08C75524u, {self});
        }
        ctx.gpr[2] = word(rt, self);
    }
    ctx.gpr[16] = saved_s0;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_180
} // namespace gt::game

#define HOT180(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_180::name, gt::ReturnKind::kind)
HOT180(0x0880A574u, func_0880A574, Word);
HOT180(0x0880A538u, func_0880A538, Word);
HOT180(0x0880D670u, func_0880D670, Word);
HOT180(0x0880D6ACu, func_0880D6AC, Word);
HOT180(0x089A2564u, func_089A2564, Word);
HOT180(0x0881FC44u, func_0881FC44, Word);
HOT180(0x0883A49Cu, func_0883A49C, Word);
HOT180(0x08858870u, func_08858870, Word);
HOT180(0x08858958u, func_08858958, Word);
HOT180(0x0885BE34u, func_0885BE34, Word);
HOT180(0x0886B130u, func_0886B130, Word);
HOT180(0x088712FCu, func_088712FC, Word);
HOT180(0x088715D8u, func_088715D8, Word);
// HOT180(0x088757B0u, func_088757B0, Word);  // no comparable synthetic case yet
HOT180(0x088758C0u, func_088758C0, Word);
HOT180(0x0887BE64u, func_0887BE64, Word);
HOT180(0x0887BF44u, func_0887BF44, Word);
// HOT180(0x0887E978u, func_0887E978, Word);  // no comparable synthetic case yet
HOT180(0x0888FE78u, func_0888FE78, Word);
HOT180(0x08891140u, func_08891140, Word);
HOT180(0x08891290u, func_08891290, Word);
HOT180(0x08892BA4u, func_08892BA4, Word);
HOT180(0x08895544u, func_08895544, Word);
HOT180(0x08895A88u, func_08895A88, Word);
// HOT180(0x0889968Cu, func_0889968C, Word);  // no comparable synthetic case yet
// HOT180(0x0889A054u, func_0889A054, Word);  // no comparable synthetic case yet
HOT180(0x088D43A8u, func_088D43A8, Word);
HOT180(0x088D59B8u, func_088D59B8, Word);
// HOT180(0x088DC784u, func_088DC784, Word);  // no comparable synthetic case yet
HOT180(0x088E4B80u, func_088E4B80, Word);
HOT180(0x088EBCFCu, func_088EBCFC, Word);
HOT180(0x088ECAD0u, func_088ECAD0, Word);
HOT180(0x088F0FBCu, func_088F0FBC, Word);
// HOT180(0x0891352Cu, func_0891352C, Word);  // no comparable synthetic case yet
HOT180(0x0891FF58u, func_0891FF58, Word);
HOT180(0x08930074u, func_08930074, Word);
HOT180(0x08931BFCu, func_08931BFC, Word);
HOT180(0x08938FCCu, func_08938FCC, Word);
HOT180(0x0893A02Cu, func_0893A02C, Word);
HOT180(0x0895064Cu, func_0895064C, Word);
HOT180(0x0898D8D4u, func_0898D8D4, Word);
HOT180(0x0899D06Cu, func_0899D06C, Word);
HOT180(0x0899D108u, func_0899D108, Word);
HOT180(0x089AB3B0u, func_089AB3B0, Word);
HOT180(0x089C1674u, func_089C1674, Word);
HOT180(0x089C4180u, func_089C4180, Word);
HOT180(0x089C4144u, func_089C4144, Word);
HOT180(0x089C4AA0u, func_089C4AA0, Word);
HOT180(0x089D027Cu, func_089D027C, Word);
HOT180(0x089D7294u, func_089D7294, Word);
HOT180(0x089E4B7Cu, func_089E4B7C, Word);
HOT180(0x089E556Cu, func_089E556C, Float);
HOT180(0x089E55A8u, func_089E55A8, Float);
HOT180(0x089FE390u, func_089FE390, Word);
HOT180(0x08A035DCu, func_08A035DC, Word);
HOT180(0x08A1804Cu, func_08A1804C, Word);
HOT180(0x08A20A68u, func_08A20A68, Word);
HOT180(0x08A34F08u, func_08A34F08, Word);
HOT180(0x08A35088u, func_08A35088, Word);
HOT180(0x08A37D94u, func_08A37D94, Word);
HOT180(0x08A38BE0u, func_08A38BE0, Float);
HOT180(0x08A38F98u, func_08A38F98, Word);
HOT180(0x08A3EA24u, func_08A3EA24, Word);
HOT180(0x08A3EADCu, func_08A3EADC, Word);
HOT180(0x08A44460u, func_08A44460, Word);
HOT180(0x08A44424u, func_08A44424, Word);
HOT180(0x08A4455Cu, func_08A4455C, Word);
HOT180(0x08A527E8u, func_08A527E8, Word);
HOT180(0x08A68E00u, func_08A68E00, Word);
// HOT180(0x08A7CB20u, func_08A7CB20, Word);  // no comparable synthetic case yet
HOT180(0x08A9AAD4u, func_08A9AAD4, Word);
HOT180(0x08A9E268u, func_08A9E268, Word);
// HOT180(0x08AA6298u, func_08AA6298, Word);  // no comparable synthetic case yet
HOT180(0x08ABDCBCu, func_08ABDCBC, Word);
// HOT180(0x08AC0124u, func_08AC0124, Word);  // no comparable synthetic case yet
HOT180(0x08ACA460u, func_08ACA460, Word);
HOT180(0x08AD1DB0u, func_08AD1DB0, Word);
HOT180(0x08AD1DECu, func_08AD1DEC, Word);
HOT180(0x08AFB0BCu, func_08AFB0BC, Word);
HOT180(0x08AD5358u, func_08AD5358, Word);
HOT180(0x08AD589Cu, func_08AD589C, Word);
HOT180(0x08AE4B68u, func_08AE4B68, Word);
HOT180(0x08AE9EFCu, func_08AE9EFC, DoubleWord);
// HOT180(0x08AEEEB8u, func_08AEEEB8, Word);  // no comparable synthetic case yet
HOT180(0x08AF569Cu, func_08AF569C, Word);
HOT180(0x08AFB02Cu, func_08AFB02C, Word);
HOT180(0x08AFB2A8u, func_08AFB2A8, Word);
HOT180(0x08AFB160u, func_08AFB160, Word);
HOT180(0x08AFB204u, func_08AFB204, Word);
HOT180(0x08AFB360u, func_08AFB360, Word);
HOT180(0x08AFB324u, func_08AFB324, Word);
HOT180(0x08B08AE0u, func_08B08AE0, Word);
// HOT180(0x08B0E31Cu, func_08B0E31C, Word);  // no comparable synthetic case yet
// HOT180(0x08B0EC2Cu, func_08B0EC2C, Word);  // no comparable synthetic case yet
// HOT180(0x08B10474u, func_08B10474, Word);  // no comparable synthetic case yet
HOT180(0x08B10A40u, func_08B10A40, Word);
HOT180(0x08B11E3Cu, func_08B11E3C, Word);
HOT180(0x08B1222Cu, func_08B1222C, Word);
HOT180(0x08B19390u, func_08B19390, Word);
// HOT180(0x08B19FB0u, func_08B19FB0, Word);  // no comparable synthetic case yet
HOT180(0x08B1C104u, func_08B1C104, Word);
HOT180(0x08B1C324u, func_08B1C324, Word);
HOT180(0x08B1C7A8u, func_08B1C7A8, Word);
HOT180(0x08B1EFBCu, func_08B1EFBC, Float);
HOT180(0x08B2171Cu, func_08B2171C, Word);
HOT180(0x08B21858u, func_08B21858, Word);
HOT180(0x08B21CA4u, func_08B21CA4, Word);
HOT180(0x08B28F50u, func_08B28F50, Word);
HOT180(0x08B2C3F0u, func_08B2C3F0, Word);
HOT180(0x08B41320u, func_08B41320, Word);
// HOT180(0x08B41F70u, func_08B41F70, Word);  // no comparable synthetic case yet
HOT180(0x08B46880u, func_08B46880, Word);
HOT180(0x08B51F38u, func_08B51F38, Word);
// HOT180(0x08B56384u, func_08B56384, Word);  // no comparable synthetic case yet
HOT180(0x08B5B48Cu, func_08B5B48C, Word);
HOT180(0x08B5B4F4u, func_08B5B4F4, Word);
HOT180(0x08B5E9F8u, func_08B5E9F8, Word);
HOT180(0x08B5EA48u, func_08B5EA48, Word);
HOT180(0x08B5EE00u, func_08B5EE00, Word);
HOT180(0x08B5EE50u, func_08B5EE50, Word);
// HOT180(0x08B5C018u, func_08B5C018, Word);  // no comparable synthetic case yet
// HOT180(0x08B617A8u, func_08B617A8, Word);  // no comparable synthetic case yet
HOT180(0x08B77A54u, func_08B77A54, Word);
HOT180(0x08B78040u, func_08B78040, Word);
HOT180(0x08B78750u, func_08B78750, Word);
HOT180(0x08B79794u, func_08B79794, Word);
HOT180(0x08B831BCu, func_08B831BC, Word);
HOT180(0x08B842ACu, func_08B842AC, Word);
HOT180(0x08B88B64u, func_08B88B64, Word);
HOT180(0x08B9EE08u, func_08B9EE08, Word);
HOT180(0x08B9EE44u, func_08B9EE44, Word);
HOT180(0x08B9EE80u, func_08B9EE80, Word);
HOT180(0x08B9EEBCu, func_08B9EEBC, Word);
HOT180(0x08B9EEF8u, func_08B9EEF8, Word);
HOT180(0x08BB9AA8u, func_08BB9AA8, Word);
HOT180(0x08BC33B0u, func_08BC33B0, Word);
HOT180(0x08BC33ECu, func_08BC33EC, Word);
HOT180(0x08BC3428u, func_08BC3428, Word);
HOT180(0x08BC3464u, func_08BC3464, Word);
HOT180(0x08BC34A0u, func_08BC34A0, Word);
HOT180(0x08BC34DCu, func_08BC34DC, Word);
HOT180(0x08BE72E0u, func_08BE72E0, Word);
HOT180(0x08BE90D8u, func_08BE90D8, Word);
HOT180(0x08BE9218u, func_08BE9218, Word);
HOT180(0x08BE93ECu, func_08BE93EC, Word);
HOT180(0x08BE9428u, func_08BE9428, Word);
HOT180(0x08C1A47Cu, func_08C1A47C, Word);
HOT180(0x08C1A4FCu, func_08C1A4FC, Word);
HOT180(0x08C2D8E0u, func_08C2D8E0, Word);
HOT180(0x08C306D0u, func_08C306D0, Word);
HOT180(0x08C3C1F4u, func_08C3C1F4, Word);
HOT180(0x08C3DF3Cu, func_08C3DF3C, Word);
HOT180(0x08C5250Cu, func_08C5250C, Word);
HOT180(0x08C58B24u, func_08C58B24, Word);
HOT180(0x08C58B60u, func_08C58B60, Word);
HOT180(0x08C58DBCu, func_08C58DBC, Word);
HOT180(0x08C58DF8u, func_08C58DF8, Word);
HOT180(0x08C75648u, func_08C75648, Word);
