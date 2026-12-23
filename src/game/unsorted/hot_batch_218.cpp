// Hot batch 218: fifty-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_218 {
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


// The `std::string` representation every empty string shares.
constexpr u32 kEmptyStreamText = 0x08D74FD0u;

// Drops one reference of the string whose characters start at `data` (representation at data - 0xC, count at data - 4): the shared
// empty representation is left alone, otherwise 0x08B60804 decrements the count and 0x08B8542C frees the representation at zero or
// below. a0 / a1 are left as the original leaves them (the pointer and -1, or the representation and the frame).
void drop_string_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 data) {
    const u32 representation = data - 0xCu;
    ctx.gpr[4] = data - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (representation == kEmptyStreamText) return;
    const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    ctx.gpr[4] = representation;
    ctx.gpr[5] = frame.at(0u);
    if (remaining <= 0) call_set(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
}

// 0x08A36364 and five copies (`use_field` false), 0x08A3E350 / 0x08A3E424 (`use_field` true): for a count a2 > 0, asks the member *a3
// (null message `text_member`) to write a string into the slot at sp + 8 (virtual +0xC), builds an object with `build` into the slot at
// sp + 4 from a1, takes it (null message `text_object`), hands the object (or its field +0x14) and the string to `apply`, releases the
// object slot (0x08A5B9EC) and drops the string.
void apply_string_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 text_member, u32 build, u32 text_object, u32 apply,
                         bool use_field) {
    const u32 target = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(4u);
    const u32 text_slot = frame.at(8u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 member = word(rt, holder);
    ctx.gpr[4] = text_member;
    if (member == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[2] = word(rt, member);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + 0xCu);
    call_set(rt, ctx, ctx.gpr[3], {text_slot, member});
    call_set(rt, ctx, build, {slot, target});
    const u32 object = word(rt, slot);
    ctx.gpr[4] = text_object;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 subject = use_field ? word(rt, object + 0x14u) : object;
    call_set(rt, ctx, apply, {subject, word(rt, text_slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    drop_string_reference(rt, ctx, frame, word(rt, text_slot));
}

// 0x088B3C40 / 0x088C4910: a static object's constructor guard (phase a0 == 1, priority a1 == 0xFFFF): a 64-bit counter at 0x08D75F48
// is incremented and only its first value (1, 0) goes on; when the flag byte at 0x08D75F50 is clear and 0x08B6441C accepts it, the
// record at 0x08D75F5C is filled in (0x1001 at +0x18, 0x08D75F68 at +0xC and +0x14, zero elsewhere), 0x08B64494 runs and the
// function tail-calls 0x08B77B1C with `registered`.
void guard_static_init(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 registered) {
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        ctx.gpr[8] = phase;
        if (phase == 1u) {
            ctx.gpr[9] = 0x08D70000u;
            ctx.gpr[2] = 0xFFFFu;
            if (priority == 0xFFFFu) {
                const u32 low = word(rt, 0x08D75F48u);
                const u32 high = word(rt, 0x08D75F4Cu);
                const u32 next_low = low + 1u;
                const u32 carry = next_low < low ? 1u : 0u;
                const u32 next_high = carry + high;
                ctx.gpr[2] = low;
                ctx.gpr[3] = high;
                ctx.gpr[6] = next_low;
                ctx.gpr[4] = carry;
                ctx.gpr[7] = next_high;
                put(rt, 0x08D75F48u, next_low);
                put(rt, 0x08D75F4Cu, next_high);
                if (next_low == phase && next_high == 0u) {
                    ctx.gpr[4] = 0x08D70000u;
                    const u32 flag = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(0x08D75F50u))));
                    ctx.gpr[2] = flag;
                    if (flag == 0u) {
                        ctx.gpr[4] = 0x08D75F50u;
                        const u32 accepted = call_set(rt, ctx, 0x08B6441Cu, {0x08D75F50u});
                        constexpr u32 record = 0x08D75F5Cu;
                        ctx.gpr[6] = 0x08D70000u;
                        ctx.gpr[5] = record;
                        ctx.gpr[3] = 0x08D75F68u;
                        ctx.gpr[4] = 0x08D75F50u;
                        if (accepted != 0u) {
                            put(rt, record + 0x18u, 0x1001u);
                            put(rt, record + 0xCu, 0x08D75F68u);
                            put(rt, record + 0x10u, 0u);
                            put(rt, record + 4u, 0u);
                            put(rt, record + 8u, 0u);
                            put(rt, record + 0x14u, 0x08D75F68u);
                            put(rt, record + 0x1Cu, 0u);
                            put(rt, record + 0x20u, 0u);
                            put(rt, record + 0x24u, 0u);
                            put(rt, record, 0u);
                            call_here(rt, ctx, 0x08B64494u);
                            ctx.gpr[4] = registered;
                            tail = 0x08B77B1Cu;
                        }
                    }
                }
            }
        }
    }
    if (tail != 0u) jump(ctx, tail);
}

