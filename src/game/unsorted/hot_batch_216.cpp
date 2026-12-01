// Hot batch 216: fifty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_216 {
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
    if (!(value >= -2167483648.0f && value < 2167483648.0f)) return 0x7FFFFFFF;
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

// The `std::string` representation every empty string shares.
constexpr u32 kEmptyStreamText = 0x08D74FD0u;

// Drops one reference of the string whose characters start at `data` (representation at data - 0xC, count at data - 4): the shared
// empty representation is left alone, otherwise 0x08B60804 decrements the count and `destroy` frees the representation at zero or
// below. a0 / a1 are left as the original leaves them (the pointer and -1, or the representation and the frame).
void drop_string_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 data, u32 empty_text, u32 destroy) {
    const u32 representation = data - 0xCu;
    ctx.gpr[4] = data - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (representation == empty_text) return;
    const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    ctx.gpr[4] = representation;
    ctx.gpr[5] = frame.at(0u);
    if (remaining <= 0) call_set(rt, ctx, destroy, {representation, frame.at(0u)});
}

// 0x08979240 and ten copies: for mode a2 == 1 only. Builds an object through `init` into a frame slot, takes the object *a3, asks it
// for a value (virtual +0x3C), converts the pair with `convert`, hands the result to `finish` for the frame slot at sp and copies that
// slot into a0 when it is not the slot itself (0x08A5BAD8), then releases both slots (0x08A5B9EC). The two error texts are the
// messages 0x08A5BB7C gets for a null object.
void convert_object_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 init, u32 text_object, u32 text_source, u32 convert, u32 finish) {
    const u32 target = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = slot;
    if (mode != 1u) return;
    call_set(rt, ctx, init, {slot});
    const u32 object = word(rt, slot);
    ctx.gpr[4] = text_object;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 source = word(rt, holder);
    ctx.gpr[4] = text_source;
    if (source == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 vtable = word(rt, source);
    ctx.gpr[3] = vtable;
    const u32 method = word(rt, vtable + 0x3Cu);
    ctx.gpr[2] = method;
    call_set(rt, ctx, method, {source});
    call_set(rt, ctx, convert, {object, ctx.gpr[2]});
    call_set(rt, ctx, finish, {frame.at(0u), ctx.gpr[2]});
    ctx.gpr[4] = target;
    if (target != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
}

// 0x08826440 / 0x088267D0 / 0x088274C0 (`pass_result`) and 0x08826D9C / 0x0882758C (zero result): for a2 > 0, builds an object
// (0x088248E4), takes its field +0x14, asks the object *a3 for a value (virtual +0x3C), converts it with `convert` and stores the
// result through 0x08A85B1C (the converted value, or 0 for the second pair) into the slot at sp, which is then copied into a0.
void convert_field_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 convert, bool pass_result) {
    const u32 target = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    ctx.gpr[4] = slot;
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x088248E4u, {slot});
    const u32 object = word(rt, slot);
    ctx.gpr[4] = 0x08C99B4Cu;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 field = word(rt, object + 0x14u);
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 source = word(rt, holder);
    ctx.gpr[4] = 0x08C99B24u;
    if (source == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 vtable = word(rt, source);
    ctx.gpr[3] = vtable;
    const u32 method = word(rt, vtable + 0x3Cu);
    ctx.gpr[2] = method;
    call_set(rt, ctx, method, {source});
    call_set(rt, ctx, convert, {field, ctx.gpr[2]});
    if (pass_result) call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), ctx.gpr[2]});
    else call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), 0u});
    ctx.gpr[4] = target;
    if (target != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08C0888C and two copies: a bound member-function pair resolved like the one of 0x08C1C680 (self + 0x14 / +0x18 applied to
// *a2, then the result adjusted by +0x1C / +0x20), but called instead of tail-called; its float result goes to 0x08B8C5AC with
// the slot at sp, which is copied into a1 when it is not the slot itself.
void call_member_float(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    const u32 holder_slot = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 adjustment = word(rt, self + 0x18u);
    const u32 holder = word(rt, holder_slot);
    const u32 function = word(rt, self + 0x14u);
    ctx.gpr[7] = adjustment;
    ctx.gpr[6] = holder;
    ctx.gpr[5] = function;
    ctx.gpr[4] = holder + sra(adjustment, 1);
    ctx.gpr[3] = adjustment & 1u;
    ctx.gpr[2] = function;
    if ((adjustment & 1u) != 0u) ctx.gpr[2] = word(rt, word(rt, ctx.gpr[4]) + function);
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 resolved = ctx.gpr[2];
    ctx.gpr[5] = resolved;
    const u32 second = word(rt, self + 0x20u);
    const u32 half = sra(second, 1);
    ctx.gpr[3] = half;
    ctx.gpr[2] = second & 1u;
    ctx.gpr[4] = resolved + half;
    if ((second & 1u) != 0u) {
        const u32 offset = word(rt, self + 0x1Cu);
        ctx.gpr[3] = offset;
        ctx.gpr[2] = word(rt, word(rt, ctx.gpr[4]) + offset);
    } else {
        ctx.gpr[2] = word(rt, self + 0x1Cu);
        ctx.gpr[4] = half + resolved;
    }
    call_here(rt, ctx, ctx.gpr[2]);
    ctx.fpr[12] = ctx.fpr[0];
    call_set(rt, ctx, 0x08B8C5ACu, {frame.at(0u)});
    ctx.gpr[4] = target;
    if (target != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x089800E8 / 0x089801B4: mode a2 == 0 builds a handle (0x0897E844) into a frame slot and, when the object it names has its
// reference slot at +`offset` different from a1, copies that slot (0x08A5BAD8); mode 1 does the same in the other direction with
// the holder *a3; any other mode only leaves v0 = 1.
void move_slot_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 target = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 slot = frame.at(4u);
        call_set(rt, ctx, 0x0897E844u, {slot});
        const u32 object = word(rt, slot);
        ctx.gpr[2] = object + offset;
        if (object == 0u) {
            ctx.gpr[4] = 0x08CA3400u;
            call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[2] = object + offset;
        }
        if (object + offset != target) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, object + offset)});
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
        return;
    }
    ctx.gpr[2] = 1u;
    if (mode != 1u) return;
    call_set(rt, ctx, 0x0897E844u, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[4] = object + offset;
    if (object == 0u) {
        ctx.gpr[4] = 0x08CA3400u;
        call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = object + offset;
    }
    if (holder != object + offset) call_set(rt, ctx, 0x08A5BAD8u, {object + offset, word(rt, holder)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x089E3EA4 / 0x089E3F70: reads a float pair from the stream a1 (virtual +8 with a descriptor tagged 0x08CCDA08 and a temporary
// string that points at the pair), drops the string, truncates both floats to integers (`trunc.w.s`, whose raw bits stay in
// f0 / f1) and calls `target(self, x, y)`.
void apply_stream_vector(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    const u32 stream = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 vtable = word(rt, stream);
    ctx.gpr[6] = vtable;
    put(rt, frame.at(0x10u), kEmptyStreamText + 0xCu);
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    put(rt, frame.at(0x18u), frame.at(4u));
    put(rt, frame.at(0xCu), 0x08CCDA08u);
    call_set(rt, ctx, word(rt, vtable + 8u), {stream, frame.at(0xCu), vtable});
    const u32 data = word(rt, frame.at(0x10u));
    ctx.gpr[3] = data;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(0xCu), 0x08CCD990u);
    drop_string_reference(rt, ctx, frame, data, kEmptyStreamText, 0x08B8542Cu);
    ctx.fpr[0] = float_at(rt, frame.at(4u));
    ctx.fpr[1] = float_at(rt, frame.at(8u));
    ctx.gpr[4] = self;
    ctx.gpr[5] = static_cast<u32>(trunc_w_s(ctx.fpr[0]));
    ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[5]);
    ctx.gpr[6] = static_cast<u32>(trunc_w_s(ctx.fpr[1]));
    ctx.fpr[1] = std::bit_cast<float>(ctx.gpr[6]);
    call_here(rt, ctx, target);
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08826440(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_field_value(rt, ctx, 0x0885CB60u, true); }
void func_08826D9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_field_value(rt, ctx, 0x0885C164u, false); }
void func_08979240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x08978000u, 0x08CA2F94u, 0x08CA2F84u, 0x08977280u, 0x08A85B1Cu); }
void func_089800E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { move_slot_reference(rt, ctx, 0x1F4u); }
void func_089E3EA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_stream_vector(rt, ctx, 0x089E027Cu); }
void func_08C0888C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_088267D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_field_value(rt, ctx, 0x0885C110u, true); }
void func_088274C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_field_value(rt, ctx, 0x0885C290u, true); }
void func_0882758C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_field_value(rt, ctx, 0x0885CA48u, false); }
void func_089D11E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x089CF978u, 0x08A97A6Cu); }
void func_089D12B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x089CF8C8u, 0x08A97A6Cu); }
void func_089D137C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x089CF818u, 0x08A85B1Cu); }
void func_089D1448(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x089CF134u, 0x08A97A6Cu); }
void func_089D1514(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x089CD62Cu, 0x08CA69B8u, 0x08CA697Cu, 0x089CF084u, 0x08A97A6Cu); }
void func_089E9B94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x089E7520u, 0x08A97A6Cu); }
void func_089E9C60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x089E7340u, 0x08A97A6Cu); }
void func_089E9D2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x089E716Cu, 0x08A85B1Cu); }
void func_089E9DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x089E6E60u, 0x08A97A6Cu); }
void func_089E9EC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_object_member(rt, ctx, 0x089E5E50u, 0x08CA7A10u, 0x08CA78D8u, 0x089E6C80u, 0x08A97A6Cu); }
void func_089801B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { move_slot_reference(rt, ctx, 0x1F8u); }
void func_089E3F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x10u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x14u), G[2]); G[2] = 0x08CCDA08u; put(rt, frame.at(0x18u), G[3]); put(rt, frame.at(0xCu), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0xCu); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x10u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } ctx.fpr[0] = float_at(rt, frame.at(4u)); ctx.fpr[1] = float_at(rt, frame.at(8u)); G[4] = G[18]; G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); G[6] = trunc_w_s(ctx.fpr[1]); ctx.fpr[1] = std::bit_cast<float>(G[6]); call_here(rt, ctx, 0x089E0270u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C10424(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[6]); G[5] = word(rt, G[16] + 0x14u); G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[5]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[5]); call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, word(rt, G[4]) + G[3]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[0]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B8C5ACu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08C3A274(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[6]); G[5] = word(rt, G[16] + 0x14u); G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[5]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[5]); call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, word(rt, G[4]) + G[3]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[0]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B8C5ACu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_0881AB64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] &= 0xFFFFu; G[8] &= 0xFFu; G[3] = G[5]; G[10] = 0xFFFFFFFFu; G[7] = 0u; G[9] = 0x64u; G[4] = load16(G[3]); for (;;) { if (G[4] == G[6]) { G[2] = load8(G[3] + 2u) ^ G[8]; if (G[2] == 0u) G[10] = G[7]; } G[3] += 4u; if (G[4] == 0u) { G[9] = G[7] - 1u; break; } G[7] += 1u; if (G[7] == G[9]) { G[9] = 0x63u; break; } G[4] = load16(G[3]); } G[3] = 0u; if (static_cast<std::int32_t>(G[10]) >= 0) { G[3] = G[9] + 1u; G[2] = static_cast<std::int32_t>(G[10]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; if (G[2] != 0u) { G[2] = G[10] << 2; G[6] = G[2] + G[5]; G[8] = G[3] - G[10]; G[4] = G[6]; G[7] = 0u; do { G[2] = load16(G[6] + 4u); G[3] = load16(G[6] + 6u); G[7] += 1u; store16(G[4], G[2]); G[6] += 4u; store16(G[4] + 2u, G[3]); G[4] += 4u; } while (G[7] != G[8]); } G[2] = (G[9] << 2) + G[5]; G[3] = 1u; store8(G[2] + 2u, 0u); store16(G[2], 0u); } G[2] = G[3]; }
void func_08850684(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[4]; G[4] = frame.at(0u); G[19] = frame.at(4u); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9D3BCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A6C68u); G[4] = G[2]; G[17] = G[2]; call_here(rt, ctx, 0x08B2B5E0u); G[18] = G[2]; G[5] = G[2]; G[4] = G[16]; G[6] = G[17]; call_here(rt, ctx, 0x088A748Cu); G[4] = G[19]; G[5] = G[18]; G[6] = G[17]; G[7] = 1u; call_here(rt, ctx, 0x08A44D9Cu); G[4] = G[20]; if (G[20] != G[19]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08857FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[4] = 8u; G[16] = G[5] & 0xFFu; call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[5] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x088A79ACu); G[5] = word(rt, G[18] + 0x14u); G[16] = G[18] + 0x14u; if (G[17] != G[5]) { G[4] = word(rt, G[16] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); call_here(rt, ctx, G[2]); put(rt, G[16] + 4u, 0u); put(rt, G[18] + 0x14u, 0u); } put(rt, G[18] + 0x14u, G[17]); G[3] = 0x08D70000u; G[2] = sext(load8(0x08D751E0u), 8); G[17] = 0x08D751E0u; bool init = false; if (G[2] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); G[3] = 0x08D70000u; init = G[2] != 0u; } if (!init) { G[2] = 0x08D70000u; G[18] = 0x08D751E8u; } else { G[18] = 0x08D751E8u; G[2] = 0x08CBF2D8u; put(rt, 0x08D751E8u, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x08B64494u); } put(rt, G[16] + 4u, G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08873194(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08D70000u; G[18] = 0x08D75298u; G[5] &= 0xFFu; G[7] = G[4]; G[8] = G[18] + 0xCu; G[17] = G[6]; G[3] = word(rt, G[4] + 0x5Cu); G[4] = frame.at(4u); G[2] = word(rt, G[3] + 0x100u); G[2] = (G[2] & 0xFFFFFFFDu) | ((G[5] & 1u) << 1); put(rt, G[3] + 0x100u, G[2]); bool empty = true; if (G[6] != 0u) { G[2] = sext(load8(G[6]), 8); if (G[2] != 0u) empty = false; } if (empty) { G[5] = word(rt, G[7] + 0x5Cu); put(rt, frame.at(4u), G[8]); G[5] += 0x104u; call_here(rt, ctx, 0x08B958A8u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } else { G[16] = word(rt, G[7] + 0x5Cu); G[4] = G[6]; call_here(rt, ctx, 0x08B35F60u); G[16] += 0x104u; G[4] = G[16]; G[5] = G[17]; G[6] = G[2]; call_here(rt, ctx, 0x08B945C4u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08877658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x40u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[17]; G[5] = frame.at(0x14u); G[6] = G[16]; G[7] = 4u; call_here(rt, ctx, 0x088755E4u); G[2] = word(rt, frame.at(0xCu)); G[5] = 0x08CA0074u; G[2] = static_cast<std::int32_t>(G[2]) < 4 ? 1u : 0u; G[4] = G[17]; if (G[2] == 0u) { call_here(rt, ctx, 0x088757B0u); G[16] = G[2] + 0xCu; G[4] = G[16]; if (G[2] != 0u) { ctx.fpr[12] = float_at(rt, frame.at(0x14u)); call_here(rt, ctx, 0x08AF4458u); ctx.fpr[12] = float_at(rt, frame.at(0x1Cu)); G[4] = G[16]; call_here(rt, ctx, 0x08AF4468u); ctx.fpr[12] = float_at(rt, frame.at(0x20u)); G[4] = G[16]; call_here(rt, ctx, 0x08AF4470u); } } G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; }
void func_088780E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; G[2] = word(rt, frame.at(0xCu)); if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x08A517A4u); G[16] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[5] = 0x08CA0084u; G[6] = 0x08CA0074u; G[4] = G[17]; call_here(rt, ctx, 0x088756F0u); G[4] = G[2]; if (G[2] != 0u) { G[5] = 5u; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[2]; if (G[2] != 0u) { G[5] = G[16]; call_here(rt, ctx, 0x0886F8ACu); } } } } G[4] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } } G[16] = s0; G[17] = s1; }
void func_08878C78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BF4u); G[4] = G[2]; G[5] = G[3]; call_here(rt, ctx, 0x08B71EC8u); G[2] = word(rt, frame.at(0xCu)); ctx.fpr[1] = 0.0f; if (static_cast<std::int32_t>(G[2]) > 0) { if (ctx.fpr[0] < ctx.fpr[1]) ctx.fpr[0] = ctx.fpr[1]; else { G[1] = 0x41200000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); if (ctx.fpr[1] < ctx.fpr[0]) ctx.fpr[0] = ctx.fpr[1]; } ctx.fpr[12] = ctx.fpr[0]; G[4] = word(rt, G[17]); call_here(rt, ctx, 0x0886B0ECu); } G[4] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } } G[16] = s0; G[17] = s1; }
void func_08879410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BFCu); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[6] = G[2]; G[2] = word(rt, frame.at(0xCu)); G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) > 0) { G[5] = 0x08CA008Cu; call_here(rt, ctx, 0x088756F0u); G[4] = G[2]; if (G[2] != 0u) { G[5] = 2u; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[2]; if (G[2] != 0u) { G[5] = G[18]; call_here(rt, ctx, 0x088852DCu); } } } G[4] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0888BF70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0xB0u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 3u; G[18] = G[4]; G[4] = G[7] + 8u; G[17] = G[5]; G[16] = G[8]; put(rt, frame.at(0u), G[2]); store8(frame.at(0xCu), G[6]); put(rt, frame.at(8u), G[5]); call_here(rt, ctx, 0x088A5EE0u); G[4] = G[16] + 0x20u; put(rt, frame.at(0x10u), G[2]); put(rt, frame.at(0x14u), G[3]); if (G[16] != 0u) { call_here(rt, ctx, 0x08896FB8u); G[5] = G[2]; G[4] = frame.at(0x18u); G[6] = 0x80u; call_here(rt, ctx, 0x08B7C830u); } else store8(frame.at(0x18u), 0u); G[3] = G[17] << 4; G[2] = G[17] << 6; G[2] -= G[3]; G[4] = G[2] << 3; G[3] = word(rt, G[18] + 0x34u); G[2] += G[4]; G[2] += 0x1560u; G[5] = frame.at(0u); G[4] = G[3] + G[2]; if (G[3] != 0u) { G[2] = load16(G[4]) + 1u; G[3] = load16(G[4] + 4u); store16(G[4] + 2u, G[3]); store16(G[4], G[2]); } G[4] = word(rt, G[18] + 0x18u); call_here(rt, ctx, 0x088936A4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08891A74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; if (G[5] != 0u) { G[2] = 0xAAAAAAABu; { const std::uint64_t p = static_cast<std::uint64_t>(G[6]) * G[2]; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } put(rt, G[4] + 0x2Cu, G[5]); G[16] = G[4]; G[18] = 0u; G[19] = 3u; G[2] = ctx.hi >> 1; G[2] &= 0xFFFFFFF0u; G[4] = G[5] + G[2]; G[3] = G[2] + G[4]; put(rt, G[17] + 0x34u, G[3]); put(rt, G[17] + 0x40u, G[2]); put(rt, G[17] + 0x3Cu, G[2]); put(rt, G[17] + 0x38u, G[2]); put(rt, G[17] + 0x30u, G[4]); do { G[4] = word(rt, G[16] + 0x44u); G[5] = word(rt, G[16] + 0x2Cu); G[6] = word(rt, G[16] + 0x38u); G[18] += 1u; G[16] += 4u; call_here(rt, ctx, 0x0888F53Cu); } while (G[18] != G[19]); } G[2] = 1u; put(rt, G[17] + 0x74u, G[2]); G[4] = G[17]; put(rt, G[17] + 0x70u, 0u); store8(G[17] + 0x6Bu, 0u); store8(G[17] + 0x6Cu, 0u); call_here(rt, ctx, 0x08891460u); G[2] = 0u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08891C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4] + 4u); G[5] = word(rt, G[16] + 0x18u); call_here(rt, ctx, 0x088DF160u); G[17] = G[2]; G[2] = 0x481907FFu; const bool bad = G[17] == G[2]; G[2] = 0u; if (!bad) { G[5] = word(rt, G[16] + 0x18u); G[4] = word(rt, G[16] + 4u); call_here(rt, ctx, 0x088DA788u); G[3] = load8(G[2] + 0x199u); G[2] = 0u; if (G[3] == 0u) { G[5] = word(rt, G[16] + 0x74u); G[2] = (G[5] << 2) + G[16]; G[3] = word(rt, G[2] + 0x50u); G[3] = G[3] < G[17] ? 1u : 0u; G[4] = G[16]; if (G[3] != 0u) G[2] = 0u; else { G[3] = word(rt, G[16] + 0x70u); put(rt, G[16] + 0x70u, G[5]); G[2] = (G[3] << 2) + G[16]; put(rt, G[16] + 0x74u, G[3]); put(rt, G[2] + 0x50u, G[17]); call_here(rt, ctx, 0x08891488u); const bool z = G[2] == 0u; G[2] = 1u; if (!z) { G[2] = word(rt, G[16] + 0x58u); G[2] = G[2] < G[17] ? 1u : 0u; G[4] = G[16]; if (G[2] == 0u) call_here(rt, ctx, 0x0889144Cu); G[2] = 1u; } } } } } G[16] = s0; G[17] = s1; }
void func_088A1CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = 0xFFFFFFFFu; G[3] = (G[5] << 2) + (G[5] << 4); G[18] = G[6]; G[17] = G[4]; G[16] = G[5]; G[6] = sext(load8(G[6] + 1u), 8); G[5] = G[6]; if (G[6] != G[19]) { G[4] = word(rt, G[4] + 0x60u) + G[3]; call_here(rt, ctx, 0x0892C778u); G[4] = word(rt, G[17] + 0x54u); G[7] = G[2]; G[6] = 0u; G[5] = G[16]; call_here(rt, ctx, 0x0894DCF8u); } G[4] = sext(load8(G[18] + 2u), 8); G[2] = (G[16] << 2) + (G[16] << 4); G[5] = G[4]; if (G[4] != G[19]) { G[4] = word(rt, G[17] + 0x60u) + G[2]; call_here(rt, ctx, 0x0892C790u); G[4] = word(rt, G[17] + 0x54u); G[5] = G[16]; G[7] = G[2]; G[6] = 1u; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x0894DCF8u); }
void func_088A3070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[2] = 0x08CC27E8u; G[4] = word(rt, G[4] + 0xCu); put(rt, G[18], G[2]); if (G[4] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[4] = word(rt, G[18] + 8u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 4u); call_here(rt, ctx, G[2]); } G[5] = word(rt, G[18] + 4u); if (G[5] != 0u) { G[2] = word(rt, G[5] - 4u); G[3] = (G[2] << 7) - (G[2] << 2); G[16] = G[5] + G[3]; G[3] = G[16] - 0x7Cu; G[17] = G[3]; if (G[5] != G[16]) { do { G[2] = word(rt, G[17]); G[16] = G[3]; G[4] = G[3]; G[3] = word(rt, G[2]); G[17] -= 0x7Cu; call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 4u); G[3] = G[16] - 0x7Cu; } while (G[2] != G[16]); } G[4] = G[16] - 4u; call_here(rt, ctx, 0x08B61FC0u); } G[2] = 0x08CC2990u; put(rt, G[18], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088BF760(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 4u); G[2] = load8(G[3] + 0x69Eu); G[5] = 3u; bool alt = G[2] == 0u; if (!alt) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); if (G[2] != 0u) G[2] = 3u; else { G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, 0x088DF13Cu); G[3] = word(rt, G[16] + 4u); ctx.fpr[12] = float_at(rt, G[2]); G[4] = G[17]; ctx.fpr[14] = float_at(rt, G[3] + 0x14u); ctx.fpr[13] = float_at(rt, G[3] + 0x10u); G[5] = 0u; tail = 0x088BBED4u; } } else { G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, 0x088DF13Cu); G[4] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); ctx.fpr[12] = float_at(rt, G[2]); ctx.fpr[15] = float_at(rt, G[4] + 8u); ctx.fpr[14] = float_at(rt, G[3] + 0x14u); ctx.fpr[13] = float_at(rt, G[3] + 0x10u); G[4] = G[17]; G[5] = 0u; tail = 0x088BDC24u; } } G[16] = s0; G[17] = s1; if (tail != 0u) jump(ctx, tail); }
void func_088C066C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[18] = G[4] + 4u; G[16] = G[4]; G[17] = word(rt, G[4] + 0x24u); ctx.fpr[20] = float_at(rt, G[17] + 0x28u); call_here(rt, ctx, 0x088BCA5Cu); G[2] = word(rt, G[17] + 8u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[2] = word(rt, G[18] + 4u); G[3] = 2u; G[5] = sext(load8(G[2] + 3u), 8); G[4] = G[16]; if (G[5] == G[3]) { put_float(rt, G[17] + 0x28u, ctx.fpr[20]); put(rt, G[17] + 0x24u, 0u); put(rt, G[17] + 0x34u, 0u); call_here(rt, ctx, 0x088BCC9Cu); } } G[3] = load8(G[17] + 0xA5u); G[2] = 7u; ctx.fpr[12] = 0.0f; G[4] = G[16]; bool hit = G[3] == G[2]; if (!hit) { G[2] = 9u; hit = G[3] == G[2]; } if (hit) call_here(rt, ctx, 0x088BD0C4u); else { G[4] = G[16]; call_here(rt, ctx, 0x088BEC3Cu); G[3] = word(rt, G[16] + 0x2Cu); G[4] = G[16]; G[5] = frame.at(0u); G[2] = word(rt, G[3]) & 0xFFFFFFFEu; put(rt, G[3], G[2]); call_here(rt, ctx, 0x088BFE70u); } } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_088DB810(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x088D9C70u); G[6] = G[16] << 2; G[8] = word(rt, G[18] + 0x130u); G[4] = G[16] << 7; G[4] -= G[6]; G[4] += G[16]; G[9] = load16(G[8] + 0x10u); G[7] = load16(G[8] + 2u); G[4] <<= 3; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[4]) >> 31); G[16] = G[2] + G[4]; G[6] = G[16] < G[2] ? 1u : 0u; G[17] = G[3] + G[5]; G[7] = G[7] < G[9] ? 1u : 0u; G[17] = G[6] + G[17]; G[2] = 1u; if (G[7] != 0u) { for (;;) { G[4] = G[18]; call_here(rt, ctx, 0x088D9C70u); G[7] = G[3]; G[3] = G[16] < G[2] ? 1u : 0u; G[2] = G[17] < G[7] ? 1u : 0u; G[4] = 0x2710u; if (G[2] != 0u || (G[17] == G[7] && G[3] != 0u)) { G[2] = 0u; break; } call_here(rt, ctx, 0x08B2E2B8u); G[2] = word(rt, G[18] + 0x130u); G[4] = load16(G[2] + 0x10u); G[3] = load16(G[2] + 2u); G[3] = G[3] < G[4] ? 1u : 0u; if (G[3] == 0u) { G[2] = 1u; break; } } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088F6518(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { G[1] = 0x411CCCCDu; ctx.fpr[0] = std::bit_cast<float>(G[1]); GuestFrame frame(ctx, 0x10u); put_float(rt, G[4], ctx.fpr[0]); G[1] = 0x3798AC34u; ctx.fpr[1] = std::bit_cast<float>(G[1]); G[1] = 0x3F978D50u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[1] = 0x3F860A92u; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[16] = G[4]; put_float(rt, G[4] + 4u, ctx.fpr[0]); G[1] = 0x37812F40u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[4] + 8u, ctx.fpr[1]); G[1] = 0x43929333u; ctx.fpr[1] = std::bit_cast<float>(G[1]); put_float(rt, G[4] + 0xCu, ctx.fpr[0]); G[1] = 0x40000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[4] + 0x10u, ctx.fpr[1]); G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); put_float(rt, G[4] + 0x18u, ctx.fpr[0]); G[1] = 0x3E051EB8u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[4] + 0x1Cu, ctx.fpr[1]); G[1] = 0x42700000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); put_float(rt, G[4] + 0x14u, ctx.fpr[0]); put_float(rt, G[4] + 0x20u, ctx.fpr[1]); call_here(rt, ctx, 0x08B662C4u); G[1] = 0x3F860A92u; ctx.fpr[12] = std::bit_cast<float>(G[1]); put_float(rt, G[16] + 0x24u, ctx.fpr[0]); call_here(rt, ctx, 0x08B66524u); put_float(rt, G[16] + 0x28u, ctx.fpr[0]); } G[16] = s0; }
void func_08917B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = 1u; G[16] = G[4]; call_here(rt, ctx, 0x08917888u); G[4] = G[16]; if (G[2] != G[17]) { call_here(rt, ctx, 0x08917898u); G[5] = 0u; G[4] = G[16]; if (G[2] != G[17]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x24u); call_here(rt, ctx, G[2]); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x089178A0u); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x24u); G[5] = 0u; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x088DA5F4u); if (G[2] != 0u) { G[2] = load8(G[2] + 0xBu); G[4] = G[16]; if (G[2] != 0u) tail = true; } } } } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x08917AB0u); }
void func_089282E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[2] = 3u; G[3] = word(rt, G[4] + 0x1FB8u); G[17] = G[4]; if (G[3] == G[2]) { call_here(rt, ctx, 0x089273B4u); if (G[2] == 0u) { G[2] = word(rt, G[17] + 0x2050u); G[16] = 1u; if (G[2] == 0u) { G[2] = load8(G[17] + 0x2054u); G[5] = 3u; G[4] = G[17]; if (G[2] != G[16]) { call_here(rt, ctx, 0x0892778Cu); G[3] = load8(G[2] + 0xCCu); G[4] = G[17]; G[5] = 0u; if (G[3] == 0u) { G[2] = word(rt, G[17] + 0x1F70u); put(rt, G[17] + 0x1FA4u, G[2]); G[3] = word(rt, G[2]); G[6] = word(rt, G[3] + 0x18u); G[4] = G[2]; call_here(rt, ctx, G[6]); store8(G[17] + 0x1FC5u, G[16]); } else { call_here(rt, ctx, 0x08927120u); G[4] = G[17]; G[5] = 0u; G[16] = G[2]; call_here(rt, ctx, 0x0892778Cu); G[4] = G[17]; G[5] = 3u; if (G[16] == G[2]) tail = true; } } } } } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x089281E4u); }
void func_089310A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[18] = G[6]; G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08931044u); G[3] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (static_cast<std::int32_t>(G[2]) < 0 || G[3] == 0u) G[2] = 0xFFFFFFFFu; else { call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[5] = G[17]; call_here(rt, ctx, 0x089366ECu); G[5] = word(rt, G[2] + 4u); G[2] = G[16] << 3; G[4] = G[18]; G[3] = word(rt, G[5] + 4u); G[2] += G[5]; G[6] = word(rt, G[2] + 0x10u); G[3] <<= 3; G[5] += 0x10u; G[5] += G[3]; G[5] += G[6]; G[5] += 2u; G[6] = G[19]; call_here(rt, ctx, 0x08B7C830u); G[3] = G[18] + G[19]; store8(G[3] - 1u, 0u); G[4] = G[18]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08B35F60u); }
void func_08934F78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x089368DCu); if (G[2] != 0u) { call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[6] = G[16]; G[7] = G[17]; G[8] = frame.at(0u); call_here(rt, ctx, 0x08936584u); G[3] = word(rt, frame.at(0u)); G[2] = 0xFFFFFFFFu; bool go = true; if (G[3] == G[2]) { G[2] = word(rt, frame.at(4u)); if (G[2] == G[3]) go = false; } if (!go) G[2] = 0u; else { G[16] = 0x08CF0000u; call_here(rt, ctx, 0x089363FCu); G[6] = word(rt, frame.at(0u)); G[7] = word(rt, frame.at(4u)); G[4] = G[2]; call_here(rt, ctx, 0x089368DCu); G[4] = 0xD0u; if (G[2] == 0u) G[2] = 0u; else { call_here(rt, ctx, 0x08B62344u); put(rt, 0x08CF2968u, G[2]); call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[8] = word(rt, 0x08CF2968u); G[6] = word(rt, frame.at(0u)); G[7] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08936584u); G[2] = 1u; } } } else G[2] = 0u; } G[16] = s0; G[17] = s1; }
void func_089418AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08CE0000u; G[3] = load8(0x08CDE656u); G[2] = 0x08CF0000u; G[3] = G[3] != 0u ? 1u : 0u; store8(0x08CF2A48u, G[3]); if (G[3] != 0u) { G[4] = 0x08CDE659u; G[7] = 0x08CF2A40u; G[6] = 0x08CF2A38u; G[5] = 0x08CF2A30u; G[2] = 0x08CF2A28u; G[3] = 0x08CDE65Bu; G[1] = 0x3C23D70Au; ctx.fpr[7] = std::bit_cast<float>(G[1]); G[1] = 0x42C80000u; ctx.fpr[6] = std::bit_cast<float>(G[1]); do { G[8] = load8(G[4] + 2u); ctx.fpr[0] = std::bit_cast<float>(G[8]); G[8] = load8(G[4] + 6u); ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); ctx.fpr[1] = std::bit_cast<float>(G[8]); G[8] = load8(G[4]); ctx.fpr[3] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[1]))); ctx.fpr[2] = ctx.fpr[2] / ctx.fpr[6]; ctx.fpr[4] = std::bit_cast<float>(G[8]); G[8] = load8(G[4] + 4u); ctx.fpr[3] = ctx.fpr[3] / ctx.fpr[6]; ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[4]))); ctx.fpr[5] = std::bit_cast<float>(G[8]); G[4] += 1u; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[8])); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[7]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[7]); put_float(rt, G[7], ctx.fpr[1]); G[7] += 4u; put_float(rt, G[5], ctx.fpr[0]); G[5] += 4u; put_float(rt, G[6], ctx.fpr[2]); G[6] += 4u; put_float(rt, G[2], ctx.fpr[3]); G[2] += 4u; } while (G[4] != G[3]); } }
void func_08950314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[2] = 3u; G[17] = G[4]; G[16] = word(rt, G[4] + 8u); G[3] = load8(G[16] + 0x50Cu); ctx.fpr[1] = float_at(rt, G[16] + 0x520u); if (G[3] == G[2]) { G[2] = word(rt, G[4] + 0xCu); ctx.fpr[0] = float_at(rt, G[2] + 0x80u); ctx.fpr[20] = psp_mul(ctx.fpr[0], ctx.fpr[1]); } else { G[1] = 0x41340000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[20] = psp_mul(ctx.fpr[1], ctx.fpr[0]); } G[4] = G[17]; call_here(rt, ctx, 0x08958904u); G[4] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x08958AA0u); ctx.fpr[20] = ctx.fpr[20] / ctx.fpr[0]; } ctx.fpr[5] = float_at(rt, G[16] + 0x758u); ctx.fpr[3] = float_at(rt, G[16] + 0x75Cu); G[1] = 0x43480000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[20] - ctx.fpr[5]; G[1] = 0xC1A00000u; ctx.fpr[2] = std::bit_cast<float>(G[1]); ctx.fpr[2] = psp_mul(ctx.fpr[3], ctx.fpr[2]); G[1] = 0x3C88AB7Cu; ctx.fpr[4] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[2]; ctx.fpr[1] = psp_mul(ctx.fpr[0], ctx.fpr[4]); put_float(rt, G[16] + 0x760u, ctx.fpr[0]); ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[1]; ctx.fpr[4] = psp_mul(ctx.fpr[3], ctx.fpr[4]); put_float(rt, G[16] + 0x75Cu, ctx.fpr[3]); ctx.fpr[5] = ctx.fpr[5] + ctx.fpr[4]; put_float(rt, G[16] + 0x758u, ctx.fpr[5]); } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; }
void func_089513D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = 0x08CDE0DCu; G[10] = 0x08CDE0C0u; G[9] = 0x08CDE0D8u; G[8] = 0x08CDE0B8u; G[7] = 0x08CDE0D4u; G[6] = 0x08CDE0B0u; G[5] = 0x08CDE0D0u; G[3] = 0x08CDE0A8u; G[2] = 0x08CDE0DEu; G[1] = 0x42C80000u; ctx.fpr[6] = std::bit_cast<float>(G[1]); do { G[11] = load8(G[4]); G[4] += 1u; ctx.fpr[2] = std::bit_cast<float>(G[11]); G[11] = load8(G[9]); G[9] += 1u; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[2]))); ctx.fpr[3] = std::bit_cast<float>(G[11]); G[11] = load8(G[7]); G[7] += 1u; ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[3]))); ctx.fpr[4] = std::bit_cast<float>(G[11]); G[11] = load8(G[5]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[6]; ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[4]))); ctx.fpr[5] = std::bit_cast<float>(G[11]); ctx.fpr[1] = ctx.fpr[1] / ctx.fpr[6]; G[5] += 1u; ctx.fpr[3] = static_cast<float>(static_cast<std::int32_t>(G[11])); ctx.fpr[2] = ctx.fpr[2] / ctx.fpr[6]; ctx.fpr[3] = ctx.fpr[3] / ctx.fpr[6]; put_float(rt, G[10], ctx.fpr[0]); G[10] += 4u; put_float(rt, G[8], ctx.fpr[1]); G[8] += 4u; put_float(rt, G[6], ctx.fpr[2]); G[6] += 4u; put_float(rt, G[3], ctx.fpr[3]); G[3] += 4u; } while (G[4] != G[2]); }
void func_089762F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(8u); G[20] = G[4]; G[4] = G[19]; G[18] = G[5]; G[5] = 2u; G[17] = frame.at(4u); call_here(rt, ctx, 0x08A98C1Cu); G[4] = G[17]; G[2] = word(rt, frame.at(8u)); ctx.fpr[12] = float_at(rt, G[18]); G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, frame.at(8u)); ctx.fpr[12] = float_at(rt, G[18] + 4u); G[4] = frame.at(0u); G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A87EECu); G[16] += 4u; G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; G[5] = G[19]; call_here(rt, ctx, 0x08A76ABCu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[20]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_089B48E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[17] = G[5]; G[3] = word(rt, G[4] + 0x22Cu); G[16] = G[4]; if (G[3] == 0u) put(rt, G[4] + 0x234u, 0u); else { G[2] = load8(G[4] + 0x230u); G[4] = G[3]; if (G[2] != 0u) call_here(rt, ctx, 0x08A38BE0u); else call_here(rt, ctx, 0x08A38C1Cu); put_float(rt, G[16] + 0x234u, ctx.fpr[0]); } ctx.fpr[0] = float_at(rt, G[16] + 0x234u); G[1] = 0x3F800000u; ctx.fpr[20] = std::bit_cast<float>(G[1]); G[4] = G[16]; G[5] = frame.at(0u); put_float(rt, frame.at(0u), ctx.fpr[0]); put_float(rt, frame.at(4u), ctx.fpr[20]); call_here(rt, ctx, 0x08968F20u); G[6] = frame.at(8u); ctx.fpr[0] = float_at(rt, G[16] + 0x234u); G[4] = G[16]; G[5] = 1u; put_float(rt, frame.at(0x10u), ctx.fpr[0]); put_float(rt, frame.at(8u), ctx.fpr[0]); put_float(rt, frame.at(0x14u), ctx.fpr[20]); put(rt, frame.at(0xCu), 0u); call_here(rt, ctx, 0x089E0550u); G[4] = G[16]; G[6] = frame.at(0x10u); G[5] = 2u; call_here(rt, ctx, 0x089E0550u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089E0620u); } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; }
void func_089C0094(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x089BEE4Cu); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA5EB4u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA5E6Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; call_here(rt, ctx, 0x089BF318u); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A074C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); G[18] = G[4] + 0x10Cu; G[19] = G[4]; G[4] = G[18]; G[16] = G[5]; ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x089FA8A0u); G[17] = G[2]; if (static_cast<std::int32_t>(G[16]) >= 0) { G[3] = G[2] - 1u; G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) G[16] = G[3]; G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x089F9B34u); G[3] = 0xFFFFFFFFu; put(rt, G[2] + 0x10u, G[3]); put_float(rt, G[2] + 0xCu, ctx.fpr[20]); } else { G[4] = G[19]; if (static_cast<std::int32_t>(G[2]) > 0) { G[16] = 0u; G[20] = 0xFFFFFFFFu; do { G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x089F9B34u); G[16] += 1u; put(rt, G[2] + 0x10u, G[20]); put_float(rt, G[2] + 0xCu, ctx.fpr[20]); } while (G[17] != G[16]); } } G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; ctx.fpr[20] = f20; jump(ctx, 0x08A06ED8u); }
void func_08A21D5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[4] = G[17]; G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A21818u); G[16] = word(rt, G[16]); G[4] = 0x08CAA8B4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = G[16]; G[3] = word(rt, G[2] + 0xCu); G[4] = frame.at(8u); call_here(rt, ctx, G[3]); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CAA91Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, frame.at(8u)); G[4] = G[16]; call_here(rt, ctx, 0x08A215F0u); G[3] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_08A4C1E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = frame.at(4u); if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); G[4] = 0x08CAED38u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(8u); call_here(rt, ctx, G[2]); G[4] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08B0EA60u); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A50AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[7] = frame.at(4u); G[5] = G[6]; G[18] = G[6]; G[6] = frame.at(0u); G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08A50634u); G[4] = 0x08CF0000u; G[8] = word(rt, frame.at(0u)); G[2] = word(rt, G[16] + 0x84u); G[5] = 0x08C90000u; G[6] = G[8]; G[4] = 0x08CF6930u; G[5] = 0x08C8E8D0u; bool upd = true; if (G[2] == G[8]) { G[3] = word(rt, frame.at(4u)); G[2] = word(rt, G[16] + 0x88u); G[7] = G[3]; if (G[2] == G[3]) upd = false; } else { G[3] = word(rt, frame.at(4u)); G[7] = G[3]; } if (upd) { put(rt, G[16] + 0x84u, G[8]); put(rt, G[16] + 0x88u, G[3]); call_here(rt, ctx, 0x08B544B0u); } G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08A50328u); G[3] = G[2]; G[2] = word(rt, G[16] + 0x8Cu); G[5] = 0x08CF0000u; G[4] = G[3]; G[5] = 0x08CF6930u; if (G[3] != G[2]) { put(rt, G[16] + 0x8Cu, G[3]); call_here(rt, ctx, 0x08B54694u); call_here(rt, ctx, 0x08B55B90u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A6B920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[5]; G[18] = G[6]; G[17] = G[4]; if (G[6] != 0u) { G[16] = word(rt, G[4] + 0x20u); G[19] = 0u; G[20] = G[4] + 0x1Cu; do { G[3] = word(rt, G[17] + 0x1Cu); G[4] = G[20]; G[5] = G[21]; G[2] = word(rt, G[3] - 0xCu); G[2] = G[16] < G[2] ? 1u : 0u; G[6] = G[18]; if (G[2] == 0u) call_here(rt, ctx, 0x08BEED1Cu); else { G[2] = word(rt, G[3] - 4u); if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B88FF8u); G[3] = word(rt, G[17] + 0x1Cu); } G[2] = G[21] + G[19]; G[4] = G[3] + G[16]; G[3] = load8(G[2]); store8(G[4], G[3]); } G[16] = word(rt, G[17] + 0x20u); G[19] += 1u; G[2] = G[16] + 1u; G[16] = G[2]; put(rt, G[17] + 0x20u, G[2]); } while (G[18] != G[19]); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08A79354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[18] = G[4]; G[4] = 0x08CB0E38u; G[16] = word(rt, G[5]); G[17] = frame.at(8u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = G[19]; call_here(rt, ctx, G[2]); G[5] = 4u; G[4] = 0x18u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CB6B88u; put(rt, G[16], G[2]); G[4] = G[16] + 0x14u; G[5] = G[19]; call_here(rt, ctx, 0x08A6972Cu); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A7D418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[4]; G[4] = 0x2Cu; G[19] = G[5]; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[2] = 0x08CD1F30u; put(rt, G[17], G[2]); G[4] = G[17] + 4u; call_here(rt, ctx, 0x08A76AA0u); G[2] = 0x08CD4108u; G[16] = G[17] + 0xCu; put(rt, G[17], G[2]); G[18] = G[17] + 0x10u; G[4] = G[17] + 8u; G[5] = frame.at(0u); put(rt, frame.at(0u), G[19]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[19]; put(rt, G[16] + 0xCu, G[18]); G[5] = G[16]; put(rt, G[16] + 0x10u, G[18]); put(rt, G[16] + 0x14u, 0u); put(rt, G[16] + 4u, 0u); put(rt, G[16] + 8u, 0u); put(rt, G[17] + 0x24u, 0u); put(rt, G[17] + 0x28u, 0u); call_here(rt, ctx, 0x08A7D1F8u); G[5] = G[17]; G[2] = word(rt, G[16] + 0xCu); G[4] = G[20]; put(rt, G[17] + 0x28u, G[18]); put(rt, G[17] + 0x24u, G[2]); call_here(rt, ctx, 0x08A851CCu); G[2] = G[20]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08A80BEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[7]; G[17] = G[4]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08A80BACu); G[16] = word(rt, frame.at(4u)); G[2] = G[16] + 0x14u; if (G[16] == 0u) { G[4] = 0x08CB1538u; call_here(rt, ctx, 0x08A5BB7Cu); G[2] = G[16] + 0x14u; } if (G[2] != G[17]) { G[5] = word(rt, G[16] + 0x14u); G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A80BACu); G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) { G[4] = 0x08CB1538u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xE8u); G[5] = G[18]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A83758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = G[7]; G[5] = word(rt, G[4] + 0x1Cu); G[4] = word(rt, G[4] + 0x18u); call_here(rt, ctx, 0x08B6EE80u); G[16] = word(rt, G[16]); G[4] = 0x08CB168Cu; G[18] = G[2]; G[19] = G[3]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[5] = G[3]; call_here(rt, ctx, 0x08B6EE80u); G[6] = G[2]; G[7] = G[3]; G[4] = G[18]; G[5] = G[19]; call_here(rt, ctx, 0x08B6683Cu); G[4] = G[2]; G[5] = G[3]; call_here(rt, ctx, 0x08B6F300u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A882A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB195Cu; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[17]); G[4] = 0x08CB195Cu; ctx.fpr[20] = float_at(rt, G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[13] = ctx.fpr[0]; ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08B6728Cu); ctx.fpr[12] = ctx.fpr[0]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; ctx.fpr[20] = f20; }
void func_08A8AF5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[2] = 1u; G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; G[16] = G[7]; if (G[6] == G[2]) { call_here(rt, ctx, 0x08A8AE70u); G[19] = word(rt, frame.at(4u)); G[4] = 0x08CB1C50u; if (G[19] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08A8A9BCu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A76AA0u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A94564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = G[6]; G[17] = G[4]; G[16] = G[7]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBE0E0u; G[4] = G[16]; G[5] = G[18]; put(rt, G[17], G[2]); put(rt, G[17] + 0x14u, 0u); put(rt, G[17] + 0x18u, G[18]); put(rt, G[17] + 0x1Cu, G[18]); put(rt, G[17] + 0x20u, G[16]); if (G[18] != 0u) { call_here(rt, ctx, 0x08B35840u); G[4] = G[2]; G[5] = G[19]; G[6] = G[18]; put(rt, G[17] + 0x14u, G[2]); if (G[19] != 0u) tail = 0x08B79A88u; else { G[4] = G[2]; G[5] = 0u; tail = 0x08B36018u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail != 0u) jump(ctx, tail); }
// 0x08AA2178 (a0 = the target handle, a1 = a holder whose word +0 is an object; v0 = a0): the holder's object (null: 0x08A5BB7C(0x08CB2B50))
// has its virtual +0x5C called with (sp + 4, object), a 0x18-byte value is made with 0x08A5BC20(0x18, 4), set up with 0x08A76ACC, given the
// vtable 0x08CB6B88 and 0x08A6972C(value + 0x14, sp + 4); 0x08A76AB4(sp + 8, sp) takes it as the word at sp, 0x08A76ABC(a0, sp + 8) uses it,
// then 0x08A5B9EC(sp + 8) and 0x08A69D68(sp + 4) release the temporaries.
void func_08AA2178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x20u}, {16u, 0x10u}});
    ctx.gpr[19] = self;
    ctx.gpr[18] = frame.at(0x4u);
    ctx.gpr[16] = word(rt, holder);
    ctx.gpr[17] = frame.at(0x8u);
    if (ctx.gpr[16] == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
    call_indirect(rt, ctx, word(rt, word(rt, ctx.gpr[16]) + 0x5Cu), {frame.at(0x4u), ctx.gpr[16]});
    const u32 made = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 0x4u});
    ctx.gpr[16] = made;
    call_set(rt, ctx, 0x08A76ACCu, {made});
    put(rt, made, 0x08CB6B88u);
    call_set(rt, ctx, 0x08A6972Cu, {made + 0x14u, frame.at(0x4u)});
    put(rt, frame.at(0u), made);
    call_set(rt, ctx, 0x08A76AB4u, {frame.at(0x8u), frame.at(0u)});
    call_set(rt, ctx, 0x08A76ABCu, {self, frame.at(0x8u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
    call_set(rt, ctx, 0x08A69D68u, {frame.at(0x4u)});
    ctx.gpr[2] = self;
}
void func_08ACE898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[4] + 0x164u; G[17] = G[4]; for (;;) { G[4] = G[20]; call_here(rt, ctx, 0x08B344E0u); G[2] = load8(G[17] + 0x305u); G[3] = load8(G[17] + 0x306u); G[4] = load8(G[17] + 0x304u); G[19] = 1u; G[16] = G[3] & 0xFFu; G[18] = G[4] & 0xFFu; if (G[2] == 0u) G[16] = 1u; else { G[4] = G[17] + 0x1C0u; G[19] = 1u; if (G[16] == 0u) { call_here(rt, ctx, 0x08C7ADA8u); G[19] = G[2] < 1u ? 1u : 0u; } } G[4] = G[20]; call_here(rt, ctx, 0x08B3457Cu); G[4] = 0x1388u; if (G[16] != 0u) { G[4] = G[17]; break; } if (G[19] == 0u && G[18] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08ACE7A8u); } else call_here(rt, ctx, 0x08B2E2B8u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08ACE768u); }
void func_08ADBA04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[5] = 0x08C90DECu; GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08ADB278u); G[16] = G[2]; G[5] = 0u; G[4] = G[17]; if (G[2] != 0u) { G[2] = 1u; store8(G[16] + 0x10u, G[2]); call_here(rt, ctx, 0x08ADF910u); G[4] = G[17]; G[5] = 1u; call_here(rt, ctx, 0x08ADC27Cu); call_here(rt, ctx, 0x08AEB808u); G[5] = word(rt, G[16]); G[6] = 0x08D40000u; G[4] = G[16]; put(rt, G[16] + 0xCu, 0u); G[7] = 0x08D40644u; if (G[5] != G[16]) { G[2] = word(rt, G[16] + 4u); put(rt, G[5] + 4u, G[2]); G[3] = word(rt, G[16] + 4u); put(rt, G[16] + 4u, G[16]); put(rt, G[3], G[5]); put(rt, G[16], G[16]); } G[2] = word(rt, 0x08D40644u); put(rt, G[16] + 4u, G[7]); put(rt, G[2] + 4u, G[16]); G[3] = word(rt, G[16] + 4u); put(rt, G[16], G[2]); put(rt, G[3], G[16]); G[16] = word(rt, G[16] + 0x70u); call_here(rt, ctx, 0x08ADD674u); call_here(rt, ctx, 0x08AEB82Cu); G[4] = 1u; if (G[16] != 0u) call_here(rt, ctx, 0x08AE2088u); } } G[16] = s0; G[17] = s1; }
void func_08ADBD84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t fp = G[30]; { GuestFrame frame(ctx, 0x30u); G[30] = G[29]; G[20] = G[4]; G[18] = 0u; call_here(rt, ctx, 0x08AEB808u); G[3] = 0x08D40000u; G[2] = word(rt, 0x08D40630u); G[2] = ((G[2] << 2) + 0xFu) & 0xFFFFFFF0u; G[29] -= G[2]; G[4] = G[29]; call_here(rt, ctx, 0x08ADB39Cu); G[19] = G[2]; call_here(rt, ctx, 0x08AEB82Cu); G[16] = G[29]; G[2] = 0u; if (static_cast<std::int32_t>(G[19]) > 0) { G[17] = word(rt, G[16]); for (;;) { G[18] += 1u; G[5] = G[20]; G[2] = word(rt, G[17] + 0x18u); G[16] += 4u; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B35FD8u); if (G[2] == 0u) { G[2] = word(rt, G[17] + 8u); break; } } G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; if (G[2] == 0u) { G[2] = 0u; break; } G[17] = word(rt, G[16]); } } G[29] = G[30]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[30] = fp; }
void func_08AE0830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[5]; G[5] = 0x08C91198u; G[19] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x08ADDCD4u); G[16] = G[2]; if (G[2] != 0u) { G[2] = sext(load16(G[2] + 0x22u), 16); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08ADA528u); G[2] = 0xFFFFFFFFu; store16(G[16] + 0x22u, G[2]); } G[4] = G[18]; G[5] = G[17]; G[6] = G[19]; if (static_cast<std::int32_t>(G[17]) > 0) { call_here(rt, ctx, 0x08ADA488u); G[3] = sext(G[2], 16); store16(G[16] + 0x22u, G[2]); if (static_cast<std::int32_t>(G[3]) >= 0) { G[2] = word(rt, G[16] + 0x90u); G[4] = G[16]; G[5] = frame.at(0u); G[2] = word(rt, G[2] + 0x1Cu); G[6] = frame.at(4u); if (G[2] != 0u) { call_here(rt, ctx, G[2]); G[5] = word(rt, frame.at(0u)); G[6] = word(rt, frame.at(4u)); G[4] = sext(load16(G[16] + 0x22u), 16); call_here(rt, ctx, 0x08ADA644u); } } } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AE4568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08D40000u; G[18] = G[5]; G[17] = 0u; G[6] = word(rt, 0x08D40938u); G[3] = word(rt, G[4] + 0x10u); G[2] = word(rt, G[6] + 8u); G[4] = word(rt, G[3] + 0x10u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] == 0u) G[17] = G[6]; G[19] = sext(load16(G[4] + 0x12u), 16); while (G[17] != 0u) { G[2] = word(rt, G[17] + 0x10u); G[3] = sext(load16(G[2] + 0x12u), 16); if (G[3] == G[19]) { G[3] = word(rt, G[17] + 0x18u); G[16] = 0u; G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] == 0u) G[16] = G[3]; while (G[16] != 0u) { G[4] = sext(load16(G[16] + 0x1Au), 16); G[5] = G[18]; call_here(rt, ctx, 0x08AE85E8u); G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] != 0u) G[3] = 0u; G[16] = G[3]; } } G[3] = word(rt, G[17] + 4u); G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] != 0u) G[3] = 0u; G[17] = G[3]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AE86F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[6] = 0u; G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] == 0u) G[6] = G[3]; ctx.fpr[20] = ctx.fpr[12]; while (G[6] != 0u) { ctx.fpr[0] = float_at(rt, G[6] + 0x1Cu); G[3] = word(rt, G[6] + 4u); ctx.fpr[1] = float_at(rt, G[6] + 0x20u); ctx.fpr[5] = ctx.fpr[0] + ctx.fpr[20]; G[2] = word(rt, G[3] + 8u); G[16] = 0u; G[4] = G[6]; const bool done = ctx.fpr[1] < ctx.fpr[5]; G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] == 0u) G[16] = G[3]; put_float(rt, G[6] + 0x1Cu, ctx.fpr[5]); if (done) call_here(rt, ctx, 0x08AE6DCCu); else { G[2] = sext(load16(G[6] + 0x18u), 16); ctx.fpr[4] = float_at(rt, G[6] + 0x24u); G[5] = sext(load16(G[6] + 0x14u), 16); ctx.fpr[1] = std::bit_cast<float>(G[2]); const std::uint32_t lo = G[2]; G[2] = sext(load16(G[6] + 0x16u), 16); G[4] = word(rt, G[6] + 0x10u); ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(lo)); ctx.fpr[3] = std::bit_cast<float>(G[2]); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[2])); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[2]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[5]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[4]); ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[0]; G[6] = trunc_w_s(ctx.fpr[2]); ctx.fpr[1] = std::bit_cast<float>(G[6]); call_here(rt, ctx, 0x08AE6920u); } G[6] = G[16]; } } G[16] = s0; ctx.fpr[20] = f20; }
void func_08AF7148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = load8(G[4] + 0x17u); G[8] = G[4]; if (G[2] != 0u) { G[2] = load16(G[4] + 0xCu); G[3] = word(rt, G[4] + 8u); ctx.fpr[1] = float_at(rt, G[4] + 0x10u); G[2] <<= 3; G[3] += G[2]; ctx.fpr[0] = float_at(rt, G[3]); ctx.fpr[0] = std::fabs(ctx.fpr[0]); ctx.fpr[1] = ctx.fpr[1] / ctx.fpr[0]; G[1] = 0x43800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[4] = load16(G[4] + 2u); G[2] = 0x100u; G[6] = word(rt, G[3] + 4u); G[5] = word(rt, G[5] + 4u); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); G[7] = trunc_w_s(ctx.fpr[1]); ctx.fpr[1] = std::bit_cast<float>(G[7]); G[11] = G[2] - G[7]; if (static_cast<std::int32_t>(G[4]) > 0) { G[10] = 0x00FF00FFu; G[12] = 0xFF00FF00u; G[9] = 0u; do { G[3] = word(rt, G[6]); G[9] += 1u; G[6] += 4u; G[2] = G[3] & G[10]; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[7])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } { const std::uint64_t acc = ((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[11])) * static_cast<std::int32_t>(G[2])); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(acc >> 32); } G[3] = (G[3] >> 8) & G[10]; G[4] = ctx.lo; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[7])) * static_cast<std::int32_t>(G[3]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } { const std::uint64_t acc = ((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[11])) * static_cast<std::int32_t>(G[3])); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(acc >> 32); } G[4] = (G[4] >> 8) & G[10]; G[2] = ctx.lo; G[2] &= G[12]; G[2] |= G[4]; put(rt, G[5], G[2]); G[2] = load16(G[8] + 2u); G[2] = static_cast<std::int32_t>(G[9]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[5] += 4u; } while (G[2] != 0u); } store8(G[8] + 0x17u, 0u); } }
void func_08B2FA04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0xA0u); G[19] = G[4] + 0x8FCu; G[16] = G[4]; G[4] = G[19]; G[18] = G[5]; G[17] = G[16] + 0x9D0u; call_here(rt, ctx, 0x08B344E0u); G[7] = 1u; G[4] = 0x10u; G[6] = G[16] + 0x9B8u; for (;;) { G[2] = word(rt, G[16] + 0x9C0u); G[3] = word(rt, G[16] + 0x9C4u); G[2] |= G[3]; G[16] += 0x98u; if (G[2] == 0u) { G[2] = (load8(G[18]) | (load8(G[18] + 1u) << 8) | (load8(G[18] + 2u) << 16) | (load8(G[18] + 3u) << 24)); G[4] = G[18]; G[5] = frame.at(0u); put(rt, G[6] + 8u, G[2]); G[3] = load8(G[18] + 4u); store8(G[6] + 0xCu, G[3]); G[2] = load8(G[18] + 5u); put(rt, G[6] + 0x10u, G[7]); store8(G[6] + 0xDu, G[2]); call_here(rt, ctx, 0x08C7AF00u); if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[17]; G[5] = frame.at(0u); G[6] = 0x80u; call_here(rt, ctx, 0x08B7C830u); } break; } G[7] += 1u; G[6] += 0x98u; G[17] += 0x98u; if (G[7] == G[4]) break; } G[4] = G[19]; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B34270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[17] = G[5]; if (G[5] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08B34DA8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B34D40u); G[2] = 0x08D70000u; G[3] = word(rt, 0x08D69270u); G[4] = frame.at(0u); G[5] = 0x08CE0000u; G[3] += 1u; put(rt, 0x08CE0DA0u, G[3]); put(rt, 0x08D69270u, G[3]); call_here(rt, ctx, 0x08B34D80u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B34DA0u); } else { G[2] = 2u; if (G[5] == G[2] || static_cast<std::int32_t>(G[5]) < 0) call_here(rt, ctx, 0x08B34228u); } G[2] = 0x08D70000u; G[16] = word(rt, 0x08D77404u); while (G[16] != 0u) { G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; if (G[2] != 0u) { G[5] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); } G[16] = word(rt, G[16]); } G[2] = 0u; } G[16] = s0; G[17] = s1; }
void func_08B3E1A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[6]; G[19] = G[5]; G[16] = G[4]; G[2] = G[6]; if (G[6] != 0u) { G[18] = G[6]; G[7] = word(rt, G[16] + 0x28u); for (;;) { G[3] = word(rt, G[16] + 0x24u); G[3] -= G[7]; G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[18]) ? 1u : 0u; G[17] = G[18]; if (G[2] != 0u) { G[17] = G[3]; G[18] -= G[3]; } else G[18] = 0u; G[4] = word(rt, G[16] + 0x20u) + G[7]; G[5] = G[19]; G[6] = G[17]; call_here(rt, ctx, 0x08B79A88u); G[3] = word(rt, G[16] + 0x28u); G[2] = word(rt, G[16] + 0x24u); G[19] += G[17]; G[3] = G[17] + G[3]; G[4] = G[16]; put(rt, G[16] + 0x28u, G[3]); if (G[3] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x14u); call_here(rt, ctx, G[2]); if (static_cast<std::int32_t>(G[2]) < 0) break; } if (G[18] == 0u) { G[2] = G[20]; break; } G[7] = word(rt, G[16] + 0x28u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B3F144(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[6] = word(rt, G[4] + 0x24u); G[18] = G[5]; G[17] = 0u; bool found = false; if (G[6] != 0u) { G[2] = load8(G[4] + 0x20u); G[7] = 0u; G[5] = G[4]; G[3] = 0u; if (G[2] != 0u) found = true; else { for (;;) { G[3] += 1u; if (G[3] == G[6]) break; G[2] = load8(G[5] + 0x21u); G[5] += 1u; if (G[2] != 0u) { G[7] = G[3]; found = static_cast<std::int32_t>(G[3]) >= 0; break; } } } } if (found) { G[2] = (G[7] << 2) + G[4]; G[16] = word(rt, G[2]); G[17] = 0u; if (G[16] != 0u) { G[17] = word(rt, G[16]); for (;;) { G[5] = G[18]; G[4] = G[17] + 0x12u; call_here(rt, ctx, 0x08B3F9E0u); if (G[2] != 0u) break; G[16] = word(rt, G[16] + 8u); if (G[16] == 0u) { G[17] = 0u; break; } G[17] = word(rt, G[16]); } } } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B415E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x12Cu; G[16] = G[4] + 0x454u; G[4] = G[17]; G[18] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[6] = word(rt, G[16] + 0x480u); G[3] = G[16]; bool got = false; if (G[6] != 0u) { G[4] = G[16]; G[5] = 0u; for (;;) { G[2] = load8(G[3] + 0x400u); G[3] += 1u; if (G[2] != 0u) { G[2] = word(rt, G[4] + 0x200u); if (G[18] == G[2]) { G[2] = G[5] << 2; if (static_cast<std::int32_t>(G[5]) >= 0) { G[2] = word(rt, G[2] + G[16]); if (G[2] != 0u) { G[2] = word(rt, G[2]); G[4] = G[17]; if (G[2] != 0u) got = true; } } break; } } G[5] += 1u; G[4] += 4u; if (G[6] == G[5]) break; } } G[4] = G[17]; if (got) { G[16] = word(rt, G[2] + 4u); call_here(rt, ctx, 0x08B3457Cu); } else { call_here(rt, ctx, 0x08B3457Cu); G[16] = 0u; } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B4655C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = 0x08D70000u; call_here(rt, ctx, 0x08B47C50u); G[4] = 0x08D69170u; G[3] = 0u; if (G[2] != 0u) { G[16] = G[18] + 0x70u; call_here(rt, ctx, 0x08B31AB4u); G[4] = 0x08D69170u; G[5] = G[16]; G[6] = 6u; if (G[2] != 0u) { store8(G[18] + 0x70u, 0u); store8(G[16] + 1u, 0u); store8(G[16] + 2u, 0u); store8(G[16] + 3u, 0u); store8(G[16] + 4u, 0u); store8(G[16] + 5u, 0u); call_here(rt, ctx, 0x08B31C14u); G[4] = G[18]; if (G[2] != 0u) { G[2] = (load8(G[16]) | (load8(G[16] + 1u) << 8) | (load8(G[16] + 2u) << 16) | (load8(G[16] + 3u) << 24)); G[6] = load8(G[16] + 5u); G[3] = load8(G[16] + 4u); G[5] = word(rt, G[18]); G[9] = 0u; put(rt, frame.at(4u), G[9]); put(rt, frame.at(0u), G[2]); store8(frame.at(4u), G[3]); store8(frame.at(5u), G[6]); G[2] = word(rt, G[5] + 0x38u); G[6] = word(rt, frame.at(0u)); G[7] = word(rt, frame.at(4u)); call_here(rt, ctx, G[2]); G[2] = 1u; G[3] = 1u; store8(G[18] + 0x8Cu, G[2]); } else G[3] = 0u; } else G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B47708(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[6]; G[18] = G[4]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x14u); G[17] = G[5]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[18] + 0x30u); bool hit = false; while (G[3] != 0u) { G[16] = word(rt, G[3]); G[2] = word(rt, G[16]); if (G[17] == G[2]) { hit = true; break; } G[3] = word(rt, G[3] + 8u); } if (hit) { G[4] = G[19]; if (G[19] != 0u) { G[5] = G[16] + 4u; call_here(rt, ctx, 0x08B3F7CCu); } if (G[20] != 0u) { G[4] = G[20]; G[5] = G[16] + 0x1Au; call_here(rt, ctx, 0x08B3F7CCu); } } G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x18u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[2] = hit ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B773C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[2] = G[5] + 4u; G[19] = G[4]; G[18] = G[6]; G[17] = G[5]; G[3] = word(rt, G[5] + 4u); G[4] = G[2] - G[3]; call_here(rt, ctx, 0x08B75F68u); G[16] = G[2] & 0xFFu; G[4] = G[16]; G[5] = G[19]; call_here(rt, ctx, 0x08B75EDCu); G[5] = G[2]; G[6] = G[17] + 8u; G[7] = frame.at(0u); G[4] = G[16]; call_here(rt, ctx, 0x08B75DA0u); G[3] = word(rt, G[18] + 4u); G[4] = G[18] + 4u; G[4] -= G[3]; call_here(rt, ctx, 0x08B75F68u); G[16] = G[2] & 0xFFu; G[5] = G[19]; G[4] = G[16]; call_here(rt, ctx, 0x08B75EDCu); G[5] = G[2]; G[4] = G[16]; G[6] = G[18] + 8u; G[7] = frame.at(4u); call_here(rt, ctx, 0x08B75DA0u); G[5] = word(rt, frame.at(0u)); G[4] = word(rt, frame.at(4u)); G[2] = G[4] < G[5] ? 1u : 0u; G[3] = 1u; if (G[2] == 0u) { G[2] = G[5] < G[4] ? 1u : 0u; G[3] = 0xFFFFFFFFu; if (G[2] == 0u) G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B77D5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; const std::uint32_t fp = G[30]; { GuestFrame frame(ctx, 0x30u); G[23] = G[4]; call_here(rt, ctx, 0x08B79E68u); G[20] = word(rt, G[2] + 0x148u); if (G[20] != 0u) { G[30] = 1u; while (G[20] != 0u) { G[22] = word(rt, G[20] + 4u); G[4] = G[22] - 1u; G[21] = G[20] + 0x88u; if (static_cast<std::int32_t>(G[4]) >= 0) { G[3] = G[4] << 2; G[2] = G[20] + G[3]; G[17] = G[2] + 8u; G[18] = G[21] + G[3]; G[16] = G[30] << (G[4] & 31u); G[19] = 0u; for (;;) { G[2] = word(rt, G[21] + 0x80u) & G[16]; const bool arg = G[2] != 0u; G[2] = word(rt, G[17]); if (arg) { G[5] = word(rt, G[18]); G[4] = G[23]; G[19] += 1u; call_here(rt, ctx, G[2]); G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[17] -= 4u; G[18] -= 4u; if (G[19] == G[22]) break; } else { G[19] += 1u; G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); call_here(rt, ctx, G[2]); G[17] -= 4u; G[18] -= 4u; if (G[19] == G[22]) break; } } } G[20] = word(rt, G[20]); } } G[4] = G[23]; call_here(rt, ctx, 0x08B77654u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; G[30] = fp; }
void func_08BA61DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[6] = 0u; G[17] = G[5]; G[5] = frame.at(0u); G[16] = G[4]; G[3] = word(rt, G[4] + 8u); G[2] = sext(load16(G[3] + 0x7Au), 16); G[4] = frame.at(0u); G[1] = 0x3F800000u; if (static_cast<std::int32_t>(G[2]) > 0) { G[4] = G[3]; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0xCu), ctx.fpr[0]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); call_here(rt, ctx, 0x088854DCu); G[4] = frame.at(0u); G[5] = word(rt, G[16] + 8u); G[6] = frame.at(0u); } else { G[7] = word(rt, G[16] + 0x10u); G[5] = word(rt, G[16] + 0xCu); G[6] = frame.at(0u); G[2] = word(rt, G[7] + 0x30u); G[3] = G[2] + 4u; ctx.fpr[0] = float_at(rt, G[3] + 8u); ctx.fpr[1] = float_at(rt, G[2] + 4u); ctx.fpr[2] = float_at(rt, G[3] + 4u); put_float(rt, frame.at(8u), ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0u), ctx.fpr[1]); put_float(rt, frame.at(4u), ctx.fpr[2]); put_float(rt, frame.at(0xCu), ctx.fpr[0]); } call_here(rt, ctx, 0x08B4A774u); ctx.fpr[2] = float_at(rt, frame.at(4u)); ctx.fpr[1] = float_at(rt, frame.at(8u)); ctx.fpr[0] = float_at(rt, frame.at(0u)); put_float(rt, G[17] + 4u, ctx.fpr[2]); put_float(rt, G[17], ctx.fpr[0]); put_float(rt, G[17] + 8u, ctx.fpr[1]); } G[16] = s0; G[17] = s1; }
void func_08BA8AA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC18E0u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x1Cu); put(rt, G[4], G[2]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[4] = word(rt, G[17] + 8u); G[5] = word(rt, G[17] + 0xCu); G[6] = frame.at(0u); call_here(rt, ctx, 0x08B8E5D8u); G[4] = word(rt, G[17] + 8u); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = 0x08CBF518u; put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; }
// 0x08BDB7D4: the partition step of a quicksort over 8-byte records (key at +4, value at +0) with the pivot
// (key a2, value a3): advance a0 while its record sorts before the pivot (key, then value), pull a1 back one record
// while the pivot sorts before that record, swap the two records and repeat until a0 >= a1; v0 = a0.
void func_08BDB7D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 pivot_value = ctx.gpr[6];
    const u32 pivot_key = ctx.gpr[7];
    u32 first = ctx.gpr[4];
    u32 last = ctx.gpr[5];
    for (;;) {
        u32 first_key = 0u;
        u32 first_value = 0u;
        for (;;) {
            first_key = word(rt, first + 4u);
            first_value = word(rt, first);
            if (static_cast<s32>(first_key) < static_cast<s32>(pivot_key)) {
                first += 8u;
                continue;
            }
            if (first_key == pivot_key && first_value < pivot_value) {
                first += 8u;
                continue;
            }
            last -= 8u;
            break;
        }
        u32 last_key = 0u;
        u32 last_value = 0u;
        for (;;) {
            last_key = word(rt, last + 4u);
            last_value = word(rt, last);
            if (static_cast<s32>(pivot_key) < static_cast<s32>(last_key)) {
                last -= 8u;
                continue;
            }
            if (pivot_key == last_key && pivot_value < last_value) {
                last -= 8u;
                continue;
            }
            break;
        }
        if (first >= last) break;
        put(rt, first, last_value);
        put(rt, first + 4u, last_key);
        first += 8u;
        put(rt, last, first_value);
        put(rt, last + 4u, first_key);
    }
    ctx.gpr[2] = first;
}
// 0x08BDFA4C: copies (*(a0 + 4) - a2) >> 4 records of 16 bytes from a2 up to a1, each record's leading halfword
// copied with 0x08BDF848(dest + 4, source + 4), then finishes with 0x08BDDC68(dest, *(a0 + 4), sp); *(a0 + 4) drops by
// (a2 - a1) & ~0xF and v0 = a1.
void func_08BDFA4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[23] = G[4] + 4u; G[22] = G[6]; G[21] = G[5]; G[20] = G[4]; G[2] = word(rt, G[4] + 4u) - G[6]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 4); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[2] = load16(G[16]); G[4] = G[17] + 4u; G[5] = G[16] + 4u; store16(G[17], G[2]); G[18] += 1u; call_here(rt, ctx, 0x08BDF848u); G[16] += 0x10u; G[17] += 0x10u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08BDDC68u); G[3] = word(rt, G[20] + 4u); G[2] = (G[22] - G[21]) & 0xFFFFFFF0u; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
// 0x08C5B784: writes a1 into the buffer that ends at a0, back to front, and returns how many characters it wrote.
// The base comes from a3 & 0x4A: 0x40 is octal (digits from a2 + 4, three bits at a time), 8 is hexadecimal (digits
// from a2 + 4, or a2 + 0x14 when a3 has bit 14, four bits at a time), anything else decimal (digits from a2 + 4,
// divided by ten through 0xCCCCCCCD).
void func_08C5B784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 buffer = ctx.gpr[4];
    u32 value = ctx.gpr[5];
    const u32 table = ctx.gpr[6];
    const u32 flags = ctx.gpr[7];
    const u32 base = flags & 0x4Au;
    u32 cursor = buffer;
    if (base == 0x40u) {
        do {
            const u32 digit = value & 7u;
            cursor -= 1u;
            store8(cursor, load8(table + 4u + digit));
            value >>= 3;
        } while (value != 0u);
    } else if (base == 8u) {
        const u32 offset = (flags & 0x4000u) == 0u ? 4u : 0x14u;
        do {
            const u32 digit = value & 0xFu;
            cursor -= 1u;
            store8(cursor, load8(table + offset + digit));
            value >>= 4;
        } while (value != 0u);
    } else {
        do {
            const std::uint64_t product = static_cast<std::uint64_t>(value) * 0xCCCCCCCDu;
            const u32 quotient = static_cast<u32>(product >> 32) >> 3;
            const u32 digit = value - quotient * 10u;
            cursor -= 1u;
            store8(cursor, load8(table + 4u + digit));
            value = quotient;
        } while (value != 0u);
    }
    ctx.gpr[2] = buffer - cursor;
}
// 0x08C6D18C: masks the +0xC flag word of a3 to (flags & ~0x4A) | 8, passes the 8-byte values at a1 and a2 to
// 0x08C6C56C(a0, sp + 0x14, sp + 0xC) through the frame, restores the flag word and leaves the call's 8-byte result in
// v0/v1 and at sp + 0x14..0x24; when bit 2 of *t0 is clear, the word at sp is copied to *t1.
void func_08C6D18C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x50u); G[2] = 0xFFFFFFB5u; G[19] = G[9]; G[9] = frame.at(0u); G[17] = G[8]; G[16] = G[7]; G[18] = word(rt, G[7] + 0xCu); G[12] = word(rt, G[6]); G[11] = word(rt, G[5] + 4u); G[3] = word(rt, G[5]); G[10] = word(rt, G[6] + 4u); G[2] = G[18] & G[2]; G[2] |= 8u; put(rt, G[7] + 0xCu, G[2]); G[5] = frame.at(0x14u); G[6] = frame.at(0xCu); put(rt, frame.at(0x18u), G[11]); put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x10u), G[10]); put(rt, frame.at(0xCu), G[12]); call_here(rt, ctx, 0x08C6C56Cu); G[20] = G[2]; G[4] = word(rt, G[17]); put(rt, G[16] + 0xCu, G[18]); G[21] = G[3]; G[4] &= 4u; put(rt, frame.at(0x14u), G[2]); put(rt, frame.at(0x18u), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); if (G[4] == 0u) { G[2] = word(rt, frame.at(0u)); put(rt, G[19], G[2]); } G[2] = G[20]; G[3] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// 0x08C765E8: a string range constructor: an empty range gives the shared empty representation + 0xC; otherwise
// 0x08C74398(length, 0) makes room, the bytes are copied (0x08B79A88 for more than one, a single byte store for one),
// the length goes at +0, zero at +8 and the terminator byte at 0x08CDBE28 after the last character; v0 = the characters.
void func_08C765E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 4u}, {16u, 0u}, {18u, 8u}, {31u, 0x10u}, {19u, 0xCu}});
    const u32 length = end - begin;
    if (begin == end) {
        ctx.gpr[2] = 0x08D77498u + 0xCu;
        return;
    }
    const u32 storage = call_set(rt, ctx, 0x08C74398u, {length, 0u});
    const u32 chars = storage + 0xCu;
    if (length == 1u) store8(chars, load8(begin));
    else call_set(rt, ctx, 0x08B79A88u, {chars, begin, length});
    put(rt, storage, length);
    put(rt, storage + 8u, 0u);
    store8(chars + length, load8(0x08CDBE28u));
    ctx.gpr[2] = chars;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_216
} // namespace gt::game

