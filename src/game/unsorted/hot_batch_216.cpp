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
// func_08C0888C with other constants:
void func_08BEAFC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
// func_08BEAFC0 with other constants:
void func_08B8CCF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08BF06B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08BFBD4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08C075FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08C0BE00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08C14168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08BF2584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08BFC4F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08C00544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08C03B28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08C05858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08C0A0EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08C10578(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
void func_08C13380(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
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
// 0x089E3F70: the entry of 0x089E3EA4 with its own target (0x089E0270): the same stream-vector read and call.
void func_089E3F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_stream_vector(rt, ctx, 0x089E0270u); }
// 0x08C10424: a copy of 0x08C0888C (member-function pair, float result), identical code at another address.
void func_08C10424(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
// 0x08C3A274: a copy of 0x08C0888C (member-function pair, float result), identical code at another address.
void func_08C3A274(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_member_float(rt, ctx); }
// 0x0881AB64: a table of 4-byte entries (halfword key at +0, byte at +2) of up to 100 entries, ended by a zero key. Finds the last entry
// whose key is a2 (low 16 bits) and whose byte equals a4's low byte (t0). When one is found, the entries after it move down one and the
// last slot is cleared; the result is 1. Not found: 0.
void func_0881AB64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[6] & 0xFFFFu;
    const u32 tag = ctx.gpr[8] & 0xFFu;
    const u32 table = ctx.gpr[5];
    u32 entry = table;
    s32 found = -1;
    u32 index = 0u;
    u32 last = 0x64u;
    for (;;) {
        const u32 entry_key = load16(entry);
        if (entry_key == key && (load8(entry + 2u) ^ tag) == 0u) found = static_cast<s32>(index);
        entry += 4u;
        if (entry_key == 0u) {
            last = index - 1u;
            break;
        }
        index += 1u;
        if (index == 0x64u) {
            last = 0x63u;
            break;
        }
    }
    u32 result = 0u;
    if (found >= 0) {
        const s32 after = static_cast<s32>(last + 1u);
        if (found < after) {
            u32 source = table + (static_cast<u32>(found) << 2);
            u32 dest = source;
            const u32 count = static_cast<u32>(after - found);
            for (u32 k = 0u; k < count; ++k) {
                const u32 next_key = load16(source + 4u);
                const u32 next_tag = load16(source + 6u);
                store16(dest, next_key);
                store16(dest + 2u, next_tag);
                source += 4u;
                dest += 4u;
            }
        }
        const u32 cleared = table + (last << 2);
        store8(cleared + 2u, 0u);
        store16(cleared, 0u);
        result = 1u;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// 0x08850684: fills the holder slot at sp+0 through 0x088547C4 and reads its object (0x08A5BB7C with text 0x08C9D3BC when it is
// null); 0x08854678, 0x088A6C68, 0x08B2B5E0, 0x088A748C and 0x08A44D9C take the results in turn; the holder is released
// with 0x08A5B9EC, and the target gets the text slot's word through 0x08A5BAD8 when it is not that slot.
void func_08850684(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[4]; G[4] = frame.at(0u); G[19] = frame.at(4u); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9D3BCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A6C68u); G[4] = G[2]; G[17] = G[2]; call_here(rt, ctx, 0x08B2B5E0u); G[18] = G[2]; G[5] = G[2]; G[4] = G[16]; G[6] = G[17]; call_here(rt, ctx, 0x088A748Cu); G[4] = G[19]; G[5] = G[18]; G[6] = G[17]; G[7] = 1u; call_here(rt, ctx, 0x08A44D9Cu); G[4] = G[20]; if (G[20] != G[19]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08857FC4: releases the holder at self+0x14 and stores a new one there. The new value is the one 0x088A79AC gives for the
// object 0x08B62344 gives (argument: the byte a1). When it is the holder already, nothing happens. Otherwise an old holder is
// released through its vtable slot 0, then the holder slot is set; when the global flag at 0x08D751E0 is clear, 0x08B6441C
// decides whether the static object at 0x08D751E8 is (re)created with 0x08CBF2D8 and 0x08B64494 is called.
void func_08857FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[4] = 8u; G[16] = G[5] & 0xFFu; call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[5] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x088A79ACu); G[5] = word(rt, G[18] + 0x14u); G[16] = G[18] + 0x14u; if (G[17] != G[5]) { G[4] = word(rt, G[16] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); call_here(rt, ctx, G[2]); put(rt, G[16] + 4u, 0u); put(rt, G[18] + 0x14u, 0u); } put(rt, G[18] + 0x14u, G[17]); G[3] = 0x08D70000u; G[2] = sext(load8(0x08D751E0u), 8); G[17] = 0x08D751E0u; bool init = false; if (G[2] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); G[3] = 0x08D70000u; init = G[2] != 0u; } if (!init) { G[2] = 0x08D70000u; G[18] = 0x08D751E8u; } else { G[18] = 0x08D751E8u; G[2] = 0x08CBF2D8u; put(rt, 0x08D751E8u, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x08B64494u); } put(rt, G[16] + 4u, G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08873194: sets bit 1 of the word at object+0x100 to a1's low bit (object = self's +0x5C). When a2 is set and points at a
// non-empty string, a2 goes through 0x08B35F60, then 0x08B945C4 takes the object at +0x104, a1 and that result. Otherwise a
// string is built into the slot at sp+4 by 0x08B958A8, and it is dropped: 0x08B60804 decrements its count, and 0x08B93554
// destroys it when the count is <= 0 (no drop when it is the empty string at 0x08D75298).
void func_08873194(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    const u32 source = ctx.gpr[6];
    const u32 empty_text = 0x08D75298u;
    const u32 object = word(rt, self + 0x5Cu);
    put(rt, object + 0x100u, ins(word(rt, object + 0x100u), flag, 1u));

    if (source != 0u && load8(source) != 0u) {
        ctx.gpr[4] = source;
        call_here(rt, ctx, 0x08B35F60u);
        ctx.gpr[4] = object + 0x104u;
        ctx.gpr[5] = source;
        ctx.gpr[6] = ctx.gpr[2];
        call_here(rt, ctx, 0x08B945C4u);
        return;
    }

    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = object + 0x104u;
    ctx.gpr[6] = source;
    put(rt, frame.at(4u), empty_text + 0xCu);
    call_here(rt, ctx, 0x08B958A8u);
    const u32 data = word(rt, frame.at(4u));
    ctx.gpr[2] = data;
    const u32 piece = data - 0xCu;
    if (piece == empty_text) return;
    ctx.gpr[4] = data - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    call_here(rt, ctx, 0x08B60804u);
    ctx.gpr[4] = piece;
    if (static_cast<s32>(ctx.gpr[2]) > 0) return;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08B93554u);
}
// 0x08877658: the string in frame +4 goes through 0x08AB85F0 and 0x088755E4 (self, the slot at +0x14, the string, 4); when the
// word at +0xC is at least 4, 0x088757B0 gives a piece whose three floats (+0x14, +0x1C, +0x20) go to 0x08AF4458, 0x08AF4468
// and 0x08AF4470. The string is then dropped (`drop_string_reference`, empty text 0x08D75298, destroy 0x08B93554).
void func_08877658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 text = frame.at(4u);
    ctx.gpr[4] = text;
    call_here(rt, ctx, 0x08AB85F0u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0x14u);
    ctx.gpr[6] = text;
    ctx.gpr[7] = 4u;
    call_here(rt, ctx, 0x088755E4u);
    ctx.gpr[2] = word(rt, frame.at(0xCu));
    ctx.gpr[5] = 0x08CA0074u;
    ctx.gpr[2] = static_cast<s32>(ctx.gpr[2]) < 4 ? 1u : 0u;
    ctx.gpr[4] = self;
    if (ctx.gpr[2] == 0u) {
        call_here(rt, ctx, 0x088757B0u);
        const u32 piece = ctx.gpr[2] + 0xCu;
        ctx.gpr[4] = piece;
        if (ctx.gpr[2] != 0u) {
            ctx.fpr[12] = float_at(rt, frame.at(0x14u));
            call_here(rt, ctx, 0x08AF4458u);
            ctx.fpr[12] = float_at(rt, frame.at(0x1Cu));
            ctx.gpr[4] = piece;
            call_here(rt, ctx, 0x08AF4468u);
            ctx.fpr[12] = float_at(rt, frame.at(0x20u));
            ctx.gpr[4] = piece;
            call_here(rt, ctx, 0x08AF4470u);
        }
    }
    const u32 data = word(rt, frame.at(4u));
    ctx.gpr[3] = data;
    ctx.gpr[2] = 0x08D75298u;
    drop_string_reference(rt, ctx, frame, data, 0x08D75298u, 0x08B93554u);
}
// 0x088780E8: the string in frame +4 goes through 0x08AB85F0 and 0x08AB856C; for a positive word at +0xC, 0x08A517A4 gives an
// index, and 0x088756F0 / 0x0886A9A0 / 0x0886F8AC are called while their results are non-zero. The string is then dropped
// (empty text 0x08D75298, count decrement 0x08B60804, destroy 0x08B93554 when the count is <= 0).
void func_088780E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 text = frame.at(4u);
    ctx.gpr[4] = text;
    call_here(rt, ctx, 0x08AB85F0u);
    ctx.gpr[4] = text;
    call_here(rt, ctx, 0x08AB856Cu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[2] = word(rt, frame.at(0xCu));
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        call_here(rt, ctx, 0x08A517A4u);
        const u32 index = ctx.gpr[2];
        if (static_cast<s32>(ctx.gpr[2]) >= 0) {
            ctx.gpr[5] = 0x08CA0084u;
            ctx.gpr[6] = 0x08CA0074u;
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x088756F0u);
            ctx.gpr[4] = ctx.gpr[2];
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[5] = 5u;
                call_here(rt, ctx, 0x0886A9A0u);
                ctx.gpr[4] = ctx.gpr[2];
                if (ctx.gpr[2] != 0u) {
                    ctx.gpr[5] = index;
                    call_here(rt, ctx, 0x0886F8ACu);
                }
            }
        }
    }
    const u32 data = word(rt, frame.at(4u));
    ctx.gpr[4] = data;
    ctx.gpr[2] = 0x08D75298u;
    const u32 representation = data - 0xCu;
    if (representation != 0x08D75298u) {
        ctx.gpr[4] = data - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = representation;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B93554u);
        }
    }
}
// 0x08878C78: the string in frame +4 goes through 0x08AB85F0 and 0x08AB856C, then 0x08B77BF4 and 0x08B71EC8 (with the
// second result). For a positive word at +0xC the float result is clamped to [0, 10] and passed (f12) with self's first word
// to 0x0886B0EC. The string is then dropped as in 0x088780E8.
void func_08878C78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 text = frame.at(4u);
    ctx.gpr[4] = text;
    call_here(rt, ctx, 0x08AB85F0u);
    ctx.gpr[4] = text;
    call_here(rt, ctx, 0x08AB856Cu);
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B77BF4u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    call_here(rt, ctx, 0x08B71EC8u);
    ctx.gpr[2] = word(rt, frame.at(0xCu));
    ctx.fpr[1] = 0.0f;
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        if (ctx.fpr[0] < ctx.fpr[1]) {
            ctx.fpr[0] = ctx.fpr[1];
        } else {
            ctx.gpr[1] = 0x41200000u;
            ctx.fpr[1] = std::bit_cast<float>(ctx.gpr[1]);
            if (ctx.fpr[1] < ctx.fpr[0]) ctx.fpr[0] = ctx.fpr[1];
        }
        ctx.fpr[12] = ctx.fpr[0];
        ctx.gpr[4] = word(rt, self);
        call_here(rt, ctx, 0x0886B0ECu);
    }
    const u32 data = word(rt, frame.at(4u));
    ctx.gpr[4] = data;
    ctx.gpr[2] = 0x08D75298u;
    const u32 representation = data - 0xCu;
    if (representation != 0x08D75298u) {
        ctx.gpr[4] = data - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = representation;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B93554u);
        }
    }
}
// 0x08879410: the string in frame +4 goes through 0x08AB85F0, 0x08AB856C, 0x08B77BFC and 0x08AB856C again (the last result
// in a2, the first kept as the index). For a positive word at +0xC, 0x088756F0 / 0x0886A9A0 / 0x088852DC are called while
// their results are non-zero. The string is then dropped as in 0x088780E8.
void func_08879410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 text = frame.at(4u);
    ctx.gpr[4] = text;
    call_here(rt, ctx, 0x08AB85F0u);
    ctx.gpr[4] = text;
    call_here(rt, ctx, 0x08AB856Cu);
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B77BFCu);
    ctx.gpr[4] = text;
    const u32 index = ctx.gpr[2];
    call_here(rt, ctx, 0x08AB856Cu);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[2] = word(rt, frame.at(0xCu));
    ctx.gpr[4] = self;
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        ctx.gpr[5] = 0x08CA008Cu;
        call_here(rt, ctx, 0x088756F0u);
        ctx.gpr[4] = ctx.gpr[2];
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[5] = 2u;
            call_here(rt, ctx, 0x0886A9A0u);
            ctx.gpr[4] = ctx.gpr[2];
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[5] = index;
                call_here(rt, ctx, 0x088852DCu);
            }
        }
    }
    const u32 data = word(rt, frame.at(4u));
    ctx.gpr[4] = data;
    ctx.gpr[2] = 0x08D75298u;
    const u32 representation = data - 0xCu;
    if (representation != 0x08D75298u) {
        ctx.gpr[4] = data - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = representation;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B93554u);
        }
    }
}
void func_0888BF70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0xB0u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 3u; G[18] = G[4]; G[4] = G[7] + 8u; G[17] = G[5]; G[16] = G[8]; put(rt, frame.at(0u), G[2]); store8(frame.at(0xCu), G[6]); put(rt, frame.at(8u), G[5]); call_here(rt, ctx, 0x088A5EE0u); G[4] = G[16] + 0x20u; put(rt, frame.at(0x10u), G[2]); put(rt, frame.at(0x14u), G[3]); if (G[16] != 0u) { call_here(rt, ctx, 0x08896FB8u); G[5] = G[2]; G[4] = frame.at(0x18u); G[6] = 0x80u; call_here(rt, ctx, 0x08B7C830u); } else store8(frame.at(0x18u), 0u); G[3] = G[17] << 4; G[2] = G[17] << 6; G[2] -= G[3]; G[4] = G[2] << 3; G[3] = word(rt, G[18] + 0x34u); G[2] += G[4]; G[2] += 0x1560u; G[5] = frame.at(0u); G[4] = G[3] + G[2]; if (G[3] != 0u) { G[2] = load16(G[4]) + 1u; G[3] = load16(G[4] + 4u); store16(G[4] + 2u, G[3]); store16(G[4], G[2]); } G[4] = word(rt, G[18] + 0x18u); call_here(rt, ctx, 0x088936A4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08891A74: when a1 (the first source) is given, sets the three parts of self: n = (a2 / 3) & ~0xF (the asm multiplies by 0xAAAAAAAB),
// self+0x2C = a1, self+0x30 = a1 + n, self+0x34 = a1 + 2n, and n goes to self+0x38, +0x3C and +0x40. Then 0x0888F53C runs for each
// part k = 0..2 with (self+0x44+4k, self+0x2C+4k, self+0x38+4k). Last: self+0x74 = 1, self+0x70 = 0, bytes self+0x6B / 0x6C = 0 and
// 0x08891460(self); the trailing busy wait leaves v0 = 0.
void func_08891A74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    if (source != 0u) {
        put(rt, self + 0x2Cu, source);
        const u32 part = (ctx.gpr[6] / 3u) & ~0xFu;
        const u32 second = source + part;
        put(rt, self + 0x30u, second);
        put(rt, self + 0x34u, second + part);
        put(rt, self + 0x38u, part);
        put(rt, self + 0x3Cu, part);
        put(rt, self + 0x40u, part);
        for (u32 k = 0u; k < 3u; ++k) {
            ctx.gpr[4] = word(rt, self + 0x44u + 4u * k);
            ctx.gpr[5] = word(rt, self + 0x2Cu + 4u * k);
            ctx.gpr[6] = word(rt, self + 0x38u + 4u * k);
            call_here(rt, ctx, 0x0888F53Cu);
        }
    }
    put(rt, self + 0x74u, 1u);
    put(rt, self + 0x70u, 0u);
    store8(self + 0x6Bu, 0u);
    store8(self + 0x6Cu, 0u);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08891460u);
    ctx.gpr[2] = 0u;
}
// 0x08891C5C: asks 0x088DF160 for a handle from self's +4 object (argument self+0x18); the value 0x481907FF means none. Otherwise
// 0x088DA788 is asked for an info block whose byte +0x199 must be 0. The slot at self+0x74 gets its limit word at self+0x50;
// when the handle is not above it, self+0x70 / +0x74 are swapped to the new index and the handle is stored in the slot,
// then 0x08891488 runs. A successful registration returns 1 (after 0x0889144C when self+0x58 is not below the handle).
// Every other path returns 0.
void func_08891C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[4] = word(rt, self + 4u);
    ctx.gpr[5] = word(rt, self + 0x18u);
    call_here(rt, ctx, 0x088DF160u);
    const u32 handle = ctx.gpr[2];
    ctx.gpr[2] = 0u;
    if (handle == 0x481907FFu) return;
    ctx.gpr[4] = word(rt, self + 4u);
    ctx.gpr[5] = word(rt, self + 0x18u);
    call_here(rt, ctx, 0x088DA788u);
    if (load8(ctx.gpr[2] + 0x199u) != 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = 0u;
    const u32 index = word(rt, self + 0x74u);
    if (word(rt, self + 0x50u + (index << 2)) < handle) return;
    const u32 pending = word(rt, self + 0x70u);
    put(rt, self + 0x70u, index);
    put(rt, self + 0x74u, pending);
    put(rt, self + 0x50u + (pending << 2), handle);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08891488u);
    if (ctx.gpr[2] == 0u) return;
    ctx.gpr[2] = 1u;
    if (word(rt, self + 0x58u) < handle) return;
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x0889144Cu);
    ctx.gpr[2] = 1u;
}
// 0x088A1CB8: entry a1 of the table at self+0x60 (20 bytes each) is updated from the two signed bytes at a2+1 and a2+2 (-1 means
// none). A byte other than -1 at +1 goes through 0x0892C778 (the entry's record at table + 20 * a1) and 0x0894DCF8 (self+0x54, a1,
// 0, the result). A byte other than -1 at +2 goes through 0x0892C790 and ends in a tail call 0x0894DCF8 (self+0x54, a1, 1, result).
// Otherwise the function returns 20 * a1.
void func_088A1CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 pointer = ctx.gpr[6];
    const u32 stride = index * 20u;
    const s32 first = static_cast<std::int8_t>(load8(pointer + 1u));
    if (first != -1) {
        ctx.gpr[4] = word(rt, self + 0x60u) + stride;
        ctx.gpr[5] = static_cast<u32>(first);
        call_here(rt, ctx, 0x0892C778u);
        const u32 piece = ctx.gpr[2];
        ctx.gpr[4] = word(rt, self + 0x54u);
        ctx.gpr[5] = index;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = piece;
        call_here(rt, ctx, 0x0894DCF8u);
    }
    const s32 second = static_cast<std::int8_t>(load8(pointer + 2u));
    if (second == -1) {
        ctx.gpr[2] = stride;
        return;
    }
    ctx.gpr[4] = word(rt, self + 0x60u) + stride;
    ctx.gpr[5] = static_cast<u32>(second);
    call_here(rt, ctx, 0x0892C790u);
    ctx.gpr[4] = word(rt, self + 0x54u);
    ctx.gpr[5] = index;
    ctx.gpr[6] = 1u;
    ctx.gpr[7] = ctx.gpr[2];
    call_here(rt, ctx, 0x0894DCF8u);
}
void func_088A3070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[2] = 0x08CC27E8u; G[4] = word(rt, G[4] + 0xCu); put(rt, G[18], G[2]); if (G[4] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[4] = word(rt, G[18] + 8u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 4u); call_here(rt, ctx, G[2]); } G[5] = word(rt, G[18] + 4u); if (G[5] != 0u) { G[2] = word(rt, G[5] - 4u); G[3] = (G[2] << 7) - (G[2] << 2); G[16] = G[5] + G[3]; G[3] = G[16] - 0x7Cu; G[17] = G[3]; if (G[5] != G[16]) { do { G[2] = word(rt, G[17]); G[16] = G[3]; G[4] = G[3]; G[3] = word(rt, G[2]); G[17] -= 0x7Cu; call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 4u); G[3] = G[16] - 0x7Cu; } while (G[2] != G[16]); } G[4] = G[16] - 4u; call_here(rt, ctx, 0x08B61FC0u); } G[2] = 0x08CC2990u; put(rt, G[18], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088BF760(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 4u); G[2] = load8(G[3] + 0x69Eu); G[5] = 3u; bool alt = G[2] == 0u; if (!alt) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); if (G[2] != 0u) G[2] = 3u; else { G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, 0x088DF13Cu); G[3] = word(rt, G[16] + 4u); ctx.fpr[12] = float_at(rt, G[2]); G[4] = G[17]; ctx.fpr[14] = float_at(rt, G[3] + 0x14u); ctx.fpr[13] = float_at(rt, G[3] + 0x10u); G[5] = 0u; tail = 0x088BBED4u; } } else { G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, 0x088DF13Cu); G[4] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); ctx.fpr[12] = float_at(rt, G[2]); ctx.fpr[15] = float_at(rt, G[4] + 8u); ctx.fpr[14] = float_at(rt, G[3] + 0x14u); ctx.fpr[13] = float_at(rt, G[3] + 0x10u); G[4] = G[17]; G[5] = 0u; tail = 0x088BDC24u; } } G[16] = s0; G[17] = s1; if (tail != 0u) jump(ctx, tail); }
void func_088C066C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[18] = G[4] + 4u; G[16] = G[4]; G[17] = word(rt, G[4] + 0x24u); ctx.fpr[20] = float_at(rt, G[17] + 0x28u); call_here(rt, ctx, 0x088BCA5Cu); G[2] = word(rt, G[17] + 8u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[2] = word(rt, G[18] + 4u); G[3] = 2u; G[5] = sext(load8(G[2] + 3u), 8); G[4] = G[16]; if (G[5] == G[3]) { put_float(rt, G[17] + 0x28u, ctx.fpr[20]); put(rt, G[17] + 0x24u, 0u); put(rt, G[17] + 0x34u, 0u); call_here(rt, ctx, 0x088BCC9Cu); } } G[3] = load8(G[17] + 0xA5u); G[2] = 7u; ctx.fpr[12] = 0.0f; G[4] = G[16]; bool hit = G[3] == G[2]; if (!hit) { G[2] = 9u; hit = G[3] == G[2]; } if (hit) call_here(rt, ctx, 0x088BD0C4u); else { G[4] = G[16]; call_here(rt, ctx, 0x088BEC3Cu); G[3] = word(rt, G[16] + 0x2Cu); G[4] = G[16]; G[5] = frame.at(0u); G[2] = word(rt, G[3]) & 0xFFFFFFFEu; put(rt, G[3], G[2]); call_here(rt, ctx, 0x088BFE70u); } } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
// 0x088DB810: waits until the clock 0x088D9C70 reports is at least the time of entry a1: the 64-bit value (v1:v0) plus 1000 * a1 (the
// signed high half from the sign of that product) is the target. While the clock is behind the target (`0x08B2E2B8` sleeps 10000
// between checks) it keeps asking; when the clock is past it, the function returns 0. Once the clock at the table's +0x130 record
// has its value below its limit no more, it returns 1.
void func_088DB810(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    call_here(rt, ctx, 0x088D9C70u);
    const u32 scaled = index * 1000u;
    const u32 sign = static_cast<u32>(static_cast<s32>(scaled) >> 31);
    const u32 target_lo = ctx.gpr[2] + scaled;
    const u32 carry = target_lo < ctx.gpr[2] ? 1u : 0u;
    const u32 target_hi = ctx.gpr[3] + sign + carry;
    const u32 record = word(rt, self + 0x130u);
    if (!(load16(record + 2u) < load16(record + 0x10u))) {
        ctx.gpr[2] = 1u;
        return;
    }
    for (;;) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = sign;
        call_here(rt, ctx, 0x088D9C70u);
        const u32 now_lo = ctx.gpr[2];
        const u32 now_hi = ctx.gpr[3];
        if (target_hi < now_hi || (target_hi == now_hi && target_lo < now_lo)) {
            ctx.gpr[2] = 0u;
            return;
        }
        ctx.gpr[4] = 10000u;
        call_here(rt, ctx, 0x08B2E2B8u);
        const u32 current = word(rt, self + 0x130u);
        if (!(load16(current + 2u) < load16(current + 0x10u))) break;
    }
    ctx.gpr[2] = 1u;
}
// 0x088F6518: fills the parameter block at a0 with the constants of the original (bit patterns: 9.8 at +0, then +4..+0x20), then calls
// 0x08B662C4 and 0x08B66524 with f12 = 0x3F860A92 each; their results go to +0x24 and +0x28.
void func_088F6518(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x00u, 0x411CCCCDu);
    put(rt, self + 0x04u, 0x3F978D50u);
    put(rt, self + 0x08u, 0x3798AC34u);
    put(rt, self + 0x0Cu, 0x37812F40u);
    put(rt, self + 0x10u, 0x43929333u);
    put(rt, self + 0x14u, 0x3E051EB8u);
    put(rt, self + 0x18u, 0x40000000u);
    put(rt, self + 0x1Cu, 0x3F800000u);
    put(rt, self + 0x20u, 0x42700000u);
    ctx.fpr[12] = std::bit_cast<float>(0x3F860A92u);
    call_here(rt, ctx, 0x08B662C4u);
    put_float(rt, self + 0x24u, ctx.fpr[0]);
    ctx.fpr[12] = std::bit_cast<float>(0x3F860A92u);
    call_here(rt, ctx, 0x08B66524u);
    put_float(rt, self + 0x28u, ctx.fpr[0]);
}
// 0x08917B60: calls 0x08917888 and 0x08917898 on the object (a0, with a1 as given). When the second answer is not 1, its virtual
// +0x24 runs with a1 = 0; a negative answer returns. Otherwise 0x089178A0 runs, the virtual +0x24 again (a1 = 0) gives the new a1, and
// 0x088DA5F4 runs on the original a1. When its answer is non-null and its byte +0xB is non-zero, the function tail-jumps to 0x08917AB0
// with a0 = object and a1 = the virtual's answer.
void func_08917B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    u32 object = 0u;
    u32 second = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        object = ctx.gpr[4];
        const u32 argument = ctx.gpr[5];
        ctx.gpr[16] = object;
        ctx.gpr[18] = argument;
        ctx.gpr[17] = 1u;
        call_here(rt, ctx, 0x08917888u);
        if (ctx.gpr[2] != 1u) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x08917898u);
            ctx.gpr[5] = 0u;
            ctx.gpr[4] = object;
            if (ctx.gpr[2] != 1u) {
                const u32 vtable = word(rt, object);
                ctx.gpr[3] = vtable;
                if (static_cast<s32>(call_indirect(rt, ctx, word(rt, vtable + 0x24u), {object, 0u})) < 0) {
                    return;
                }
                ctx.gpr[4] = object;
                call_here(rt, ctx, 0x089178A0u);
                const u32 vtable2 = word(rt, object);
                ctx.gpr[3] = vtable2;
                ctx.gpr[4] = object;
                ctx.gpr[5] = 0u;
                second = call_indirect(rt, ctx, word(rt, vtable2 + 0x24u), {object, 0u});
                ctx.gpr[5] = second;
                ctx.gpr[4] = argument;
                call_here(rt, ctx, 0x088DA5F4u);
                if (ctx.gpr[2] != 0u) {
                    const u32 flag = load8(ctx.gpr[2] + 0xBu);
                    if (flag != 0u) tail = true;
                }
            }
        }
    }
    if (tail) {
        ctx.gpr[4] = object;
        ctx.gpr[5] = second;
        jump(ctx, 0x08917AB0u);
    }
}
// 0x089282E0: for a state word +0x1FB8 == 3 of the object (a0): 0x089273B4 must answer 0 and the object's +0x2050 must be 0, and +0x2054
// (a byte) must not be 1. Then 0x0892778C on the object (a1 = 3) gives a byte +0xCC: when it is 0, the object's holder +0x1F70 is stored at
// +0x1FA4 and its virtual +0x18 is called (a1 = 0) and the byte +0x1FC5 is set to 1. Otherwise 0x08927120 (a1 = 0) and 0x0892778C (a1 = 0)
// run and, when the second answer equals the first, the function tail-jumps to 0x089281E4 with a0 = object and a1 = 3.
// 0x089282E0: when the state word at +0x1FB8 is 3: 0x089273B4 first; a nonzero result, a nonzero word at +0x2050 or the byte at +0x2054
// equal to 1 return as they are. Otherwise 0x0892778C (a1 = 3) tells whether the object's flag byte at +0xCC is clear: then the object
// at +0x1F70 is stored at +0x1FA4, its virtual slot 6 is called and the byte at +0x1FC5 is set to 1. When it is set, 0x08927120 and
// 0x0892778C (a1 = 0) run: if they agree the function tail-calls 0x089281E4 (a1 = 3), otherwise it returns the second result.
// A state other than 3 returns 3.
void func_089282E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 3u;
    if (word(rt, self + 0x1FB8u) != 3u) return;
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x089273B4u);
    if (ctx.gpr[2] != 0u) return;
    ctx.gpr[2] = word(rt, self + 0x2050u);
    if (ctx.gpr[2] != 0u) return;
    ctx.gpr[2] = load8(self + 0x2054u);
    if (ctx.gpr[2] == 1u) return;
    ctx.gpr[4] = self;
    ctx.gpr[5] = 3u;
    call_here(rt, ctx, 0x0892778Cu);
    if (load8(ctx.gpr[2] + 0xCCu) == 0u) {
        const u32 object = word(rt, self + 0x1F70u);
        ctx.gpr[2] = object;
        put(rt, self + 0x1FA4u, object);
        const u32 method = word(rt, word(rt, object) + 0x18u);
        ctx.gpr[4] = object;
        call_here(rt, ctx, method);
        store8(self + 0x1FC5u, 1u);
        return;
    }
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08927120u);
    const u32 first = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x0892778Cu);
    if (first != ctx.gpr[2]) return;
    ctx.gpr[4] = self;
    ctx.gpr[5] = 3u;
    call_here(rt, ctx, 0x089281E4u);
}
// 0x089310A0: counts the entries of the object (0x08931044 on a0, a1). An index a1 that is negative or not below the count returns -1.
// Otherwise the object's table (of the record 0x089366EC returns for the object from 0x089363FC) is indexed by a1 in 8-byte entries:
// the address of the entry's payload (table + 0x10 + 8 * word(table + 4) + word(table + 8 * a1 + 0x10) + 2) is the source of 0x08B7C830
// (a0 = a2, a2 = a3). Then the byte at a2 + a3 - 1 is cleared and the function tail-jumps to 0x08B35F60 with a0 = a2.
void func_089310A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    u32 dest = 0u;
    u32 length = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        const u32 self = ctx.gpr[4];
        const u32 index = ctx.gpr[5];
        dest = ctx.gpr[6];
        length = ctx.gpr[7];
        ctx.gpr[19] = length;
        ctx.gpr[18] = dest;
        ctx.gpr[17] = self;
        ctx.gpr[16] = index;
        call_here(rt, ctx, 0x08931044u);
        const s32 count = static_cast<s32>(ctx.gpr[2]);
        ctx.gpr[3] = static_cast<s32>(index) < count ? 1u : 0u;
        if (count < 0 || !(static_cast<s32>(index) < count)) {
            ctx.gpr[2] = 0xFFFFFFFFu;
        } else {
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x089363FCu);
            ctx.gpr[4] = ctx.gpr[2];
            ctx.gpr[5] = self;
            call_here(rt, ctx, 0x089366ECu);
            const u32 table = word(rt, ctx.gpr[2] + 4u);
            const u32 entry = word(rt, table + (index << 3) + 0x10u);
            const u32 stride = word(rt, table + 4u) << 3;
            ctx.gpr[3] = stride;
            ctx.gpr[4] = dest;
            ctx.gpr[5] = table + 0x10u + stride + entry + 2u;
            ctx.gpr[6] = length;
            call_here(rt, ctx, 0x08B7C830u);
            ctx.gpr[3] = dest + length;
            store8(dest + length - 1u, 0u);
            ctx.gpr[4] = dest;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B35F60u);
}
// 0x08934F78: two calls to 0x089363FC (on a0, then on the first result) feed 0x089368DC and 0x08936584 with the frame slots at sp and the
// arguments a0-a3 (the object a2 and a1). When the first slot is -1 and the second is too, the answer is 0. Otherwise 0x089363FC runs
// again and, when 0x089368DC answers non-zero, 0x08B62344 makes an object stored at 0x08CF2968, 0x089363FC is called on it and
// 0x08936584 runs; that path answers 1. Any other path answers 0.
void func_08934F78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {16u, 0x20u}});
    const u32 owner = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    ctx.gpr[16] = owner;
    ctx.gpr[17] = argument;
    call_here(rt, ctx, 0x089363FCu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[6] = owner;
    ctx.gpr[7] = argument;
    call_here(rt, ctx, 0x089368DCu);
    if (ctx.gpr[2] == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_here(rt, ctx, 0x089363FCu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = argument;
    ctx.gpr[6] = owner;
    ctx.gpr[7] = argument;
    ctx.gpr[8] = frame.at(0u);
    call_here(rt, ctx, 0x08936584u);
    const u32 status = word(rt, frame.at(0u));
    if (status == 0xFFFFFFFFu && word(rt, frame.at(4u)) == status) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[16] = 0x08CF0000u;
    call_here(rt, ctx, 0x089363FCu);
    ctx.gpr[6] = word(rt, frame.at(0u));
    ctx.gpr[7] = word(rt, frame.at(4u));
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, 0x089368DCu);
    ctx.gpr[4] = 0xD0u;
    if (ctx.gpr[2] == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_here(rt, ctx, 0x08B62344u);
    put(rt, 0x08CF2968u, ctx.gpr[2]);
    call_here(rt, ctx, 0x089363FCu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[8] = word(rt, 0x08CF2968u);
    ctx.gpr[6] = word(rt, frame.at(0u));
    ctx.gpr[7] = word(rt, frame.at(4u));
    call_here(rt, ctx, 0x08936584u);
    ctx.gpr[2] = 1u;
}
// 0x089418AC: stores whether the byte at 0x08CDE656 is set (0 or 1) at 0x08CF2A48. When it is, the four bytes of each of the two
// records at 0x08CDE659 are converted to floats into four arrays of 4-byte floats: byte +0 times 0.01 at 0x08CF2A40, byte +4 times
// 0.01 at 0x08CF2A30, byte +2 divided by 100 at 0x08CF2A38 and byte +6 divided by 100 at 0x08CF2A28. Leaves v0 and v1 (and f0 the last
// value written) as the original does.
void func_089418AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 enabled = load8(0x08CDE656u) != 0u ? 1u : 0u;
    store8(0x08CF2A48u, enabled);
    if (enabled == 0u) {
        ctx.gpr[2] = 0x08CF0000u;
        ctx.gpr[3] = 0u;
        return;
    }
    const float scale = std::bit_cast<float>(0x3C23D70Au);
    const float divisor = std::bit_cast<float>(0x42C80000u);
    const u32 end = 0x08CDE65Bu;
    u32 source = 0x08CDE659u;
    u32 out_scaled = 0x08CF2A40u;
    u32 out_scaled_second = 0x08CF2A30u;
    u32 out_divided = 0x08CF2A38u;
    u32 out_divided_second = 0x08CF2A28u;
    float last = 0.0f;
    do {
        const float byte0 = psp_mul(static_cast<float>(static_cast<s32>(load8(source + 0u))), scale);
        const float byte4 = psp_mul(static_cast<float>(static_cast<s32>(load8(source + 4u))), scale);
        const float byte2 = static_cast<float>(static_cast<s32>(load8(source + 2u))) / divisor;
        const float byte6 = static_cast<float>(static_cast<s32>(load8(source + 6u))) / divisor;
        put_float(rt, out_scaled, byte0);
        out_scaled += 4u;
        put_float(rt, out_scaled_second, byte4);
        out_scaled_second += 4u;
        put_float(rt, out_divided, byte2);
        out_divided += 4u;
        put_float(rt, out_divided_second, byte6);
        out_divided_second += 4u;
        source += 1u;
        last = byte4;
    } while (source != end);
    ctx.fpr[0] = last;
    ctx.gpr[2] = out_divided_second;
    ctx.gpr[3] = end;
}
// 0x08950314: the object's sub-object (+8) gets a damped step. Its scale is the object's +0x50C byte: when it is 3, the blend is the
// sub-object's +0x80 float (of the object's +0xC part) times its +0x520 float; otherwise 11.25 times the +0x520 float. When 0x08958904(a0)
// answers non-zero, the blend is divided by 0x08958AA0(a0)'s answer. Then the sub-object's +0x758 / +0x75C floats move toward the blend:
// c = (blend - x) * 200 - 20 * y, stored at +0x760; y += c * 0.0167 (+0x75C), x += y * 0.0167 (+0x758). f0 is c at the end.
void func_08950314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {52u, 0x10u}});
    const u32 owner = ctx.gpr[4];
    const u32 sub = word(rt, owner + 8u);
    ctx.gpr[17] = owner;
    ctx.gpr[16] = sub;
    const u32 mode = load8(sub + 0x50Cu);
    const float scale = float_at(rt, sub + 0x520u);
    float blend = 0.0f;
    if (mode == 3u) {
        const u32 part = word(rt, owner + 0xCu);
        const float base = float_at(rt, part + 0x80u);
        ctx.fpr[0] = base;
        ctx.fpr[1] = scale;
        blend = psp_mul(base, scale);
    } else {
        const float factor = std::bit_cast<float>(0x41340000u);
        ctx.fpr[0] = factor;
        ctx.fpr[1] = scale;
        blend = psp_mul(scale, factor);
    }
    ctx.fpr[20] = blend;
    ctx.gpr[4] = owner;
    call_here(rt, ctx, 0x08958904u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x08958AA0u);
        blend = blend / ctx.fpr[0];
        ctx.fpr[20] = blend;
    }
    const float old_x = float_at(rt, sub + 0x758u);
    const float old_y = float_at(rt, sub + 0x75Cu);
    const float limit = std::bit_cast<float>(0x43480000u);
    const float spring = std::bit_cast<float>(0xC1A00000u);
    const float damping = std::bit_cast<float>(0x3C88AB7Cu);
    const float error = blend - old_x;
    const float velocity = psp_mul(error, limit) + psp_mul(old_y, spring);
    const float y = old_y + psp_mul(velocity, damping);
    const float x = old_x + psp_mul(y, damping);
    put_float(rt, sub + 0x760u, velocity);
    put_float(rt, sub + 0x75Cu, y);
    put_float(rt, sub + 0x758u, x);
    ctx.fpr[0] = velocity;
}
// 0x089513D8: two steps over four byte tables (0x08CDE0DC, 0x08CDE0D8, 0x08CDE0D4 and 0x08CDE0D0, one byte each): each byte divided
// by 100 as a float goes to one of four float arrays (0x08CDE0C0, 0x08CDE0B8, 0x08CDE0B0 and 0x08CDE0A8, 4-byte steps). Ends with v0 = the
// end sentinel 0x08CDE0DE, v1 = the last array pointer and f0 = the last value written.
void func_089513D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float hundred = std::bit_cast<float>(0x42C80000u);
    const u32 end = 0x08CDE0DEu;
    u32 source_a = 0x08CDE0DCu;
    u32 source_b = 0x08CDE0D8u;
    u32 source_c = 0x08CDE0D4u;
    u32 source_d = 0x08CDE0D0u;
    u32 out_a = 0x08CDE0C0u;
    u32 out_b = 0x08CDE0B8u;
    u32 out_c = 0x08CDE0B0u;
    u32 out_d = 0x08CDE0A8u;
    float last = 0.0f;
    do {
        const float a = static_cast<float>(static_cast<s32>(load8(source_a))) / hundred;
        const float b = static_cast<float>(static_cast<s32>(load8(source_b))) / hundred;
        const float c = static_cast<float>(static_cast<s32>(load8(source_c))) / hundred;
        const float d = static_cast<float>(static_cast<s32>(load8(source_d))) / hundred;
        put_float(rt, out_a, a);
        put_float(rt, out_b, b);
        put_float(rt, out_c, c);
        put_float(rt, out_d, d);
        out_a += 4u;
        out_b += 4u;
        out_c += 4u;
        out_d += 4u;
        source_a += 1u;
        source_b += 1u;
        source_c += 1u;
        source_d += 1u;
        last = a;
    } while (source_a != end);
    ctx.fpr[0] = last;
    ctx.gpr[2] = end;
    ctx.gpr[3] = out_d;
}
// 0x089762F4: a 2-float pair (at a1) is written into two object fields through 0x08A98C1C and 0x08A87EEC. The first slot pair (sp + 4)
// and the second (sp + 0) each get the object's +0x14 pointer; 0x08A5BAD8 copies a slot into it when they differ, and 0x08A5B9EC
// releases the slot. Then 0x08A76ABC(a0, slot sp + 8) runs and sp + 8 is released. Returns a0 (the first argument).
void func_089762F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {20u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 result = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    const u32 wrapper = frame.at(8u);
    const u32 slot = frame.at(4u);
    ctx.gpr[20] = result;
    ctx.gpr[18] = pair;
    ctx.gpr[19] = wrapper;
    ctx.gpr[17] = slot;
    ctx.gpr[4] = wrapper;
    ctx.gpr[5] = 2u;
    call_here(rt, ctx, 0x08A98C1Cu);
    const u32 object = word(rt, wrapper);
    ctx.fpr[12] = float_at(rt, pair);
    ctx.gpr[4] = slot;
    const u32 first_field = word(rt, object + 0x14u);
    ctx.gpr[16] = first_field;
    call_here(rt, ctx, 0x08A87EECu);
    if (first_field != slot) {
        ctx.gpr[4] = first_field;
        ctx.gpr[5] = word(rt, slot);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.fpr[12] = float_at(rt, pair + 4u);
    ctx.gpr[4] = frame.at(0u);
    const u32 second_field = word(rt, object + 0x14u);
    ctx.gpr[16] = second_field;
    call_here(rt, ctx, 0x08A87EECu);
    const u32 second_slot = second_field + 4u;
    ctx.gpr[16] = second_slot;
    ctx.gpr[4] = second_slot;
    if (second_slot != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = result;
    ctx.gpr[5] = wrapper;
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = wrapper;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = result;
}
// 0x089B48E0: the object's +0x234 float is the value 0x08A38BE0 (when +0x230 is set) or 0x08A38C1C answers for the handle at +0x22C, or
// 0 when that handle is null. Then 0x08968F20(object, sp) runs with the value and 1.0, and 0x089E0550 runs twice (on the value, with the
// frame's 3-float rows: a1 = 1, then a1 = 2) before 0x089E0620(object, a1).
void func_089B48E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {52u, 0x30u}});
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    ctx.gpr[16] = object;
    ctx.gpr[17] = argument;
    const u32 handle = word(rt, object + 0x22Cu);
    if (handle == 0u) {
        put(rt, object + 0x234u, 0u);
    } else {
        ctx.gpr[4] = handle;
        if (load8(object + 0x230u) != 0u) call_here(rt, ctx, 0x08A38BE0u);
        else call_here(rt, ctx, 0x08A38C1Cu);
        put_float(rt, object + 0x234u, ctx.fpr[0]);
    }
    const float value = float_at(rt, object + 0x234u);
    ctx.fpr[20] = std::bit_cast<float>(0x3F800000u);
    ctx.fpr[0] = value;
    put_float(rt, frame.at(0u), value);
    put_float(rt, frame.at(4u), ctx.fpr[20]);
    ctx.gpr[4] = object;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08968F20u);
    const float current = float_at(rt, object + 0x234u);
    ctx.fpr[0] = current;
    ctx.gpr[6] = frame.at(8u);
    put_float(rt, frame.at(0x10u), current);
    put_float(rt, frame.at(8u), current);
    put_float(rt, frame.at(0x14u), ctx.fpr[20]);
    put(rt, frame.at(0xCu), 0u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = 1u;
    call_here(rt, ctx, 0x089E0550u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = 2u;
    ctx.gpr[6] = frame.at(0x10u);
    call_here(rt, ctx, 0x089E0550u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = argument;
    call_here(rt, ctx, 0x089E0620u);
}
// 0x089C0094: when the count a2 is positive, 0x089BEE4C fills the slot at sp; its result is checked against null (0x08CA5EB4 message),
// then the object word at a3 (checked against null, 0x08CA5E6C message) gets its virtual +0x40 called on it, and 0x089BF318 takes that
// answer as a2 and the slot as a0. Its answer goes to 0x08A85B1C at sp + 4, the destination (a0) gets a copy of sp + 4 when it differs,
// and both slots are released (0x08A5B9EC).
void func_089C0094(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 destination = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 holder_slot = ctx.gpr[7];
    const u32 pair_slot = frame.at(4u);
    ctx.gpr[19] = destination;
    ctx.gpr[18] = pair_slot;
    ctx.gpr[16] = holder_slot;
    if (static_cast<s32>(count) > 0) {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x089BEE4Cu);
        const u32 first = word(rt, frame.at(0u));
        ctx.gpr[17] = first;
        ctx.gpr[4] = 0x08CA5EB4u;
        if (first == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 object = word(rt, holder_slot);
        ctx.gpr[16] = object;
        ctx.gpr[4] = 0x08CA5E6Cu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vtable = word(rt, object);
        ctx.gpr[3] = vtable;
        const u32 method = word(rt, vtable + 0x40u);
        ctx.gpr[4] = object;
        const u32 answer = call_indirect(rt, ctx, method, {object});
        ctx.gpr[6] = answer;
        ctx.gpr[7] = ctx.gpr[3];
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x089BF318u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = pair_slot;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = destination;
        if (destination != pair_slot) {
            ctx.gpr[5] = word(rt, pair_slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = pair_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A074C0: the list at self + 0x10C is counted (0x089FA8A0). A non-negative index (clamped to count - 1) gets its entry from
// 0x089F9B34 with the value f12 at +0xC and -1 at +0x10. A negative index fills every entry of the list the same way. Then the
// function tail-jumps to 0x08A06ED8 with a0 = self.
void func_08A074C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x30u);
        SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {52u, 0x20u}});
        const u32 self = ctx.gpr[4];
        const u32 index = ctx.gpr[5];
        const u32 list = self + 0x10Cu;
        ctx.gpr[19] = self;
        ctx.gpr[18] = list;
        ctx.gpr[16] = index;
        ctx.fpr[20] = ctx.fpr[12];
        ctx.gpr[4] = list;
        call_here(rt, ctx, 0x089FA8A0u);
        const u32 count = ctx.gpr[2];
        ctx.gpr[17] = count;
        if (static_cast<s32>(index) >= 0) {
            const u32 last = count - 1u;
            const u32 position = static_cast<s32>(index) < static_cast<s32>(count) ? index : last;
            ctx.gpr[3] = last;
            ctx.gpr[4] = list;
            ctx.gpr[5] = position;
            call_here(rt, ctx, 0x089F9B34u);
            ctx.gpr[3] = 0xFFFFFFFFu;
            put(rt, ctx.gpr[2] + 0x10u, 0xFFFFFFFFu);
            put_float(rt, ctx.gpr[2] + 0xCu, ctx.fpr[20]);
        } else if (static_cast<s32>(count) > 0) {
            ctx.gpr[4] = self;
            ctx.gpr[20] = 0xFFFFFFFFu;
            u32 position = 0u;
            do {
                ctx.gpr[5] = position;
                ctx.gpr[4] = list;
                call_here(rt, ctx, 0x089F9B34u);
                position += 1u;
                put(rt, ctx.gpr[2] + 0x10u, 0xFFFFFFFFu);
                put_float(rt, ctx.gpr[2] + 0xCu, ctx.fpr[20]);
            } while (count != position);
        }
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08A06ED8u);
}
// 0x08A21D5C: for a count a2 > 0: 0x08A21818 fills the slot at sp + 4 (a0), the holder in a3 is loaded (null: 0x08CAA8B4 message) and its
// virtual +0xC is called with (sp + 8, holder). The object from the slot (null: 0x08CAA91C message) gets 0x08A215F0 (a1 = the string
// word at sp + 8) and the string at sp + 8 is dropped (0x08B60804 then 0x08B8542C), then 0x08A5B9EC releases the slot.
void func_08A21D5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}});
    const u32 slot = frame.at(4u);
    const u32 holder_slot = ctx.gpr[7];
    const u32 count = ctx.gpr[6];
    ctx.gpr[17] = slot;
    ctx.gpr[4] = slot;
    ctx.gpr[16] = holder_slot;
    if (static_cast<s32>(count) > 0) {
        call_here(rt, ctx, 0x08A21818u);
        const u32 holder = word(rt, holder_slot);
        ctx.gpr[16] = holder;
        ctx.gpr[4] = 0x08CAA8B4u;
        if (holder == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vtable = word(rt, holder);
        ctx.gpr[2] = vtable;
        ctx.gpr[5] = holder;
        const u32 method = word(rt, vtable + 0xCu);
        ctx.gpr[3] = method;
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, method);
        const u32 object = word(rt, slot);
        ctx.gpr[16] = object;
        ctx.gpr[4] = 0x08CAA91Cu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[5] = word(rt, frame.at(8u));
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A215F0u);
        drop_string_reference(rt, ctx, frame, word(rt, frame.at(8u)), kEmptyStreamText, 0x08B8542Cu);
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A4C1E0: for a count a1 > 0: the holder in a2 is loaded (null: 0x08CAED38 message) and its virtual +0xC is called with (sp + 8,
// holder). 0x08B0EA60 takes the word at sp + 8, and 0x08A83160 gets its answer as a2 with the slot at sp + 4 (a0) and the callee's v1
// as a3. A copy 0x08A5BAD8 into a0 when it differs, then 0x08A5B9EC releases the slot, and the string at sp + 8 is dropped
// (0x08B60804 then 0x08B8542C).
void func_08A4C1E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 destination = ctx.gpr[4];
    const u32 slot = frame.at(4u);
    const u32 count = ctx.gpr[5];
    const u32 holder_slot = ctx.gpr[6];
    ctx.gpr[18] = destination;
    ctx.gpr[17] = slot;
    if (static_cast<s32>(count) > 0) {
        const u32 holder = word(rt, holder_slot);
        ctx.gpr[16] = holder;
        ctx.gpr[4] = 0x08CAED38u;
        if (holder == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vtable = word(rt, holder);
        ctx.gpr[3] = vtable;
        ctx.gpr[5] = holder;
        ctx.gpr[2] = word(rt, vtable + 0xCu);
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[4] = word(rt, frame.at(8u));
        call_here(rt, ctx, 0x08B0EA60u);
        ctx.gpr[6] = ctx.gpr[2];
        ctx.gpr[4] = slot;
        ctx.gpr[7] = ctx.gpr[3];
        call_here(rt, ctx, 0x08A83160u);
        ctx.gpr[4] = destination;
        if (destination != slot) {
            ctx.gpr[5] = word(rt, slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        drop_string_reference(rt, ctx, frame, word(rt, frame.at(8u)), kEmptyStreamText, 0x08B8542Cu);
    }
}
// 0x08A50AC0: 0x08A50634 (a0 = a1, a1 = a2, a2 = sp, a3 = sp + 4) answers two words, which become the object's +0x84 / +0x88 pair
// (written and passed to 0x08B544B0 with the strings at 0x08CF6930 / 0x08C8E8D0 when either changed). Then 0x08A50328(a1, a2) answers a
// pointer that replaces the object's +0x8C pointer when it differs (0x08B54694 and 0x08B55B90 on the new one). v0 is the +0x8C pointer
// read, or the callee's answer when it was replaced.
void func_08A50AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[7] = frame.at(4u); G[5] = G[6]; G[18] = G[6]; G[6] = frame.at(0u); G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08A50634u); G[4] = 0x08CF0000u; G[8] = word(rt, frame.at(0u)); G[2] = word(rt, G[16] + 0x84u); G[5] = 0x08C90000u; G[6] = G[8]; G[4] = 0x08CF6930u; G[5] = 0x08C8E8D0u; bool upd = true; if (G[2] == G[8]) { G[3] = word(rt, frame.at(4u)); G[2] = word(rt, G[16] + 0x88u); G[7] = G[3]; if (G[2] == G[3]) upd = false; } else { G[3] = word(rt, frame.at(4u)); G[7] = G[3]; } if (upd) { put(rt, G[16] + 0x84u, G[8]); put(rt, G[16] + 0x88u, G[3]); call_here(rt, ctx, 0x08B544B0u); } G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08A50328u); G[3] = G[2]; G[2] = word(rt, G[16] + 0x8Cu); G[5] = 0x08CF0000u; G[4] = G[3]; G[5] = 0x08CF6930u; if (G[3] != G[2]) { put(rt, G[16] + 0x8Cu, G[3]); call_here(rt, ctx, 0x08B54694u); call_here(rt, ctx, 0x08B55B90u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A6B920: copies count bytes from a1 into the object's buffer (the buffer at +0x1C, its capacity at -0xC and its used size at -4):
// each byte goes to buffer + offset, the offset is the object's +0x20 (incremented per byte and stored back). A byte past the capacity
// goes through 0x08BEED1C; a buffer with a non-negative size first gets 0x08B88FF8 (a1 = source, a2 = count) before the copy.
// Answers the count (v0).
void func_08A6B920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 slot = object + 0x1Cu;
    ctx.gpr[17] = object;
    ctx.gpr[18] = count;
    ctx.gpr[21] = source;
    if (count != 0u) {
        u32 index = 0u;
        do {
            const u32 buffer = word(rt, slot);
            const u32 capacity = word(rt, buffer - 0xCu);
            const u32 offset = word(rt, object + 0x20u);
            ctx.gpr[6] = count;
            if (offset < capacity) {
                const u32 used = word(rt, buffer - 4u);
                u32 target = buffer;
                if (static_cast<s32>(used) >= 0) {
                    ctx.gpr[2] = used;
                    ctx.gpr[3] = buffer;
                    ctx.gpr[4] = slot;
                    ctx.gpr[5] = source;
                    call_here(rt, ctx, 0x08B88FF8u);
                    target = word(rt, slot);
                }
                const u32 byte = load8(source + index);
                store8(target + offset, byte);
            } else {
                ctx.gpr[4] = slot;
                ctx.gpr[5] = source;
                call_here(rt, ctx, 0x08BEED1Cu);
            }
            put(rt, object + 0x20u, word(rt, object + 0x20u) + 1u);
            index += 1u;
        } while (count != index);
    }
    ctx.gpr[2] = count;
}
// 0x08A79354: a new 0x18-byte object (0x08A5BC20(0x18, 4)) gets the vtable 0x08CB6B88 and 0x08A76ACC's setup, its +0x14 part is set with
// 0x08A6972C from a slot (sp + 4) made by the holder's virtual +0x5C (a1 = holder). 0x08A76AB4 takes the object as the word at sp, then
// the holder slot (sp + 8) is copied into the target when it differs (0x08A5BAD8), and 0x08A5B9EC / 0x08A69D68 release the two slots.
// A null holder reports 0x08A5BB7C with 0x08CB0E38.
void func_08A79354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[18] = G[4]; G[4] = 0x08CB0E38u; G[16] = word(rt, G[5]); G[17] = frame.at(8u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = G[19]; call_here(rt, ctx, G[2]); G[5] = 4u; G[4] = 0x18u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CB6B88u; put(rt, G[16], G[2]); G[4] = G[16] + 0x14u; G[5] = G[19]; call_here(rt, ctx, 0x08A6972Cu); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A7D418: a new object of 0x2C bytes (0x08B62344) gets the vtable 0x08CD1F30 and 0x08A76AA0 on its sub-object at +4, then vtable
// 0x08CD4108, the slot pair +0xC / +0x10 (both pointing at +0x10), 0x08A76AAC with the argument slot at sp, and clears the fields at
// +0x4 / +0x8 / +0x14 and +0x24 / +0x28. 0x08A7D1F8(argument, +0xC) runs, then the object's +0x28 / +0x24 are set and 0x08A851CC(a0, object)
// finishes. Answers a0 (the first argument).
void func_08A7D418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[4]; G[4] = 0x2Cu; G[19] = G[5]; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[2] = 0x08CD1F30u; put(rt, G[17], G[2]); G[4] = G[17] + 4u; call_here(rt, ctx, 0x08A76AA0u); G[2] = 0x08CD4108u; G[16] = G[17] + 0xCu; put(rt, G[17], G[2]); G[18] = G[17] + 0x10u; G[4] = G[17] + 8u; G[5] = frame.at(0u); put(rt, frame.at(0u), G[19]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[19]; put(rt, G[16] + 0xCu, G[18]); G[5] = G[16]; put(rt, G[16] + 0x10u, G[18]); put(rt, G[16] + 0x14u, 0u); put(rt, G[16] + 4u, 0u); put(rt, G[16] + 8u, 0u); put(rt, G[17] + 0x24u, 0u); put(rt, G[17] + 0x28u, 0u); call_here(rt, ctx, 0x08A7D1F8u); G[5] = G[17]; G[2] = word(rt, G[16] + 0xCu); G[4] = G[20]; put(rt, G[17] + 0x28u, G[18]); put(rt, G[17] + 0x24u, G[2]); call_here(rt, ctx, 0x08A851CCu); G[2] = G[20]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08A80BEC: with a count a2 of 0: 0x08A80BAC fills the slot at sp + 4, the object there (null: 0x08CB1538 message) gets 0x08A5BAD8
// (into self) when its +0x14 is not self, and the slot is released (0x08A5B9EC). With a count of 1: the same at sp, then the object's
// virtual +0xE8 is called with (object, a3); the slot at sp is released. Any other count answers 1.
void func_08A80BEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    ctx.gpr[17] = self;
    ctx.gpr[18] = argument;
    if (mode == 0u) {
        const u32 slot = frame.at(4u);
        ctx.gpr[18] = slot;
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A80BACu);
        const u32 object = word(rt, slot);
        ctx.gpr[16] = object;
        ctx.gpr[2] = object + 0x14u;
        if (object == 0u) {
            ctx.gpr[4] = 0x08CB1538u;
            call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[2] = object + 0x14u;
        }
        if (ctx.gpr[2] != self) {
            ctx.gpr[5] = word(rt, object + 0x14u);
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[2] = 1u;
        if (mode == 1u) {
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A80BACu);
            const u32 object = word(rt, frame.at(0u));
            ctx.gpr[16] = object;
            if (object == 0u) {
                ctx.gpr[4] = 0x08CB1538u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 vtable = word(rt, object);
            ctx.gpr[3] = vtable;
            ctx.gpr[4] = object;
            ctx.gpr[5] = argument;
            ctx.gpr[2] = word(rt, vtable + 0xE8u);
            call_here(rt, ctx, ctx.gpr[2]);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// 0x08A83758: 0x08B6EE80(word(a0 + 0x18), word(a0 + 0x1C)) gives a pair; the holder (a3) object's virtual +0x40 (null: 0x08CB168C message)
// gives a value whose pair goes through 0x08B6EE80 again, then 0x08B6683C(first pair, that pair), 0x08B6F300(its answer) and 0x08A83160
// into the slot at sp. A copy 0x08A5BAD8 into a1 when the slot differs, then 0x08A5B9EC releases the slot.
void func_08A83758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = G[7]; G[5] = word(rt, G[4] + 0x1Cu); G[4] = word(rt, G[4] + 0x18u); call_here(rt, ctx, 0x08B6EE80u); G[16] = word(rt, G[16]); G[4] = 0x08CB168Cu; G[18] = G[2]; G[19] = G[3]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[5] = G[3]; call_here(rt, ctx, 0x08B6EE80u); G[6] = G[2]; G[7] = G[3]; G[4] = G[18]; G[5] = G[19]; call_here(rt, ctx, 0x08B6683Cu); G[4] = G[2]; G[5] = G[3]; call_here(rt, ctx, 0x08B6F300u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A882A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB195Cu; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[17]); G[4] = 0x08CB195Cu; ctx.fpr[20] = float_at(rt, G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[13] = ctx.fpr[0]; ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08B6728Cu); ctx.fpr[12] = ctx.fpr[0]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; ctx.fpr[20] = f20; }
// Mode a2 == 1 builds an object into a frame slot (0x08A8AE70), calls its virtual +0x58 on the holder, then 0x08A8A9BC with the
// object, and releases the slot (0x08A5B9EC). Then the frame slot goes to 0x08A76AA0, and is copied into a0 when it is not the slot
// itself (0x08A5BAD8), then released.
void func_08A8AF5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4];
    const u32 holder_slot = ctx.gpr[7];
    const bool build = ctx.gpr[6] == 1u;
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = slot;
    if (build) {
        call_here(rt, ctx, 0x08A8AE70u);
        const u32 object = word(rt, slot);
        ctx.gpr[4] = 0x08CB1C50u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 holder = word(rt, holder_slot);
        ctx.gpr[4] = 0x08CB1BE8u;
        if (holder == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[2] = word(rt, holder);
        ctx.gpr[5] = word(rt, ctx.gpr[2] + 0x58u);
        ctx.gpr[4] = holder;
        call_here(rt, ctx, ctx.gpr[5]);
        ctx.gpr[6] = ctx.gpr[2];
        ctx.gpr[4] = object;
        ctx.gpr[7] = ctx.gpr[3];
        call_here(rt, ctx, 0x08A8A9BCu);
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AA0u);
    ctx.gpr[4] = target;
    if (target != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Fills the record at a0 (vtable 0x08CBE0E0; +0x14 = 0, +0x18 / +0x1C = a2, +0x20 = a3), and for a2 != 0 links +0x14 to the result of
// 0x08B35840. Then tail-jumps to 0x08B79A88 (a1 != 0) or to 0x08B36018 with a1 = 0.
void func_08A94564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call_here(rt, ctx, 0x08A76ACCu);
        ctx.gpr[2] = 0x08CBE0E0u;
        ctx.gpr[4] = extra;
        ctx.gpr[5] = count;
        put(rt, record, ctx.gpr[2]);
        put(rt, record + 0x14u, 0u);
        put(rt, record + 0x18u, count);
        put(rt, record + 0x1Cu, count);
        put(rt, record + 0x20u, extra);
        if (count != 0u) {
            call_here(rt, ctx, 0x08B35840u);
            ctx.gpr[4] = ctx.gpr[2];
            ctx.gpr[5] = flag;
            ctx.gpr[6] = count;
            put(rt, record + 0x14u, ctx.gpr[2]);
            if (flag != 0u) {
                tail = 0x08B79A88u;
            } else {
                ctx.gpr[5] = 0u;
                tail = 0x08B36018u;
            }
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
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
// Loop on the record at self + 0x164: refreshes it (0x08B344E0), reads the flags at self + 0x304..0x306, probes 0x08C7ADA8 while
// the flag at 0x305 is set and the one at 0x306 is clear, and calls 0x08B3457C. Leaves the loop when the 0x306 flag is set; otherwise
// 0x08ACE7A8 (idle and zero flag clear) or 0x08B2E2B8. Tail-jumps to 0x08ACE768 after the loop.
void func_08ACE898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = self + 0x164u;
    {
        GuestFrame frame(ctx, 0x20u);
        for (;;) {
            ctx.gpr[4] = record;
            call_here(rt, ctx, 0x08B344E0u);
            const u32 enabled = load8(self + 0x305u);
            u32 stop = load8(self + 0x306u) & 0xFFu;
            const u32 zero_flag = load8(self + 0x304u) & 0xFFu;
            u32 idle = 1u;
            if (enabled == 0u) {
                stop = 1u;
            } else {
                ctx.gpr[4] = self + 0x1C0u;
                idle = 1u;
                if (stop == 0u) {
                    call_here(rt, ctx, 0x08C7ADA8u);
                    idle = ctx.gpr[2] < 1u ? 1u : 0u;
                }
            }
            ctx.gpr[4] = record;
            call_here(rt, ctx, 0x08B3457Cu);
            ctx.gpr[4] = 0x1388u;
            if (stop != 0u) {
                ctx.gpr[4] = self;
                break;
            }
            if (idle == 0u && zero_flag == 0u) {
                ctx.gpr[4] = self;
                call_here(rt, ctx, 0x08ACE7A8u);
            } else {
                call_here(rt, ctx, 0x08B2E2B8u);
            }
        }
    }
    jump(ctx, 0x08ACE768u);
}
// Creates a node through 0x08ADB278 for the owner a0. When the node is non-null it is marked (+0x10 = 1), set up through
// 0x08ADF910, 0x08ADC27C and 0x08AEB808, and linked into the list at 0x08D40644 (self-links at +0x0 / +0x4), then 0x08ADD674,
// 0x08AEB82C, and 0x08AE2088 when its +0x70 link is set.
void func_08ADBA04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[5] = 0x08C90DECu;
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = ctx.gpr[4];
    call_here(rt, ctx, 0x08ADB278u);
    const u32 node = ctx.gpr[2];
    ctx.gpr[5] = 0u;
    ctx.gpr[4] = owner;
    if (node != 0u) {
        ctx.gpr[2] = 1u;
        store8(node + 0x10u, ctx.gpr[2]);
        call_here(rt, ctx, 0x08ADF910u);
        ctx.gpr[4] = owner;
        ctx.gpr[5] = 1u;
        call_here(rt, ctx, 0x08ADC27Cu);
        call_here(rt, ctx, 0x08AEB808u);
        ctx.gpr[5] = word(rt, node);
        ctx.gpr[6] = 0x08D40000u;
        ctx.gpr[4] = node;
        put(rt, node + 0xCu, 0u);
        ctx.gpr[7] = 0x08D40644u;
        if (ctx.gpr[5] != node) {
            ctx.gpr[2] = word(rt, node + 4u);
            put(rt, ctx.gpr[5] + 4u, ctx.gpr[2]);
            ctx.gpr[3] = word(rt, node + 4u);
            put(rt, node + 4u, node);
            put(rt, ctx.gpr[3], ctx.gpr[5]);
            put(rt, node, node);
        }
        ctx.gpr[2] = word(rt, 0x08D40644u);
        put(rt, node + 4u, ctx.gpr[7]);
        put(rt, ctx.gpr[2] + 4u, node);
        ctx.gpr[3] = word(rt, node + 4u);
        put(rt, node, ctx.gpr[2]);
        put(rt, ctx.gpr[3], node);
        const u32 child = word(rt, node + 0x70u);
        call_here(rt, ctx, 0x08ADD674u);
        call_here(rt, ctx, 0x08AEB82Cu);
        ctx.gpr[4] = 1u;
        if (child != 0u) call_here(rt, ctx, 0x08AE2088u);
    }
}
void func_08ADBD84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t fp = G[30]; { GuestFrame frame(ctx, 0x30u); G[30] = G[29]; G[20] = G[4]; G[18] = 0u; call_here(rt, ctx, 0x08AEB808u); G[3] = 0x08D40000u; G[2] = word(rt, 0x08D40630u); G[2] = ((G[2] << 2) + 0xFu) & 0xFFFFFFF0u; G[29] -= G[2]; G[4] = G[29]; call_here(rt, ctx, 0x08ADB39Cu); G[19] = G[2]; call_here(rt, ctx, 0x08AEB82Cu); G[16] = G[29]; G[2] = 0u; if (static_cast<std::int32_t>(G[19]) > 0) { G[17] = word(rt, G[16]); for (;;) { G[18] += 1u; G[5] = G[20]; G[2] = word(rt, G[17] + 0x18u); G[16] += 4u; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B35FD8u); if (G[2] == 0u) { G[2] = word(rt, G[17] + 8u); break; } } G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; if (G[2] == 0u) { G[2] = 0u; break; } G[17] = word(rt, G[16]); } } G[29] = G[30]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[30] = fp; }
// Calls 0x08ADDCD4 for the item and, when it exists, sets its index (+0x22, sign-extended halfword): a non-negative index goes to
// 0x08ADA528 and the field is then set to -1. For a2 > 0 the index is passed through 0x08ADA488, and a non-negative result runs the
// handler of the item's table (+0x90, +0x1C) and 0x08ADA644 on the index.
void func_08AE0830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a1 = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[5] = 0x08C91198u;
    call_here(rt, ctx, 0x08ADDCD4u);
    const u32 item = ctx.gpr[2];
    if (item != 0u) {
        ctx.gpr[2] = sext(load16(item + 0x22u), 16);
        const u32 index = ctx.gpr[2];
        ctx.gpr[4] = index;
        if (static_cast<s32>(index) >= 0) {
            call_here(rt, ctx, 0x08ADA528u);
            ctx.gpr[2] = 0xFFFFFFFFu;
            store16(item + 0x22u, ctx.gpr[2]);
        }
        ctx.gpr[4] = a1;
        ctx.gpr[5] = count;
        ctx.gpr[6] = a3;
        if (static_cast<s32>(count) > 0) {
            call_here(rt, ctx, 0x08ADA488u);
            const u32 result = sext(ctx.gpr[2], 16);
            store16(item + 0x22u, ctx.gpr[2]);
            if (static_cast<s32>(result) >= 0) {
                ctx.gpr[2] = word(rt, item + 0x90u);
                ctx.gpr[4] = item;
                ctx.gpr[5] = frame.at(0u);
                ctx.gpr[2] = word(rt, ctx.gpr[2] + 0x1Cu);
                ctx.gpr[6] = frame.at(4u);
                if (ctx.gpr[2] != 0u) {
                    call_here(rt, ctx, ctx.gpr[2]);
                    ctx.gpr[5] = word(rt, frame.at(0u));
                    ctx.gpr[6] = word(rt, frame.at(4u));
                    ctx.gpr[4] = sext(load16(item + 0x22u), 16);
                    call_here(rt, ctx, 0x08ADA644u);
                }
            }
        }
    }
}
// Walks the list at 0x08D40938 (its head is also left in a2). For each entry whose key (+0x12 halfword) equals the key of the node
// at a0's parent +0x10, walks the sub-list at +0x18 and calls 0x08AE85E8 with a1 on each element still live (the next one's +8 is
// not negative). v0 ends as the flag of the last test.
void func_08AE4568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 head = word(rt, 0x08D40938u);
    ctx.gpr[6] = head;
    const u32 parent = word(rt, self + 0x10u);
    ctx.gpr[2] = word(rt, head + 8u);
    const u32 node = word(rt, parent + 0x10u);
    ctx.gpr[2] = static_cast<s32>(ctx.gpr[2]) < 0 ? 1u : 0u;
    u32 cursor = ctx.gpr[2] == 0u ? head : 0u;
    const u32 key = sext(load16(node + 0x12u), 16);
    while (cursor != 0u) {
        ctx.gpr[2] = word(rt, cursor + 0x10u);
        if (sext(load16(ctx.gpr[2] + 0x12u), 16) == key) {
            const u32 inner_head = word(rt, cursor + 0x18u);
            ctx.gpr[2] = word(rt, inner_head + 8u);
            ctx.gpr[2] = static_cast<s32>(ctx.gpr[2]) < 0 ? 1u : 0u;
            u32 element = ctx.gpr[2] == 0u ? inner_head : 0u;
            while (element != 0u) {
                ctx.gpr[4] = sext(load16(element + 0x1Au), 16);
                ctx.gpr[5] = a1;
                call_here(rt, ctx, 0x08AE85E8u);
                const u32 after = word(rt, element + 4u);
                ctx.gpr[2] = word(rt, after + 8u);
                ctx.gpr[2] = static_cast<s32>(ctx.gpr[2]) < 0 ? 1u : 0u;
                element = ctx.gpr[2] != 0u ? 0u : after;
            }
        }
        const u32 following = word(rt, cursor + 4u);
        ctx.gpr[2] = word(rt, following + 8u);
        ctx.gpr[2] = static_cast<s32>(ctx.gpr[2]) < 0 ? 1u : 0u;
        cursor = ctx.gpr[2] != 0u ? 0u : following;
    }
}
// 0x08AE86F8: walks a chain of nodes from the first node (self+4's word at +8 when it is not negative, else 0 and the function returns 1).
// For each node with float +0x20 < sum (sum = float at +0x1C plus the argument f12; the node's +0x1C takes sum in both cases):
// 0x08AE6DCC is called on it; otherwise a point is computed from the halfwords at +0x16 and +0x18 and the float at +0x24, and
// 0x08AE6920 gets (word +0x10, halfword +0x14, the point's truncated value). The next node is the parent (word at +4) when its
// word at +8 is not negative, otherwise the walk ends. The result is that of the last call.
void func_08AE86F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{52u, 0x10u}, {16u, 0x0u}});
    const float argument = ctx.fpr[12];
    ctx.fpr[20] = argument;
    const u32 probe = word(rt, ctx.gpr[4] + 4u);
    if (static_cast<s32>(word(rt, probe + 8u)) < 0) {
        ctx.gpr[2] = 1u;
        return;
    }
    u32 node = probe;
    while (node != 0u) {
        const float sum = float_at(rt, node + 0x1Cu) + argument;
        put_float(rt, node + 0x1Cu, sum);
        const u32 parent = word(rt, node + 4u);
        const u32 next = static_cast<s32>(word(rt, parent + 8u)) < 0 ? 0u : parent;
        const float limit = float_at(rt, node + 0x20u);
        if (limit < sum) {
            ctx.gpr[4] = node;
            call_here(rt, ctx, 0x08AE6DCCu);
        } else {
            const float start = static_cast<float>(static_cast<std::int16_t>(load16(node + 0x18u)));
            const float factor = float_at(rt, node + 0x24u);
            const float end = static_cast<float>(static_cast<std::int16_t>(load16(node + 0x16u)));
            const float point = start + psp_mul(psp_mul(end - start, sum), factor);
            ctx.gpr[4] = word(rt, node + 0x10u);
            ctx.gpr[5] = static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int16_t>(load16(node + 0x14u))));
            ctx.gpr[6] = static_cast<u32>(trunc_w_s(point));
            call_here(rt, ctx, 0x08AE6920u);
        }
        node = next;
    }
}
// 0x08AF7148: leaf. When the flag byte at +0x17 is set: the weight is 256 * |self+0x10| / |float of the entry| (entry = word(+8) +
// 8 * halfword(+0xC)), and each of the halfword(+2) words of the source (entry + 4) is copied to the destination (word at a1 + 4) through
// blend_pair, which keeps its two channels (the weights sum to 256). The flag is cleared. Returns 0 (256 when the count is not positive).
namespace {
// The blend of 0x08AF7148 on the two 8-bit channels of each halfword pair (bits 0-7 and 16-23, then 8-15 and 24-31), with weight and
// 256 - weight as signed 64-bit products (the low word is what the asm keeps).
u32 blend_pair(u32 pixel, s32 weight) {
    const u32 rest = 256u - static_cast<u32>(weight);
    const u32 mask = 0x00FF00FFu;
    const u32 even = pixel & mask;
    const u32 odd = (pixel >> 8) & mask;
    const auto low_sum = [weight, rest](u32 channel) {
        const std::int64_t total = static_cast<std::int64_t>(weight) * channel + static_cast<std::int64_t>(static_cast<s32>(rest)) * channel;
        return static_cast<u32>(total);
    };
    const u32 even_mix = (low_sum(even) >> 8) & mask;
    const u32 odd_mix = low_sum(odd) & 0xFF00FF00u;
    return odd_mix | even_mix;
}
} // namespace