// 0x0899AD34 / 0x08A0D584: scales the integer rectangle `query` fills into the slots at sp (x, y, w, h) by the floats (f12, f13) in
// the original's order, rounds each product +0.5 toward zero and hands the four integers to `apply` with the object in a0.
// f20 / f21 (the scale copies) are restored.
void scale_rectangle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 query, u32 apply) {
    const u32 self = ctx.gpr[4];
    const float saved_f20 = ctx.fpr[20];
    const float saved_f21 = ctx.fpr[21];
    {
        GuestFrame frame(ctx, 0x30u);
        const float scale_x = ctx.fpr[12];
        const float scale_y = ctx.fpr[13];
        ctx.fpr[21] = scale_y;
        ctx.fpr[20] = scale_x;
        call_here(rt, ctx, 0x08A004F8u);
        call_set(rt, ctx, query, {self, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
        auto as_int = [&](u32 slot) { return static_cast<float>(static_cast<s32>(std::bit_cast<u32>(float_at(rt, slot)))); };
        const float half = 0.5f;
        const float x = psp_mul(scale_x, as_int(frame.at(0u))) + half;
        const float y = psp_mul(scale_x, as_int(frame.at(4u))) + half;
        const float w = psp_mul(scale_y, as_int(frame.at(8u))) + half;
        const float h = psp_mul(scale_y, as_int(frame.at(0xCu))) + half;
        const u32 x_int = static_cast<u32>(trunc_w_s(x));
        const u32 y_int = static_cast<u32>(trunc_w_s(y));
        const u32 w_int = static_cast<u32>(trunc_w_s(w));
        const u32 h_int = static_cast<u32>(trunc_w_s(h));
        ctx.fpr[0] = half;
        ctx.fpr[3] = std::bit_cast<float>(x_int);
        ctx.fpr[20] = std::bit_cast<float>(y_int);
        ctx.fpr[2] = std::bit_cast<float>(w_int);
        ctx.fpr[21] = std::bit_cast<float>(h_int);
        put(rt, frame.at(4u), y_int);
        put(rt, frame.at(0xCu), h_int);
        put(rt, frame.at(0u), x_int);
        put(rt, frame.at(8u), w_int);
        call_set(rt, ctx, apply, {self, x_int, y_int, w_int, h_int});
    }
    ctx.fpr[20] = saved_f20;
    ctx.fpr[21] = saved_f21;
}

// 0x088098AC: for a count a2 > 0, builds a string into the slot at sp + 8 (0x08A3A9D0 at sp), copies a3 into the slot at sp + 4
// (0x08A76ABC) and, when the count is at least 2 and the slot at sp + 8 is not a3 + 4, the second element a3 + 4 into it (0x08A5BAD8);
// the object at sp (null message 0x08C98178; a2 reloaded when null) gets 0x08A3B330 with the callback 0x08809740 and both slots,
// and the three slots are released (0x08A5B9EC).
void bind_callback_strings(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 pair = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 object_slot = frame.at(0u);
    const u32 first_slot = frame.at(4u);
    const u32 second_slot = frame.at(8u);
    ctx.gpr[4] = object_slot;
    if (static_cast<s32>(count) <= 0) return;
    call_here(rt, ctx, 0x08A3A9D0u);
    call_set(rt, ctx, 0x08A76ABCu, {first_slot, pair});
    call_set(rt, ctx, 0x08A76AA0u, {second_slot});
    ctx.gpr[2] = static_cast<s32>(count) < 2 ? 1u : 0u;
    ctx.gpr[3] = pair + 4u;
    ctx.gpr[4] = second_slot;
    if (static_cast<s32>(count) >= 2 && second_slot != pair + 4u) call_set(rt, ctx, 0x08A5BAD8u, {second_slot, word(rt, pair + 4u)});
    const u32 object = word(rt, object_slot);
    ctx.gpr[4] = 0x08C98178u;
    ctx.gpr[6] = object;
    if (object == 0u) {
        call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[6] = word(rt, object_slot);
    }
    call_set(rt, ctx, 0x08A3B330u, {object, 0x08809740u, ctx.gpr[6], first_slot, second_slot});
    call_set(rt, ctx, 0x08A5B9ECu, {second_slot});
    call_set(rt, ctx, 0x08A5B9ECu, {first_slot});
    call_set(rt, ctx, 0x08A5B9ECu, {object_slot});
}

// 0x088299A4: for a count a2 > 0, builds an object into the slot at sp (0x088297A8), asks it for a value (0x088294D0, null message
// 0x08C9A2F8), releases the slot, fills the slot at sp + 4 from a3 (0x08A449B8) and calls 0x0885E164 with the value, the field +0x14
// of that object and its field +0x18 (null message 0x08C9A304, checked twice as the original loads it twice).
void apply_object_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(0u);
    const u32 second_slot = frame.at(4u);
    ctx.gpr[4] = slot;
    if (static_cast<s32>(count) <= 0) return;
    call_here(rt, ctx, 0x088297A8u);
    const u32 object = word(rt, slot);
    ctx.gpr[4] = 0x08C9A2F8u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 value = call_set(rt, ctx, 0x088294D0u, {object});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    call_set(rt, ctx, 0x08A449B8u, {second_slot, source});
    const u32 first = word(rt, second_slot);
    ctx.gpr[4] = 0x08C9A304u;
    if (first == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 second = word(rt, second_slot);
    ctx.gpr[4] = 0x08C9A304u;
    const u32 field = word(rt, first + 0x14u);
    if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    call_set(rt, ctx, 0x0885E164u, {value, field, word(rt, second + 0x18u)});
    call_set(rt, ctx, 0x08A5B9ECu, {second_slot});
}

// 0x08824924: for a count a2 >= 2, builds an object into the slot at sp (0x088248E4, null message 0x08C99B4C), keeps its field +0x14,
// releases the slot, asks the two members *a3 and *(a3 + 4) (null message 0x08C99B24) for a value each (virtual +0x3C) and calls
// 0x0885C0E8 with the field and both values.
void apply_member_values(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(0u);
    ctx.gpr[6] = static_cast<s32>(count) < 2 ? 1u : 0u;
    ctx.gpr[4] = slot;
    if (static_cast<s32>(count) < 2) return;
    call_here(rt, ctx, 0x088248E4u);
    const u32 object = word(rt, slot);
    ctx.gpr[4] = 0x08C99B4Cu;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = slot;
    const u32 field = word(rt, object + 0x14u);
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 first = word(rt, holder);
    ctx.gpr[4] = 0x08C99B24u;
    if (first == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[3] = word(rt, first);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
    const u32 first_value = call_set(rt, ctx, ctx.gpr[2], {first});
    const u32 second = word(rt, holder + 4u);
    ctx.gpr[4] = 0x08C99B24u;
    if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[3] = word(rt, second);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
    const u32 second_value = call_set(rt, ctx, ctx.gpr[2], {second});
    call_set(rt, ctx, 0x0885C0E8u, {field, first_value, second_value});
}



// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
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

// 08828024: Same as 088280F8, 088281CC and 088282A0 (each with its own 0x0885C3xx call). Builds a message object in the slot at sp + 4 (0x088248E4), takes its text (null message 0x08C99B4C), releases
// the slot, passes the text to 0x0885C398u and keeps its result, then asks 0x08824774 with the slot at sp + 8 and calls 0x08A52AB8 with
// that slot's message and the result. Releases the owner (0x08A5BAD8 when it is not the scratch slot) and both slots.
void func_08828024(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; G[19] = frame.at(8u); call_here(rt, ctx, 0x088248E4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C99B4Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885C398u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08824774u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08C9A1A8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16]; G[6] = G[17]; G[7] = 0xFFFFFFFFu; G[8] = 0u; G[9] = 0u; call_here(rt, ctx, 0x08A52AB8u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_088B3C40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { guard_static_init(rt, ctx, 0x088B276Cu); }
void func_0899AD34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scale_rectangle(rt, ctx, 0x0899A9E4u, 0x0899AC9Cu); }
// 089F9234: Calls 0x089F7C44 on the owner. Calls 0x089FA09C on the slot at sp + 4, then the virtual +8 of the object at *a1 with a record at sp + 0x14 (fields
// at sp + 0x14..0x20). When the stored element is not the static base 0x08D74FD0, 0x08B60804 runs and, if it returns <= 0, 0x08B8542C
// follows. Then 0x089F7C44u with the owner and the slot, and 0x089F9B74 with the slot.
void func_089F9234(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x38u), G[18]); put(rt, frame.at(0x30u), G[16]); put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x40u), G[31]); put(rt, frame.at(0x34u), G[17]); G[18] = frame.at(4u); G[16] = 0x08D74FD0u; G[19] = G[4]; G[4] = G[18]; G[17] = G[5]; call_here(rt, ctx, 0x089FA09Cu); G[2] = G[16] + 0xCu; G[6] = word(rt, G[17]); put(rt, frame.at(0x18u), G[2]); G[3] = 0xFFFFFFFFu; G[2] = 0x08CCFCB0u; put(rt, frame.at(0x1Cu), G[3]); G[4] = G[17]; put(rt, frame.at(0x14u), G[2]); put(rt, frame.at(0x20u), G[18]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x14u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x18u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x14u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[19]; G[5] = G[18]; call_here(rt, ctx, 0x089F7C44u); G[4] = G[18]; call_here(rt, ctx, 0x089F9B74u); G[18] = word(rt, frame.at(0x38u)); G[16] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x3Cu)); G[17] = word(rt, frame.at(0x34u)); } }
void func_08A36364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_string_member(rt, ctx, 0x08CACEB8u, 0x08A354ECu, 0x08CACF04u, 0x08A350C4u, false); }
// func_08A36364 with other constants:
void func_08A45330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_string_member(rt, ctx, 0x08CADDF4u, 0x08A449B8u, 0x08CADE28u, 0x08A44710u, false); }
void func_08A3E350(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_string_member(rt, ctx, 0x08CAD898u, 0x08A3D8B0u, 0x08CAD8CCu, 0x08B0C174u, true); }
// 08A5E338: Element at the owner's +0x18 / +0x1C; the 0x50 slot of the object's vtable. For the record a3 points at, asks the object it holds (vtable +50) through a0 with null message 0x08CB0080u,
// takes the second record of the owner (+0x18 / +0x1C) and asks it the same way, calls 0x08B702B4u with both results, then
// 0x08A5DEE8u with the first result; releases the target (0x08A5BAD8 when it is not the scratch slot) and the slot (0x08A5B9EC).
void func_08A5E338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); G[19] = G[4]; G[4] = 0x08CB0080u; G[18] = G[7]; G[16] = word(rt, G[7]); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[18]); G[4] = 0x08CB0080u; G[18] = word(rt, G[19] + 0x18u); G[19] = word(rt, G[19] + 0x1Cu); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B702B4u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// 088280F8: Copy of 08828024 with 0x0885C3A4. Builds a message object in the slot at sp + 4 (0x088248E4), takes its text (null message 0x08C99B4C), releases
// the slot, passes the text to 0x0885C3A4u and keeps its result, then asks 0x08824774 with the slot at sp + 8 and calls 0x08A52AB8 with
// that slot's message and the result. Releases the owner (0x08A5BAD8 when it is not the scratch slot) and both slots.
void func_088280F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; G[19] = frame.at(8u); call_here(rt, ctx, 0x088248E4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C99B4Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885C3A4u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08824774u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08C9A1A8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16]; G[6] = G[17]; G[7] = 0xFFFFFFFFu; G[8] = 0u; G[9] = 0u; call_here(rt, ctx, 0x08A52AB8u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
// 088281CC: Copy of 08828024 with 0x0885C3B0. Builds a message object in the slot at sp + 4 (0x088248E4), takes its text (null message 0x08C99B4C), releases
// the slot, passes the text to 0x0885C3B0u and keeps its result, then asks 0x08824774 with the slot at sp + 8 and calls 0x08A52AB8 with
// that slot's message and the result. Releases the owner (0x08A5BAD8 when it is not the scratch slot) and both slots.
void func_088281CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; G[19] = frame.at(8u); call_here(rt, ctx, 0x088248E4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C99B4Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885C3B0u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08824774u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08C9A1A8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16]; G[6] = G[17]; G[7] = 0xFFFFFFFFu; G[8] = 0u; G[9] = 0u; call_here(rt, ctx, 0x08A52AB8u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
// 088282A0: Copy of 08828024 with 0x0885C3BC. Builds a message object in the slot at sp + 4 (0x088248E4), takes its text (null message 0x08C99B4C), releases
// the slot, passes the text to 0x0885C3BCu and keeps its result, then asks 0x08824774 with the slot at sp + 8 and calls 0x08A52AB8 with
// that slot's message and the result. Releases the owner (0x08A5BAD8 when it is not the scratch slot) and both slots.
void func_088282A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; G[19] = frame.at(8u); call_here(rt, ctx, 0x088248E4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C99B4Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885C3BCu); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08824774u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08C9A1A8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16]; G[6] = G[17]; G[7] = 0xFFFFFFFFu; G[8] = 0u; G[9] = 0u; call_here(rt, ctx, 0x08A52AB8u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_088C4910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { guard_static_init(rt, ctx, 0x088C4868u); }
void func_08A0D584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scale_rectangle(rt, ctx, 0x08A0D048u, 0x08A0D51Cu); }
// 089F9308: Copy of 089F9234 with 0x089F7BD4 as its call. Calls 0x089FA09C on the slot at sp + 4, then the virtual +8 of the object at *a1 with a record at sp + 0x14 (fields
// at sp + 0x14..0x20). When the stored element is not the static base 0x08D74FD0, 0x08B60804 runs and, if it returns <= 0, 0x08B8542C
// follows. Then 0x089F7BD4u with the owner and the slot, and 0x089F9B74 with the slot.
void func_089F9308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x38u), G[18]); put(rt, frame.at(0x30u), G[16]); put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x40u), G[31]); put(rt, frame.at(0x34u), G[17]); G[18] = frame.at(4u); G[16] = 0x08D74FD0u; G[19] = G[4]; G[4] = G[18]; G[17] = G[5]; call_here(rt, ctx, 0x089FA09Cu); G[2] = G[16] + 0xCu; G[6] = word(rt, G[17]); put(rt, frame.at(0x18u), G[2]); G[3] = 0xFFFFFFFFu; G[2] = 0x08CCFCB0u; put(rt, frame.at(0x1Cu), G[3]); G[4] = G[17]; put(rt, frame.at(0x14u), G[2]); put(rt, frame.at(0x20u), G[18]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x14u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x18u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x14u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[19]; G[5] = G[18]; call_here(rt, ctx, 0x089F7BD4u); G[4] = G[18]; call_here(rt, ctx, 0x089F9B74u); G[18] = word(rt, frame.at(0x38u)); G[16] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x3Cu)); G[17] = word(rt, frame.at(0x34u)); } }
void func_08A36438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_string_member(rt, ctx, 0x08CACEB8u, 0x08A354ECu, 0x08CACF04u, 0x08A34F44u, false); }
void func_08A3A1F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_string_member(rt, ctx, 0x08CAD478u, 0x08A39AF0u, 0x08CAD480u, 0x08A39E64u, false); }
void func_08A3BB0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_string_member(rt, ctx, 0x08CAD518u, 0x08A3A9D0u, 0x08CAD544u, 0x08A3A398u, false); }
void func_08A3BBE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_string_member(rt, ctx, 0x08CAD518u, 0x08A3A9D0u, 0x08CAD544u, 0x08A3A348u, false); }
void func_08A3BCB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_string_member(rt, ctx, 0x08CAD518u, 0x08A3A9D0u, 0x08CAD544u, 0x08A3A66Cu, false); }
void func_08A3E424(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_string_member(rt, ctx, 0x08CAD898u, 0x08A3D8B0u, 0x08CAD8CCu, 0x08A3D710u, true); }
// 08A5E40C: copy of 08A5E338 with 0x08B708C4 as the middle call. For the record a3 points at, asks the object it holds (vtable +50) through a0 with null message 0x08CB0080u,
// takes the second record of the owner (+0x18 / +0x1C) and asks it the same way, calls 0x08B708C4u with both results, then
// 0x08A5DEE8u with the first result; releases the target (0x08A5BAD8 when it is not the scratch slot) and the slot (0x08A5B9EC).
void func_08A5E40C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); G[19] = G[4]; G[4] = 0x08CB0080u; G[18] = G[7]; G[16] = word(rt, G[7]); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[18]); G[4] = 0x08CB0080u; G[18] = word(rt, G[19] + 0x18u); G[19] = word(rt, G[19] + 0x1Cu); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B708C4u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// 08A835B0: Element as 08A5E338 but the 0x40 slot and null message 0x08CB168C. For the record a3 points at, asks the object it holds (vtable +40) through a0 with null message 0x08CB168Cu,
// takes the second record of the owner (+0x18 / +0x1C) and asks it the same way, calls 0x08B6F518u with both results, then
// 0x08A83160u with the first result; releases the target (0x08A5BAD8 when it is not the scratch slot) and the slot (0x08A5B9EC).
void func_08A835B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); G[19] = G[4]; G[4] = 0x08CB168Cu; G[18] = G[7]; G[16] = word(rt, G[7]); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[18]); G[4] = 0x08CB168Cu; G[18] = word(rt, G[19] + 0x18u); G[19] = word(rt, G[19] + 0x1Cu); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B6F518u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// 08A83684: copy of 08A835B0 with 0x08B6FBA4 as the middle call. For the record a3 points at, asks the object it holds (vtable +40) through a0 with null message 0x08CB168Cu,
// takes the second record of the owner (+0x18 / +0x1C) and asks it the same way, calls 0x08B6FBA4u with both results, then
// 0x08A83160u with the first result; releases the target (0x08A5BAD8 when it is not the scratch slot) and the slot (0x08A5B9EC).
void func_08A83684(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); G[19] = G[4]; G[4] = 0x08CB168Cu; G[18] = G[7]; G[16] = word(rt, G[7]); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[18]); G[4] = 0x08CB168Cu; G[18] = word(rt, G[19] + 0x18u); G[19] = word(rt, G[19] + 0x1Cu); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B6FBA4u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_088098AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bind_callback_strings(rt, ctx); }
void func_0880E024(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put_float(rt, frame.at(0x24u), ctx.fpr[21]); put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[19] = G[6]; G[18] = G[5]; G[17] = G[4]; ctx.fpr[21] = ctx.fpr[13]; ctx.fpr[20] = ctx.fpr[12]; G[16] = word(rt, G[4]); G[4] = G[5]; G[5] = G[6]; ctx.fpr[0] = float_at(rt, G[16] + 8u); G[3] = trunc_w_s(ctx.fpr[0]); ctx.fpr[1] = std::bit_cast<float>(G[3]); G[2] = G[3] - 1u; G[7] -= G[2]; G[7] <<= 4; G[16] += G[7]; ctx.fpr[12] = float_at(rt, G[16]); ctx.fpr[13] = float_at(rt, G[16] + 4u); ctx.fpr[14] = float_at(rt, G[16] + 8u); ctx.fpr[15] = float_at(rt, G[16] + 0xCu); call_here(rt, ctx, 0x089DB078u); G[2] = word(rt, G[17]); ctx.fpr[1] = float_at(rt, G[16] + 8u); ctx.fpr[0] = float_at(rt, G[16] + 0xCu); ctx.fpr[15] = float_at(rt, G[2] + 4u); ctx.fpr[14] = float_at(rt, G[2]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[15] = psp_mul(ctx.fpr[0], ctx.fpr[15]); ctx.fpr[14] = psp_mul(ctx.fpr[1], ctx.fpr[14]); ctx.fpr[13] = ctx.fpr[21]; G[4] = G[18]; G[5] = G[19]; call_here(rt, ctx, 0x089DAEA0u); G[2] = word(rt, G[17]); ctx.fpr[1] = float_at(rt, G[16] + 8u); ctx.fpr[0] = float_at(rt, G[2]); ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } ctx.fpr[20] = f20; ctx.fpr[21] = f21; }
void func_08824924(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_member_values(rt, ctx); }
void func_088299A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_object_field(rt, ctx); }
// 0x0883BFE8: for a count a1 > 0, hands a 0xF4-byte buffer on the stack and the words at 0x08C8821C to 0x08B36018, then calls the
// method at +0x4C of the object in the slot a2 (its result fills the buffer through 0x0893119C and 0x08930170), then 0x08A5DEE8; the object
// a0 is released through 0x08A5BAD8 when it differs from the buffer, and the buffer through 0x08A5B9EC.
void func_0883BFE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x120u);
        put(rt, frame.at(0x118u), ctx.gpr[18]);
        put(rt, frame.at(0x114u), ctx.gpr[17]);
        put(rt, frame.at(0x110u), ctx.gpr[16]);
        put(rt, frame.at(0x11Cu), ctx.gpr[31]);
        const u32 self = ctx.gpr[4];
        const u32 count = ctx.gpr[5];
        const u32 slot = ctx.gpr[6];
        const u32 text = frame.at(4u);
        ctx.gpr[2] = 0x08C90000u;
        ctx.gpr[3] = 0x08C8821Cu;
        ctx.gpr[4] = frame.at(0x10u);
        ctx.gpr[6] = 0xF4u;
        if (static_cast<s32>(count) > 0) {
            ctx.gpr[7] = word(rt, 0x08C8821Cu + 8u);
            ctx.gpr[2] = word(rt, 0x08C8821Cu);
            ctx.gpr[3] = word(rt, 0x08C8821Cu + 4u);
            ctx.gpr[5] = 0u;
            put(rt, frame.at(4u), ctx.gpr[2]);
            put(rt, frame.at(8u), ctx.gpr[3]);
            put(rt, frame.at(0xCu), ctx.gpr[7]);
            call_here(rt, ctx, 0x08B36018u);
            const u32 object = word(rt, slot);
            ctx.gpr[4] = 0x08C9BD48u;
            if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[3] = word(rt, object);
            const u32 method = word(rt, ctx.gpr[3] + 0x4Cu);
            ctx.gpr[2] = method;
            ctx.gpr[4] = object;
            call_here(rt, ctx, method);
            ctx.gpr[4] = ctx.gpr[2];
            ctx.gpr[5] = text;
            ctx.gpr[6] = 0x100u;
            call_here(rt, ctx, 0x0893119Cu);
            ctx.gpr[4] = text;
            call_here(rt, ctx, 0x08930170u);
            ctx.gpr[6] = ctx.gpr[2];
            ctx.gpr[4] = frame.at(0u);
            ctx.gpr[7] = ctx.gpr[3];
            call_here(rt, ctx, 0x08A5DEE8u);
            ctx.gpr[4] = self;
            if (self != frame.at(0u)) {
                ctx.gpr[5] = word(rt, frame.at(0u));
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
        ctx.gpr[18] = word(rt, frame.at(0x118u));
        ctx.gpr[17] = word(rt, frame.at(0x114u));
        ctx.gpr[16] = word(rt, frame.at(0x110u));
    }
}
// 0x08866CD0: keeps the float argument (f12) in f20 and, when the object at a0 + 0x5AC is set, calls 0x088FC1B4 and then builds a
// 0x60-byte frame record from the object's fields and the float: 0x088936C0 (its f0 becomes f12), 0x088FC13C, 0x08889F64 and 0x08916EFC.
void func_08866CD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float saved_f20 = ctx.fpr[20];
    {
        GuestFrame frame(ctx, 0x60u);
        put(rt, frame.at(0x3Cu), ctx.gpr[19]);
        put(rt, frame.at(0x38u), ctx.gpr[18]);
        put(rt, frame.at(0x34u), ctx.gpr[17]);
        put(rt, frame.at(0x40u), ctx.gpr[31]);
        put(rt, frame.at(0x30u), ctx.gpr[16]);
        put_float(rt, frame.at(0x50u), ctx.fpr[20]);
        const u32 self = ctx.gpr[4];
        const u32 owner = self + 0x458Cu;
        const u32 slot = self + 0x45D4u;
        ctx.fpr[20] = ctx.fpr[12];
        ctx.gpr[2] = word(rt, self + 0x5ACu);
        if (ctx.gpr[2] != 0u) {
            const u32 table = word(rt, ctx.gpr[2] + 0x5C8u);
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x088FC1B4u);
            const u32 result = ctx.gpr[2];
            const u32 record = table + 0x1Cu;
            ctx.gpr[4] = self + 0x600u;
            ctx.gpr[3] = self + 0x44A0u;
            ctx.gpr[5] = self + 0x44DCu;
            ctx.gpr[6] = self + 0x44BCu;
            put(rt, frame.at(0xCu), result);
            put(rt, frame.at(0u), ctx.gpr[3]);
            put(rt, frame.at(4u), ctx.gpr[5]);
            put(rt, frame.at(8u), ctx.gpr[6]);
            put_float(rt, frame.at(0x1Cu), ctx.fpr[20]);
            put(rt, frame.at(0x10u), 0u);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            put(rt, frame.at(0x20u), 0u);
            store8(frame.at(0x24u), 0u);
            store8(frame.at(0x25u), 0u);
            call_here(rt, ctx, 0x088936C0u);
            ctx.fpr[12] = ctx.fpr[0];
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x088FC13Cu);
            ctx.gpr[4] = self + 0x4584u;
            ctx.gpr[5] = frame.at(0u);
            ctx.gpr[6] = slot;
            call_here(rt, ctx, 0x08889F64u);
            ctx.gpr[4] = self + 0x45DCu;
            ctx.gpr[6] = slot;
            ctx.gpr[7] = record;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08916EFCu);
        }
        ctx.gpr[19] = word(rt, frame.at(0x3Cu));
        ctx.gpr[18] = word(rt, frame.at(0x38u));
        ctx.gpr[17] = word(rt, frame.at(0x34u));
        ctx.gpr[16] = word(rt, frame.at(0x30u));
    }
    ctx.fpr[20] = saved_f20;
}
void func_0886A464(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[6] &= 0xFFu; G[20] = G[7]; G[16] = G[5]; if (G[6] != 0u) { G[2] = word(rt, G[4] + 4u); G[19] = G[2] + 0x4210u; G[17] = G[2] + 0xCu; G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[3] = load16(G[17] + 0x4200u); G[7] = load16(G[17] + 0x4202u); G[5] = G[16]; G[4] = G[3] << 7; G[2] = G[3] << 2; G[2] += G[4]; G[3] += 1u; G[16] = G[17] + G[2]; G[18] = G[3] & 0x7Fu; G[4] = G[16] + 5u; G[6] = 0x7Eu; if (G[7] != G[18]) { store8(G[16] + 4u, 0u); call_here(rt, ctx, 0x08B7C830u); G[4] = G[19]; put(rt, G[16], G[20]); store16(G[17] + 0x4200u, G[18]); } else { G[4] = G[19]; } tail = 0x08B3457Cu; } else { G[4] = word(rt, G[4] + 4u) + 8u; tail = 0x088750ACu; } G[20] = word(rt, frame.at(0x10u)); G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } jump(ctx, tail); }
// 0x0886BB40: puts the value (word a1) into the record of the object a0 (+0xF0) and links the record at a1 + 4 into its
// head slot (+0xF4), dropping the record that was the head (an intrusive count at +4 and +8 with the virtuals +8 / +0xC when it
// reaches zero). v0 is the object's list node (+4) unless the link changed it (1, or the last release's result).
void func_0886BB40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x0u), G[16]); G[2] = word(rt, G[4] + 4u); G[3] = word(rt, G[5]); G[4] = word(rt, G[2] + 0xF4u); put(rt, G[2] + 0xF0u, G[3]); G[17] = word(rt, G[5] + 4u); G[18] = G[2] + 0xF4u; if (G[17] != G[4]) { if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[16] = word(rt, G[18]); G[3] = G[16] + 4u; if (G[16] != 0u) { G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } put(rt, G[18], G[17]); } G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } }
// 0x0886F0E0: when the flag byte at object +0x140 is set, runs the object's update over its three buffers (0x08872484, 0x08B4E9CC,
// 0x08AF4604, 0x088728B0, 0x08B4E734, 0x08AF4478 with 1.0, 0x08AF4504), otherwise does nothing. v0 is the flag (0) or the last call's.
void func_0886F0E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x120u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x110u}, {19u, 0x10Cu}, {18u, 0x108u}, {17u, 0x104u}, {16u, 0x100u}, {31u, 0x114u}});
    const u32 object = ctx.gpr[4];
    ctx.gpr[5] = object;
    const u32 buf_a = frame.at(0x40u);
    const u32 buf_b = frame.at(0xC0u);
    const u32 buf_c = frame.at(0x80u);
    const u32 member = object + 0xCu;
    const u32 flag = load8(object + 0x140u);
    ctx.gpr[2] = flag;
    if (flag != 0u) {
        ctx.gpr[4] = buf_c;
        call_here(rt, ctx, 0x08872484u);
        ctx.gpr[6] = object + 0x190u;
        ctx.gpr[4] = buf_c;
        ctx.gpr[5] = buf_c;
        call_here(rt, ctx, 0x08B4E9CCu);
        ctx.gpr[4] = buf_b;
        ctx.gpr[5] = member;
        call_here(rt, ctx, 0x08AF4604u);
        ctx.gpr[6] = object + 0x150u;
        ctx.gpr[5] = buf_b;
        ctx.gpr[4] = buf_b;
        call_here(rt, ctx, 0x08B4E9CCu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088728B0u);
        ctx.gpr[5] = buf_c;
        ctx.gpr[4] = buf_a;
        call_here(rt, ctx, 0x08B4E734u);
        ctx.gpr[4] = member;
        ctx.fpr[12] = std::bit_cast<float>(0x3F800000u);
        ctx.gpr[5] = buf_a;
        call_here(rt, ctx, 0x08AF4478u);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = buf_b;
        call_here(rt, ctx, 0x08B4E734u);
        ctx.gpr[4] = member;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08AF4504u);
    }
}
void func_088725E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] &= 0xFFu; G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); G[6] = G[4]; if (G[5] != 0u) { G[2] = word(rt, G[4] + 0x5Cu); const bool c = ctx.fpr[12] <= ctx.fpr[13]; G[2] += 0x24u; G[3] = word(rt, G[2] + 0x20u); put(rt, G[2] + 8u, 0u); G[3] &= ~3u; put(rt, G[2] + 0xCu, 0u); G[4] = word(rt, G[2] + 8u); G[5] = word(rt, G[2] + 0xCu); put(rt, G[2] + 0x20u, G[3]); put(rt, G[2] + 0x10u, G[4]); put(rt, G[2] + 0x14u, G[5]); put(rt, G[2] + 0x18u, G[4]); put(rt, G[2] + 0x1Cu, G[5]); G[3] = word(rt, G[6] + 0x5Cu); put_float(rt, G[3] + 0x28u, ctx.fpr[14]); G[2] = word(rt, G[6] + 0x5Cu); G[3] = G[2] + 0x24u; ctx.fpr[0] = float_at(rt, G[3] + 0x18u); put(rt, G[3] + 0xCu, 0u); put_float(rt, G[3] + 8u, ctx.fpr[0]); put_float(rt, G[3] + 0x1Cu, ctx.fpr[13]); put_float(rt, G[3] + 0x10u, ctx.fpr[1]); put_float(rt, G[3] + 0x14u, ctx.fpr[12]); if (c) put_float(rt, G[3] + 0x18u, ctx.fpr[1]); G[2] = word(rt, G[3] + 0x20u) | 3u; put(rt, G[3] + 0x20u, G[2]); } else { G[2] = word(rt, G[4] + 0x5Cu); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[2] += 0x24u; G[3] = word(rt, G[2] + 0x20u); put_float(rt, G[2] + 8u, ctx.fpr[0]); G[3] &= ~3u; put(rt, G[2] + 0xCu, 0u); G[4] = word(rt, G[2] + 8u); G[5] = word(rt, G[2] + 0xCu); put(rt, G[2] + 0x20u, G[3]); put(rt, G[2] + 0x10u, G[4]); put(rt, G[2] + 0x14u, G[5]); put(rt, G[2] + 0x18u, G[4]); put(rt, G[2] + 0x1Cu, G[5]); } G[4] = word(rt, G[6] + 0x5Cu); G[5] = G[6] + 0xCu; jump(ctx, 0x08872548u); }
// 0x08882854 (a0 = the object, a1 = a value; v0 = the handle word +0x16F0 when negative, else the last call's): clears the words +0x4C
// and +0x50 and, when the word +0x50 is set, releases it (count at +4 drops and at zero the virtual +8 runs, then the count at +8 drops and
// at zero the virtual +0xC runs). When the word +0x16F0 is not negative, 0x0886B080(a1) gives an object whose virtual +0x24 is called with
// (object, word +0x16F0) and +0x16F0 becomes -1.
void func_08882854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}, {16u, 0x0u}});
    ctx.gpr[18] = argument;
    ctx.gpr[17] = self;
    ctx.gpr[16] = word(rt, self + 0x50u);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    if (ctx.gpr[16] != 0u) {
        const u32 count = word(rt, ctx.gpr[16] + 0x4u);
        put(rt, ctx.gpr[16] + 0x4u, count - 1u);
        ctx.gpr[2] = 1u;
        if (count == 1u) {
            call_indirect(rt, ctx, word(rt, word(rt, ctx.gpr[16]) + 0x8u), {ctx.gpr[16]});
            const u32 second = word(rt, ctx.gpr[16] + 0x8u);
            put(rt, ctx.gpr[16] + 0x8u, second - 1u);
            ctx.gpr[2] = 1u;
            if (second == 1u) call_indirect(rt, ctx, word(rt, word(rt, ctx.gpr[16]) + 0xCu), {ctx.gpr[16]});
        }
    }
    const u32 handle = word(rt, self + 0x16F0u);
    ctx.gpr[2] = handle;
    if (static_cast<s32>(handle) >= 0) {
        const u32 target = call_set(rt, ctx, 0x0886B080u, {argument});
        call_indirect(rt, ctx, word(rt, word(rt, target) + 0x24u), {target, word(rt, self + 0x16F0u)});
        put(rt, self + 0x16F0u, 0xFFFFFFFFu);
    }
}
void func_0888531C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {31u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[19] = object;
    if (word(rt, object + 0x40u) == 0u) return;
    const u32 slot_address = object + 0x188u;
    ctx.gpr[2] = 0u;  // every exit from here on leaves v0 = 0 (the length, the header, the count or the comparison that ended it)
    if (word(rt, word(rt, slot_address) - 0xCu) == 0u) return;
    ctx.gpr[21] = slot_address;
    const u32 header = call_set(rt, ctx, 0x08AF8C54u, {word(rt, object + 0x40u), 0x1F4u});
    ctx.gpr[20] = header;
    if (header == 0u) return;
    // the 16-bit sign-extended count at header + 6 (`lh`)
    const auto count_at = [&](void) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(load16(header + 0x6u)))); };
    if (count_at() == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 base = header;
    u32 index = 0u;
    for (;;) {
        ctx.gpr[18] = base;
        const u32 node = call_set(rt, ctx, 0x08AF8C54u, {word(rt, object + 0x40u), word(rt, base + 0x8u)});
        index += 1u;
        base += 0x4u;
        ctx.gpr[16] = node;
        if (node != 0u && call_set(rt, ctx, 0x08B7B8C4u, {word(rt, node), word(rt, slot_address)}) == 0u) {
            put(rt, object + 0x18Cu, node);
            break;
        }
        if (!(index < count_at())) break;
    }
    ctx.gpr[2] = 0u;
}
// Finds the record matching the object's table: with the +0x40 block and a non-empty table at +0x188 it asks
// 0x08AF8C54 for the 0x1F4-kind header, then walks that header's count (the 16-bit sign-extended word at +6) asking
// 0x08AF8C54 for each entry at +8 + 4i and comparing it through 0x08B7B8C4 (entry's first word, table value). The
// first entry that matches answers zero from the comparison and is kept at +0x18C.
void func_0888B88C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0xB0u); put(rt, frame.at(0xA4u), G[17]); put(rt, frame.at(0xA0u), G[16]); put(rt, frame.at(0xA8u), G[31]); G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4] + 0xCu); call_here(rt, ctx, 0x0889417Cu); G[3] = word(rt, G[2]) & 2u; G[5] = G[17]; bool done = false; if (G[3] != 0u) { G[4] = word(rt, G[16] + 4u); call_here(rt, ctx, 0x088DB2C8u); G[4] = G[16]; G[6] = frame.at(0u); G[7] = 1u; G[8] = 0u; G[9] = 0u; if (G[2] != 0u) { G[3] = word(rt, G[16] + 4u); store16(frame.at(0u), G[17]); G[2] = word(rt, G[3] + 0x618u); store8(G[2], 0u); G[3] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[2] = word(rt, G[3] + 0x70u); G[5] += 4u; call_here(rt, ctx, G[2]); done = true; } } if (!done) { G[3] = G[17] << 4; G[2] = G[17] << 6; G[2] -= G[3]; G[4] = word(rt, G[16] + 0x34u); G[3] = G[2] << 3; G[2] += G[3]; G[2] += 0x1560u; G[4] += G[2]; G[3] = load16(G[4]); G[2] = 0x21u; G[5] = frame.at(8u); G[3] += 1u; store16(G[4], G[3]); G[4] = word(rt, G[16] + 0x18u); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0x10u), G[17]); call_here(rt, ctx, 0x088936A4u); } G[17] = word(rt, frame.at(0xA4u)); G[16] = word(rt, frame.at(0xA0u)); } }
// 0x088BF978: asks the object at a2 + 0x1C (vtable +0x24, a1 = a0 of the call) for a value; when that is not -1 and the flag in
// a1 is clear, it moves the record's float at +0x20 (1.0 minus it when the mode matches, else 1.0), swaps the bytes at +0x10 /
// +0x15 and calls 0x088BF82C, otherwise calls 0x088BF94C. v0 is 1 when it called, else 0.
void func_088BF978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0x0u), G[16]); G[19] = G[5] & 0xFFu; G[18] = G[4]; G[5] = G[18]; G[17] = G[6]; G[2] = word(rt, G[6] + 0x1Cu); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x24u); G[16] = word(rt, G[6] + 0x24u); call_here(rt, ctx, G[2]); G[6] = G[2]; G[2] = 0xFFFFFFFFu; G[3] = 0u; if (G[6] != G[2]) { G[4] = G[6]; G[5] = G[17]; if (G[19] == 0u) { G[2] = load8(G[16] + 0x15u); if (G[18] == G[2]) { ctx.fpr[1] = float_at(rt, G[16] + 0x20u); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1]; put_float(rt, G[16] + 0x20u, ctx.fpr[0]); } else { G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[16] + 0x20u, ctx.fpr[0]); } G[2] = load8(G[16] + 0x10u); G[4] = G[17]; store8(G[16] + 0x10u, G[6]); store8(G[16] + 0x15u, G[2]); call_here(rt, ctx, 0x088BF82Cu); G[3] = 1u; } else { call_here(rt, ctx, 0x088BF94Cu); G[3] = 1u; } } G[2] = G[3]; G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } }
// 0x088CF7DC (a0 = the object; v0 = the selected level 1..4, or the second call's result for level 0): 0x088FE518(object's word +0xC) and
// 0x088FB028(handle) run, then the integer at +0xAC converted to float and divided by that result picks a level from the ratios 0.25, 0.5,
// 0.75 and 1 (0, 1, 2, 3 and 4 respectively), stored at +0xE0; the same quotient is stored as a float at +0xDC.
void func_088CF7DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[16] = self;
    const u32 handle = call_set(rt, ctx, 0x088FE518u, {word(rt, self + 0xCu)});
    call_set(rt, ctx, 0x088FB028u, {handle});
    const s32 count = static_cast<s32>(word(rt, self + 0xACu));
    const float divisor = ctx.fpr[0];
    const float ratio = static_cast<float>(count) / divisor;
    if (ratio < 0.25f) {
        put(rt, self + 0xE0u, 0u);
    } else if (ratio < 0.5f) {
        ctx.gpr[2] = 1u;
        put(rt, self + 0xE0u, 1u);
    } else if (ratio < 0.75f) {
        ctx.gpr[2] = 2u;
        put(rt, self + 0xE0u, 2u);
    } else if (ratio < 1.0f) {
        ctx.gpr[2] = 3u;
        put(rt, self + 0xE0u, 3u);
    } else {
        ctx.gpr[2] = 4u;
        put(rt, self + 0xE0u, 4u);
    }
    put_float(rt, self + 0xDCu, static_cast<float>(count) / divisor);
}
// 0x0894499C: for a channel a1 in 1..6 whose 0x089445D8 call returns > 0, recomputes one signed byte of the table at a0 + 8 (cell
// index a1 - 1, offset 0x540): a 64-bit multiply-add of a second table byte and a2, then the byte keeps its value while it is below
// that sum, and otherwise takes the larger of the sum and a neighbour (index 1 reads the neighbours from the record at +0xC + 0x270).
void func_0894499C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0xCu), ctx.gpr[19]);
        put(rt, frame.at(0x8u), ctx.gpr[18]);
        put(rt, frame.at(0x0u), ctx.gpr[16]);
        put(rt, frame.at(0x10u), ctx.gpr[31]);
        put(rt, frame.at(0x4u), ctx.gpr[17]);
        const u32 table = ctx.gpr[4];
        const s32 channel = static_cast<s32>(ctx.gpr[5]);
        const u32 weight = ctx.gpr[6];
        ctx.gpr[2] = channel < 7 ? 1u : 0u;
        if (channel > 0 && ctx.gpr[2] != 0u) {
            call_here(rt, ctx, 0x089445D8u);
            if (static_cast<s32>(ctx.gpr[2]) > 0) {
                const u32 index = static_cast<u32>(channel) - 1u;
                const u32 base = word(rt, table + 8u);
                const u32 cell = base + index;
                const u32 old = sext(load8(cell + 0x540u), 8);
                const u32 coefficient = sext(load8(index + 0x08CF2AE0u), 8);
                ctx.lo = old;
                {
                    const std::uint64_t acc = ((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) +
                        static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(coefficient)) * static_cast<std::int32_t>(weight));
                    ctx.lo = static_cast<std::uint32_t>(acc);
                    ctx.hi = static_cast<std::uint32_t>(acc >> 32);
                }
                const u32 sum = ctx.lo;
                u32 current;
                u32 neighbour;
                if (index == 1u) {
                    const u32 record = word(rt, table + 0xCu) + 0x270u;
                    current = load8(record + 0x17u);
                    neighbour = load8(record + 0x16u);
                } else {
                    current = sext(load8(index + 0x08CF2AE8u), 8);
                    neighbour = sext(load8(index + 0x08CF2AF0u), 8);
                }
                const u32 larger = static_cast<s32>(sum) > static_cast<s32>(neighbour) ? sum : neighbour;
                const bool below = static_cast<s32>(current) < static_cast<s32>(sum);
                ctx.gpr[2] = below ? 1u : 0u;
                store8(cell + 0x540u, below ? current : larger);
            }
        }
        ctx.gpr[19] = word(rt, frame.at(0xCu));
        ctx.gpr[18] = word(rt, frame.at(0x8u));
        ctx.gpr[16] = word(rt, frame.at(0x0u));
        ctx.gpr[17] = word(rt, frame.at(0x4u));
    }
}
// 0x08947918: the sum of two samples (the float at +0x34 of 0x08955300's result for indexes 0 and 1, each made positive when negative),
// then stores the sum times 0.5 times a constant (0x3C449BA5) plus 0x3ECCCCCD at a1, and returns the float at +0x5F4 of word(a0 + 8) times 0.25.
void func_08947918(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float saved_f20 = ctx.fpr[20];
    const float saved_f21 = ctx.fpr[21];
    {
        GuestFrame frame(ctx, 0x30u);
        put(rt, frame.at(0xCu), ctx.gpr[19]);
        put(rt, frame.at(0x8u), ctx.gpr[18]);
        put(rt, frame.at(0x4u), ctx.gpr[17]);
        put(rt, frame.at(0x0u), ctx.gpr[16]);
        put(rt, frame.at(0x14u), ctx.gpr[31]);
        put(rt, frame.at(0x10u), ctx.gpr[20]);
        put_float(rt, frame.at(0x20u), ctx.fpr[20]);
        put_float(rt, frame.at(0x24u), ctx.fpr[21]);
        const u32 sample_owner = ctx.gpr[4];
        const u32 out = ctx.gpr[5];
        const u32 owner = word(rt, sample_owner + 8u);
        ctx.fpr[20] = 0.0f;
        ctx.fpr[21] = ctx.fpr[20];
        for (u32 index = 0u; index != 2u; ++index) {
            ctx.gpr[5] = index;
            ctx.gpr[4] = sample_owner;
            call_here(rt, ctx, 0x08955300u);
            ctx.fpr[0] = float_at(rt, ctx.gpr[2] + 0x34u);
            const bool negative = ctx.fpr[0] < ctx.fpr[21];
            if (negative) ctx.fpr[0] = -ctx.fpr[0];
            ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0];
        }
        ctx.fpr[0] = psp_mul(ctx.fpr[20], std::bit_cast<float>(0x3F000000u));
        ctx.fpr[1] = std::bit_cast<float>(0x3C449BA5u);
        ctx.fpr[2] = std::bit_cast<float>(0x3ECCCCCDu);
        ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]);
        ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[2];
        put_float(rt, out, ctx.fpr[0]);
        ctx.fpr[0] = std::bit_cast<float>(0x3E800000u);
        ctx.fpr[1] = float_at(rt, owner + 0x5F4u);
        ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]);
        ctx.gpr[19] = word(rt, frame.at(0xCu));
        ctx.gpr[18] = word(rt, frame.at(0x8u));
        ctx.gpr[17] = word(rt, frame.at(0x4u));
        ctx.gpr[16] = word(rt, frame.at(0x0u));
        ctx.gpr[20] = word(rt, frame.at(0x10u));
    }
    ctx.fpr[20] = saved_f20;
    ctx.fpr[21] = saved_f21;
}
// 0x089A1DA4: sets up the object at a0: its vtables (0x08CCB3F0 at +0, 0x08CCB5DC at +0x38), the record at +0xA8 (filled from the
// result of 0x08A5BC20 called with 0 and 4) and its sub-record at +0xA8 + 4 and + 8, then 0x089D8E2C, 0x089D76A8, 0x08BE6D44 (with the
// name 0x08CCE6E0 in the frame) and 0x089D6684, and clears +0xB4.
void func_089A1DA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x50u);
        put(rt, frame.at(0x44u), ctx.gpr[31]);
        put(rt, frame.at(0x40u), ctx.gpr[20]);
        put(rt, frame.at(0x3Cu), ctx.gpr[19]);
        put(rt, frame.at(0x38u), ctx.gpr[18]);
        put(rt, frame.at(0x34u), ctx.gpr[17]);
        put(rt, frame.at(0x30u), ctx.gpr[16]);
        const u32 self = ctx.gpr[4];
        const u32 record = self + 0xA8u;
        const u32 name = 0x08CCE6E0u;
        call_here(rt, ctx, 0x089D8E2Cu);
        put(rt, self, 0x08CCB3F0u);
        put(rt, self + 0x38u, 0x08CCB5DCu);
        ctx.gpr[5] = 4u;
        ctx.gpr[4] = 0u;
        put(rt, record, 0u);
        put(rt, record + 4u, 0u);
        put(rt, record + 8u, 0u);
        call_here(rt, ctx, 0x08A5BC20u);
        const u32 value = ctx.gpr[2];
        put(rt, record, value);
        ctx.gpr[4] = frame.at(4u);
        put(rt, record + 4u, value);
        put(rt, record + 8u, value);
        call_here(rt, ctx, 0x089D76A8u);
        ctx.gpr[4] = value;
        ctx.gpr[6] = frame.at(4u);
        ctx.gpr[7] = frame.at(0u);
        ctx.gpr[5] = 0u;
        put(rt, frame.at(4u), name);
        put(rt, frame.at(0x24u), 0u);
        put(rt, frame.at(0x28u), 0u);
        call_here(rt, ctx, 0x08BE6D44u);
        ctx.gpr[4] = frame.at(4u);
        put(rt, frame.at(4u), name);
        call_here(rt, ctx, 0x089D6684u);
        ctx.gpr[2] = word(rt, record);
        put(rt, record + 4u, ctx.gpr[2]);
        put(rt, self + 0xB4u, 0u);
        ctx.gpr[20] = word(rt, frame.at(0x40u));
        ctx.gpr[19] = word(rt, frame.at(0x3Cu));
        ctx.gpr[18] = word(rt, frame.at(0x38u));
        ctx.gpr[17] = word(rt, frame.at(0x34u));
        ctx.gpr[16] = word(rt, frame.at(0x30u));
    }
}
// func_089A1DA4 with other constants:
void func_089A1CD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x50u);
        put(rt, frame.at(0x44u), ctx.gpr[31]);
        put(rt, frame.at(0x40u), ctx.gpr[20]);
        put(rt, frame.at(0x3Cu), ctx.gpr[19]);
        put(rt, frame.at(0x38u), ctx.gpr[18]);
        put(rt, frame.at(0x34u), ctx.gpr[17]);
        put(rt, frame.at(0x30u), ctx.gpr[16]);
        const u32 self = ctx.gpr[4];
        const u32 record = self + 0xA8u;
        const u32 name = 0x08CCE6E0u;
        call_here(rt, ctx, 0x089D8E2Cu);
        put(rt, self, 0x08CCB3F0u);
        put(rt, self + 0x38u, 0x08CCB5DCu);
        ctx.gpr[5] = 4u;
        ctx.gpr[4] = 0u;
        put(rt, record, 0u);
        put(rt, record + 4u, 0u);
        put(rt, record + 8u, 0u);
        call_here(rt, ctx, 0x08A5BC20u);
        const u32 value = ctx.gpr[2];
        put(rt, record, value);
        ctx.gpr[4] = frame.at(4u);
        put(rt, record + 4u, value);
        put(rt, record + 8u, value);
        call_here(rt, ctx, 0x089D76A8u);
        ctx.gpr[4] = value;
        ctx.gpr[6] = frame.at(4u);
        ctx.gpr[7] = frame.at(0u);
        ctx.gpr[5] = 0u;
        put(rt, frame.at(4u), name);
        put(rt, frame.at(0x24u), 0u);
        put(rt, frame.at(0x28u), 0u);
        call_here(rt, ctx, 0x08BE6D44u);
        ctx.gpr[4] = frame.at(4u);
        put(rt, frame.at(4u), name);
        call_here(rt, ctx, 0x089D6684u);
        ctx.gpr[2] = word(rt, record);
        put(rt, record + 4u, ctx.gpr[2]);
        put(rt, self + 0xB4u, 0u);
        ctx.gpr[20] = word(rt, frame.at(0x40u));
        ctx.gpr[19] = word(rt, frame.at(0x3Cu));
        ctx.gpr[18] = word(rt, frame.at(0x38u));
        ctx.gpr[17] = word(rt, frame.at(0x34u));
        ctx.gpr[16] = word(rt, frame.at(0x30u));
    }
}
// Writes four (x, y) float pairs, 8 bytes apart, at element a1 .. a1 + 3 of the table at +table_offset of the 12-byte entry picked by
// bit `bit` of the word at self+0x140 (self + 12 * bit). Element a1 gets y0 (f13) and x0 (f12); a1+1 gets y0 and x0 + f14; a1+2 gets
// x0 + f14 and y0 + f15; a1+3 gets y0 + f15 and x0 (f0). Every float add is `+ 0.0` where the asm adds f0 (keeps -0.0 as the asm does).
void write_four_pairs(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, unsigned bit, u32 table_offset) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const float zero = 0.0f;
    const auto selector = [&]() { return (word(rt, self + 0x140u) >> bit) & 1u; };
    const auto pair_at = [&](u32 element) { return word(rt, self + 12u * selector() + table_offset) + 8u * element; };
    const float x0 = ctx.fpr[12];
    const float y0 = ctx.fpr[13];
    const float x1 = x0 + ctx.fpr[14];
    const float y1 = y0 + ctx.fpr[15];
    put_float(rt, pair_at(index) + 4u, y0 + zero);
    put_float(rt, pair_at(index), x0 + zero);
    put_float(rt, pair_at(index + 1u) + 4u, y0 + zero);
    put_float(rt, pair_at(index + 1u), x1);
    put_float(rt, pair_at(index + 2u), x1);
    put_float(rt, pair_at(index + 2u) + 4u, y1);
    put_float(rt, pair_at(index + 3u) + 4u, y1);
    put_float(rt, pair_at(index + 3u), x0 + zero);
    ctx.fpr[0] = x0 + zero;
    ctx.fpr[1] = y0 + zero;
    ctx.fpr[12] = x1;
    ctx.fpr[13] = y1;
    ctx.gpr[2] = pair_at(index + 3u);
    ctx.gpr[3] = self + 12u * selector();
}
// 0x089DADCC: the table at +0xEC of the entry picked by bit 7 of self+0x140; see write_four_pairs.
void func_089DADCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { write_four_pairs(rt, ctx, 7u, 0xECu); }
// 0x089DAFA4: the same with bit 8 and the table at +0x104.
void func_089DAFA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { write_four_pairs(rt, ctx, 8u, 0x104u); }
void func_08A22090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x08A22050u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CAAA84u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = static_cast<std::int32_t>(G[17]) < 2 ? 1u : 0u; G[17] = G[16] + 0x14u; if (G[2] == 0u) { G[16] = word(rt, G[18]); G[4] = 0x08CAAA48u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[18] + 4u); G[4] = 0x08CAAA48u; ctx.fpr[20] = ctx.fpr[0]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[17]; G[5] = G[2]; call_here(rt, ctx, 0x08AB87C0u); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } ctx.fpr[20] = f20; }
void func_08A2F1C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x1Cu}, {16u, 0x10u}});
    ctx.gpr[2] = 1u;
    ctx.gpr[5] = 0u;
    ctx.gpr[18] = frame.at(0x4u);
    ctx.gpr[17] = self;
    if (mode == 1u) {
        const u32 source = word(rt, holder);
        ctx.gpr[16] = source;
        if (source == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAC378u});
        const u32 selected = call_indirect(rt, ctx, word(rt, word(rt, source) + 0x3Cu), {source});
        const u32 value = call_set(rt, ctx, 0x08B0A83Cu, {word(rt, 0x08CF6648u), selected});
        call_set(rt, ctx, 0x08A97A6Cu, {frame.at(0x4u), value});
        if (self != frame.at(0x4u)) call_set(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0x4u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    } else {
        const u32 value = call_set(rt, ctx, 0x08B0A83Cu, {word(rt, 0x08CF6648u), 0u});
        call_set(rt, ctx, 0x08A97A6Cu, {frame.at(0u), value});
        if (self != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}
// 0x08A33644 (a1 = the value, a2 = a count, a3 = a pointer to the object): when the count is positive, packs the pair a
// virtual call returns. The object's word (0x08A5BB7C(0x08CACC6C) when null) is called through its vtable slot 0x40; the
// pair it returns goes through 0x08B1B740, and the two words come back rebuilt from their halves in the stale frame words
// at +0x10 and +0x14 (both fully overwritten). They are stored on the frame at +4 and +8 and at +0x10 and +0x14, and
// 0x08A33604(frame, value) builds the result object (0x08A5BB7C(0x08CACCEC) when null), which takes the pair's words at
// +0x14 and +0x18; the frame is released by 0x08A5B9EC. Its result is returned.
void func_08A33644(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {31u, 0x28u}, {16u, 0x20u}});
    ctx.gpr[17] = value;
    if (static_cast<s32>(ctx.gpr[6]) <= 0) return;
    const u32 object = word(rt, ctx.gpr[7]);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACC6Cu});
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;  // the method may leave v1: the original keeps the vtable there
    const u32 converted = call_set(rt, ctx, word(rt, table + 0x40u), {object});
    const u32 converted_high = ctx.gpr[3];
    call_set(rt, ctx, 0x08B1B740u, {converted, converted_high});
    const u32 packed_low = ctx.gpr[2];
    const u32 packed_high = ctx.gpr[3];
    u32 first = word(rt, frame.at(0x10u));
    u32 second = word(rt, frame.at(0x14u));
    first = (first & 0xFFFF0000u) | (packed_low & 0xFFFFu);
    second = (second & 0xFFFF0000u) | (packed_high & 0xFFFFu);
    first = (first & 0xFFFFu) | ((packed_low >> 16) << 16);
    second = (second & 0xFFFFu) | ((packed_high >> 16) << 16);
    put(rt, frame.at(4u), first);
    put(rt, frame.at(8u), second);
    put(rt, frame.at(0x10u), first);
    put(rt, frame.at(0x14u), second);
    call_set(rt, ctx, 0x08A33604u, {frame.at(0u), value, first, second});
    const u32 result_object = word(rt, frame.at(0u));
    ctx.gpr[16] = result_object;
    if (result_object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACCECu});
    put(rt, result_object + 0x18u, word(rt, frame.at(8u)));
    put(rt, result_object + 0x14u, word(rt, frame.at(4u)));
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
void func_08A3D940(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {31u, 0x20u}, {19u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[18] = holder;
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x08A3D8B0u, {frame.at(0u), argument});
    const u32 record = word(rt, frame.at(0u));
    ctx.gpr[16] = record;
    if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAD8CCu});
    ctx.gpr[19] = word(rt, record + 0x14u);
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    const u32 first = word(rt, holder);
    ctx.gpr[16] = first;
    if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAD898u});
    const u32 low = call_indirect(rt, ctx, word(rt, word(rt, first) + 0xDCu), {first, 0u});
    ctx.gpr[17] = low;
    const u32 second = word(rt, holder);
    ctx.gpr[16] = second;
    if (second == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAD898u});
    const u32 high = call_indirect(rt, ctx, word(rt, word(rt, second) + 0xD8u), {second});
    call_set(rt, ctx, 0x08B0B154u, {ctx.gpr[19], low, high});
}
// 0x08A2F1C8 (a0 = the object, a2 = a mode word, a3 = a holder whose word +0 is a source; v0 = the last call's): with mode 1, the source
// (null: 0x08A5BB7C(0x08CAC378)) has its virtual +0x3C called and 0x08B0A83C(word 0x08CF6648, its result) selects a record that
// 0x08A97A6C(sp + 4, record) stores at sp + 4; any other mode selects through 0x08B0A83C(word 0x08CF6648, 0) into sp. When the object and
// the destination differ 0x08A5BAD8(object, destination) moves the value, and 0x08A5B9EC(destination) frees it.
// 0x08A3D940 (a2 = a count, a3 = a holder whose word +0 is an object): only with a positive count, 0x08A3D8B0(sp) reads a record whose
// word at sp (null: 0x08A5BB7C(0x08CAD8CC)) carries the value at +0x14, taken into s3 before 0x08A5B9EC(sp) frees the record; the holder's
// object (null: 0x08A5BB7C(0x08CAD898)) has its virtual +0xDC called with (object, 0) and the reloaded object its virtual +0xD8, and
// 0x08B0B154(value, first result, second result) gets both with the value at +0x14.
void func_08A78A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); G[19] = frame.at(4u); G[18] = G[4]; G[4] = 0x08CB0E38u; G[16] = word(rt, G[5]); G[17] = frame.at(8u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x10u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[6] = frame.at(1u); G[4] = G[19]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_08A8B410(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); G[19] = G[4]; G[4] = 0x08CB1BE8u; G[18] = G[7]; G[16] = word(rt, G[7]); G[17] = G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[16] = word(rt, G[18]); G[4] = 0x08CB1BE8u; G[18] = word(rt, G[19] + 0x18u); G[19] = word(rt, G[19] + 0x1Cu); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71720u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// 0x08A8C424 (a0 = the object): the object's list at +0x50 has its +0x1C stamp read and bumped, and the object's node at +0x30 (0x08A5BB7C(0x08CB1CC0)
// when null) has its next node at +0x30 (0x08A5BB7C(0x08CB1CC8) when null) compared with the list's new stamp. When the node's +0x14 is below it, the
// same walk is repeated (0x08CB1CC0 / 0x08CB1CC8 checks) and the second node's +0x14 takes the stamp. The list's byte +0x20 is set to 1 and the
// stamp is returned.
void func_08A8C424(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
    ctx.gpr[17] = object;
    const u32 list = word(rt, object + 0x50u);
    const u32 stamp = word(rt, list + 0x1Cu);
    ctx.gpr[19] = stamp;
    put(rt, list + 0x1Cu, stamp + 1u);
    const u32 owner = word(rt, object + 0x50u);
    u32 node = word(rt, object + 0x30u);
    ctx.gpr[16] = node;
    const u32 current = word(rt, owner + 0x1Cu);
    ctx.gpr[18] = current;
    if (node == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1CC0u});
    node = word(rt, node + 0x30u);
    ctx.gpr[16] = node;
    if (node == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1CC8u});
    if (static_cast<s32>(word(rt, node + 0x14u)) < static_cast<s32>(current)) {
        u32 inner = word(rt, object + 0x30u);
        ctx.gpr[16] = inner;
        if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1CC0u});
        const u32 holder = word(rt, object + 0x50u);
        inner = word(rt, inner + 0x30u);
        ctx.gpr[16] = inner;
        const u32 value = word(rt, holder + 0x1Cu);
        ctx.gpr[18] = value;
        if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1CC8u});
        put(rt, inner + 0x14u, value);
    }
    store8(word(rt, object + 0x50u) + 0x20u, 1u);
    ctx.gpr[2] = stamp;
}
// 0x08AA3928: the largest float the method at +0x54 of each object in the list at a2 returns (a1 entries; a null entry goes through
// 0x08A5BB7C first), starting from 0x00800000; that maximum goes to 0x08A87EEC, then the holder a0 is released (0x08A5BAD8 when it is not
// the frame slot) and the frame slot too (0x08A5B9EC).
void func_08AA3928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float saved_f20 = ctx.fpr[20];
    {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(0x24u), ctx.gpr[21]);
        put(rt, frame.at(0x1Cu), ctx.gpr[19]);
        put(rt, frame.at(0x28u), ctx.gpr[31]);
        put(rt, frame.at(0x20u), ctx.gpr[20]);
        put(rt, frame.at(0x18u), ctx.gpr[18]);
        put(rt, frame.at(0x14u), ctx.gpr[17]);
        put(rt, frame.at(0x10u), ctx.gpr[16]);
        put_float(rt, frame.at(0x30u), ctx.fpr[20]);
        const u32 holder = ctx.gpr[4];
        const u32 count = ctx.gpr[5];
        const u32 list = ctx.gpr[6];
        ctx.fpr[20] = std::bit_cast<float>(0x00800000u);
        if (static_cast<s32>(count) > 0) {
            u32 cursor = list;
            u32 seen = 0u;
            u32 object = word(rt, cursor);
            for (;;) {
                seen += 1u;
                cursor += 4u;
                ctx.gpr[4] = 0x08CB2BB8u;
                if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
                const u32 method = word(rt, word(rt, object) + 0x54u);
                ctx.gpr[4] = object;
                call_here(rt, ctx, method);
                if (ctx.fpr[20] < ctx.fpr[0]) ctx.fpr[20] = ctx.fpr[0];
                if (seen == count) break;
                object = word(rt, cursor);
            }
        }
        ctx.fpr[12] = ctx.fpr[20];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A87EECu);
        ctx.gpr[5] = word(rt, frame.at(0u));
        if (holder != frame.at(0u)) {
            ctx.gpr[4] = holder;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[21] = word(rt, frame.at(0x24u));
        ctx.gpr[19] = word(rt, frame.at(0x1Cu));
        ctx.gpr[20] = word(rt, frame.at(0x20u));
        ctx.gpr[18] = word(rt, frame.at(0x18u));
        ctx.gpr[17] = word(rt, frame.at(0x14u));
        ctx.gpr[16] = word(rt, frame.at(0x10u));
    }
    ctx.fpr[20] = saved_f20;
}
// 0x08AAE3E0 (a0 = the object, a1 = a value for every callback): the object's virtual +0x20(frame +0, object, frame +4) fills a circular list rooted at
// frame +4 (both +4 and +8 start at the frame slot); each node in turn (its entry word at +8 must not be null, 0x08A5BB7C(0x08CB3974) otherwise) has its
// virtual +0x18(entry, a1) called, and when the walk ends the object at frame +0 has the same call made. Then 0x08A5B9EC(frame +0) releases it and
// 0x08C35220(frame +4) releases the list.
void func_08AAE3E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x24u}, {20u, 0x20u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[19] = value;
    const u32 list = frame.at(0x4u), out = frame.at(0x0u);
    ctx.gpr[18] = list;
    put(rt, frame.at(0x4u), list);
    put(rt, frame.at(0x8u), list);
    call_set(rt, ctx, word(rt, word(rt, object) + 0x20u), {out, object, list});
    u32 node = word(rt, list);
    ctx.gpr[17] = node;
    if (node != list) {
        for (;;) {
            const u32 entry = word(rt, node + 0x8u);
            ctx.gpr[16] = entry;
            if (entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB3974u});
            call_set(rt, ctx, word(rt, word(rt, entry) + 0x18u), {entry, value});
            node = word(rt, node);
            ctx.gpr[17] = node;
            if (node == list) break;
        }
    }
    const u32 extra = word(rt, out);
    if (extra != 0u) call_set(rt, ctx, word(rt, word(rt, extra) + 0x18u), {extra, value});
    call_set(rt, ctx, 0x08A5B9ECu, {out});
    call_set(rt, ctx, 0x08C35220u, {list});
}
void func_08AAE700(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x20u}});
    const u32 copy = frame.at(0x8u), temporary = frame.at(0xCu);
    ctx.gpr[16] = argument;
    ctx.gpr[19] = copy;
    ctx.gpr[18] = temporary;
    ctx.gpr[17] = object;
    call_set(rt, ctx, 0x08A5BAB8u, {object, 0x08CF6ED8u});
    if (word(rt, argument + 0x14u) != 0x7u) {
        put(rt, frame.at(0x4u), argument);
        call_set(rt, ctx, 0x08AAE20Cu, {copy, frame.at(0x4u)});
        const u32 node = call_set(rt, ctx, 0x08A5BC20u, {0x14u, 0x4u});
        ctx.gpr[16] = node;
        call_set(rt, ctx, 0x08A5B828u, {node});
        put(rt, node, 0x08CD5E30u);
        call_set(rt, ctx, 0x08AAE214u, {node + 0xCu, copy});
        store8(node + 0x10u, 0u);
        put(rt, frame.at(0u), node);
        call_set(rt, ctx, 0x08A5BAB8u, {temporary, frame.at(0u)});
        if (object != temporary) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, temporary)});
        call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        call_set(rt, ctx, 0x08A5B9ECu, {copy});
    }
    ctx.gpr[2] = object;
}
// Wraps the argument object in a small holder: after appending it to the container at 0x08CF6ED8 through
// 0x08A5BAB8, when its +0x14 type is not 7 it builds a 0x14-byte node (0x08A5BC20 / 0x08A5B828), stamps the
// vtable at 0x08CD5E30, its +0xC block with the copy and clears its +0x10 byte, appends it and releases both
// temporaries. Returns the object.
void func_08AB6E80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); G[19] = frame.at(4u); G[18] = G[4]; G[4] = 0x08CB419Cu; G[16] = word(rt, G[6]); G[17] = frame.at(8u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = G[19]; call_here(rt, ctx, G[2]); G[4] = G[19]; call_here(rt, ctx, 0x08AB6A50u); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// Drains a work list owned by a container: while its +0x4C "pending" byte is set it takes the node at
// +0x44 off the list (clearing +0x48 when the list became empty), runs the node's virtual hook at
// vtable + 0x38, calls the node's release helper and its +0x14 callback with the node's +0x18 link as the
// argument; the list lock helpers at +0x14 bracket each pass. Returns 0 once the flag is clear.
// Drains a work list owned by a container: while its +0x4C "pending" byte is set it takes the node at
// +0x44 off the list (clearing +0x48 when the list became empty), runs the node's virtual hook at
// vtable + 0x38, calls the node's release helper and its +0x14 callback with the node's +0x18 link as the
// argument; the list lock helpers at +0x14 bracket each pass. Returns 0 once the flag is clear.
// Drains a work list owned by a container: while its +0x4C "pending" byte is set it takes the node at
// +0x44 off the list (clearing +0x48 when the list became empty), runs the node's virtual hook at
// vtable + 0x38, calls the node's release helper and its +0x14 callback with the node's +0x18 link as the
// argument; the list lock helpers at +0x14 bracket each pass. Returns 0 once the flag is clear.
void func_08ABAC94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {31u, 0x10u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 base = object + 0x14u;
    ctx.gpr[19] = object;
    ctx.gpr[18] = base;
    if (load8(object + 0x4Cu) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, 0x08B28C44u, {base});
    for (;;) {
        call_set(rt, ctx, 0x08B34888u, {base});
        const u32 node = word(rt, object + 0x44u);
        if (node != 0u) {
            const u32 link = word(rt, node + 0x4u);
            put(rt, object + 0x44u, link);
            if (link == 0u) put(rt, object + 0x48u, 0u);
        }
        call_set(rt, ctx, 0x08B34B24u, {base});
        if (node == 0u) {
            const u32 pending = load8(object + 0x4Cu);
            ctx.gpr[2] = pending;
            if (pending == 0u) return;
            call_set(rt, ctx, 0x08B28C44u, {base});
            continue;
        }
        const u32 map = word(rt, node + 0x8u);
        const u32 holder = word(rt, map);
        const u32 virtual_call = word(rt, word(rt, holder) + 0x38u);
        call_set(rt, ctx, virtual_call, {holder, map});
        call_set(rt, ctx, 0x08B34888u, {base});
        const u32 callback = word(rt, node + 0x14u);
        const u32 next = word(rt, node + 0x18u);
        ctx.gpr[17] = callback;
        ctx.gpr[16] = next;
        call_set(rt, ctx, 0x08ABA914u, {node});
        call_set(rt, ctx, 0x08B34B24u, {base});
        if (callback != 0u) call_set(rt, ctx, callback, {next});
    }
}
// 0x08AC71B4: initialises the object at a0: calls 0x08B28D34 (a0 + 8) and 0x08B0CC04 (+0x438), clears the bytes and words at
// +0x550 .. +0x5B8, sets +0x554 to 1.0f, +0x59C and +0x598 to -1, calls 0x08C3CCE0 (+0x578, a1 = +0x22680, a2 = 2) and 0x08AC6974
// (+0x5BC), clears 0x400 bytes at +0x34 with 0x08B36018, and clears the words at +0 and +4. v0 is what the last call left.
void func_08AC71B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[16] = self;
    ctx.gpr[4] = self + 8u;
    call_here(rt, ctx, 0x08B28D34u);
    ctx.gpr[4] = self + 0x438u;
    call_here(rt, ctx, 0x08B0CC04u);
    ctx.fpr[0] = 1.0f;
    store8(self + 0x565u, 0u);
    put_float(rt, self + 0x554u, ctx.fpr[0]);
    store8(self + 0x566u, 0u);
    put(rt, self + 0x550u, 0u);
    store8(self + 0x567u, 0u);
    put(rt, self + 0x558u, 0u);
    put(rt, self + 0x55Cu, 0u);
    put(rt, self + 0x560u, 0u);
    store8(self + 0x564u, 0u);
    store8(self + 0x568u, 0u);
    store8(self + 0x569u, 0u);
    put(rt, self + 0x56Cu, 0u);
    put(rt, self + 0x570u, 0u);
    put(rt, self + 0x574u, 0u);
    ctx.gpr[4] = self + 0x578u;
    ctx.gpr[5] = self + 0x22680u;
    ctx.gpr[6] = 2u;
    call_here(rt, ctx, 0x08C3CCE0u);
    ctx.gpr[2] = 0xFFFFFFFFu;
    put(rt, self + 0x59Cu, ctx.gpr[2]);
    ctx.gpr[4] = self + 0x5BCu;
    put(rt, self + 0x598u, ctx.gpr[2]);
    store8(self + 0x594u, 0u);
    put(rt, self + 0x5A0u, 0u);
    put(rt, self + 0x5A4u, 0u);
    put(rt, self + 0x5A8u, 0u);
    put(rt, self + 0x5ACu, 0u);
    put(rt, self + 0x5B0u, 0u);
    put(rt, self + 0x5B4u, 0u);
    put(rt, self + 0x5B8u, 0u);
    call_here(rt, ctx, 0x08AC6974u);
    ctx.gpr[4] = self + 0x34u;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0x400u;
    call_here(rt, ctx, 0x08B36018u);
    put(rt, self + 4u, 0u);
    put(rt, self, 0u);
}
// 0x08AD8800: for a non-null a0, walks the chain from a0 with 0x08AD8754 (the byte at each entry's tag is tested) and hands each entry to
// 0x08AD85F0 and 0x08B35FD8 until 0x08B35FD8 returns 0; then 0x08B7BB6C gets a2 and the last value and v0 = 1. Otherwise v0 = 0.
void func_08AD8800(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x820u);
        put(rt, frame.at(0x818u), ctx.gpr[22]);
        put(rt, frame.at(0x80Cu), ctx.gpr[19]);
        put(rt, frame.at(0x81Cu), ctx.gpr[31]);
        put(rt, frame.at(0x814u), ctx.gpr[21]);
        put(rt, frame.at(0x810u), ctx.gpr[20]);
        put(rt, frame.at(0x808u), ctx.gpr[18]);
        put(rt, frame.at(0x804u), ctx.gpr[17]);
        put(rt, frame.at(0x800u), ctx.gpr[16]);
        const u32 first = ctx.gpr[4];
        const u32 mode = ctx.gpr[5];
        const u32 owner = ctx.gpr[6];
        const u32 scratch = frame.at(0x400u);
        ctx.gpr[2] = 0u;
        if (first != 0u) {
            u32 current = first;
            u32 found_value = 0u;
            bool found = false;
            for (;;) {
                ctx.gpr[4] = current;
                ctx.gpr[5] = frame.at(0u);
                call_here(rt, ctx, 0x08AD8754u);
                current = ctx.gpr[2];
                ctx.gpr[2] = sext(load8(current), 8);
                ctx.gpr[6] = 0x08C908A4u;
                ctx.gpr[7] = 0x08C908A8u;
                if (ctx.gpr[2] == 0u && sext(load8(frame.at(0u)), 8) == 0u) break;
                ctx.gpr[4] = frame.at(0u);
                ctx.gpr[5] = scratch;
                call_here(rt, ctx, 0x08AD85F0u);
                found_value = ctx.gpr[2];
                ctx.gpr[4] = scratch;
                ctx.gpr[5] = mode;
                call_here(rt, ctx, 0x08B35FD8u);
                ctx.gpr[4] = current;
                if (ctx.gpr[2] == 0u) {
                    found = true;
                    break;
                }
            }
            if (found) {
                ctx.gpr[4] = owner;
                ctx.gpr[5] = found_value;
                call_here(rt, ctx, 0x08B7BB6Cu);
                ctx.gpr[2] = 1u;
            }
        }
        ctx.gpr[22] = word(rt, frame.at(0x818u));
        ctx.gpr[19] = word(rt, frame.at(0x80Cu));
        ctx.gpr[21] = word(rt, frame.at(0x814u));
        ctx.gpr[20] = word(rt, frame.at(0x810u));
        ctx.gpr[18] = word(rt, frame.at(0x808u));
        ctx.gpr[17] = word(rt, frame.at(0x804u));
        ctx.gpr[16] = word(rt, frame.at(0x800u));
    }
}
// 0x08ADB3E8: rebuilds the list header at 0x08D40628 (count at +4, cells at +0xC and +0x1C) for the object a0: clears 0x4C bytes
// there (0x08B36018), runs 0x08AD8960 on the object with 0x08C90D6C and 0x40 (a2 = header + 8), then allocates
// count * 0x1A8 through 0x08AD84B4. When that allocation is non-null it links the two cells, runs 0x08AD8C18 on the first one and sets
// the header word to 1. v0 = 1 when it linked, else 0.
void func_08ADB3E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 header = 0x08D40628u;
    ctx.gpr[4] = header;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0x4Cu;
    call_here(rt, ctx, 0x08B36018u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = 0x08C90D6Cu;
    ctx.gpr[6] = header + 8u;
    ctx.gpr[7] = 0x40u;
    call_here(rt, ctx, 0x08AD8960u);
    ctx.gpr[4] = word(rt, header + 8u) * 0x1A8u;
    ctx.gpr[5] = 1u;
    call_here(rt, ctx, 0x08AD84B4u);
    const u32 block = ctx.gpr[2];
    put(rt, header + 4u, block);
    u32 linked = 0u;
    if (block != 0u) {
        const u32 first = header + 0x1Cu;
        const u32 second = header + 0xCu;
        const u32 count = word(rt, header + 8u);
        put(rt, second + 8u, 0xFFFFFFFFu);
        put(rt, second + 0xCu, 0u);
        put(rt, first + 4u, first);
        put(rt, first + 8u, 0xFFFFFFFFu);
        put(rt, first + 0xCu, 0u);
        put(rt, second + 4u, second);
        put(rt, header + 0x1Cu, first);
        put(rt, header + 0xCu, second);
        ctx.gpr[4] = first;
        ctx.gpr[5] = block;
        ctx.gpr[6] = count;
        ctx.gpr[7] = 0x1A8u;
        call_here(rt, ctx, 0x08AD8C18u);
        ctx.gpr[2] = 1u;
        put(rt, header, ctx.gpr[2]);
        linked = 1u;
    }
    ctx.gpr[2] = linked;
}
// 0x08B0A83C (a0 = the object, a1 = a kind word; v0 = the selected object or null): with 0x08B344E0(0x08D473E8) holding a lock, a null
// kind is replaced by the word 0x08CE0A24, the object's word +0x110 is taken and, when it is set, kind 2 gives the virtual +0x9C (its null
// result becomes a null answer) and kind 5 first demands that virtual +0x18 returns kind itself and then takes the virtual +0x9C; other
// kinds answer null. 0x08B3457C(0x08D473E8) releases the lock and that answer is v0.
void func_08B0A83C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    ctx.gpr[18] = 0x08D40000u;
    ctx.gpr[17] = kind;
    ctx.gpr[16] = self;
    call_set(rt, ctx, 0x08B344E0u, {0x08D473E8u});
    if (ctx.gpr[17] == 0u) ctx.gpr[17] = word(rt, 0x08CE0A24u);
    const u32 candidate = word(rt, word(rt, self) + 0x110u);
    ctx.gpr[16] = candidate;
    u32 result = 0u;
    if (candidate != 0u) {
        if (ctx.gpr[17] == 2u) {
            result = 1u;
            if (call_indirect(rt, ctx, word(rt, word(rt, candidate) + 0x9Cu), {candidate}) == 0u) result = 0u;
        } else if (ctx.gpr[17] == 5u) {
            if (call_indirect(rt, ctx, word(rt, word(rt, candidate) + 0x18u), {candidate}) == ctx.gpr[17])
                result = call_indirect(rt, ctx, word(rt, word(rt, candidate) + 0x9Cu), {candidate});
        }
    }
    ctx.gpr[16] = result;
    call_set(rt, ctx, 0x08B3457Cu, {0x08D473E8u});
    ctx.gpr[2] = result;
}
// 0x08B12490: a0 == 1 and a1 == 0xFFFF: calls 0x08B28DCC (a0 = 0x08D477F0), 0x08C4C9DC (0x08D477D4, 0x08D47554, a2 0x280, a3 0x14)
// and 0x08B84C34 (0x08D47540, 0x08CB4B60, 0x08D47500), then tail-calls 0x08B84C84 (0x08D474C0, 0x08CB4B74, 0x40). a0 == 0 and
// a1 == 0xFFFF: calls 0x08B84D4C (0x08D474C0), 0x08B84D5C (0x08D47540) and 0x08C4C920 (0x08D477D4), then tail-calls 0x08B28DC4 (0x08D477F0).
// Otherwise it returns. v0 is as the asm leaves it (1, 0xFFFF, or the tail callee's result).
void func_08B12490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, frame.at(0x0u), G[31]);
        G[2] = 1u;
        if (G[4] == G[2]) {
            G[2] = 0xFFFFu;
            if (G[5] == G[2]) {
                G[4] = 0x08D477F0u;
                call_here(rt, ctx, 0x08B28DCCu);
                G[4] = 0x08D477D4u;
                G[5] = 0x08D47554u;
                G[6] = 0x280u;
                G[7] = 0x14u;
                call_here(rt, ctx, 0x08C4C9DCu);
                G[4] = 0x08D47540u;
                G[5] = 0x08CB4B60u;
                G[6] = 0x08D47500u;
                call_here(rt, ctx, 0x08B84C34u);
                G[4] = 0x08D474C0u;
                G[5] = 0x08CB4B74u;
                G[6] = 0x40u;
                tail = 0x08B84C84u;
            }
        } else if (G[4] == 0u) {
            G[2] = 0xFFFFu;
            if (G[5] == G[2]) {
                G[4] = 0x08D474C0u;
                call_here(rt, ctx, 0x08B84D4Cu);
                G[4] = 0x08D47540u;
                call_here(rt, ctx, 0x08B84D5Cu);
                G[4] = 0x08D477D4u;
                call_here(rt, ctx, 0x08C4C920u);
                G[4] = 0x08D477F0u;
                tail = 0x08B28DC4u;
            }
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
// 0x08B24C1C: reserves min(a2, capacity - used) bytes in the buffer at a0 (capacity +0x18, used +0xC, length +4) and hands them to
// 0x08B79A88 in up to two pieces (the multiplier at +0x14, the base at +0x10 for the second piece); a1 advances by the first piece.
// Updates the length and the used count, and returns the reserved count.
void func_08B24C1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0x10u), ctx.gpr[20]);
        put(rt, frame.at(0x8u), ctx.gpr[18]);
        put(rt, frame.at(0x4u), ctx.gpr[17]);
        put(rt, frame.at(0x14u), ctx.gpr[31]);
        put(rt, frame.at(0xCu), ctx.gpr[19]);
        put(rt, frame.at(0x0u), ctx.gpr[16]);
        const u32 self = ctx.gpr[4];
        const u32 wanted = ctx.gpr[6];
        u32 cursor = ctx.gpr[5];
        const u32 capacity = word(rt, self + 0x18u);
        ctx.gpr[3] = word(rt, self + 0xCu);
        u32 reserved = capacity - ctx.gpr[3];
        ctx.gpr[2] = wanted < reserved ? 1u : 0u;
        if (ctx.gpr[2] != 0u) reserved = wanted;
        if (reserved != 0u) {
            const u32 length = word(rt, self + 4u);
            const u32 multiplier = word(rt, self + 0x14u);
            const u32 start_low = word(rt, self + 0x10u);
            const u32 end = reserved + length;
            const bool fits = end < capacity;
            {
                const std::uint64_t acc = ((static_cast<std::uint64_t>(ctx.hi) << 32) | start_low) +
                    static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(length)) * static_cast<std::int32_t>(multiplier));
                ctx.lo = static_cast<std::uint32_t>(acc);
                ctx.hi = static_cast<std::uint32_t>(acc >> 32);
            }
            const u32 tail = capacity - length;
            ctx.gpr[4] = ctx.lo;
            u32 rest = end;
            const auto second_piece = [&](u32 count) {
                const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(multiplier)) * static_cast<std::int32_t>(count);
                ctx.lo = static_cast<std::uint32_t>(product);
                ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(product) >> 32);
                ctx.gpr[5] = cursor;
                ctx.gpr[6] = ctx.lo;
                call_here(rt, ctx, 0x08B79A88u);
            };
            if (fits) {
                ctx.gpr[2] = reserved;
                second_piece(reserved);
            } else {
                const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(multiplier)) * static_cast<std::int32_t>(tail);
                ctx.lo = static_cast<std::uint32_t>(product);
                ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(product) >> 32);
                const u32 share = ctx.lo;
                rest = end - capacity;
                ctx.gpr[6] = share;
                call_here(rt, ctx, 0x08B79A88u);
                cursor += share;
                ctx.gpr[4] = word(rt, self + 0x10u);
                if (rest != 0u) second_piece(rest);
            }
            put(rt, self + 4u, rest);
            const u32 used = word(rt, self + 0xCu);
            put(rt, self + 0xCu, reserved + used);
        }
        ctx.gpr[2] = reserved;
        ctx.gpr[20] = word(rt, frame.at(0x10u));
        ctx.gpr[18] = word(rt, frame.at(0x8u));
        ctx.gpr[17] = word(rt, frame.at(0x4u));
        ctx.gpr[19] = word(rt, frame.at(0xCu));
        ctx.gpr[16] = word(rt, frame.at(0x0u));
    }
}
// 0x08B40A74 (a0 = the object, a1 = a value stored at the destination's +4, a2 = a second value, a3 = the destination, t0 = a third value,
// t1 = a fourth (its low byte); v0 = 1 when the record was accepted, else 0): the object's virtual +0xA4 must be nonzero and its virtual
// +0xA0 zero; then 0x08B3F478(sp) and 0x08B4043C(object, sp, a2, a3, t0, t1) must accept, and the byte at the destination takes 1, its
// word +4 the value, and 0x08B40950(object, sp, ...) closes the record (its result is v0).
void func_08B40A74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 destination = ctx.gpr[7];
    const u32 third = ctx.gpr[8];
    const u32 fourth = ctx.gpr[9] & 0xFFu;
    GuestFrame frame(ctx, 0x70u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x64u}, {20u, 0x60u}, {19u, 0x5Cu}, {18u, 0x58u}, {17u, 0x54u}, {16u, 0x50u}, {31u, 0x68u}});
    ctx.gpr[21] = first;
    ctx.gpr[20] = fourth;
    ctx.gpr[19] = third;
    ctx.gpr[18] = second;
    ctx.gpr[17] = destination;
    ctx.gpr[16] = self;
    u32 result = 0u;
    if (call_indirect(rt, ctx, word(rt, word(rt, self) + 0xA4u), {self}) != 0u &&
        call_indirect(rt, ctx, word(rt, word(rt, self) + 0xA0u), {self}) == 0u) {
        call_set(rt, ctx, 0x08B3F478u, {frame.at(0u)});
        if (call_set(rt, ctx, 0x08B4043Cu, {self, frame.at(0u), second, destination, third, fourth}) != 0u) {
            store8(destination, 1u);
            put(rt, destination + 0x4u, first);
            result = call_set(rt, ctx, 0x08B40950u, {self, frame.at(0u), ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9]});
        }
    }
    ctx.gpr[2] = result;
}
void func_08BA6470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; G[20] = G[16] + 0xCu; G[19] = G[6]; G[18] = G[16] + 8u; call_here(rt, ctx, 0x08B569A0u); G[17] = 0u; G[4] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08B566BCu); G[16] = word(rt, G[16] + 8u); for (;;) { G[3] = word(rt, G[16] + 0x48u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x48u); call_here(rt, ctx, G[2]); G[2] = G[17] < G[2] ? 1u : 0u; } else { G[2] = word(rt, G[16] + 0x40u); if (G[2] == 0u) break; G[2] = load16(G[2] + 0x10u); G[2] = G[17] < G[2] ? 1u : 0u; } G[5] = G[17]; if (G[2] == 0u) break; G[16] = word(rt, G[18]); G[4] = G[16]; call_here(rt, ctx, 0x08884D6Cu); G[7] = G[17]; G[5] = G[19]; G[6] = 0u; G[17] += 1u; if (G[2] != 0u) { G[4] = word(rt, G[20] + 4u); G[8] = word(rt, G[20] + 8u); call_here(rt, ctx, 0x08AFA208u); G[16] = word(rt, G[18]); } } G[16] = word(rt, frame.at(0x0u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } jump(ctx, 0x08B56940u); }
// 0x08BA8B74 (a0 = the object): stores the vtable 0x08CC18E0 at +0, releases the child at +0x1C (the count at +4 drops and at zero the
// virtual +8 runs, then the count at +8 drops and at zero the virtual +0xC runs), runs 0x08B8E5D8(word +8, word +0xC, sp), frees the
// word +8 with 0x08B35254 when it is set, stores the vtable 0x08CBF518 at +0 and runs 0x08B64654(object); v0 is that last call's.
void func_08BA8B74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x18u}, {17u, 0x14u}});
    const u32 child = word(rt, self + 0x1Cu);
    ctx.gpr[16] = self;  // the callees see s0 and s1
    ctx.gpr[17] = child;
    ctx.gpr[2] = 0x08CC18E0u;
    put(rt, self, 0x08CC18E0u);
    // a lock-free decrement of the count at `at` (the asm's ll/sc loop): true when it reached zero
    auto release = [&](u32 at) {
        const u32 count = word(rt, at);
        put(rt, at, count - 1u);
        ctx.gpr[2] = 1u;
        return count == 1u;
    };
    if (child != 0u && release(child + 0x4u)) {
        call_indirect(rt, ctx, word(rt, word(rt, child) + 0x8u), {child});
        if (release(child + 0x8u)) call_indirect(rt, ctx, word(rt, word(rt, child) + 0xCu), {child});
    }
    call_set(rt, ctx, 0x08B8E5D8u, {word(rt, self + 0x8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 owned = word(rt, self + 0x8u);
    if (owned != 0u) call_set(rt, ctx, 0x08B35254u, {owned});
    ctx.gpr[2] = 0x08CBF518u;
    put(rt, self, 0x08CBF518u);
    call_set(rt, ctx, 0x08B64654u, {self});
}
void func_08C206DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[5]; G[19] = G[4]; G[5] = word(rt, G[4] + 8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A98C1Cu); G[5] = word(rt, G[19] + 8u); G[4] = G[21]; call_here(rt, ctx, 0x08A6159Cu); G[6] = G[2]; G[2] = word(rt, G[19] + 8u); G[4] = G[21]; if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = G[6]; G[18] = 0u; G[20] = 0x08CB0000u; do { G[16] = word(rt, frame.at(0u)); G[4] = 0x08CB0294u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = G[18]; G[6] = G[17]; G[3] = word(rt, G[2] + 0x88u); G[4] = G[16]; G[18] += 1u; call_here(rt, ctx, G[3]); G[2] = word(rt, G[19] + 8u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[17] += 4u; } while (G[2] != 0u); G[4] = G[21]; } G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_08C40088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[30]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[2] = load8(G[7] + 8u); G[23] = G[4]; G[22] = G[6]; G[17] = G[5]; put(rt, frame.at(0u), G[2]); G[18] = word(rt, G[7]); G[30] = word(rt, G[7] + 4u); if (G[5] != G[6]) { G[20] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[30]) >> 1); G[21] = G[30] & 1u; G[19] = G[2] & 0xFFu; G[16] = G[5] + G[20]; G[4] = G[17] + G[20]; do { G[5] = G[19]; G[17] += 0x20u; G[2] = G[18]; if (G[21] != 0u) { G[2] = word(rt, G[16]); G[4] = G[16]; G[2] += G[18]; G[2] = word(rt, G[2]); } G[16] += 0x20u; call_here(rt, ctx, G[2]); G[4] = G[17] + G[20]; } while (G[22] != G[17]); } put(rt, G[23], G[18]); G[2] = G[23]; put(rt, G[23] + 4u, G[30]); G[3] = word(rt, frame.at(0u)); store8(G[23] + 8u, G[3]); G[30] = word(rt, frame.at(0x30u)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
// Constructs a stream object: initialises the +0xC part with 0x08B65660, clears its +0x74 byte, installs the two
// base-class sub-objects the type table at 0x08CDB0E0 describes (the words at its +8 / +0x10 stored at the offsets
// their -0xC entries give), stamps the three type words 0x08CDB10C / 0x08CDB120 / 0x08CDB134 at +0, +8 and +0xC,
// clears the tail fields at +0x70 .. +0x84 and finishes the part with 0x08C54A7C (part, argument).
void func_08C55284(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {20u, 0x10u}, {18u, 0x8u}, {19u, 0xCu}, {16u, 0x0u}, {31u, 0x14u}});
    const u32 base = object + 0xCu;
    ctx.gpr[17] = base;
    ctx.gpr[18] = object;
    ctx.gpr[16] = argument;
    ctx.gpr[19] = object + 0x8u;
    call_set(rt, ctx, 0x08B65660u, {base, argument});
    const u32 table = 0x08CDB0E0u;
    const u32 first = word(rt, table + 0x4u);
    const u32 second = word(rt, table + 0xCu);
    const u32 first_value = word(rt, table + 0x8u);
    const u32 second_value = word(rt, table + 0x10u);
    store8(base + 0x74u, 0u);
    put(rt, object + 0x4u, 0u);
    put(rt, object + word(rt, first - 0xCu), first_value);
    put(rt, object + 0x8u + word(rt, second - 0xCu), second_value);
    put(rt, object, 0x08CDB10Cu);
    put(rt, object + 0x8u, 0x08CDB120u);
    put(rt, object + 0xCu, 0x08CDB134u);
    put(rt, base + 0x70u, 0u);
    store8(base + 0x75u, 0u);
    put(rt, base + 0x78u, 0u);
    put(rt, base + 0x7Cu, 0u);
    put(rt, base + 0x80u, 0u);
    put(rt, base + 0x84u, 0u);
    call_set(rt, ctx, 0x08C54A7Cu, {base, argument});
}
// 0x08C74458: copies the value at a0 into the block the allocator 0x08C74398 returns (the length at +0, the bytes from +0xC), then
// stores the zero word at +8 and the terminator byte (0x08CDBE28) after the bytes. A length of 1 copies one byte inline, other
// non-zero lengths copy through 0x08B79A88. v0 = the byte area (block + 0xC).
void func_08C74458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); G[2] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4]); G[5] = word(rt, G[16] + 4u); G[4] += G[6]; G[6] = G[2]; call_here(rt, ctx, 0x08C74398u); G[7] = word(rt, G[16]); G[18] = G[2]; G[17] = G[2] + 0xCu; if (G[7] != 0u) { G[2] = 1u; G[6] = G[7]; G[4] = G[17]; G[5] = G[16] + 0xCu; if (G[7] != G[2]) { call_here(rt, ctx, 0x08B79A88u); } else { G[2] = load8(G[16] + 0xCu); store8(G[18] + 0xCu, G[2]); } G[7] = word(rt, G[16]); } G[4] = 0x08CE0000u; G[5] = load8(0x08CDBE28u); G[3] = G[7] + G[17]; put(rt, G[18], G[7]); G[2] = G[17]; put(rt, G[18] + 8u, 0u); store8(G[3], G[5]); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_218
} // namespace gt::game

