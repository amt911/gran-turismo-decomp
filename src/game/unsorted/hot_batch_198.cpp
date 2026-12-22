// Hot batch 198: thirty-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_198 {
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
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Drops one reference of the counted buffer whose pointer is `buffer` (the body starts 0xC in front, the shared empty body is
// 0x08D74FD0): 0x08B60804(buffer - 4, -1) and, when the count was not positive, 0x08B8542C(body, frame).
void drop_buffer_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 buffer, u32 frame_slot) {
    const u32 body = buffer - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = buffer - 4u;
    if (body == 0x08D74FD0u) return;
    const u32 references = call(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = body;
    ctx.gpr[5] = frame_slot;
    if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {body, frame_slot});
}
// a0 = self, a1 = an object: the virtual at +0xC of its vtable fills a scratch buffer (frame +4), 0x08A69654(self, scratch)
// takes it, the scratch is released; returns self.
void take_virtual_buffer(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(4u);
    call_indirect(rt, ctx, word(rt, word(rt, source) + 0xCu), {scratch});
    call(rt, ctx, 0x08A69654u, {self, scratch});
    drop_buffer_reference(rt, ctx, word(rt, scratch), frame.at(0u));
    ctx.gpr[2] = self;
}
// Under the lock 0x08CF575C: when 0 <= a1 < 0x089E6B00(a0), bit `bit` of the word at +0x20 of the record 0x089E5814(a0, a1) is set
// to the low bit of a2; the lock is then released by a tail call.
void set_record_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, unsigned bit) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B344E0u, {0x08CF575Cu});
        ctx.gpr[4] = self;
        if (static_cast<s32>(index) >= 0) {
            const u32 count = call(rt, ctx, 0x089E6B00u, {self});
            const bool inside = static_cast<s32>(index) < static_cast<s32>(count);
            ctx.gpr[2] = inside ? 1u : 0u;
            ctx.gpr[4] = self;
            ctx.gpr[5] = index;
            if (inside) {
                const u32 record = call(rt, ctx, 0x089E5814u, {self, index});
                put(rt, record + 0x20u, (word(rt, record + 0x20u) & ~(1u << bit)) | ((flag & 1u) << bit));
            }
        }
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CF575Cu});
}
// Like the string store of batch 197, with the value a flag: when the byte at +0x14 equals `skip_when_zero`'s sense the flag is
// `skip_value`, else it is whether the virtual at +0x30 of the object at *a3 (0x08A5BB7C when null) answers non-zero; 0x08A97A6C
// stores it into a scratch (frame +0), which is copied into a1 (0x08A5BAD8) unless it is a1 itself, then released.
void store_flag_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool skip_when_zero, u32 skip_value) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 field = rt.memory().load8(self + 0x14u);
    u32 flag;
    if ((field == 0u) == skip_when_zero) {
        flag = skip_value;
    } else {
        const u32 object = word(rt, list);
        ctx.gpr[4] = 0x08CB2298u;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2298u});
        const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x30u), {object});
        flag = answer != 0u ? 1u : 0u;
    }
    ctx.gpr[5] = flag;
    call(rt, ctx, 0x08A97A6Cu, {frame.at(0u), flag});
    ctx.gpr[4] = destination;
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// a0 = destination slot, a1 = pointer to a counted buffer: a buffer with a negative count (not shareable) is copied by
// 0x08C74458(body, frame, 0); otherwise one more reference is taken (0x08B6085C(buffer - 4, 1)) unless it is the shared empty body
// 0x08D77498; the buffer pointer goes to the slot.
void share_counted_buffer(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 buffer = word(rt, ctx.gpr[5]);
    GuestFrame frame(ctx, 0x20u);
    const u32 body = buffer - 0xCu;
    ctx.gpr[4] = body;
    if (static_cast<s32>(word(rt, body + 8u)) < 0) {
        ctx.gpr[5] = frame.at(0u);
        ctx.gpr[6] = 0u;
        const u32 copy = call(rt, ctx, 0x08C74458u, {body, frame.at(0u), 0u});
        put(rt, destination, copy);
        return;
    }
    ctx.gpr[2] = 0x08D77498u;
    if (body != 0x08D77498u) {
        ctx.gpr[4] = buffer - 4u;
        ctx.gpr[5] = 1u;
        call(rt, ctx, 0x08B6085Cu, {buffer - 4u, 1u});
    }
    ctx.gpr[2] = buffer;
    put(rt, destination, buffer);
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

void func_08A5F2F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
// func_08A5F2F0 with other constants:
void func_08A8BF00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
// func_08A5F2F0 with other constants:
void func_08A88B80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
void func_08A98194(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
void func_08A60B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
void func_08A74394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
void func_08A84440(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
void func_08A86B58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
void func_08A97108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
void func_08AB1274(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
void func_08AB2A20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    take_virtual_buffer(rt, ctx);
}
// Reads an 8-byte big-endian value the callee writes into a scratch buffer and stores it at a1 as two words (low, then high).
void func_08AA1CF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[6] = 8u; G[16] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x110u); G[5] = frame.at(0u); call_here(rt, ctx, G[2]); G[2] = 0u; G[3] = 0u; put(rt, G[16], G[2]); G[6] = 0u; G[7] = 0u; put(rt, G[16] + 4u, G[3]); G[8] = frame.at(0u); G[9] = frame.at(8u); do { G[4] = G[6] >> 24; G[3] = G[7] << 8; G[3] |= G[4]; G[4] = load8(G[8]); G[2] = G[6] << 8; G[8] += 1u; G[2] |= G[4]; G[6] = G[2]; G[7] = G[3]; } while (G[9] != G[8]); put(rt, G[16], G[2]); put(rt, G[16] + 4u, G[3]); } G[16] = s0; }
// Same as the batch's 0x08AA1CF8 (identical code at another address): an 8-byte big-endian read into the words at a1.
void func_08AA1DE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    ctx.gpr[16] = destination;
    const u32 buffer = frame.at(0u);
    ctx.gpr[6] = 8u;
    ctx.gpr[5] = buffer;
    call_set(rt, ctx, word(rt, word(rt, object) + 0x110u), {object, buffer, 8u});
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
    put(rt, destination, 0u);
    put(rt, destination + 4u, 0u);
    u32 low = 0u;
    u32 high = 0u;
    for (u32 i = 0u; i < 8u; ++i) {
        const u32 byte = load8(buffer + i);
        high = (high << 8) | (low >> 24);
        low = (low << 8) | byte;
    }
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
    put(rt, destination, low);
    put(rt, destination + 4u, high);
}
// Calls 0x08B8634C, then when the count is non-zero stores one byte at *a0 + a1 (count 1) or copies count bytes there (0x08B79A88); returns a0.
void func_08B8A43C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[7] = G[8]; G[16] = G[8]; G[18] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x08B8634Cu); G[5] = G[19]; if (G[16] != 0u) { G[2] = word(rt, G[18]); G[6] = G[16]; G[3] = G[2] + G[17]; G[2] = 1u; G[4] = G[3]; if (G[16] != G[2]) call_here(rt, ctx, 0x08B79A88u); else { G[2] = load8(G[19]); store8(G[3], G[2]); } } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Same as 0x08B8A43C with the first call at 0x08B943A0: calls it, then stores one byte or copies count bytes (0x08B79A88); returns a0.
void func_08B94540(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 offset = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 count = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    ctx.gpr[16] = count;
    ctx.gpr[17] = offset;
    ctx.gpr[18] = object;
    ctx.gpr[19] = source;
    call_set(rt, ctx, 0x08B943A0u, {object, offset, third, count});
    if (count != 0u) {
        const u32 address = word(rt, object) + offset;
        if (count == 1u) {
            store8(address, load8(source));
        } else {
            call_set(rt, ctx, 0x08B79A88u, {address, source, count});
        }
    }
    ctx.gpr[2] = object;
}
// Walks the list from a0 up to a1 (4-byte entries): each entry's block is released through 0x08B60804 and 0x08B93554 unless it is the shared empty block 0x08D75298.
void func_08B9688C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[5]; if (G[4] != G[5]) { G[2] = 0x08D70000u; G[19] = 0x08D75298u; G[17] = G[4]; do { G[2] = word(rt, G[17]); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[19]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } G[4] = G[17] + 0x4u; G[17] = G[4]; } while (G[4] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Same as 0x08B9688C with 16-byte entries: releases each block (0x08B60804, 0x08B93554) unless it is the shared empty block 0x08D75298.
void func_08BBE6F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[5]; if (G[4] != G[5]) { G[2] = 0x08D70000u; G[19] = 0x08D75298u; G[17] = G[4]; do { G[2] = word(rt, G[17]); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[19]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } G[4] = G[17] + 0x10u; G[17] = G[4]; } while (G[4] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Walks the list from a0 up to a1 (4-byte entries): releases each block through 0x08B60804 and 0x08B8542C unless it is the shared empty block 0x08D74FD0.
void func_08C309E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[5]; if (G[4] != G[5]) { G[2] = 0x08D70000u; G[19] = 0x08D74FD0u; G[17] = G[4]; do { G[2] = word(rt, G[17]); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[19]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[17] + 0x4u; G[17] = G[4]; } while (G[4] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C745A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    share_counted_buffer(rt, ctx);
}
void func_08C7464C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    share_counted_buffer(rt, ctx);
}
// Once-only start-up: when the flag byte at 0x08CE1400 is clear, runs the init table at 0x08CDC504 and then 0x08B76A84, and sets the flag.
void func_08804028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0x08CE0000u; G[2] = load8(0x08CE1400u); if (G[2] == 0u) { G[16] = 0x08CE0000u; G[2] = word(rt, 0x08CDC504u); G[3] = word(rt, G[2]); if (G[3] != 0u) { G[2] += 4u; do { put(rt, 0x08CDC504u, G[2]); call_here(rt, ctx, G[3]); G[2] = word(rt, 0x08CDC504u); G[3] = word(rt, G[2]); G[2] += 4u; } while (G[3] != 0u); } G[2] = 1u; G[4] = 0x08C7C430u; call_here(rt, ctx, 0x08B76A84u); G[2] = 1u; store8(0x08CE1400u, G[2]); } } G[16] = s0; G[17] = s1; }
// Builds a record from the calls 0x088D65DC..0x08B08AC0 into a frame buffer, then stores it into *a0 (through 0x08A5BAD8 when it differs from the buffer) and releases it.
void func_08833454(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    ctx.gpr[16] = ctx.gpr[4];
    ctx.gpr[17] = frame.at(4u);
    ctx.gpr[4] = ctx.gpr[17];
    call_here(rt, ctx, 0x088D65DCu);
    call_here(rt, ctx, 0x08B0979Cu);
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B0980Cu);
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B08AC0u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = ctx.gpr[17];
    call_here(rt, ctx, 0x088D5108u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = ctx.gpr[17];
    call_here(rt, ctx, 0x08848DB8u);
    ctx.gpr[4] = ctx.gpr[16];
    if (ctx.gpr[16] != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = ctx.gpr[17];
    call_here(rt, ctx, 0x088D5CF0u);
}
// For each of the a1 entries at a2 (a block pointer each): calls the virtual at +0x50 of the object, then 0x08930204, 0x08A85B1C and releases the buffer.
void func_0883DC54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    ctx.gpr[17] = ctx.gpr[4];
    if (static_cast<s32>(ctx.gpr[5]) > 0) {
        ctx.gpr[16] = word(rt, ctx.gpr[6]);
        ctx.gpr[4] = 0x08C9BD48u;
        if (ctx.gpr[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[3] = word(rt, ctx.gpr[16]);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x50u);
        ctx.gpr[4] = ctx.gpr[16];
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[5] = ctx.gpr[3];
        ctx.gpr[4] = ctx.gpr[2];
        call_here(rt, ctx, 0x08930204u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = ctx.gpr[17];
        if (ctx.gpr[17] != frame.at(0u)) {
            ctx.gpr[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// func_0883DC54 with other constants:
void func_0883BB54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    ctx.gpr[17] = ctx.gpr[4];
    if (static_cast<s32>(ctx.gpr[5]) > 0) {
        ctx.gpr[16] = word(rt, ctx.gpr[6]);
        ctx.gpr[4] = 0x08C9BD48u;
        if (ctx.gpr[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[3] = word(rt, ctx.gpr[16]);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x50u);
        ctx.gpr[4] = ctx.gpr[16];
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[5] = ctx.gpr[3];
        ctx.gpr[4] = ctx.gpr[2];
        call_here(rt, ctx, 0x0892FFA0u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = ctx.gpr[17];
        if (ctx.gpr[17] != frame.at(0u)) {
            ctx.gpr[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
void func_0885BF5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0u; G[16] = G[4]; G[4] = word(rt, G[4] + 4u); call_here(rt, ctx, 0x088627F4u); G[4] = 0x000493E0u; call_here(rt, ctx, 0x08B2E2B8u); G[3] = word(rt, G[16]); G[2] = 0xFFFFFFFFu; put(rt, G[3] + 0x10u, G[2]); for (;;) { G[4] = word(rt, G[16] + 4u); call_here(rt, ctx, 0x0885EC1Cu); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[5] = G[17]; if (G[2] == 0u) break; G[4] = word(rt, G[16] + 4u); call_here(rt, ctx, 0x0885E4DCu); if (G[2] == 0u) { G[17] += 1u; continue; } G[2] = word(rt, G[16]); put(rt, G[2] + 0x10u, G[17]); break; } G[2] = 1u; } G[16] = s0; G[17] = s1; }
// Stores the value a2 into the 0x44 slot of row a1 of the table at a0, after 0x08897470 on the two cells, when the cell's word at +0x118 is not -1.
void func_0885D8CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 row = ctx.gpr[5];
    const u32 column = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    ctx.gpr[17] = table;
    ctx.gpr[16] = row;
    ctx.gpr[18] = word(rt, table + 4u * column + 0x118u);
    ctx.gpr[4] = table + 48u * row + 0x58u;
    ctx.gpr[5] = table + 48u * column + 0xB8u;
    if (ctx.gpr[18] != 0xFFFFFFFFu) {
        call_here(rt, ctx, 0x08897470u);
        put(rt, table + 4u * row + 0x44u, ctx.gpr[18]);
    }
}
// Dispatches on a0 (1 or 0) and a1 == -1: calls 0x0890974C when needed, then tail-jumps to 0x08B88CD4 or 0x08B88DAC.
void func_0885E360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 selector = ctx.gpr[4];
        ctx.gpr[2] = 1u;
        if (selector == 1u) {
            ctx.gpr[16] = 0x08CE0000u;
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08CE2D90u;
            if (ctx.gpr[5] == 0xFFFFu) {
                call_here(rt, ctx, 0x0890974Cu);
                ctx.gpr[4] = 0x08CE2D7Cu;
                ctx.gpr[5] = 0x08C9F58Cu;
                ctx.gpr[6] = 0x08CE2D90u;
                target = 0x08B88CD4u;
            }
        } else {
            ctx.gpr[4] = 0x08CE0000u;
            if (selector == 0u) {
                ctx.gpr[2] = 0xFFFFu;
                ctx.gpr[4] = 0x08CE2D7Cu;
                if (ctx.gpr[5] == 0xFFFFu) target = 0x08B88DACu;
            }
        }
    }
    if (target != 0u) jump(ctx, target);
}
// When a1 is not negative: calls 0x088DCD28 on the object's field +0x5AC and, when that is non-zero and a2 is set, 0x088A6C18; then tail-jumps to 0x088D7D04.
void func_08861C2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 pointer = ctx.gpr[6];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        ctx.gpr[16] = self;
        ctx.gpr[17] = pointer;
        ctx.gpr[18] = index;
        if (static_cast<s32>(index) >= 0) {
            ctx.gpr[2] = word(rt, self);
            ctx.gpr[4] = word(rt, ctx.gpr[2] + 0x5ACu);
            call_here(rt, ctx, 0x088DCD28u);
            ctx.gpr[4] = ctx.gpr[17];
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[5] = ctx.gpr[2] + 8u;
                if (ctx.gpr[17] != 0u) call_here(rt, ctx, 0x088A6C18u);
            }
            ctx.gpr[2] = word(rt, ctx.gpr[16]);
            ctx.gpr[5] = ctx.gpr[18];
            ctx.gpr[4] = word(rt, ctx.gpr[2] + 0x5ACu);
            target = 0x088D7D04u;
        }
    }
    if (target != 0u) jump(ctx, target);
}
// Walks the linked list at a0+4 (node +4 chain): for each node calls 0x0886AE8C (when a1 is set) and 0x0886AEDC (when a2 is set); the first node both accept is returned, else 0.
void func_0886B920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[2] = word(rt, G[4] + 4u); G[16] = word(rt, G[2] + 4u); G[17] = G[5]; G[2] = 0u; bool found = false; while (G[16] != 0u) { bool skip = false; G[5] = G[17]; if (G[17] != 0u) { G[4] = word(rt, G[16]); call_here(rt, ctx, 0x0886AE8Cu); if (G[2] == 0u) skip = true; } if (!skip) { G[5] = G[18]; if (G[18] != 0u) { G[4] = word(rt, G[16]); call_here(rt, ctx, 0x0886AEDCu); if (G[2] == 0u) skip = true; } } if (!skip) { G[2] = word(rt, G[16]); found = true; break; } G[2] = word(rt, G[16] + 8u); G[16] = G[2]; } if (!found) G[2] = 0u; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Object reset: calls 0x0886A9A0 and, when it answers non-zero, 0x0886F884 and 0x0886AA0C; then clears three subsystems at +0x70 and two flag bytes.
void func_0886EBD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 5u; G[16] = G[4]; call_here(rt, ctx, 0x0886A9A0u); const bool hit = G[2] != 0u; G[4] = word(rt, G[16] + 0x70u); if (hit) { G[4] += 0x64u; call_here(rt, ctx, 0x0886F884u); G[4] = G[16]; G[5] = 5u; call_here(rt, ctx, 0x0886AA0Cu); G[4] = word(rt, G[16] + 0x70u); } G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08873194u); G[4] = word(rt, G[16] + 0x70u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x088730B0u); G[4] = word(rt, G[16] + 0x70u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08873260u); G[2] = word(rt, G[16] + 0x70u); store8(G[2] + 0x7Cu, 0u); G[3] = word(rt, G[16] + 0x70u); store8(G[3] + 0x140u, 0u); } G[16] = s0; }
// Big-endian count scans over the table at a0, with no stores. A zero count at +4 returns 0 at once. Otherwise each entry of the
// table (count at +0xD8, first entry at +0xDC, 0x20 bytes each) is scanned over its count at +0x10, then the count at +0xE8 and
// the count at +0xF0 are scanned. v0 = 0; v1 = where the last scan ended (its count, or 1 when that count is not positive).
void func_088904A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    if (__builtin_bswap32(word(rt, table + 4u)) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 entry_count = __builtin_bswap32(word(rt, table + 0xD8u));
    u32 entry = __builtin_bswap32(word(rt, table + 0xDCu));
    for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(entry_count); ++index, entry += 0x20u) {
        const u32 scan = __builtin_bswap32(word(rt, entry + 0x10u));
        u32 position = 0u;
        bool again = true;
        while (again) {
            again = static_cast<s32>(position) < static_cast<s32>(scan);
            position += 1u;
        }
    }
    const u32 tail = __builtin_bswap32(word(rt, table + 0xE8u));
    u32 tail_position = 0u;
    while (static_cast<s32>(tail_position) < static_cast<s32>(tail)) tail_position += 1u;
    const u32 last = __builtin_bswap32(word(rt, table + 0xF0u));
    u32 end = 0u;
    bool again = true;
    while (again) {
        again = static_cast<s32>(end) < static_cast<s32>(last);
        end += 1u;
    }
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = end;
}
// Calls 0x08891124 on a1 and, when it answers non-zero, stores a1 and a2 into the object (the old words to +0xA4/+0xA8) and calls 0x0888F53C; returns 1 then, else 0.
void func_088917B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    ctx.gpr[16] = self;
    ctx.gpr[17] = first;
    ctx.gpr[18] = second;
    ctx.gpr[4] = first;
    ctx.gpr[5] = second;
    call_here(rt, ctx, 0x08891124u);
    ctx.gpr[5] = first;
    ctx.gpr[6] = second;
    ctx.gpr[4] = self + 8u;
    ctx.gpr[3] = 0u;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[2] = word(rt, self);
        ctx.gpr[3] = word(rt, self + 4u);
        put(rt, self, first);
        put(rt, self + 0xA4u, ctx.gpr[2]);
        put(rt, self + 0xA8u, ctx.gpr[3]);
        put(rt, self + 4u, second);
        call_here(rt, ctx, 0x0888F53Cu);
        ctx.gpr[2] = 1u;
        store8(self + 0xACu, ctx.gpr[2]);
        ctx.gpr[3] = 1u;
    }
    ctx.gpr[2] = ctx.gpr[3];
}
// Calls 0x08B344E0 on the sub-object, copies 0x30 bytes (three 16-byte blocks) from a1 into the object at +0x44, sets its flag byte +0x78, then tail-jumps to 0x08B3457C.
void func_088A2A64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[4] = word(rt, G[4] + 4u); G[4] += 4u; call_here(rt, ctx, 0x08B344E0u); G[6] = G[17] + 0x44u; G[7] = G[16] + 0x30u; do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[2] = word(rt, G[16]); put(rt, G[6], G[2]); G[2] = 1u; G[4] = word(rt, G[17] + 4u); store8(G[17] + 0x78u, G[2]); G[4] += 4u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
// Object destructor-like teardown: sets the two vtables, calls 0x088A322C, releases the sub-object at +0x58 through its virtual, then sets the final vtables.
void func_088A3544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC2800u; G[17] = G[4] + 0x58u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC2898u; put(rt, G[4] + 4u, G[2]); call_here(rt, ctx, 0x088A322Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x58u); call_here(rt, ctx, G[2]); put(rt, G[16] + 0x58u, 0u); put(rt, G[17] + 4u, 0u); } G[2] = 0x08CC28F8u; G[3] = 0x08CC28E0u; put(rt, G[16], G[2]); put(rt, G[16] + 4u, G[3]); } G[16] = s0; G[17] = s1; }
// Scales the vector at *a1 into the record at a0: +0x4C and +0x58 get 0.5 x (+8), +0x50 gets 0.9 x (+0xC), +0x5C gets 0.1 x (+0xC),
// +0x54 copies (+0) and +0x60 copies (+4). Then a tail jump to 0x088B5534 with v0 = *a1.
void func_088B55EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const auto source_float = [&](u32 offset) { return float_at(rt, word(rt, ctx.gpr[5]) + offset); };
    const float half = 0.5f;
    const float nine_tenths = 0.9f;
    const float tenth = 0.1f;
    put_float(rt, self + 0x4Cu, source_float(0x8u) * half);
    put_float(rt, self + 0x4Cu + 0x4u, source_float(0xCu) * nine_tenths);
    put_float(rt, self + 0x4Cu + 0x8u, source_float(0x0u));
    put_float(rt, self + 0x58u, source_float(0x8u) * half);
    put_float(rt, self + 0x58u + 0x4u, source_float(0xCu) * tenth);
    const float copied = source_float(0x4u);
    put_float(rt, self + 0x58u + 0x8u, copied);
    ctx.gpr[2] = word(rt, ctx.gpr[5]);
    ctx.gpr[7] = self + 0x4Cu;
    ctx.gpr[8] = self + 0x58u;
    ctx.fpr[0] = copied;
    ctx.fpr[1] = tenth;
    ctx.fpr[2] = half;
    jump(ctx, 0x088B5534u);
}
// Transforms the vector at *a1 (x, y, z) by the matrix words at a0+0x40..+0x68 (offsets 0, 4, 8, 0x10, 0x14, 0x18, 0x20, 0x24, 0x28) and writes the three results at a0+0x98, +0x9C, +0xA0.
void func_088B6758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    const u32 m = self + 0x40u;
    const float x = float_at(rt, vector);
    const float y = float_at(rt, vector + 0x4u);
    const float z = float_at(rt, vector + 0x8u);
    const float m0 = float_at(rt, self + 0x40u);
    const float m4 = float_at(rt, m + 0x4u);
    const float m8 = float_at(rt, m + 0x8u);
    const float m10 = float_at(rt, m + 0x10u);
    const float m14 = float_at(rt, m + 0x14u);
    const float m18 = float_at(rt, m + 0x18u);
    const float m20 = float_at(rt, m + 0x20u);
    const float m24 = float_at(rt, m + 0x24u);
    const float m28 = float_at(rt, m + 0x28u);
    const float row0 = x * m0 + y * m10 + z * m20;
    const float row1 = x * m4 + y * m14 + z * m24;
    const float row2 = x * m8 + y * m18 + z * m28;
    put_float(rt, self + 0x98u, row0);
    put_float(rt, self + 0x98u + 0x4u, row1);
    put_float(rt, self + 0x98u + 0x8u, row2);
    ctx.gpr[2] = self + 0x98u;
    ctx.fpr[0] = row0;
}
// a0 = self, a1 = argument. 0x088B1330(self, argument) answers an object; when that is zero the answer is the vtable slot at +8
// of self's table (v0 only). Otherwise the object's virtual at +8 is called with (object, 0): when that answers zero the
// slot comes back; when not, 0x088B1330(self, argument) runs again and its object's virtual at +8 is tail-called with (object, 0).
void func_088D2B34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 table = word(rt, self + 0x4u);
        const u32 slot = word(rt, word(rt, table) + 0x8u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = argument;
        call_here(rt, ctx, 0x088B1330u);
        const bool first = ctx.gpr[2] != 0u;
        ctx.gpr[2] = slot;
        if (first) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = argument;
            call_here(rt, ctx, 0x088B1330u);
            const u32 object = ctx.gpr[2];
            const u32 method = word(rt, word(rt, object) + 0x8u);
            ctx.gpr[4] = object;
            ctx.gpr[5] = 0u;
            ctx.gpr[2] = method;
            call_here(rt, ctx, method);
            const bool second = ctx.gpr[2] != 0u;
            ctx.gpr[2] = slot;
            if (second) {
                call_here(rt, ctx, 0x088B1330u);
                const u32 next_object = ctx.gpr[2];
                const u32 next_method = word(rt, word(rt, next_object) + 0x8u);
                ctx.gpr[4] = next_object;
                ctx.gpr[5] = 0u;
                ctx.gpr[2] = next_method;
                target = next_method;
            }
        }
    }
    if (target != 0u) jump(ctx, target);
}
// a0 = self, a1 = argument, a2 = value, a3 = flag (low byte). When the word at +0x640 is set: 0x088D9B9C(self, value) answers a
// record; when its +0x1C word is 1, the object at +0x640 is tail-called in 0x088E46F0 with (object, argument, record +0x2E4, flag).
void func_088D74DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = word(rt, self + 0x640u);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = value;
            call_here(rt, ctx, 0x088D9B9Cu);
            const u32 record = ctx.gpr[2];
            const bool is_one = word(rt, record + 0x1Cu) == 1u;
            ctx.gpr[6] = record;
            ctx.gpr[2] = 1u;
            ctx.gpr[5] = argument;
            ctx.gpr[7] = flag;
            if (is_one) {
                ctx.gpr[4] = word(rt, self + 0x640u);
                ctx.gpr[6] = word(rt, record + 0x2E4u);
                tail = true;
            }
        }
    }
    if (tail) jump(ctx, 0x088E46F0u);
}
// Returns the 64-bit difference (v0 low, v1 high) of the pair at +0x40 of word(a0 + 0x130) and the 64-bit answer of 0x088D9C70
// (a0, a1, -1, -1); the pair zero gives (-1, -1); the result is (0, 0) when its high word is negative or zero with a zero low word,
// and (low, 0) when the high word is zero.
void func_088DB018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[6] = 0xFFFFFFFFu; G[3] = word(rt, G[4] + 0x130u); G[16] = word(rt, G[3] + 0x40u); G[17] = word(rt, G[3] + 0x44u); G[2] = G[16] | G[17]; G[7] = 0xFFFFFFFFu; if (G[2] != 0u) { call_here(rt, ctx, 0x088D9C70u); G[4] = G[16] - G[2]; G[6] = G[16] < G[4] ? 1u : 0u; G[5] = G[17] - G[3]; G[5] = G[5] - G[6]; G[7] = G[5]; G[6] = G[4]; if (static_cast<std::int32_t>(G[5]) <= 0) { if (G[5] != 0u) { G[6] = 0u; G[7] = 0u; } else if (G[4] == 0u) { G[6] = 0u; G[7] = 0u; } } } G[2] = G[6]; G[3] = G[7]; } G[16] = s0; G[17] = s1; }
// a0 = self, a1 = argument: 0x08B344E0(word(self) + 0xEC) first; then the object O = word(self) answers the virtual at +0x50 with
// (O, argument). A non-zero answer R returns the pair (R+0x20, R+0x24) (v0, v1); zero returns (0, 0). 0x08B3457C(O + 0xEC) follows.
void func_088E6D90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0u; G[18] = 0u; G[17] = G[4]; G[16] = G[5]; G[4] = word(rt, G[4]); G[4] += 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = G[16]; call_here(rt, ctx, G[2]); G[4] = word(rt, G[17]); if (G[2] != 0u) { G[18] = word(rt, G[2] + 0x20u); G[19] = word(rt, G[2] + 0x24u); } G[4] += 0xECu; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[18]; G[3] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// a1 = from, a2 = to (x, y, z floats at +0/+4/+8), f12 = radius. When radius² < the squared distance, to is moved to from +
// radius * (to - from) / distance; otherwise nothing is written.
void func_088F3400(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 from = ctx.gpr[5];
    const u32 to = ctx.gpr[6];
    const float radius = ctx.fpr[12];
    const float dx = float_at(rt, to) - float_at(rt, from);
    const float dy = float_at(rt, to + 0x4u) - float_at(rt, from + 0x4u);
    const float dz = float_at(rt, to + 0x8u) - float_at(rt, from + 0x8u);
    const float distance_squared = dx * dx + dy * dy + dz * dz;
    if (!(radius * radius < distance_squared)) return;
    const float scale = radius / __builtin_sqrtf(distance_squared);
    put_float(rt, to, float_at(rt, from) + dx * scale);
    put_float(rt, to + 0x4u, float_at(rt, from + 0x4u) + dy * scale);
    put_float(rt, to + 0x8u, float_at(rt, from + 0x8u) + dz * scale);
}
// a0 = object: when the array at +0xC is set and the byte at +0x14 was set, its element count (word at -4, 0x10C bytes each)
// is used to find the start and the array is released by 0x08B61FC0(start - 4, array). The byte at +0x14 and the words at
// +0x4, +0x8, +0xC, +0x10 are then cleared.
void func_088F60DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 array = word(rt, self + 0xCu);
        ctx.gpr[5] = array;
        if (array != 0u) {
            if (load8(self + 0x14u) != 0u) {
                ctx.gpr[4] = array - 4u;
                call_here(rt, ctx, 0x08B61FC0u);
            }
        }
        store8(self + 0x14u, 0u);
        put(rt, self + 0x4u, 0u);
        put(rt, self + 0x8u, 0u);
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
    }
}
// a0 = point (x, y, z floats at +0/+4/+8), f12, f13, f14 = parameters. x and z are negated and scaled by f12 (z also written
// back); y is compared to 0 and the result (+-(y +- f14) or -0.0) times f13 is written to +4. v0 = 1 when that result is -0.0,
// otherwise 0.
void func_088F77F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float y = float_at(rt, self + 0x4u);
    const float x_out = -float_at(rt, self) * ctx.fpr[12];
    const float z_out = ctx.fpr[12] * -float_at(rt, self + 0x8u);
    put_float(rt, self, x_out);
    const float y_plus = y + ctx.fpr[14];
    const float y_minus = y - ctx.fpr[14];
    put_float(rt, self + 0x8u, z_out);
    const float neg_zero = std::bit_cast<float>(0x80000000u);
    float result = neg_zero;
    u32 flag = 1u;
    if (y < 0.0f) {
        if (!(0.0f < y_plus)) {
            result = -y_plus;
            flag = 0u;
        }
    } else {
        if (!(y_minus < 0.0f)) {
            result = -y_minus;
            flag = 0u;
        }
    }
    put_float(rt, self + 0x4u, ctx.fpr[13] * result);
    ctx.gpr[2] = flag;
}
// a0 = self, f12 = threshold: n = 0x08900DE8(self, 0); then the first index i < n whose 0x08900E14(self, i, 0) value (f0) is
// above the threshold is returned, or n when none is. Every index i < n is tried in order.
void func_08900E70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const float threshold = ctx.fpr[12];
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08900DE8u);
    const u32 count = ctx.gpr[2];
    u32 index = 0u;
    for (;;) {
        if (static_cast<s32>(index) >= static_cast<s32>(count)) {
            ctx.gpr[2] = index;
            break;
        }
        ctx.gpr[4] = self;
        ctx.gpr[5] = index;
        ctx.gpr[6] = 0u;
        call_here(rt, ctx, 0x08900E14u);
        const bool hit = threshold < ctx.fpr[0];
        ctx.gpr[2] = index;
        if (hit) break;
        index += 1u;
    }
}
// a0 = self: its vtable at +0 becomes 0x08CC5AE8; the object at +0x204, when set, gets its virtual at +4 called (a0 = object) and
// the pointer is cleared; the words at +0x20C and at ten offsets from +0x238 to +0x3CC become 0x08CC6130. Then a tail jump to
// 0x08925FF8 with a0 = self and v0 = 0x08CC6130.
void func_0891A344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC5AE8u);
        const u32 member = word(rt, self + 0x204u);
        ctx.gpr[2] = 0x08CC5AE8u;
        ctx.gpr[3] = member;
        ctx.gpr[4] = member;
        if (member != 0u) {
            ctx.gpr[2] = word(rt, member);
            const u32 method = word(rt, ctx.gpr[2] + 0x4u);
            ctx.gpr[3] = method;
            call_here(rt, ctx, method);
            put(rt, self + 0x204u, 0u);
        }
        ctx.gpr[2] = 0x08CC6130u;
        put(rt, self + 0x20Cu, 0x08CC6130u);
        ctx.gpr[4] = self;
        for (const u32 offset : {0x3CCu, 0x3A0u, 0x374u, 0x348u, 0x31Cu, 0x2F0u, 0x2C4u, 0x294u, 0x268u, 0x238u}) {
            put(rt, self + offset, 0x08CC6130u);
        }
    }
    jump(ctx, 0x08925FF8u);
}
// a0 = a range of byte pairs (begin at +0, end at +4), a1 = first argument, a2 = second argument. For each pair (key = first byte,
// second byte) from begin in steps of 2: value = 0x08B21410(a1, second byte) and 0x0892AB78(a2, key, value). v0 = the end.
void func_0892AD90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first_argument = ctx.gpr[5];
    const u32 second_argument = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x20u);
        u32 cursor = word(rt, self);
        ctx.gpr[2] = word(rt, self + 0x4u);
        if (cursor != ctx.gpr[2]) {
            ctx.gpr[5] = load8(cursor + 0x1u);
            for (;;) {
                const u32 key = load8(cursor);
                ctx.gpr[4] = first_argument;
                call_here(rt, ctx, 0x08B21410u);
                ctx.gpr[6] = ctx.gpr[2];
                ctx.gpr[4] = second_argument;
                ctx.gpr[5] = key;
                call_here(rt, ctx, 0x0892AB78u);
                ctx.gpr[2] = word(rt, self + 0x4u);
                cursor += 2u;
                if (ctx.gpr[2] == cursor) break;
                ctx.gpr[5] = load8(cursor + 0x1u);
            }
        }
    }
}
// a0 = self. 0x089363FC(self) gives the first argument of 0x08936584(v0, a1, word(self), word(self+4), frame): zero returns 0;
// otherwise the byte at frame+0x15 picks the result: 1 -> 3, 2 -> 2, 0 and 3 -> 0x08932BFC(self, 3 or 0) > 0 (1 or 0), others 0.
void func_08932C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        call_here(rt, ctx, 0x089363FCu);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[6] = word(rt, self);
        ctx.gpr[7] = word(rt, self + 0x4u);
        ctx.gpr[8] = frame.at(0u);
        call_here(rt, ctx, 0x08936584u);
        const u32 kind = load8(frame.at(0x15u));
        if (ctx.gpr[2] != 0u) {
            u32 selector = 3u;
            if (kind != 1u) {
                bool probe = kind == 0u;
                if (!probe) {
                    selector = 2u;
                    if (kind != 2u) {
                        selector = 0u;
                        probe = kind == 3u;
                    }
                }
                if (probe) {
                    ctx.gpr[4] = self;
                    ctx.gpr[5] = selector;
                    call_here(rt, ctx, 0x08932BFCu);
                    selector = static_cast<s32>(ctx.gpr[2]) > 0 ? 1u : 0u;
                }
            }
            result = selector;
        }
    }
    ctx.gpr[2] = result;
}
// a0 = self, a1 = index: when index < word(self+8), 0x0894CF40(self, index) answers a record whose +4 word is a pointer; when it is
// set, the record's +8 and the second 0x0894CF40 answer's +4 are cleared, then 0x08959F1C(self, index) and 0x08958D50(self, index)
// run. v0 = 1 when they ran, else 0.
void func_0894D63C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    bool ok = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<s32>(index) < static_cast<s32>(word(rt, self + 0x8u))) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = index;
            call_here(rt, ctx, 0x0894CF40u);
            const u32 record = ctx.gpr[2];
            if (word(rt, record + 0x4u) != 0u) {
                put(rt, record + 0x8u, 0u);
                ctx.gpr[4] = self;
                ctx.gpr[5] = index;
                call_here(rt, ctx, 0x0894CF40u);
                put(rt, ctx.gpr[2] + 0x4u, 0u);
                ctx.gpr[4] = self;
                ctx.gpr[5] = index;
                call_here(rt, ctx, 0x08959F1Cu);
                ctx.gpr[4] = self;
                ctx.gpr[5] = index;
                call_here(rt, ctx, 0x08958D50u);
                ok = true;
            }
        }
    }
    ctx.gpr[2] = ok ? 1u : 0u;
}
// a0 = self: four times, 0x08A76AAC(scratch, 0x08CF6ED8) and then, at the pointer self+0x19C+4i (i = 0..3), 0x08A5BAD8(pointer,
// the scratch word) unless the pointer is the scratch itself, and 0x08A5B9EC(scratch). The scratch is a 0x30-byte frame slot.
void func_0897999C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 scratch = frame.at(0u);
        u32 cursor = self + 0x19Cu;
        u32 done = 0u;
        do {
            ctx.gpr[4] = scratch;
            ctx.gpr[5] = 0x08CF6ED8u;
            call_here(rt, ctx, 0x08A76AACu);
            done += 1u;
            ctx.gpr[4] = cursor;
            if (cursor != scratch) {
                ctx.gpr[5] = word(rt, scratch);
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            ctx.gpr[4] = scratch;
            cursor += 4u;
            call_here(rt, ctx, 0x08A5B9ECu);
        } while (done != 4u);
    }
}
// a0 = self, a2 = object (or 0), a3 and t0 = arguments: 0x089B9EA4(self, a1, a2, a3) first; self gets the vtable 0x08CBCAB0 and
// the object at +0x20; a non-zero object is released by 0x08A5BA08(object, a1). 0x08A76AA0(self+0x24, a1) and
// 0x08A983E8(self+0x28, t0) follow, then a tail jump to 0x0899C2CC with a0 = self and a1 = a3.
void func_0899C6E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[18] = G[8]; G[17] = G[4]; G[16] = G[6]; call_here(rt, ctx, 0x089B9EA4u); G[2] = 0x08CBCAB0u; G[4] = G[16]; put(rt, G[17], G[2]); put(rt, G[17] + 0x20u, G[16]); if (G[16] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[4] = G[17] + 0x24u; call_here(rt, ctx, 0x08A76AA0u); G[5] = G[18]; G[4] = G[17] + 0x28u; call_here(rt, ctx, 0x08A983E8u); G[4] = G[17]; G[5] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x0899C2CCu); }
// func_0899C6E0 with other constants:
void func_0899C65C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[18] = G[8]; G[17] = G[4]; G[16] = G[6]; call_here(rt, ctx, 0x089B9EA4u); G[2] = 0x08CBCAB0u; G[4] = G[16]; put(rt, G[17], G[2]); put(rt, G[17] + 0x20u, G[16]); if (G[16] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[4] = G[17] + 0x24u; call_here(rt, ctx, 0x08A76AA0u); G[5] = G[18]; G[4] = G[17] + 0x28u; call_here(rt, ctx, 0x08A983E8u); G[4] = G[17]; G[5] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x0899C2CCu); }
// a0 = self: the vtable 0x08CCB3F0 at +0 and 0x08CCB5DC at +0x38 are set; 0x08BE5C0C(word(self+0xA8), word(self+0xAC), frame)
// runs first. The range [word(self+0xA8), word(self+0xAC)) is rounded down to whole 8-byte steps (count = (end - begin) >> 3, times 8)
// and, when begin is set, 0x08A5BC54(begin, count, 4) runs; then 0x089D8D30(self, count, 4).
void func_089A1214(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CCB3F0u; G[17] = G[4]; G[6] = frame.at(0u); G[16] = G[4] + 0xA8u; put(rt, G[4], G[2]); G[2] = 0x08CCB5DCu; put(rt, G[4] + 0x38u, G[2]); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[4] + 0xA8u); call_here(rt, ctx, 0x08BE5C0Cu); G[2] = word(rt, G[17] + 0xA8u); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] = G[5] - G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 3); G[5] <<= 3; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17]; call_here(rt, ctx, 0x089D8D30u); } G[16] = s0; G[17] = s1; }
// a0 = self, a1 = pointer to a word. When self+0x150 holds an object, 0x089F0B0C(object, word(a1)) answering non-zero gives 1.
// Otherwise 0x089C9C34(frame, a1') answers a word (a1' = word(a1) when the object call ran); a zero word first calls
// 0x08A5BB7C(0x08CA4D1C, a1'); then 0x089C677C(word, a1) gives the answer, and the frame's word is released by 0x08A5B9EC.
void func_089A32C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 pointer_argument = argument;
    u32 answer = 1u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 object = word(rt, self + 0x150u);
        bool done = false;
        if (object != 0u) {
            pointer_argument = word(rt, argument);
            ctx.gpr[4] = object;
            ctx.gpr[5] = pointer_argument;
            call_here(rt, ctx, 0x089F0B0Cu);
            if (ctx.gpr[2] != 0u) {
                answer = 1u;
                done = true;
            }
        }
        if (!done) {
            ctx.gpr[4] = frame.at(0u);
            ctx.gpr[5] = pointer_argument;
            call_here(rt, ctx, 0x089C9C34u);
            const u32 code = word(rt, frame.at(0u));
            if (code == 0u) {
                ctx.gpr[4] = 0x08CA4D1Cu;
                ctx.gpr[5] = pointer_argument;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.gpr[4] = code;
            ctx.gpr[5] = argument;
            call_here(rt, ctx, 0x089C677Cu);
            answer = ctx.gpr[2];
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    ctx.gpr[2] = answer;
}
// a0 = self: 0x089A354C(frame + 4) fills a pointer there; zero gets 0x08A5BB7C(0x08CA4D28); bit 9 of word(pointer+0x138) goes
// to 0x08A85B1C(frame, bit); when self is not the frame word, 0x08A5BAD8(self, word(frame)) runs; then 0x08A5B9EC is called on
// frame and on frame + 4.
void func_089A3FEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089A354Cu); G[4] = 0x08CA4D28u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x138u); G[4] = frame.at(0u); G[5] = (G[5] >> 9) & 1u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self; the member at self+0x13C points to itself (and holds itself at +4) after 0x08BF5ADC(member) ran. A record of the
// vtable 0x08CCE7C0 at the frame is linked to self, then the virtual at +0x134 of self's vtable is called with (self, frame),
// then 0x089A3130(self) and, when it answers zero, 0x089A3868(self, 1) with f12 = f13 = 0.
void func_089A4070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x13Cu; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08BF5ADCu); put(rt, G[17] + 4u, G[17]); G[2] = 0x08CCE7C0u; G[5] = frame.at(0u); G[3] = word(rt, G[16]); put(rt, frame.at(0u), G[2]); put(rt, G[16] + 0x13Cu, G[17]); put(rt, frame.at(4u), G[16]); G[2] = word(rt, G[3] + 0x134u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x089A3130u); ctx.fpr[12] = 0.0f; G[4] = G[16]; G[5] = 1u; ctx.fpr[13] = ctx.fpr[12]; if (G[2] == 0u) call_here(rt, ctx, 0x089A3868u); } G[16] = s0; G[17] = s1; }
void func_089A94EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; ctx.fpr[1] = ctx.fpr[12] - ctx.fpr[13]; ctx.fpr[0] = std::fabs(ctx.fpr[1]); const bool near = ctx.fpr[0] < ctx.fpr[14]; ctx.fpr[0] = ctx.fpr[1] * ctx.fpr[15]; if (near) { ctx.fpr[0] = 0.0f; const bool up = ctx.fpr[0] < ctx.fpr[1]; ctx.fpr[14] = ctx.fpr[14] * ctx.fpr[15]; if (up) ctx.fpr[13] = ctx.fpr[13] + ctx.fpr[14]; else ctx.fpr[13] = ctx.fpr[13] - ctx.fpr[14]; ctx.fpr[0] = ctx.fpr[12] - ctx.fpr[13]; ctx.fpr[0] = std::fabs(ctx.fpr[0]); if (ctx.fpr[0] <= ctx.fpr[14]) ctx.fpr[13] = ctx.fpr[12]; ctx.fpr[0] = ctx.fpr[13]; return; } G[1] = 0x3C23D70Au; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[2] = std::fabs(ctx.fpr[0]); const bool tiny = ctx.fpr[2] < ctx.fpr[1]; ctx.fpr[13] = ctx.fpr[13] + ctx.fpr[0]; if (tiny) ctx.fpr[13] = ctx.fpr[12]; ctx.fpr[0] = ctx.fpr[13]; }
// a0 = self: stores the two vtables in self (+0x0, +0x38), releases the objects at +0x40 and +0x3C when set,
// then 0x0897D548(self + 0x38) and 0x08A7D4E4(self); tail call 0x08A5BC54(self, 100, 4).
void func_089BBBB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = self;
        put(rt, self, 0x08CB8F58u);
        ctx.gpr[2] = 0x08CB90F4u;
        put(rt, self + 0x38u, ctx.gpr[2]);
        ctx.gpr[4] = self + 0x58u;
        call_here(rt, ctx, 0x08A69D68u);
        const u32 first = word(rt, self + 0x40u);
        ctx.gpr[2] = first;
        ctx.gpr[4] = first;
        if (first != 0u) call_here(rt, ctx, 0x08A5B930u);
        const u32 second = word(rt, self + 0x3Cu);
        ctx.gpr[2] = second;
        ctx.gpr[4] = second;
        if (second != 0u) call_here(rt, ctx, 0x08A5B930u);
        ctx.gpr[4] = self + 0x38u;
        call_here(rt, ctx, 0x0897D548u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A7D4E4u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0x64u;
        ctx.gpr[6] = 4u;
    }
    ctx.gpr[16] = s0;
    jump(ctx, 0x08A5BC54u);
}
// a0 = self, a2 and a3 passed on: 0x08B344E0(self + 0x2B0, a1, a2, a3); then, when the object at self + 0x264 is set,
// its virtual at +0x5C(object, a1, a2, a3) gives the result (0 otherwise); 0x08B3457C(self + 0x2B0); returns that result.
void func_089BF318(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 s3 = ctx.gpr[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        const u32 inner = self + 0x2B0u;
        const u32 a2 = ctx.gpr[6];
        const u32 a3 = ctx.gpr[7];
        ctx.gpr[19] = inner;
        ctx.gpr[18] = self;
        ctx.gpr[17] = a3;
        ctx.gpr[16] = a2;
        ctx.gpr[4] = inner;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[6] = a2;
        const u32 object = word(rt, self + 0x264u);
        ctx.gpr[7] = a3;
        u32 result = 0u;
        if (object != 0u) {
            const u32 vtable = word(rt, object);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable + 0x5Cu);
            ctx.gpr[4] = object;
            call_here(rt, ctx, ctx.gpr[2]);
            result = ctx.gpr[2];
        }
        ctx.gpr[16] = result;
        ctx.gpr[4] = inner;
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.gpr[2] = result;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
}
// a0 = self, a1 = index: count = 0x089CDFC4(self, index). A count <= 0 gives -1. With bit 2 of the word at self + 0x14C the
// index is taken modulo the count (remainder, plus count when negative). Otherwise the index stands when it is >= 0 and
// 0x089CE0F8(self, index) is above it, and -1 in the other cases.
void func_089CE170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 index = ctx.gpr[5];
        ctx.gpr[17] = self;
        ctx.gpr[16] = index;
        call_here(rt, ctx, 0x089CDFC4u);
        const std::int32_t count = static_cast<std::int32_t>(ctx.gpr[2]);
        ctx.gpr[3] = ctx.gpr[2];
        const std::int32_t position = static_cast<std::int32_t>(index);
        std::uint32_t result = 0xFFFFFFFFu;
        if (count <= 0) {
            result = 0xFFFFFFFFu;
        } else if ((word(rt, self + 0x14Cu) & 4u) != 0u) {
            std::int32_t wrapped = position % count;
            if (wrapped < 0) wrapped += count;
            result = static_cast<std::uint32_t>(wrapped);
        } else if (position < 0) {
            result = 0xFFFFFFFFu;
        } else {
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x089CE0F8u);
            result = position < static_cast<std::int32_t>(ctx.gpr[2]) ? index : 0xFFFFFFFFu;
        }
        ctx.gpr[2] = result;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// a0 = out: 0x089D57AC(slot0) fills slot0 with an object (slot1 = scratch); its flag at +0x3C (0 when no object, after
