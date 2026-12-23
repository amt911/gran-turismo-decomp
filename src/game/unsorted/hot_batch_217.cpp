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
using u64 = std::uint64_t;
using s64 = std::int64_t;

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

// Objects compared by 0x088977E4 and 0x08898110: the 0x8C bytes at +0 and the 0x10 bytes at +0x8C must agree (0x08B36170 returns 0 for
// equal blocks); the byte-swapped word at +0x9C must agree; the 0x10 bytes at +0xA0 are compared when that word is nonzero or the
// byte-swapped word at +0xA4 is zero; the signed bytes at +0xB0 and +0xB1 must agree.
bool objects_match(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 left, u32 right) {
    if (call_set(rt, ctx, 0x08B36170u, {left, right, 0x8Cu}) != 0u) return false;
    if (call_set(rt, ctx, 0x08B36170u, {left + 0x8Cu, right + 0x8Cu, 0x10u}) != 0u) return false;
    const u32 left_flag = __builtin_bswap32(word(rt, left + 0x9Cu));
    if (left_flag != __builtin_bswap32(word(rt, right + 0x9Cu))) return false;
    const bool compare_block = left_flag != 0u || __builtin_bswap32(word(rt, left + 0xA4u)) == 0u;
    if (compare_block && call_set(rt, ctx, 0x08B36170u, {left + 0xA0u, right + 0xA0u, 0x10u}) != 0u) return false;
    if (load8(left + 0xB0u) != load8(right + 0xB0u)) return false;
    return load8(left + 0xB1u) == load8(right + 0xB1u);
}

// 0x088261CC and 0x08826700 (the query is 0x0885BCA8 / 0x0885C138): for a2 > 0, builds an object through 0x088248E4 into the slot at
// sp + 4 and takes its member at +0x14 (the slot is released, 0x08A5B9EC), calls the vtable slot +0x3C of the object at *a3 (a0 = that
// object) for a value, asks `query` (member, value), and hands {result sp, value, query result, v1 of the last call} to 0x08A5DEE8.
// The result is copied to a0 when it is not sp itself (0x08A5BAD8) and sp is released.
void init_member_copy(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 query) {
    const u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 holder_pointer = ctx.gpr[7];
    if (static_cast<s32>(count) <= 0) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    const u32 result = frame.at(0u);
    call_set(rt, ctx, 0x088248E4u, {slot});
    const u32 object = word(rt, slot);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const u32 member = word(rt, object + 0x14u);
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 holder = word(rt, holder_pointer);
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
    const u32 vtable = word(rt, holder);
    const u32 value = call_set(rt, ctx, word(rt, vtable + 0x3Cu), {holder});
    const u32 query_result = call_set(rt, ctx, query, {member, value});
    call_set(rt, ctx, 0x08A5DEE8u, {result, value, query_result, ctx.gpr[3]});
    if (dest != result) call_set(rt, ctx, 0x08A5BAD8u, {dest, word(rt, result)});
    call_set(rt, ctx, 0x08A5B9ECu, {result});
}

// 0x088A083C and 0x088A090C (offset 0x1C / 0x28): with p = [self+8] and q = [self+0xC], the vectors at p + offset and q + offset are
// copied to temporaries (B and A), B is passed to 0x08B4A5E8 with f12 = the float at self+0x10 and A with f12 = the float at self+0x14
// (kept in f20), D = B is passed with A to 0x08B4AA34, and 0x08BADADC gets {the word a1 stored at sp+0x30, D}. f20 is restored.
void vector_pair_op(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float saved_f20 = ctx.fpr[20];
    GuestFrame frame(ctx, 0x60u);
    const u32 temp_b = frame.at(0x0Cu);
    const u32 temp_a = frame.at(0u);
    const u32 temp_d = frame.at(0x18u);
    put(rt, frame.at(0x30u), out);
    const u32 p = word(rt, self + 8u);
    const u32 q = word(rt, self + 0xCu);
    const u32 vec_p = p + offset;
    const u32 vec_q = q + offset;
    ctx.fpr[12] = std::bit_cast<float>(word(rt, self + 0x10u));
    ctx.fpr[20] = std::bit_cast<float>(word(rt, self + 0x14u));
    for (u32 k = 0u; k < 12u; k += 4u) put(rt, temp_b + k, word(rt, vec_p + k));
    call_set(rt, ctx, 0x08B4A5E8u, {temp_b, vec_p});
    ctx.fpr[12] = ctx.fpr[20];
    for (u32 k = 0u; k < 12u; k += 4u) put(rt, temp_a + k, word(rt, vec_q + k));
    call_set(rt, ctx, 0x08B4A5E8u, {temp_a, vec_p});
    for (u32 k = 0u; k < 12u; k += 4u) put(rt, temp_d + k, word(rt, temp_b + k));
    call_set(rt, ctx, 0x08B4AA34u, {temp_d, temp_d, temp_a});
    call_set(rt, ctx, 0x08BADADCu, {frame.at(0x30u), temp_d});
    ctx.fpr[20] = saved_f20;
}

// 0x08938428 and 0x089393B4 (the callee is 0x089383E4 / 0x08939370): a0 = self, a1 = table (a count byte, then bit fields), a2 = out.
// For each entry i the 4 bytes at data + ((bit < 0 ? bit + 7 : bit) >> 3) form a little-endian word, shifted right by the bit offset
// within the byte (((bit + sign) & 7) - sign, sign = 7 for a negative bit), and callee(self, value, out + i) returns the bit count
// the offset advances by. Returns the count (0 leaves the table unread).
u32 read_bit_fields(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 callee) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 table = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 count = static_cast<u32>(load8(table));
    if (count == 0u) return 0u;
    const u32 data = table + 1u;
    u32 bit = 0u;
    for (u32 i = 0u; i < count; ++i) {
        const s32 signed_bit = static_cast<s32>(bit);
        const u32 base = data + static_cast<u32>((signed_bit < 0 ? signed_bit + 7 : signed_bit) >> 3);
        const u32 window = static_cast<u32>(load8(base)) | (static_cast<u32>(load8(base + 1u)) << 8) |
                           (static_cast<u32>(load8(base + 2u)) << 16) | (static_cast<u32>(load8(base + 3u)) << 24);
        const u32 sign = signed_bit < 0 ? 7u : 0u;
        const u32 shift = ((bit + sign) & 7u) - sign;
        const u32 value = window >> (shift & 31u);
        bit += call_set(rt, ctx, callee, {self, value, out + i});
    }
    return count;
}

// 0x08BFE808 and four copies (the member call differs): allocates 0x18 bytes (0x08A5BC20), links the object through 0x08A6972C
// (its +0x10 part) and `member_call` (its +0x14 part, with the size word at a3 + 4), inserts it with 0x08B5F2B8 under the flag (1 unless
// a1 == 0 and a2 != self + 4 and the word at a3 is not below the word at a2 + 0x10), counts it at self+0x14 and returns it.
u32 append_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 member_call) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 target = ctx.gpr[6];
    const u32 size_ptr = ctx.gpr[7];
    const u32 list = self + 4u;
    u32 flag = 1u;
    if (source == 0u && target != list) flag = word(rt, size_ptr) < word(rt, target + 0x10u) ? 1u : 0u;
    const u32 object = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    if (object + 0x10u != 0u) {
        call_set(rt, ctx, 0x08A6972Cu, {object + 0x10u, size_ptr});
        call_set(rt, ctx, member_call, {object + 0x14u, size_ptr + 4u});
    }
    call_set(rt, ctx, 0x08B5F2B8u, {flag, object, target, list});
    put(rt, self + 0x14u, word(rt, self + 0x14u) + 1u);
    return object;
}

