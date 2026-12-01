// Hot batch 217: fifty-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_217 {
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
    if (!(value >= -2177483648.0f && value < 2177483648.0f)) return 0x7FFFFFFF;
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

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// 0x089CE5C4 and twelve copies: for mode a2 == 2 only. Builds an object through `init` into the frame slot at sp, takes the object,
// asks the two members of the pair *a3 and *(a3 + 4) for a value (virtual +0x3C, then +`second_method`), hands object and both values
// to `finish` and releases the slot (0x08A5B9EC). The two texts are the messages 0x08A5BB7C gets for a null object / null member.
void combine_member_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 init, u32 text_object, u32 text_member, u32 second_method,
                         u32 finish) {
    const u32 mode = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(0u);
    ctx.gpr[2] = 2u;
    ctx.gpr[4] = slot;
    if (mode != 2u) return;
    call_set(rt, ctx, init, {slot});
    const u32 object = word(rt, slot);
    ctx.gpr[4] = text_object;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 first = word(rt, holder);
    ctx.gpr[4] = text_member;
    if (first == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[3] = word(rt, first);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
    const u32 first_value = call_set(rt, ctx, ctx.gpr[2], {first});
    const u32 second = word(rt, holder + 4u);
    ctx.gpr[4] = text_member;
    if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[3] = word(rt, second);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + second_method);
    const u32 second_value = call_set(rt, ctx, ctx.gpr[2], {second});
    call_set(rt, ctx, finish, {object, first_value, second_value});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
}

// 0x0897DC1C / 0x0897DCEC: the same for two float members (virtual +0x54 on both, results in f0); the pair goes to `finish` in f12 / f13
// and the object in a0. f20 is the original's scratch for the first float and is restored.
void combine_member_floats(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 finish) {
    const u32 mode = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(0u);
    ctx.gpr[2] = 2u;
    ctx.gpr[4] = slot;
    if (mode != 2u) return;
    call_set(rt, ctx, 0x0897DB50u, {slot});
    const u32 object = word(rt, slot);
    ctx.gpr[4] = 0x08CA334Cu;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 first = word(rt, holder);
    ctx.gpr[4] = 0x08CA3300u;
    if (first == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[2] = word(rt, first);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x54u);
    call_set(rt, ctx, ctx.gpr[3], {first});
    const float first_value = ctx.fpr[0];
    const u32 second = word(rt, holder + 4u);
    ctx.gpr[4] = 0x08CA3300u;
    if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[3] = word(rt, second);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x54u);
    call_set(rt, ctx, ctx.gpr[2], {second});
    ctx.fpr[13] = ctx.fpr[0];
    ctx.fpr[12] = first_value;
    call_set(rt, ctx, finish, {object});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
}

// 0x08C5406C and three copies: constructor of an object with a base part (0x08C77004), the vtable 0x08CDAF38, and a member at +0x24
// filled by `fill` (a1, a2); when 0x08B61534 accepts it, a2 / a3 are stored at +0x2C / +0x7C, 0x08C76AA4 runs and the cursor fields
// +4 / +8 / +0xC take the value at +0x78 while +0x10 / +0x14 / +0x18 and the bytes +0x81 / +0x82 are cleared.
void construct_with_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 fill) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 size = ctx.gpr[6];
    const u32 limit = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    call_here(rt, ctx, 0x08C77004u);
    put(rt, self, 0x08CDAF38u);
    ctx.gpr[2] = 0x08CDAF38u;
    call_set(rt, ctx, fill, {self + 0x24u, source, size});
    if (call_set(rt, ctx, 0x08B61534u, {self + 0x24u}) == 0u) return;
    put(rt, self + 0x2Cu, size);
    ctx.gpr[4] = self;
    put(rt, self + 0x7Cu, limit);
    call_here(rt, ctx, 0x08C76AA4u);
    const u32 cursor = word(rt, self + 0x78u);
    ctx.gpr[2] = cursor;
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0xCu, cursor);
    rt.memory().store8(self + 0x81u, 0);
    rt.memory().store8(self + 0x82u, 0);
    put(rt, self + 4u, cursor);
    put(rt, self + 8u, cursor);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x10u, 0u);
}

// 0x08C0AE20 and two copies: for a count a2 > 0, builds an object through `build` into the slot at sp + 4, resolves the bound member
// {a pointer or vtable offset *t0, adjustment *(t0 + 4)} against that object, makes a second object with `make` (frame slot at sp,
// a3), checks it against null (`text`), asks it through `query` and calls the bound member with (object, query result); both slots
// are released (0x08A5B9EC).
void call_bound_with_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 build, u32 make, u32 text, u32 query) {
    const u32 count = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    const u32 holder = ctx.gpr[8];
    GuestFrame frame(ctx, 0x30u);
    const u32 outer = frame.at(4u);
    ctx.gpr[4] = outer;
    const u32 pointer = word(rt, holder);
    const u32 adjustment = word(rt, holder + 4u);
    if (static_cast<s32>(count) <= 0) return;
    u32 member = pointer;
    call_set(rt, ctx, build, {outer});
    const u32 self = word(rt, outer) + sra(adjustment, 1);
    ctx.gpr[3] = adjustment & 1u;
    if ((adjustment & 1u) != 0u) member = word(rt, word(rt, self) + pointer);
    call_set(rt, ctx, make, {frame.at(0u), argument});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[4] = text;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    call_set(rt, ctx, query, {object});
    call_set(rt, ctx, member, {self, ctx.gpr[2]});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {outer});
}

// 0x08C3A340 / 0x08C3A674 (and 0x08C3A1A4, never compared): two bound members of `self` (pointer or vtable offset at +0x14 with
// adjustment +0x18, then +0x1C with +0x20) are applied in turn, the first to *a2 and the second to the first result; the pair of
// results goes to `finish` with the slot at sp, which is copied into a1 when it is not the slot itself (0x08A5BAD8).
void apply_bound_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 finish) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    const u32 base_slot = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 first_adjustment = word(rt, self + 0x18u);
    const u32 base = word(rt, base_slot);
    const u32 first_pointer = word(rt, self + 0x14u);
    ctx.gpr[7] = first_adjustment;
    ctx.gpr[6] = base;
    ctx.gpr[5] = first_pointer;
    ctx.gpr[4] = base + sra(first_adjustment, 1);
    ctx.gpr[3] = first_adjustment & 1u;
    ctx.gpr[2] = first_pointer;
    if ((first_adjustment & 1u) != 0u) ctx.gpr[2] = word(rt, word(rt, ctx.gpr[4]) + first_pointer);
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 first_result = ctx.gpr[2];
    ctx.gpr[5] = first_result;
    const u32 second_adjustment = word(rt, self + 0x20u);
    const u32 half = sra(second_adjustment, 1);
    ctx.gpr[3] = half;
    ctx.gpr[2] = second_adjustment & 1u;
    ctx.gpr[4] = first_result + half;
    if ((second_adjustment & 1u) != 0u) {
        const u32 second_pointer = word(rt, self + 0x1Cu);
        ctx.gpr[3] = second_pointer;
        ctx.gpr[2] = word(rt, word(rt, ctx.gpr[4]) + second_pointer);
    } else {
        ctx.gpr[2] = word(rt, self + 0x1Cu);
        ctx.gpr[4] = half + first_result;
    }
    call_here(rt, ctx, ctx.gpr[2]);
    ctx.gpr[6] = ctx.gpr[2];
    call_set(rt, ctx, finish, {slot, first_result, ctx.gpr[6], ctx.gpr[3]});
    ctx.gpr[4] = target;
    if (target != slot) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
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

