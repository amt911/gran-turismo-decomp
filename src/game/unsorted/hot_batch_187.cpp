// Hot batch 187: twenty-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_187 {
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
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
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

// Decode one little-endian base-128 value (signed, 7 bits per byte) from the bytes at a0 into the word at a1; v0 is the end.
void read_varint(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 source = ctx.gpr[4];
    u32 value = 0u;
    u32 shift = 0u;
    u32 byte;
    do {
        byte = byte_at(rt, source);
        ++source;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
    } while (static_cast<s32>(static_cast<std::int8_t>(byte)) < 0);
    if (shift < 0x20u && (byte & 0x40u) != 0u) value |= 0xFFFFFFFFu << (shift & 31u);
    ctx.gpr[2] = source;
    put(rt, ctx.gpr[5], value);
}
// Walk the global list at 0x08D7734C calling the virtual at `slot`; 1 unless one of them returns 0 (which stops the walk).
void all_accept(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    u32 result = 1u;
    for (u32 node = word(rt, 0x08D7734Cu); node != 0u; node = word(rt, node)) {
        const u32 object = word(rt, node + 4u);
        if (call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object}) == 0u) {
            result = 0u;
            break;
        }
    }
    ctx.gpr[2] = result;
}
// 0x08BB....: `locate(a0, a1)` returns a position; when it is not a1 the caller tail-calls `target(position + step, a1, position, a2)`.
u32 locate_position(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 locate) {
    return call(rt, ctx, locate, {ctx.gpr[4], ctx.gpr[5]});
}
// 0x08AF2724(word-or-address of a1) then, when a2 is set, 0x08B5A5E0(7, a0, result, 1, 0); returns a0 in that case.
void dispatch_event(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 key) {
    const u32 self = ctx.gpr[4];
    const bool enabled = (ctx.gpr[6] & 0xFFu) != 0u;
    const u32 result = call(rt, ctx, 0x08AF2724u, {key});
    if (enabled) {
        call(rt, ctx, 0x08B5A5E0u, {7u, self, result, 1u, 0u});
        ctx.gpr[2] = self;
    }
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void finish_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 out, u32 slot) {
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
void destroy_member_then_free(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x1F8u);
        put(rt, self, vtable);
        ctx.gpr[2] = vtable;
        if (member != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, member) + 4u), {member});
            put(rt, self + 0x1F8u, 0u);
        }
        call(rt, ctx, 0x08925FF8u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_0892B778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 changed = 0u;
    if (byte_at(rt, self + 4u) != 0u) {
        const u32 end = word(rt, self + 0xCu);
        const u32 begin = word(rt, self + 8u);
        const u32 current = word(rt, self + 0x10u);
        divide(ctx, ctx.gpr[5], end - begin);
        const u32 sum = ctx.hi + current;
        u32 next = begin;
        if (!(static_cast<s32>(sum) < static_cast<s32>(begin))) next = static_cast<s32>(sum) < static_cast<s32>(end) ? sum : end - 1u;
        put(rt, self + 0x10u, next);
        changed = (next ^ current) != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = changed;
}
void flag_from_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 assertion, u32 flag_address) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 1u;
    if (ctx.gpr[5] == 1u) {
        const u32 object = word(rt, ctx.gpr[6]);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assertion});
        const u32 flag = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object}) != 0u ? 1u : 0u;
        ctx.gpr[2] = flag;
        set_byte(rt, flag_address, flag);
    }
}
void locked_call_returning_self(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 lock, u32 target, u32 offset) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08B344E0u, {lock});
    call(rt, ctx, target, {self, ctx.gpr[5] + offset});
    call(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[2] = self;
}
void assign_under_lock(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 lock, u32 target) {
    const u32 source = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {lock});
        if (target != source) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, source)});
    }
    tail_call(ctx, 0x08B3457Cu, {lock});
}
u32 text_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 text) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08B20920u, {slot, text});
    return call(rt, ctx, 0x08B20A54u, {slot, word(rt, ctx.gpr[5]), 0u});
}
void set_field_from_text(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 text, u32 offset, unsigned shift, u32 mask) {
    const u32 self = ctx.gpr[4];
    const u32 value = text_value(rt, ctx, text);
    put(rt, self + offset, (word(rt, self + offset) & ~(mask << shift)) | ((value & mask) << shift));
}
void func_089CD344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_field_from_text(rt, ctx, 0x08C8CCC4u, 0x14Cu, 6u, 1u); }
void func_089E04F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_field_from_text(rt, ctx, 0x08C8D42Cu, 0x1B0u, 8u, 1u); }
void func_089E05C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_field_from_text(rt, ctx, 0x08C8D42Cu, 0x1B0u, 7u, 1u); }
void func_08A07468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_field_from_text(rt, ctx, 0x08C8DDACu, 0x1A0u, 6u, 3u); }
void func_089D7580(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = text_value(rt, ctx, 0x08C8CFE8u);
    call(rt, ctx, 0x089D72D0u, {self, value});
}
void make_node_with_size(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 initialise) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x20u, 4u});
    call(rt, ctx, initialise, {node, 4u, 0u, 0u});
    put(rt, slot, node);
    call(rt, ctx, 0x08A76AB4u, {out, slot});
}
void negated_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 negated_low = 0u - word(rt, self + 0x18u);
    const u32 borrow = negated_low != 0u ? 1u : 0u;
    const u32 negated_high = 0u - word(rt, self + 0x1Cu) - borrow;
    call(rt, ctx, target, {slot, borrow, negated_low, negated_high});
    finish_holder(rt, ctx, out, slot);
}
void counter_step_wrapped(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, unsigned width, u32 delta, bool is_signed) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 mask = width == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((width == 2u ? half_at(rt, self + 0x14u) : byte_at(rt, self + 0x14u)) + delta) & mask;
    if (is_signed) value = width == 2u ? static_cast<u32>(static_cast<std::int16_t>(value)) : static_cast<u32>(static_cast<std::int8_t>(value));
    if (width == 2u) set_half(rt, self + 0x14u, value);
    else set_byte(rt, self + 0x14u, value);
    call(rt, ctx, 0x08A85B1Cu, {slot, value});
    finish_holder(rt, ctx, out, slot);
}
// Calls 0x088D9C70 (a0 as it came in), then returns the 64-bit difference (v1:v0) of the words +0x30 and +0x34 of the sub-object at
// [a0 + 0x130] minus the call's result pair, clamped to 0xFFFFFFFF:0xFFFFFFFF when negative.
void func_088DA394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 state = word(rt, self + 0x130u);
    const u32 total_low = word(rt, state + 0x30u);
    const u32 total_high = word(rt, state + 0x34u);
    ctx.gpr[2] = state;
    call_set(rt, ctx, 0x088D9C70u, {self});
    const u32 low = total_low - ctx.gpr[2];
    const u32 borrow = total_low < low ? 1u : 0u;
    const u32 high = total_high - ctx.gpr[3] - borrow;
    const bool negative = static_cast<s32>(high) < 0;
    ctx.gpr[2] = negative ? 0xFFFFFFFFu : low;
    ctx.gpr[3] = negative ? 0xFFFFFFFFu : high;
}
void func_088E4464(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; for (;;) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x4Cu); call_here(rt, ctx, G[2]); if (G[2] == 0u) break; call_here(rt, ctx, 0x08B1A844u); G[4] = 0x7D0u; if (G[2] != 0u) break; call_here(rt, ctx, 0x08B2E2B8u); } } G[16] = s0; }
void func_088ED0D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[2] = G[6]; G[8] = frame.at(0u); G[10] = (load8(G[6]) | load8(G[6] + 1u) << 8 | load8(G[6] + 2u) << 16 | static_cast<std::uint32_t>(load8(G[6] + 3u)) << 24); G[3] = (load8(G[6] + 4u) | load8(G[6] + 4u + 1u) << 8 | load8(G[6] + 4u + 2u) << 16 | static_cast<std::uint32_t>(load8(G[6] + 4u + 3u)) << 24); store8(frame.at(8u), G[5]); G[6] = 0xFFFFFFFFu; G[5] = 0u; G[7] = 0xBu; put(rt, frame.at(4u), G[3]); put(rt, frame.at(0u), G[10]); G[4] = word(rt, G[4] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xF4u); G[9] = 0xCu; call_here(rt, ctx, G[2]); } }
void func_0897851C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x184u; G[18] = G[4] + 0x18Cu; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08BEDDC4u); G[4] = G[18]; put(rt, G[16] + 0x184u, G[17]); put(rt, G[17] + 4u, G[17]); call_here(rt, ctx, 0x08BEDDC4u); put(rt, G[16] + 0x18Cu, G[18]); put(rt, G[18] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0897E884(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x0897E844u); G[4] = 0x08CA3400u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = G[16] + 0xF0u; ctx.fpr[0] = float_at(rt, G[2] + 0x40u); ctx.fpr[1] = float_at(rt, G[2] + 0x44u); G[4] = frame.at(0u); put_float(rt, G[2] + 0xBCu, ctx.fpr[0]); put_float(rt, G[2] + 0xC0u, ctx.fpr[1]); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_0898970C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[4] = 0x08CA39F0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = G[16] + 0xF0u; ctx.fpr[0] = float_at(rt, G[2] + 0x40u); ctx.fpr[1] = float_at(rt, G[2] + 0x44u); G[4] = frame.at(0u); put_float(rt, G[2] + 0xBCu, ctx.fpr[0]); put_float(rt, G[2] + 0xC0u, ctx.fpr[1]); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_089AB444(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x089AB370u); G[4] = 0x08CA50C4u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x089D5B30u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08978D3Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_089AB49C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x089AB370u); G[4] = 0x08CA50C4u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08965418u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x0897BB18u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_089AB4F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x089AB370u); G[4] = 0x08CA50C4u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08965418u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08978D3Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_08A0F800(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[5] = 0x08C8E004u; G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B20920u); G[4] = frame.at(0u); G[5] = word(rt, G[16]); G[6] = 0u; call_here(rt, ctx, 0x08B20A54u); G[3] = word(rt, G[17] + 0x60u); G[3] = (G[3] & ~(0xFu << 24)) | ((G[2] & 0xFu) << 24); put(rt, G[17] + 0x60u, G[3]); } G[16] = s0; G[17] = s1; }
void func_08A26ED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; G[17] = word(rt, G[16] + 0x28u); put(rt, G[16] + 0x28u, 0u); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[17]; tail = G[17] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B1B99Cu); }
void func_08A94B90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0x14u); G[16] = word(rt, G[6]); G[4] = 0x08CB211Cu; G[17] = G[2] + G[5]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); store8(G[17], G[2]); } G[16] = s0; G[17] = s1; }
void func_08AA91A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[7]; G[16] = G[6]; G[18] = word(rt, G[4] + 4u); G[4] = 0x08CB30B0u; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[18]; G[6] = G[16]; G[7] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08C31374u); }
// 0x08B0DA60: walks the global list at 0x08D7734C calling the virtual at vtable+0x3C of each node's object (a0 = the object); v0 = 0 when one
// returns 0 (the walk stops there), 1 otherwise.
void func_08B0DA60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08D7734Cu); G[16] = word(rt, 0x08D7734Cu); G[2] = 1u; while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x3Cu); call_here(rt, ctx, G[2]); if (G[2] == 0u) break; G[16] = word(rt, G[16]); G[2] = 1u; } } G[16] = s0; }
// 0x08B173EC: calls 0x08B28C44(a0 = self + 0x18D4) and, while the byte at self+0x19DC is not zero, 0x08B17240(self) then 0x08B28C74(self + 0x1900)
// and repeats the first call.
void func_08B173EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x18D4u; G[16] = G[4]; for (;;) { G[4] = G[17]; call_here(rt, ctx, 0x08B28C44u); G[2] = load8(G[16] + 0x19DCu); G[4] = G[16]; if (G[2] == 0u) break; call_here(rt, ctx, 0x08B17240u); G[4] = G[16] + 0x1900u; call_here(rt, ctx, 0x08B28C74u); } } G[16] = s0; G[17] = s1; }
void func_08B877D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08C97FCCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x18u, G[2]); put(rt, G[17] + 0x1Cu, G[3]); } G[16] = s0; G[17] = s1; }
void func_08B8897C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08C9832Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x18u, G[2]); put(rt, G[17] + 0x1Cu, G[3]); } G[16] = s0; G[17] = s1; }
void func_08B88AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08C98418u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[2] != 0u ? 1u : 0u; store8(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
void func_08C1FF18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CB0284u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); put(rt, G[17] + 0x18u, G[2]); put(rt, G[17] + 0x1Cu, G[3]); } G[16] = s0; G[17] = s1; }
void func_08C37CC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[4] + 0x1Cu); { GuestFrame frame(ctx, 0x20u); G[6] = 0u; G[9] = 3u; G[8] = 4u; do { G[2] = G[9] - G[6]; if (G[7] == 0u) G[2] = G[6]; G[2] <<= 3; G[3] = G[6] + frame.at(0u); G[2] = G[5] >> (G[2] & 31u); G[6] += 1u; store8(G[3], G[2]); } while (G[6] != G[8]); G[3] = word(rt, G[4]); G[5] = frame.at(0u); G[2] = word(rt, G[3] + 0x108u); G[6] = 4u; call_here(rt, ctx, G[2]); } }
// Copies a 0x70-byte block (seven 0x10-byte rows) from a2 into each 0x70-byte stride from a0 up to a1 (exclusive).
// Does nothing when a0 == a1. v0 / v1 = the first two words of the block's last row, as last read.
void func_08C4B078(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[11] = G[5]; if (G[5] != G[4]) { G[10] = G[4]; G[9] = G[6] + 0x70u; do { G[8] = G[4]; G[7] = G[6]; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[9]); G[4] = G[10] + 0x70u; G[10] = G[4]; } while (G[11] != G[4]); } }
// Calls 0x08C74FAC(a0, delta, 0, 1) with delta = a1 - *a0, then writes -1 to the word before *a0.
// Returns v0 = *a0 + delta, v1 = -1.
void func_08C750C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[6] = sext(G[6] & 0xFFu, 8u); G[16] = G[5] - G[2]; G[8] = G[6]; G[17] = G[4]; G[5] = G[16]; G[6] = 0u; G[7] = 1u; call_here(rt, ctx, 0x08C74FACu); G[3] = 0xFFFFFFFFu; G[2] = word(rt, G[17]); put(rt, G[2] - 4u, G[3]); G[2] += G[16]; } G[16] = s0; G[17] = s1; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_187
} // namespace gt::game

