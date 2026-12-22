// Hot batch 221: fifty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_221 {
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

// Helper for 08A06B1C and 08A06BF8: builds a record at sp+0x20 (vtable 0x08CCE190, four 1.0 floats, two -1 words) and calls the
// slot-8 method of the object in a1 with a1 = sp+4; then, unless the returned pointer minus 0xC is the static 0x08D74FD0, releases
// it through 0x08B60804 (asserting through 0x08B8542C when that returns <= 0); finally calls final_target with a0 = the caller's a0
// and a1 = the record.
void release_record_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 final_target) {
    const u32 owner = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 object = 0x08D74FD0u;
    const u32 record = frame.at(0x20u);
    put(rt, frame.at(0x8u), object + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(rt, frame.at(0x20u), 1.0f);
    put(rt, frame.at(0x4u), 0x08CCE190u);
    put_float(rt, frame.at(0x2Cu), 1.0f);
    put_float(rt, frame.at(0x28u), 1.0f);
    put_float(rt, frame.at(0x24u), 1.0f);
    put(rt, frame.at(0x10u), record);
    const u32 vtable = word(rt, argument);
    call_set(rt, ctx, word(rt, vtable + 0x8u), {argument, frame.at(0x4u), vtable});
    const u32 result = word(rt, frame.at(0x8u));
    const u32 self = result - 0xCu;
    put(rt, frame.at(0x4u), 0x08CCD990u);
    if (self != object) {
        const s32 status = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {result - 0x4u, 0xFFFFFFFFu}));
        ctx.gpr[4] = self;
        ctx.gpr[5] = frame.at(0x0u);
        if (status <= 0) call_set(rt, ctx, 0x08B8542Cu, {self, frame.at(0x0u)});
    }
    call_set(rt, ctx, final_target, {owner, record});
}