void func_088261CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = frame.at(4u); G[19] = G[4]; G[4] = G[17]; G[18] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x088248E4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C99B4Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; G[17] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); G[4] = 0x08C99B24u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x0885BCA8u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088977E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[6] = 0x8Cu; G[16] = word(rt, G[4]); G[17] = word(rt, G[5]); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B36170u); G[4] = G[16] + 0x8Cu; G[5] = G[17] + 0x8Cu; G[6] = 0x10u; do { if (G[2] != 0u) { G[6] = 0u; break; } call_here(rt, ctx, 0x08B36170u); G[6] = 0u; if (G[2] != 0u) break; G[2] = word(rt, G[17] + 0x9Cu); put(rt, frame.at(0u), G[2]); G[2] = __builtin_bswap32(G[2]); G[3] = __builtin_bswap32(word(rt, G[16] + 0x9Cu)); if (G[3] != G[2]) break; G[4] = G[16] + 0xA0u; G[5] = G[17] + 0xA0u; G[6] = 0x10u; bool skip = false; if (G[3] == 0u) { G[2] = __builtin_bswap32(word(rt, G[16] + 0xA4u)); if (G[2] != 0u) { G[3] = sext(load8(G[16] + 0xB0u), 8); skip = true; } } if (!skip) { call_here(rt, ctx, 0x08B36170u); G[6] = 0u; if (G[2] != 0u) break; G[3] = sext(load8(G[16] + 0xB0u), 8); } G[2] = sext(load8(G[17] + 0xB0u), 8); G[6] = 1u; if (G[3] != G[2]) { G[6] = 0u; break; } G[3] = sext(load8(G[16] + 0xB1u), 8); G[2] = sext(load8(G[17] + 0xB1u), 8); if (G[3] != G[2]) G[6] = 0u; } while (false); G[2] = G[6]; } G[16] = s0; G[17] = s1; }
void func_088A083C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x60u); G[2] = G[4]; G[16] = frame.at(0x18u); G[3] = word(rt, G[4] + 8u); put(rt, frame.at(0x30u), G[5]); G[4] = frame.at(0xCu); G[5] = G[3] + 0x1Cu; ctx.fpr[0] = float_at(rt, G[3] + 0x1Cu); G[17] = word(rt, G[2] + 0xCu); ctx.fpr[12] = float_at(rt, G[2] + 0x10u); put_float(rt, frame.at(0xCu), ctx.fpr[0]); G[18] = G[17] + 0x1Cu; ctx.fpr[1] = float_at(rt, G[5] + 4u); ctx.fpr[20] = float_at(rt, G[2] + 0x14u); put_float(rt, frame.at(0x10u), ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[5] + 8u); put_float(rt, frame.at(0x14u), ctx.fpr[0]); call_here(rt, ctx, 0x08B4A5E8u); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[1] = float_at(rt, G[17] + 0x1Cu); G[4] = frame.at(0u); put_float(rt, frame.at(0u), ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[18] + 4u); put_float(rt, frame.at(4u), ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[18] + 8u); put_float(rt, frame.at(8u), ctx.fpr[1]); call_here(rt, ctx, 0x08B4A5E8u); G[4] = G[16]; ctx.fpr[0] = float_at(rt, frame.at(0xCu)); ctx.fpr[1] = float_at(rt, frame.at(0x10u)); G[5] = G[16]; put_float(rt, frame.at(0x18u), ctx.fpr[0]); G[6] = frame.at(0u); ctx.fpr[0] = float_at(rt, frame.at(0x14u)); put_float(rt, frame.at(0x1Cu), ctx.fpr[1]); put_float(rt, frame.at(0x20u), ctx.fpr[0]); call_here(rt, ctx, 0x08B4AA34u); G[5] = G[16]; G[4] = frame.at(0x30u); call_here(rt, ctx, 0x08BADADCu); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_08938428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[4]; G[20] = G[6]; G[18] = load8(G[5]); G[19] = G[5] + 1u; if (static_cast<std::int32_t>(G[18]) > 0) { G[17] = 0u; G[16] = 0u; do { G[3] = static_cast<std::int32_t>(G[16]) < 0 ? 1u : 0u; G[2] = G[16] + 7u; if (G[3] == 0u) G[2] = G[16]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[2] = G[19] + G[2]; G[4] = load8(G[2] + 1u); G[3] = load8(G[2]); G[6] = load8(G[2] + 2u); G[8] = load8(G[2] + 3u); G[7] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 31) >> 29; G[4] <<= 8; G[5] = G[16] + G[7]; G[3] += G[4]; G[6] <<= 16; G[3] += G[6]; G[8] <<= 24; G[5] &= 7u; G[3] += G[8]; G[5] -= G[7]; G[6] = G[20] + G[17]; G[5] = G[3] >> (G[5] & 31u); G[4] = G[21]; call_here(rt, ctx, 0x089383E4u); G[17] += 1u; G[16] += G[2]; } while (G[18] != G[17]); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_0897DC1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_floats(rt, ctx, 0x0897D704u); }
void func_089CE5C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x30u, 0x089CE564u); }
void func_08A29268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); if (G[16] == 0u) { G[4] = 0x08CAB54Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = frame.at(8u); G[2] = word(rt, G[3] + 0xCu); G[5] = G[16]; call_here(rt, ctx, G[2]); G[4] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08B1D7BCu); G[4] = word(rt, frame.at(8u)); if (G[2] != 0u) { G[5] = 0u; G[16] = frame.at(4u); call_here(rt, ctx, 0x08B1D900u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(8u)); } G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } } } G[16] = s0; G[17] = s1; }
void func_08BFE808(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x18u; G[20] = G[6]; G[19] = G[18] + 4u; G[17] = G[7]; G[21] = 1u; if (G[5] == 0u && G[6] != G[19]) { G[2] = word(rt, G[7]); G[3] = word(rt, G[6] + 0x10u); G[2] = G[2] < G[3] ? 1u : 0u; G[21] = G[2] != 0u ? 1u : 0u; } G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[2] += 0x10u; G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[5] = G[17] + 4u; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5D424u); } G[4] = G[21]; G[6] = G[20]; G[7] = G[19]; G[5] = G[16]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[18] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[18] + 0x14u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08BFFAFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[21] = frame.at(4u); G[4] = G[21]; G[20] = G[7]; G[18] = word(rt, G[8]); G[16] = word(rt, G[8] + 4u); if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = G[18]; call_here(rt, ctx, 0x089BEE4Cu); G[2] = word(rt, frame.at(4u)); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[3] = G[16] & 1u; G[17] = G[2] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[17]); G[2] += G[18]; G[19] = word(rt, G[2]); } G[4] = frame.at(0u); G[5] = G[20]; call_here(rt, ctx, 0x08A85940u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA5EACu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A855E8u); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, G[19]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C0AC4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[21] = frame.at(4u); G[4] = G[21]; G[20] = G[7]; G[18] = word(rt, G[8]); G[16] = word(rt, G[8] + 4u); if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = G[18]; call_here(rt, ctx, 0x089EE140u); G[2] = word(rt, frame.at(4u)); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[3] = G[16] & 1u; G[17] = G[2] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[17]); G[2] += G[18]; G[19] = word(rt, G[2]); } G[4] = frame.at(0u); G[5] = G[20]; call_here(rt, ctx, 0x08A87CD8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA7EC8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A87824u); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[17]; call_here(rt, ctx, G[19]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C0AE20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[21] = frame.at(4u); G[4] = G[21]; G[20] = G[7]; G[18] = word(rt, G[8]); G[16] = word(rt, G[8] + 4u); if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = G[18]; call_here(rt, ctx, 0x089EE140u); G[2] = word(rt, frame.at(4u)); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[3] = G[16] & 1u; G[17] = G[2] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[17]); G[2] += G[18]; G[19] = word(rt, G[2]); } G[4] = frame.at(0u); G[5] = G[20]; call_here(rt, ctx, 0x08A85940u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA7EC0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A855E8u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, G[19]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C3A1A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[6]); G[5] = word(rt, G[16] + 0x14u); G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[5]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); } call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08C3141Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08C5406C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_with_member(rt, ctx, 0x08B61540u); }
void func_08826700(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = frame.at(4u); G[19] = G[4]; G[4] = G[17]; G[18] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x088248E4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C99B4Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; G[17] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); G[4] = 0x08C99B24u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x0885C138u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08898110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[6] = 0x8Cu; G[16] = word(rt, G[4]); G[17] = word(rt, G[5]); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B36170u); G[4] = G[16] + 0x8Cu; G[5] = G[17] + 0x8Cu; G[6] = 0x10u; do { if (G[2] != 0u) { G[6] = 0u; break; } call_here(rt, ctx, 0x08B36170u); G[6] = 0u; if (G[2] != 0u) break; G[2] = word(rt, G[17] + 0x9Cu); put(rt, frame.at(0u), G[2]); G[2] = __builtin_bswap32(G[2]); G[3] = __builtin_bswap32(word(rt, G[16] + 0x9Cu)); if (G[3] != G[2]) break; G[4] = G[16] + 0xA0u; G[5] = G[17] + 0xA0u; G[6] = 0x10u; bool skip = false; if (G[3] == 0u) { G[2] = __builtin_bswap32(word(rt, G[16] + 0xA4u)); if (G[2] != 0u) { G[3] = sext(load8(G[16] + 0xB0u), 8); skip = true; } } if (!skip) { call_here(rt, ctx, 0x08B36170u); G[6] = 0u; if (G[2] != 0u) break; G[3] = sext(load8(G[16] + 0xB0u), 8); } G[2] = sext(load8(G[17] + 0xB0u), 8); G[6] = 1u; if (G[3] != G[2]) { G[6] = 0u; break; } G[3] = sext(load8(G[16] + 0xB1u), 8); G[2] = sext(load8(G[17] + 0xB1u), 8); if (G[3] != G[2]) G[6] = 0u; } while (false); G[2] = G[6]; } G[16] = s0; G[17] = s1; }
void func_088A090C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x60u); G[2] = G[4]; G[16] = frame.at(0x18u); G[3] = word(rt, G[4] + 8u); put(rt, frame.at(0x30u), G[5]); G[4] = frame.at(0xCu); G[5] = G[3] + 0x28u; ctx.fpr[0] = float_at(rt, G[3] + 0x28u); G[17] = word(rt, G[2] + 0xCu); ctx.fpr[12] = float_at(rt, G[2] + 0x10u); put_float(rt, frame.at(0xCu), ctx.fpr[0]); G[18] = G[17] + 0x28u; ctx.fpr[1] = float_at(rt, G[5] + 4u); ctx.fpr[20] = float_at(rt, G[2] + 0x14u); put_float(rt, frame.at(0x10u), ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[5] + 8u); put_float(rt, frame.at(0x14u), ctx.fpr[0]); call_here(rt, ctx, 0x08B4A5E8u); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[1] = float_at(rt, G[17] + 0x28u); G[4] = frame.at(0u); put_float(rt, frame.at(0u), ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[18] + 4u); put_float(rt, frame.at(4u), ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[18] + 8u); put_float(rt, frame.at(8u), ctx.fpr[1]); call_here(rt, ctx, 0x08B4A5E8u); G[4] = G[16]; ctx.fpr[0] = float_at(rt, frame.at(0xCu)); ctx.fpr[1] = float_at(rt, frame.at(0x10u)); G[5] = G[16]; put_float(rt, frame.at(0x18u), ctx.fpr[0]); G[6] = frame.at(0u); ctx.fpr[0] = float_at(rt, frame.at(0x14u)); put_float(rt, frame.at(0x1Cu), ctx.fpr[1]); put_float(rt, frame.at(0x20u), ctx.fpr[0]); call_here(rt, ctx, 0x08B4AA34u); G[5] = G[16]; G[4] = frame.at(0x30u); call_here(rt, ctx, 0x08BADADCu); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_089393B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[4]; G[20] = G[6]; G[18] = load8(G[5]); G[19] = G[5] + 1u; if (static_cast<std::int32_t>(G[18]) > 0) { G[17] = 0u; G[16] = 0u; do { G[3] = static_cast<std::int32_t>(G[16]) < 0 ? 1u : 0u; G[2] = G[16] + 7u; if (G[3] == 0u) G[2] = G[16]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[2] = G[19] + G[2]; G[4] = load8(G[2] + 1u); G[3] = load8(G[2]); G[6] = load8(G[2] + 2u); G[8] = load8(G[2] + 3u); G[7] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 31) >> 29; G[4] <<= 8; G[5] = G[16] + G[7]; G[3] += G[4]; G[6] <<= 16; G[3] += G[6]; G[8] <<= 24; G[5] &= 7u; G[3] += G[8]; G[5] -= G[7]; G[6] = G[20] + G[17]; G[5] = G[3] >> (G[5] & 31u); G[4] = G[21]; call_here(rt, ctx, 0x08939370u); G[17] += 1u; G[16] += G[2]; } while (G[18] != G[17]); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_0897DCEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_floats(rt, ctx, 0x0897D7F4u); }
void func_089CE750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x30u, 0x089CE6F0u); }
void func_089CEA18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x3Cu, 0x089CE9B8u); }
void func_089CEBA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x30u, 0x089CEB44u); }
void func_089CED30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x30u, 0x089CECD0u); }
void func_089CEEBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x30u, 0x089CEE5Cu); }
void func_089E6BB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x30u, 0x089E6B2Cu); }
void func_089E6D90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x30u, 0x089E6D0Cu); }
void func_089E709C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x3Cu, 0x089E7020u); }
void func_089E7270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x30u, 0x089E71ECu); }
void func_089E7450(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x30u, 0x089E73CCu); }
void func_089E7630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x30u, 0x089E75ACu); }
void func_08A98F80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x08A98674u, 0x08CB23CCu, 0x08CB2328u, 0x3Cu, 0x08A98E14u); }
void func_08A29338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); if (G[16] == 0u) { G[4] = 0x08CAB54Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = frame.at(8u); G[2] = word(rt, G[3] + 0xCu); G[5] = G[16]; call_here(rt, ctx, G[2]); G[4] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08B1D7BCu); G[4] = word(rt, frame.at(8u)); if (G[2] != 0u) { G[5] = 0u; G[16] = frame.at(4u); call_here(rt, ctx, 0x08B1D860u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(8u)); } G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } } } G[16] = s0; G[17] = s1; }
void func_08BFE92C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x18u; G[20] = G[6]; G[19] = G[18] + 4u; G[17] = G[7]; G[21] = 1u; if (G[5] == 0u && G[6] != G[19]) { G[2] = word(rt, G[7]); G[3] = word(rt, G[6] + 0x10u); G[2] = G[2] < G[3] ? 1u : 0u; G[21] = G[2] != 0u ? 1u : 0u; } G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[2] += 0x10u; G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[5] = G[17] + 4u; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x089FCC10u); } G[4] = G[21]; G[6] = G[20]; G[7] = G[19]; G[5] = G[16]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[18] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[18] + 0x14u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C1D2DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x18u; G[20] = G[6]; G[19] = G[18] + 4u; G[17] = G[7]; G[21] = 1u; if (G[5] == 0u && G[6] != G[19]) { G[2] = word(rt, G[7]); G[3] = word(rt, G[6] + 0x10u); G[2] = G[2] < G[3] ? 1u : 0u; G[21] = G[2] != 0u ? 1u : 0u; } G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[2] += 0x10u; G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[5] = G[17] + 4u; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A590CCu); } G[4] = G[21]; G[6] = G[20]; G[7] = G[19]; G[5] = G[16]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[18] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[18] + 0x14u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C25B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x18u; G[20] = G[6]; G[19] = G[18] + 4u; G[17] = G[7]; G[21] = 1u; if (G[5] == 0u && G[6] != G[19]) { G[2] = word(rt, G[7]); G[3] = word(rt, G[6] + 0x10u); G[2] = G[2] < G[3] ? 1u : 0u; G[21] = G[2] != 0u ? 1u : 0u; } G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[2] += 0x10u; G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[5] = G[17] + 4u; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A76ABCu); } G[4] = G[21]; G[6] = G[20]; G[7] = G[19]; G[5] = G[16]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[18] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[18] + 0x14u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C35280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x18u; G[20] = G[6]; G[19] = G[18] + 4u; G[17] = G[7]; G[21] = 1u; if (G[5] == 0u && G[6] != G[19]) { G[2] = word(rt, G[7]); G[3] = word(rt, G[6] + 0x10u); G[2] = G[2] < G[3] ? 1u : 0u; G[21] = G[2] != 0u ? 1u : 0u; } G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[2] += 0x10u; G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[5] = G[17] + 4u; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08AAE214u); } G[4] = G[21]; G[6] = G[20]; G[7] = G[19]; G[5] = G[16]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[18] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[18] + 0x14u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C0AAE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[21] = frame.at(4u); G[4] = G[21]; G[20] = G[7]; G[18] = word(rt, G[8]); G[16] = word(rt, G[8] + 4u); if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = G[18]; call_here(rt, ctx, 0x089EE140u); G[2] = word(rt, frame.at(4u)); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[3] = G[16] & 1u; G[17] = G[2] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[17]); G[2] += G[18]; G[19] = word(rt, G[2]); } G[4] = frame.at(0u); G[5] = G[20]; call_here(rt, ctx, 0x08A85940u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA7EC0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A855E8u); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, G[19]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// 0x08C194B8: for a count a2 > 0, builds an object through 0x08A23C8C in the slot at sp + 4 and resolves the bound member
// {pointer or vtable offset *t0, adjustment *(t0 + 4)} against it; a second object is made through 0x08A87CD8 (slot at sp, a3 as
// argument) and asked through 0x08A87824 for a float (passed in f12); the member is called with (self, that float); both slots are
// released (0x08A5B9EC). A null object gets the message 0x08CAACD0 through 0x08A5BB7C.
void func_08C194B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    const u32 holder = ctx.gpr[8];
    GuestFrame frame(ctx, 0x30u);
    const u32 outer = frame.at(4u);
    ctx.gpr[4] = outer;
    const u32 pointer = word(rt, holder);
    const u32 adjustment = word(rt, holder + 4u);
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x08A23C8Cu, {outer, ctx.gpr[5]});
    const u32 self = word(rt, outer) + sra(adjustment, 1);
    u32 member = pointer;
    if ((adjustment & 1u) != 0u) member = word(rt, word(rt, self) + pointer);
    call_set(rt, ctx, 0x08A87CD8u, {frame.at(0u), argument});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CAACD0u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    call_set(rt, ctx, 0x08A87824u, {object});
    ctx.fpr[12] = ctx.fpr[0];
    ctx.gpr[4] = self;
    call_here(rt, ctx, member);
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {outer});
}
void func_08C196F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_bound_with_query(rt, ctx, 0x08A23C8Cu, 0x08A6C410u, 0x08CAACD8u, 0x08A6BF80u); }
void func_08C1AE00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_bound_with_query(rt, ctx, 0x08A33604u, 0x08A85940u, 0x08CACCF4u, 0x08A855E8u); }
// 0x08C3A340 (and 0x08C3A674): the bound-pair chain of apply_bound_pair, finished by 0x08C3144C.
void func_08C3A340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_bound_pair(rt, ctx, 0x08C3144Cu); }
void func_08C3A674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_bound_pair(rt, ctx, 0x08C3150Cu); }
void func_08C541B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_with_member(rt, ctx, 0x08B61540u); }
void func_08C542F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_with_member(rt, ctx, 0x08B6197Cu); }
// 0x08C54438: a copy of construct_with_member (0x08C5406C) whose fill is 0x08B6197C.
void func_08C54438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_with_member(rt, ctx, 0x08B6197Cu); }
// 0x088A8854 / 0x088A8924 / 0x088A89F4: the float-vector chain of the object at self + 4, at offset k (0x10, 0x1C, 0x28): three floats
// of the object at +k are copied to the frame, 0x08B4A5E8 is called with self's x (f12) and the frame vector, then 0x08B4A5E8 again with
// self's y (f12) and the sub-object's vector at +8 +k; the sum (vector at sp + 0x18) goes through 0x08B4AA34 and 0x08BADADC with the
// entry a1 stored at sp + 0x30.
void float_vector_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 k) {
    const u32 self = ctx.gpr[4];
    const u32 entry_a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const u32 vec_a = frame.at(0xCu);
    const u32 vec_b = frame.at(0x18u);
    const u32 slot = frame.at(0x30u);
    put(rt, slot, entry_a1);
    const u32 object = word(rt, self + 4u);
    const u32 sub = word(rt, self + 8u);
    put_float(rt, vec_a, float_at(rt, object + k));
    put_float(rt, vec_a + 4u, float_at(rt, object + k + 4u));
    put_float(rt, vec_a + 8u, float_at(rt, object + k + 8u));
    ctx.gpr[4] = vec_a;
    ctx.gpr[5] = object + k;
    ctx.fpr[12] = float_at(rt, self + 0xCu);
    const float self_y = float_at(rt, self + 0x10u);
    call_here(rt, ctx, 0x08B4A5E8u);
    ctx.fpr[12] = self_y;
    ctx.gpr[4] = frame.at(0u);
    put_float(rt, frame.at(0u), float_at(rt, sub + k));
    put_float(rt, frame.at(4u), float_at(rt, sub + k + 4u));
    put_float(rt, frame.at(8u), float_at(rt, sub + k + 8u));
    call_here(rt, ctx, 0x08B4A5E8u);
    for (u32 i = 0u; i < 12u; i += 4u) put(rt, vec_b + i, word(rt, vec_a + i));
    ctx.gpr[4] = vec_b;
    ctx.gpr[5] = vec_b;
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B4AA34u);
    ctx.gpr[5] = vec_b;
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08BADADCu);
}
// 0x088A8854: float_vector_chain at object + 0x10.
void func_088A8854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_vector_chain(rt, ctx, 0x10u); }
// 0x088A8924: float_vector_chain at object + 0x1C.
void func_088A8924(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_vector_chain(rt, ctx, 0x1Cu); }
// 0x088A89F4: float_vector_chain at object + 0x28.
void func_088A89F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { float_vector_chain(rt, ctx, 0x28u); }
// 0x08806558: for a count a2 > 0, asks the object *a3 through vtable +0x3C for an index, looks it up with 0x08A57854 (slot at sp,
// entry a1), takes the record the object at the slot points to (its +0x1C, or else +0x18's +0xC) and stores the index and the table word at
// 0x08C87CEC + 4 * index into it. The result v0 is the table address. Null objects get the messages 0x08C97DA8, 0x08C97DD8, 0x08C97DBC.
void func_08806558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(ctx.gpr[6]) <= 0) return;
    const u32 entry_a1 = ctx.gpr[5];
    u32 object = word(rt, ctx.gpr[7]);
    if (object == 0u) {
        ctx.gpr[4] = 0x08C97DA8u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 vtable = word(rt, object);
    ctx.gpr[4] = object;
    call_here(rt, ctx, word(rt, vtable + 0x3Cu));
    const u32 index = ctx.gpr[2];
    call_set(rt, ctx, 0x08A57854u, {frame.at(0u), entry_a1});
    object = word(rt, frame.at(0u));
    if (object == 0u) {
        ctx.gpr[4] = 0x08C97DD8u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 value = word(rt, object + 0x1Cu);
    u32 record = value;
    if (value == 0u) {
        object = word(rt, object + 0x18u);
        if (object == 0u) {
            ctx.gpr[4] = 0x08C97DBCu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        record = word(rt, object + 0x0Cu);
    }
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    const u32 table = 0x08C87CECu + (index << 2);
    put(rt, record, index);
    put(rt, record + 4u, word(rt, table));
    ctx.gpr[2] = table;
    ctx.gpr[4] = word(rt, table);
}
// 0x0880B41C: initialises the object at self: vtable 0x08CBA3A0 and the base init 0x0896BDF8; a 28-byte zeroed block from 0x08B62344,
// kept at +0xE8 (vtable 0x08CBA5D8 at +0x38); a one-time global at 0x08D75000 (set to 0x08CBCBD0 by the first 0x08B6441C that
// answers non-zero, guarded by the flag byte 0x08D74FF8) whose address goes to +0xEC. 0x08B64494 runs in that first case.
void func_0880B41C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x0896BDF8u);
    put(rt, self, 0x08CBA3A0u);
    put(rt, self + 0x38u, 0x08CBA5D8u);
    ctx.gpr[4] = 0x1Cu;
    call_here(rt, ctx, 0x08B62344u);
    const u32 block = ctx.gpr[2];
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    store8(block + 8u, 0u);
    for (u32 offset = 0xCu; offset <= 0x18u; offset += 4u) put(rt, block + offset, 0u);
    put(rt, self + 0xE8u, block);
    const u32 flag_address = 0x08D74FF8u;
    const u32 global = 0x08D75000u;
    if (load8(flag_address) == 0u) {
        ctx.gpr[4] = flag_address;
        call_here(rt, ctx, 0x08B6441Cu);
        if (ctx.gpr[2] != 0u) {
            put(rt, global, 0x08CBCBD0u);
            ctx.gpr[4] = flag_address;
            call_here(rt, ctx, 0x08B64494u);
            put(rt, self + 0xECu, global);
            return;
        }
    }
    ctx.gpr[2] = 0x000A0000u;
    put(rt, self + 0xECu, global);
}
// 0x0881AA94 (leaf, no frame): scans the table at a1 (4-byte entries: halfword key, byte at +2; a zero key ends it, at most 100
// entries). Each entry with key a2 and byte == t0 & 0xFF sets best to its index (and a quirk: index 99 with a zero byte sets best to 0).
// Without a zero key the scan ends at 100; with best >= 0 the entries after best shift down one slot. Then the key and the byte t0 are
// written at the destination (a0) and v0 = 1. Mirrors the register-level original, its quirks included.
void func_0881AA94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[6] & 0xFFFFu;
    const u32 table = ctx.gpr[5];
    const u32 low = ctx.gpr[8] & 0xFFu;
    u32 scratch = ctx.gpr[2];
    u32 p = table;
    u32 q = table;
    s32 best = -1;
    u32 i = 0u;
    bool zero_key = false;
    for (;;) {
        const u32 entry_key = load16(p);
        q = p;
        p += 4u;
        if (entry_key == key) {
            scratch = load8(q + 2u) ^ low;
            if (scratch == 0u) best = static_cast<s32>(i);
        }
        if (entry_key == 0u) {
            zero_key = true;
            break;
        }
        if (i == 99u && scratch == 0u) best = 0;
        i += 1u;
        if (i == 100u) break;
    }
    u32 dest;
    if (zero_key && best < 0) {
        dest = q;
    } else if (!zero_key && best < 0) {
        dest = table + 0x18Cu;
    } else {
        const u32 t3 = zero_key ? i - 1u : 99u;
        dest = table + (t3 << 2);
        if (best < static_cast<s32>(i)) {
            const u32 first = table + (static_cast<u32>(best) << 2);
            const u32 count = i - static_cast<u32>(best);
            u32 cursor = first;
            u32 out = first;
            for (u32 k = 0u; k < count; ++k) {
                const u32 lo = load16(cursor + 4u);
                const u32 hi = load16(cursor + 6u);
                store16(out, lo);
                cursor += 4u;
                store16(out + 2u, hi);
                out += 4u;
            }
            dest = table + (t3 << 2);
        }
    }
    ctx.gpr[2] = 1u;
    store8(dest + 2u, ctx.gpr[8]);
    store16(dest, key);
}
// 0x0881FCC0: for a1 >= 3 (signed), walks the three objects at a2 (+0, +4, +8): the first answers through vtable +0x3C, the second
// through +0x50 (its v0 goes to sp+0, its v1 to sp+4), the third through +0x54 (float result to sp+8); then 0x0881FB28 runs on
// (first answer, sp, a2, a3). A null object gets the message 0x08C99294 through 0x08A5BB7C. a1 ends as 1 or 0 (slti).
void func_0881FCC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 list = ctx.gpr[6];
    ctx.gpr[5] = static_cast<s32>(ctx.gpr[5]) < 3 ? 1u : 0u;
    if (ctx.gpr[5] != 0u) return;
    const u32 text = 0x08C99294u;
    const u32 first = word(rt, list);
    ctx.gpr[4] = text;
    if (first == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = first;
    call_here(rt, ctx, word(rt, word(rt, first) + 0x3Cu));
    const u32 r1 = ctx.gpr[2];
    const u32 second = word(rt, list + 4u);
    ctx.gpr[4] = text;
    if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = second;
    call_here(rt, ctx, word(rt, word(rt, second) + 0x50u));
    put(rt, frame.at(0u), ctx.gpr[2]);
    put(rt, frame.at(4u), ctx.gpr[3]);
    const u32 third = word(rt, list + 8u);
    ctx.gpr[4] = text;
    if (third == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = third;
    call_here(rt, ctx, word(rt, word(rt, third) + 0x54u));
    put_float(rt, frame.at(8u), ctx.fpr[0]);
    ctx.gpr[4] = r1;
    ctx.gpr[5] = frame.at(0u);
    put(rt, frame.at(0xCu), r1);
    call_here(rt, ctx, 0x0881FB28u);
}
// 0x088260FC: for a count a2 > 0, takes the object in the slot at sp + 4 (its +0x14 word is the inner object, the slot is released),
// asks the object *a3 through vtable +0x50 for a value, passes (inner, a1, value, v1 of that call) to 0x0885C848 and the result to
// 0x08A97A6C with the slot at sp, then releases the slot and, when a0 is not the slot, copies it through 0x08A5BAD8. Null objects get
// the messages 0x08C99B4C and 0x08C99B24.
void func_088260FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x088248E4u, {slot, ctx.gpr[5]});
    const u32 object = word(rt, slot);
    ctx.gpr[4] = 0x08C99B4Cu;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 inner = word(rt, object + 0x14u);
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 holder_object = word(rt, holder);
    ctx.gpr[4] = 0x08C99B24u;
    if (holder_object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = holder_object;
    call_here(rt, ctx, word(rt, word(rt, holder_object) + 0x50u));
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[7] = ctx.gpr[3];
    ctx.gpr[4] = inner;
    call_here(rt, ctx, 0x0885C848u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A97A6Cu);
    if (target != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// 0x08826B80: the same as 0x088260FC with 0x0885C1AC (inner, query) and then 0x08857EE4 (sp, result, 0, a3) in place of 0x0885C848 and
// 0x08A97A6C, and the vtable slot +0x3C for the query.
void func_08826B80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x088248E4u, {slot, ctx.gpr[5]});
    const u32 object = word(rt, slot);
    ctx.gpr[4] = 0x08C99B4Cu;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 inner = word(rt, object + 0x14u);
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 holder_object = word(rt, holder);
    ctx.gpr[4] = 0x08C99B24u;
    if (holder_object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = holder_object;
    call_here(rt, ctx, word(rt, word(rt, holder_object) + 0x3Cu));
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = inner;
    call_here(rt, ctx, 0x0885C1ACu);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[6] = 0u;
    call_here(rt, ctx, 0x08857EE4u);
    if (target != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// 0x08829370: a0 == 1 with a1 == 0xFFFF: calls 0x08B28DCC on a static, clears two statics and tail-calls 0x08A92114 with a
// fixed argument set. a0 == 0 with a1 == 0xFFFF: releases the two statics that are set (0x08A5B930) and tail-calls 0x08B28DC4. Any other
// call returns 0xFFFF (a0 == 0 or 1) or 1.
void func_08829370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; if (G[4] == G[2]) { G[2] = 0xFFFFu; if (G[5] == G[2]) { G[4] = 0x08CE2B64u; call_here(rt, ctx, 0x08B28DCCu); G[2] = 0x08CE0000u; G[5] = 0x08C9A29Cu; G[7] = 0x088292DCu; G[8] = 0x0882D3D8u; G[9] = 0x08829300u; put(rt, 0x08CE2B60u, 0u); G[3] = 0x08CE0000u; G[4] = 0x08CE2B40u; G[6] = 0x20u; put(rt, 0x08CE2B5Cu, 0u); tail = 0x08A92114u; } } else { G[2] = 0xFFFFu; if (G[4] == 0u && G[5] == G[2]) { G[2] = 0x08CE0000u; G[4] = word(rt, 0x08CE2B5Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[2] = 0x08CE0000u; G[4] = word(rt, 0x08CE2B60u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = 0x08CE2B64u; tail = 0x08B28DC4u; } } } if (tail != 0u) jump(ctx, tail); }
// 0x0885C8A8 (registration commented out): calls 0x08B344E0 with self + 8; for each of the count entries (stride 0x188) of the table
// behind *self whose +0x1C word is not -1: 0x088A79AC (slot, 0), 0x08861C2C (*(self + 4), that word, slot), 0x088A7548 (slot). Then
// 0x08B3457C (self + 8) and 0x0885C3C8 (self).
void func_0885C8A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[21] = G[4] + 8u; G[19] = G[4]; G[4] = G[21]; call_here(rt, ctx, 0x08B344E0u); G[3] = word(rt, G[19]); G[2] = word(rt, G[3] + 4u); G[18] = 0u; if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = 0u; G[20] = 0xFFFFFFFFu; G[2] = word(rt, G[3]); for (;;) { G[4] = frame.at(0u); G[5] = 0u; G[2] += G[17]; G[16] = word(rt, G[2] + 0x1Cu); G[18] += 1u; G[17] += 0x188u; if (G[16] != G[20]) { call_here(rt, ctx, 0x088A79ACu); G[4] = word(rt, G[19] + 4u); G[5] = G[16]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08861C2Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x088A7548u); G[3] = word(rt, G[19]); } G[2] = word(rt, G[3] + 4u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[2] = word(rt, G[3]); } } G[4] = G[21]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[19]; call_here(rt, ctx, 0x0885C3C8u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// 0x0885C978: a tail dispatch on the table entry (stride 0x188) at index a1 of *(*a0): its +0x1C word -1, or its byte +0x15 set, goes
// to 0x0885DD1C; otherwise 0x0885E4D0 (*(a0 + 4), that word) answers, and 4 or 5 tail-call 0x0885EC8C, any other 0x0885EC80.
void func_0885C978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 arg = ctx.gpr[6];
    u32 tail = 0x0885DD1Cu;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 item = word(rt, word(rt, holder)) + index * 0x188u;
        const u32 record = word(rt, item + 0x1Cu);
        ctx.gpr[4] = item;
        ctx.gpr[5] = arg;
        ctx.gpr[6] = arg;
        if (record != 0xFFFFFFFFu && load8(item + 0x15u) == 0u) {
            const u32 answer = call_set(rt, ctx, 0x0885E4D0u, {word(rt, holder + 4u), record});
            tail = (answer - 4u < 2u) ? 0x0885EC8Cu : 0x0885EC80u;
            ctx.gpr[4] = word(rt, holder + 4u);
            ctx.gpr[5] = record;
            ctx.gpr[6] = arg;
        }
    }
    jump(ctx, tail);
}
// 0x0885FE4C: the flag a1 (low byte) selects the path. Flag 0: 0x088D6E58 once, then a loop: 0x088D9E58 answers; 0 means 0x08B1A844 and
// a retry after 0x08B2E2B8 (10000) unless it answers non-zero (false); non-zero goes to 0x088D78EC, whose 0 is false, and then the loop
// on 0x0885EBDC (sleeping 16000 between tries) gives true. Flag non-zero gives false. Then 0x088DB974 runs, the flag byte at the
// object's +0x3FDB of *self is cleared and the answer is returned.
void func_0885FE4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[5] &= 0xFFu; G[17] = G[4]; G[2] = word(rt, G[4]); G[16] = word(rt, G[2] + 0x5ACu); G[18] = G[16] + 4u; if (G[5] != 0u) goto fail; G[4] = G[16]; call_here(rt, ctx, 0x088D6E58u); for (;;) { G[4] = G[16]; call_here(rt, ctx, 0x088D9E58u); G[5] = G[18]; if (G[2] != 0u) break; call_here(rt, ctx, 0x08B1A844u); G[4] = 0x2710u; if (G[2] != 0u) goto fail; call_here(rt, ctx, 0x08B2E2B8u); } G[4] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x088D78ECu); G[18] = 0u; if (G[2] == 0u) goto end; for (;;) { G[4] = G[17]; call_here(rt, ctx, 0x0885EBDCu); G[4] = 0x3E80u; if (G[2] != 0u) { G[18] = 1u; goto end; } call_here(rt, ctx, 0x08B2E2B8u); } fail: G[18] = 0u; end: G[4] = G[16]; call_here(rt, ctx, 0x088DB974u); G[3] = word(rt, G[17]); G[2] = G[18]; store8(G[3] + 0x3FDBu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08876BAC: builds the string in the slot at sp + 4 (0x08AB85F0), reads it through 0x08AB856C and 0x08B77BFC, reads a second and
// third value (0x08AB856C), clears the byte-string pointers that start with a zero byte, passes (self's first word, Y, A, B) to
// 0x0886B1AC and destroys the slot's object: when its cell (object - 0xC) is not the static 0x08D75298 it calls 0x08B60804 (object - 4, -1)
// and, when that is not positive, 0x08B93554 (cell, sp).
void func_08876BAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 object = frame.at(4u);
    call_set(rt, ctx, 0x08AB85F0u, {object});
    const u32 x = call_set(rt, ctx, 0x08AB856Cu, {object});
    const u32 y = call_set(rt, ctx, 0x08B77BFCu, {x});
    const u32 a = call_set(rt, ctx, 0x08AB856Cu, {object});
    const u32 b = call_set(rt, ctx, 0x08AB856Cu, {object});
    u32 s2 = a;
    if (s2 != 0u && load8(s2) == 0u) s2 = 0u;
    u32 a3v = b;
    if (a3v != 0u && load8(a3v) == 0u) a3v = 0u;
    ctx.gpr[4] = word(rt, self);
    ctx.gpr[5] = y;
    ctx.gpr[6] = s2;
    ctx.gpr[7] = a3v;
    call_here(rt, ctx, 0x0886B1ACu);
    const u32 obj = word(rt, object);
    const u32 cell = obj - 0xCu;
    ctx.gpr[2] = 0x08D75298u;
    ctx.gpr[4] = obj - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (cell != 0x08D75298u) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = cell;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B93554u);
    }
}
// 0x08878D44 (registration commented out): as 0x08876BAC, with the chain 0x088755B4 (self, X), 0x088756F0 (self, 0x08CA008C, A),
// then 0x0886A9A0 (value, 2) and 0x08885288 (that, the first result) when they are non-zero; the slot's object is destroyed the same way.
void func_08878D44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088755B4u); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[17]; G[5] = 0x08CA008Cu; G[6] = G[2]; call_here(rt, ctx, 0x088756F0u); G[4] = G[2]; G[5] = 2u; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A9A0u); G[4] = G[2]; G[5] = G[18]; if (G[2] != 0u) call_here(rt, ctx, 0x08885288u); } G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088790C0: as 0x08876BAC, but the second value Y feeds 0x0886F84C and the count at sp + 0xC decides a chain 0x088756F0 (self, 0, A),
// 0x0886A9A0 (value, 1), 0x08B9A72C (value) and 0x0886F84C (value, Y) when each answer is non-zero. The slot's object is then destroyed.
void func_088790C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 object = frame.at(4u);
    call_set(rt, ctx, 0x08AB85F0u, {object});
    const u32 x = call_set(rt, ctx, 0x08AB856Cu, {object});
    const u32 y = call_set(rt, ctx, 0x08B77BFCu, {x});
    const u32 a = call_set(rt, ctx, 0x08AB856Cu, {object});
    if (static_cast<s32>(word(rt, frame.at(0xCu))) > 0) {
        const u32 r = call_set(rt, ctx, 0x088756F0u, {self, 0u, a});
        if (r != 0u) {
            const u32 r3 = call_set(rt, ctx, 0x0886A9A0u, {r, 1u});
            const u32 r4 = call_set(rt, ctx, 0x08B9A72Cu, {r3});
            if (r4 != 0u) call_set(rt, ctx, 0x0886F84Cu, {r4, y});
        }
    }
    const u32 obj = word(rt, object);
    const u32 cell = obj - 0xCu;
    ctx.gpr[2] = 0x08D75298u;
    ctx.gpr[4] = obj - 4u;
    if (cell != 0x08D75298u) {
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = cell;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B93554u);
        }
    }
}
// 0x08892474: if 0x08891488 answers >= 0, runs the chain on the object at self: 0x088F8A84 and 0x088984D4 (self+0xC, self+0x20), 0x08890288
// (self+0x4C, self+0x34, self+0x40), 0x08890C5C and 0x08890B20 (self+0x4C), 0x08896070, 0x0888F548 (self+0x4C), then 0x08892468 (*self,
// that, 0, 2, self+4, self+0xC) and 0x088963C4 (the first answer); returns 1. A negative answer returns 0.
void func_08892474(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08891488u);
    if (static_cast<s32>(ctx.gpr[2]) < 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[4] = word(rt, self + 0xCu);
    ctx.gpr[5] = word(rt, self + 0x20u);
    call_here(rt, ctx, 0x088F8A84u);
    ctx.gpr[4] = word(rt, self + 0xCu);
    ctx.gpr[5] = word(rt, self + 0x20u);
    call_here(rt, ctx, 0x088984D4u);
    const u32 r0 = ctx.gpr[2];
    ctx.gpr[6] = word(rt, self + 0x40u);
    ctx.gpr[4] = word(rt, self + 0x4Cu);
    ctx.gpr[5] = word(rt, self + 0x34u);
    call_here(rt, ctx, 0x08890288u);
    ctx.gpr[4] = word(rt, self + 0x4Cu);
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08890C5Cu);
    const u32 r2 = ctx.gpr[2];
    ctx.gpr[4] = word(rt, self + 0x4Cu);
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08890B20u);
    const u32 r3 = ctx.gpr[2];
    ctx.gpr[4] = r0;
    ctx.gpr[5] = r2;
    ctx.gpr[6] = r3;
    call_here(rt, ctx, 0x08896070u);
    const u32 s0v = word(rt, self);
    ctx.gpr[4] = word(rt, self + 0x4Cu);
    call_here(rt, ctx, 0x0888F548u);
    const u32 r4 = ctx.gpr[2];
    const u32 t0v = word(rt, self + 4u);
    const u32 t1v = word(rt, self + 0xCu);
    ctx.gpr[4] = s0v;
    ctx.gpr[5] = r4;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 2u;
    ctx.gpr[8] = t0v;
    ctx.gpr[9] = t1v;
    call_here(rt, ctx, 0x08892468u);
    ctx.gpr[4] = r0;
    call_here(rt, ctx, 0x088963C4u);
    ctx.gpr[2] = 1u;
}
void func_088A70CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { G[2] = 0x65000000u; GuestFrame frame(ctx, 0x20u); G[21] = 0xFFFFFFFFu; G[20] = 0xFFFFFFFFu; G[19] = 3u; G[18] = 0u; G[17] = G[4]; G[16] = G[4] + 0x30u; put(rt, G[4] + 4u, G[2]); store8(G[4] + 8u, 0u); store8(G[4] + 9u, 0u); store8(G[4] + 0xAu, 0u); store8(G[4] + 0xBu, 0u); do { G[4] = G[16] + 8u; G[18] += 1u; call_here(rt, ctx, 0x089322CCu); put(rt, G[16] + 8u, G[20]); put(rt, G[16] + 0xCu, G[21]); G[16] += 0x180u; } while (G[18] != G[19]); G[4] = G[17] + 0xCu; call_here(rt, ctx, 0x089582F8u); G[2] = 0u; G[4] = 0u; G[3] = 0xFFFFFFFFu; store16(G[17] + 0x4BEu, G[4]); store8(G[17] + 0x2Du, G[3]); put(rt, G[17] + 0x30u, G[2]); store8(G[17] + 0x2Cu, 0u); store8(G[17] + 0x2Eu, 0u); store8(G[17] + 0x2Fu, 0u); store16(G[17] + 0x4B8u, G[4]); store16(G[17] + 0x4BAu, G[4]); store16(G[17] + 0x4BCu, G[4]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_088A7628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = word(rt, G[4]); G[8] = G[5]; G[5] = word(rt, G[5]); G[3] = sext(load8(G[6] + 8u), 8); G[4] = word(rt, G[6] + 4u); G[7] = G[8] + 4u; G[2] = G[3] << 9; G[3] <<= 7; G[2] -= G[3]; G[2] += G[6]; G[4] = __builtin_bswap32(G[4]); G[3] = G[2] + 0x38u; G[2] = 0u; if (G[4] != G[5]) return; G[6] = G[7]; G[2] = G[6] | G[3]; G[2] &= 3u; G[7] = G[3]; G[9] = G[8] + 0x184u; if (G[2] != 0u) { G[8] = G[9]; do { G[2] = (load8(G[6]) | load8(G[6] + 1u) << 8 | load8(G[6] + 2u) << 16 | load8(G[6] + 3u) << 24); G[3] = (load8((G[6] + 4u)) | load8((G[6] + 4u) + 1u) << 8 | load8((G[6] + 4u) + 2u) << 16 | load8((G[6] + 4u) + 3u) << 24); G[4] = (load8((G[6] + 8u)) | load8((G[6] + 8u) + 1u) << 8 | load8((G[6] + 8u) + 2u) << 16 | load8((G[6] + 8u) + 3u) << 24); G[5] = (load8((G[6] + 0xCu)) | load8((G[6] + 0xCu) + 1u) << 8 | load8((G[6] + 0xCu) + 2u) << 16 | load8((G[6] + 0xCu) + 3u) << 24); put(rt, G[7], G[2]); G[6] += 0x10u; put(rt, G[7] + 4u, G[3]); G[7] += 0x10u; put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[2] = 1u; return; } do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[9]); G[2] = 1u; }
void func_088E5FE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; if (G[5] != 0u) { G[4] = word(rt, G[4]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x3Cu); call_here(rt, ctx, G[2]); G[2] = word(rt, G[16] + 4u); G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x3Cu); call_here(rt, ctx, G[3]); } G[4] = word(rt, G[16]) + 0xC4u; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16] + 4u); G[4] = G[2] + 0xC4u; if (G[2] != 0u) call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[5] = 0u; call_here(rt, ctx, 0x088ED374u); put(rt, G[2], 0u); G[3] = sext(load8(G[17]), 8); store8(G[2] + 8u, 0u); put(rt, G[2] + 4u, G[3]); G[2] = word(rt, G[16] + 4u); G[4] = G[2] + 0xC4u; if (G[2] != 0u) call_here(rt, ctx, 0x08B3457Cu); G[4] = word(rt, G[16]) + 0xC4u; tail = 0x08B3457Cu; } } G[16] = s0; G[17] = s1; if (tail != 0u) jump(ctx, tail); }
void func_088E8DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[8]; G[19] = G[7]; G[18] = G[6]; G[17] = G[5]; G[5] = 0u; G[16] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x30u); call_here(rt, ctx, G[3]); G[4] = word(rt, G[16] + 0xCu); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x38u); call_here(rt, ctx, G[2]); ctx.fpr[0] = float_at(rt, G[2]); G[6] = G[17]; G[4] = G[16] + 0x30u; put_float(rt, frame.at(0u), ctx.fpr[0]); G[5] = frame.at(0u); G[7] = G[18]; ctx.fpr[1] = float_at(rt, G[2] + 4u); G[8] = G[19]; G[9] = G[20]; put_float(rt, frame.at(4u), ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[2] + 8u); put_float(rt, frame.at(8u), ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[2] + 0xCu); put_float(rt, frame.at(0xCu), ctx.fpr[1]); call_here(rt, ctx, 0x088D1858u); G[4] = G[16] + 0x200u; G[5] = G[19]; G[6] = G[20]; call_here(rt, ctx, 0x088D05BCu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_088F8734(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[5] = G[4]; G[4] = frame.at(0u); G[16] = G[6]; call_here(rt, ctx, 0x08B5A7A8u); G[1] = 0x3A83126Fu; ctx.fpr[13] = std::bit_cast<float>(G[1]); ctx.fpr[12] = float_at(rt, frame.at(8u)); call_here(rt, ctx, 0x088F77ACu); ctx.fpr[3] = float_at(rt, frame.at(0u)); ctx.fpr[7] = float_at(rt, frame.at(4u)); ctx.fpr[1] = float_at(rt, G[16] + 0xC0u); ctx.fpr[5] = float_at(rt, G[16] + 0xC4u); ctx.fpr[4] = float_at(rt, G[16] + 0xC8u); ctx.fpr[1] = psp_mul(ctx.fpr[3], ctx.fpr[1]); ctx.fpr[5] = psp_mul(ctx.fpr[7], ctx.fpr[5]); ctx.fpr[6] = -ctx.fpr[0]; ctx.fpr[4] = psp_mul(ctx.fpr[0], ctx.fpr[4]); ctx.fpr[2] = float_at(rt, G[16] + 0xCCu); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[5]; ctx.fpr[2] = psp_mul(ctx.fpr[6], ctx.fpr[2]); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[4]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[2]; ctx.fpr[1] = -ctx.fpr[1]; ctx.fpr[1] = ctx.fpr[1] / ctx.fpr[0]; put_float(rt, G[17], ctx.fpr[1]); ctx.fpr[2] = float_at(rt, G[16] + 0xD0u); ctx.fpr[4] = float_at(rt, G[16] + 0xD4u); ctx.fpr[1] = float_at(rt, G[16] + 0xD8u); ctx.fpr[3] = psp_mul(ctx.fpr[3], ctx.fpr[2]); ctx.fpr[7] = psp_mul(ctx.fpr[7], ctx.fpr[4]); ctx.fpr[1] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[2] = float_at(rt, G[16] + 0xDCu); put_float(rt, G[17] + 0xCu, ctx.fpr[6]); ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[7]; ctx.fpr[6] = psp_mul(ctx.fpr[6], ctx.fpr[2]); put_float(rt, G[17] + 8u, ctx.fpr[0]); ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[1]; ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[6]; ctx.fpr[3] = -ctx.fpr[3]; ctx.fpr[3] = ctx.fpr[3] / ctx.fpr[0]; put_float(rt, G[17] + 4u, ctx.fpr[3]); } G[16] = s0; G[17] = s1; }
void func_08945DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[4] + 8u); ctx.fpr[20] = float_at(rt, G[16] + 0x714u); call_here(rt, ctx, 0x0895549Cu); ctx.fpr[1] = float_at(rt, G[16] + 0x718u); G[1] = 0x42DE38E4u; ctx.fpr[2] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[2]); const bool c1 = ctx.fpr[1] < ctx.fpr[20]; ctx.fpr[2] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[0]; if (c1) { put_float(rt, G[16] + 0x718u, ctx.fpr[2]); if (ctx.fpr[20] < ctx.fpr[2]) put_float(rt, G[16] + 0x718u, ctx.fpr[20]); } else { put_float(rt, G[16] + 0x718u, ctx.fpr[1]); if (ctx.fpr[1] < ctx.fpr[20]) put_float(rt, G[16] + 0x718u, ctx.fpr[20]); } ctx.fpr[5] = float_at(rt, G[16] + 0x720u); ctx.fpr[0] = float_at(rt, G[16] + 0x6B8u); ctx.fpr[3] = float_at(rt, G[16] + 0x71Cu); G[1] = 0xC1A00000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[5]; G[1] = 0x43480000u; ctx.fpr[2] = std::bit_cast<float>(G[1]); ctx.fpr[1] = psp_mul(ctx.fpr[3], ctx.fpr[1]); G[1] = 0x3C88AB7Cu; ctx.fpr[4] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[2]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[4]); ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[0]; ctx.fpr[4] = psp_mul(ctx.fpr[3], ctx.fpr[4]); put_float(rt, G[16] + 0x71Cu, ctx.fpr[3]); ctx.fpr[5] = ctx.fpr[5] + ctx.fpr[4]; put_float(rt, G[16] + 0x720u, ctx.fpr[5]); } G[16] = s0; ctx.fpr[20] = f20; }
void func_089599F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x20u); G[3] = word(rt, G[4] + 8u); G[2] = word(rt, G[4] + 0xCu); ctx.fpr[0] = float_at(rt, G[3] + 0x18u); ctx.fpr[1] = float_at(rt, G[3] + 0x48u); ctx.fpr[2] = float_at(rt, G[2] + 0x5Cu); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1]; ctx.fpr[21] = ctx.fpr[12]; if (ctx.fpr[2] < ctx.fpr[0]) { ctx.fpr[0] = float_at(rt, G[3] + 0x64u); ctx.fpr[1] = float_at(rt, G[3] + 0x6CCu); ctx.fpr[2] = float_at(rt, G[3] + 0x6D0u); ctx.fpr[3] = float_at(rt, G[3] + 0x68u); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); ctx.fpr[4] = float_at(rt, G[3] + 0x6Cu); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[3]); ctx.fpr[0] = float_at(rt, G[3] + 0x6D4u); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[2]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[4]); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; ctx.fpr[0] = 0.0f; const bool c2 = ctx.fpr[0] < ctx.fpr[1]; ctx.fpr[20] = psp_mul(ctx.fpr[4], ctx.fpr[1]); if (c2) { G[4] = word(rt, G[4]); G[5] = load8(G[3]); call_here(rt, ctx, 0x08959180u); G[4] = load8(G[2] + 0x77u); G[3] = 0x08CF0000u; ctx.fpr[4] = float_at(rt, 0x08CF3540u); if (G[4] != 0u) { G[1] = 0x40A00000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[20] = psp_mul(ctx.fpr[20], ctx.fpr[0]); } ctx.fpr[0] = psp_mul(ctx.fpr[20], ctx.fpr[4]); G[1] = 0xBC88AB7Cu; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[21] = ctx.fpr[21] + ctx.fpr[0]; } } ctx.fpr[0] = ctx.fpr[21]; } ctx.fpr[20] = f20; ctx.fpr[21] = f21; }
void func_089735A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x50u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[3] = word(rt, G[5]); put(rt, frame.at(0x18u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x1Cu), G[2]); G[2] = 0x08CCDA20u; put(rt, frame.at(0x14u), G[2]); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(0x10u), 0u); put(rt, frame.at(0x20u), G[19]); G[2] = word(rt, G[3] + 8u); G[5] = frame.at(0x14u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x18u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x14u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; G[5] = G[19]; call_here(rt, ctx, 0x08969064u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08990FFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08994FD4u); G[2] = 0x08CCC840u; put(rt, G[16], G[2]); G[2] = 0x08CCCA9Cu; G[5] = 0x08CF6ED8u; put(rt, G[16] + 0x38u, G[2]); G[4] = G[16] + 0x12Cu; G[17] = G[16] + 0x130u; call_here(rt, ctx, 0x08A399C0u); G[4] = G[17]; call_here(rt, ctx, 0x08984824u); G[2] = 0x08D74FD0u; put(rt, G[16] + 0x220u, 0u); G[2] += 0xCu; G[3] = G[16] + 0x228u; put(rt, G[16] + 0x224u, 0u); G[4] = 0x80u; do { G[4] -= 1u; put(rt, G[3], G[2]); G[3] += 4u; } while (G[4] != 0u); G[2] = 1u; put(rt, G[16] + 0x4A8u, 0u); G[4] = 0x40000u; put(rt, G[16] + 0x4ACu, 0u); put(rt, G[16] + 0x4B0u, 0u); put(rt, G[16] + 0x4B4u, G[2]); put(rt, G[16] + 0x4B8u, 0u); put(rt, G[16] + 0x4BCu, 0u); store8(G[16] + 0x4C0u, 0u); store8(G[17] + 0xC4u, G[2]); store8(G[17] + 0x38u, 0u); put(rt, G[17] + 0x3Cu, 0u); store8(G[17] + 0x36u, G[2]); G[3] = word(rt, G[16] + 0xE0u); put(rt, G[16] + 0x120u, G[2]); G[3] |= G[4]; put(rt, G[16] + 0xE0u, G[3]); } G[16] = s0; G[17] = s1; }
void func_089C1D64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A0FDD8u); G[2] = 0x08CCA380u; put(rt, G[16], G[2]); G[4] = G[16] + 0x80u; G[5] = G[16] + 0x90u; G[6] = G[16] + 0xB0u; G[7] = G[16] + 0xD0u; G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); G[1] = 0xBF800000u; ctx.fpr[2] = std::bit_cast<float>(G[1]); G[3] = 0x08CCA54Cu; G[1] = 0x3E99999Au; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[2] = 1u; put(rt, G[16] + 0x38u, G[3]); put(rt, G[16] + 0x78u, 0u); put(rt, G[16] + 0xD0u, 0u); put(rt, G[4] + 0xCu, 0u); put(rt, G[4] + 4u, 0u); put(rt, G[4] + 8u, 0u); put(rt, G[5] + 0xCu, 0u); put(rt, G[5] + 4u, 0u); put(rt, G[5] + 8u, 0u); put(rt, G[16] + 0x80u, 0u); put_float(rt, G[16] + 0xA0u, ctx.fpr[1]); put(rt, G[16] + 0x90u, 0u); put(rt, G[6] + 0xCu, 0u); put(rt, G[6] + 4u, 0u); put(rt, G[6] + 8u, 0u); put(rt, G[16] + 0xB0u, 0u); put_float(rt, G[16] + 0xC0u, ctx.fpr[1]); put_float(rt, G[16] + 0xC4u, ctx.fpr[0]); store8(G[16] + 0xCBu, G[2]); store8(G[16] + 0xC8u, 0u); store8(G[16] + 0xC9u, 0u); store8(G[16] + 0xCAu, 0u); put(rt, G[16] + 0xCCu, 0u); put_float(rt, G[7] + 0xCu, ctx.fpr[2]); put(rt, G[7] + 4u, 0u); put_float(rt, G[7] + 8u, ctx.fpr[2]); } G[16] = s0; }
void func_08A174CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; if (G[4] == G[2]) { G[2] = 0xFFFFu; if (G[5] == G[2]) { G[3] = 0x08CF0000u; G[5] = 0x08CF6244u; G[2] = 0x08D74FDCu; G[4] = 0x08CF6250u; put(rt, G[5] + 4u, 0u); put(rt, 0x08CF6244u, G[2]); call_here(rt, ctx, 0x08B28DCCu); } } else { G[2] = 0xFFFFu; if (G[4] == 0u && G[5] == G[2]) { G[4] = 0x08CF6250u; G[16] = 0x08CF0000u; call_here(rt, ctx, 0x08B28DC4u); G[2] = 0x08CF6244u; G[4] = word(rt, G[2] + 4u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = word(rt, 0x08CF6244u); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } } } } G[16] = s0; }
void func_08A29B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(8u); G[20] = G[4]; G[17] = frame.at(4u); call_here(rt, ctx, 0x08AB983Cu); G[4] = G[19]; G[5] = 2u; G[18] = G[2]; call_here(rt, ctx, 0x08A98C1Cu); G[2] = word(rt, frame.at(8u)); G[4] = G[17]; G[5] = G[18] & 0x3FFu; G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, frame.at(8u)); G[4] = frame.at(0u); G[5] = (G[18] >> 10) & 0x3Fu; G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A85B1Cu); G[16] += 4u; G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; if (G[20] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08A33850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0xC0u); G[18] = G[4]; G[4] = G[5] + 0x14u; G[19] = frame.at(0x12u); G[17] = G[5]; call_here(rt, ctx, 0x08B1B668u); G[2] |= G[3]; G[5] = 0x08C8E69Cu; G[4] = G[17]; G[6] = frame.at(0x11u); if (G[2] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B85EB8u); } else { call_here(rt, ctx, 0x08A332D0u); G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A331D4u); G[9] = load8(G[17] + 0x17u); G[10] = load8(G[17] + 0x18u); G[11] = load8(G[17] + 0x19u); G[12] = sext(load16(G[17] + 0x14u), 16); G[3] = load8(G[17] + 0x1Au); G[6] = 0x08CACD28u; G[4] = G[19]; G[5] = 0x80u; G[7] = G[16]; G[8] = G[2]; put(rt, frame.at(0u), G[3]); put(rt, frame.at(4u), G[12]); call_here(rt, ctx, 0x08B3767Cu); G[4] = G[18]; G[5] = G[19]; G[6] = frame.at(0x10u); call_here(rt, ctx, 0x08B85EB8u); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A5B5C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[5] + 0x38u; G[19] = G[4]; G[4] = 0x08CAFB04u; G[18] = G[7]; G[16] = word(rt, G[5] + 0x38u); G[17] = G[6]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x120u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[18]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[2] = word(rt, G[17] + 0x1Cu); G[16] = ctx.lo; G[7] = G[2] + G[16]; if (G[2] == 0u) { G[18] = word(rt, G[17] + 0x18u); G[4] = 0x08CAFB0Cu; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[18] + 0xCu); G[7] = G[2] + G[16]; } G[6] = G[17] + 0x18u; G[5] = G[20]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A57B54u); G[4] = G[19]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08A74FB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = frame.at(4u); G[19] = G[4]; G[4] = G[17]; G[18] = G[5]; call_here(rt, ctx, 0x08AAB5DCu); G[5] = 0x08CB0CF8u; G[4] = G[17]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[18]; G[16] = G[2]; call_here(rt, ctx, 0x08A5D454u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08AABA8Cu); G[5] = 0x08CB0D0Cu; G[4] = G[2]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[17]; call_here(rt, ctx, 0x08AAB540u); G[5] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08B88F44u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A9DBE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0x08CF0000u; G[16] = G[4]; call_here(rt, ctx, 0x08A5B828u); G[2] = 0x08CD48C0u; G[3] = G[16] + 0xCu; G[8] = G[16] + 0x10u; G[6] = G[16] + 0x24u; G[7] = G[16] + 0x2Cu; put(rt, G[16], G[2]); G[4] = G[16] + 0x34u; G[5] = 0x08CF6ED8u; put(rt, G[3] + 0x10u, G[8]); put(rt, G[3] + 0x14u, 0u); put(rt, G[3] + 4u, 0u); put(rt, G[3] + 8u, 0u); put(rt, G[3] + 0xCu, G[8]); put(rt, G[6] + 4u, G[6]); put(rt, G[16] + 0x24u, G[6]); put(rt, G[16] + 0x2Cu, G[7]); put(rt, G[7] + 4u, G[7]); call_here(rt, ctx, 0x08A76AB4u); G[4] = G[16] + 0x38u; G[5] = 0x08CF6ED8u; call_here(rt, ctx, 0x08A76AB4u); G[4] = G[16] + 0x3Cu; G[5] = 0x08CF6ED8u; call_here(rt, ctx, 0x08A76AB4u); G[5] = 0x08CF6ED8u; G[4] = G[16] + 0x40u; call_here(rt, ctx, 0x08A76AB4u); G[2] = 0x08D74FDCu; put(rt, G[16] + 0x48u, G[2]); G[4] = G[16] + 0x4Cu; put(rt, G[16] + 0x44u, G[2]); call_here(rt, ctx, 0x08B28DCCu); G[4] = G[16] + 0x74u; call_here(rt, ctx, 0x08A98A70u); G[4] = G[16] + 0x78u; call_here(rt, ctx, 0x08A98A70u); store8(G[16] + 0x7Cu, 0u); } G[16] = s0; G[17] = s1; }
void func_08AB7190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = frame.at(8u); G[18] = G[5]; G[5] = G[16]; call_here(rt, ctx, 0x08AB7054u); G[5] = G[16]; G[17] = word(rt, frame.at(8u)); G[4] = frame.at(4u); call_here(rt, ctx, 0x08AB7004u); G[7] = word(rt, frame.at(4u)); G[4] = G[18]; G[6] = G[17]; G[5] = 0x08CB4280u; call_here(rt, ctx, 0x08A767ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D70000u; G[17] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[17]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, frame.at(8u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AB9D48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; if (G[4] == G[2]) { G[2] = 0xFFFFu; G[4] = 0x08CFFA10u; if (G[5] == G[2]) { call_here(rt, ctx, 0x08C3C050u); G[4] = 0x08CFF9F0u; call_here(rt, ctx, 0x08B1C548u); G[4] = 0x08CFF9BCu; call_here(rt, ctx, 0x08C3C080u); G[4] = 0x08CFF988u; tail = 0x08C3C080u; } } else { G[2] = 0x08CD0000u; if (G[4] == 0u) { G[3] = 0x08D00000u; G[16] = 0x08CD5FA8u; G[2] = 0xFFFFu; G[4] = 0x08CFF988u; if (G[5] == G[2]) { put(rt, 0x08CFF988u, G[16]); call_here(rt, ctx, 0x08B1F878u); G[2] = 0x08D00000u; G[4] = 0x08CFF9BCu; put(rt, 0x08CFF9BCu, G[16]); call_here(rt, ctx, 0x08B1F878u); G[4] = 0x08CFF9F0u; call_here(rt, ctx, 0x08B1C7A8u); G[2] = 0x08CD5F98u; G[3] = 0x08D00000u; put(rt, 0x08CFFA10u, G[2]); G[4] = 0x08CFFA10u; tail = 0x08B1FD74u; } } } } G[16] = s0; if (tail != 0u) jump(ctx, tail); }
void func_08ACBD20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x70u); G[16] = 0x08D70000u; G[17] = G[4]; G[4] = 0x08D69170u; G[20] = frame.at(0xCu); G[19] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x08B31990u); G[4] = 0x08D69170u; G[5] = 2u; do { if (G[2] == 0u) { call_here(rt, ctx, 0x08B327ACu); const bool z = G[2] == 0u; G[2] = 0u; if (z) break; } G[4] = G[17]; G[5] = G[20]; call_here(rt, ctx, 0x08ACB910u); { const bool z = G[2] == 0u; G[2] = 0u; if (z) break; } G[2] = 5u; G[5] = G[18]; G[4] = frame.at(0u); G[6] = 8u; put(rt, frame.at(0x3Cu), G[2]); put(rt, frame.at(8u), 0u); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); if (G[18] != 0u) call_here(rt, ctx, 0x08B7C830u); G[4] = G[17]; G[5] = G[20]; put(rt, frame.at(8u), G[19]); put(rt, frame.at(0x40u), frame.at(0u)); call_here(rt, ctx, 0x08ACBC78u); } while (false); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08AD11E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x30u); G[17] = G[7]; G[16] = G[5]; G[5] = frame.at(0u); ctx.fpr[1] = float_at(rt, G[4] + 4u); ctx.fpr[2] = float_at(rt, G[4] + 8u); ctx.fpr[0] = float_at(rt, G[4]); G[4] = frame.at(0u); put_float(rt, frame.at(4u), ctx.fpr[1]); put_float(rt, frame.at(8u), ctx.fpr[2]); put_float(rt, frame.at(0u), ctx.fpr[0]); call_here(rt, ctx, 0x08B4AA68u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B4A720u); ctx.fpr[20] = std::sqrt(ctx.fpr[0]); G[5] = G[16]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B4A9A0u); G[4] = frame.at(0u); G[5] = G[17]; ctx.fpr[21] = ctx.fpr[0]; call_here(rt, ctx, 0x08B4A9A0u); G[1] = 0x43ABA666u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[1] = psp_mul(ctx.fpr[20], ctx.fpr[1]); const bool c = ctx.fpr[1] < ctx.fpr[21]; ctx.fpr[20] = ctx.fpr[1] - ctx.fpr[0]; if (c) ctx.fpr[21] = ctx.fpr[1]; ctx.fpr[0] = 0.0f; ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[21]; const bool c2 = ctx.fpr[0] <= ctx.fpr[20]; ctx.fpr[0] = ctx.fpr[1] / ctx.fpr[20]; if (!c2) { G[1] = 0x7F7FFFFFu; ctx.fpr[0] = std::bit_cast<float>(G[1]); } } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; ctx.fpr[21] = f21; }
void func_08AD2204(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4] + 0x2A4u; G[3] = sext(load16(G[16] + 6u), 16); G[2] = G[3] << 7; if (static_cast<std::int32_t>(G[3]) >= 0) { G[3] <<= 2; G[2] -= G[3]; G[2] = G[16] + G[2]; G[3] = G[2] + 0xCu; ctx.fpr[20] = 0.0f; if (G[3] != 0u) { G[17] = 1u; ctx.fpr[0] = float_at(rt, G[3] + 0x4Cu); for (;;) { G[5] = G[3]; const bool eq = ctx.fpr[0] == ctx.fpr[20]; G[4] = G[16]; if (!eq) store8(G[3] + 0x5Bu, G[17]); G[2] = load8(G[3] + 0x5Bu); G[6] = G[2] - 1u; if (G[2] != 0u) { store8(G[3] + 0x5Bu, G[6]); } else { G[2] = word(rt, G[3] + 0x1Cu); if (G[2] != 0u) { store8(G[2] + 0x1Eu, 0u); store8(G[2] + 0x1Fu, 0u); } call_here(rt, ctx, 0x08C3DD14u); G[3] = G[2]; if (G[2] == 0u) break; } G[2] = sext(load16(G[3] + 0xEu), 16); G[3] = G[2] << 7; G[4] = G[2] << 2; G[3] -= G[4]; G[3] = G[16] + G[3]; G[3] += 0xCu; if (static_cast<std::int32_t>(G[2]) < 0 || G[3] == 0u) break; ctx.fpr[0] = float_at(rt, G[3] + 0x4Cu); } } } } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; }
void func_08B24B4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[5]; G[17] = word(rt, G[4] + 0xCu); G[2] = G[6] < G[17] ? 1u : 0u; if (G[2] != 0u) G[17] = G[6]; G[18] = G[4]; if (G[17] != 0u) { G[5] = word(rt, G[4] + 0x10u); G[2] = word(rt, G[4] + 8u); G[16] = word(rt, G[4] + 0x14u); ctx.lo = G[5]; G[7] = word(rt, G[4] + 0x18u); { const std::uint64_t acc = ((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[16])); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(acc >> 32); } G[19] = G[17] + G[2]; G[3] = G[7] < G[19] ? 1u : 0u; G[8] = G[7] - G[2]; G[4] = G[20]; G[5] = ctx.lo; G[6] = G[17]; if (G[3] != 0u) { { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[8])) * static_cast<std::int32_t>(G[16]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[19] -= G[7]; G[16] = ctx.lo; G[6] = G[16]; call_here(rt, ctx, 0x08B79A88u); G[20] += G[16]; G[5] = word(rt, G[18] + 0x10u); G[16] = word(rt, G[18] + 0x14u); G[6] = G[19]; } { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[6])) * static_cast<std::int32_t>(G[16]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[4] = G[20]; G[6] = ctx.lo; call_here(rt, ctx, 0x08B79A88u); G[3] = word(rt, G[18] + 0xCu); put(rt, G[18] + 8u, G[19]); G[3] -= G[17]; put(rt, G[18] + 0xCu, G[3]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B62934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[15] = G[11]; G[12] = G[8]; G[24] = word(rt, G[4] + 4u); G[2] = word(rt, G[7] + 4u); G[14] = G[6]; G[3] = G[10]; G[13] = G[9]; if (G[24] == G[2]) { G[2] = G[8] + G[5]; G[3] = 1u; G[2] = G[10] ^ G[2]; G[4] = 6u; if (G[2] != 0u) G[4] = G[3]; put(rt, G[15] + 4u, G[6]); G[3] = 0u; put(rt, G[15], G[8]); if (static_cast<std::int32_t>(G[5]) >= 0) { put(rt, G[11] + 0xCu, G[4]); } else { G[2] = 0xFFFFFFFEu; if (G[5] == G[2]) { G[2] = 1u; put(rt, G[11] + 0xCu, G[2]); } } G[2] = G[3]; } else { bool direct = false; if (G[12] == G[3]) { G[2] = word(rt, G[13] + 4u); G[3] = 0u; if (G[24] == G[2]) { put(rt, G[15] + 8u, G[14]); G[2] = G[3]; direct = true; } } if (!direct) { G[4] = word(rt, G[4] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1Cu); call_here(rt, ctx, G[2]); G[3] = G[2]; } } } }
void func_08B953B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[8] = word(rt, G[5]); G[16] = word(rt, G[8] - 0xCu); G[18] = G[4]; if (G[16] != 0u) { G[7] = word(rt, G[4]); G[3] = word(rt, G[7] - 0xCu); G[2] = word(rt, G[7] - 8u); G[17] = G[16] + G[3]; G[2] = G[2] < G[17] ? 1u : 0u; G[5] = G[17]; bool grow = G[2] != 0u; if (!grow) { G[2] = word(rt, G[7] - 4u); if (static_cast<std::int32_t>(G[2]) <= 0) G[2] = word(rt, G[7] - 0xCu); else grow = true; } if (grow) { call_here(rt, ctx, 0x08B951FCu); G[8] = word(rt, G[19]); G[7] = word(rt, G[18]); G[2] = word(rt, G[7] - 0xCu); } G[5] = G[8]; G[6] = G[16]; G[3] = G[7] + G[2]; G[2] = 1u; G[4] = G[3]; if (G[16] == G[2]) { G[2] = load8(G[8]); store8(G[3], G[2]); } else { call_here(rt, ctx, 0x08B79A88u); } G[2] = word(rt, G[18]); G[3] = 0x08CC0000u; G[4] = G[2] + G[17]; put(rt, G[2] - 4u, 0u); put(rt, G[2] - 0xCu, G[17]); G[2] = load8(0x08CBF760u); store8(G[4], G[2]); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BA6544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[4]; G[16] = G[4] + 8u; G[4] = word(rt, G[4] + 8u); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08884D6Cu); if (G[2] != 0u) { G[18] = G[17] + 0xCu; call_here(rt, ctx, 0x08B569A0u); G[4] = word(rt, G[17] + 8u); call_here(rt, ctx, 0x08B566BCu); G[5] = word(rt, G[17] + 8u); G[2] = sext(load16(G[5] + 0x9Au), 16); G[5] += 0x9Cu; G[4] = G[2]; bool go = true; if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x08B543B4u); go = G[2] != 0u; } if (go) { G[4] = G[19]; call_here(rt, ctx, 0x08884B1Cu); put(rt, G[18] + 0xCu, G[2]); G[16] = word(rt, G[16] + 0x14u); G[4] = word(rt, G[17] + 0xCu); G[5] = G[16]; call_here(rt, ctx, 0x08884BD8u); G[7] = word(rt, G[18] + 0xCu); G[4] = word(rt, G[18] + 4u); G[6] = word(rt, G[18] + 8u); G[5] = G[16]; call_here(rt, ctx, 0x08AFA170u); } tail = 0x08B56940u; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail != 0u) jump(ctx, tail); }
void func_08BAB554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CC1A10u; GuestFrame frame(ctx, 0x20u); G[3] = G[4] + 0x10u; G[18] = G[4]; put(rt, G[4], G[2]); G[16] = G[18] + 8u; if (G[3] != 0u) { G[16] = G[4] + 0x100u; G[17] = 3u; if (G[3] == G[16]) { G[16] = G[18] + 8u; } else { for (;;) { G[16] -= 0x50u; G[4] = word(rt, G[16] + 0x40u); G[5] = word(rt, G[16] + 0x44u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BAA4E0u); G[2] = word(rt, G[16] + 0x40u); G[4] = G[2]; G[17] -= 1u; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); if (G[17] == 0u) { G[16] = G[18] + 8u; break; } } } } G[4] = word(rt, G[16] + 4u); G[2] = 0x08CC0000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[18] + 8u); call_here(rt, ctx, G[2]); put(rt, G[16] + 4u, 0u); put(rt, G[18] + 8u, 0u); } G[2] = 0x08CBF368u; put(rt, G[18], G[2]); G[4] = G[18]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BAC46C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[13] = G[4] + 4u; G[18] = G[6]; G[10] = G[5]; G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[2] -= G[6]; G[12] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 5); if (static_cast<std::int32_t>(G[12]) > 0) { G[9] = G[6]; G[11] = 0u; do { G[2] = word(rt, G[9]); G[3] = word(rt, G[9] + 4u); G[4] = word(rt, G[9] + 8u); G[5] = word(rt, G[9] + 0xCu); G[6] = word(rt, G[9] + 0x10u); G[7] = word(rt, G[9] + 0x14u); G[8] = word(rt, G[9] + 0x18u); put(rt, G[10], G[2]); G[11] += 1u; put(rt, G[10] + 4u, G[3]); put(rt, G[10] + 8u, G[4]); put(rt, G[10] + 0xCu, G[5]); put(rt, G[10] + 0x10u, G[6]); put(rt, G[10] + 0x14u, G[7]); put(rt, G[10] + 0x18u, G[8]); G[2] = load8(G[9] + 0x1Cu); G[9] += 0x20u; store8(G[10] + 0x1Cu, G[2]); G[10] += 0x20u; } while (G[12] != G[11]); } G[5] = word(rt, G[13]); G[6] = frame.at(0u); G[4] = G[10]; call_here(rt, ctx, 0x08BAC45Cu); G[3] = word(rt, G[16] + 4u); G[2] = G[18] - G[17]; G[2] &= ~0x1Fu; G[3] -= G[2]; put(rt, G[16] + 4u, G[3]); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BBA6AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[14] = G[4] + 4u; G[18] = G[6]; G[11] = G[5]; G[17] = G[4]; G[2] = word(rt, G[4] + 4u); G[2] -= G[6]; G[13] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 5); G[16] = G[5]; if (static_cast<std::int32_t>(G[13]) > 0) { G[10] = G[6]; G[12] = 0u; do { G[2] = word(rt, G[10] + 0u); G[3] = word(rt, G[10] + 0x4u); G[4] = word(rt, G[10] + 0x8u); G[5] = word(rt, G[10] + 0xCu); G[6] = word(rt, G[10] + 0x10u); G[7] = word(rt, G[10] + 0x14u); G[8] = word(rt, G[10] + 0x18u); G[9] = word(rt, G[10] + 0x1Cu); G[12] += 1u; G[10] += 0x20u; put(rt, G[11] + 0u, G[2]); put(rt, G[11] + 0x4u, G[3]); put(rt, G[11] + 0x8u, G[4]); put(rt, G[11] + 0xCu, G[5]); put(rt, G[11] + 0x10u, G[6]); put(rt, G[11] + 0x14u, G[7]); put(rt, G[11] + 0x18u, G[8]); put(rt, G[11] + 0x1Cu, G[9]); G[11] += 0x20u; } while (G[13] != G[12]); } G[5] = word(rt, G[14]); G[6] = frame.at(0u); G[4] = G[11]; call_here(rt, ctx, 0x08BBA69Cu); G[3] = word(rt, G[17] + 4u); G[2] = G[18] - G[16]; G[2] &= ~0x1Fu; G[3] -= G[2]; put(rt, G[17] + 4u, G[3]); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BD4654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x50u); G[18] = G[6]; G[17] = G[4] + 0xCu; G[16] = G[4]; G[2] = load16(G[16] + 0x26u) & 1u; G[4] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x08909B00u); G[2] = sext(load8(G[16] + 0x25u), 8); G[4] = G[17]; put(rt, G[18] + 0x7334u, G[2]); G[3] = word(rt, G[16] + 0x24u); G[19] = word(rt, G[16] + 4u); G[20] = (G[3] >> 17) & 1u; call_here(rt, ctx, 0x089099A0u); G[4] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x08909A28u); G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08909A38u); G[6] = G[2]; G[5] = G[16]; G[4] = frame.at(0x20u); G[7] = frame.at(0u); put(rt, frame.at(0u), G[18]); put(rt, frame.at(4u), G[19]); store8(frame.at(8u), G[20]); call_here(rt, ctx, 0x08BD3088u); G[2] = word(rt, frame.at(0x20u)); G[3] = word(rt, frame.at(0x24u)); put(rt, frame.at(0xCu), G[2]); G[2] = load8(frame.at(0x28u)); put(rt, frame.at(0x10u), G[3]); store8(frame.at(0x14u), G[2]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08BDB598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[5] - 1u; G[3] = G[2] >> 31; G[7] = G[5]; G[3] += G[2]; G[5] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; G[13] = G[4]; G[12] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); if (G[5] != 0u) goto L34; G[2] = G[7] << 3; goto L24; L10: G[12] = G[3]; L11: G[4] = G[12] - 1u; L12: G[3] = G[4] >> 31; G[3] += G[4]; G[2] = G[7] << 3; G[2] += G[13]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); put(rt, G[2], G[10]); G[4] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[12]) ? 1u : 0u; put(rt, G[2] + 4u, G[11]); G[2] = G[3] << 3; G[2] += G[13]; if (G[4] == 0u) goto L33; G[11] = word(rt, G[2] + 4u); G[10] = word(rt, G[2]); G[7] = G[12]; G[2] = static_cast<std::int32_t>(G[11]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u; G[4] = G[10] < G[8] ? 1u : 0u; if (G[2] != 0u) goto L10; if (G[11] != G[9]) { G[2] = G[7] << 3; goto L24; } if (G[4] != 0u) { G[12] = G[3]; goto L11; } L33: G[7] = G[12]; G[2] = G[7] << 3; L24: G[2] += G[13]; put(rt, G[2], G[8]); put(rt, G[2] + 4u, G[9]); return; L34: G[2] = G[12] << 3; G[2] += G[4]; G[11] = word(rt, G[2] + 4u); G[3] = static_cast<std::int32_t>(G[11]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u; G[10] = word(rt, G[2]); if (G[3] != 0u) goto L11; G[2] = G[7] << 3; if (G[11] != G[9]) goto L24; G[2] = G[10] < G[8] ? 1u : 0u; G[4] = G[12] - 1u; if (G[2] != 0u) goto L12; G[2] = G[7] << 3; goto L24; }
void func_08BDB8A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[5]; G[20] = G[4]; if (G[4] != G[5]) { G[18] = G[4] + 8u; if (G[5] != G[18]) { G[17] = word(rt, G[18] + 4u); for (;;) { G[3] = word(rt, G[20] + 4u); G[4] = G[18] - G[20]; G[4] &= ~7u; G[19] = G[18] + 8u; G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[6] = G[4]; G[16] = word(rt, G[18]); G[4] = G[19] - G[4]; G[5] = G[20]; bool mv = G[2] != 0u; if (!mv) { if (G[3] != G[17]) { G[6] = G[16]; } else { G[2] = word(rt, G[20]); G[2] = G[16] < G[2] ? 1u : 0u; if (G[2] == 0u) G[6] = G[16]; else mv = true; } } if (mv) { G[18] = G[19]; call_here(rt, ctx, 0x08B79BACu); put(rt, G[20], G[16]); put(rt, G[20] + 4u, G[17]); } else { G[7] = G[17]; G[4] = G[18]; call_here(rt, ctx, 0x08BDB52Cu); G[19] = G[18] + 8u; G[18] = G[19]; } if (G[21] == G[19]) break; G[17] = word(rt, G[18] + 4u); } } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08BE6A8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x40u); G[18] = G[4] + 0xA8u; G[16] = G[4]; G[4] = frame.at(0u); G[17] = G[5]; call_here(rt, ctx, 0x089D76A8u); G[2] = 0xAAAA0000u; G[4] = word(rt, G[16] + 0xA8u); G[8] = word(rt, G[18] + 4u); G[2] |= 0xAAABu; G[5] = G[17] << 6; G[3] = G[8] - G[4]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 4); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[16] = 0x08CD0000u; G[2] = G[17] << 4; G[5] -= G[2]; G[2] = 0x08CCDE00u; G[9] = ctx.lo; G[3] = G[17] < G[9] ? 1u : 0u; G[5] = G[4] + G[5]; G[6] = G[8]; G[4] = G[18]; G[7] = frame.at(0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(0x20u), 0u); put(rt, frame.at(0x24u), 0u); put(rt, frame.at(0x28u), 0u); put(rt, frame.at(0x2Cu), 0u); if (G[3] != 0u) { call_here(rt, ctx, 0x08BE5A78u); } else { G[6] = G[17] - G[9]; G[4] = G[18]; G[5] = G[8]; call_here(rt, ctx, 0x08BE6708u); } G[2] = 0x08CCDE00u; G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x089D6684u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BF0CD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x38E38E39u; G[18] = G[6]; G[17] = G[4]; G[16] = G[5]; G[5] = G[4] + 4u; G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 2); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[3] = ctx.lo; G[4] = G[16]; if (static_cast<std::int32_t>(G[3]) > 0) { G[8] = G[6]; G[9] = 0u; do { G[6] = G[4]; G[2] = G[8]; G[7] = 4u; do { ctx.fpr[0] = float_at(rt, G[2]); G[7] -= 1u; put_float(rt, G[6], ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[2] + 4u); G[2] += 8u; put_float(rt, G[6] + 4u, ctx.fpr[1]); G[6] += 8u; } while (G[7] != 0u); ctx.fpr[0] = float_at(rt, G[8] + 0x20u); G[9] += 1u; G[8] += 0x24u; put_float(rt, G[4] + 0x20u, ctx.fpr[0]); G[4] += 0x24u; } while (G[9] != G[3]); } G[5] = word(rt, G[5]); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BF0C8Cu); G[3] = word(rt, G[17] + 4u); G[2] = G[18] - G[16]; G[2] &= ~3u; G[3] -= G[2]; put(rt, G[17] + 4u, G[3]); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BF4814(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[8] = G[4]; G[6] = word(rt, G[4] + 4u); G[4] = G[5] + 0x28u; G[16] = G[5]; if (G[4] != G[6]) { G[3] = G[6] - G[4]; G[2] = 0xCCCC0000u; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 3); G[2] |= 0xCCCDu; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[7] = ctx.lo; G[5] = G[4]; if (static_cast<std::int32_t>(G[7]) > 0) { G[6] = 0u; G[4] = G[16]; do { ctx.fpr[0] = float_at(rt, G[5] + 0xCu); ctx.fpr[1] = float_at(rt, G[5] + 0x10u); G[2] = word(rt, G[5] + 4u); G[3] = word(rt, G[5] + 8u); ctx.fpr[2] = float_at(rt, G[5] + 0x14u); ctx.fpr[3] = float_at(rt, G[5] + 0x18u); ctx.fpr[4] = float_at(rt, G[5] + 0x1Cu); put(rt, G[4] + 4u, G[2]); G[6] += 1u; put(rt, G[4] + 8u, G[3]); put_float(rt, G[4] + 0xCu, ctx.fpr[0]); put_float(rt, G[4] + 0x10u, ctx.fpr[1]); put_float(rt, G[4] + 0x14u, ctx.fpr[2]); put_float(rt, G[4] + 0x18u, ctx.fpr[3]); put_float(rt, G[4] + 0x1Cu, ctx.fpr[4]); ctx.fpr[0] = float_at(rt, G[5] + 0x20u); ctx.fpr[1] = float_at(rt, G[5] + 0x24u); G[5] += 0x28u; put_float(rt, G[4] + 0x20u, ctx.fpr[0]); put_float(rt, G[4] + 0x24u, ctx.fpr[1]); G[4] += 0x28u; } while (G[7] != G[6]); } } G[6] = word(rt, G[8] + 4u); G[4] = G[6] - 0x28u; put(rt, G[8] + 4u, G[4]); G[2] = word(rt, G[6] - 0x28u); G[3] = word(rt, G[2]); call_here(rt, ctx, G[3]); G[2] = G[16]; } G[16] = s0; }
void func_08BF9FAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); G[2] = G[5] - G[4]; G[18] = G[7] << 1; G[17] = G[5]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[18]) ? 1u : 0u; G[16] = G[4]; put(rt, frame.at(0x10u), G[7]); if (G[2] == 0u) { G[19] = G[7] << 4; do { G[5] = word(rt, frame.at(0x10u)); G[8] = G[6]; G[5] <<= 3; G[5] = G[16] + G[5]; G[16] = G[19] + G[16]; G[6] = G[5]; G[7] = G[16]; G[9] = G[16]; call_here(rt, ctx, 0x08BF9ECCu); G[6] = G[2]; G[2] = G[17] - G[16]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[18]) ? 1u : 0u; G[4] = G[16]; } while (G[2] == 0u); } G[3] = word(rt, frame.at(0x10u)); G[2] = frame.at(0x10u); put(rt, frame.at(0u), G[5]); G[3] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; if (G[3] == 0u) G[2] = frame.at(0u); G[10] = word(rt, G[2]); G[4] = G[16]; G[7] = G[17]; G[5] = G[10] << 3; G[5] = G[16] + G[5]; G[8] = G[6]; G[9] = G[16]; G[6] = G[5]; put(rt, frame.at(0x10u), G[10]); call_here(rt, ctx, 0x08BF9ECCu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C0F718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[6]); G[5] = word(rt, G[16] + 0x14u); G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[5]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[5] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[5]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); } G[16] = frame.at(0x10u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08BE9708u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08C4B43C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 0xAAAAAAABu; G[18] = G[6]; G[17] = G[4]; G[12] = G[4] + 4u; G[16] = G[5]; G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 3); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[11] = ctx.lo; G[9] = G[5]; if (static_cast<std::int32_t>(G[11]) > 0) { G[8] = G[6]; G[10] = 0u; do { G[2] = word(rt, G[8] + 0u); G[3] = word(rt, G[8] + 4u); G[4] = word(rt, G[8] + 8u); G[5] = word(rt, G[8] + 0xCu); G[6] = word(rt, G[8] + 0x10u); G[7] = word(rt, G[8] + 0x14u); G[10] += 1u; G[8] += 0x18u; put(rt, G[9] + 0u, G[2]); put(rt, G[9] + 4u, G[3]); put(rt, G[9] + 8u, G[4]); put(rt, G[9] + 0xCu, G[5]); put(rt, G[9] + 0x10u, G[6]); put(rt, G[9] + 0x14u, G[7]); G[9] += 0x18u; } while (G[11] != G[10]); } G[5] = word(rt, G[12]); G[6] = frame.at(0u); G[4] = G[9]; call_here(rt, ctx, 0x08C4B42Cu); G[3] = word(rt, G[17] + 4u); G[2] = G[18] - G[16]; G[2] &= ~7u; G[3] -= G[2]; put(rt, G[17] + 4u, G[3]); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C75D90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[8] = word(rt, G[5]); G[16] = word(rt, G[8] - 0xCu); G[18] = G[4]; if (G[16] != 0u) { G[7] = word(rt, G[4]); G[3] = word(rt, G[7] - 0xCu); G[2] = word(rt, G[7] - 8u); G[17] = G[16] + G[3]; G[2] = G[2] < G[17] ? 1u : 0u; G[5] = G[17]; bool grow = G[2] != 0u; if (!grow) { G[2] = word(rt, G[7] - 4u); if (static_cast<std::int32_t>(G[2]) <= 0) G[2] = word(rt, G[7] - 0xCu); else grow = true; } if (grow) { call_here(rt, ctx, 0x08C75840u); G[8] = word(rt, G[19]); G[7] = word(rt, G[18]); G[2] = word(rt, G[7] - 0xCu); } G[5] = G[8]; G[6] = G[16]; G[3] = G[7] + G[2]; G[2] = 1u; G[4] = G[3]; if (G[16] == G[2]) { G[2] = load8(G[8]); store8(G[3], G[2]); } else { call_here(rt, ctx, 0x08B79A88u); } G[2] = word(rt, G[18]); G[3] = 0x08CE0000u; G[4] = G[2] + G[17]; put(rt, G[2] - 4u, 0u); put(rt, G[2] - 0xCu, G[17]); G[2] = load8(0x08CDBE28u); store8(G[4], G[2]); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_217
} // namespace gt::game