// 0x08A5BB7C(0x08CA6DB0)) goes to 0x08A85B1C(slot1, flag != 0); when out != slot1, 0x08A5BAD8(out, [slot1]); then
// 0x08A5B9EC(slot1) and 0x08A5B9EC(slot0).
void func_089D57EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x089D57ACu); G[4] = 0x08CA6DB0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = load8(G[16] + 0x3Cu); G[4] = G[17]; G[5] = G[5] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = out: 0x089D5DF4(slot0) fills slot0 with an object (slot1 = scratch); its field at +0x2C, masked to 4 bits, goes to
// 0x08A85B1C(slot1, flag) (0x08A5BB7C(0x08CA6E2C) first when no object); when out != slot1, 0x08A5BAD8(out, [slot1]);
// then 0x08A5B9EC(slot1) and 0x08A5B9EC(slot0).
void func_089D6070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x089D5DF4u); G[4] = 0x08CA6E2Cu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x2Cu); G[4] = G[17]; G[5] &= 0xFu; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self, a1 = object, a2 = flag: when the flag is set, the object's virtual at +0x108 runs with a0 = object and
// a1 = self + 0x160; then tail call 0x089E0768(self, object, flag, 0, 0) with f12/f13 = self's floats at +0x150/+0x154.
// Without the flag, tail call 0x08A07B70 with the arguments unchanged.
void func_089E0D60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    u32 target = 0x08A07B70u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 object = ctx.gpr[5];
        const u32 flag = ctx.gpr[6];
        ctx.gpr[18] = flag;
        ctx.gpr[17] = self;
        ctx.gpr[16] = object;
        if (flag != 0u) {
            const u32 vtable = word(rt, object);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable + 0x108u);
            ctx.gpr[4] = object;
            ctx.gpr[5] = self + 0x160u;
            call_here(rt, ctx, ctx.gpr[2]);
            ctx.fpr[12] = float_at(rt, self + 0x150u);
            ctx.fpr[13] = float_at(rt, self + 0x154u);
            ctx.gpr[4] = self;
            ctx.gpr[5] = object;
            ctx.gpr[6] = flag;
            ctx.gpr[7] = 0u;
            ctx.gpr[8] = 0u;
            target = 0x089E0768u;
        }
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    jump(ctx, target);
}
// a0 = self, a1 = object, a2 = flag: when the flag is set, the object's virtual at +0x108 runs with a0 = object and
// a1 = self + 0x130; then tail call 0x089E0768(self, object, flag, 0, 1) with f12 = f13 = 0.0. Without the flag, tail call
// 0x08A07CE0 with the arguments unchanged.
void func_089E0DE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    u32 target = 0x08A07CE0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 object = ctx.gpr[5];
        const u32 flag = ctx.gpr[6];
        ctx.gpr[18] = flag;
        ctx.gpr[17] = self;
        ctx.gpr[16] = object;
        if (flag != 0u) {
            const u32 vtable = word(rt, object);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable + 0x108u);
            ctx.gpr[4] = object;
            ctx.gpr[5] = self + 0x130u;
            call_here(rt, ctx, ctx.gpr[2]);
            ctx.fpr[12] = 0.0f;
            ctx.fpr[13] = ctx.fpr[12];
            ctx.gpr[4] = self;
            ctx.gpr[5] = object;
            ctx.gpr[6] = flag;
            ctx.gpr[7] = 0u;
            ctx.gpr[8] = 1u;
            target = 0x089E0768u;
        }
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    jump(ctx, target);
}
void func_089E6B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_record_flag(rt, ctx, 20u);
}
void func_089E6D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_record_flag(rt, ctx, 19u);
}
void func_089E71EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_record_flag(rt, ctx, 18u);
}
void func_089E73CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_record_flag(rt, ctx, 17u);
}
void func_089E75AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_record_flag(rt, ctx, 16u);
}
// a0 = self, f12 = a, f13 = b: when 0x089E4DE0(self, a) gives an index >= 0 below 0x089E6B00(self), the record
// 0x089E5814(self, index) gets a at +0x18 and b at +0x1C.
void func_089E8238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        const float a = ctx.fpr[12];
        const float b = ctx.fpr[13];
        ctx.gpr[17] = self;
        put_float(rt, frame.at(0x14u), ctx.fpr[21]);
        ctx.fpr[21] = b;
        put_float(rt, frame.at(0x10u), ctx.fpr[20]);
        ctx.fpr[20] = a;
        call_here(rt, ctx, 0x089E4DE0u);
        const std::int32_t index = static_cast<std::int32_t>(ctx.gpr[2]);
        ctx.gpr[16] = ctx.gpr[2];
        ctx.gpr[4] = self;
        if (index >= 0) {
            call_here(rt, ctx, 0x089E6B00u);
            const bool inside = index < static_cast<std::int32_t>(ctx.gpr[2]);
            ctx.gpr[2] = inside ? 1u : 0u;
            ctx.gpr[4] = self;
            ctx.gpr[5] = ctx.gpr[16];
            if (inside) {
                call_here(rt, ctx, 0x089E5814u);
                put_float(rt, ctx.gpr[2] + 0x18u, ctx.fpr[20]);
                ctx.gpr[4] = self;
                ctx.gpr[5] = ctx.gpr[16];
                call_here(rt, ctx, 0x089E5814u);
                put_float(rt, ctx.gpr[2] + 0x1Cu, ctx.fpr[21]);
            }
        }
        ctx.fpr[21] = float_at(rt, frame.at(0x14u));
        ctx.fpr[20] = float_at(rt, frame.at(0x10u));
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// a0 = self, f12 = a, f13 = b: when 0x089E4DE0(self, a) gives an index >= 0 below 0x089E6B00(self), the record
// 0x089E5814(self, index) gets a at +0x10 and b at +0x14.
void func_089E82BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        const float a = ctx.fpr[12];
        const float b = ctx.fpr[13];
        ctx.gpr[17] = self;
        put_float(rt, frame.at(0x14u), ctx.fpr[21]);
        ctx.fpr[21] = b;
        put_float(rt, frame.at(0x10u), ctx.fpr[20]);
        ctx.fpr[20] = a;
        call_here(rt, ctx, 0x089E4DE0u);
        const std::int32_t index = static_cast<std::int32_t>(ctx.gpr[2]);
        ctx.gpr[16] = ctx.gpr[2];
        ctx.gpr[4] = self;
        if (index >= 0) {
            call_here(rt, ctx, 0x089E6B00u);
            const bool inside = index < static_cast<std::int32_t>(ctx.gpr[2]);
            ctx.gpr[2] = inside ? 1u : 0u;
            ctx.gpr[4] = self;
            ctx.gpr[5] = ctx.gpr[16];
            if (inside) {
                call_here(rt, ctx, 0x089E5814u);
                put_float(rt, ctx.gpr[2] + 0x10u, ctx.fpr[20]);
                ctx.gpr[4] = self;
                ctx.gpr[5] = ctx.gpr[16];
                call_here(rt, ctx, 0x089E5814u);
                put_float(rt, ctx.gpr[2] + 0x14u, ctx.fpr[21]);
            }
        }
        ctx.fpr[21] = float_at(rt, frame.at(0x14u));
        ctx.fpr[20] = float_at(rt, frame.at(0x10u));
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// a0 = self: sets the two vtables (self, self + 0x38); 0x08BE5B74([self+0xA8], [self+0xAC], a2 = frame slot); then
// 0x08A5BC54(first, span, 4) when first = [self+0xA8] is set, where span = (last - first) rounded down to 64 and
// last = [self+0xB0]; finally 0x089D8D30(self).
void func_089F8674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC7C38u; G[17] = G[4]; G[6] = frame.at(0u); G[16] = G[4] + 0xA8u; put(rt, G[4], G[2]); G[2] = 0x08CC7E24u; put(rt, G[4] + 0x38u, G[2]); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[4] + 0xA8u); call_here(rt, ctx, 0x08BE5B74u); G[2] = word(rt, G[17] + 0xA8u); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] = G[5] - G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 6); G[5] <<= 6; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17]; call_here(rt, ctx, 0x089D8D30u); } G[16] = s0; G[17] = s1; }
// a0 = self: as 0x089F8674 with the vtables 0x08CC71A0 / 0x08CC738C, 0x08BE5C58 for the first call and a span
// rounded down to 32: 0x08A5BC54(first, span, 4) when first is set, then 0x089D8D30(self).
void func_08A05884(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC71A0u; G[17] = G[4]; G[6] = frame.at(0u); G[16] = G[4] + 0xA8u; put(rt, G[4], G[2]); G[2] = 0x08CC738Cu; put(rt, G[4] + 0x38u, G[2]); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[4] + 0xA8u); call_here(rt, ctx, 0x08BE5C58u); G[2] = word(rt, G[17] + 0xA8u); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] = G[5] - G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 5); G[5] <<= 5; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17]; call_here(rt, ctx, 0x089D8D30u); } G[16] = s0; G[17] = s1; }
// a0 = self: 0x08A12150(slot1) fills slot1 with an object (slot0 = scratch); its flag at +0x1E (0x08CA9930 guard when
// no object) goes to 0x08A85B1C(slot0, flag != 0); when self != slot0, 0x08A5BAD8(self, [slot0]); then 0x08A5B9EC(slot0)
// and 0x08A5B9EC(slot1).
void func_08A122E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08A12150u); G[4] = 0x08CA9930u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = load8(G[16] + 0x1Eu); G[4] = frame.at(0u); G[5] = G[5] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self: as 0x08A122E0, with the flag at +0x1D.
void func_08A12364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08A12150u); G[4] = 0x08CA9930u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = load8(G[16] + 0x1Du); G[4] = frame.at(0u); G[5] = G[5] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self: sets the vtable; walks the list from [self + 0x10] up to the sentinel self + 8: each node's cursor
// (its +0x14 link) gets its virtual at +4 called with a0 = cursor, then 0x08B5F100(node) returns the next node.
// Tail call 0x08BF913C(self + 4, [self + 0xC]) at the end.
void func_089FD8B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCFD88u; G[18] = G[4] + 4u; G[17] = G[4] + 8u; put(rt, G[4], G[2]); G[2] = word(rt, G[18] + 0xCu); G[16] = G[2]; if (G[2] != G[17]) { G[2] = word(rt, G[2] + 0x14u); for (;;) { G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[4] = G[16]; call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; if (G[17] == G[16]) break; G[2] = word(rt, G[2] + 0x14u); } } G[5] = word(rt, G[18] + 8u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08BF913Cu); }
// a0 = self, a1 = flag: when the flag's low byte is set, 0x08A1AA24(self + 0x18). Otherwise 0x089C9C34(slot) fills a
// slot with an object (0x08A5BB7C(0x08CA9A60) when none); 0x089C4FD4(object) gives the value passed to 0x08A1AA24(self + 0x18),
// then 0x08A5B9EC(slot).
void func_08A14374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        const u32 flag = ctx.gpr[5] & 0xFFu;
        const u32 slot = frame.at(0u);
        ctx.gpr[17] = self;
        ctx.gpr[5] = 0u;
        ctx.gpr[2] = flag;
        ctx.gpr[4] = slot;
        if (flag != 0u) {
            ctx.gpr[4] = self + 0x18u;
            call_here(rt, ctx, 0x08A1AA24u);
        } else {
            call_here(rt, ctx, 0x089C9C34u);
            const u32 object = word(rt, slot);
            ctx.gpr[16] = object;
            if (object == 0u) {
                ctx.gpr[4] = 0x08CA9A60u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x089C4FD4u);
            ctx.gpr[5] = ctx.gpr[2];
            ctx.gpr[4] = self + 0x18u;
            call_here(rt, ctx, 0x08A1AA24u);
            ctx.gpr[4] = slot;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// a0 = self: sets the vtable 0x08CD0658; 0x08A5B9EC(self + 0x24); then the buffer at [self + 4] (body = buffer - 0xC) is
// dropped unless it is the shared empty body 0x08D74FD0: 0x08B60804(buffer - 4, -1) and, when the count was not
// positive, 0x08B8542C(body, frame slot). Then 0x0897D548(self) and 0x08B64654(self).
void func_08A19E50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD0658u);
        ctx.gpr[4] = self + 0x24u;
        call_here(rt, ctx, 0x08A5B9ECu);
        const u32 buffer = word(rt, self + 4u);
        const u32 body = buffer - 0xCu;
        ctx.gpr[3] = buffer;
        ctx.gpr[2] = 0x08D74FD0u;
        ctx.gpr[17] = body;
        ctx.gpr[5] = 0xFFFFFFFFu;
        ctx.gpr[4] = buffer - 4u;
        if (body != 0x08D74FD0u) {
            call_here(rt, ctx, 0x08B60804u);
            ctx.gpr[4] = body;
            ctx.gpr[5] = frame.at(0u);
            if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x0897D548u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B64654u);
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// Leaf, a0 = record: returns a time-like sum of the bytes at +0x18 (x 0x36EE80), +0x19 (x 0xEA60, added to a 64-bit
// accumulator), +0x17 (x 0x05265C00), the word at +0x1C (x 0x10624DD3) and the byte at +0x1A (x 1016), all as signed 64-bit
// products (Allegrex mult / madd), folded into v0 as the emitter does it.
void func_08A33148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 a = load8(record + 0x18u);
    const std::int32_t w = static_cast<std::int32_t>(word(rt, record + 0x1Cu));
    const u32 b = load8(record + 0x1Au);
    const u32 c = load8(record + 0x19u);
    const u32 d = load8(record + 0x17u);
    const std::uint64_t product_a = static_cast<std::uint64_t>(a) * 0x0036EE80u;
    const std::uint32_t low_a = static_cast<std::uint32_t>(product_a);
    const std::int64_t product_w = static_cast<std::int64_t>(w) * static_cast<std::int64_t>(0x10624DD3u);
    const std::uint32_t high_w = static_cast<std::uint32_t>(static_cast<std::uint64_t>(product_w) >> 32);
    const std::uint32_t scaled = ((b << 7) - (b << 2) + b) << 3;
    const std::uint64_t acc1 = ((static_cast<std::uint64_t>(high_w) << 32) | scaled) + static_cast<std::uint64_t>(c) * 0xEA60u;
    const std::uint32_t low1 = static_cast<std::uint32_t>(acc1);
    const std::uint32_t high1 = static_cast<std::uint32_t>(acc1 >> 32);
    const std::uint64_t acc2 = ((static_cast<std::uint64_t>(high1) << 32) | low_a) + static_cast<std::uint64_t>(d) * 0x05265C00u;
    const std::uint32_t low2 = static_cast<std::uint32_t>(acc2);
    const std::uint32_t sign = static_cast<std::uint32_t>(w >> 31);
    const std::uint32_t high_term = static_cast<std::uint32_t>(static_cast<std::int32_t>(high_w) >> 6);
    ctx.gpr[2] = high_term - sign + low1 + low2;
}
// a0 = record, a1 = out, a3 = pointer to an object: count = object->vtable[+0x4C](object) (0x08A5BB7C(0x08CB00F8) guard
// when null); 0x08A5FA8C(slot, low word of stride * count), stride = [record + 0x14]; then 0x08A5BAD8(out, [slot]) when
// out != slot, and 0x08A5B9EC(slot).
void func_08A5FDE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x14u); G[4] = 0x08CB00F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[18])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[4] = frame.at(0u); G[5] = ctx.lo; call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = record, a1 = out, a3 = pointer to an object: the object's virtual at +0x4C gives a count; the result is
// (record's word at +0x14 < count) unsigned, passed as 0x08A97A6C(slot, !result); then 0x08A5BAD8(out, [slot]) when
// out != slot, and 0x08A5B9EC(slot). Guard 0x08A5BB7C(0x08CB00F8) when the object is null.
void func_08A6026C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = word(rt, G[4] + 0x14u); G[4] = 0x08CB00F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] < G[2] ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 0x1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// As 0x08A6026C with the comparison reversed: the result is (count < record's word at +0x14) unsigned.
void func_08A60370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = word(rt, G[4] + 0x14u); G[4] = 0x08CB00F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[2] < G[17] ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 0x1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Signed halfword at a0+0x14 times the object (a3) virtual result at +0x38; the product goes through 0x08A85B1C into a scratch (frame +0).
// The scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, then released (0x08A5B9EC).
void func_08A736A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 list = word(rt, ctx.gpr[7]);
    const u32 destination = ctx.gpr[5];
    const u32 field = sext(load16(ctx.gpr[4] + 0x14u), 16);
    ctx.gpr[4] = 0x08CB0BA8u;
    if (list == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 method = word(rt, word(rt, list) + 0x38u);
    ctx.gpr[4] = list;
    const u32 answer = call_indirect(rt, ctx, method, {});
    const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(field)) * static_cast<s32>(answer);
    ctx.lo = static_cast<u32>(product);
    ctx.hi = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = ctx.lo;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = destination;
    if (destination != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Signed halfword at a0+0x14 compared with the object (a3) virtual result at +0x38. Its flag (flag = 1 when field == virtual result (the xor is zero)) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08A73944(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] ^ G[2]; G[4] = frame.at(0u); G[5] = G[2] < 0x1u ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Signed halfword at a0+0x14 compared with the object (a3) virtual result at +0x38. Its flag (flag = 1 when field != virtual result) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08A739C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] ^ G[2]; G[4] = frame.at(0u); G[5] = G[0] < G[2] ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Signed halfword at a0+0x14 compared with the object (a3) virtual result at +0x38. Its flag (flag = field >= virtual result, signed) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08A73ACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 0x1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Signed halfword at a0+0x14 compared with the object (a3) virtual result at +0x38. Its flag (flag = virtual result >= field, signed) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08A73BD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = sext(load16(G[4] + 0x14u), 16); G[4] = 0x08CB0BA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[17]) ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 0x1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Signed byte at a0+0x14 times the object (a3) virtual result at +0x34; the product goes through 0x08A85B1C into a scratch (frame +0).