// Builds a record and releases the object in a1 through release_record_then, then calls 0x08A05640.
void func_08A06B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {31u, 0x50u}});
    release_record_then(rt, ctx, frame, 0x08A05640u);
}
// A two-mode dispose helper over a shared holder: mode 0 releases the target's reference inside the holder
// fetched by 0x08A70338 (skipping the self-assignment) and drops the temporary; mode 1 instead copies the
// value into the holder's +0x14 buffer through 0x08A71E70 and then drops both the target's reference and the
// temporary. Any other mode returns 1 untouched. A null holder raises the assert at 0x08CB0928.
// A two-mode dispose helper over a shared holder: mode 0 releases the target's reference inside the holder
// fetched by 0x08A70338 (skipping the self-assignment) and drops the temporary; mode 1 instead copies the
// value into the holder's +0x14 buffer through 0x08A71E70 and then drops both the target's reference and the
// temporary. Any other mode returns 1 untouched. A null holder raises the assert at 0x08CB0928.
// A two-mode dispose helper over a shared holder: mode 0 releases the target's reference inside the holder
// fetched by 0x08A70338 (skipping the self-assignment) and drops the temporary; mode 1 instead copies the
// value into the holder's +0x14 buffer through 0x08A71E70 and then drops both the target's reference and the
// temporary. Any other mode returns 1 untouched. A null holder raises the assert at 0x08CB0928.
void func_08A7051C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4], argument = ctx.gpr[5], mode = ctx.gpr[6], value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {18u, 0x18u}});
    ctx.gpr[17] = target;
    ctx.gpr[16] = value;
    if (mode == 0u) {
        const u32 temporary = frame.at(0x8u);
        ctx.gpr[18] = temporary;
        call_set(rt, ctx, 0x08A70338u, {temporary, argument});
        const u32 holder = word(rt, temporary);
        ctx.gpr[16] = holder;
        if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0928u});
        if (target != holder + 0x14u) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, holder + 0x14u)});
        call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        return;
    }
    if (mode != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 temporary = frame.at(0x4u);
    ctx.gpr[18] = temporary;
    call_set(rt, ctx, 0x08A70338u, {temporary, argument});
    const u32 holder = word(rt, temporary);
    ctx.gpr[17] = holder;
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0928u});
    call_set(rt, ctx, 0x08A71E70u, {frame.at(0u), value});
    if (holder + 0x14u != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {holder + 0x14u, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
}
// Same as 08A06B1C, but the final call goes to 0x08A05490.
void func_08A06BF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x60u); put(rt, frame.at(0x40u), G[16]); put(rt, frame.at(0x4Cu), G[19]); put(rt, frame.at(0x48u), G[18]); put(rt, frame.at(0x44u), G[17]); put(rt, frame.at(0x50u), G[31]); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[3] = 0xFFFFFFFFu; G[19] = frame.at(0x20u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(8u), G[2]); G[2] = 0x08CCE190u; put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x30u), G[3]); put_float(rt, frame.at(0x20u), ctx.fpr[0]); put(rt, frame.at(4u), G[2]); put_float(rt, frame.at(0x2Cu), ctx.fpr[0]); put_float(rt, frame.at(0x28u), ctx.fpr[0]); put_float(rt, frame.at(0x24u), ctx.fpr[0]); put(rt, frame.at(0x10u), G[19]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; G[5] = G[19]; call_here(rt, ctx, 0x08A05490u); G[16] = word(rt, frame.at(0x40u)); G[19] = word(rt, frame.at(0x4Cu)); G[18] = word(rt, frame.at(0x48u)); G[17] = word(rt, frame.at(0x44u)); } }
// A two-mode dispose helper over a shared holder: mode 0 releases the target's reference inside the holder
// fetched by 0x08A70338 (skipping the self-assignment) and drops the temporary; mode 1 instead copies the
// value into the holder's +0x14 buffer through 0x08A71E70 and then drops both the target's reference and the
// temporary. Any other mode returns 1 untouched. A null holder raises the assert at 0x08CB0928.
// A two-mode dispose helper over a shared holder: mode 0 releases the target's reference inside the holder
// holder fetched by 0x08A70F28 (skipping the self-assignment) and drops the temporary; mode 1 instead copies the
// value into the holder's +0x14 buffer through 0x08A71E70 and then drops both the target's reference and the
// temporary. Any other mode returns 1 untouched. A null holder raises the assert at 0x08CB0928.
// A two-mode dispose helper over a shared holder: mode 0 releases the target's reference inside the holder
// holder fetched by 0x08A70F28 (skipping the self-assignment) and drops the temporary; mode 1 instead copies the
// value into the holder's +0x14 buffer through 0x08A71E70 and then drops both the target's reference and the
// temporary. Any other mode returns 1 untouched. A null holder raises the assert at 0x08CB0928.
// A two-mode dispose helper over a shared holder: mode 0 releases the target's reference inside the holder
// holder fetched by 0x08A70F28 (skipping the self-assignment) and drops the temporary; mode 1 instead copies the
// value into the holder's +0x14 buffer through 0x08A71E70 and then drops both the target's reference and the
// temporary. Any other mode returns 1 untouched. A null holder raises the assert at 0x08CB0928.
void func_08A71294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4], argument = ctx.gpr[5], mode = ctx.gpr[6], value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {18u, 0x18u}});
    ctx.gpr[17] = target;
    ctx.gpr[16] = value;
    if (mode == 0u) {
        const u32 temporary = frame.at(0x8u);
        ctx.gpr[18] = temporary;
        call_set(rt, ctx, 0x08A70F28u, {temporary, argument});
        const u32 holder = word(rt, temporary);
        ctx.gpr[16] = holder;
        if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0A14u});
        if (target != holder + 0x14u) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, holder + 0x14u)});
        call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        return;
    }
    if (mode != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 temporary = frame.at(0x4u);
    ctx.gpr[18] = temporary;
    call_set(rt, ctx, 0x08A70F28u, {temporary, argument});
    const u32 holder = word(rt, temporary);
    ctx.gpr[17] = holder;
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0A14u});
    call_set(rt, ctx, 0x08A71E70u, {frame.at(0u), value});
    if (holder + 0x14u != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {holder + 0x14u, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
}
// Publishes a record into a container: the first call returns a handle (zero stops the work), the second a
// second pointer (also fatal when zero); the record buffer at frame + 4 is filled through three helpers and
// then released, dropping its counted header unless it is the shared empty one, and the scratch buffer at
// frame + 8 is released too.
void func_08820D1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4], argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {19u, 0x1Cu}});
    ctx.gpr[20] = argument;
    ctx.gpr[18] = owner;
    const u32 handle = call_set(rt, ctx, 0x08820B14u, {owner, argument});
    const u32 second = call_set(rt, ctx, 0x08820AC0u, {owner, argument});
    const u32 record = frame.at(0x4u), scratch = frame.at(0x8u);
    ctx.gpr[19] = record;
    ctx.gpr[16] = handle;
    ctx.gpr[17] = second;
    if (handle == 0u) return;
    if (second == 0u) return;
    call_set(rt, ctx, 0x08B85EB8u, {record, owner, frame.at(0x1u)});
    call_set(rt, ctx, 0x0899C764u, {scratch, handle, second, record, argument});
    call_set(rt, ctx, 0x089A9324u, {handle, scratch});
    call_set(rt, ctx, 0x08A5B9ECu, {scratch});
    const u32 data = word(rt, record);
    const u32 header = data - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}