#define HOT217(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_217::name, gt::ReturnKind::kind)
HOT217(0x088261CCu, func_088261CC, Word);
HOT217(0x088977E4u, func_088977E4, Word);
HOT217(0x088A083Cu, func_088A083C, Word);
HOT217(0x08938428u, func_08938428, Word);
HOT217(0x0897DC1Cu, func_0897DC1C, Word);
HOT217(0x089CE5C4u, func_089CE5C4, Word);
HOT217(0x08A29268u, func_08A29268, Word);
// HOT217(0x08BFE808u, func_08BFE808, Word);  // no comparable synthetic case yet
HOT217(0x08BFFAFCu, func_08BFFAFC, Word);
HOT217(0x08C0AC4Cu, func_08C0AC4C, Word);
HOT217(0x08C0AE20u, func_08C0AE20, Word);
// HOT217(0x08C3A1A4u, func_08C3A1A4, Word);  // no comparable synthetic case yet
HOT217(0x08C5406Cu, func_08C5406C, Word);
HOT217(0x08826700u, func_08826700, Word);
HOT217(0x08898110u, func_08898110, Word);
HOT217(0x088A090Cu, func_088A090C, Word);
HOT217(0x089393B4u, func_089393B4, Word);
HOT217(0x0897DCECu, func_0897DCEC, Word);
HOT217(0x089CE750u, func_089CE750, Word);
HOT217(0x089CEA18u, func_089CEA18, Word);
HOT217(0x089CEBA4u, func_089CEBA4, Word);
HOT217(0x089CED30u, func_089CED30, Word);
HOT217(0x089CEEBCu, func_089CEEBC, Word);
HOT217(0x089E6BB0u, func_089E6BB0, Word);
HOT217(0x089E6D90u, func_089E6D90, Word);
HOT217(0x089E709Cu, func_089E709C, Word);
HOT217(0x089E7270u, func_089E7270, Word);
HOT217(0x089E7450u, func_089E7450, Word);
HOT217(0x089E7630u, func_089E7630, Word);
HOT217(0x08A98F80u, func_08A98F80, Word);
HOT217(0x08A29338u, func_08A29338, Word);
HOT217(0x08BFE92Cu, func_08BFE92C, Word);
HOT217(0x08C1D2DCu, func_08C1D2DC, Word);
// HOT217(0x08C25B2Cu, func_08C25B2C, Word);  // no comparable synthetic case yet
HOT217(0x08C35280u, func_08C35280, Word);
HOT217(0x08C0AAE0u, func_08C0AAE0, Word);
HOT217(0x08C194B8u, func_08C194B8, Word);
HOT217(0x08C196F4u, func_08C196F4, Word);
HOT217(0x08C1AE00u, func_08C1AE00, Word);
HOT217(0x08C3A340u, func_08C3A340, Word);
HOT217(0x08C3A674u, func_08C3A674, Word);
HOT217(0x08C541B0u, func_08C541B0, Word);
HOT217(0x08C542F4u, func_08C542F4, Word);
HOT217(0x08C54438u, func_08C54438, Word);
HOT217(0x088A8854u, func_088A8854, Word);
HOT217(0x088A8924u, func_088A8924, Word);
HOT217(0x088A89F4u, func_088A89F4, Word);
HOT217(0x08806558u, func_08806558, Word);
HOT217(0x0880B41Cu, func_0880B41C, Word);
HOT217(0x0881AA94u, func_0881AA94, Word);
HOT217(0x0881FCC0u, func_0881FCC0, Word);
HOT217(0x088260FCu, func_088260FC, Word);
HOT217(0x08826B80u, func_08826B80, Word);
HOT217(0x08829370u, func_08829370, Word);
// HOT217(0x0885C8A8u, func_0885C8A8, Word);  // no comparable synthetic case yet
HOT217(0x0885C978u, func_0885C978, Word);
// HOT217(0x0885FE4Cu, func_0885FE4C, Word);  // no comparable synthetic case yet
HOT217(0x08876BACu, func_08876BAC, Word);
// HOT217(0x08878D44u, func_08878D44, Word);  // no comparable synthetic case yet
HOT217(0x088790C0u, func_088790C0, Word);
HOT217(0x08892474u, func_08892474, Word);
HOT217(0x088A70CCu, func_088A70CC, Word);
HOT217(0x088A7628u, func_088A7628, Word);
HOT217(0x088E5FE4u, func_088E5FE4, Word);
HOT217(0x088E8DE0u, func_088E8DE0, Word);
HOT217(0x088F8734u, func_088F8734, Word);
HOT217(0x08945DB0u, func_08945DB0, Word);
HOT217(0x089599F0u, func_089599F0, Float);
HOT217(0x089735A0u, func_089735A0, Word);
HOT217(0x08990FFCu, func_08990FFC, Word);
HOT217(0x089C1D64u, func_089C1D64, Word);
HOT217(0x08A174CCu, func_08A174CC, Word);
HOT217(0x08A29B1Cu, func_08A29B1C, Word);
HOT217(0x08A33850u, func_08A33850, Word);
// HOT217(0x08A5B5C0u, func_08A5B5C0, Word);  // no comparable synthetic case yet
HOT217(0x08A74FB4u, func_08A74FB4, Word);
HOT217(0x08A9DBE0u, func_08A9DBE0, Word);
// HOT217(0x08AB7190u, func_08AB7190, Word);  // no comparable synthetic case yet
HOT217(0x08AB9D48u, func_08AB9D48, Word);
// HOT217(0x08ACBD20u, func_08ACBD20, Word);  // no comparable synthetic case yet
HOT217(0x08AD11E4u, func_08AD11E4, Float);
// HOT217(0x08AD2204u, func_08AD2204, Word);  // no comparable synthetic case yet
HOT217(0x08B24B4Cu, func_08B24B4C, Word);
// HOT217(0x08B62934u, func_08B62934, Word);  // no comparable synthetic case yet
HOT217(0x08B953B4u, func_08B953B4, Word);
HOT217(0x08BA6544u, func_08BA6544, Word);
// HOT217(0x08BAB554u, func_08BAB554, Word);  // no comparable synthetic case yet
// HOT217(0x08BAC46Cu, func_08BAC46C, Word);  // no comparable synthetic case yet
HOT217(0x08BBA6ACu, func_08BBA6AC, Word);
HOT217(0x08BD4654u, func_08BD4654, Word);
// HOT217(0x08BDB598u, func_08BDB598, Word);  // no comparable synthetic case yet
HOT217(0x08BDB8A0u, func_08BDB8A0, Word);
HOT217(0x08BE6A8Cu, func_08BE6A8C, Word);
HOT217(0x08BF0CD0u, func_08BF0CD0, Word);
// HOT217(0x08BF4814u, func_08BF4814, Word);  // no comparable synthetic case yet
HOT217(0x08BF9FACu, func_08BF9FAC, Word);
HOT217(0x08C0F718u, func_08C0F718, Word);
// HOT217(0x08C4B43Cu, func_08C4B43C, Word);  // no comparable synthetic case yet
HOT217(0x08C75D90u, func_08C75D90, Word);