// The scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, then released (0x08A5B9EC).
void func_08A9641C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = sext(load8(G[4] + 0x14u), 8); G[4] = 0x08CB21E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[18])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[4] = frame.at(0u); G[5] = ctx.lo; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Signed byte at a0+0x14 compared with the object (a3) virtual result at +0x34. Its flag (flag = 1 when field == virtual result (the xor is zero)) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08A966B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = sext(load8(G[4] + 0x14u), 8); G[4] = 0x08CB21E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] ^ G[2]; G[4] = frame.at(0u); G[5] = G[2] < 0x1u ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Signed byte at a0+0x14 compared with the object (a3) virtual result at +0x34. Its flag (flag = 1 when field != virtual result) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08A9673C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = sext(load8(G[4] + 0x14u), 8); G[4] = 0x08CB21E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] ^ G[2]; G[4] = frame.at(0u); G[5] = G[0] < G[2] ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Signed byte at a0+0x14 compared with the object (a3) virtual result at +0x34. Its flag (flag = field >= virtual result, signed) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08A96840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = sext(load8(G[4] + 0x14u), 8); G[4] = 0x08CB21E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 0x1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Signed byte at a0+0x14 compared with the object (a3) virtual result at +0x34. Its flag (flag = virtual result >= field, signed) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08A96944(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = sext(load8(G[4] + 0x14u), 8); G[4] = 0x08CB21E8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[17]) ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 0x1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Unsigned byte at a0+0x14 compared with the object (a3) virtual result at +0x30. Its flag (flag = 1 when field != virtual result) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08A97ED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = load8(G[4] + 0x14u); G[4] = 0x08CB2298u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] ^ G[2]; G[4] = frame.at(0u); G[5] = G[0] < G[2] ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Unsigned halfword at a0+0x14 times the object (a3) virtual result at +0x48; the product goes through 0x08A85B1C into a scratch (frame +0).
// The scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, then released (0x08A5B9EC).
void func_08AB0588(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[18])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[4] = frame.at(0u); G[5] = ctx.lo; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Unsigned halfword at a0+0x14 compared with the object (a3) virtual result at +0x48. Its flag (flag = 1 when field == virtual result (the xor is zero)) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08AB0824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] ^ G[2]; G[4] = frame.at(0u); G[5] = G[2] < 0x1u ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Unsigned halfword at a0+0x14 compared with the object (a3) virtual result at +0x48. Its flag (flag = 1 when field != virtual result) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08AB08A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] ^ G[2]; G[4] = frame.at(0u); G[5] = G[0] < G[2] ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Unsigned halfword at a0+0x14 compared with the object (a3) virtual result at +0x48. Its flag (flag = field >= virtual result, unsigned) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08AB09AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] < G[2] ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 0x1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Unsigned halfword at a0+0x14 compared with the object (a3) virtual result at +0x48. Its flag (flag = virtual result >= field, unsigned) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08AB0AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = load16(G[4] + 0x14u); G[4] = 0x08CB3A78u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[2] < G[17] ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 0x1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Unsigned byte at a0+0x14 times the object (a3) virtual result at +0x44; the product goes through 0x08A85B1C into a scratch (frame +0).
// The scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, then released (0x08A5B9EC).
void func_08AB1D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[18])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[4] = frame.at(0u); G[5] = ctx.lo; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Unsigned byte at a0+0x14 compared with the object (a3) virtual result at +0x44. Its flag (flag = 1 when field == virtual result (the xor is zero)) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08AB1FD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] ^ G[2]; G[4] = frame.at(0u); G[5] = G[2] < 0x1u ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Unsigned byte at a0+0x14 compared with the object (a3) virtual result at +0x44. Its flag (flag = 1 when field != virtual result) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08AB2054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] ^ G[2]; G[4] = frame.at(0u); G[5] = G[0] < G[2] ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Unsigned byte at a0+0x14 compared with the object (a3) virtual result at +0x44. Its flag (flag = field >= virtual result, unsigned) goes to 0x08A97A6C(scratch, flag) (frame +0);
// then the scratch is copied into a1 (0x08A5BAD8) unless it is a1 itself, and released (0x08A5B9EC).
void func_08AB2158(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[17] < G[2] ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 0x1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = a record whose byte +0x14 is the limit, a1 = the destination slot, a3 = the slot holding an object. The object's
// virtual +0x44 gives an index (the empty slot calls 0x08A5BB7C with 0x08CB3AF0 first); the flag `index >= limit` (unsigned)
// goes through 0x08A97A6C into a scratch word, which is copied to the destination (0x08A5BAD8) unless it is the scratch
// itself, then the scratch is released (0x08A5B9EC).
void func_08AB225C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = word(rt, G[7]); G[18] = G[5]; G[17] = load8(G[4] + 0x14u); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[2] < G[17] ? 1u : 0u; G[4] = frame.at(0u); G[5] = G[2] ^ 0x1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self. 0x08A61C18 fills the frame's word 0 with an object (the empty one calls 0x08A5BB7C with 0x08CB02D0); the flag
// `object+0x50 != 0` goes through 0x08A97A6C into the scratch word at frame +4, which is copied into self (0x08A5BAD8) unless
// self is the scratch, then both are released (0x08A5B9EC).
void func_08A61E58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A61C18u); G[4] = 0x08CB02D0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x50u); G[5] = G[5] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a0 = self. Like 08A61E58 with 0x08A810F4 filling frame word 0 (the empty object calls 0x08A5BB7C with 0x08CB15FC); the flag
// `object+0x28 == 0` goes through 0x08A97A6C into the scratch at frame +4, which is copied into self (0x08A5BAD8) unless self
// is the scratch, then both are released (0x08A5B9EC).
void func_08A815B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A810F4u); G[4] = 0x08CB15FCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x28u); G[5] = G[5] < 1u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a2 > 0 (signed): 0x08A3A9D0 fills frame word 0 with a record (the null record calls 0x08A5BB7C with 0x08CAD544); the object in
// the slot a3 (null: 0x08CAD518) answers its virtual +0x54 with a float, stored at record+0x28; then frame word 0 is released.
// a2 <= 0: nothing happens.
void func_08A3AB70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A3A9D0u);
        const u32 record = word(rt, frame.at(0u));
        if (record == 0u) {
            ctx.gpr[4] = 0x08CAD544u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 object = word(rt, slot);
        if (object == 0u) {
            ctx.gpr[4] = 0x08CAD518u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const GuestResult answer = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x54u), {object}, {});
        put_float(rt, record + 0x28u, answer.f0);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// a0 = self: the word at self becomes 0x08CD12A0, then the counted buffer at self+0x108 loses one reference