// 0x08A29268 and 0x08A29338 (the getter is 0x08B1D900 / 0x08B1D860): for a1 > 0, the object at *a2 (the text 0x08CAB54C when it is null)
// calls its vtable slot +0xC into the slot sp + 8 (a0 = that slot, a1 = the object). When 0x08B1D7BC accepts the value there, the getter
// gives a result for 0x08A85B1C with the slot sp + 4; that result is copied to a0 when it is not the slot (0x08A5BAD8) and the slot is
// released (0x08A5B9EC). Then the word at sp + 8 minus 12 is released through 0x08B8542C with (word - 12, sp), unless it is the static
// sentinel 0x08D74FD0 or 0x08B60804 (word - 4, -1) returns a positive value.
void destroy_bound_result(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 getter) {
    const u32 dest = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 holder = ctx.gpr[6];
    if (count <= 0) return;
    GuestFrame frame(ctx, 0x20u);
    const u32 out = frame.at(8u);
    const u32 object = word(rt, holder);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAB54Cu});
    const u32 vtable = word(rt, object);
    call_set(rt, ctx, word(rt, vtable + 0xCu), {out, object});
    if (call_set(rt, ctx, 0x08B1D7BCu, {word(rt, out)}) != 0u) {
        const u32 value = call_set(rt, ctx, getter, {word(rt, out), 0u});
        const u32 slot = frame.at(4u);
        call_set(rt, ctx, 0x08A85B1Cu, {slot, value});
        if (dest != slot) call_set(rt, ctx, 0x08A5BAD8u, {dest, word(rt, slot)});
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
    }
    const u32 node = word(rt, out) - 0xCu;
    if (node == 0x08D74FD0u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {word(rt, out) - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
}

// Which value a bound member gets from the query: the raw v0, v0 != 0 (sltu), or the float f0 moved to f12 (the member's a1 kept).
enum class QueryUse { kRaw, kNonZero, kFloat };

// 0x08BFFAFC, 0x08C0AC4C, 0x08C0AE20 and 0x08C0AAE0 (each with its own build, make, text and query): for a2 > 0, builds an object through
// `build` into the slot sp + 4, takes the bound member of that object (the pointer or vtable offset at a0 = holder, adjusted by holder + 4:
// odd = vtable), makes a second object through `make` into sp (a3 as the argument), checks it against null (`text`), asks it through
// `query`, and calls the member with (self, the query value as chosen by `use`). Both slots are released (0x08A5B9EC).
void bound_member_with_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 build, u32 make, u32 text, u32 query,
                             QueryUse use) {
    const u32 count = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    const u32 holder = ctx.gpr[8];
    const u32 pointer = word(rt, holder);
    const u32 adjustment = word(rt, holder + 4u);
    if (static_cast<s32>(count) <= 0) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 outer = frame.at(4u);
    u32 member = pointer;
    call_set(rt, ctx, build, {outer});
    const u32 self = word(rt, outer) + sra(adjustment, 1);
    if ((adjustment & 1u) != 0u) member = word(rt, word(rt, self) + pointer);
    call_set(rt, ctx, make, {frame.at(0u), argument});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {text});
    const u32 result = call_set(rt, ctx, query, {object});
    switch (use) {
    case QueryUse::kRaw:
        call_set(rt, ctx, member, {self, result});
        break;
    case QueryUse::kNonZero:
        call_set(rt, ctx, member, {self, result != 0u ? 1u : 0u});
        break;
    case QueryUse::kFloat:
        ctx.fpr[12] = ctx.fpr[0];
        call_set(rt, ctx, member, {self});
        break;
    }
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {outer});
}
// Copies the member of an object built into a slot (0x08826700 is the same with another query).
void func_088261CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { init_member_copy(rt, ctx, 0x0885BCA8u); }
// Compares two objects (a0, a1 point to pointers to them): 1 when they match (see objects_match), else 0.
void func_088977E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    G[2] = objects_match(rt, ctx, word(rt, G[4]), word(rt, G[5])) ? 1u : 0u;
}
// Vector pair op at offset 0x1C of the two sub-objects of self (see vector_pair_op).
void func_088A083C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vector_pair_op(rt, ctx, 0x1Cu); }
// Reads the bit fields of a table into out with 0x089383E4 (see read_bit_fields); returns the count.
void func_08938428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = read_bit_fields(rt, ctx, 0x089383E4u); }
void func_0897DC1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_floats(rt, ctx, 0x0897D704u); }
void func_089CE5C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { combine_member_pair(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x30u, 0x089CE564u); }
// Destroys the bound result of a holder (see destroy_bound_result, getter 0x08B1D900).
void func_08A29268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_bound_result(rt, ctx, 0x08B1D900u); }
// Appends an object to the list at self + 4 (see append_object), returns it.
void func_08BFE808(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = append_object(rt, ctx, 0x08A5D424u); }
// Calls a bound member of an object built through 0x089BEE4C, with the query's truth value (see bound_member_with_query).
void func_08BFFAFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bound_member_with_query(rt, ctx, 0x089BEE4Cu, 0x08A85940u, 0x08CA5EACu, 0x08A855E8u, QueryUse::kNonZero); }
// Calls a bound member with the float query result in f12 (see bound_member_with_query).
void func_08C0AC4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bound_member_with_query(rt, ctx, 0x089EE140u, 0x08A87CD8u, 0x08CA7EC8u, 0x08A87824u, QueryUse::kFloat); }
// Calls a bound member with the raw query result (see bound_member_with_query).
void func_08C0AE20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bound_member_with_query(rt, ctx, 0x089EE140u, 0x08A85940u, 0x08CA7EC0u, 0x08A855E8u, QueryUse::kRaw); }
// Two bound members applied in turn, results to 0x08C3141C (see apply_bound_pair).
void func_08C3A1A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_bound_pair(rt, ctx, 0x08C3141Cu); }
void func_08C5406C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_with_member(rt, ctx, 0x08B61540u); }
// Same as 0x088261CC with query 0x0885C138.
void func_08826700(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { init_member_copy(rt, ctx, 0x0885C138u); }
// Same comparison as 0x088977E4 (a copy).
void func_08898110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    G[2] = objects_match(rt, ctx, word(rt, G[4]), word(rt, G[5])) ? 1u : 0u;
}
// Vector pair op at offset 0x28 of the two sub-objects of self (see vector_pair_op).
void func_088A090C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vector_pair_op(rt, ctx, 0x28u); }
// Same as 0x08938428 with callee 0x08939370.
void func_089393B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = read_bit_fields(rt, ctx, 0x08939370u); }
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
// Same as 0x08A29268 with getter 0x08B1D860.
void func_08A29338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { destroy_bound_result(rt, ctx, 0x08B1D860u); }
// 0x08BFE92C, 0x08C1D2DC and 0x08C35280 (one shape, three member calls): appends a node to the list at self. The flag a0 is 1
// when a1 is set or a2 is self + 4, else whether the first word of a3 is below the word at a2 + 0x10 (unsigned). A node of 0x18
// bytes is allocated (0x08A5BC20); when its + 0x10 part is non-null it is set up (0x08A6972C) and `member` is called on its + 0x14.
// Then 0x08B5F2B8 takes the flag, the node, a2 and self + 4; the list count at self + 0x14 goes up by one. v0 is the node.
void append_with_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 member) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 owner = self + 4u;
    u32 flag = 1u;
    if (ctx.gpr[5] == 0u && other != owner) {
        flag = word(rt, source) < word(rt, other + 0x10u) ? 1u : 0u;
    }
    ctx.gpr[4] = 0x18u;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 result = ctx.gpr[2];
    const u32 node = result + 0x10u;
    ctx.gpr[5] = source;
    ctx.gpr[4] = node;
    if (node != 0u) {
        call_here(rt, ctx, 0x08A6972Cu);
        ctx.gpr[5] = source + 4u;
        ctx.gpr[4] = result + 0x14u;
        call_here(rt, ctx, member);
    }
    ctx.gpr[4] = flag;
    ctx.gpr[5] = result;
    ctx.gpr[6] = other;
    ctx.gpr[7] = owner;
    call_here(rt, ctx, 0x08B5F2B8u);
    const u32 count = word(rt, self + 0x14u) + 1u;
    put(rt, self + 0x14u, count);
    ctx.gpr[2] = result;
    ctx.gpr[3] = count;
}
void func_08BFE92C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { append_with_member(rt, ctx, 0x089FCC10u); }
void func_08C1D2DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { append_with_member(rt, ctx, 0x08A590CCu); }
// Same as 0x08BFE808 with member call 0x08A76ABC.
void func_08C25B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x18u; G[20] = G[6]; G[19] = G[18] + 4u; G[17] = G[7]; G[21] = 1u; if (G[5] == 0u && G[6] != G[19]) { G[2] = word(rt, G[7]); G[3] = word(rt, G[6] + 0x10u); G[2] = G[2] < G[3] ? 1u : 0u; G[21] = G[2] != 0u ? 1u : 0u; } G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[2] += 0x10u; G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[5] = G[17] + 4u; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A76ABCu); } G[4] = G[21]; G[6] = G[20]; G[7] = G[19]; G[5] = G[16]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[18] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[18] + 0x14u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C35280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { append_with_member(rt, ctx, 0x08AAE214u); }
// Calls a bound member with the query's truth value (see bound_member_with_query).
void func_08C0AAE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bound_member_with_query(rt, ctx, 0x089EE140u, 0x08A85940u, 0x08CA7EC0u, 0x08A855E8u, QueryUse::kNonZero); }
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
// 0x08C194B8: for a count a2 > 0, builds an object through 0x08A23C8C in the slot at sp + 4 and resolves the bound member
// {pointer or vtable offset *t0, adjustment *(t0 + 4)} against it; a second object is made through 0x08A87CD8 (slot at sp, a3 as
// argument) and asked through 0x08A87824 for a float (passed in f12); the member is called with (self, that float); both slots are
// released (0x08A5B9EC). A null object gets the message 0x08CAACD0 through 0x08A5BB7C.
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
    ctx.gpr[2] = 0x08D70000u;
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
    ctx.gpr[3] = word(rt, first); // the vtable stays in v1: a method that leaves v1 alone hands it on
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 r1 = ctx.gpr[2];
    const u32 second = word(rt, list + 4u);
    ctx.gpr[4] = text;
    if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = second;
    ctx.gpr[3] = word(rt, second); // the vtable stays in v1: a method that leaves v1 alone hands it on
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x50u);
    call_here(rt, ctx, ctx.gpr[2]);
    put(rt, frame.at(0u), ctx.gpr[2]);
    put(rt, frame.at(4u), ctx.gpr[3]);
    const u32 third = word(rt, list + 8u);
    ctx.gpr[4] = text;
    if (third == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = third;
    ctx.gpr[3] = word(rt, third); // the vtable stays in v1: a method that leaves v1 alone hands it on
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x54u);
    call_here(rt, ctx, ctx.gpr[2]);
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
    ctx.gpr[3] = word(rt, holder_object);  // v1 = the vtable: a method that writes no v1 passes it on
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x50u);
    call_here(rt, ctx, ctx.gpr[2]);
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
void func_08829370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[2] = 0xFFFFu;
            if (ctx.gpr[5] == 0xFFFFu) {
                ctx.gpr[4] = 0x08CE2B64u;
                call_here(rt, ctx, 0x08B28DCCu);
                ctx.gpr[2] = 0x08CE0000u;
                ctx.gpr[5] = 0x08C9A29Cu;
                ctx.gpr[7] = 0x088292DCu;
                ctx.gpr[8] = 0x0882D3D8u;
                ctx.gpr[9] = 0x08829300u;
                put(rt, 0x08CE2B60u, 0u);
                ctx.gpr[3] = 0x08CE0000u;
                ctx.gpr[4] = 0x08CE2B40u;
                ctx.gpr[6] = 0x20u;
                put(rt, 0x08CE2B5Cu, 0u);
                tail = 0x08A92114u;
            }
        } else {
            ctx.gpr[2] = 0xFFFFu;
            if (ctx.gpr[4] == 0u && ctx.gpr[5] == 0xFFFFu) {
                ctx.gpr[2] = 0x08CE0000u;
                ctx.gpr[4] = word(rt, 0x08CE2B5Cu);
                if (ctx.gpr[4] != 0u) call_here(rt, ctx, 0x08A5B930u);
                ctx.gpr[2] = 0x08CE0000u;
                ctx.gpr[4] = word(rt, 0x08CE2B60u);
                if (ctx.gpr[4] != 0u) call_here(rt, ctx, 0x08A5B930u);
                ctx.gpr[4] = 0x08CE2B64u;
                tail = 0x08B28DC4u;
            }
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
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
    ctx.gpr[6] = 0u;  // 0x088F8A84 stores this byte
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
void func_088A70CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    put(rt, self + 4u, __builtin_bswap32(0x65u));
    store8(self + 8u, 0u);
    store8(self + 9u, 0u);
    store8(self + 0xAu, 0u);
    store8(self + 0xBu, 0u);
    u32 slot = self + 0x30u;
    for (u32 index = 0u; index != 3u; ++index) {
        call_set(rt, ctx, 0x089322CCu, {slot + 8u});
        put(rt, slot + 8u, 0xFFFFFFFFu);
        put(rt, slot + 0xCu, 0xFFFFFFFFu);
        slot += 0x180u;
    }
    call_set(rt, ctx, 0x089582F8u, {self + 0xCu});
    ctx.gpr[2] = 0u;
    ctx.gpr[4] = 0u;
    ctx.gpr[3] = 0xFFFFFFFFu;
    store16(self + 0x4BEu, ctx.gpr[4]);
    store8(self + 0x2Du, ctx.gpr[3]);
    put(rt, self + 0x30u, ctx.gpr[2]);
    store8(self + 0x2Cu, 0u);
    store8(self + 0x2Eu, 0u);
    store8(self + 0x2Fu, 0u);
    store16(self + 0x4B8u, ctx.gpr[4]);
    store16(self + 0x4BAu, ctx.gpr[4]);
    store16(self + 0x4BCu, ctx.gpr[4]);
}
void func_088A7628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4]);
    const u32 record = ctx.gpr[5];
    const u32 tag = word(rt, record);
    const u32 scale = sext(load8(object + 8u), 8u);
    const u32 slot = object + ((scale << 9) - (scale << 7)) + 0x38u;
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = slot;
    if (__builtin_bswap32(word(rt, object + 4u)) != tag) return;

    const u32 begin = record + 4u;
    const u32 end = record + 0x184u;
    const bool aligned = ((begin | slot) & 3u) == 0u;
    const auto read = [&rt, aligned](u32 address) -> u32 {
        if (aligned) return word(rt, address);
        return load8(address) | (load8(address + 1u) << 8) | (load8(address + 2u) << 16) | (load8(address + 3u) << 24);
    };
    u32 src = begin;
    u32 dst = slot;
    u32 last_high = 0u;
    do {
        const u32 w0 = read(src);
        const u32 w1 = read(src + 4u);
        const u32 w2 = read(src + 8u);
        const u32 w3 = read(src + 0xCu);
        put(rt, dst, w0);
        put(rt, dst + 4u, w1);
        put(rt, dst + 8u, w2);
        put(rt, dst + 0xCu, w3);
        src += 0x10u;
        dst += 0x10u;
        last_high = w1;
    } while (src != end);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = last_high;
}
void func_088E5FE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (source != 0u) {
            const u32 object = word(rt, self);
            ctx.gpr[4] = object;
            ctx.gpr[3] = word(rt, object);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
            call_here(rt, ctx, ctx.gpr[2]);

            const u32 second = word(rt, self + 4u);
            ctx.gpr[2] = second;
            ctx.gpr[4] = second;
            ctx.gpr[5] = source;
            if (second != 0u) {
                ctx.gpr[2] = word(rt, second);
                ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x3Cu);
                call_here(rt, ctx, ctx.gpr[3]);
            }

            ctx.gpr[4] = word(rt, self) + 0xC4u;
            call_here(rt, ctx, 0x08B344E0u);
            const u32 third = word(rt, self + 4u);
            ctx.gpr[2] = third;
            ctx.gpr[4] = third + 0xC4u;
            if (third != 0u) call_here(rt, ctx, 0x08B344E0u);

            const u32 block = call_set(rt, ctx, 0x088ED374u, {word(rt, self), 0u});
            put(rt, block, 0u);
            ctx.gpr[3] = sext(load8(source), 8u);
            store8(block + 8u, 0u);
            put(rt, block + 4u, ctx.gpr[3]);

            const u32 fourth = word(rt, self + 4u);
            ctx.gpr[2] = fourth;
            ctx.gpr[4] = fourth + 0xC4u;
            if (fourth != 0u) call_here(rt, ctx, 0x08B3457Cu);
            ctx.gpr[4] = word(rt, self) + 0xC4u;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B3457Cu);
}
void func_088E8DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 a1_in = ctx.gpr[5];
    const u32 a2_in = ctx.gpr[6];
    const u32 a3_in = ctx.gpr[7];
    const u32 t0_in = ctx.gpr[8];
    ctx.gpr[5] = 0u;
    const u32 member = word(rt, self + 0xCu);
    ctx.gpr[2] = member;
    if (member == 0u) return;

    ctx.gpr[4] = member;
    ctx.gpr[2] = word(rt, member);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x30u);
    call_here(rt, ctx, ctx.gpr[3]);

    const u32 again = word(rt, self + 0xCu);
    ctx.gpr[4] = again;
    ctx.gpr[3] = word(rt, again);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x38u);
    call_here(rt, ctx, ctx.gpr[2]);

    const u32 block = ctx.gpr[2];
    ctx.fpr[0] = float_at(rt, block);
    put_float(rt, frame.at(0u), ctx.fpr[0]);
    ctx.fpr[1] = float_at(rt, block + 4u);
    put_float(rt, frame.at(4u), ctx.fpr[1]);
    ctx.fpr[0] = float_at(rt, block + 8u);
    put_float(rt, frame.at(8u), ctx.fpr[0]);
    ctx.fpr[1] = float_at(rt, block + 0xCu);
    put_float(rt, frame.at(0xCu), ctx.fpr[1]);
    call_set(rt, ctx, 0x088D1858u, {self + 0x30u, frame.at(0u), a1_in, a2_in, a3_in, t0_in});
    call_set(rt, ctx, 0x088D05BCu, {self + 0x200u, a3_in, t0_in});
}
void func_088F8734(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 input = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 matrix = ctx.gpr[6];
    call_set(rt, ctx, 0x08B5A7A8u, {frame.at(0u), input});
    ctx.fpr[12] = float_at(rt, frame.at(8u));
    ctx.fpr[13] = std::bit_cast<float>(0x3A83126Fu);
    call_here(rt, ctx, 0x088F77ACu);

    const float d = ctx.fpr[0];
    const float negd = -d;
    const float x = float_at(rt, frame.at(0u));
    const float y = float_at(rt, frame.at(4u));
    const float out0 = -(psp_mul(x, float_at(rt, matrix + 0xC0u)) + psp_mul(y, float_at(rt, matrix + 0xC4u))
                         + psp_mul(d, float_at(rt, matrix + 0xC8u)) + psp_mul(negd, float_at(rt, matrix + 0xCCu))) / d;
    const float out1 = -(psp_mul(x, float_at(rt, matrix + 0xD0u)) + psp_mul(y, float_at(rt, matrix + 0xD4u))
                         + psp_mul(d, float_at(rt, matrix + 0xD8u)) + psp_mul(negd, float_at(rt, matrix + 0xDCu))) / d;
    put_float(rt, out, out0);
    put_float(rt, out + 0xCu, negd);
    put_float(rt, out + 8u, d);
    put_float(rt, out + 4u, out1);
}
void func_08945DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float saved20 = ctx.fpr[20];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 record = word(rt, ctx.gpr[4] + 8u);
        float f20 = float_at(rt, record + 0x714u);
        call_here(rt, ctx, 0x0895549Cu);
        float f0 = psp_mul(ctx.fpr[0], std::bit_cast<float>(0x42DE38E4u));
        float f1 = float_at(rt, record + 0x718u);
        const bool first = f1 < f20;
        const float f2 = f0 + f1;
        f1 = f1 - f0;
        float clamped = f1;
        if (first) {
            clamped = f2;
            if (f20 < f2) clamped = f20;
        } else if (f1 < f20) {
            clamped = f20;
        }
        put_float(rt, record + 0x718u, clamped);

        float f5 = float_at(rt, record + 0x720u);
        float f3 = float_at(rt, record + 0x71Cu);
        const float rate = std::bit_cast<float>(0x3C88AB7Cu);
        f0 = float_at(rt, record + 0x6B8u) - f5;
        f0 = psp_mul(f0, std::bit_cast<float>(0x43480000u));
        f0 = f0 + psp_mul(f3, std::bit_cast<float>(0xC1A00000u));
        f0 = psp_mul(f0, rate);
        f3 = f3 + f0;
        const float f4 = psp_mul(f3, rate);
        put_float(rt, record + 0x71Cu, f3);
        f5 = f5 + f4;
        put_float(rt, record + 0x720u, f5);
        ctx.fpr[0] = f0;
    }
    ctx.fpr[20] = saved20;
}
void func_089599F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float saved20 = ctx.fpr[20];
    const float saved21 = ctx.fpr[21];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first = word(rt, ctx.gpr[4] + 8u);
        const u32 second = word(rt, ctx.gpr[4] + 0xCu);
        ctx.gpr[3] = first;
        ctx.gpr[2] = second;
        float total = ctx.fpr[12];
        const float gap = float_at(rt, first + 0x18u) - float_at(rt, first + 0x48u);
        if (float_at(rt, second + 0x5Cu) < gap) {
            const float a = float_at(rt, first + 0x64u);
            const float b = float_at(rt, first + 0x6CCu);
            const float c = float_at(rt, first + 0x6D0u);
            const float d = float_at(rt, first + 0x68u);
            const float e = float_at(rt, first + 0x6Cu);
            const float g = float_at(rt, first + 0x6D4u);
            const float sum = psp_mul(b, a) + psp_mul(c, d) + psp_mul(g, e);
            if (0.0f < sum) {
                const float scaled = psp_mul(e, sum);
                ctx.gpr[4] = word(rt, ctx.gpr[4]);
                ctx.gpr[5] = load8(first);
                call_here(rt, ctx, 0x08959180u);
                const u32 flag = load8(ctx.gpr[2] + 0x77u);
                ctx.gpr[4] = flag;
                ctx.gpr[3] = high_half(0x08CF3540u);
                const float k = float_at(rt, 0x08CF3540u);
                float s20 = scaled;
                if (flag != 0u) s20 = psp_mul(s20, std::bit_cast<float>(0x40A00000u));
                const float delta = psp_mul(psp_mul(s20, k), std::bit_cast<float>(0xBC88AB7Cu));
                total = total + delta;
            }
        }
        ctx.fpr[0] = total;
    }
    ctx.fpr[20] = saved20;
    ctx.fpr[21] = saved21;
}
void func_089735A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 table = 0x08D74FD0u;
    const u32 owner = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0x08CCDA20u);
    put(rt, frame.at(0x18u), table + 0xCu);
    put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(rt, frame.at(0x20u), frame.at(4u));

    ctx.gpr[4] = object;
    ctx.gpr[5] = frame.at(0x14u);
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = word(rt, vtable + 8u);
    call_here(rt, ctx, ctx.gpr[2]);

    const u32 stored = word(rt, frame.at(0x18u));
    ctx.gpr[3] = stored;
    put(rt, frame.at(0x14u), 0x08CCD990u);
    const u32 inner = stored - 0xCu;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = stored - 4u;
    ctx.gpr[2] = 0x08CCD990u;
    if (inner != table) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = inner;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }

    ctx.gpr[4] = owner;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, 0x08969064u);
}
void func_08990FFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_set(rt, ctx, 0x08994FD4u, {self});
    put(rt, self, 0x08CCC840u);
    put(rt, self + 0x38u, 0x08CCCA9Cu);
    call_set(rt, ctx, 0x08A399C0u, {self + 0x12Cu, 0x08CF6ED8u});
    const u32 sub = self + 0x130u;
    call_set(rt, ctx, 0x08984824u, {sub});
    put(rt, self + 0x220u, 0u);
    put(rt, self + 0x224u, 0u);
    for (u32 index = 0u; index != 0x80u; ++index) put(rt, self + 0x228u + index * 4u, 0x08D74FD0u + 0xCu);
    put(rt, self + 0x4A8u, 0u);
    put(rt, self + 0x4ACu, 0u);
    put(rt, self + 0x4B0u, 0u);
    put(rt, self + 0x4B4u, 1u);
    put(rt, self + 0x4B8u, 0u);
    put(rt, self + 0x4BCu, 0u);
    store8(self + 0x4C0u, 0u);
    store8(sub + 0xC4u, 1u);
    store8(sub + 0x38u, 0u);
    put(rt, sub + 0x3Cu, 0u);
    store8(sub + 0x36u, 1u);
    put(rt, self + 0x120u, 1u);
    const u32 flags = word(rt, self + 0xE0u) | 0x40000u;
    put(rt, self + 0xE0u, flags);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = flags;
    ctx.gpr[4] = 0x40000u;
}
void func_089C1D64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_set(rt, ctx, 0x08A0FDD8u, {self});
    put(rt, self, 0x08CCA380u);
    put(rt, self + 0x38u, 0x08CCA54Cu);
    put(rt, self + 0x78u, 0u);
    const u32 block0 = self + 0x80u;
    const u32 block1 = self + 0x90u;
    const u32 block2 = self + 0xB0u;
    const u32 block3 = self + 0xD0u;
    put(rt, block0, 0u);
    put(rt, block0 + 0xCu, 0u);
    put(rt, block0 + 4u, 0u);
    put(rt, block0 + 8u, 0u);
    put(rt, block1, 0u);
    put(rt, block1 + 0xCu, 0u);
    put(rt, block1 + 4u, 0u);
    put(rt, block1 + 8u, 0u);
    put(rt, block2, 0u);
    put(rt, block2 + 0xCu, 0u);
    put(rt, block2 + 4u, 0u);
    put(rt, block2 + 8u, 0u);
    put(rt, block3, 0u);
    put(rt, self + 0xCCu, 0u);
    put(rt, block3 + 4u, 0u);
    put_float(rt, self + 0xA0u, 1.0f);
    put_float(rt, self + 0xC0u, 1.0f);
    put_float(rt, self + 0xC4u, std::bit_cast<float>(0x3E99999Au));
    store8(self + 0xC8u, 0u);
    store8(self + 0xC9u, 0u);
    store8(self + 0xCAu, 0u);
    store8(self + 0xCBu, 1u);
    put_float(rt, block3 + 0xCu, -1.0f);
    put_float(rt, block3 + 8u, -1.0f);
    ctx.fpr[0] = std::bit_cast<float>(0x3E99999Au);
    ctx.fpr[1] = 1.0f;
    ctx.fpr[2] = -1.0f;
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = 0x08CCA54Cu;
}
void func_08A174CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    constexpr u32 kSlot = 0x08CF6244u;
    constexpr u32 kTable = 0x08D74FD0u;
    if (first == 1u) {
        if (second != 0xFFFFu) {
            ctx.gpr[2] = 0xFFFFu;
            return;
        }
        put(rt, kSlot + 4u, 0u);
        ctx.gpr[2] = kTable + 0xCu;
        put(rt, kSlot, ctx.gpr[2]);
        ctx.gpr[4] = 0x08CF6250u;
        ctx.gpr[5] = kSlot;
        call_here(rt, ctx, 0x08B28DCCu);
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (first != 0u || second != 0xFFFFu) return;

    ctx.gpr[4] = 0x08CF6250u;
    call_here(rt, ctx, 0x08B28DC4u);
    ctx.gpr[2] = kSlot;
    const u32 pending = word(rt, kSlot + 4u);
    if (pending != 0u) {
        ctx.gpr[4] = pending;
        call_here(rt, ctx, 0x08A5B930u);
    }
    const u32 inner = word(rt, kSlot);
    ctx.gpr[4] = inner;
    ctx.gpr[2] = kTable;
    const u32 owner = inner - 0xCu;
    if (owner == kTable) return;

    ctx.gpr[4] = inner - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    call_here(rt, ctx, 0x08B60804u);
    if (static_cast<s32>(ctx.gpr[2]) > 0) return;
    ctx.gpr[4] = owner;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08B8542Cu);
}
// 0x088A70CC: resets the record at a0. Word 0x65000000 at +4, bytes at +8..+B zero; three 0x180-byte slots from +0x30, each
// given to 0x089322CC (a0 = slot + 8) and then -1 at slot + 8 and slot + 0xC; 0x089582F8 on +0xC; then byte -1 at +0x2D, zero
// bytes at +0x2C/+0x2E/+0x2F, word 0 at +0x30 and halfwords 0 at +0x4B8/+0x4BA/+0x4BC/+0x4BE. Exit: v0 = 0, v1 = -1, a0 = 0.
// 0x088A7628: a1 points at a record (a word tag, then 0x180 bytes from a1 + 4). The object is *a0; its byte at +8 (signed)
// scales the slot: slot = object + 384 * scale + 0x38. When the byte-swapped word at object + 4 equals the tag, the 0x180 bytes
// are copied to the slot, 16 bytes per step (word reads when both addresses are word aligned, byte-assembled reads otherwise),
// and v0 = 1; v1 = the last word read. Otherwise v0 = 0 and v1 = slot.
// 0x088E5FE4: a1 == 0 returns at once (v0 and v1 untouched). Otherwise: the virtual +0x3C of the object *a0 is called with
// (object, a1); the same for the object at a0 + 4 when set; then 0x08B344E0 on object + 0xC4 and, when set, on (a0 + 4) + 0xC4;
// a block from 0x088ED374 (a1 = 0) gets word 0 at +0, byte 0 at +8 and the signed byte at a1 at +4; 0x08B3457C runs on
// (a0 + 4) + 0xC4 when set, then is tail-jumped with object + 0xC4.
// 0x088E8DE0: when the object at a0 + 0xC is set: its virtual +0x30 (a0 = that object, a1 = 0), then its virtual +0x38 (the
// result is a float block); the four floats of the block are copied into a 16-byte frame buffer and 0x088D1858 runs with
// (a0 + 0x30, buffer, a1, a2, a3, t0 as passed in); then 0x088D05BC with (a0 + 0x200, a3, t0). v0 = the member when it is zero.
// 0x088F8734: transforms the input vector (a0) with the 4 x 4 block at a2: 0x08B5A7A8 fills a frame buffer from (a0, a1 = a0 in),
// the scale d = f0 comes from 0x088F77AC (f12 = buffer + 8, f13 = 0x3A83126F), and the outputs at a1 are
// -(x*m0 + y*m1 + d*m2 - d*m3) / d, -d, d and -(x*m4 + y*m5 + d*m6 - d*m7) / d at +0, +0xC, +8 and +4 (m = matrix + 0xC0 .. 0xDC).
// 0x08945DB0: a0 = object with the record at +8. f0 = 0x0895549C (a0 unchanged) scaled by 0x42DE38E4; the float at record +0x718
// is clamped between the old value (f20 = record +0x714) and the scaled sum / difference, then written back. The two floats at
// +0x71C and +0x720 are updated from the record's +0x6B8 and +0x71C (rate 1/60, 200 and -20 as the original constants). f0 = the
// last product. f20 is restored.
// 0x089599F0: f12 is the start value. The object (a0) holds two records: +8 (first) and +0xC (second). When the second's float
// at +0x5C is below first's (+0x18 - +0x48), the sum of three products of first's +0x6C..+0x6D4 terms is taken; when it is
// positive, 0x08959180 runs with (a0 = word(object), a1 = byte at first), and the result is scaled by the constant at 0x08CF3540
// (and by 5 when the byte at second + 0x77 is set) and added to the start value. Exit: f0 = the value; v1 = 0x08CF0000 on the call path.
// 0x089735A0: builds a 0x14-byte record on the frame (+0x14: 0x08CCDA20, +0x18: 0x08D74FDC, +0x1C: -1, +0x20: the pointer to
// the frame's word +4, and words 0 at +4..+0x10). The object a1 gets virtual +8 with a1 = the record; then the record's +0x18 word is
// read back as the table pointer: when it is not 0x08D74FD0 + 0xC, 0x08B60804 (a0 = pointer - 4, a1 = -1) and, when that result is
// <= 0, 0x08B8542C (a0 = pointer - 0xC, a1 = frame) run. Last, 0x08969064 with (a0, a1 = frame + 4) as passed in.
// 0x08990FFC: object constructor. 0x08994FD4 on the object first (a0 unchanged), vtables 0x08CCC840 at +0 and 0x08CCCA9C at +0x38,
// 0x08A399C0 on +0x12C (a1 = 0x08CF6ED8), 0x08984824 on +0x130; zero words at +0x220, +0x224, +0x4A8..+0x4BC; a 128-word table at
// +0x228 filled with 0x08D74FDC; byte 0 at +0x4C0, byte 1 at +0x166 and +0x1F4 (the +0x130 sub-object), zero at +0x168 and +0x16C;
// word 1 at +0x120 and +0x4B4; bit 0x40000 set in the word at +0xE0. Exit: v0 = 1, v1 = the new word at +0xE0, a0 = 0x40000.
// 0x089C1D64: constructor-like reset of the object at a0: 0x08A0FDD8 on the object first (a0 unchanged), then the vtable
// 0x08CCA380 at +0 and 0x08CCA54C at +0x38, zero fields, the floats 1.0 at +0xA0 and +0xC0, 0.3 at +0xC4, -1.0 in the block at +0xD0
// (+0xDC and +0xD8), the flags at +0xC8..+0xCB (byte 1 at +0xCB) and the blocks at +0x80, +0x90, +0xB0 and +0xD0 cleared.
// Exit: v0 = 1, v1 = 0x08CCA54C, f0 = 0.3, f1 = 1.0, f2 = -1.0.
// 0x08A174CC: a0 == 1 and a1 == 0xFFFF: the slot at 0x08CF6244 gets 0x08D74FDC and zero at +4 and 0x08B28DCC runs (a0 = 0x08CF6250).
// a0 == 0 and a1 == 0xFFFF: 0x08B28DC4 (a0 = 0x08CF6250); then 0x08A5B930 on the slot's +4 when set; then with the slot's
// object o (a0 = word(slot), o' = o - 0xC): when o' is not 0x08D74FD0, 0x08B60804 (a0 = o - 4, a1 = -1) and, when that is <= 0,
// 0x08B8542C (a0 = o', a1 = frame). Every other input returns v0 = 0xFFFF.
// 0x08A29B1C: calls 0x08AB983C with the arguments as they came in, then keys a table lookup: 0x08A98C1C(a0 = frame + 8, a1 = 2)
// returns the key; the lookups 0x08A85B1C (a0 = frame + 4, a1 = key & 0x3FF, then a0 = frame, a1 = key >> 10 & 0x3F) give the
// nodes whose contents are released through 0x08A5BAD8 (node, word) and 0x08A5B9EC (the frame's pointer) in turn; the third
// release 0x08A5BAD8 runs with the entry a0 and the word at frame + 8 when the entry a0 is not the frame + 8 pointer.
void func_08A29B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(8u); G[20] = G[4]; G[17] = frame.at(4u); call_here(rt, ctx, 0x08AB983Cu); G[4] = G[19]; G[5] = 2u; G[18] = G[2]; call_here(rt, ctx, 0x08A98C1Cu); G[2] = word(rt, frame.at(8u)); G[4] = G[17]; G[5] = G[18] & 0x3FFu; G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, frame.at(8u)); G[4] = frame.at(0u); G[5] = (G[18] >> 10) & 0x3Fu; G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A85B1Cu); G[16] += 4u; G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; if (G[20] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08A33850: a0 = self, a1 = record. 0x08B1B668 (a0 = record + 0x14) gives two words; their OR decides the path. Zero: 0x08B85EB8
// (a0 = self, a1 = 0x08C8E69C, a2 = frame + 0x11) and v0 = self. Otherwise 0x08A332D0 (a0 = record, a1 = 0x08C8E69C, a2 = frame + 0x11)
// gives s0; 0x08A331D4 (record) gives t0; the signed half at record + 0x14 and the byte at record + 0x1A go to the frame at +4 and +0
// for 0x08B3767C (a0 = frame + 0x12, a1 = 0x80, a2 = 0x08CACD28, a3 = s0, t0 = t0); then 0x08B85EB8 (self, frame + 0x12, frame + 0x10).
// v0 = self in both cases.
void func_08A33850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xC0u);
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 flag_slot = frame.at(0x11u);
    const u32 cursor = frame.at(0x12u);
    const u32 text = 0x08C8E69Cu;
    call_set(rt, ctx, 0x08B1B668u, {record + 0x14u});
    const u32 combined = ctx.gpr[2] | ctx.gpr[3];
    ctx.gpr[2] = combined;
    if (combined == 0u) {
        call_set(rt, ctx, 0x08B85EB8u, {self, text, flag_slot});
        ctx.gpr[2] = self;
        return;
    }
    call_set(rt, ctx, 0x08A332D0u, {record, text, flag_slot});
    const u32 s0v = ctx.gpr[2];
    call_set(rt, ctx, 0x08A331D4u, {record});
    const u32 t0v = ctx.gpr[2];
    put(rt, frame.at(0u), load8(record + 0x1Au));
    put(rt, frame.at(4u), signed_half(rt, record + 0x14u));
    call_set(rt, ctx, 0x08B3767Cu, {cursor, 0x80u, 0x08CACD28u, s0v, t0v, load8(record + 0x17u), load8(record + 0x18u), load8(record + 0x19u)});
    call_set(rt, ctx, 0x08B85EB8u, {self, cursor, frame.at(0x10u)});
    ctx.gpr[2] = self;
}
// 0x08A5B5C0: a0 = self, a1 = record, a2 = table, a3 = scale. The word at record + 0x38 (the owner, 0 gives 0x08A5BB7C with
// 0x08CAFB04) gets virtual +0x120 with a0 = owner; the result times a3 is the offset. The extra word at table + 0x1C, or when it is 0
// the word at table + 0x18's + 0xC (after 0x08A5BB7C with 0x08CAFB0C when that is 0), plus the offset is the a3 of 0x08A57B54
// (a0 = frame, a1 = record + 0x38, a2 = table + 0x18); then 0x08A76ABC (self, frame) and 0x08A5B9EC (frame). v0 = self.
void func_08A5B5C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[5] + 0x38u; G[19] = G[4]; G[4] = 0x08CAFB04u; G[18] = G[7]; G[16] = word(rt, G[5] + 0x38u); G[17] = G[6]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x120u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[18]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[2] = word(rt, G[17] + 0x1Cu); G[16] = ctx.lo; G[7] = G[2] + G[16]; if (G[2] == 0u) { G[18] = word(rt, G[17] + 0x18u); G[4] = 0x08CAFB0Cu; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[18] + 0xCu); G[7] = G[2] + G[16]; } G[6] = G[17] + 0x18u; G[5] = G[20]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A57B54u); G[4] = G[19]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08A74FB4: a0 = the object, a1 = its source. Calls on a local word (frame + 4): 0x08AAB5DC (a0 = local, a1 = source), 0x08AABA8C
// with (local, 0x08CB0CF8); 0x08A5D454 (source) gives r; 0x08AABA8C (r, r) gives r1; 0x08AABA8C (r1, 0x08CB0D0C); 0x08AAB540 (local)
// gives r3; 0x08B88F44 (object, r3). Then the local word s = word(frame + 4): when s - 0xC is not 0x08D74FD0, 0x08B60804 (a0 = s - 4,
// a1 = -1) and, when that is <= 0, 0x08B8542C (a0 = s - 0xC, a1 = frame). Exit: v0 = the object.
void func_08A74FB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = frame.at(4u); G[19] = G[4]; G[4] = G[17]; G[18] = G[5]; call_here(rt, ctx, 0x08AAB5DCu); G[5] = 0x08CB0CF8u; G[4] = G[17]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[18]; G[16] = G[2]; call_here(rt, ctx, 0x08A5D454u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08AABA8Cu); G[5] = 0x08CB0D0Cu; G[4] = G[2]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[17]; call_here(rt, ctx, 0x08AAB540u); G[5] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08B88F44u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A9DBE0: object constructor. 0x08A5B828 first (a0 unchanged); vtable 0x08CD48C0 at +0; the self-linked list heads at
// +0x10 / +0x1C / +0x18 and +0x24 / +0x28 / +0x2C / +0x30 cleared or linked as the original does (+0x20, +0x14, +0x10 = 0); 0x08A76AB4
// on +0x34, +0x38, +0x3C and +0x40 (a1 = 0x08CF6ED8); the table word 0x08D74FDC at +0x44 and +0x48, 0x08B28DCC on +0x4C (a1 left as
// the last call left it); 0x08A98A70 on +0x74 and +0x78; byte 0 at +0x7C.
void func_08A9DBE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x08A5B828u);
    put(rt, self, 0x08CD48C0u);
    const u32 head = self + 0xCu;
    put(rt, head + 0x10u, self + 0x10u);
    put(rt, head + 0x14u, 0u);
    put(rt, head + 0x4u, 0u);
    put(rt, head + 0x8u, 0u);
    put(rt, head + 0xCu, self + 0x10u);
    const u32 pair = self + 0x24u;
    const u32 tail = self + 0x2Cu;
    put(rt, pair + 4u, pair);
    put(rt, self + 0x24u, pair);
    put(rt, tail, tail);
    put(rt, tail + 4u, tail);
    call_set(rt, ctx, 0x08A76AB4u, {self + 0x34u, 0x08CF6ED8u});
    call_set(rt, ctx, 0x08A76AB4u, {self + 0x38u, 0x08CF6ED8u});
    call_set(rt, ctx, 0x08A76AB4u, {self + 0x3Cu, 0x08CF6ED8u});
    call_set(rt, ctx, 0x08A76AB4u, {self + 0x40u, 0x08CF6ED8u});
    const u32 table_ref = 0x08D74FD0u + 0xCu;
    put(rt, self + 0x48u, table_ref);
    put(rt, self + 0x44u, table_ref);
    ctx.gpr[2] = table_ref;
    ctx.gpr[4] = self + 0x4Cu;
    call_here(rt, ctx, 0x08B28DCCu);
    call_set(rt, ctx, 0x08A98A70u, {self + 0x74u});
    call_set(rt, ctx, 0x08A98A70u, {self + 0x78u});
    store8(self + 0x7Cu, 0u);
}
// 0x08AB7190: 0x08AB7054 (a0 = frame + 8, a1 = self) and 0x08AB7004 (a0 = frame + 4, a1 = self) fill two words; then 0x08A767EC
// (a0 = record, a1 = 0x08CB4280, a2 = the first word, a3 = the second word). Each of the two words is released like the 0x08AB7190
// pair of 0x08B60804 / 0x08B8542C (a0 = word - 0xC, the table at 0x08D74FD0 excluded; the frame's +1 and +0 are the a1 arguments).
void func_08AB7190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = frame.at(8u); G[18] = G[5]; G[5] = G[16]; call_here(rt, ctx, 0x08AB7054u); G[5] = G[16]; G[17] = word(rt, frame.at(8u)); G[4] = frame.at(4u); call_here(rt, ctx, 0x08AB7004u); G[7] = word(rt, frame.at(4u)); G[4] = G[18]; G[6] = G[17]; G[5] = 0x08CB4280u; call_here(rt, ctx, 0x08A767ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D70000u; G[17] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[17]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, frame.at(8u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AB9D48: a0 == 1 with a1 == 0xFFFF: 0x08C3C050 (a0 = 0x08CFFA10), 0x08B1C548 (0x08CFF9F0), 0x08C3C080 (0x08CFF9BC), then
// tail-jump 0x08C3C080 with a0 = 0x08CFF988. a0 == 0 with a1 == 0xFFFF: the words at 0x08CFF988 and 0x08CFF9BC get 0x08CD5FA8 and
// 0x08B1F878 runs on each address (a0 = 0x08CFF988, then 0x08CFF9BC), 0x08B1C7A8 (0x08CFF9F0); the word at 0x08CFFA10 gets 0x08CD5F98 and
// the tail-jump 0x08B1FD74 runs with a0 = 0x08CFFA10. Any other input returns v0 = 1 (a0 other than 0 and 1) or 0xFFFF.
void func_08AB9D48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08CFFA10u;
            if (ctx.gpr[5] == 0xFFFFu) {
                call_here(rt, ctx, 0x08C3C050u);
                ctx.gpr[4] = 0x08CFF9F0u;
                call_here(rt, ctx, 0x08B1C548u);
                ctx.gpr[4] = 0x08CFF9BCu;
                call_here(rt, ctx, 0x08C3C080u);
                ctx.gpr[4] = 0x08CFF988u;
                tail = 0x08C3C080u;
            }
        } else {
            ctx.gpr[2] = 0x08CD0000u;
            if (ctx.gpr[4] == 0u) {
                const u32 value = 0x08CD5FA8u;
                ctx.gpr[3] = 0x08D00000u;
                ctx.gpr[2] = 0xFFFFu;
                ctx.gpr[4] = 0x08CFF988u;
                if (ctx.gpr[5] == 0xFFFFu) {
                    put(rt, 0x08CFF988u, value);
                    call_here(rt, ctx, 0x08B1F878u);
                    ctx.gpr[2] = 0x08D00000u;
                    ctx.gpr[4] = 0x08CFF9BCu;
                    put(rt, 0x08CFF9BCu, value);
                    call_here(rt, ctx, 0x08B1F878u);
                    ctx.gpr[4] = 0x08CFF9F0u;
                    call_here(rt, ctx, 0x08B1C7A8u);
                    ctx.gpr[2] = 0x08CD5F98u;
                    ctx.gpr[3] = 0x08D00000u;
                    put(rt, 0x08CFFA10u, ctx.gpr[2]);
                    ctx.gpr[4] = 0x08CFFA10u;
                    tail = 0x08B1FD74u;
                }
            }
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
// 0x08ACBD20: 0x08B31990 on the table object 0x08D69170 (a1 = the argument); when that is 0, 0x08B327AC (table, 2) too, and a zero
// result returns 0. Otherwise 0x08ACB910 (a0 = self, a1 = frame + 0xC): a zero result returns it; else v0 = 5 and the frame's words are
// set (+0x3C = 5, +0 / +4 / +8 = 0, +8 = the third argument), 0x08B7C830 (a0 = frame, a1 = the argument, a2 = 8) runs when the argument is
// not 0, and 0x08ACBC78 (a0 = self, a1 = frame + 0xC) returns the result.
void func_08ACBD20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x70u); G[16] = 0x08D70000u; G[17] = G[4]; G[4] = 0x08D69170u; G[20] = frame.at(0xCu); G[19] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x08B31990u); G[4] = 0x08D69170u; G[5] = 2u; do { if (G[2] == 0u) { call_here(rt, ctx, 0x08B327ACu); const bool z = G[2] == 0u; G[2] = 0u; if (z) break; } G[4] = G[17]; G[5] = G[20]; call_here(rt, ctx, 0x08ACB910u); { const bool z = G[2] == 0u; G[2] = 0u; if (z) break; } G[2] = 5u; G[5] = G[18]; G[4] = frame.at(0u); G[6] = 8u; put(rt, frame.at(0x3Cu), G[2]); put(rt, frame.at(8u), 0u); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); if (G[18] != 0u) call_here(rt, ctx, 0x08B7C830u); G[4] = G[17]; G[5] = G[20]; put(rt, frame.at(8u), G[19]); put(rt, frame.at(0x40u), frame.at(0u)); call_here(rt, ctx, 0x08ACBC78u); } while (false); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08AD11E4: copies the 3-float vector at a0 to the frame, normalises it through 0x08B4AA68 (a0 = a1 = frame) and 0x08B4A720 (a0 = frame):
// f20 = sqrt of that length; 0x08B4A9A0 gives the dot of the frame with the vector at a1 and then the one with a3 (f21 = the first).
// f20 = 343.3 * f20 - f21' (f21 = the smaller of 343.3 * f20 and f21); the result is (f1 - f21) / f20 when f20 >= 0, else 0x7F7FFFFF.
void func_08AD11E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float saved20 = ctx.fpr[20];
    const float saved21 = ctx.fpr[21];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 vector = ctx.gpr[4];
        const u32 second = ctx.gpr[5];
        const u32 third = ctx.gpr[7];
        const u32 buffer = frame.at(0u);
        ctx.fpr[1] = float_at(rt, vector + 4u);
        ctx.fpr[2] = float_at(rt, vector + 8u);
        ctx.fpr[0] = float_at(rt, vector);
        put_float(rt, buffer + 4u, ctx.fpr[1]);
        put_float(rt, buffer + 8u, ctx.fpr[2]);
        put_float(rt, buffer, ctx.fpr[0]);
        ctx.gpr[4] = buffer;
        ctx.gpr[5] = buffer;
        call_here(rt, ctx, 0x08B4AA68u);
        ctx.gpr[4] = buffer;
        call_here(rt, ctx, 0x08B4A720u);
        float f20 = std::sqrt(ctx.fpr[0]);
        ctx.gpr[4] = buffer;
        ctx.gpr[5] = second;
        call_here(rt, ctx, 0x08B4A9A0u);
        float f21 = ctx.fpr[0];
        ctx.gpr[4] = buffer;
        ctx.gpr[5] = third;
        call_here(rt, ctx, 0x08B4A9A0u);

        const float f1 = psp_mul(f20, std::bit_cast<float>(0x43ABA666u));
        f20 = f1 - ctx.fpr[0];
        if (f1 < f21) f21 = f1;
        const float numerator = f1 - f21;
        float out = std::bit_cast<float>(0x7F7FFFFFu);
        if (0.0f <= f20) out = numerator / f20;
        ctx.fpr[0] = out;
    }
    ctx.fpr[20] = saved20;
    ctx.fpr[21] = saved21;
}
// 0x08AD2204: walks a chain of nodes kept in the table at a0 + 0x2A4 (node = table + 0xC + index * 124, the index in the 16-bit
// slot +6 of the table). A node whose float +0x4C is not zero has its byte +0x5B set to 1 and then dropped by one; when that byte
// was already zero the two bytes +0x1E / +0x1F of the object at +0x1C are cleared and 0x08C3DD14 asks for the next node (a null
// answer ends the walk). Otherwise the next node comes from the current node's 16-bit index at +0xE; a negative index ends it.
void func_08AD2204(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4] + 0x2A4u; G[3] = sext(load16(G[16] + 6u), 16); G[2] = G[3] << 7; if (static_cast<std::int32_t>(G[3]) >= 0) { G[3] <<= 2; G[2] -= G[3]; G[2] = G[16] + G[2]; G[3] = G[2] + 0xCu; ctx.fpr[20] = 0.0f; if (G[3] != 0u) { G[17] = 1u; ctx.fpr[0] = float_at(rt, G[3] + 0x4Cu); for (;;) { G[5] = G[3]; const bool eq = ctx.fpr[0] == ctx.fpr[20]; G[4] = G[16]; if (!eq) store8(G[3] + 0x5Bu, G[17]); G[2] = load8(G[3] + 0x5Bu); G[6] = G[2] - 1u; if (G[2] != 0u) { store8(G[3] + 0x5Bu, G[6]); } else { G[2] = word(rt, G[3] + 0x1Cu); if (G[2] != 0u) { store8(G[2] + 0x1Eu, 0u); store8(G[2] + 0x1Fu, 0u); } call_here(rt, ctx, 0x08C3DD14u); G[3] = G[2]; if (G[2] == 0u) break; } G[2] = sext(load16(G[3] + 0xEu), 16); G[3] = G[2] << 7; G[4] = G[2] << 2; G[3] -= G[4]; G[3] = G[16] + G[3]; G[3] += 0xCu; if (static_cast<std::int32_t>(G[2]) < 0 || G[3] == 0u) break; ctx.fpr[0] = float_at(rt, G[3] + 0x4Cu); } } } } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; }
// 0x08B24B4C: drops at most a2 elements (never more than the count at a0 + 0xC) of `element` bytes (a0 + 0x14) from the buffer a1,
// whose contents start at *a0 + 8 + the running byte offset kept at a0 + 0x10 (a 64-bit product in lo / hi: `mtlo` then `madd`
// index * element). The first run stops at the element boundary at a0 + 0x18, the remainder then goes to the end of the request;
// both copies are 0x08B79A88. +8 takes the new position, +0xC the remaining count, and the dropped count comes back in v0.
void func_08B24B4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    const u32 saved_s4 = ctx.gpr[20];
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    u32 dropped = word(rt, self + 0xCu);
    if (ctx.gpr[6] < dropped) dropped = ctx.gpr[6];
    ctx.gpr[18] = self;
    if (dropped != 0u) {
        u32 destination = ctx.gpr[5];
        const u32 offset = word(rt, self + 0x10u);
        const u32 index = word(rt, self + 8u);
        ctx.gpr[16] = word(rt, self + 0x14u);  // s0: the element stride
        const u32 limit = word(rt, self + 0x18u);
        ctx.lo = offset;
        const s64 product = static_cast<s64>(static_cast<s32>(index)) * static_cast<s32>(ctx.gpr[16]);
        const u64 accumulated = ((static_cast<u64>(ctx.hi) << 32) | ctx.lo) + static_cast<u64>(product);
        ctx.lo = static_cast<u32>(accumulated);
        ctx.hi = static_cast<u32>(accumulated >> 32);
        u32 end = dropped + index;
        const bool overflows = limit < end;
        ctx.gpr[8] = limit - index;
        ctx.gpr[4] = destination;
        ctx.gpr[5] = ctx.lo;
        ctx.gpr[6] = dropped;
        if (overflows) {
            const s64 first = static_cast<s64>(static_cast<s32>(ctx.gpr[8])) * static_cast<s32>(ctx.gpr[16]);
            ctx.lo = static_cast<u32>(static_cast<u64>(first));
            ctx.hi = static_cast<u32>(static_cast<u64>(first) >> 32);
            end -= limit;
            ctx.gpr[16] = ctx.lo;
            ctx.gpr[6] = ctx.gpr[16];
            call_here(rt, ctx, 0x08B79A88u);
            destination += ctx.gpr[16];
            ctx.gpr[5] = word(rt, self + 0x10u);
            ctx.gpr[16] = word(rt, self + 0x14u);
            ctx.gpr[6] = end;
        }
        const s64 rest = static_cast<s64>(static_cast<s32>(ctx.gpr[6])) * static_cast<s32>(ctx.gpr[16]);
        ctx.gpr[4] = destination;
        ctx.gpr[6] = static_cast<u32>(static_cast<u64>(rest));
        call_here(rt, ctx, 0x08B79A88u);
        put(rt, self + 8u, end);
        put(rt, self + 0xCu, word(rt, self + 0xCu) - dropped);
    }
    ctx.gpr[2] = dropped;
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[19] = saved_s3;
    ctx.gpr[20] = saved_s4;
}
// 0x08B62934: a two-way table dispatch (a0 = the object, a1 = an index, a2 / a3 = two keys, t0-t3 the table entry's words).
// When a0's id (+4) is a3's id (+4) the entry is filled: t0 at +0, a2 at +4 and a code at +0xC — 6, or 1 when t2 ^ (t0 + a1) is
// not zero; for a negative a1 the code is written only when a1 is -2 (a1 == -1 writes none). When instead t0 == t2 and the id
// matches *(t1 + 4), a2 goes to +8. Otherwise the object's own virtual +0x1C runs, and its answer is v0; every other path is 0.
void func_08B62934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[15] = G[11]; G[12] = G[8]; G[24] = word(rt, G[4] + 4u); G[2] = word(rt, G[7] + 4u); G[14] = G[6]; G[3] = G[10]; G[13] = G[9]; if (G[24] == G[2]) { G[2] = G[8] + G[5]; G[3] = 1u; G[2] = G[10] ^ G[2]; G[4] = 6u; if (G[2] != 0u) G[4] = G[3]; put(rt, G[15] + 4u, G[6]); G[3] = 0u; put(rt, G[15], G[8]); if (static_cast<std::int32_t>(G[5]) >= 0) { put(rt, G[11] + 0xCu, G[4]); } else { G[2] = 0xFFFFFFFEu; if (G[5] == G[2]) { G[2] = 1u; put(rt, G[11] + 0xCu, G[2]); } } G[2] = G[3]; } else { bool direct = false; if (G[12] == G[3]) { G[2] = word(rt, G[13] + 4u); G[3] = 0u; if (G[24] == G[2]) { put(rt, G[15] + 8u, G[14]); G[2] = G[3]; direct = true; } } if (!direct) { G[4] = word(rt, G[4] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1Cu); call_here(rt, ctx, G[2]); G[3] = G[2]; } } } }
// 0x08B953B4: appends the text whose length sits at *a1 - 0xC (a1 = a pointer to the string) to the buffer a0: length at
// *a0 - 0xC, capacity at *a0 - 8, and a count at *a0 - 4 that, above zero, means the string must not be written in place.
// When it does not fit, or that count is positive, 0x08B951FC grows the buffer (a0 = the buffer, a1 = the new length); then one
// byte is copied directly, longer texts go through 0x08B79A88, the header takes the new length and its last byte the terminator
// from 0x08CBF760. v0 = a0.
void func_08B953B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    ctx.gpr[18] = self;
    ctx.gpr[19] = holder;
    u32 text = word(rt, holder);
    const u32 length = word(rt, text - 0xCu);
    ctx.gpr[16] = length;
    if (length != 0u) {
        u32 storage = word(rt, self);
        const u32 used = word(rt, storage - 0xCu);
        const u32 needed = length + used;
        ctx.gpr[17] = needed;
        ctx.gpr[5] = needed;
        bool grow = word(rt, storage - 8u) < needed;
        u32 base = 0u;
        if (!grow) {
            base = word(rt, storage - 4u);
            grow = static_cast<s32>(base) > 0;
            if (!grow) base = word(rt, storage - 0xCu);
        }
        if (grow) {
            call_here(rt, ctx, 0x08B951FCu);
            text = word(rt, holder);
            storage = word(rt, self);
            base = word(rt, storage - 0xCu);
        }
        const u32 target = storage + base;
        ctx.gpr[4] = target;
        ctx.gpr[5] = text;
        ctx.gpr[6] = length;
        if (length == 1u) {
            store8(target, load8(text));
        } else {
            call_here(rt, ctx, 0x08B79A88u);
        }
        const u32 placed = word(rt, self);
        ctx.gpr[4] = placed + needed;
        put(rt, placed - 4u, 0u);
        put(rt, placed - 0xCu, needed);
        store8(placed + needed, load8(0x08CBF760u));
    }
    ctx.gpr[2] = self;
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[19] = saved_s3;
}
// 0x08BA6544: when the object's +8 member answers 0x08884D6C with a non-zero v0, the two members at self + 8 and self + 0xC are
// rebuilt (0x08B569A0 then 0x08B566BC, the latter with a0 = *(self + 8)), the count at *(self + 8) + 0x9A is checked (above zero it
// goes to 0x08B543B4 and a zero there ends the work) and then 0x08884B1C with a1, its answer stored at self + 0x18, 0x08884BD8 with
// *(self + 0xC) and the reference at *(self + 8) + 0x14, and 0x08AFA170 with the three words at self + 0x18, +0x1C, +0x20 and that
// same reference. Both paths leave through the tail call 0x08B56940 (v0 = 0 when the first member answered 0).
void func_08BA6544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[17] = ctx.gpr[4];
        ctx.gpr[19] = ctx.gpr[5];
        ctx.gpr[16] = ctx.gpr[4] + 8u;
        ctx.gpr[4] = word(rt, ctx.gpr[4] + 8u);
        ctx.gpr[5] = word(rt, ctx.gpr[16] + 0x14u);
        call_here(rt, ctx, 0x08884D6Cu);
        if (ctx.gpr[2] != 0u) {
            const u32 self = ctx.gpr[17];
            const u32 entry = self + 0xCu;
            ctx.gpr[18] = entry;
            call_here(rt, ctx, 0x08B569A0u);
            ctx.gpr[4] = word(rt, self + 8u);
            call_here(rt, ctx, 0x08B566BCu);
            const u32 table = word(rt, self + 8u);
            const s32 count = static_cast<s32>(sext(load16(table + 0x9Au), 16));
            ctx.gpr[2] = static_cast<u32>(count);
            ctx.gpr[4] = static_cast<u32>(count);
            ctx.gpr[5] = table + 0x9Cu;
            bool proceed = true;
            if (count > 0) {
                call_here(rt, ctx, 0x08B543B4u);
                proceed = ctx.gpr[2] != 0u;
            }
            if (proceed) {
                ctx.gpr[4] = ctx.gpr[19];
                call_here(rt, ctx, 0x08884B1Cu);
                put(rt, entry + 0xCu, ctx.gpr[2]);
                const u32 reference = word(rt, self + 0x1Cu);
                ctx.gpr[4] = word(rt, entry);
                ctx.gpr[5] = reference;
                call_here(rt, ctx, 0x08884BD8u);
                ctx.gpr[4] = word(rt, entry + 4u);
                ctx.gpr[5] = reference;
                ctx.gpr[6] = word(rt, entry + 8u);
                ctx.gpr[7] = word(rt, entry + 0xCu);
                call_here(rt, ctx, 0x08AFA170u);
            }
            tail = 0x08B56940u;
        }
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[19] = saved_s3;
    if (tail != 0u) jump(ctx, tail);
}
// 0x08BAB554: the destructor. The vtable 0x08CC1A10 goes to self, then the three 0x50-byte members ending at self + 0x100 are
// released from the top down: each one's words +0x40 / +0x44 go to 0x08BAA4E0 with a1 = the stack slot, and a non-zero word +0x40 is
// released with 0x08B35254. The word at self + 0xC is then released through its virtual and both it and self + 0x10 are cleared, the
// vtable becomes 0x08CBF368 and 0x08B64654 runs (a1 = self).
void func_08BAB554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CC1A10u; GuestFrame frame(ctx, 0x20u); G[3] = G[4] + 0x10u; G[18] = G[4]; put(rt, G[4], G[2]); G[16] = G[18] + 8u; if (G[3] != 0u) { G[16] = G[4] + 0x100u; G[17] = 3u; if (G[3] == G[16]) { G[16] = G[18] + 8u; } else { for (;;) { G[16] -= 0x50u; G[4] = word(rt, G[16] + 0x40u); G[5] = word(rt, G[16] + 0x44u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BAA4E0u); G[2] = word(rt, G[16] + 0x40u); G[4] = G[2]; G[17] -= 1u; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); if (G[17] == 0u) { G[16] = G[18] + 8u; break; } } } } G[4] = word(rt, G[16] + 4u); G[2] = 0x08CC0000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[18] + 8u); call_here(rt, ctx, G[2]); put(rt, G[16] + 4u, 0u); put(rt, G[18] + 8u, 0u); } G[2] = 0x08CBF368u; put(rt, G[18], G[2]); G[4] = G[18]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08BAC46C: moves the 0x1D copied bytes of every 0x20-byte slot from a2 up to *(a0 + 4) down to a1 (seven words and one byte per
// slot), then hands the slot a1 reached to 0x08BAC45C (a1 = *(a0 + 4), a2 = the stack slot), drops *(a0 + 4) by the whole slots the
// move covered (rounded down to 0x20) and answers a1.
void func_08BAC46C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[13] = G[4] + 4u; G[18] = G[6]; G[10] = G[5]; G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[2] -= G[6]; G[12] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 5); if (static_cast<std::int32_t>(G[12]) > 0) { G[9] = G[6]; G[11] = 0u; do { G[2] = word(rt, G[9]); G[3] = word(rt, G[9] + 4u); G[4] = word(rt, G[9] + 8u); G[5] = word(rt, G[9] + 0xCu); G[6] = word(rt, G[9] + 0x10u); G[7] = word(rt, G[9] + 0x14u); G[8] = word(rt, G[9] + 0x18u); put(rt, G[10], G[2]); G[11] += 1u; put(rt, G[10] + 4u, G[3]); put(rt, G[10] + 8u, G[4]); put(rt, G[10] + 0xCu, G[5]); put(rt, G[10] + 0x10u, G[6]); put(rt, G[10] + 0x14u, G[7]); put(rt, G[10] + 0x18u, G[8]); G[2] = load8(G[9] + 0x1Cu); G[9] += 0x20u; store8(G[10] + 0x1Cu, G[2]); G[10] += 0x20u; } while (G[12] != G[11]); } G[5] = word(rt, G[13]); G[6] = frame.at(0u); G[4] = G[10]; call_here(rt, ctx, 0x08BAC45Cu); G[3] = word(rt, G[16] + 4u); G[2] = G[18] - G[17]; G[2] &= ~0x1Fu; G[3] -= G[2]; put(rt, G[16] + 4u, G[3]); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08BBA6AC: the same move as 0x08BAC46C for whole 0x20-byte slots (eight words, nothing else): the slots from a2 up to
// *(a0 + 4) go down to a1, the slot a1 reached goes to 0x08BBA69C (a1 = *(a0 + 4), a2 = the stack slot), *(a0 + 4) drops by the
// whole slots the move covered and the answer is a1.
void func_08BBA6AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[14] = G[4] + 4u; G[18] = G[6]; G[11] = G[5]; G[17] = G[4]; G[2] = word(rt, G[4] + 4u); G[2] -= G[6]; G[13] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 5); G[16] = G[5]; if (static_cast<std::int32_t>(G[13]) > 0) { G[10] = G[6]; G[12] = 0u; do { G[2] = word(rt, G[10] + 0u); G[3] = word(rt, G[10] + 0x4u); G[4] = word(rt, G[10] + 0x8u); G[5] = word(rt, G[10] + 0xCu); G[6] = word(rt, G[10] + 0x10u); G[7] = word(rt, G[10] + 0x14u); G[8] = word(rt, G[10] + 0x18u); G[9] = word(rt, G[10] + 0x1Cu); G[12] += 1u; G[10] += 0x20u; put(rt, G[11] + 0u, G[2]); put(rt, G[11] + 0x4u, G[3]); put(rt, G[11] + 0x8u, G[4]); put(rt, G[11] + 0xCu, G[5]); put(rt, G[11] + 0x10u, G[6]); put(rt, G[11] + 0x14u, G[7]); put(rt, G[11] + 0x18u, G[8]); put(rt, G[11] + 0x1Cu, G[9]); G[11] += 0x20u; } while (G[13] != G[12]); } G[5] = word(rt, G[14]); G[6] = frame.at(0u); G[4] = G[11]; call_here(rt, ctx, 0x08BBA69Cu); G[3] = word(rt, G[17] + 4u); G[2] = G[18] - G[16]; G[2] &= ~0x1Fu; G[3] -= G[2]; put(rt, G[17] + 4u, G[3]); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08BD4654: when bit 0 of the 16-bit word at self + 0x26 is set, the list at self + 0xC is told to start (0x08909B00), the signed
// byte at self + 0x25 goes to a2 + 0x7334, and — if 0x089099A0 accepts it — the two handles from 0x08909A28 / 0x08909A38 are handed to
// 0x08BD3088 together with the struct at sp (a2 = *(self + 4), bit 17 of *(self + 0x24)) into sp + 0x20; the two words and the byte of
// that answer are copied down to sp + 0xC, +0x10, +0x14.
void func_08BD4654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 list = self + 0xCu;
    const u32 out = ctx.gpr[6];
    ctx.gpr[2] = load16(self + 0x26u) & 1u;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = list;
        call_here(rt, ctx, 0x08909B00u);
        ctx.gpr[2] = sext(load8(self + 0x25u), 8);
        ctx.gpr[4] = list;
        put(rt, out + 0x7334u, ctx.gpr[2]);
        const u32 flags = word(rt, self + 0x24u);
        const u32 owner = word(rt, self + 4u);
        const u32 flag = (flags >> 17) & 1u;
        ctx.gpr[3] = flags;
        ctx.gpr[4] = list;
        call_here(rt, ctx, 0x089099A0u);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = list;
            call_here(rt, ctx, 0x08909A28u);
            const u32 first = ctx.gpr[2];
            ctx.gpr[4] = list;
            call_here(rt, ctx, 0x08909A38u);
            const u32 second = ctx.gpr[2];
            ctx.gpr[4] = frame.at(0x20u);
            ctx.gpr[5] = first;
            ctx.gpr[6] = second;
            ctx.gpr[7] = frame.at(0u);
            put(rt, frame.at(0u), out);
            put(rt, frame.at(4u), owner);
            store8(frame.at(8u), flag);
            call_here(rt, ctx, 0x08BD3088u);
            ctx.gpr[2] = word(rt, frame.at(0x20u));
            ctx.gpr[3] = word(rt, frame.at(0x24u));
            put(rt, frame.at(0xCu), ctx.gpr[2]);
            ctx.gpr[2] = load8(frame.at(0x28u));
            put(rt, frame.at(0x10u), ctx.gpr[3]);
            store8(frame.at(0x14u), ctx.gpr[2]);
        }
    }
}
// 0x08BDB598: inserts the pair (t0 = key low, t1 = key high) into the sorted array of 8-byte pairs at a0, whose count is a1;
// a2 is the index the search starts from (at or past a1 the pair simply goes to the end). The midpoint (a1 - 1) / 2 halves each
// step: while the search stays inside, the pair at the midpoint (t2 / t3) is moved down to the position being filled and the search
// continues below the midpoint. The pair itself lands at the index the search stopped at; v0 is its address.
void func_08BDB598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[5] - 1u; G[3] = G[2] >> 31; G[7] = G[5]; G[3] += G[2]; G[5] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; G[13] = G[4]; G[12] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); if (G[5] != 0u) goto L34; G[2] = G[7] << 3; goto L24; L10: G[12] = G[3]; L11: G[4] = G[12] - 1u; L12: G[3] = G[4] >> 31; G[3] += G[4]; G[2] = G[7] << 3; G[2] += G[13]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); put(rt, G[2], G[10]); G[4] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[12]) ? 1u : 0u; put(rt, G[2] + 4u, G[11]); G[2] = G[3] << 3; G[2] += G[13]; if (G[4] == 0u) goto L33; G[11] = word(rt, G[2] + 4u); G[10] = word(rt, G[2]); G[7] = G[12]; G[2] = static_cast<std::int32_t>(G[11]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u; G[4] = G[10] < G[8] ? 1u : 0u; if (G[2] != 0u) goto L10; if (G[11] != G[9]) { G[2] = G[7] << 3; goto L24; } if (G[4] != 0u) { G[12] = G[3]; goto L11; } L33: G[7] = G[12]; G[2] = G[7] << 3; L24: G[2] += G[13]; put(rt, G[2], G[8]); put(rt, G[2] + 4u, G[9]); return; L34: G[2] = G[12] << 3; G[2] += G[4]; G[11] = word(rt, G[2] + 4u); G[3] = static_cast<std::int32_t>(G[11]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u; G[10] = word(rt, G[2]); if (G[3] != 0u) goto L11; G[2] = G[7] << 3; if (G[11] != G[9]) goto L24; G[2] = G[10] < G[8] ? 1u : 0u; G[4] = G[12] - 1u; if (G[2] != 0u) goto L12; G[2] = G[7] << 3; goto L24; }
// 0x08BDB8A0: a heap-style repair of the pairs from a0 up to a1 (exclusive, step 8). Each pair (low = word at the slot, high = at
// +4) is compared with the first pair's high (signed): when it is smaller — or equal with a smaller low (unsigned) — the span from
// a0 to the slot (rounded down to 8) is raised one slot with 0x08B79BAC and the pair is written back at a0; otherwise 0x08BDB52C
// takes the slot (a1 = a0, a2 = the pair's low or the span, a3 = its high). The loop stops once a1 is reached.
void func_08BDB8A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    const u32 saved_s4 = ctx.gpr[20];
    const u32 saved_s5 = ctx.gpr[21];
    GuestFrame frame(ctx, 0x20u);
    const u32 first = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    ctx.gpr[20] = first;
    ctx.gpr[21] = last;
    if (first != last) {
        u32 current = first + 8u;
        ctx.gpr[18] = current;
        if (last != current) {
            u32 high = word(rt, current + 4u);
            ctx.gpr[17] = high;
            for (;;) {
                const u32 anchor = word(rt, first + 4u);
                const u32 low = word(rt, current);
                const u32 span = (current - first) & ~7u;
                const u32 forward = current + 8u;
                ctx.gpr[19] = forward;
                ctx.gpr[16] = low;
                u32 argument = span;
                bool move = static_cast<s32>(high) < static_cast<s32>(anchor);
                if (!move) {
                    if (anchor != high) {
                        argument = low;
                    } else if (low < word(rt, first)) {
                        move = true;
                    } else {
                        argument = low;
                    }
                }
                if (move) {
                    current = forward;
                    ctx.gpr[18] = current;
                    ctx.gpr[4] = forward - span;
                    ctx.gpr[5] = first;
                    ctx.gpr[6] = span;
                    call_here(rt, ctx, 0x08B79BACu);
                    put(rt, first, low);
                    put(rt, first + 4u, high);
                } else {
                    ctx.gpr[4] = current;
                    ctx.gpr[5] = first;
                    ctx.gpr[6] = argument;
                    ctx.gpr[7] = high;
                    call_here(rt, ctx, 0x08BDB52Cu);
                    current += 8u;
                }
                if (last == current) break;
                high = word(rt, current + 4u);
                ctx.gpr[17] = high;
            }
        }
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[19] = saved_s3;
    ctx.gpr[20] = saved_s4;
    ctx.gpr[21] = saved_s5;
}
// 0x08BE6A8C: hands entry a1 of the vector at a0 + 0xA8 (0x24-byte entries: base at +0xA8, end at +0xAC) to one of two helpers. The
// stack struct it starts with (089D76A8) begins with 0x08CCDE00; the word at sp + 0 is filled with it again and four zero words at
// sp + 0x20. The entry count is the byte span / 16 times 0xAAAAAAAB (kept as the product's low word); past the end, a1 goes to
// 0x08BE5A78 (a0 = the vector, a1 = base + a1 * 48, a2 = the end, a3 = the stack struct), otherwise 0x08BE6708 (a2 = a1 - count,
// a1 = the end); 089D6684 then releases the struct.
void func_08BE6A8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 entry = ctx.gpr[5];
    const u32 vector = self + 0xA8u;
    ctx.gpr[16] = self;
    ctx.gpr[18] = vector;
    ctx.gpr[17] = entry;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x089D76A8u);
    const u32 base = word(rt, self + 0xA8u);
    const u32 end = word(rt, vector + 4u);
    const u32 spread = entry * 0x30u;
    const s64 product = static_cast<s64>(static_cast<s32>(end - base) >> 4) * static_cast<s32>(0xAAAAAAABu);
    const u32 count = static_cast<u32>(static_cast<u64>(product));
    ctx.gpr[9] = count;
    const bool outside = entry < count;
    put(rt, frame.at(0u), 0x08CCDE00u);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);
    put(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    ctx.gpr[4] = vector;
    ctx.gpr[6] = end;
    ctx.gpr[7] = frame.at(0u);
    if (outside) {
        ctx.gpr[5] = base + spread;
        call_here(rt, ctx, 0x08BE5A78u);
    } else {
        ctx.gpr[6] = entry - count;
        ctx.gpr[5] = end;
        call_here(rt, ctx, 0x08BE6708u);
    }
    put(rt, frame.at(0u), 0x08CCDE00u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x089D6684u);
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
}
// 0x08BF0CD0: moves every 0x24-byte element (nine floats, the last one at +0x20) from a2 up to *(a0 + 4) down to a1, one element
// at a time (eight floats in pairs then the ninth). The element count is the byte span / 4 times 0x38E38E39 (the product's low
// word). The slot a1 reached goes to 0x08BF0C8C (a1 = *(a0 + 4), a2 = the stack slot), then *(a0 + 4) drops by the whole elements
// the move covered (rounded down to 4); v0 = a1.
void func_08BF0CD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 begin = ctx.gpr[5];
    const u32 end = ctx.gpr[6];
    ctx.gpr[17] = self;
    ctx.gpr[18] = end;
    ctx.gpr[16] = begin;
    const s64 product = static_cast<s64>(static_cast<s32>(word(rt, self + 4u) - end) >> 2) * static_cast<s32>(0x38E38E39u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<u64>(product)));
    u32 destination = begin;
    if (count > 0) {
        u32 source = end;
        for (s32 copied = 0; copied != count; ++copied) {
            for (unsigned pair = 0; pair < 4u; ++pair, source += 8u, destination += 8u) {
                ctx.fpr[0] = float_at(rt, source);
                put_float(rt, destination, ctx.fpr[0]);
                ctx.fpr[1] = float_at(rt, source + 4u);
                put_float(rt, destination + 4u, ctx.fpr[1]);
            }
            ctx.fpr[0] = float_at(rt, source + 0x20u);
            source += 0x24u;
            put_float(rt, destination + 0x20u, ctx.fpr[0]);
            destination += 0x24u;
        }
    }
    ctx.gpr[4] = destination;
    ctx.gpr[5] = word(rt, self + 4u);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08BF0C8Cu);
    put(rt, self + 4u, word(rt, self + 4u) - ((end - begin) & ~3u));
    ctx.gpr[2] = begin;
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
}
// 0x08BF4814: drops the first 0x28-byte element of the range a1 .. *(a0 + 4) by moving every element after it down one slot.
// The element count is the byte span / 8 times 0xCCCCCCCD (the product's low word). *(a0 + 4) then steps back by one element and
// the element that ends up at the front is released through its own virtual (a0 = that element, a1 = the slot a1 reached);
// v0 = a1.
void func_08BF4814(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[8] = G[4]; G[6] = word(rt, G[4] + 4u); G[4] = G[5] + 0x28u; G[16] = G[5]; if (G[4] != G[6]) { G[3] = G[6] - G[4]; G[2] = 0xCCCC0000u; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 3); G[2] |= 0xCCCDu; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[7] = ctx.lo; G[5] = G[4]; if (static_cast<std::int32_t>(G[7]) > 0) { G[6] = 0u; G[4] = G[16]; do { ctx.fpr[0] = float_at(rt, G[5] + 0xCu); ctx.fpr[1] = float_at(rt, G[5] + 0x10u); G[2] = word(rt, G[5] + 4u); G[3] = word(rt, G[5] + 8u); ctx.fpr[2] = float_at(rt, G[5] + 0x14u); ctx.fpr[3] = float_at(rt, G[5] + 0x18u); ctx.fpr[4] = float_at(rt, G[5] + 0x1Cu); put(rt, G[4] + 4u, G[2]); G[6] += 1u; put(rt, G[4] + 8u, G[3]); put_float(rt, G[4] + 0xCu, ctx.fpr[0]); put_float(rt, G[4] + 0x10u, ctx.fpr[1]); put_float(rt, G[4] + 0x14u, ctx.fpr[2]); put_float(rt, G[4] + 0x18u, ctx.fpr[3]); put_float(rt, G[4] + 0x1Cu, ctx.fpr[4]); ctx.fpr[0] = float_at(rt, G[5] + 0x20u); ctx.fpr[1] = float_at(rt, G[5] + 0x24u); G[5] += 0x28u; put_float(rt, G[4] + 0x20u, ctx.fpr[0]); put_float(rt, G[4] + 0x24u, ctx.fpr[1]); G[4] += 0x28u; } while (G[7] != G[6]); } } G[6] = word(rt, G[8] + 4u); G[4] = G[6] - 0x28u; put(rt, G[8] + 4u, G[4]); G[2] = word(rt, G[6] - 0x28u); G[3] = word(rt, G[2]); call_here(rt, ctx, G[3]); G[2] = G[16]; } G[16] = s0; }
// 0x08BF9FAC: folds the range a0 .. a1 (8-byte steps) with 0x08BF9ECC in steps of 2 * a3 elements: while the range still holds
// that many, the block starting a3 * 8 into it is passed as a1 / a2 (a3 = the block two steps on, t0 = a2 carried over, t1 = the same
// slot) and the range then starts at that block. The leftover count is min(a3, range left) — the slot at sp + 0x10 holds a3 and is
// lowered to that count for the last fold, which takes the whole range (a0 .. a1, a1 = a2 = a0 + count * 8, a3 = a1), with the
// carried a2 in t0.
void func_08BF9FAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    GuestFrame frame(ctx, 0x40u);
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 carry = ctx.gpr[6];
    const u32 block = ctx.gpr[7];
    const u32 twice = block << 1;
    u32 position = begin;
    ctx.gpr[16] = begin;
    ctx.gpr[17] = end;
    ctx.gpr[18] = twice;
    put(rt, frame.at(0x10u), block);
    s32 count = static_cast<s32>(end - begin) >> 3;
    if (count >= static_cast<s32>(twice)) {
        ctx.gpr[19] = block << 4;
        do {
            const u32 step = word(rt, frame.at(0x10u));
            const u32 middle = position + (step << 3);
            ctx.gpr[4] = position;  // this run's start
            position += ctx.gpr[19];
            ctx.gpr[5] = middle;
            ctx.gpr[6] = middle;
            ctx.gpr[7] = position;
            ctx.gpr[8] = carry;
            ctx.gpr[9] = position;
            call_here(rt, ctx, 0x08BF9ECCu);
            carry = ctx.gpr[2];
            count = static_cast<s32>(end - position) >> 3;
        } while (count >= static_cast<s32>(twice));
    }
    const s32 held = static_cast<s32>(word(rt, frame.at(0x10u)));
    put(rt, frame.at(0u), static_cast<u32>(count));
    const u32 chosen = held < count ? static_cast<u32>(held) : static_cast<u32>(count);
    const u32 forward = position + (chosen << 3);
    ctx.gpr[4] = position;
    ctx.gpr[5] = forward;
    ctx.gpr[6] = forward;
    ctx.gpr[7] = end;
    ctx.gpr[8] = carry;
    ctx.gpr[9] = position;
    put(rt, frame.at(0x10u), chosen);
    call_here(rt, ctx, 0x08BF9ECCu);
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[19] = saved_s3;
}
// 0x08C0F718: applies the two bound members of self in turn. The first (+0x14, adjusted by *(a2) + (*(self + 0x18) >> 1)) answers,
// the second (+0x1C, adjusted by that answer + (*(self + 0x20) >> 1)) answers, and both run with a1 / a2 / a3 set from those values.
// The pair (answer, result) goes to 0x08BE9708 with the slot at sp + 0x10, which is copied into a1 when it is not that slot
// (0x08A5BAD8); the slot is released (0x08A5B9EC).
void func_08C0F718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    ctx.gpr[16] = self;
    ctx.gpr[17] = target;
    const u32 first_adjustment = word(rt, self + 0x18u);
    const u32 base = word(rt, ctx.gpr[6]);
    const u32 first_pointer = word(rt, self + 0x14u);
    const u32 first_object = base + sra(first_adjustment, 1);
    u32 first = first_pointer;
    ctx.gpr[3] = first_adjustment & 1u;
    if ((first_adjustment & 1u) != 0u) first = word(rt, word(rt, first_object) + first_pointer);
    ctx.gpr[4] = first_object;
    ctx.gpr[5] = first_pointer;
    ctx.gpr[6] = base;
    ctx.gpr[7] = first_adjustment;
    ctx.gpr[2] = first;
    call_here(rt, ctx, first);
    const u32 result = ctx.gpr[2];
    const u32 second_adjustment = word(rt, self + 0x20u);
    const u32 half = sra(second_adjustment, 1);
    const u32 second_object = result + half;
    u32 second = word(rt, self + 0x1Cu);
    if ((second_adjustment & 1u) != 0u) {
        ctx.gpr[3] = second;
        second = word(rt, word(rt, second_object) + second);
    }
    const u32 slot = frame.at(0x10u);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = second_object;
    ctx.gpr[2] = second;
    call_here(rt, ctx, second);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = slot;
    call_here(rt, ctx, 0x08BE9708u);
    ctx.gpr[4] = target;
    if (target != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
}
// 0x08C4B43C: moves the six words of every 0x18-byte slot from a2 up to *(a0 + 4) down to a1, then hands the slot a1 reached to
// 0x08C4B42C (a1 = *(a0 + 4), a2 = the stack slot), drops *(a0 + 4) by the whole slots the move covered (rounded down to 8) and
// answers a1.
void func_08C4B43C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 0xAAAAAAABu; G[18] = G[6]; G[17] = G[4]; G[12] = G[4] + 4u; G[16] = G[5]; G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 3); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[11] = ctx.lo; G[9] = G[5]; if (static_cast<std::int32_t>(G[11]) > 0) { G[8] = G[6]; G[10] = 0u; do { G[2] = word(rt, G[8] + 0u); G[3] = word(rt, G[8] + 4u); G[4] = word(rt, G[8] + 8u); G[5] = word(rt, G[8] + 0xCu); G[6] = word(rt, G[8] + 0x10u); G[7] = word(rt, G[8] + 0x14u); G[10] += 1u; G[8] += 0x18u; put(rt, G[9] + 0u, G[2]); put(rt, G[9] + 4u, G[3]); put(rt, G[9] + 8u, G[4]); put(rt, G[9] + 0xCu, G[5]); put(rt, G[9] + 0x10u, G[6]); put(rt, G[9] + 0x14u, G[7]); G[9] += 0x18u; } while (G[11] != G[10]); } G[5] = word(rt, G[12]); G[6] = frame.at(0u); G[4] = G[9]; call_here(rt, ctx, 0x08C4B42Cu); G[3] = word(rt, G[17] + 4u); G[2] = G[18] - G[16]; G[2] &= ~7u; G[3] -= G[2]; put(rt, G[17] + 4u, G[3]); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08C75D90: the same append as 0x08B953B4 — the text whose length sits at *a1 - 0xC goes onto the buffer a0 (length at *a0 - 0xC,
// capacity at *a0 - 8, a count at *a0 - 4 that means "do not write in place" above zero). 0x08C75840 grows the buffer when it does not
// fit (a0 = the buffer, a1 = the new length), one byte is copied directly and longer texts through 0x08B79A88, the header takes the
// new length and its last byte the terminator from 0x08CDBE28. v0 = a0.
void func_08C75D90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    ctx.gpr[18] = self;
    ctx.gpr[19] = holder;
    u32 text = word(rt, holder);
    const u32 length = word(rt, text - 0xCu);
    ctx.gpr[16] = length;
    if (length != 0u) {
        u32 storage = word(rt, self);
        const u32 used = word(rt, storage - 0xCu);
        const u32 needed = length + used;
        ctx.gpr[17] = needed;
        ctx.gpr[5] = needed;
        bool grow = word(rt, storage - 8u) < needed;
        u32 base = 0u;
        if (!grow) {
            base = word(rt, storage - 4u);
            grow = static_cast<s32>(base) > 0;
            if (!grow) base = word(rt, storage - 0xCu);
        }
        if (grow) {
            call_here(rt, ctx, 0x08C75840u);
            text = word(rt, holder);
            storage = word(rt, self);
            base = word(rt, storage - 0xCu);
        }
        const u32 target = storage + base;
        ctx.gpr[4] = target;
        ctx.gpr[5] = text;
        ctx.gpr[6] = length;
        if (length == 1u) {
            store8(target, load8(text));
        } else {
            call_here(rt, ctx, 0x08B79A88u);
        }
        const u32 placed = word(rt, self);
        ctx.gpr[4] = placed + needed;
        put(rt, placed - 4u, 0u);
        put(rt, placed - 0xCu, needed);
        store8(placed + needed, load8(0x08CDBE28u));
    }
    ctx.gpr[2] = self;
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[19] = saved_s3;
}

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
