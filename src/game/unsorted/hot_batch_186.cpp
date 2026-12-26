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
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088056A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08AC2C50u); call_here(rt, ctx, 0x08805BC0u); call_here(rt, ctx, 0x088057A0u); call_here(rt, ctx, 0x08ABDF48u); call_here(rt, ctx, 0x08AC3340u); call_here(rt, ctx, 0x08ABCE64u); call_here(rt, ctx, 0x08805B80u); call_here(rt, ctx, 0x08805AF8u); } jump(ctx, 0x088057B0u); }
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
void first_of_two(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first_function, u32 second_function) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    u32 result = 0u;
    if (const u32 first = word(rt, self + 4u); first != 0u) result = call(rt, ctx, first_function, {first});
    else if (const u32 second = word(rt, self); second != 0u) result = call(rt, ctx, second_function, {second});
    ctx.gpr[2] = result;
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
void make_node(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 initialise) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, initialise, {node, 0u});
    put(rt, slot, node);
    call(rt, ctx, 0x08A76AB4u, {out, slot});
}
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
void toggled_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x30u), {self});
    call(rt, ctx, 0x08A97A6Cu, {slot, (value ^ 1u) & 0xFFu});
    finish_holder(rt, ctx, out, slot);
}
// 0x088438D0: 0x088435A8 writes an object pointer to sp+0; that object (or 0x08C9C7CC when it is null, through 0x08A5BB7C) goes
// through 0x08843404 and then 0x088D43A8 (on the result); the frame goes to 0x08A5B9EC.
void func_088438D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[4] = G[2]; call_here(rt, ctx, 0x088D43A8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x08843924: as 0x088438D0, with 0x088D43E4 in place of 0x088D43A8.
void func_08843924(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[4] = G[2]; call_here(rt, ctx, 0x088D43E4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x08854B20: as 0x088438D0 with 0x088547C4 first, 0x08C9E188 as the fallback, 0x08854678 and then 0x088A627C on the result.
void func_08854B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A627Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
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
// 0x089897D0: 0x089896CC writes an object pointer to sp+0; that object (or 0x08CA39F0 through 0x08A5BB7C when it is null) gets
// 0x089833D0 on its +0xF0 part with a1 = a2 = 0, and the frame goes to 0x08A5B9EC.
void func_089897D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[4] = 0x08CA39F0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x089833D0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x089B7178: sets the vtable word 0x08CCAC10 at a0 and 0x08CCAE6C at +0x38, calls 0x08A5B9EC on the parts at +0x134, +0x130 and
// +0x12C, then tail-jumps to 0x089A29E4 on a0.
void func_089B7178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCAC10u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CCAE6Cu; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x134u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x130u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x12Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x089A29E4u); }
// 0x089BFDA0: sets the vtable word 0x08CCA568 at a0 and 0x08CCA7A8 at +0x38, calls 0x08B28DC4 on +0x2B0, 0x08A5B9EC on +0x264 and
// 0x08A19DD4 on +0x22C, then tail-jumps to 0x089E2430 on a0.
void func_089BFDA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCA568u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CCA7A8u; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x2B0u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[16] + 0x264u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x22Cu; call_here(rt, ctx, 0x08A19DD4u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x089E2430u); }
// 0x08A2B650: 0x08B319FC (on 0x08D69170) gives v0 ^ 1; 0x08A97A6C gets that as a1 (1 when the result is 0) on the frame; when a0
// is not the frame it gets the frame's word through 0x08A5BAD8; the frame goes to 0x08A5B9EC.
void func_08A2B650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B319FCu); G[2] ^= 1u; G[4] = frame.at(0u); G[5] = G[2] == 0u ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Calls 0x08A35114, then the sub-object at +0x1C of a0 (0x08A5BB7C asserts 0x08CACEC8 when it is null); tail-calls
// 0x08A3A73C(sub, a1, 0).
void func_08A35160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x08A35114u); G[4] = 0x08CACEC8u; G[16] = word(rt, G[16] + 0x1Cu); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[17]; G[6] = 0u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A3A73Cu); }
// Sets the vtable of a0 to 0x08CBB9A0, runs 0x08A3A6FC(a0), releases the sub-objects at +0x34 and +0x30 (0x08A5B9EC)
// and runs 0x08A780B0(a0); tail-calls 0x08A5BC54(a0, 0x38, 4).
void func_08A3AEE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBB9A0u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A3A6FCu); G[4] = G[16] + 0x34u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x38u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
// Calls the virtual at +0x11C of a0's vtable on a0, then 0x08B855E0(a0 + 0x1C, a1); sets +0x18 to 1 and +0x14 to 0; v0 = 1.
void func_08A6AD7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x11Cu); G[16] = G[4]; call_here(rt, ctx, G[2]); G[5] = G[17]; G[4] = G[16] + 0x1Cu; call_here(rt, ctx, 0x08B855E0u); G[3] = 1u; put(rt, G[16] + 0x18u, G[3]); G[2] = 1u; put(rt, G[16] + 0x14u, 0u); } G[16] = s0; G[17] = s1; }
// Runs 0x08A70338 on a local slot, then the virtual at +0x10C of the object the slot holds (0x08A5BB7C asserts 0x08CB0928 when it is null), then 0x08A5B9EC on the slot.
void func_08A704C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A70338u); G[4] = 0x08CB0928u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x10Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Runs 0x08A71E70 on a local slot, then the virtual at +0x120 of the object the slot holds (0x08A5BB7C asserts 0x08CB0A94 when it is null), then 0x08A5B9EC on the slot.
void func_08A71F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A71E70u); G[4] = 0x08CB0A94u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x120u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// Calls the virtual at +0x48 of the object at *a1 (0x08A5BB7C asserts 0x08CB3A78 when it is null) and stores its 16-bit result at +0x14 of a0.
void func_08AB0178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); store16(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
// Calls the virtual at +0x44 of the object at *a1 (0x08A5BB7C asserts 0x08CB3AF0 when it is null) and stores its byte result at +0x14 of a0.
void func_08AB18FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); store8(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
// Runs 0x08ABB2E4, then calls the virtual at +0xC of the object of every node of the list at 0x08D77190
// (node: +0 next, +4 object).
void func_08ABCD8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08ABB2E4u); G[2] = high_half(0x08D77190u); G[16] = word(rt, 0x08D77190u); while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); } } G[16] = s0; }
// Zeroes f12, runs 0x08AC76E8(a0) and 0x08AC77B0(a0), clears the words at +0x5BC and +0x5C0 and runs 0x08AC718C(+0x5BC),
// then 0x08C3CCD0(+0x578) and 0x08B0C808(+0x438); tail-calls 0x08B28BE0(+8).
void func_08AC7820(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[12] = 0.0f; const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08AC76E8u); G[4] = G[16]; call_here(rt, ctx, 0x08AC77B0u); G[4] = G[16] + 0x5BCu; put(rt, G[16], 0u); put(rt, G[16] + 4u, 0u); call_here(rt, ctx, 0x08AC718Cu); G[4] = G[16] + 0x578u; call_here(rt, ctx, 0x08C3CCD0u); G[4] = G[16] + 0x438u; call_here(rt, ctx, 0x08B0C808u); G[4] = G[16] + 8u; } G[16] = s0; jump(ctx, 0x08B28BE0u); }
void func_08ACC93C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); jump(ctx, 0x08ACC8F0u); }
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
// Calls the virtual at +0x3C of the object at a1 (a0 = the object), stores its result at +0x14 of a0. A null object
// first calls 0x08A5BB7C with 0x08C97DA8.
void func_08B86B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08C97DA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
// Calls the virtual at +0x4C of the object at a1 (a0 = the object), stores its result at +0x14 of a0. A null object
// first calls 0x08A5BB7C with 0x08C98D34.
void func_08B89EFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08C98D34u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
void func_08B889D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08C9832Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x14u, ctx.fpr[0]); } G[16] = s0; G[17] = s1; }
void func_08C1E04C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CAF6D0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); store16(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
void func_08C1E458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CAFA78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); store8(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
// 0x08C24790: calls the virtual at +0x48 of the object *a1 and stores its result as a halfword at +0x14 of a0 (v0 = the result).
// A null object first passes the string 0x08CB06B8 to 0x08A5BB7C.
void func_08C24790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CB06B8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); store16(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
// 0x08C247E4: as 0x08C24790 with the virtual at +0x44 and a byte stored at +0x14 of a0 (v0 = the result).
void func_08C247E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CB06B8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); store8(G[17] + 0x14u, G[2]); } G[16] = s0; G[17] = s1; }
namespace {
} // namespace
namespace {
} // namespace
// 0x08C59DE0: calls the virtual at +0x24 of a0 on the record at a1 (see call_record_virtual);
// v0 = its result, v1 = the frame word described there.
void func_08C59DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); G[7] = sext(G[7] & 0xFFu, 8u); G[9] = word(rt, G[4]); G[3] = load8(G[5] + 4u); G[10] = word(rt, G[5]); G[2] = word(rt, G[9] + 0x24u); G[5] = frame.at(8u); store8(frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[10]); call_here(rt, ctx, G[2]); G[4] = G[2]; put(rt, frame.at(0x14u), G[3]); G[2] = load8(frame.at(0x14u)); store8(frame.at(4u), G[2]); G[2] = G[4]; G[5] = word(rt, frame.at(4u)); } G[3] = G[5]; }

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
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_186
} // namespace gt::game