// (drop_buffer_reference, frame word 0 as the slot), then 0x08A780B0(self) and 0x08A5BC54(self, 0x10C, 4) run.
void func_08A40080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 buffer = word(rt, self + 0x108u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD12A0u);
    drop_buffer_reference(rt, ctx, buffer, frame.at(0u));
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08A780B0u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x10Cu;
    ctx.gpr[6] = 4u;
    call_here(rt, ctx, 0x08A5BC54u);
}
// a0 = self, a1 = destination, a2 = an argument. 0x08A431F8 fills frame word 0 with an object (the empty one calls 0x08A5BB7C
// with 0x08CADBFC); 0x08B855E0(object+0x44, a2) runs; 0x08A42F54(self, a1, frame word 0) runs; then frame word 0 is released.
void func_08A436A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = G[5]; G[17] = G[6]; call_here(rt, ctx, 0x08A431F8u); G[4] = 0x08CADBFCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x44u; G[5] = G[17]; call_here(rt, ctx, 0x08B855E0u); G[4] = G[19]; G[5] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08A42F54u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// a0 = a record whose 64-bit integer is at +0x18 (low word) and +0x1C (high word). 0x08B6EE4C(value, 0) decides the sign:
// a positive value goes straight to 0x08B6EF68 (the 64-bit to float conversion); otherwise the value is halved with its low
// bit kept as a sticky bit, converted, and the float result is doubled (f0 + f0). The float comes back in f0.
void func_08A5D950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 low = word(rt, ctx.gpr[4] + 0x18u);
    const u32 high = word(rt, ctx.gpr[4] + 0x1Cu);
    ctx.gpr[4] = low;
    ctx.gpr[5] = high;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    call_here(rt, ctx, 0x08B6EE4Cu);
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        ctx.gpr[4] = low;
        ctx.gpr[5] = high;
        call_here(rt, ctx, 0x08B6EF68u);
    } else {
        const u32 shifted_low = (low >> 1u) | (high << 31u);
        const u32 shifted_high = high >> 1u;
        ctx.gpr[4] = (low & 1u) | shifted_low;
        ctx.gpr[5] = shifted_high;
        ctx.gpr[6] = shifted_low;
        ctx.gpr[7] = shifted_high;
        call_here(rt, ctx, 0x08B6EF68u);
        ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[0];
    }
}
// a2 == 1 (else returns 1 at once): 0x08A61C18(scratch = frame +4, a3) fills the scratch; 0x08A60D90(frame word 0, a1) takes
// it; the object in frame word 0 (null: 0x08CB01D8 through 0x08A5BB7C) goes to 0x08A61444(object, scratch); then both
// scratch words are released (0x08A5B9EC).
void func_08A614A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 1u;
    if (ctx.gpr[6] == 1u) {
        const u32 destination = ctx.gpr[5];
        const u32 value = ctx.gpr[7];
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(4u);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = value;
        call_here(rt, ctx, 0x08A61C18u);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = destination;
        call_here(rt, ctx, 0x08A60D90u);
        const u32 object = word(rt, frame.at(0u));
        if (object == 0u) {
            ctx.gpr[4] = 0x08CB01D8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = object;
        ctx.gpr[5] = scratch;
        call_here(rt, ctx, 0x08A61444u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// a0 = self, a1 = a slot holding an object (null: 0x08CB0E38 through 0x08A5BB7C). The object's virtual +0x24 answers a word,
// stored in frame word 0; 0x08A924F0(scratch = frame +4, frame word 0) fills the scratch, which is copied into self
// (0x08A5BAD8) unless self is the scratch, then the scratch is released (0x08A5B9EC).
void func_08A78BE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = 0x08CB0E38u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x24u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08A924F0u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A97DC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_flag_string(rt, ctx, true, 0u);
}
void func_08A97E4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_flag_string(rt, ctx, false, 1u);
}
// a0 = self, a1 = a list header (begin word at +0x14, end word at +0x18). When begin == end, 0x08A76AA0(self, begin) runs.
// Otherwise 0x08A76ABC(frame, begin) fills the frame, 0x08C2E0AC(header+0x14, its current begin) runs, 0x08A76ABC(self, frame)
// runs, and the frame is released (0x08A5B9EC). Returns self.
void func_08A99050(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 header = ctx.gpr[5];
    const u32 record = header + 0x14u;
    GuestFrame frame(ctx, 0x20u);
    const u32 begin = word(rt, record);
    const u32 end = word(rt, record + 4u);
    ctx.gpr[5] = begin;
    if (begin != end) {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A76ABCu);
        ctx.gpr[4] = record;
        ctx.gpr[5] = word(rt, header + 0x14u);
        call_here(rt, ctx, 0x08C2E0ACu);
        ctx.gpr[4] = self;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08A76ABCu);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A76AA0u);
    }
    ctx.gpr[2] = self;
}
// a0 = self. Writes the constant 0x08CD5618 to self's word 0, then 0x08C2ADCC(first, second of the vector at +0x3C, frame word 0),
// then 0x08A5BC54(begin, (end - begin) rounded down to 4, 4) when begin is not null (begin and end are the words at +0x3C and +0x44),
// then 0x08C2AE10(self+0x24, word at +0x2C), then 0x08AAE904(self).
void func_08AAEA28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CD5618u; G[17] = G[4]; G[6] = frame.at(0u); G[16] = G[4] + 0x3Cu; put(rt, G[4], G[2]); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[4] + 0x3Cu); call_here(rt, ctx, 0x08C2ADCCu); G[2] = word(rt, G[17] + 0x3Cu); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] = G[5] - G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17] + 0x24u; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C2AE10u); G[4] = G[17]; call_here(rt, ctx, 0x08AAE904u); } G[16] = s0; G[17] = s1; }
// a0 = a record, a1 = an object (may be null). When the object's word +0xA8 is 0: the record's byte +0xC is cleared, its words
// +4 and +8 take the object's words +0xC8 and +0xB8, 0x08ABB984(record, 0) runs, the byte +0xD is set and the answer is 1.
// Then the handler word at record+0x1C, when not null, is entered as a tail call with a0 = the word at record+0x20 and
// a1 = the object.
void func_08AB91D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    if (object != 0u && word(rt, object + 0xA8u) == 0u) {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, object + 0xC8u);
        const u32 second = word(rt, object + 0xB8u);
        store8(record + 0xCu, 0u);
        put(rt, record + 4u, first);
        put(rt, record + 8u, second);
        ctx.gpr[4] = record;
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, 0x08ABB984u);
        store8(record + 0xDu, 1u);
        ctx.gpr[2] = 1u;
    }
    const u32 handler = word(rt, record + 0x1Cu);
    if (handler != 0u) {
        ctx.gpr[4] = word(rt, record + 0x1Cu + 4u);
        ctx.gpr[5] = object;
        jump(ctx, handler);
    }
}
// Calls the virtual +0x68 of every object in the list at 0x08D77184 (a node: next word at +0, object at +4), then 0x08ABA3AC(),
// then the virtual +0x6C of every object in the list again.
void func_08ABB2E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0x08D70000u; G[16] = word(rt, 0x08D77184u); if (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); for (;;) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x68u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); if (G[16] == 0u) break; G[4] = word(rt, G[16] + 4u); } } call_here(rt, ctx, 0x08ABA3ACu); G[16] = word(rt, 0x08D77184u); if (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); for (;;) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x6Cu); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); if (G[16] == 0u) break; G[4] = word(rt, G[16] + 4u); } } } G[16] = s0; G[17] = s1; }
// The object cached at 0x08CFFADC is made on first use by 0x08B1D7F0(0x08CB43D0, 0x08CB43E4) and stored there; a null object
// answers 0. Otherwise 0x08B35FD8(object, 0x08CB43E8) runs; when it answers non-zero, the object is tail-called into
// 0x08B77BFC(object, 0x08CB43E8), else the answer is 0.
void func_08ABD79C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        u32 object = word(rt, 0x08CFFADCu);
        if (object == 0u) {
            ctx.gpr[4] = 0x08CB43D0u;
            ctx.gpr[5] = 0x08CB43E4u;
            call_here(rt, ctx, 0x08B1D7F0u);
            object = ctx.gpr[2];
            put(rt, 0x08CFFADCu, object);
        }
        if (object != 0u) {
            ctx.gpr[4] = object;
            ctx.gpr[5] = 0x08CB43E8u;
            call_here(rt, ctx, 0x08B35FD8u);
            tail = ctx.gpr[2] != 0u;
        }
        if (!tail) ctx.gpr[2] = 0u;
    }
    if (tail) jump(ctx, 0x08B77BFCu);
}
// a0 = a base, a1 = an index: the record at a0 + 240 * a1 holds a byte at +0x4F5; when it is zero the answer is 0. Otherwise
// 0x08ACD8B4(a0, entry), 0x08B24278(the word at record+0x4C8), 0x08ACDC00(a0, entry) and 0x08ACD7F4(a0, entry) run (entry =
// a0 + 240 * a1 + 0x420), then the record's byte +0x4F5 is cleared.
void func_08ACDC90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = self + ((ctx.gpr[5] << 8u) - (ctx.gpr[5] << 4u));
    const u32 entry = record + 0x420u;
    if (load8(record + 0x4F5u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = entry;
    call_here(rt, ctx, 0x08ACD8B4u);
    ctx.gpr[4] = word(rt, record + 0x4C8u);
    call_here(rt, ctx, 0x08B24278u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = entry;
    call_here(rt, ctx, 0x08ACDC00u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = entry;
    call_here(rt, ctx, 0x08ACD7F4u);
    store8(record + 0x4F5u, 0u);
}
// a0 = self, a1 = a table, a2 = an index (8-byte entries), a3 = an argument. Entry words +0xC and +0x10 go to self+0x28 and
// self+0x24; 0x08AD7CA0 runs for self+4 and for self+0x14 (a0 each time, a2 = the entry address); then the tail call
// 0x08AD8308(self, a3).
void func_08AD8334(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = ctx.gpr[5];
    const u32 entry = (ctx.gpr[6] << 3u) + table;
    const u32 argument = ctx.gpr[7];
    ctx.gpr[6] = entry;
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self + 0x28u, word(rt, entry + 0xCu));
        put(rt, self + 0x24u, word(rt, entry + 0x10u));
        for (u32 i = 0u; i < 2u; ++i) {
            ctx.gpr[4] = self + 4u + 0x10u * i;
            call_here(rt, ctx, 0x08AD7CA0u);
        }
        ctx.gpr[4] = self;
        ctx.gpr[5] = argument;
    }
    jump(ctx, 0x08AD8308u);
}
// a0 = self, a1 = an index. The object from 0x08ADB278(self, 0x08C90E8C) (null answers 0) must have a table at +0x68 and the
// index must lie in 0 .. word(obj+0x6C)-1 (signed); then the answer is word(obj+0x14) + the entry's word +0x10 at table + 12 *
// index, or 0x08C90E14 when that word is null. Other cases answer 0.
void func_08ADC0F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[5] = 0x08C90E8Cu;
    call_here(rt, ctx, 0x08ADB278u);
    const u32 object = ctx.gpr[2];
    u32 answer = 0u;
    if (object != 0u) {
        const u32 table = word(rt, object + 0x68u);
        const s32 count_less_one = static_cast<s32>(word(rt, object + 0x6Cu) - 1u);
        if (table != 0u && static_cast<s32>(index) >= 0 && static_cast<s32>(index) <= count_less_one) {
            const u32 entry = table + index * 12u;
            const u32 base = word(rt, entry + 0x10u);
            answer = base != 0u ? word(rt, object + 0x14u) + base : 0x08C90E14u;
        }
    }
    ctx.gpr[2] = answer;
}
// a0 = self, a1 = an index, a2 = an out pointer. The object from 0x08ADB278(self, 0x08C90FD0) (null answers 0) must have a table at
// +0x28 and the index must lie in 0 .. word(obj+0x30)-1 (signed); then the entry (table + 8 * index) word +8 is stored at *a2 and
// the answer is word(obj+0x14) + the entry's word +0xC. Other cases answer 0.
void func_08ADCEC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[5] = 0x08C90FD0u;
    call_here(rt, ctx, 0x08ADB278u);
    const u32 object = ctx.gpr[2];
    u32 answer = 0u;
    if (object != 0u) {
        const u32 table = word(rt, object + 0x28u);
        const s32 count_less_one = static_cast<s32>(word(rt, object + 0x30u) - 1u);
        if (table != 0u && static_cast<s32>(index) >= 0 && static_cast<s32>(index) <= count_less_one) {
            const u32 entry = table + index * 8u;
            put(rt, out, word(rt, entry + 8u));
            answer = word(rt, object + 0x14u) + word(rt, entry + 0xCu);
        }
    }
    ctx.gpr[2] = answer;
}
// a0 = self, a1 = a count. The count times, the virtual +0x34 of self answers a byte v and the total becomes
// total * 100 + 10 * (v >> 4) + (v & 15) (arithmetic shift). Answers the total (0 for a count <= 0).
void func_08AE3D30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x20u);
    u32 total = 0u;
    for (s32 remaining = count; remaining > 0; --remaining) {
        const u32 value = call_indirect(rt, ctx, word(rt, self + 0x34u), {self});
        total = total * 100u + 10u * sra(value, 4u) + (value & 0xFu);
    }
    ctx.gpr[2] = total;
}
// a0 = a node whose word +0x1C is a root object, a1 = a key, a2 = a shift. A root whose word +8 is negative answers 1 at once
// (null answers that too). Otherwise walk: each node (+4 = candidate, +8 = link) with (link >> (a2 & 31)) == a1 calls
// 0x08AE740C(node, candidate); the walk goes on to the candidate while its word +8 is not negative. Answers the last slti
// (1 when the walk ends on a negative candidate), or what 0x08AE740C left after a match.
void func_08AE753C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[3] = word(rt, G[4] + 0x1Cu); G[4] = 0u; G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] == 0u) G[4] = G[3]; G[17] = G[6]; while (G[4] != 0u) { G[5] = word(rt, G[4] + 4u); G[3] = word(rt, G[4] + 8u); G[16] = 0u; G[2] = word(rt, G[5] + 8u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> (G[17] & 31u)); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] == 0u) G[16] = G[5]; if (G[3] == G[18]) call_here(rt, ctx, 0x08AE740Cu); G[4] = G[16]; } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AE91CC (a0 = self): walks the list at +0x1C (an entry whose word +8 has bit 31 set ends it) and, for each entry,
// calls 0x08AE8EAC(entry), ORs the low bits of its answer into self's +0xC flags and the entry's +0x70 signed half into
// the entry's own +0x5C; v0 = the last stop test (1 when it stopped, else 0).
void func_08AE91CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = 0u; G[3] = word(rt, G[4] + 0x1Cu); G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] == 0u) G[16] = G[3]; G[17] = G[4]; while (G[16] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x08AE8EACu); G[3] = word(rt, G[17] + 0xCu); G[2] &= 0x160u; G[4] = word(rt, G[17] + 0x10u); G[3] |= G[2]; put(rt, G[17] + 0xCu, G[3]); G[2] = sext(load16(G[4] + 0x70u), 16); G[3] = sext(load16(G[16] + 0x5Cu), 16); G[4] = word(rt, G[16] + 4u); G[3] |= G[2]; store16(G[16] + 0x5Cu, G[3]); G[2] = word(rt, G[4] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] != 0u) G[4] = 0u; G[16] = G[4]; } } G[16] = s0; G[17] = s1; }
// 0x08AEFF5C (no argument): shuts the 0x08D41AD0 block down: 0x08AF0910(0), then releases the two handles at +0x538
// and +0x53C when they are non-negative (each left at -1) and the object at +0x540 (which clears +0x544).
void func_08AEFF5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = 0u; call_here(rt, ctx, 0x08AF0910u); G[2] = 0x08D40000u; G[16] = 0x08D41AD0u; G[3] = word(rt, G[16] + 0x538u); G[4] = G[3]; if (static_cast<std::int32_t>(G[3]) >= 0) { call_here(rt, ctx, 0x08C7A9E0u); G[3] = 0xFFFFFFFFu; put(rt, G[16] + 0x538u, G[3]); } G[2] = word(rt, G[16] + 0x53Cu); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7A9C8u); G[3] = 0xFFFFFFFFu; put(rt, G[16] + 0x53Cu, G[3]); } G[2] = word(rt, G[16] + 0x540u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08AD85C8u); put(rt, G[16] + 0x544u, 0u); put(rt, G[16] + 0x540u, 0u); } } G[16] = s0; }
// 0x08AF3000 (a0 = self, a1 = an object): the virtual at +0xC of the object's +4 (or +8) handler writes a vector into the
// frame, whose +0x30 element is lowered by the float at the object's +0xC and passed to 0x08B4E734(self, frame); when
// neither handler exists 0x08AF4088(self, object) runs instead. v0 = self.
void func_08AF3000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[17] = self;
    ctx.gpr[16] = object;
    u32 handler = word(rt, object + 4u);
    bool missing = false;
    if (handler == 0u) {
        handler = word(rt, object + 8u);
        if (handler == 0u) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = object;
            call_here(rt, ctx, 0x08AF4088u);
            missing = true;
        }
    }
    if (!missing) {
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = handler;
        call_here(rt, ctx, word(rt, word(rt, handler) + 0x0Cu));
        const float lowered = float_at(rt, frame.at(0x30u)) - float_at(rt, object + 0x0Cu);
        put_float(rt, frame.at(0x30u), lowered);
        ctx.gpr[4] = self;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08B4E734u);
    }
    ctx.gpr[2] = self;
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// 0x08AF4930 (a0 = the object; v0 = f0 = an angle in degrees): 0x08B65F0C is called twice with f12 = (word +0x24 + 1) / word +0x14 and
// (word +0x24 - 1) / word +0x14; f0 is the absolute difference of the two results, times 180 and divided by pi.
void func_08AF4930(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{53u, 0x14u}, {54u, 0x18u}, {55u, 0x1Cu}, {31u, 0x0u}, {52u, 0x10u}});
    const float center = float_at(rt, self + 0x24u);
    const float scale = float_at(rt, self + 0x14u);
    ctx.fpr[12] = (center + 1.0f) / scale;
    call_set(rt, ctx, 0x08B65F0Cu, {});
    const float upper = ctx.fpr[0];
    ctx.fpr[12] = (center - 1.0f) / scale;
    call_set(rt, ctx, 0x08B65F0Cu, {});
    const float span = psp_mul(std::fabs(upper - ctx.fpr[0]), 180.0f);
    ctx.fpr[0] = span / std::bit_cast<float>(0x40490FDBu);
}
// 0x08AF9794 (a0 = self, a1 = a source, a2 = a flag): 0x08AF9784(self, source, flag) always runs; when the flag is set
// 0x08C4199C(source, self + 0x30) runs and, if self's +0x30 is then non-zero, 0x08B5379C is tail-called with the four
// words of the source and that value.
void func_08AF9794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[18] = self;
    ctx.gpr[17] = source;
    ctx.gpr[16] = flag;
    call_here(rt, ctx, 0x08AF9784u);
    u32 value = 0;
    bool tail = false;
    if (flag != 0u) {
        ctx.gpr[4] = source;
        ctx.gpr[5] = self + 0x30u;
        call_here(rt, ctx, 0x08C4199Cu);
        value = word(rt, self + 0x30u);
        ctx.gpr[2] = value;
        tail = value != 0u;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    if (tail) {
        ctx.gpr[4] = word(rt, source);
        ctx.gpr[5] = value;
        ctx.gpr[6] = word(rt, source + 4u);
        ctx.gpr[7] = word(rt, source + 8u);
        ctx.gpr[8] = word(rt, source + 0xCu);
        jump(ctx, 0x08B5379Cu);
    }
}
// 0x08AFA364 (a0 = self, a1/a3 = ?, a2 = a flag): for every index below the count at self's unsigned half +0x10,
// 0x08AFA208(self, a1, flag, index, a3) runs (the count is re-read each time); v0 = the last "more" test.
void func_08AFA364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 s3 = ctx.gpr[19];
    const u32 s4 = ctx.gpr[20];
    const u32 self = ctx.gpr[4];
    const u32 argument1 = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    const u32 argument3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[20] = argument1;
    ctx.gpr[19] = argument3;
    ctx.gpr[18] = flag;
    ctx.gpr[17] = self;
    const u32 count = load16(self + 0x10u);
    ctx.gpr[2] = count;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0;
        u32 more;
        do {
            ctx.gpr[4] = self;
            ctx.gpr[5] = argument1;
            ctx.gpr[6] = flag;
            ctx.gpr[7] = index;
            ctx.gpr[8] = argument3;
            call_here(rt, ctx, 0x08AFA208u);
            const u32 total = load16(self + 0x10u);
            ++index;
            more = static_cast<s32>(index) < static_cast<s32>(total) ? 1u : 0u;
            ctx.gpr[2] = more;
        } while (more != 0u);
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
    ctx.gpr[20] = s4;
}
// 0x08B016F4 (a0 = self, a1 = a target): 0x08B01070(a1, self), then the target's half +6 gets self's signed half +0x50
// and its half at +0x50 the index of the target in the table at self's +0x58 (bytes / 8, -1 when a1 is null) unless
// self's +0x50 is -1, whose +0x52 then takes that index; the counter at +0x54 is bumped. v0 = the new count.
void func_08B016F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    ctx.gpr[17] = target;
    ctx.gpr[4] = target;
    ctx.gpr[5] = self;
    call_here(rt, ctx, 0x08B01070u);
    const u32 slot = self + 0x50u;
    store16(target + 6u, sext(load16(slot), 16));
    u32 index = 0xFFFFFFFFu;
    if (target != 0u) {
        const u32 difference = target - word(rt, word(rt, self + 0x58u));
        index = sext(static_cast<u32>(static_cast<s32>(difference) >> 3) & 0xFFFFu, 16);
    }
    const u32 value = sext(index & 0xFFFFu, 16);
    if (sext(load16(slot), 16) == 0xFFFFFFFFu) store16(slot + 2u, value);
    store16(slot, value);
    const u32 count = word(rt, slot + 4u) + 1u;
    put(rt, slot + 4u, count);
    ctx.gpr[2] = count;
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// 0x08B09824 (a0 = self): under the lock 0x08D473E8: 0x08B09394(*self), 0x08B3177C(*self + 0x120), the virtual at +0x20
// of *(*self + 0x110) when it exists and 0x08B093D4(self) when the byte at *self + 0x11C is set; the lock is released
// by the tail call 0x08B3457C.
void func_08B09824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0x08D40000u; G[16] = G[4]; G[4] = 0x08D473E8u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08B09394u); G[4] = word(rt, G[16]); G[4] += 0x120u; call_here(rt, ctx, 0x08B3177Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x110u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x20u); call_here(rt, ctx, G[3]); G[3] = word(rt, G[16]); } G[2] = load8(G[3] + 0x11Cu); G[4] = G[16]; if (G[2] != 0u) call_here(rt, ctx, 0x08B093D4u); G[4] = 0x08D473E8u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
// 0x08B0B448 (a0 = self, a1 = a source, a2/a3 = two words): 0x08B77C14(source, self + 0x20, bswap(*self + 0xC), 0x10,
// 0x08B0B870) looks a node up; when it answers one, its +4 word is released (0x08B35254, byte-swapped) and the two words
// are stored byte-swapped at its +8 and +4. v0 = 1 when found, else 0.
void func_08B0B448(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[18] = second;
    ctx.gpr[17] = first;
    ctx.gpr[4] = source;
    ctx.gpr[5] = self + 0x20u;
    ctx.gpr[6] = __builtin_bswap32(word(rt, self + 0x0Cu));
    ctx.gpr[7] = 0x10u;
    ctx.gpr[8] = 0x08B0B870u;
    call_here(rt, ctx, 0x08B77C14u);
    const u32 node = ctx.gpr[2];
    ctx.gpr[16] = node;
    ctx.gpr[2] = 0u;
    if (node != 0u) {
        ctx.gpr[4] = __builtin_bswap32(word(rt, node + 4u));
        call_here(rt, ctx, 0x08B35254u);
        put(rt, node + 8u, __builtin_bswap32(second));
        put(rt, node + 4u, __builtin_bswap32(first));
        ctx.gpr[2] = 1u;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
// 0x08B147E0 (a0 = self, a1 = an index, a2 = a result slot): 0x08B14724(self, index, slot) stores its answer in the
// slot; when that answer is positive 0x08B11F8C(self, self + 0x12C, index << 6) runs and, if it answers negative,
// 0x08B11F8C is tail-called with (self, self + 0xAC, *(self + 0x254) + (index << 6)) instead.
void func_08B147E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 slot = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[18] = index;
    ctx.gpr[17] = self;
    ctx.gpr[16] = slot;
    call_here(rt, ctx, 0x08B14724u);
    const s32 found = static_cast<s32>(ctx.gpr[2]);
    ctx.gpr[4] = self;
    put(rt, slot, ctx.gpr[2]);
    const u32 offset = index << 6;
    ctx.gpr[16] = offset;
    ctx.gpr[5] = self + 0x12Cu;
    bool tail = true;
    if (found > 0) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = self + 0x12Cu;
        ctx.gpr[6] = offset;
        call_here(rt, ctx, 0x08B11F8Cu);
        if (static_cast<s32>(ctx.gpr[2]) >= 0) tail = false;
    }
    if (tail) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = self + 0xACu;
        ctx.gpr[6] = word(rt, self + 0x254u) + offset;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    if (tail) jump(ctx, 0x08B11F8Cu);
}
// 0x08B15EBC (a0 = self): allocates 0x138 bytes (0x08B62344), builds them (0x08B15C84) and initialises them with self
// (0x08B0EA48); on success the object's +0x30 is 0x08B15AC8, its byte +0x68 is 1 and +0x34 is 0, otherwise it is
// released through its virtual +4. v0 = the object, or 0 on failure.
void func_08B15EBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    ctx.gpr[4] = 0x138u;
    call_here(rt, ctx, 0x08B62344u);
    u32 object = ctx.gpr[2];
    ctx.gpr[17] = object;
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B15C84u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = self;
    call_here(rt, ctx, 0x08B0EA48u);
    if (ctx.gpr[2] != 0u) {
        put(rt, object + 0x30u, 0x08B15AC8u);
        store8(object + 0x68u, 1u);
        put(rt, object + 0x34u, 0u);
    } else if (object != 0u) {
        ctx.gpr[4] = object;
        const u32 release = word(rt, word(rt, object) + 4u);
        object = 0u;
        ctx.gpr[17] = 0u;
        call_here(rt, ctx, release);
    }
    ctx.gpr[2] = object;
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
}
// 0x08B1815C (a0 = self): under the lock at self + 0x182C (0x08B34888 ... 0x08B34B24): when 0x08B1A844 answers zero
// the counter at +0x1858 is bumped (0x08B34B2C runs when it was not 1) and 0x08B1A844 is asked again; v0 = the low byte
// of that second answer, inverted, or 0 when the first one was busy.
void func_08B1815C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x182Cu; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[18] = 0u; call_here(rt, ctx, 0x08B1A844u); const bool busy = G[2] != 0u; G[2] = 1u; if (!busy) { G[3] = word(rt, G[16] + 0x1858u); G[4] = G[17]; G[3] += 1u; put(rt, G[16] + 0x1858u, G[3]); if (G[3] != G[2]) call_here(rt, ctx, 0x08B34B2Cu); call_here(rt, ctx, 0x08B1A844u); G[2] ^= 1u; G[18] = G[2] & 0xFFu; } G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08B181E0 (a0 = self): clears +0x1874, runs 0x08B24D6C(self) and the virtual at +0x18 of self, then
// 0x08B7B2E4(self + 0x1878); unless that answers 2 (answering 0 runs 0x08B25968(self) first) the virtual at +0x1C is
// called with 1.
void func_08B181E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(4u), G[4]); put(rt, G[4] + 0x1874u, 0u); call_here(rt, ctx, 0x08B24D6Cu); G[4] = word(rt, frame.at(4u)); G[3] = word(rt, G[4]); put(rt, frame.at(0u), G[4]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[2] = word(rt, frame.at(4u)); G[4] = G[2] + 0x1878u; call_here(rt, ctx, 0x08B7B2E4u); G[3] = G[2]; G[4] = word(rt, frame.at(0u)); bool call = true; if (G[2] == 0u) { call_here(rt, ctx, 0x08B25968u); G[2] = word(rt, frame.at(4u)); } else { G[2] = 2u; const bool two = G[3] == G[2]; if (two) call = false; else G[2] = word(rt, frame.at(4u)); } if (call) { G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x1Cu); G[5] = 1u; call_here(rt, ctx, G[2]); } } }
// 0x08B2D45C (a0 = an argument for 0x08C7B160): the state word at 0x08D68CFC picks what is closed: 2 closes both
// 0x08CB5400 and 0x08CB541C (0x08C7B158), 3 first runs 0x08C7B160(a0) and then closes both, 1 closes only 0x08CB541C;
// the state word is cleared and v0 = the last 0x08C7B158 answer (0 when nothing was closed).
void func_08B2D45C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 argument = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = 0x08D70000u;
    const u32 state = word(rt, 0x08D68CFCu);
    bool close_first = false;
    bool close_second = false;
    u32 result = 0;
    if (state == 2u) {
        close_first = true;
        close_second = true;
    } else if (state == 3u) {
        ctx.gpr[4] = argument;
        call_here(rt, ctx, 0x08C7B160u);
        close_first = true;
        close_second = true;
    } else {
        ctx.gpr[4] = 0u;
        close_second = state == 1u;
    }
    if (close_first) {
        ctx.gpr[4] = 0x08CB5400u;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        call_here(rt, ctx, 0x08C7B158u);
    }
    if (close_second) {
        ctx.gpr[4] = 0x08CB541Cu;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        call_here(rt, ctx, 0x08C7B158u);
        result = ctx.gpr[2];
    }
    put(rt, 0x08D68CFCu, 0u);
    ctx.gpr[2] = result;
    ctx.gpr[16] = s0;
}
// 0x08B322CC (a0 = ?): 0x08B321C8 decides; when it answers non-zero the driver is set up (0x08B2EEB8(0x08D690FC)) and
// three system calls (0x08C7AF50, 0x08C7AF48(0x8000, 0x11), 0x08C7AF38(0x08B322C4, 0)) must all answer non-negative;
// the last answer is then stored at 0x08CE0C88 and v0 = 1, otherwise v0 = 0.
void func_08B322CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B321C8u); G[4] = 0x08D690FCu; G[3] = 0u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B2EEB8u); call_here(rt, ctx, 0x08C7AF50u); G[4] = 0x8000u; G[5] = 0x11u; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7AF48u); G[4] = 0x08B322C4u; G[5] = 0u; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7AF38u); G[4] = G[2]; G[3] = 1u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = 0x08CE0000u; put(rt, 0x08CE0C88u, G[4]); } else G[3] = 0u; } } } G[2] = G[3]; } }
// 0x08B38DF0 (a0 = self): destructor: installs 0x08CDA928 at self and 0x08CDA8F8 at +0xC, releases the members at +0x1C
// and +0x14 (0x08C50CCC) and the counted buffer at +0x10 (0x08B60804 ... 0x08B8542C when its count ran out), then
// installs 0x08CD9428 and tail-calls 0x08B64654(self).
void func_08B38DF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    put(rt, self, 0x08CDA928u);
    ctx.gpr[4] = self + 0x1Cu;
    call_here(rt, ctx, 0x08C50CCCu);
    ctx.gpr[4] = self + 0x14u;
    call_here(rt, ctx, 0x08C50CCCu);
    const u32 buffer = word(rt, self + 0x10u);
    put(rt, self + 0x0Cu, 0x08CDA8F8u);
    if (buffer != 0u) {
        const u32 references = word(rt, buffer + 4u) - 1u;
        ctx.gpr[4] = buffer;
        put(rt, buffer + 4u, references);
        if (references == 0u) call_here(rt, ctx, word(rt, word(rt, buffer) + 4u));
    }
    put(rt, self, 0x08CD9428u);
    ctx.gpr[4] = self;
    ctx.gpr[16] = s0;
    jump(ctx, 0x08B64654u);
}
// 0x08B3E280 (a0 = self): initialises the object: +0x10 = 1000, +0x18/+0x20 = 0, +0x1C/+0x24 = 0, the half at +0x28 = -1,
// then clears +0, +4, +8, +0xC, +0x14, +0x15, +0x2C and +0x30 and builds the member at +0x34 (0, 0x20) with
// 0x08B36018 before clearing +0x54, +0x58 and +0x5C.
void func_08B3E280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    put(rt, self + 0x10u, 0x3E8u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x24u, 0u);
    store16(self + 0x28u, 0xFFFFu);
    store16(self, 0u);
    put(rt, self + 4u, 0u);
    store8(self + 8u, 0u);
    put(rt, self + 0x0Cu, 0u);
    store8(self + 0x14u, 0u);
    store8(self + 0x15u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x30u, 0u);
    ctx.gpr[4] = self + 0x34u;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0x20u;
    call_here(rt, ctx, 0x08B36018u);
    put(rt, self + 0x5Cu, 0u);
    put(rt, self + 0x54u, 0u);
    put(rt, self + 0x58u, 0u);
    ctx.gpr[16] = s0;
}
// 0x08B434D0 (a0 = self, a3 = a record, t0 = 0xC): when the record's unsigned half +8 is below 0x20 and its signed half
// +0xA is non-negative, the entry at self + 0x948 + 2*half must be zero; then 0x08B40B48(self, sext(half +8), sext(half
// +0xA)) runs and 0x08B43370 is tail-called with self and the record's two halves. v0 = 0xC, 2*half or that entry.
void func_08B434D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = self;
    ctx.gpr[16] = record;
    bool tail = false;
    ctx.gpr[2] = 0x0Cu;
    if (ctx.gpr[8] == 0x0Cu) {
        const u32 index = load16(record + 8u);
        const u32 doubled = index << 1;
        ctx.gpr[2] = doubled;
        if (index < 0x20u) {
            const u32 offset = sext(load16(record + 0xAu), 16);
            ctx.gpr[6] = offset;
            if (static_cast<s32>(offset) >= 0) {
                const u32 entry = sext(load16(self + doubled + 0x948u), 16);
                ctx.gpr[5] = sext(index & 0xFFFFu, 16);
                ctx.gpr[2] = entry;
                if (entry == 0u) {
                    ctx.gpr[4] = self;
                    call_here(rt, ctx, 0x08B40B48u);
                    ctx.gpr[6] = sext(load16(record + 0xAu), 16);
                    ctx.gpr[5] = sext(load16(record + 8u), 16);
                    ctx.gpr[4] = self;
                    tail = true;
                }
            }
        }
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    if (tail) jump(ctx, 0x08B43370u);
}
// 0x08B4CFD8 (a0 = the destination 2x2, a1 = the left matrix, a2 = the right matrix; each as +0, +4, +8, +0xC):
// dst = left * right, row by row, the inputs re-read for every element (they may alias the destination); f0 = dst +0xC.
void func_08B4CFD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 left = ctx.gpr[5];
    const u32 right = ctx.gpr[6];
    put_float(rt, destination, float_at(rt, left) * float_at(rt, right) + float_at(rt, left + 8u) * float_at(rt, right + 4u));
    put_float(rt, destination + 8u, float_at(rt, left) * float_at(rt, right + 8u) + float_at(rt, left + 8u) * float_at(rt, right + 0xCu));
    put_float(rt, destination + 4u, float_at(rt, left + 4u) * float_at(rt, right) + float_at(rt, left + 0xCu) * float_at(rt, right + 4u));
    ctx.fpr[0] = float_at(rt, left + 4u) * float_at(rt, right + 8u) + float_at(rt, left + 0xCu) * float_at(rt, right + 0xCu);
    put_float(rt, destination + 0xCu, ctx.fpr[0]);
}
// 0x08B553F8 (a0 = self, a1/a2 = two words): reserves 0x18 bytes at the object's +0x60 list, writing a1 at -0x14, a2 at
// -8 and the words at +0x2C0/+0x2C4 at -0x18/-0x10 and -0x4/-0xC, then appends the four commands (0x10000000|size,
// 0x01000000|start, 0x1280011C, 0x04010002) to the list at +0x5C. v0 = 2.
void func_08B553F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument1 = ctx.gpr[5];
    const u32 argument2 = ctx.gpr[6];
    const u32 first = word(rt, self + 0x2C0u);
    const u32 second = word(rt, self + 0x2C4u);
    const u32 list = word(rt, self + 0x60u);
    const u32 new_list = list - 0x18u;
    put(rt, self + 0x60u, new_list);
    put(rt, list - 0x14u, argument1);
    put(rt, list - 8u, argument2);
    put(rt, list - 4u, first);
    put(rt, list - 0xCu, second);
    put(rt, list - 0x18u, second);
    put(rt, list - 0x10u, first);
    const u32 commands = word(rt, self + 0x5Cu);
    put(rt, commands, 0x10000000u | (((new_list >> 24) & 0xFFu) << 16));
    put(rt, commands + 4u, 0x01000000u | (new_list & 0xFFFFFFu));
    put(rt, commands + 8u, 0x1280011Cu);
    put(rt, commands + 0xCu, 0x04010002u);
    put(rt, self + 0x5Cu, commands + 0x10u);
    ctx.gpr[2] = 2u;
}
// 0x08B615E0 (a0 = a result slot, a1 = ?, a2 = ?): 0x08B613D8(a2) creates the object; when it exists 0x08B61534(a0,
// object) must answer 0 and 0x08B78750(a1, object) fills the slot, whose byte +4 is set. v0 = the slot, or 0.
void func_08B615E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = ctx.gpr[16];
    const u32 s1 = ctx.gpr[17];
    const u32 s2 = ctx.gpr[18];
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[18] = argument;
    ctx.gpr[17] = self;
    ctx.gpr[4] = ctx.gpr[6];
    call_here(rt, ctx, 0x08B613D8u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[16] = object;
    u32 result = 0;
    if (object != 0u) {
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B61534u);
        ctx.gpr[4] = argument;
        ctx.gpr[5] = object;
        if (ctx.gpr[2] == 0u) {
            call_here(rt, ctx, 0x08B78750u);
            put(rt, self, ctx.gpr[2]);
            if (ctx.gpr[2] != 0u) {
                store8(self + 4u, 1u);
                result = self;
            }
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
}
void func_08B664A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const u32 bits = std::bit_cast<u32>(ctx.fpr[12]);
    const s32 a0 = static_cast<s32>(((bits >> 23) & 0xFFu) - 0x7Fu);
    ctx.fpr[0] = ctx.fpr[12];
    if (a0 >= 0x17) {
        ctx.gpr[2] = 0x80u;
        ctx.gpr[3] = 0u;
        if (a0 == 0x80) ctx.fpr[0] = ctx.fpr[12] + ctx.fpr[12];
        return;
    }
    if (a0 < 0) {
        const u32 sign = bits & 0x80000000u;
        ctx.gpr[2] = a0 == -1 ? 0x3F800000u : 0xFFFFFFFFu;
        ctx.gpr[3] = a0 == -1 ? (sign | 0x3F800000u) : sign;
        ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[3]);
        return;
    }
    const u32 shift = static_cast<u32>(a0);
    const u32 fraction = 0x007FFFFFu >> shift;
    const u32 sum = bits + (0x00400000u >> shift);
    const u32 rounded = sum & ~fraction;
    ctx.gpr[2] = sum;
    ctx.gpr[3] = rounded;
    if ((bits & fraction) != 0u) ctx.fpr[0] = std::bit_cast<float>(rounded);
}
// Float helper on f12 (x), a0 = exponent - 127. a0 >= 23 gives x (x + x for the exponent 0x80: inf and NaN). a0 < 0 gives
// ±0 with x's sign, or ±1.0 when a0 == -1. For 0 <= a0 < 23 the bits below the binary point are checked: when any is set the
// result is x + half a unit of that place, with those bits cleared; otherwise it is x. v0 / v1 as the asm leaves them.
// 0x08B77954 (a0 = a code; v0 =): code 1 goes through 0x08C7A918, a signed value below 2 (and not 1) is code 0 through 0x08C7A910 or the code
// itself, and 2 goes through 0x08C7A920 (anything above is the code itself). A non-negative answer is then passed to 0x08C7A840 and its result
// returned; a negative one returns -9. The second argument stays the caller's on the code 1 path and is 2 on every other one.
void func_08B77954(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 code = ctx.gpr[4], argument1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 answer, second;
    if (code == 1u) {
        answer = call_set(rt, ctx, 0x08C7A918u, {code, argument1});
        second = argument1;
    } else if (static_cast<s32>(code) < 2) {
        answer = code != 0u ? code : call_set(rt, ctx, 0x08C7A910u, {code, 0x2u});
        second = 0x2u;
    } else if (code == 2u) {
        answer = call_set(rt, ctx, 0x08C7A920u, {code, 0x2u});
        second = 0x2u;
    } else {
        answer = code;
        second = 0x2u;
    }
    ctx.gpr[2] = 0xFFFFFFF7u;
    if (static_cast<s32>(answer) >= 0) ctx.gpr[2] = call_set(rt, ctx, 0x08C7A840u, {answer, second});
}
// Record at a0: sets bit 12 of the flags at +0xC (after 0x08B796C4 and, when bit 8 was set, 0x08B807FC(v0, sext(+0xE), 0, 2)),
// then tail-calls 0x08B80438(v0 of 0x08B796C4, sext(+0xE), a1, a2) with the entry a1 and a2.
void func_08B7B780(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; G[3] = load16(G[4] + 0xCu); G[2] = G[3] & 0x100u; G[16] = G[4]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B796C4u); G[5] = sext(load16(G[16] + 0xEu), 16); G[4] = G[2]; G[6] = 0u; G[7] = 2u; call_here(rt, ctx, 0x08B807FCu); G[3] = load16(G[16] + 0xCu); } G[2] = G[3] & ~(1u << 12); store16(G[16] + 0xCu, G[2]); call_here(rt, ctx, 0x08B796C4u); G[4] = G[2]; G[5] = sext(load16(G[16] + 0xEu), 16); G[6] = G[17]; G[7] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B80438u); }
// When the word at 0x08D72E4C is 1: releases the objects at 0x08D740D8 and the three words at 0x08D740EC through 0x08C7ABB8,
// then clears 0x08D740E4, 0x08D72E4C and 0x08D740E0. v0 = 0 when that ran, else 0x80440002.
void func_08B82FFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0x08D70000u; G[3] = 0x80440000u; G[2] = word(rt, 0x08D72E4Cu); G[5] = 1u; G[4] = 0x80440002u; if (G[2] == G[5]) { G[7] = 0x08D70000u; G[4] = word(rt, 0x08D740D8u); call_here(rt, ctx, 0x08C7ABB8u); G[6] = 0x08D70000u; G[4] = word(rt, 0x08D740ECu); G[16] = 0x08D740ECu; call_here(rt, ctx, 0x08C7ABB8u); G[4] = word(rt, G[16] + 4u); call_here(rt, ctx, 0x08C7ABB8u); G[4] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08C7ABB8u); G[5] = 0x08D70000u; put(rt, 0x08D740E4u, 0u); G[4] = 0x08D70000u; put(rt, 0x08D72E4Cu, 0u); put(rt, 0x08D740E0u, 0u); G[4] = 0u; } G[2] = G[4]; } G[16] = s0; G[17] = s1; }
// The object at a0: its first word becomes 0x08CB7218. The record at +0x14 is released through 0x08B60804(record - 4, -1)
// and, when that count was not positive, 0x08B8542C(body, scratch), unless the body is the shared empty one (0x08D74FD0)
// at record - 0xC. Then 0x08A780B0(a0) and 0x08A5BC54(a0, 0x18, 4) are called.
void func_08B86254(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CB7218u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x14u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
// The object a1: when it is not null, 0x0881A774(object) runs. When its +0x354 word is non-null and not its +0x444 word, the
// 30 eight-byte slots from +0x43C back down are each passed to 0x088A7548. Then the tail-call 0x08B64654(object).
void func_08B8A338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x0881A774u);
        const u32 first = object + 0x354u;
        const u32 table_end = object + 0x444u;
        ctx.gpr[2] = first;
        if (first != 0u && first != table_end) {
            u32 slot = table_end - 8u;
            for (u32 remaining = 0x1Eu; remaining != 0u; --remaining) {
                ctx.gpr[4] = slot;
                call_here(rt, ctx, 0x088A7548u);
                slot -= 8u;
            }
        }
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x08B64654u);
}
// Builds an object of 0x2C bytes from 0x08B62344(0x2C): its first word is 0x08CC4590, then the 0x20 bytes at a0+4 are copied
// in two 0x10-byte blocks, and the two words at a0+0x24 are copied to its end. Returns the object (v0).
void func_08BC3250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = 0x2Cu;
    call_here(rt, ctx, 0x08B62344u);
    const u32 block = ctx.gpr[2];
    put(rt, block, 0x08CC4590u);
    u32 source = self + 4u;
    u32 dest = block + 4u;
    do {
        const u32 w0 = word(rt, source);
        const u32 w1 = word(rt, source + 4u);
        const u32 w2 = word(rt, source + 8u);
        const u32 w3 = word(rt, source + 0xCu);
        put(rt, dest, w0);
        put(rt, dest + 4u, w1);
        put(rt, dest + 8u, w2);
        put(rt, dest + 0xCu, w3);
        source += 0x10u;
        dest += 0x10u;
    } while (source != self + 0x24u);
    const u32 last_hi = word(rt, self + 0x28u);
    const u32 last_lo = word(rt, self + 0x24u);
    put(rt, dest + 4u, last_hi);
    put(rt, dest, last_lo);
    ctx.gpr[2] = block;
    ctx.gpr[3] = last_hi;
}
// Calls 0x08BD5BEC(a0, a1, a2) with the entry registers; then, when the word at *a1 is not null, calls 0x08908EF0(table + 16 * i,
// a0) for each i below a2, the table re-read each time (v0 = the last callee's, else the word at *a1).
void func_08BD5C04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table_ref = ctx.gpr[5];
    const u32 owner = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    call_here(rt, ctx, 0x08BD5BECu);
    const u32 first = word(rt, table_ref);
    ctx.gpr[2] = first;
    if (first != 0u) {
        for (u32 index = 0u; index < count; ++index) {
            const u32 table = word(rt, table_ref);
            ctx.gpr[4] = table + (index << 4);
            ctx.gpr[5] = owner;
            call_here(rt, ctx, 0x08908EF0u);
        }
    }
}
// Calls 0x08BD5B24(a0, a1, a2) with the entry registers; then, when the word at *a1 is not null, calls 0x08908F00(table + 64 * i,
// a0) for each i below a2, the table re-read each time (v0 = the last callee's, else the word at *a1).
void func_08BD5C88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[19] = G[4]; G[17] = G[6]; call_here(rt, ctx, 0x08BD5B24u); G[2] = word(rt, G[18]); if (G[2] != 0u) { G[16] = 0u; if (G[17] != 0u) for (;;) { G[4] = G[16] << 6; G[4] = G[2] + G[4]; G[16] += 1u; G[5] = G[19]; call_here(rt, ctx, 0x08908F00u); if (G[17] == G[16]) break; G[2] = word(rt, G[18]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Insertion step: the pair at a1 (key, value) goes into the table that ends at a0. The eight-byte pairs below a0, from the last
// back, move up one slot while 0x08B35FD8(key, pair) is negative; the key takes the first slot not moved. a2's low byte is
// stored in the frame. v0 = the last comparison's result.
void func_08BDA4F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table_end = ctx.gpr[4];
    const u32 source_pair = ctx.gpr[5];
    const u32 flag = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 key = word(rt, source_pair);
    const u32 value = word(rt, source_pair + 4u);
    store8(frame.at(0u), flag);
    u32 hole = table_end;
    u32 pair = table_end - 8u;
    for (;;) {
        const u32 current = word(rt, pair);
        ctx.gpr[4] = key;
        ctx.gpr[5] = current;
        call_here(rt, ctx, 0x08B35FD8u);
        if (static_cast<s32>(ctx.gpr[2]) >= 0) break;
        const u32 moved_value = word(rt, pair + 4u);
        put(rt, hole, current);
        put(rt, hole + 4u, moved_value);
        hole = pair;
        pair -= 8u;
    }
    put(rt, hole, key);
    put(rt, hole + 4u, value);
}
// Records of 8 bytes from a0 to a1, a2 records per step: while the records from a step's pivot to a1 are at least a2, 0x08BF8ECC(a0,
// pivot, pivot) runs and the pivot moves on a2 records. Then the tail-call 0x08BF8ECC(pivot, a1, pivot), with the pivot a0 last passed.
void func_08BF8FC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; G[2] = G[5] - G[4]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); { GuestFrame frame(ctx, 0x20u); G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[18] = G[5]; G[17] = G[6]; G[16] = G[4]; if (G[2] == 0u) { G[19] = G[6] << 3; do { G[16] += G[19]; G[5] = G[16]; G[6] = G[16]; call_here(rt, ctx, 0x08BF8ECCu); G[2] = G[18] - G[16]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[17]) ? 1u : 0u; G[4] = G[16]; } while (G[2] == 0u); } G[4] = G[16]; G[5] = G[18]; G[6] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08BF8ECCu); }
// Copies the 12-byte records from a0 up to a1 (a2 is the destination array): for each record with a non-null destination,
// 0x08A6972C(dst, src) runs, the word at src+4 goes to dst+4, and 0x08A76ABC(dst+8, src+8) runs. Returns the array's end (v0).
void func_08C2C36C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[17] = G[4]; do { G[4] = G[16]; G[5] = G[18]; G[17] += 0xCu; if (G[16] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[2] = word(rt, G[18] + 4u); G[5] = G[18] + 8u; G[4] = G[16] + 8u; put(rt, G[16] + 4u, G[2]); call_here(rt, ctx, 0x08A76ABCu); } G[18] = G[17]; G[16] += 0xCu; } while (G[17] != G[19]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08C37BB4 (a0 = the object, a1 = ?, a2 = the low word, a3 = the high word): the eight bytes at sp hold the 64-bit pair (a3 << 32 | a2),
// least significant byte first when the object's word +0x1C is zero and most significant first when it is not; the bytes beyond 32 bits come
// from a3 alone, arithmetically shifted (the sign bits fill in), the others from a2 (a logical shift; the ORed `a3 << 1` term shifted up by the
// complement only sets bits the byte store drops). The object's virtual +0x108 is then called with (object, sp, 8).
void func_08C37BB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], low_word = ctx.gpr[6], high_word = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 reversed = word(rt, object + 0x1Cu);
    const u32 bytes = frame.at(0u);
    const u32 doubled = high_word << 1;
    for (u32 index = 0; index < 8u; ++index) {
        const u32 bit = (reversed == 0u ? index : 7u - index) << 3;
        u32 packed = (doubled << (~bit & 31u)) | (low_word >> (bit & 31u));
        if ((bit & 0x20u) != 0u) packed = static_cast<u32>(static_cast<s32>(high_word) >> (bit & 31u));
        store8(bytes + index, packed);
    }
    const u32 handler = word(rt, word(rt, object) + 0x108u);
    call_set(rt, ctx, handler, {object, bytes, 0x8u});
}
// 0x08C37D18 (a0 = the object, a1 = ?, a2 = the low word, a3 = the high word): the eight bytes at sp hold the 64-bit pair (a3 << 32 | a2),
// least significant byte first when the object's word +0x1C is zero and most significant first when it is not; the bytes beyond 32 bits come
// from a3 alone, the others from a2 (a logical shift; the ORed `a3 << 1` term shifted up by the complement only sets bits the byte store drops).
// The object's virtual +0x108 is then called with (object, sp, 8).
void func_08C37D18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], low_word = ctx.gpr[6], high_word = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 reversed = word(rt, object + 0x1Cu);
    const u32 bytes = frame.at(0u);
    const u32 doubled = high_word << 1;
    for (u32 index = 0; index < 8u; ++index) {
        const u32 bit = (reversed == 0u ? index : 7u - index) << 3;
        u32 packed = (doubled << (~bit & 31u)) | (low_word >> (bit & 31u));
        if ((bit & 0x20u) != 0u) packed = high_word >> (bit & 31u);
        store8(bytes + index, packed);
    }
    const u32 handler = word(rt, word(rt, object) + 0x108u);
    call_set(rt, ctx, handler, {object, bytes, 0x8u});
}
// Calls the virtual at +0x108 of a0 with a1 = a two-byte scratch in the frame and a2 = 2. When it answers 2, the scratch bytes are
// packed: byte i goes to bit 8 * i (8 * (1 - i) when the word at +0x24 is non-zero), OR-ed together and sign-extended to 16 bits.
// Otherwise 0. v0 = the result.
void func_08C39B30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x108u), {self, scratch, 2u});
    u32 result = 0u;
    if (answer == 2u) {
        const u32 reversed = word(rt, self + 0x24u);
        u32 packed = 0u;
        for (u32 i = 0u; i < 2u; ++i) {
            const u32 byte = load8(scratch + i);
            const u32 slot = reversed == 0u ? i : 1u - i;
            packed = sext(packed | (byte << (slot * 8u)), 16);
        }
        result = packed;
    }
    ctx.gpr[2] = result;
}
// Calls the virtual at +0x108 of a0 with a1 = a two-byte scratch in the frame and a2 = 2. When it answers 2, the scratch bytes are
// packed: byte i goes to bit 8 * i (8 * (1 - i) when the word at +0x24 is non-zero), OR-ed together and kept to 16 bits (unsigned).
// Otherwise 0. v0 = the result.
void func_08C39D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x108u), {self, scratch, 2u});
    u32 result = 0u;
    if (answer == 2u) {
        const u32 reversed = word(rt, self + 0x24u);
        u32 packed = 0u;
        for (u32 i = 0u; i < 2u; ++i) {
            const u32 byte = load8(scratch + i);
            const u32 slot = reversed == 0u ? i : 1u - i;
            packed = (packed | (byte << (slot * 8u))) & 0xFFFFu;
        }
        result = packed;
    }
    ctx.gpr[2] = result;
}
// The object at a0 (its record at +8 is initialised by 0x08B65660(a0 + 8, a1), its vtable words are set, its fields cleared),
// then 0x08C54A7C(a0 + 8, a1) runs and its result is returned.
void func_08C55C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 entry_a1 = ctx.gpr[5];
    const u32 record = self + 8u;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08B65660u);
    put(rt, self + 8u, 0x08CDB188u);
    store8(record + 0x74u, 0u);
    ctx.gpr[5] = entry_a1;
    ctx.gpr[4] = record;
    put(rt, self, 0x08CDB174u);
    put(rt, self + 4u, 0u);
    put(rt, record + 0x70u, 0u);
    store8(record + 0x75u, 0u);
    put(rt, record + 0x78u, 0u);
    put(rt, record + 0x7Cu, 0u);
    put(rt, record + 0x80u, 0u);
    put(rt, record + 0x84u, 0u);
    call_here(rt, ctx, 0x08C54A7Cu);
}
// The object at a0: its first word becomes 0x08CDC314 and its word at +0xAC 0x08CDC328; 0x08C786B4(a0 + 8) runs. Then the entry at
// 0x08CDC2F8 supplies the word stored at a0 (its +4 word) and the value stored at a0 + the displacement read from that word's
// type record (-0xC). Its +0xAC becomes 0x08CDB088 and 0x08B6543C(a0 + 0xAC, value) runs; tail-calls 0x08B64654(a0).
void func_08C798FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDC314u; G[17] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CDC328u; put(rt, G[17] + 0xACu, G[2]); G[4] = G[4] + 8u; call_here(rt, ctx, 0x08C786B4u); G[2] = 0x08CDC2F8u; G[4] = word(rt, G[2] + 4u); G[5] = word(rt, G[2] + 8u); G[3] = word(rt, G[4] - 0xCu); G[2] = 0x08CDB088u; put(rt, G[17], G[4]); G[3] = G[17] + G[3]; G[4] = G[17] + 0xACu; put(rt, G[3], G[5]); put(rt, G[17] + 4u, 0u); put(rt, G[17] + 0xACu, G[2]); call_here(rt, ctx, 0x08B6543Cu); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_198
} // namespace gt::game