// Sets the flag byte at +0x5BE of the object behind the +4 slot (when the count argument is positive): resolves
// the slot with 0x088297A8 and 0x088294D0 (asserting the inner pointer), releases the slot, turns it into the
// target with 0x0885EDF8, and stores the inverse of the +0x30 virtual method's answer of the node at the flag
// source (asserted). The +0 temporary is then handed to 0x08A85B1C, moved into the object and released.
void func_0882E548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], count = ctx.gpr[6], flag_source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x20u}, {16u, 0x10u}});
    const u32 slot = frame.at(0x4u), temporary = frame.at(0u);
    ctx.gpr[17] = slot;
    ctx.gpr[19] = object;
    ctx.gpr[18] = flag_source;
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x088297A8u, {slot, ctx.gpr[5]});
    const u32 holder = word(rt, slot);
    ctx.gpr[16] = holder;
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 inner = call_set(rt, ctx, 0x088294D0u, {holder});
    ctx.gpr[16] = inner;
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 target = call_set(rt, ctx, 0x0885EDF8u, {inner});
    ctx.gpr[17] = target;
    const u32 node = word(rt, flag_source);
    ctx.gpr[16] = node;
    if (node == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 state = call_set(rt, ctx, word(rt, word(rt, node) + 0x30u), {node});
    store8(target + 0x5BEu, state ^ 1u);
    call_set(rt, ctx, 0x08A85B1Cu, {temporary, 0u});
    if (object != temporary) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, temporary)});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
}
// Takes a handle from 0x088297A8 into a cell in the frame (asserting through 0x08A5BB7C when it is null), runs it
// through 0x088294D0, 0x0885E710 and 0x08917A98, then releases the old owner (a0) and the cell's value through 0x08A85B1C,
// 0x08A5BAD8 and 0x08A5B9EC, on either branch of the 0x08917A98 result.
void func_0882E8B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[19] = frame.at(8u); G[17] = G[4]; G[4] = G[19]; G[18] = frame.at(4u); call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08C9A2F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885E710u); G[4] = G[2]; call_here(rt, ctx, 0x08917A98u); G[4] = G[18]; G[5] = 0u; if (G[2] != 0u) { call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); G[5] = 1u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); } }
// Walks the 0x230C-based table of the object at a0 + 0x600 (count at +0x263C, 0x80 per row): for each row it calls the
// method at vtable+0x1C of the item in a1 with the row's pointer, then when that returns a pointer it calls the method at
// its +0x10 with the row's float (f20) and, if set, 0x088679D4 with f12 = 50.0 and f14 = 1.0.
void func_08867D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {31u, 0x28u}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {52u, 0x30u}});
    const u32 owner = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 base = call_set(rt, ctx, 0x08893788u, {owner + 0x600u, source});
    const u32 count = word(rt, base + 0x263Cu);
    if (static_cast<s32>(count) > 0) {
        u32 slot = base;
        u32 cell = base + 0x230Cu;
        u32 done = 0u;
        do {
            const u32 vtable = word(rt, source);
            ctx.gpr[3] = vtable;
            const u32 method = word(rt, vtable + 0x1Cu);
            ctx.gpr[2] = method;
            ctx.gpr[5] = word(rt, slot + 0x22F4u);
            ctx.gpr[4] = source;
            ctx.fpr[20] = float_at(rt, slot + 0x22C4u);
            done += 1u;
            const u32 returned = call_set(rt, ctx, method, {source, ctx.gpr[5]});
            slot += 4u;
            ctx.gpr[4] = returned;
            ctx.gpr[5] = frame.at(0x0u);
            if (returned != 0u) {
                const u32 inner = word(rt, returned);
                const u32 fn = word(rt, inner + 0x10u);
                ctx.gpr[2] = inner;
                ctx.gpr[3] = fn;
                call_set(rt, ctx, fn, {returned, frame.at(0x0u)});
                ctx.fpr[13] = ctx.fpr[20];
                ctx.fpr[12] = 50.0f;
                ctx.fpr[14] = 1.0f;
                call_set(rt, ctx, 0x088679D4u, {owner, frame.at(0x0u), cell});
            }
            cell += 0x80u;
        } while (count != done);
    }
}
void func_088782F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x2Cu}, {18u, 0x28u}});
    ctx.gpr[16] = frame.at(0x4u);
    ctx.gpr[17] = self;
    call_set(rt, ctx, 0x08AB85F0u, {frame.at(0x4u)});
    const u32 first = call_set(rt, ctx, 0x08AB856Cu, {frame.at(0x4u)});
    const u32 kept = call_set(rt, ctx, 0x088755B4u, {self, first});
    ctx.gpr[18] = kept;
    const u32 third = call_set(rt, ctx, 0x08AB856Cu, {frame.at(0x4u)});
    if (static_cast<s32>(word(rt, frame.at(0xCu))) > 0) {
        const u32 made = call_set(rt, ctx, 0x088756F0u, {self, 0x08CA0088u, third});
        if (made != 0u) {
            const u32 value = call_set(rt, ctx, 0x0886A9A0u, {made, 2u});
            if (value != 0u) call_set(rt, ctx, 0x08881D28u, {value, kept});
        }
    }
    const u32 data = word(rt, frame.at(0x4u));
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    ctx.gpr[2] = 0x08D75298u;
    if (header != 0x08D75298u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B93554u, {header, frame.at(0u)});
    }
}
// 0x0887FA54 (a0 = the object, a1 = a context, a2 = an argument): 0x08B62344(0x60) gives a block whose first word takes vtable
// 0x08CC1218; 0x08B62344(0x10) gives a second block whose vtable 0x08CC1258 gets count 1 at +4 and +8 and the first block at +0xC,
// and the object holds the first block at +0 and the second at +4 (0x08B8E380(object+4, block, block) registers the pair). Then
// 0x088854A8(word(a1+0x74)+4, a2) gives a pair kept at object+0x50/+0x54 and on the frame (+0/+4, +0x10/+0x14), and
// 0x08B4E648(block+0x10) runs. v0 = the object.
void func_0887FA54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {31u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}});
    ctx.gpr[17] = object;
    ctx.gpr[20] = argument;
    ctx.gpr[19] = value;
    ctx.gpr[18] = object + 4u;
    const u32 first = call_set(rt, ctx, 0x08B62344u, {0x60u});
    ctx.gpr[16] = first;
    put(rt, first, 0x08CC1218u);
    put(rt, object, first);
    const u32 second = call_set(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, second + 4u, 1u);
    put(rt, second + 8u, 1u);
    put(rt, second + 0xCu, first);
    put(rt, second, 0x08CC1258u);
    put(rt, object + 4u, second);
    call_set(rt, ctx, 0x08B8E380u, {object + 4u, first, first, 1u, ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
    const u32 block = word(rt, object);
    const u32 pair = call_set(rt, ctx, 0x088854A8u, {word(rt, argument + 0x74u) + 4u, ctx.gpr[19]});
    put(rt, frame.at(4u), ctx.gpr[3]);
    put(rt, frame.at(0x10u), pair);
    put(rt, frame.at(0u), pair);
    put(rt, frame.at(0x14u), ctx.gpr[3]);
    put(rt, block + 0x50u, pair);
    put(rt, block + 0x54u, word(rt, frame.at(4u)));
    call_set(rt, ctx, 0x08B4E648u, {block + 0x10u});
    ctx.gpr[2] = object;
}
// 0x088782F8 (a0 = the object; v0 = the last call's, or 0x08D75298 when the counted string is the empty one): 0x08AB85F0 sets a vector up
// on the frame (+4, its count at +0xC) and 0x08AB856C reads it twice (the second read kept), the first read going to
// 0x088755B4(object, read) whose result is kept. With the count above 0, 0x088756F0(object, 0x08CA0088, second read) makes a record that
// 0x0886A9A0(record, 2) turns into a value that 0x08881D28(value, kept result) uses. The counted string (header = data - 0xC) is released
// at the end: unless it is the empty header 0x08D75298 its count 0x08B60804(data - 4, -1) drops and, at zero or below, 0x08B93554 frees it.
// Allocates a block of 4 + count*0x7C bytes for the object at a0 (vtable 0x08CC27E8, count at +0, items at +4 each
// initialised by 0x088A0F44, a table from 0x08B62344 at +8 filled by 0x088A10B4, a byte array at +0xC set to 0xFF).
void func_088A2BF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    put(rt, object, 0x08CC27E8u);
    const u32 block = call_set(rt, ctx, 0x08B6461Cu, {count * 124u + 4u});
    put(rt, block, count);
    const u32 items = block + 4u;
    for (u32 i = 0u; i != count; ++i) call_set(rt, ctx, 0x088A0F44u, {items + i * 0x7Cu});
    put(rt, object + 4u, items);
    const u32 table = call_set(rt, ctx, 0x08B62344u, {0x40u});
    call_set(rt, ctx, 0x088A10B4u, {table, count, word(rt, object + 4u)});
    put(rt, object + 8u, table);
    const u32 bytes = call_set(rt, ctx, 0x08B6461Cu, {count});
    put(rt, object + 0xCu, bytes);
    if (static_cast<s32>(count) > 0) {
        ctx.gpr[3] = 0u;
        ctx.gpr[4] = 0xFFFFFFFFu;
        do {
            ctx.gpr[2] = word(rt, object + 0xCu) + ctx.gpr[3];
            ctx.gpr[3] += 1u;
            store8(ctx.gpr[2], ctx.gpr[4]);
        } while (count != ctx.gpr[3]);
    }
}
// func_088A2BF8 with other constants:
void func_088A2B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    put(rt, object, 0x08CC27E8u);
    const u32 block = call_set(rt, ctx, 0x08B6461Cu, {count * 124u + 4u});
    put(rt, block, count);
    const u32 items = block + 4u;
    for (u32 i = 0u; i != count; ++i) call_set(rt, ctx, 0x088A0F44u, {items + i * 0x7Cu});
    put(rt, object + 4u, items);
    const u32 table = call_set(rt, ctx, 0x08B62344u, {0x40u});
    call_set(rt, ctx, 0x088A10B4u, {table, count, word(rt, object + 4u)});
    put(rt, object + 8u, table);
    const u32 bytes = call_set(rt, ctx, 0x08B6461Cu, {count});
    put(rt, object + 0xCu, bytes);
    if (static_cast<s32>(count) > 0) {
        ctx.gpr[3] = 0u;
        ctx.gpr[4] = 0xFFFFFFFFu;
        do {
            ctx.gpr[2] = word(rt, object + 0xCu) + ctx.gpr[3];
            ctx.gpr[3] += 1u;
            store8(ctx.gpr[2], ctx.gpr[4]);
        } while (count != ctx.gpr[3]);
    }
}
// 0x088B0418 (a0 = the object, a1 and a2 = two holders of whose word +4 the object keeps a reference; v0 = 0x08D752A4): the base
// constructor 0x08AC0640(object, a1, a2) runs, then the object takes the vtables 0x088B0C18 at +0x30 and 0x08CC2FC0 at +0, clears the words
// +0x20..+0x2C and +0x34, stores the first holder's words at +0x38 / +0x3C and the second's at +0x48 / +0x4C (each second word's count at
// +4 bumped when it is set), and puts 0x08D752A4 at +0x58 with +0x5C / +0x50 / +0x54 cleared.
void func_088B0418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    ctx.gpr[18] = second;
    ctx.gpr[17] = self;
    ctx.gpr[16] = first;
    call_set(rt, ctx, 0x08AC0640u, {self, first, second});
    put(rt, self + 0x30u, 0x088B0C18u);
    put(rt, self, 0x08CC2FC0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, word(rt, first));
    const u32 one = word(rt, first + 0x4u);
    put(rt, self + 0x3Cu, one);
    if (one != 0u) put(rt, one + 0x4u, word(rt, one + 0x4u) + 1u);
    put(rt, self + 0x48u, word(rt, second));
    const u32 two = word(rt, second + 0x4u);
    put(rt, self + 0x4Cu, two);
    if (two != 0u) put(rt, two + 0x4u, word(rt, two + 0x4u) + 1u);
    const u32 marker = 0x08D75298u + 0xCu;
    put(rt, self + 0x58u, marker);
    put(rt, self + 0x5Cu, 0u);
    put(rt, self + 0x50u, 0u);
    put(rt, self + 0x54u, 0u);
    ctx.gpr[2] = marker;
}
// For the row of entry a1 (stride 760, at [a0+0xC0]) clears its 0x58/0x5C words and calls 0x088E7F14 on it; if that does not
// return -1 it calls 0x088D9F80 and 0x088DAA8C on the object, and when the second is below the first stores -1 at
// [claim + [a0+0x130] + 0x50]. Then, if it got that far, it tail-jumps to 0x088E7EBC with a0 = the row and a1 = -1.
void func_088DB3CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x0u), G[16]); G[3] = G[5] << 5; G[2] = G[5] << 7; G[2] -= G[3]; G[2] -= G[5]; G[2] <<= 3; G[5] <<= 3; G[17] = G[4]; G[5] += G[17]; G[3] = 0u; G[20] = 0xFFFFFFFFu; G[4] = word(rt, G[4] + 0xC0u); put(rt, G[5] + 0x5Cu, G[3]); G[18] = G[4] + G[2]; G[2] = 0u; G[4] = G[18]; put(rt, G[5] + 0x58u, G[2]); call_here(rt, ctx, 0x088E7F14u); G[19] = G[2]; G[4] = G[17]; if (G[2] != G[20]) { call_here(rt, ctx, 0x088D9F80u); G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088DAA8Cu); G[16] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[16]) ? 1u : 0u; G[4] = G[18]; G[5] = 0xFFFFFFFFu; if (G[16] != 0u) { G[2] = word(rt, G[17] + 0x130u); G[2] = G[19] + G[2]; store8(G[2] + 0x50u, G[20]); } tail = 0x088E7EBCu; } G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail != 0u) jump(ctx, tail); }
// Sets up the object at a0 (vtables 0x08CCCF88 and 0x08CCD174, a 0x10-byte block from 0x08B35840 linked at +0xA8),
// calls 0x089D76A8 and 0x08BE6674 on it, then 0x089D6684 on the frame's cell; returns the +0xA8 value.
void func_08975A54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u}, {31u, 0x54u}});
    const u32 owner = ctx.gpr[4];
    const u32 scratch = frame.at(0x4u);
    const u32 sub = owner + 0xA8u;
    call_set(rt, ctx, 0x089D8E2Cu, {owner});
    put(rt, owner, 0x08CCCF88u);
    put(rt, owner + 0x38u, 0x08CCD174u);
    put(rt, sub, 0u);
    put(rt, sub + 0x4u, 0u);
    put(rt, sub + 0x8u, 0u);
    const u32 block = call_set(rt, ctx, 0x08B35840u, {0x10u, 0u});
    put(rt, sub, block);
    put(rt, sub + 0x4u, block);
    put(rt, sub + 0x8u, block);
    call_set(rt, ctx, 0x089D76A8u, {scratch});
    put(rt, frame.at(0x4u), 0x08CCDE00u);
    put(rt, frame.at(0x24u), 0u);
    put(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x30u), 0u);
    call_set(rt, ctx, 0x08BE6674u, {block, 0u, scratch, frame.at(0x0u)});
    put(rt, frame.at(0x4u), 0x08CCDE00u);
    call_set(rt, ctx, 0x089D6684u, {scratch});
    const u32 value = word(rt, sub);
    put(rt, sub + 0x4u, value);
    put(rt, owner + 0xB4u, 0u);
    ctx.gpr[2] = value;
}
// func_08975A54 with other constants:
void func_08975978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u}, {31u, 0x54u}});
    const u32 owner = ctx.gpr[4];
    const u32 scratch = frame.at(0x4u);
    const u32 sub = owner + 0xA8u;
    call_set(rt, ctx, 0x089D8E2Cu, {owner});
    put(rt, owner, 0x08CCCF88u);
    put(rt, owner + 0x38u, 0x08CCD174u);
    put(rt, sub, 0u);
    put(rt, sub + 0x4u, 0u);
    put(rt, sub + 0x8u, 0u);
    const u32 block = call_set(rt, ctx, 0x08B35840u, {0x10u, 0u});
    put(rt, sub, block);
    put(rt, sub + 0x4u, block);
    put(rt, sub + 0x8u, block);
    call_set(rt, ctx, 0x089D76A8u, {scratch});
    put(rt, frame.at(0x4u), 0x08CCDE00u);
    put(rt, frame.at(0x24u), 0u);
    put(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x30u), 0u);
    call_set(rt, ctx, 0x08BE6674u, {block, 0u, scratch, frame.at(0x0u)});
    put(rt, frame.at(0x4u), 0x08CCDE00u);
    call_set(rt, ctx, 0x089D6684u, {scratch});
    const u32 value = word(rt, sub);
    put(rt, sub + 0x4u, value);
    put(rt, owner + 0xB4u, 0u);
    ctx.gpr[2] = value;
}
// Calls 0x089BEE4C on the frame's first cell, asserts through 0x08A5BB7C on a null handle, calls 0x089BFE58, 0x08A6D2D4 and
// (when a0 differs) 0x08A5BAD8, 0x08A5B9EC on the cells; then releases the handle's value through 0x08B60804 and 0x08B8542C
// (unless it is the static 0x08D74FD0), and finishes with 0x08A5B9EC on the first cell.
void func_089C0EA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[20] = frame.at(0xCu); G[18] = G[4]; G[4] = G[20]; G[19] = frame.at(4u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089BEE4Cu); G[16] = word(rt, frame.at(0xCu)); G[4] = 0x08CA5EB4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x089BFE58u); G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// Calls 0x08B344E0 on the sub-object at a0 + 0x2B0, 0x08B85EB8 and 0x08B855E0 on the frame cell and a0 + 0x230; then
// releases the value at the cell through 0x08B60804 and 0x08B8542C (unless it is the static 0x08D74FD0), calls 0x089C5680
// on a0 + 0x22C and 0x08A5BAD8 / 0x08A5B9EC on the a0 + 0x264 region, and finishes with 0x08B3457C on the sub-object.
void func_089C1440(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x1Cu), G[19]); G[20] = G[4] + 0x2B0u; G[18] = G[4]; G[4] = G[20]; G[17] = frame.at(8u); G[16] = G[6]; call_here(rt, ctx, 0x08B344E0u); G[5] = G[16]; G[4] = G[17]; G[6] = frame.at(1u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[17]; G[4] = G[18] + 0x230u; call_here(rt, ctx, 0x08B855E0u); G[3] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[19] = frame.at(4u); G[4] = G[3] - 4u; G[5] = 0xFFFFFFFFu; G[17] = G[18] + 0x264u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[19]; G[5] = G[18] + 0x22Cu; call_here(rt, ctx, 0x089C5680u); G[4] = G[17]; if (G[17] != G[19]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; call_here(rt, ctx, 0x08B3457Cu); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); } }
// Compares the four floats at a0 and a1 (stopping at the first difference); on a difference it calls 0x089C1EAC on each
// pair in turn (f12 = f20 after each) and tail-jumps to 0x089C1EAC on the last pair. Restores f20 before the jump.
void func_089C1F00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}});
        G[17] = G[4];
        G[16] = G[5];
        ctx.fpr[20] = ctx.fpr[12];
        bool differs = false;
        for (u32 offset = 0u; offset < 0x10u && !differs; offset += 4u) {
            ctx.fpr[1] = float_at(rt, G[17] + offset);
            ctx.fpr[0] = float_at(rt, G[16] + offset);
            differs = !(ctx.fpr[1] == ctx.fpr[0]);
        }
        if (differs) {
            for (u32 offset = 0u; offset < 0x0Cu; offset += 4u) {
                ctx.fpr[12] = ctx.fpr[20];
                call_set(rt, ctx, 0x089C1EACu, {G[17] + offset, G[16] + offset});
            }
            ctx.fpr[12] = ctx.fpr[20];
            G[4] = G[17] + 0xCu;
            G[5] = G[16] + 0xCu;
            tail = 0x089C1EACu;
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
// 0x089CC4C0 (a0 = the object; v0 = the last call's): stores the vtable 0x08CCF240 at +0 and releases the counted strings at +0x14, +0x10
// and +0x0C (unless the header at data - 0xC is the empty 0x08D74FD0 its count at data - 4 drops with 0x08B60804 and, at zero or below,
// 0x08B8542C frees it, with sp + 2 / +1 / +0); then 0x08A5BB5C(object) runs.
void func_089CC4C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}});
    ctx.gpr[18] = 0x08D74FD0u;
    ctx.gpr[17] = self;
    put(rt, self, 0x08CCF240u);
    const auto drop_string = [&](u32 address, u32 pad) {
        const u32 data = word(rt, address);
        const u32 header = data - 0xCu;
        ctx.gpr[16] = header;
        if (header == 0x08D74FD0u) return;
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, pad});
    };
    drop_string(self + 0x14u, frame.at(0x2u));
    drop_string(self + 0x10u, frame.at(0x1u));
    drop_string(self + 0xCu, frame.at(0u));
    call_set(rt, ctx, 0x08A5BB5Cu, {self});
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_221
} // namespace gt::game