void func_08AF7148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    if (load8(self + 0x17u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 entry = word(rt, self + 8u) + (static_cast<u32>(load16(self + 0xCu)) << 3);
    const float ratio = float_at(rt, self + 0x10u) / std::fabs(float_at(rt, entry));
    const s32 weight = trunc_w_s(psp_mul(ratio, 256.0f));
    const s32 count = static_cast<s32>(load16(self + 2u));
    const u32 source = word(rt, entry + 4u);
    const u32 destination = word(rt, ctx.gpr[5] + 4u);
    ctx.gpr[2] = 0x100u;
    for (s32 k = 0; k < count; ++k) {
        const u32 offset = static_cast<u32>(k) * 4u;
        put(rt, destination + offset, blend_pair(word(rt, source + offset), weight));
        ctx.gpr[2] = 0u;
    }
    store8(self + 0x17u, 0u);
}
// Loads the block at self + 0x8FC through 0x08B344E0, then scans the 16 slots at self + 0x9B8 (stride 0x98) for the first free one:
// it fills the slot's header from the 4-byte record a1 (0x08C7AF00) and, for a non-negative result, fills the slot at self + 0x9D0
// through 0x08B7C830. The block is then passed to 0x08B3457C.
// 0x08B2FA04: 0x08B344E0 runs on self+0x8FC first. Then the first empty of the 15 slots at self+0x9B8 (stride 0x98; a slot is empty when
// the words at +8 and +0xC are both zero) takes the 4-byte value at a1 (word at +8), the bytes a1[4] and a1[5] (+0xC and +0xD) and its
// number j + 1 (+0x10). 0x08C7AF00 runs on a1 and a buffer at sp; when its result is not negative, 0x08B7C830 copies the buffer into the
// slot's data (self+0x9D0 + 0x98 j, length 0x80). Only the first empty slot is handled. The function returns the result of 0x08B3457C
// on self+0x8FC.
void func_08B2FA04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0xA0u); G[19] = G[4] + 0x8FCu; G[16] = G[4]; G[4] = G[19]; G[18] = G[5]; G[17] = G[16] + 0x9D0u; call_here(rt, ctx, 0x08B344E0u); G[7] = 1u; G[4] = 0x10u; G[6] = G[16] + 0x9B8u; for (;;) { G[2] = word(rt, G[16] + 0x9C0u); G[3] = word(rt, G[16] + 0x9C4u); G[2] |= G[3]; G[16] += 0x98u; if (G[2] == 0u) { G[2] = (load8(G[18]) | (load8(G[18] + 1u) << 8) | (load8(G[18] + 2u) << 16) | (load8(G[18] + 3u) << 24)); G[4] = G[18]; G[5] = frame.at(0u); put(rt, G[6] + 8u, G[2]); G[3] = load8(G[18] + 4u); store8(G[6] + 0xCu, G[3]); G[2] = load8(G[18] + 5u); put(rt, G[6] + 0x10u, G[7]); store8(G[6] + 0xDu, G[2]); call_here(rt, ctx, 0x08C7AF00u); if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[17]; G[5] = frame.at(0u); G[6] = 0x80u; call_here(rt, ctx, 0x08B7C830u); } break; } G[7] += 1u; G[6] += 0x98u; G[17] += 0x98u; if (G[7] == G[4]) break; } G[4] = G[19]; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Mode a1 == 1 runs the setup sequence (0x08B34DA8, 0x08B34D40, a counter at 0x08D69270 bumped and stored, 0x08B34D80, 0x08B34DA0).
// Mode 2 or a negative mode calls 0x08B34228. Then every entry of the list at 0x08D77404 whose +8 handler is set is called with
// a0 = mode and a1 = its +0xC value. Returns 0.
void func_08B34270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        if (mode == 1u) {
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08B34DA8u);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08B34D40u);
            const u32 count = word(rt, 0x08D69270u) + 1u;
            ctx.gpr[4] = frame.at(0u);
            ctx.gpr[5] = 0x08CE0000u;
            put(rt, 0x08CE0DA0u, count);
            put(rt, 0x08D69270u, count);
            call_here(rt, ctx, 0x08B34D80u);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08B34DA0u);
        } else if (mode == 2u || static_cast<s32>(mode) < 0) {
            call_here(rt, ctx, 0x08B34228u);
        }
        ctx.gpr[2] = 0x08D70000u;
        u32 node = word(rt, 0x08D77404u);
        while (node != 0u) {
            const u32 entry = word(rt, node + 4u);
            ctx.gpr[2] = word(rt, entry + 8u);
            ctx.gpr[4] = mode;
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[5] = word(rt, entry + 0xCu);
                call_here(rt, ctx, ctx.gpr[2]);
            }
            node = word(rt, node);
        }
        ctx.gpr[2] = 0u;
    }
}
// Hands out a0's buffer in chunks: while the total a2 is not used up, copies the chunk through 0x08B79A88 from the list at self + 0x20
// (offset self + 0x28, length self + 0x24), advances the buffer, and calls the handler at self[0] +0x14 when the chunk reaches the
// end. Returns a2 when it runs out, or the handler's negative answer.
void func_08B3E1A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 total = ctx.gpr[6];
    u32 running = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[2] = total;
        if (total != 0u) {
            u32 remaining = total;
            ctx.gpr[7] = word(rt, self + 0x28u);
            for (;;) {
                ctx.gpr[3] = word(rt, self + 0x24u) - ctx.gpr[7];
                ctx.gpr[2] = static_cast<s32>(ctx.gpr[3]) < static_cast<s32>(remaining) ? 1u : 0u;
                u32 amount = remaining;
                if (ctx.gpr[2] != 0u) {
                    amount = ctx.gpr[3];
                    remaining -= ctx.gpr[3];
                } else {
                    remaining = 0u;
                }
                ctx.gpr[4] = word(rt, self + 0x20u) + ctx.gpr[7];
                ctx.gpr[5] = running;
                ctx.gpr[6] = amount;
                call_here(rt, ctx, 0x08B79A88u);
                ctx.gpr[3] = word(rt, self + 0x28u);
                ctx.gpr[2] = word(rt, self + 0x24u);
                running += amount;
                ctx.gpr[3] += amount;
                ctx.gpr[4] = self;
                put(rt, self + 0x28u, ctx.gpr[3]);
                if (ctx.gpr[3] == ctx.gpr[2]) {
                    ctx.gpr[3] = word(rt, self);
                    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x14u);
                    call_here(rt, ctx, ctx.gpr[2]);
                    if (static_cast<s32>(ctx.gpr[2]) < 0) break;
                }
                if (remaining == 0u) {
                    ctx.gpr[2] = total;
                    break;
                }
                ctx.gpr[7] = word(rt, self + 0x28u);
            }
        }
    }
}
// Finds a flag: a non-zero byte at self + 0x20 (index 0), else the first non-zero byte at self + 0x21.. within the count at +0x24
// (index = its position). Then walks the chain at self[index], calling 0x08B3F9E0 with the key (a1) on each node's record at +0x12
// until one answers 0. Returns that record's value, or 0.
void func_08B3F144(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 count = word(rt, self + 0x24u);
    ctx.gpr[6] = count;
    u32 index = 0u;
    bool found = false;
    if (count != 0u) {
        if (load8(self + 0x20u) != 0u) {
            found = true;
        } else {
            u32 probe = self;
            u32 i = 0u;
            for (;;) {
                i += 1u;
                if (i == count) break;
                const u32 flag = load8(probe + 0x21u);
                probe += 1u;
                if (flag != 0u) {
                    index = i;
                    found = static_cast<s32>(i) >= 0;
                    break;
                }
            }
        }
        ctx.gpr[7] = index;
    }
    u32 result = 0u;
    if (found) {
        u32 node = word(rt, (index << 2) + self);
        if (node != 0u) {
            result = word(rt, node);
            for (;;) {
                ctx.gpr[5] = key;
                ctx.gpr[4] = result + 0x12u;
                call_here(rt, ctx, 0x08B3F9E0u);
                if (ctx.gpr[2] != 0u) break;
                node = word(rt, node + 8u);
                if (node == 0u) {
                    result = 0u;
                    break;
                }
                result = word(rt, node);
            }
        }
    }
    ctx.gpr[2] = result;
}
// Loads the block at self + 0x12C through 0x08B344E0, then scans the table at self + 0x454 (count at +0x480) for the byte flag at
// +0x400 and the id at +0x200 equal to a1. A match gives the record at table[index]; when it is non-null its target is passed
// to 0x08B3457C with a1 = the index. Returns the target, or 0.
// 0x08B415E4: 0x08B344E0 runs on self+0x12C first. Then the table at self+0x454 (count at +0x480; a flag byte at +0x400 + i and a word at
// +0x200 + 4i per entry) is searched for the first live entry i whose word is a1. Found: the record pointer word(table + 4i) is followed
// once (p = word(record)); when p is set, 0x08B3457C runs on self+0x12C with v0 = p and the function returns word(p + 4). Otherwise (not
// found, or a null record or pointer) 0x08B3457C runs with v0 as the search left it, and the function returns 0.
void func_08B415E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x12Cu; G[16] = G[4] + 0x454u; G[4] = G[17]; G[18] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[6] = word(rt, G[16] + 0x480u); G[3] = G[16]; bool got = false; if (G[6] != 0u) { G[4] = G[16]; G[5] = 0u; for (;;) { G[2] = load8(G[3] + 0x400u); G[3] += 1u; if (G[2] != 0u) { G[2] = word(rt, G[4] + 0x200u); if (G[18] == G[2]) { G[2] = G[5] << 2; if (static_cast<std::int32_t>(G[5]) >= 0) { G[2] = word(rt, G[2] + G[16]); if (G[2] != 0u) { G[2] = word(rt, G[2]); G[4] = G[17]; if (G[2] != 0u) got = true; } } break; } } G[5] += 1u; G[4] += 4u; if (G[6] == G[5]) break; } } G[4] = G[17]; if (got) { G[16] = word(rt, G[2] + 4u); call_here(rt, ctx, 0x08B3457Cu); } else { call_here(rt, ctx, 0x08B3457Cu); G[16] = 0u; } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08B47C50 on self. When it answers non-zero, reads 6 bytes at self + 0x70 through 0x08B31AB4 and 0x08B31C14 (cleared
// first); when those succeed, decodes them into a record and calls the handler at vtable +0x38 of self's object, then sets the
// flag at self + 0x8C. Returns 1 when that happened, else 0.
void func_08B4655C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call_here(rt, ctx, 0x08B47C50u);
    u32 ok = 0u;
    ctx.gpr[4] = 0x08D69170u;
    if (ctx.gpr[2] != 0u) {
        const u32 buffer = self + 0x70u;
        call_here(rt, ctx, 0x08B31AB4u);
        ctx.gpr[4] = 0x08D69170u;
        ctx.gpr[5] = buffer;
        ctx.gpr[6] = 6u;
        if (ctx.gpr[2] != 0u) {
            for (u32 i = 0u; i < 6u; ++i) store8(buffer + i, 0u);
            call_here(rt, ctx, 0x08B31C14u);
            ctx.gpr[4] = self;
            if (ctx.gpr[2] != 0u) {
                const u32 value = load8(buffer) | (load8(buffer + 1u) << 8) | (load8(buffer + 2u) << 16) | (load8(buffer + 3u) << 24);
                const u32 mid = load8(buffer + 4u);
                const u32 tail = load8(buffer + 5u);
                ctx.gpr[5] = word(rt, self);
                ctx.gpr[9] = 0u;
                put(rt, frame.at(4u), 0u);
                put(rt, frame.at(0u), value);
                store8(frame.at(4u), mid);
                store8(frame.at(5u), tail);
                ctx.gpr[2] = word(rt, ctx.gpr[5] + 0x38u);
                ctx.gpr[6] = word(rt, frame.at(0u));
                ctx.gpr[7] = word(rt, frame.at(4u));
                call_here(rt, ctx, ctx.gpr[2]);
                store8(self + 0x8Cu, 1u);
                ok = 1u;
            }
        }
    }
    ctx.gpr[2] = ok;
}
// Calls the handler at vtable +0x14 of self, then searches the chain at self + 0x30 for a node whose key equals a1. On a hit, calls
// 0x08B3F7CC on a2 (with the node + 4) and on a3 (with node + 0x1A) when they are non-zero. Then the handler at vtable +0x18 of self
// is called and v0 = 1 on a hit, else 0.
void func_08B47708(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[6]; G[18] = G[4]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x14u); G[17] = G[5]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[18] + 0x30u); bool hit = false; while (G[3] != 0u) { G[16] = word(rt, G[3]); G[2] = word(rt, G[16]); if (G[17] == G[2]) { hit = true; break; } G[3] = word(rt, G[3] + 8u); } if (hit) { G[4] = G[19]; if (G[19] != 0u) { G[5] = G[16] + 4u; call_here(rt, ctx, 0x08B3F7CCu); } if (G[20] != 0u) { G[4] = G[20]; G[5] = G[16] + 0x1Au; call_here(rt, ctx, 0x08B3F7CCu); } } G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x18u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[2] = hit ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Compares two 2-word records: for each side, 0x08B75F68 on the length (+4 minus the stored word) and 0x08B75EDC / 0x08B75DA0 on
// the low byte and the record, with the slots of the frame. Returns 1 when the second value is smaller, -1 when the first is smaller,
// else 0.
void func_08B773C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 left_base = ctx.gpr[4];
    const u32 left = ctx.gpr[5];
    const u32 right = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[4] = (left + 4u) - word(rt, left + 4u);
    call_here(rt, ctx, 0x08B75F68u);
    const u32 low_left = ctx.gpr[2] & 0xFFu;
    ctx.gpr[4] = low_left;
    ctx.gpr[5] = left_base;
    call_here(rt, ctx, 0x08B75EDCu);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[6] = left + 8u;
    ctx.gpr[7] = frame.at(0u);
    ctx.gpr[4] = low_left;
    call_here(rt, ctx, 0x08B75DA0u);
    ctx.gpr[4] = (right + 4u) - word(rt, right + 4u);
    call_here(rt, ctx, 0x08B75F68u);
    const u32 low_right = ctx.gpr[2] & 0xFFu;
    ctx.gpr[4] = low_right;
    ctx.gpr[5] = left_base;
    call_here(rt, ctx, 0x08B75EDCu);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = low_right;
    ctx.gpr[6] = right + 8u;
    ctx.gpr[7] = frame.at(4u);
    call_here(rt, ctx, 0x08B75DA0u);
    const u32 first = word(rt, frame.at(0u));
    const u32 second = word(rt, frame.at(4u));
    if (second < first) ctx.gpr[2] = 1u;
    else if (first < second) ctx.gpr[2] = 0xFFFFFFFFu;
    else ctx.gpr[2] = 0u;
}
void func_08B77D5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; const std::uint32_t fp = G[30]; { GuestFrame frame(ctx, 0x30u); G[23] = G[4]; call_here(rt, ctx, 0x08B79E68u); G[20] = word(rt, G[2] + 0x148u); if (G[20] != 0u) { G[30] = 1u; while (G[20] != 0u) { G[22] = word(rt, G[20] + 4u); G[4] = G[22] - 1u; G[21] = G[20] + 0x88u; if (static_cast<std::int32_t>(G[4]) >= 0) { G[3] = G[4] << 2; G[2] = G[20] + G[3]; G[17] = G[2] + 8u; G[18] = G[21] + G[3]; G[16] = G[30] << (G[4] & 31u); G[19] = 0u; for (;;) { G[2] = word(rt, G[21] + 0x80u) & G[16]; const bool arg = G[2] != 0u; G[2] = word(rt, G[17]); if (arg) { G[5] = word(rt, G[18]); G[4] = G[23]; G[19] += 1u; call_here(rt, ctx, G[2]); G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[17] -= 4u; G[18] -= 4u; if (G[19] == G[22]) break; } else { G[19] += 1u; G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); call_here(rt, ctx, G[2]); G[17] -= 4u; G[18] -= 4u; if (G[19] == G[22]) break; } } } G[20] = word(rt, G[20]); } } G[4] = G[23]; call_here(rt, ctx, 0x08B77654u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; G[30] = fp; }
void func_08BA61DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[6] = 0u; G[17] = G[5]; G[5] = frame.at(0u); G[16] = G[4]; G[3] = word(rt, G[4] + 8u); G[2] = sext(load16(G[3] + 0x7Au), 16); G[4] = frame.at(0u); G[1] = 0x3F800000u; if (static_cast<std::int32_t>(G[2]) > 0) { G[4] = G[3]; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0xCu), ctx.fpr[0]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); call_here(rt, ctx, 0x088854DCu); G[4] = frame.at(0u); G[5] = word(rt, G[16] + 8u); G[6] = frame.at(0u); } else { G[7] = word(rt, G[16] + 0x10u); G[5] = word(rt, G[16] + 0xCu); G[6] = frame.at(0u); G[2] = word(rt, G[7] + 0x30u); G[3] = G[2] + 4u; ctx.fpr[0] = float_at(rt, G[3] + 8u); ctx.fpr[1] = float_at(rt, G[2] + 4u); ctx.fpr[2] = float_at(rt, G[3] + 4u); put_float(rt, frame.at(8u), ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0u), ctx.fpr[1]); put_float(rt, frame.at(4u), ctx.fpr[2]); put_float(rt, frame.at(0xCu), ctx.fpr[0]); } call_here(rt, ctx, 0x08B4A774u); ctx.fpr[2] = float_at(rt, frame.at(4u)); ctx.fpr[1] = float_at(rt, frame.at(8u)); ctx.fpr[0] = float_at(rt, frame.at(0u)); put_float(rt, G[17] + 4u, ctx.fpr[2]); put_float(rt, G[17], ctx.fpr[0]); put_float(rt, G[17] + 8u, ctx.fpr[1]); } G[16] = s0; G[17] = s1; }
// Releases the object at a0: its vtable is set to 0x08CC18E0, a shared inner record at +0x1C loses a reference (and its destructors run
// when the count reaches zero, 0x08B8E5D8 / 0x08B35254 after), and its +8 slot is released the same way. Sets the vtable to 0x08CBF518.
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
HOT216(0x08BEAFC0u, func_08BEAFC0, Word);
HOT216(0x08B8CCF8u, func_08B8CCF8, Word);
HOT216(0x08BF06B8u, func_08BF06B8, Word);
HOT216(0x08BFBD4Cu, func_08BFBD4C, Word);
HOT216(0x08C075FCu, func_08C075FC, Word);
HOT216(0x08C0BE00u, func_08C0BE00, Word);
HOT216(0x08C14168u, func_08C14168, Word);
HOT216(0x08BF2584u, func_08BF2584, Word);
HOT216(0x08BFC4F8u, func_08BFC4F8, Word);
HOT216(0x08C00544u, func_08C00544, Word);
HOT216(0x08C03B28u, func_08C03B28, Word);
HOT216(0x08C05858u, func_08C05858, Word);
HOT216(0x08C0A0ECu, func_08C0A0EC, Word);
HOT216(0x08C10578u, func_08C10578, Word);
HOT216(0x08C13380u, func_08C13380, Word);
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