#define HOT187(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_187::name, gt::ReturnKind::kind)
HOT187(0x088DA394u, func_088DA394, DoubleWord);
// HOT187(0x088E4464u, func_088E4464, Word);  // no comparable synthetic case yet
// HOT187(0x088ED0D4u, func_088ED0D4, Word);  // no comparable synthetic case yet
HOT187(0x0892B778u, func_0892B778, Word);
// HOT187(0x0897851Cu, func_0897851C, Word);  // no comparable synthetic case yet
// HOT187(0x0897E884u, func_0897E884, Word);  // no comparable synthetic case yet
// HOT187(0x0898970Cu, func_0898970C, Word);  // no comparable synthetic case yet
// HOT187(0x089AB444u, func_089AB444, Word);  // no comparable synthetic case yet
// HOT187(0x089AB49Cu, func_089AB49C, Word);  // no comparable synthetic case yet
// HOT187(0x089AB4F4u, func_089AB4F4, Word);  // no comparable synthetic case yet
HOT187(0x089CD344u, func_089CD344, Word);
HOT187(0x089D7580u, func_089D7580, Word);
HOT187(0x089E04F8u, func_089E04F8, Word);
HOT187(0x089E05C8u, func_089E05C8, Word);
HOT187(0x08A07468u, func_08A07468, Word);
// HOT187(0x08A0F800u, func_08A0F800, Word);  // no comparable synthetic case yet
// HOT187(0x08A26ED8u, func_08A26ED8, Word);  // no comparable synthetic case yet
// HOT187(0x08A94B90u, func_08A94B90, Word);  // no comparable synthetic case yet
// HOT187(0x08AA91A0u, func_08AA91A0, Word);  // no comparable synthetic case yet
// HOT187(0x08B0DA60u, func_08B0DA60, Word);  // no comparable synthetic case yet
// HOT187(0x08B173ECu, func_08B173EC, Word);  // no comparable synthetic case yet
// HOT187(0x08B877D4u, func_08B877D4, Word);  // no comparable synthetic case yet
// HOT187(0x08B8897Cu, func_08B8897C, Word);  // no comparable synthetic case yet
// HOT187(0x08B88AB0u, func_08B88AB0, Word);  // no comparable synthetic case yet
// HOT187(0x08C1FF18u, func_08C1FF18, Word);  // no comparable synthetic case yet
// HOT187(0x08C37CC0u, func_08C37CC0, Word);  // no comparable synthetic case yet
// HOT187(0x08C4B078u, func_08C4B078, Word);  // no comparable synthetic case yet
// HOT187(0x08C750C0u, func_08C750C0, Word);  // no comparable synthetic case yet