#define HOT221(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_221::name, gt::ReturnKind::kind)
HOT221(0x08A06B1Cu, func_08A06B1C, Word);
HOT221(0x08A7051Cu, func_08A7051C, Word);
// HOT221(0x08A06BF8u, func_08A06BF8, Word);  // no comparable synthetic case yet
HOT221(0x08A71294u, func_08A71294, Word);
HOT221(0x08820D1Cu, func_08820D1C, Word);
HOT221(0x0882E548u, func_0882E548, Word);
// HOT221(0x0882E8B0u, func_0882E8B0, Word);  // no comparable synthetic case yet
HOT221(0x08867D0Cu, func_08867D0C, Word);
HOT221(0x088782F8u, func_088782F8, Word);
HOT221(0x0887FA54u, func_0887FA54, Word);
HOT221(0x088A2BF8u, func_088A2BF8, Word);
HOT221(0x088A2B1Cu, func_088A2B1C, Word);
HOT221(0x088B0418u, func_088B0418, Word);
HOT221(0x088DB3CCu, func_088DB3CC, Word);
HOT221(0x08975A54u, func_08975A54, Word);
HOT221(0x08975978u, func_08975978, Word);
// HOT221(0x089C0EA8u, func_089C0EA8, Word);  // no comparable synthetic case yet
// HOT221(0x089C1440u, func_089C1440, Word);  // no comparable synthetic case yet
HOT221(0x089C1F00u, func_089C1F00, Word);
HOT221(0x089CC4C0u, func_089CC4C0, Word);