#define HOT186(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_186::name, gt::ReturnKind::kind)
// HOT186(0x088056A4u, func_088056A4, Word);  // no comparable synthetic case yet
// HOT186(0x088438D0u, func_088438D0, Word);  // no comparable synthetic case yet
// HOT186(0x08843924u, func_08843924, Word);  // no comparable synthetic case yet
// HOT186(0x08854B20u, func_08854B20, Word);  // no comparable synthetic case yet
HOT186(0x088F10BCu, func_088F10BC, Word);
// HOT186(0x089897D0u, func_089897D0, Word);  // no comparable synthetic case yet
// HOT186(0x089B7178u, func_089B7178, Word);  // no comparable synthetic case yet
// HOT186(0x089BFDA0u, func_089BFDA0, Word);  // no comparable synthetic case yet
// HOT186(0x08A2B650u, func_08A2B650, Word);  // no comparable synthetic case yet
// HOT186(0x08A35160u, func_08A35160, Word);  // no comparable synthetic case yet
// HOT186(0x08A3AEE8u, func_08A3AEE8, Word);  // no comparable synthetic case yet
// HOT186(0x08A6AD7Cu, func_08A6AD7C, Word);  // no comparable synthetic case yet
// HOT186(0x08A704C8u, func_08A704C8, Word);  // no comparable synthetic case yet
// HOT186(0x08A71F1Cu, func_08A71F1C, Word);  // no comparable synthetic case yet
// HOT186(0x08AB0178u, func_08AB0178, Word);  // no comparable synthetic case yet
// HOT186(0x08AB18FCu, func_08AB18FC, Word);  // no comparable synthetic case yet
// HOT186(0x08ABCD8Cu, func_08ABCD8C, Word);  // no comparable synthetic case yet
// HOT186(0x08AC7820u, func_08AC7820, Word);  // no comparable synthetic case yet
// HOT186(0x08ACC93Cu, func_08ACC93C, Word);  // no comparable synthetic case yet
HOT186(0x08AD8C5Cu, func_08AD8C5C, Word);
// HOT186(0x08B0DD88u, func_08B0DD88, Word);  // no comparable synthetic case yet
HOT186(0x08B15C30u, func_08B15C30, Word);
// HOT186(0x08B86B68u, func_08B86B68, Word);  // no comparable synthetic case yet
// HOT186(0x08B89EFCu, func_08B89EFC, Word);  // no comparable synthetic case yet
// HOT186(0x08B889D4u, func_08B889D4, Word);  // no comparable synthetic case yet
// HOT186(0x08C1E04Cu, func_08C1E04C, Word);  // no comparable synthetic case yet
// HOT186(0x08C1E458u, func_08C1E458, Word);  // no comparable synthetic case yet
// HOT186(0x08C24790u, func_08C24790, Word);  // no comparable synthetic case yet
// HOT186(0x08C247E4u, func_08C247E4, Word);  // no comparable synthetic case yet
HOT186(0x08C59DE0u, func_08C59DE0, DoubleWord);
HOT186(0x08C6F660u, func_08C6F660, Word);