#define HOT216(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_216::name, gt::ReturnKind::kind)
HOT216(0x08826440u, func_08826440, Word);
HOT216(0x08826D9Cu, func_08826D9C, Word);
HOT216(0x08979240u, func_08979240, Word);
HOT216(0x089800E8u, func_089800E8, Word);
HOT216(0x089E3EA4u, func_089E3EA4, Word);
HOT216(0x08C0888Cu, func_08C0888C, Word);
HOT216(0x088267D0u, func_088267D0, Word);
HOT216(0x088274C0u, func_088274C0, Word);
HOT216(0x0882758Cu, func_0882758C, Word);
HOT216(0x089D11E4u, func_089D11E4, Word);
HOT216(0x089D12B0u, func_089D12B0, Word);
HOT216(0x089D137Cu, func_089D137C, Word);
HOT216(0x089D1448u, func_089D1448, Word);
HOT216(0x089D1514u, func_089D1514, Word);
HOT216(0x089E9B94u, func_089E9B94, Word);
HOT216(0x089E9C60u, func_089E9C60, Word);
HOT216(0x089E9D2Cu, func_089E9D2C, Word);
HOT216(0x089E9DF8u, func_089E9DF8, Word);
HOT216(0x089E9EC4u, func_089E9EC4, Word);
HOT216(0x089801B4u, func_089801B4, Word);
HOT216(0x089E3F70u, func_089E3F70, Word);
HOT216(0x08C10424u, func_08C10424, Word);
HOT216(0x08C3A274u, func_08C3A274, Word);
HOT216(0x0881AB64u, func_0881AB64, Word);
// HOT216(0x08850684u, func_08850684, Word);  // no comparable synthetic case yet
HOT216(0x08857FC4u, func_08857FC4, Word);
HOT216(0x08873194u, func_08873194, Word);
HOT216(0x08877658u, func_08877658, Word);
HOT216(0x088780E8u, func_088780E8, Word);
HOT216(0x08878C78u, func_08878C78, Word);
HOT216(0x08879410u, func_08879410, Word);
// HOT216(0x0888BF70u, func_0888BF70, Word);  // no comparable synthetic case yet
HOT216(0x08891A74u, func_08891A74, Word);
HOT216(0x08891C5Cu, func_08891C5C, Word);
HOT216(0x088A1CB8u, func_088A1CB8, Word);
// HOT216(0x088A3070u, func_088A3070, Word);  // no comparable synthetic case yet
// HOT216(0x088BF760u, func_088BF760, Word);  // no comparable synthetic case yet
// HOT216(0x088C066Cu, func_088C066C, Word);  // no comparable synthetic case yet
HOT216(0x088DB810u, func_088DB810, Word);
HOT216(0x088F6518u, func_088F6518, Word);
HOT216(0x08917B60u, func_08917B60, Word);
HOT216(0x089282E0u, func_089282E0, Word);
HOT216(0x089310A0u, func_089310A0, Word);
HOT216(0x08934F78u, func_08934F78, Word);
HOT216(0x089418ACu, func_089418AC, Word);
HOT216(0x08950314u, func_08950314, Word);
HOT216(0x089513D8u, func_089513D8, Word);
HOT216(0x089762F4u, func_089762F4, Word);
HOT216(0x089B48E0u, func_089B48E0, Word);
HOT216(0x089C0094u, func_089C0094, Word);
HOT216(0x08A074C0u, func_08A074C0, Word);
HOT216(0x08A21D5Cu, func_08A21D5C, Word);
HOT216(0x08A4C1E0u, func_08A4C1E0, Word);
// HOT216(0x08A50AC0u, func_08A50AC0, Word);  // no comparable synthetic case yet
HOT216(0x08A6B920u, func_08A6B920, Word);
// HOT216(0x08A79354u, func_08A79354, Word);  // no comparable synthetic case yet
// HOT216(0x08A7D418u, func_08A7D418, Word);  // no comparable synthetic case yet
HOT216(0x08A80BECu, func_08A80BEC, Word);
// HOT216(0x08A83758u, func_08A83758, Word);  // no comparable synthetic case yet
// HOT216(0x08A882A0u, func_08A882A0, Word);  // no comparable synthetic case yet
HOT216(0x08A8AF5Cu, func_08A8AF5C, Word);
HOT216(0x08A94564u, func_08A94564, Word);
HOT216(0x08AA2178u, func_08AA2178, Word);
HOT216(0x08ACE898u, func_08ACE898, Word);
HOT216(0x08ADBA04u, func_08ADBA04, Word);
HOT216(0x08ADBD84u, func_08ADBD84, Word);
HOT216(0x08AE0830u, func_08AE0830, Word);
HOT216(0x08AE4568u, func_08AE4568, Word);
HOT216(0x08AE86F8u, func_08AE86F8, Word);
HOT216(0x08AF7148u, func_08AF7148, Word);
HOT216(0x08B2FA04u, func_08B2FA04, Word);
HOT216(0x08B34270u, func_08B34270, Word);
HOT216(0x08B3E1A8u, func_08B3E1A8, Word);
HOT216(0x08B3F144u, func_08B3F144, Word);
HOT216(0x08B415E4u, func_08B415E4, Word);
HOT216(0x08B4655Cu, func_08B4655C, Word);
// HOT216(0x08B47708u, func_08B47708, Word);  // no comparable synthetic case yet
HOT216(0x08B773C0u, func_08B773C0, Word);
// HOT216(0x08B77D5Cu, func_08B77D5C, Word);  // no comparable synthetic case yet
// HOT216(0x08BA61DCu, func_08BA61DC, Word);  // no comparable synthetic case yet
// HOT216(0x08BA8AA8u, func_08BA8AA8, Word);  // no comparable synthetic case yet
HOT216(0x08BDB7D4u, func_08BDB7D4, Word);
// HOT216(0x08BDFA4Cu, func_08BDFA4C, Word);  // no comparable synthetic case yet
HOT216(0x08C5B784u, func_08C5B784, Word);
// HOT216(0x08C6D18Cu, func_08C6D18C, DoubleWord);  // no comparable synthetic case yet
HOT216(0x08C765E8u, func_08C765E8, Word);