#define HOT218(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_218::name, gt::ReturnKind::kind)
// HOT218(0x08828024u, func_08828024, Word);  // no comparable synthetic case yet
HOT218(0x088B3C40u, func_088B3C40, Word);
HOT218(0x0899AD34u, func_0899AD34, Word);
// HOT218(0x089F9234u, func_089F9234, Word);  // no comparable synthetic case yet
HOT218(0x08A36364u, func_08A36364, Word);
HOT218(0x08A45330u, func_08A45330, Word);
HOT218(0x08A3E350u, func_08A3E350, Word);
// HOT218(0x08A5E338u, func_08A5E338, Word);  // no comparable synthetic case yet
// HOT218(0x088280F8u, func_088280F8, Word);  // no comparable synthetic case yet
// HOT218(0x088281CCu, func_088281CC, Word);  // no comparable synthetic case yet
// HOT218(0x088282A0u, func_088282A0, Word);  // no comparable synthetic case yet
HOT218(0x088C4910u, func_088C4910, Word);
HOT218(0x08A0D584u, func_08A0D584, Word);
// HOT218(0x089F9308u, func_089F9308, Word);  // no comparable synthetic case yet
HOT218(0x08A36438u, func_08A36438, Word);
HOT218(0x08A3A1F8u, func_08A3A1F8, Word);
HOT218(0x08A3BB0Cu, func_08A3BB0C, Word);
HOT218(0x08A3BBE0u, func_08A3BBE0, Word);
HOT218(0x08A3BCB4u, func_08A3BCB4, Word);
HOT218(0x08A3E424u, func_08A3E424, Word);
// HOT218(0x08A5E40Cu, func_08A5E40C, Word);  // no comparable synthetic case yet
// HOT218(0x08A835B0u, func_08A835B0, Word);  // no comparable synthetic case yet
// HOT218(0x08A83684u, func_08A83684, Word);  // no comparable synthetic case yet
HOT218(0x088098ACu, func_088098AC, Word);
// HOT218(0x0880E024u, func_0880E024, Float);  // no comparable synthetic case yet
HOT218(0x08824924u, func_08824924, Word);
HOT218(0x088299A4u, func_088299A4, Word);
HOT218(0x0883BFE8u, func_0883BFE8, Word);
HOT218(0x08866CD0u, func_08866CD0, Word);
// HOT218(0x0886A464u, func_0886A464, Word);  // no comparable synthetic case yet
// HOT218(0x0886BB40u, func_0886BB40, Word);  // no comparable synthetic case yet
HOT218(0x0886F0E0u, func_0886F0E0, Word);
// HOT218(0x088725E4u, func_088725E4, Word);  // no comparable synthetic case yet
HOT218(0x08882854u, func_08882854, Word);
HOT218(0x0888531Cu, func_0888531C, Word);
// HOT218(0x0888B88Cu, func_0888B88C, Word);  // no comparable synthetic case yet
// HOT218(0x088BF978u, func_088BF978, Word);  // no comparable synthetic case yet
HOT218(0x088CF7DCu, func_088CF7DC, Word);
HOT218(0x0894499Cu, func_0894499C, Word);
HOT218(0x08947918u, func_08947918, Float);
HOT218(0x089A1DA4u, func_089A1DA4, Word);
HOT218(0x089A1CD0u, func_089A1CD0, Word);
HOT218(0x089DADCCu, func_089DADCC, Word);
HOT218(0x089DAFA4u, func_089DAFA4, Word);
// HOT218(0x08A22090u, func_08A22090, Word);  // no comparable synthetic case yet
HOT218(0x08A2F1C8u, func_08A2F1C8, Word);
HOT218(0x08A33644u, func_08A33644, Word);
HOT218(0x08A3D940u, func_08A3D940, Word);
// HOT218(0x08A78A4Cu, func_08A78A4C, Word);  // no comparable synthetic case yet
// HOT218(0x08A8B410u, func_08A8B410, Word);  // no comparable synthetic case yet
HOT218(0x08A8C424u, func_08A8C424, Word);
HOT218(0x08AA3928u, func_08AA3928, Word);
HOT218(0x08AAE3E0u, func_08AAE3E0, Word);
HOT218(0x08AAE700u, func_08AAE700, Word);
// HOT218(0x08AB6E80u, func_08AB6E80, Word);  // no comparable synthetic case yet
HOT218(0x08ABAC94u, func_08ABAC94, Word);
HOT218(0x08AC71B4u, func_08AC71B4, Word);
HOT218(0x08AD8800u, func_08AD8800, Word);
HOT218(0x08ADB3E8u, func_08ADB3E8, Word);
HOT218(0x08B0A83Cu, func_08B0A83C, Word);
HOT218(0x08B12490u, func_08B12490, Word);
HOT218(0x08B24C1Cu, func_08B24C1C, Word);
HOT218(0x08B40A74u, func_08B40A74, Word);
// HOT218(0x08BA6470u, func_08BA6470, Word);  // no comparable synthetic case yet
HOT218(0x08BA8B74u, func_08BA8B74, Word);
// HOT218(0x08C206DCu, func_08C206DC, Word);  // no comparable synthetic case yet
// HOT218(0x08C40088u, func_08C40088, Word);  // no comparable synthetic case yet
HOT218(0x08C55284u, func_08C55284, Word);
HOT218(0x08C74458u, func_08C74458, Word);