#define HOT198(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_198::name, gt::ReturnKind::kind)
HOT198(0x08A5F2F0u, func_08A5F2F0, Word);
HOT198(0x08A8BF00u, func_08A8BF00, Word);
HOT198(0x08A88B80u, func_08A88B80, Word);
HOT198(0x08A98194u, func_08A98194, Word);
HOT198(0x08A60B2Cu, func_08A60B2C, Word);
HOT198(0x08A74394u, func_08A74394, Word);
HOT198(0x08A84440u, func_08A84440, Word);
HOT198(0x08A86B58u, func_08A86B58, Word);
HOT198(0x08A97108u, func_08A97108, Word);
HOT198(0x08AB1274u, func_08AB1274, Word);
HOT198(0x08AB2A20u, func_08AB2A20, Word);
// HOT198(0x08AA1CF8u, func_08AA1CF8, Word);  // no comparable synthetic case yet
HOT198(0x08AA1DE8u, func_08AA1DE8, Word);
// HOT198(0x08B8A43Cu, func_08B8A43C, Word);  // no comparable synthetic case yet
HOT198(0x08B94540u, func_08B94540, Word);
// HOT198(0x08B9688Cu, func_08B9688C, Word);  // no comparable synthetic case yet
// HOT198(0x08BBE6F0u, func_08BBE6F0, Word);  // no comparable synthetic case yet
HOT198(0x08C309E8u, func_08C309E8, Word);
HOT198(0x08C745A8u, func_08C745A8, Word);
HOT198(0x08C7464Cu, func_08C7464C, Word);
// HOT198(0x08804028u, func_08804028, Word);  // no comparable synthetic case yet
HOT198(0x08833454u, func_08833454, Word);
HOT198(0x0883DC54u, func_0883DC54, Word);
HOT198(0x0883BB54u, func_0883BB54, Word);
// HOT198(0x0885BF5Cu, func_0885BF5C, Word);  // no comparable synthetic case yet
HOT198(0x0885D8CCu, func_0885D8CC, Word);
HOT198(0x0885E360u, func_0885E360, Word);
HOT198(0x08861C2Cu, func_08861C2C, Word);
HOT198(0x0886B920u, func_0886B920, Word);
HOT198(0x0886EBD0u, func_0886EBD0, Word);
HOT198(0x088904A8u, func_088904A8, Word);
HOT198(0x088917B4u, func_088917B4, Word);
// HOT198(0x088A2A64u, func_088A2A64, Word);  // no comparable synthetic case yet
// HOT198(0x088A3544u, func_088A3544, Word);  // no comparable synthetic case yet
HOT198(0x088B55ECu, func_088B55EC, Word);
HOT198(0x088B6758u, func_088B6758, Word);
HOT198(0x088D2B34u, func_088D2B34, Word);
HOT198(0x088D74DCu, func_088D74DC, Word);
// HOT198(0x088DB018u, func_088DB018, DoubleWord);  // no comparable synthetic case yet
// HOT198(0x088E6D90u, func_088E6D90, DoubleWord);  // no comparable synthetic case yet
HOT198(0x088F3400u, func_088F3400, Word);
HOT198(0x088F60DCu, func_088F60DC, Word);
HOT198(0x088F77F4u, func_088F77F4, Word);
HOT198(0x08900E70u, func_08900E70, Word);
HOT198(0x0891A344u, func_0891A344, Word);
HOT198(0x0892AD90u, func_0892AD90, Word);
HOT198(0x08932C5Cu, func_08932C5C, Word);
HOT198(0x0894D63Cu, func_0894D63C, Word);
HOT198(0x0897999Cu, func_0897999C, Word);
HOT198(0x0899C6E0u, func_0899C6E0, Word);
HOT198(0x0899C65Cu, func_0899C65C, Word);
// HOT198(0x089A1214u, func_089A1214, Word);  // no comparable synthetic case yet
HOT198(0x089A32C4u, func_089A32C4, Word);
// HOT198(0x089A3FECu, func_089A3FEC, Word);  // no comparable synthetic case yet
// HOT198(0x089A4070u, func_089A4070, Word);  // no comparable synthetic case yet
HOT198(0x089A94ECu, func_089A94EC, Float);
HOT198(0x089BBBB0u, func_089BBBB0, Word);
HOT198(0x089BF318u, func_089BF318, Word);
HOT198(0x089CE170u, func_089CE170, Word);
// HOT198(0x089D57ECu, func_089D57EC, Word);  // no comparable synthetic case yet
// HOT198(0x089D6070u, func_089D6070, Word);  // no comparable synthetic case yet
HOT198(0x089E0D60u, func_089E0D60, Word);
HOT198(0x089E0DE4u, func_089E0DE4, Word);
HOT198(0x089E6B2Cu, func_089E6B2C, Word);
HOT198(0x089E6D0Cu, func_089E6D0C, Word);
HOT198(0x089E71ECu, func_089E71EC, Word);
HOT198(0x089E73CCu, func_089E73CC, Word);
HOT198(0x089E75ACu, func_089E75AC, Word);
HOT198(0x089E8238u, func_089E8238, Word);
HOT198(0x089E82BCu, func_089E82BC, Word);
// HOT198(0x089F8674u, func_089F8674, Word);  // no comparable synthetic case yet
// HOT198(0x08A05884u, func_08A05884, Word);  // no comparable synthetic case yet
// HOT198(0x08A122E0u, func_08A122E0, Word);  // no comparable synthetic case yet
// HOT198(0x08A12364u, func_08A12364, Word);  // no comparable synthetic case yet
// HOT198(0x089FD8B0u, func_089FD8B0, Word);  // no comparable synthetic case yet
HOT198(0x08A14374u, func_08A14374, Word);
HOT198(0x08A19E50u, func_08A19E50, Word);
HOT198(0x08A33148u, func_08A33148, Word);
// HOT198(0x08A5FDE8u, func_08A5FDE8, Word);  // no comparable synthetic case yet
// HOT198(0x08A6026Cu, func_08A6026C, Word);  // no comparable synthetic case yet
// HOT198(0x08A60370u, func_08A60370, Word);  // no comparable synthetic case yet
HOT198(0x08A736A8u, func_08A736A8, Word);
// HOT198(0x08A73944u, func_08A73944, Word);  // no comparable synthetic case yet
// HOT198(0x08A739C8u, func_08A739C8, Word);  // no comparable synthetic case yet
// HOT198(0x08A73ACCu, func_08A73ACC, Word);  // no comparable synthetic case yet
// HOT198(0x08A73BD0u, func_08A73BD0, Word);  // no comparable synthetic case yet
// HOT198(0x08A9641Cu, func_08A9641C, Word);  // no comparable synthetic case yet
// HOT198(0x08A966B8u, func_08A966B8, Word);  // no comparable synthetic case yet
// HOT198(0x08A9673Cu, func_08A9673C, Word);  // no comparable synthetic case yet
// HOT198(0x08A96840u, func_08A96840, Word);  // no comparable synthetic case yet
// HOT198(0x08A96944u, func_08A96944, Word);  // no comparable synthetic case yet
// HOT198(0x08A97ED0u, func_08A97ED0, Word);  // no comparable synthetic case yet
// HOT198(0x08AB0588u, func_08AB0588, Word);  // no comparable synthetic case yet
// HOT198(0x08AB0824u, func_08AB0824, Word);  // no comparable synthetic case yet
// HOT198(0x08AB08A8u, func_08AB08A8, Word);  // no comparable synthetic case yet
// HOT198(0x08AB09ACu, func_08AB09AC, Word);  // no comparable synthetic case yet
// HOT198(0x08AB0AB0u, func_08AB0AB0, Word);  // no comparable synthetic case yet
// HOT198(0x08AB1D0Cu, func_08AB1D0C, Word);  // no comparable synthetic case yet
// HOT198(0x08AB1FD0u, func_08AB1FD0, Word);  // no comparable synthetic case yet
// HOT198(0x08AB2054u, func_08AB2054, Word);  // no comparable synthetic case yet
// HOT198(0x08AB2158u, func_08AB2158, Word);  // no comparable synthetic case yet
// HOT198(0x08AB225Cu, func_08AB225C, Word);  // no comparable synthetic case yet
// HOT198(0x08A61E58u, func_08A61E58, Word);  // no comparable synthetic case yet
// HOT198(0x08A815B8u, func_08A815B8, Word);  // no comparable synthetic case yet
HOT198(0x08A3AB70u, func_08A3AB70, Word);
HOT198(0x08A40080u, func_08A40080, Word);
// HOT198(0x08A436A0u, func_08A436A0, Word);  // no comparable synthetic case yet
HOT198(0x08A5D950u, func_08A5D950, Float);
HOT198(0x08A614A8u, func_08A614A8, Word);
// HOT198(0x08A78BE8u, func_08A78BE8, Word);  // no comparable synthetic case yet
HOT198(0x08A97DC8u, func_08A97DC8, Word);
HOT198(0x08A97E4Cu, func_08A97E4C, Word);
HOT198(0x08A99050u, func_08A99050, Word);
HOT198(0x08AAEA28u, func_08AAEA28, Word);
HOT198(0x08AB91D8u, func_08AB91D8, Word);
// HOT198(0x08ABB2E4u, func_08ABB2E4, Word);  // no comparable synthetic case yet
HOT198(0x08ABD79Cu, func_08ABD79C, Word);
HOT198(0x08ACDC90u, func_08ACDC90, Word);
HOT198(0x08AD8334u, func_08AD8334, Word);
HOT198(0x08ADC0F8u, func_08ADC0F8, Word);
HOT198(0x08ADCEC4u, func_08ADCEC4, Word);
HOT198(0x08AE3D30u, func_08AE3D30, Word);
// HOT198(0x08AE753Cu, func_08AE753C, Word);  // no comparable synthetic case yet
// HOT198(0x08AE91CCu, func_08AE91CC, Word);  // no comparable synthetic case yet
// HOT198(0x08AEFF5Cu, func_08AEFF5C, Word);  // no comparable synthetic case yet
HOT198(0x08AF3000u, func_08AF3000, Word);
HOT198(0x08AF4930u, func_08AF4930, Float);
HOT198(0x08AF9794u, func_08AF9794, Word);
HOT198(0x08AFA364u, func_08AFA364, Word);
HOT198(0x08B016F4u, func_08B016F4, Word);
// HOT198(0x08B09824u, func_08B09824, Word);  // no comparable synthetic case yet
HOT198(0x08B0B448u, func_08B0B448, Word);
HOT198(0x08B147E0u, func_08B147E0, Word);
HOT198(0x08B15EBCu, func_08B15EBC, Word);
// HOT198(0x08B1815Cu, func_08B1815C, Word);  // no comparable synthetic case yet
// HOT198(0x08B181E0u, func_08B181E0, Word);  // no comparable synthetic case yet
HOT198(0x08B2D45Cu, func_08B2D45C, Word);
// HOT198(0x08B322CCu, func_08B322CC, Word);  // no comparable synthetic case yet
HOT198(0x08B38DF0u, func_08B38DF0, Word);
HOT198(0x08B3E280u, func_08B3E280, Word);
HOT198(0x08B434D0u, func_08B434D0, Word);
HOT198(0x08B4CFD8u, func_08B4CFD8, Word);
HOT198(0x08B553F8u, func_08B553F8, Word);
HOT198(0x08B615E0u, func_08B615E0, Word);
HOT198(0x08B664A0u, func_08B664A0, Float);
HOT198(0x08B77954u, func_08B77954, Word);
// HOT198(0x08B7B780u, func_08B7B780, Word);  // no comparable synthetic case yet
// HOT198(0x08B82FFCu, func_08B82FFC, Word);  // no comparable synthetic case yet
HOT198(0x08B86254u, func_08B86254, Word);
HOT198(0x08B8A338u, func_08B8A338, Word);
HOT198(0x08BC3250u, func_08BC3250, Word);
HOT198(0x08BD5C04u, func_08BD5C04, Word);
HOT198(0x08BD5C88u, func_08BD5C88, Word);
HOT198(0x08BDA4F0u, func_08BDA4F0, Word);
HOT198(0x08BF8FC0u, func_08BF8FC0, Word);
HOT198(0x08C2C36Cu, func_08C2C36C, Word);
HOT198(0x08C37BB4u, func_08C37BB4, Word);
HOT198(0x08C37D18u, func_08C37D18, Word);
HOT198(0x08C39B30u, func_08C39B30, Word);
HOT198(0x08C39D10u, func_08C39D10, Word);
HOT198(0x08C55C74u, func_08C55C74, Word);
// HOT198(0x08C798FCu, func_08C798FC, Word);  // no comparable synthetic case yet
