// Hot batch 190: twenty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_190 {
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
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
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
// Construct copies over [first, last) into `dest` with `construct(dest, source)` (a null destination slot is skipped), `step`
// bytes per element; v0 is the end of the destination.
void construct_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 construct, u32 step) {
    u32 source = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    u32 dest = ctx.gpr[6];
    if (source != last) {
        do {
            const u32 element = source;
            source += step;
            if (dest != 0u) call(rt, ctx, construct, {dest, element});
            dest += step;
        } while (source != last);
    }
    ctx.gpr[2] = dest;
}
// `0x08C7835C(self + offset, a1, flags)`; then the caller tail-calls 0x08C54CFC(object, state, flags) where the state is
// word(object + 0x14) | 4 when that call failed.
void stream_open(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 flag) {
    const u32 self = ctx.gpr[4];
    const u32 flags = ctx.gpr[6] | flag;
    ctx.gpr[6] = flags;
    const bool opened = call(rt, ctx, 0x08C7835Cu, {self + offset, ctx.gpr[5], flags}) != 0u;
    const u32 vtable = word(rt, self);
    ctx.gpr[2] = vtable;
    const u32 object = self + word(rt, vtable - 0xCu);
    tail_call(ctx, 0x08C54CFCu, {object, opened ? 0u : (word(rt, object + 0x14u) | 4u)});
}
// Ask each entry of the list at 0x08D74F44 (`word(word(entry + 4))`) until one answers non-zero; v0 is that answer.
void first_accepting(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[4];
    u32 node = word(rt, 0x08D74F44u);
    if (node == 0u) {
        ctx.gpr[2] = 0x08D68B74u;
        return;
    }
    for (;;) {
        const u32 entry = word(rt, node + 4u);
        if (call_indirect(rt, ctx, word(rt, entry), {argument}) != 0u) break;
        node = word(rt, node);
        if (node == 0u) break;
    }
}
// Store `a1` at 0x08D69204 and tell every listener on 0x08D77400 that has a handler (+8); v0 is 0.
void notify_listeners(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = ctx.gpr[5];
    u32 node = word(rt, 0x08D77400u);
    put(rt, 0x08D69204u, value);
    for (; node != 0u; node = word(rt, node)) {
        const u32 listener = word(rt, node + 4u);
        const u32 handler = word(rt, listener + 8u);
        if (handler != 0u) call_indirect(rt, ctx, handler, {value, word(rt, listener + 0xCu)});
    }
    ctx.gpr[2] = 0u;
}
// An 8-byte holder (vtable = `shared`) is allocated and `build(self, holder, 0)` run; the flag at +8 is set after. Returns self.
void build_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 shared, u32 build) {
    const u32 self = ctx.gpr[4];
    const u32 holder = call(rt, ctx, 0x08B62344u, {8u});
    ctx.gpr[3] = shared + 0xCu;
    put(rt, holder, shared + 0xCu);
    put(rt, holder + 4u, 0u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    rt.memory().store8(self + 8u, 0u);
    call(rt, ctx, build, {self, holder, 0u});
    rt.memory().store8(self + 8u, 1u);
    ctx.gpr[2] = self;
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

void func_08805B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x08B2E434u); G[4] = word(rt, G[16]); G[5] = G[17]; call_here(rt, ctx, 0x08B36264u); call_here(rt, ctx, 0x08805C70u); call_here(rt, ctx, 0x08B19FA4u); G[4] = G[2]; G[5] = frame.at(0u); G[6] = 0u; put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08B19F10u); } G[16] = s0; G[17] = s1; }
void func_08805C0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B1F12Cu); call_here(rt, ctx, 0x08AD0878u); call_here(rt, ctx, 0x08B0EC2Cu); call_here(rt, ctx, 0x08AD0830u); call_here(rt, ctx, 0x08B340D0u); call_here(rt, ctx, 0x08B336F0u); call_here(rt, ctx, 0x08B2DD88u); call_here(rt, ctx, 0x08B33294u); call_here(rt, ctx, 0x08AD0828u); call_here(rt, ctx, 0x08AD08D0u); } jump(ctx, 0x08AD096Cu); }
void func_0881B950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[6] = 1u; G[19] = G[7]; G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x0881B820u); put(rt, G[18], G[2]); G[4] = G[16]; G[5] = G[17]; G[6] = 1u; call_here(rt, ctx, 0x0881B820u); put(rt, G[19], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088298E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C9A2F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; G[5] = 0u; call_here(rt, ctx, 0x0885E18Cu); } } G[16] = s0; }
void func_0882C1D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBBBC0u; G[17] = G[4] + 0x18u; G[16] = G[4]; put(rt, G[4], G[2]); put(rt, G[4] + 0x14u, 0u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x18u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x18u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A2A4B0u); }
void func_08835550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A0FDD8u); G[2] = 0x08CBDDE8u; put(rt, G[16], G[2]); G[2] = 0x08CBDFB4u; G[5] = high_half(0x08CF6ED8u); G[4] = G[16] + 0x7Cu; put(rt, G[16] + 0x38u, G[2]); G[5] = 0x08CF6ED8u; put(rt, G[16] + 0x78u, 0u); call_here(rt, ctx, 0x08829680u); G[1] = 0x40800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[16] + 0x84u, ctx.fpr[0]); store8(G[16] + 0x80u, 0u); store8(G[16] + 0x81u, 0u); } G[16] = s0; }
void func_088374A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[4] - 1u; { GuestFrame frame(ctx, 0x10u); G[6] = G[4] - 8u; G[3] = G[2] < 7u ? 1u : 0u; G[5] = G[6] < 8u ? 1u : 0u; if (G[3] != 0u) { G[4] = G[2]; call_here(rt, ctx, 0x08B18A08u); } else if (G[5] != 0u) { G[4] = G[6]; call_here(rt, ctx, 0x08B18A18u); } else call_here(rt, ctx, 0x08B18A28u); if (G[2] == 0u) { G[2] = high_half(0x08CDC60Cu); G[2] = word(rt, 0x08CDC60Cu); } } }
void func_0884C590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[18] = G[6]; G[17] = G[8]; G[16] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBD348u; put(rt, G[16], G[2]); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x1Cu, G[19]); store16(G[16] + 0x20u, G[17]); store16(G[16] + 0x22u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0884D550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x0884D3D8u); G[4] = 0x08C9D158u; G[16] = word(rt, G[16]); G[17] = G[2]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x088972BCu); }
// 0x0885BCC0 (a0 = a holder; v0 = 1 when an entry was taken, else 0): the holder's base (a0's word +0) has a count at +0x30 and a cursor at
// +0x34; while the count is not zero and the cursor is below it (signed), the cursor is incremented and the entry at base + 8 * cursor passes its
// words +0x38 and +0x3C to 0x0885EBC4(holder's word +4, count, those two), answering 1.
void func_0885BCC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 base = word(rt, holder);
    const u32 count = word(rt, base + 0x30u), current = word(rt, base + 0x34u);
    u32 answer = 0u;
    if (count != 0u && static_cast<s32>(current) < static_cast<s32>(count)) {
        put(rt, base + 0x34u, current + 0x1u);
        const u32 reloaded = word(rt, holder);
        const u32 entry = (word(rt, reloaded + 0x34u) << 3) + reloaded;
        call_set(rt, ctx, 0x0885EBC4u, {word(rt, holder + 0x4u), count, word(rt, entry + 0x38u), word(rt, entry + 0x3Cu)});
        answer = 1u;
    }
    ctx.gpr[2] = answer;
}
void func_0885D868(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[3] = G[5] << 4; G[2] = G[5] << 6; G[2] -= G[3]; G[2] += G[4]; G[17] = G[5]; G[5] = G[6]; G[16] = G[4]; G[4] = G[2] + 0x58u; call_here(rt, ctx, 0x08897470u); G[4] = (G[17] << 2) + G[16]; G[17] += G[16]; G[2] = 1u; G[3] = 0xFFFFFFFFu; store8(G[17] + 0x40u, G[2]); put(rt, G[4] + 0x44u, G[3]); } G[16] = s0; G[17] = s1; }
void func_0885DA18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[4]; G[5] = G[4]; G[6] = 0u; G[8] = 2u; do { G[2] = load8(G[3] + 0x40u); G[6] += 1u; G[7] = 0xFFFFFFFFu; if (G[2] != 0u) { G[2] = word(rt, G[5] + 0x44u); if (G[2] != G[7]) { put(rt, G[5] + 0x44u, G[7]); store8(G[3] + 0x40u, 0u); } } G[3] += 1u; G[5] += 4u; } while (G[6] != G[8]); G[2] = 0u; G[5] = 0xFFFFFFFFu; G[3] = 2u; do { G[2] += 1u; put(rt, G[4] + 0x118u, G[5]); G[4] += 4u; } while (G[2] != G[3]); }
void func_08860AD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[6] != 0u) { G[3] = sext(load8(G[6] + 3u), 8u); G[2] = 0xFFFFFFFFu; G[6] = G[3]; if (G[3] != G[2]) call_here(rt, ctx, 0x08860AD0u); } G[2] = word(rt, G[17]); G[5] = G[18]; G[6] = G[16]; G[4] = word(rt, G[2] + 0x5ACu); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x088D7560u); }
void func_08884B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08AF2924u); G[4] = G[16]; if (G[2] != 0u) G[4] = 0u; else { call_here(rt, ctx, 0x08AF2954u); G[3] = G[2]; G[2] = 2u; G[4] = 2u; if (G[3] != G[2]) { G[2] = 3u; G[4] = 3u; if (G[3] != G[2]) { G[2] = 1u; G[4] = 1u; if (G[3] != G[2]) G[4] = 0u; } } } G[2] = G[4]; } G[16] = s0; }
void func_08885EB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC16E8u; G[17] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0888598Cu); G[16] = word(rt, G[17] + 0xCu); G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08885CECu); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[2] = 0x08CBF428u; put(rt, G[17] + 0xCu, 0u); put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; }
void func_08890004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x0888FF7Cu); G[4] = G[16]; G[5] = G[17]; G[3] = 0u; if (G[2] != 0u) { call_here(rt, ctx, 0x0888FE78u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[3] = G[2] != 0u ? 1u : 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08890288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[5] = G[6]; G[16] = G[4]; G[4] = G[17]; G[18] = G[6]; call_here(rt, ctx, 0x0888FC28u); G[4] = G[16]; G[3] = 0u; if (G[2] != 0u) { put(rt, G[16], G[17]); put(rt, G[16] + 4u, G[18]); call_here(rt, ctx, 0x08890068u); G[3] = 1u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088963F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; std::uint32_t target = 0x08894E10u; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xB4u; G[16] = G[4]; G[4] = G[17]; G[2] = word(rt, G[16] + 0xECu); store8(G[16] + 0xF0u, 0u); if (G[2] != 0u) G[4] = G[16] + 0xB4u; else { call_here(rt, ctx, 0x08894EC4u); G[5] = word(rt, G[16] + 0xF4u); G[4] = G[17]; target = 0x08894E8Cu; } } G[16] = s0; G[17] = s1; jump(ctx, target); }
void func_088996D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[1] = float_at(rt, G[6] + 8u); ctx.fpr[3] = float_at(rt, G[6] + 4u); ctx.fpr[2] = float_at(rt, G[5] + 4u); ctx.fpr[0] = float_at(rt, G[5] + 8u); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[1]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[3]); ctx.fpr[2] = ctx.fpr[2] - ctx.fpr[0]; put_float(rt, G[4], ctx.fpr[2]); ctx.fpr[3] = float_at(rt, G[6]); ctx.fpr[2] = float_at(rt, G[6] + 8u); ctx.fpr[1] = float_at(rt, G[5] + 8u); ctx.fpr[0] = float_at(rt, G[5]); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[3]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[2]); ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[0]; put_float(rt, G[4] + 4u, ctx.fpr[1]); ctx.fpr[2] = float_at(rt, G[5] + 4u); ctx.fpr[3] = float_at(rt, G[6]); ctx.fpr[0] = float_at(rt, G[5]); ctx.fpr[1] = float_at(rt, G[6] + 4u); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[3]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[2]; put_float(rt, G[4] + 8u, ctx.fpr[0]); }
void func_088AB1F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; put(rt, G[4], 0u); G[4] += 0x20u; put(rt, G[16] + 0x4u, 0u); put(rt, G[16] + 0x8u, 0u); put(rt, G[16] + 0xCu, 0u); put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x14u, 0u); put(rt, G[16] + 0x18u, 0u); put(rt, G[16] + 0x1Cu, 0u); call_here(rt, ctx, 0x08B28DCCu); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x48u, G[2]); store8(G[16] + 0x2DCu, 0u); put(rt, G[16] + 0x4Cu, 0u); put(rt, G[16] + 0x50u, 0u); put(rt, G[16] + 0x54u, 0u); put(rt, G[16] + 0x58u, 0u); } G[16] = s0; }
void func_088B0754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x20u; G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[16] += 0xCu; G[5] = word(rt, G[17] + 8u); G[4] = G[17]; call_here(rt, ctx, 0x08B9355Cu); put(rt, G[17] + 0x10u, G[16]); G[4] = G[18]; put(rt, G[17] + 0x14u, 0u); put(rt, G[17] + 0xCu, G[16]); put(rt, G[17] + 8u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
void func_088B1A24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = frame.at(0u); put(rt, frame.at(0u), G[5]); G[5] = G[16] + 0x329u; call_here(rt, ctx, 0x08BB0EA4u); G[4] = frame.at(0u); G[5] = frame.at(8u); call_here(rt, ctx, 0x08BB0ED0u); G[2] = word(rt, frame.at(8u)); G[3] = word(rt, frame.at(0xCu)); G[5] = frame.at(0u); G[4] = G[16] + 0x310u; put(rt, G[16] + 0x308u, G[2]); put(rt, G[16] + 0x30Cu, G[3]); call_here(rt, ctx, 0x088B4178u); G[4] = frame.at(0u); G[5] = G[16] + 0x32Au; call_here(rt, ctx, 0x08BB0EFCu); } G[16] = s0; }
void func_088B6600(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = load8(G[5]); G[7] = G[5]; G[3] = G[4] + 0xA4u; G[5] = G[6] << 6; G[2] = G[6] << 3; G[2] += G[5]; G[5] = G[3] + G[2]; G[2] = 0xFFu; G[3] = G[4] + 0x88u; G[4] += 0x90u; if (G[6] != G[2]) { G[3] = word(rt, G[5] + 0x40u); G[2] = load8(G[7] + 1u); G[3] -= 1u; G[3] = G[2] < G[3] ? 1u : 0u; G[2] += 1u; if (G[3] == 0u) G[2] = 0u; G[2] <<= 3; G[4] = G[5] + G[2]; } else { G[2] = load16(G[7]) ^ 0x1FFu; if (G[2] != 0u) G[4] = G[3]; } G[2] = G[4]; }
void func_088CF9C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0xC0u); G[3] = word(rt, G[4] + 0x64u); G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[16] = G[4]; if (G[2] == 0u) { call_here(rt, ctx, 0x088CF978u); G[5] = word(rt, G[16] + 0xB4u); G[4] = G[16]; G[6] = G[2]; call_here(rt, ctx, 0x088CF2CCu); ctx.fpr[0] = float_at(rt, G[16] + 0xD0u); ctx.fpr[1] = float_at(rt, G[16] + 0xD4u); put(rt, G[16] + 0xB4u, G[2]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; put_float(rt, G[16] + 0xD0u, ctx.fpr[0]); } put(rt, G[16] + 0xD4u, 0u); put(rt, G[16] + 0xB8u, 0u); } G[16] = s0; }
void func_088DB2E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = 0u; for (;;) { G[4] = G[17]; call_here(rt, ctx, 0x088D9F80u); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[5] = G[16]; G[4] = G[17]; if (G[2] == 0u) { G[16] = 0xFFFFFFFFu; G[2] = G[16]; break; } call_here(rt, ctx, 0x088DB2C8u); if (G[2] != 0u) { G[2] = G[16]; break; } G[16] += 1u; } } G[16] = s0; G[17] = s1; }
void func_088ED6F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; std::uint32_t target = 0x088ECB14u; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4] + 0x114u); if (G[5] == 0u) { put(rt, G[2] + 0x38u, 0u); G[5] = word(rt, G[4] + 0x114u); } else { put(rt, G[2] + 0x38u, G[5]); G[4] = word(rt, G[4] + 0x114u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[5] = word(rt, G[16] + 0x114u); G[4] = G[16]; target = 0x088ECB0Cu; } } G[16] = s0; jump(ctx, target); }
void func_088FBE28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[17] = G[4]; G[16] = G[17] + 0x10u; G[4] = word(rt, G[5] + 0x10u); call_here(rt, ctx, 0x08B1BE58u); G[2] <<= 3; G[2] = G[16] + G[2]; put(rt, G[16] + 0x1Cu, G[2]); G[4] = G[17]; G[5] = G[18]; G[6] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x088FBDC0u); }
void func_088FD9F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = __builtin_bswap32(word(rt, G[4] + 4u)); G[8] = word(rt, G[4]); G[7] = 0u; G[2] += G[5]; G[2] = __builtin_bswap32(G[2]); put(rt, G[4] + 4u, G[2]); for (;;) { G[2] = __builtin_bswap32(G[8]); G[2] = G[7] < G[2] ? 1u : 0u; G[3] = G[7] << 2; G[7] += 1u; if (G[2] == 0u) break; G[2] = __builtin_bswap32(word(rt, G[4] + 4u)); G[6] = G[3] + G[2]; G[3] = __builtin_bswap32(word(rt, G[6])); G[2] = G[5] + G[3]; G[2] = __builtin_bswap32(G[2]); if (G[3] != 0u) { put(rt, G[6], G[2]); G[8] = word(rt, G[4]); } } }
void func_08900058(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 4u); G[6] = word(rt, G[4] + 0x14u); G[3] = word(rt, G[4] + 0x10u); G[7] = G[4] - G[2]; G[5] = G[4]; G[6] = G[7] + G[6]; put(rt, G[5] + 4u, G[4]); G[8] = 0u; put(rt, G[4] + 0x14u, G[6]); if (static_cast<std::int32_t>(G[3]) > 0) { for (;;) { G[3] = (G[8] << 5) + G[6]; G[4] = word(rt, G[3] + 0xCu); G[2] = word(rt, G[3] + 4u); G[8] += 1u; G[4] += G[7]; G[2] += G[7]; put(rt, G[3] + 4u, G[2]); put(rt, G[3] + 0xCu, G[4]); G[2] = word(rt, G[5] + 0x10u); G[2] = static_cast<std::int32_t>(G[8]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[6] = word(rt, G[5] + 0x14u); } } }
void func_0890103C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[3] = float_at(rt, G[4] + 0x14u); if (ctx.fpr[3] < ctx.fpr[12]) { ctx.fpr[0] = ctx.fpr[12] / ctx.fpr[3]; ctx.fpr[2] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[0]))); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[2]))); ctx.fpr[1] = psp_mul(ctx.fpr[3], ctx.fpr[1]); ctx.fpr[12] = ctx.fpr[12] - ctx.fpr[1]; } else { ctx.fpr[0] = 0.0f; if (ctx.fpr[12] < ctx.fpr[0]) { ctx.fpr[1] = ctx.fpr[12] / ctx.fpr[3]; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[0]; ctx.fpr[2] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[1]))); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[2]))); ctx.fpr[0] = psp_mul(ctx.fpr[3], ctx.fpr[0]); ctx.fpr[12] = ctx.fpr[12] - ctx.fpr[0]; } } ctx.fpr[0] = ctx.fpr[12]; }
void func_089063A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[4] + 0x30u); G[2] = G[6] << 6; G[6] <<= 4; G[2] -= G[6]; G[3] = 2u; G[7] += G[2]; if (G[5] == G[3]) { G[2] = load16(G[7] + 0x2Eu) & 4u; G[2] = G[2] == 0u ? 1u : 0u; return; } G[2] = 1u; if (G[5] == G[2]) { G[2] = load16(G[7] + 0x2Eu) & 8u; G[2] = G[2] == 0u ? 1u : 0u; } }
void func_0890B0F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[6] & 0xFFu; G[17] = word(rt, G[4]); G[4] = G[5]; call_here(rt, ctx, 0x0890B06Cu); G[3] = 1u << (G[2] & 31u); G[4] = G[3]; G[3] = ~G[3]; if (G[16] != 0u) { G[2] = word(rt, G[17]) | G[4]; put(rt, G[17], G[2]); } else { G[2] = word(rt, G[17]) & G[3]; put(rt, G[17], G[2]); } } G[16] = s0; G[17] = s1; }
void func_08931CA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[7]; G[16] = G[6]; call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x089368DCu); G[3] = 0u; if (G[2] != 0u) { put(rt, G[18] + 0x10u, G[16]); G[3] = 1u; put(rt, G[18] + 0x14u, G[17]); } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0893C80C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x20u); G[16] = G[6] << 2; put(rt, frame.at(0x14u), bits_of(f21)); ctx.fpr[21] = ctx.fpr[12]; put(rt, frame.at(0x10u), bits_of(f20)); G[17] = word(rt, G[4] + 8u); G[17] = G[16] + G[17]; ctx.fpr[20] = float_at(rt, G[17] + 0x10u); call_here(rt, ctx, 0x08955300u); G[16] += G[2]; ctx.fpr[1] = float_at(rt, G[16]); ctx.fpr[0] = float_at(rt, G[17] + 0x34u); ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[1]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[21]); ctx.fpr[0] = ctx.fpr[20] + ctx.fpr[0]; } G[16] = s0; G[17] = s1; ctx.fpr[21] = f21; ctx.fpr[20] = f20; }
void func_089405AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; call_here(rt, ctx, 0x0894052Cu); G[6] = G[16]; G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08940328u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08940290u); G[4] = G[17]; G[5] = G[18]; G[6] = 1u; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08940218u); }
void func_0895DCB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x14u); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[3] = word(rt, G[4] + 0xCu); ctx.fpr[1] = float_at(rt, G[2] + 8u); G[5] = (G[5] << 1) + G[3]; G[3] = load16(G[5] + 0x2B4u); if (!(ctx.fpr[1] == ctx.fpr[0])) { ctx.fpr[2] = std::bit_cast<float>(G[3]); G[2] = G[3] >> 1; G[4] = (G[3] & 1u) | G[2]; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[3])); if (static_cast<std::int32_t>(G[3]) < 0) { ctx.fpr[2] = std::bit_cast<float>(G[4]); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[4])); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[0]; } ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[0]))); G[3] = bits_of(ctx.fpr[0]); } G[2] = G[3]; }
void func_0895DD1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x14u); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[3] = word(rt, G[4] + 0xCu); ctx.fpr[1] = float_at(rt, G[2] + 8u); G[5] = (G[5] << 1) + G[3]; G[3] = load16(G[5] + 0x2A6u); if (!(ctx.fpr[1] == ctx.fpr[0])) { ctx.fpr[2] = std::bit_cast<float>(G[3]); G[2] = G[3] >> 1; G[4] = (G[3] & 1u) | G[2]; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[3])); if (static_cast<std::int32_t>(G[3]) < 0) { ctx.fpr[2] = std::bit_cast<float>(G[4]); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[4])); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[0]; } ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[0]))); G[3] = bits_of(ctx.fpr[0]); } G[2] = G[3]; }
void func_08961310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[17] = G[4]; if (G[2] != G[4]) { G[16] = G[2]; do { G[4] = word(rt, G[2] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x10u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16]); G[2] = G[16]; } while (G[16] != G[17]); } G[4] = G[17]; call_here(rt, ctx, 0x08BBC0A0u); put(rt, G[17] + 4u, G[17]); put(rt, G[17], G[17]); } G[16] = s0; G[17] = s1; }
void func_08974E9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CCCF88u; G[16] = G[4]; G[6] = frame.at(0u); G[4] = word(rt, G[4] + 0xA8u); G[5] = word(rt, G[16] + 0xACu); put(rt, G[16], G[2]); G[2] = 0x08CCD174u; put(rt, G[16] + 0x38u, G[2]); call_here(rt, ctx, 0x08BE5BC0u); G[2] = word(rt, G[16] + 0xA8u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = G[16]; call_here(rt, ctx, 0x089D8D30u); } G[16] = s0; }
void func_0898E2F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[17] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA3CB8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x0898E268u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_0898E41C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[4] = 0x08CA3CB8u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = G[16] + 0x12Cu; G[4] = G[17]; if (G[17] != G[2]) { G[5] = word(rt, G[16] + 0x12Cu); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_0899315C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = 0x08CCC098u; G[5] = 0x08CCC2F0u; G[16] = G[4]; G[2] = word(rt, G[4] + 0x130u); put(rt, G[16], G[3]); G[4] = G[2]; put(rt, G[16] + 0x38u, G[5]); if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[2] = word(rt, G[16] + 0x12Cu); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A0DD40u); }
void func_089A4284(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[5] = G[6]; G[16] = G[4]; G[4] += 0x16Cu; G[16] += 0x170u; call_here(rt, ctx, 0x08BF63A8u); G[5] = G[2] + 0x14u; G[3] = 0u; if (G[16] != G[2]) { G[4] = G[17]; G[3] = 1u; if (G[17] != G[5]) { G[5] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A5BAD8u); G[3] = 1u; } } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_089B49AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4] + 0x22Cu; G[2] = word(rt, G[5]); G[4] = frame.at(0u); if (G[2] == 0u) { G[5] = 0x08CF6ED8u; call_here(rt, ctx, 0x08A39198u); } else call_here(rt, ctx, 0x08A391F0u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_089BEA14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x2B0u; G[17] = G[4]; G[4] = G[18]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[5] = G[16]; G[2] = word(rt, G[17] + 0x264u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x7Cu); call_here(rt, ctx, G[3]); } G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
void func_089BF39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x2B0u; G[17] = G[4]; G[4] = G[18]; G[16] = G[5] & 0xFFu; call_here(rt, ctx, 0x08B344E0u); G[5] = G[16]; G[2] = word(rt, G[17] + 0x264u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x60u); call_here(rt, ctx, G[3]); } G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
void func_089BF5D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 0x2B0u; G[16] = G[4]; G[4] = G[17]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B344E0u); ctx.fpr[12] = ctx.fpr[20]; G[2] = word(rt, G[16] + 0x264u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x70u); call_here(rt, ctx, G[3]); } G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x08B3457Cu); }
void func_089E8340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x089E4DE0u); G[16] = G[2]; G[4] = G[17]; bool fallback = static_cast<std::int32_t>(G[2]) < 0; if (!fallback) { call_here(rt, ctx, 0x089E6B00u); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[17]; G[5] = G[16]; fallback = G[2] == 0u; if (!fallback) { call_here(rt, ctx, 0x089E5A1Cu); ctx.fpr[0] = float_at(rt, G[2] + 0x1Cu); } } if (fallback) ctx.fpr[0] = float_at(rt, G[17] + 0x164u); } G[16] = s0; G[17] = s1; }
void func_089E83A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x089E4DE0u); G[16] = G[2]; G[4] = G[17]; bool fallback = static_cast<std::int32_t>(G[2]) < 0; if (!fallback) { call_here(rt, ctx, 0x089E6B00u); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[17]; G[5] = G[16]; fallback = G[2] == 0u; if (!fallback) { call_here(rt, ctx, 0x089E5A1Cu); ctx.fpr[0] = float_at(rt, G[2] + 0x18u); } } if (fallback) ctx.fpr[0] = float_at(rt, G[17] + 0x160u); } G[16] = s0; G[17] = s1; }
void func_089EC7BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[16] = G[4]; G[17] = word(rt, G[4] + 0x10u); G[4] = 0x08CA7CD0u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08A71AB8u); G[2] = word(rt, G[16] + 0x28u) + 1u; put(rt, G[16] + 0x28u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089F9D1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = high_half(0x08CF5B20u); G[17] = 0x08CF5B20u; G[4] = word(rt, 0x08CF5B20u); G[5] = word(rt, G[17] + 4u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08C0DC90u); G[2] = word(rt, 0x08CF5B20u); G[5] = word(rt, G[17] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2u); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
void func_08A00BF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; call_here(rt, ctx, 0x08A00B0Cu); if (G[2] != 0u) { G[16] = 0u; if (G[17] != 0u) { for (;;) { G[4] = G[2]; call_here(rt, ctx, 0x08968A98u); G[16] += 1u; if (G[2] == 0u || G[17] == G[16]) break; } } } } G[16] = s0; G[17] = s1; }
void func_08A1256C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x20u); G[17] = G[4]; call_here(rt, ctx, G[2]); G[16] = G[2]; G[2] = 0u; if (G[16] != 0u) { put(rt, G[17] + 0x20u, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08AF75A0u); G[2] = load8(G[17] + 0x24u); G[4] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B35254u); store8(G[17] + 0x24u, 0u); } } } G[16] = s0; G[17] = s1; }
void func_08A23F00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD06F8u; G[17] = G[4] + 0x14u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A23A2Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x14u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A780B0u); }
void func_08A35978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A354ECu); G[4] = 0x08CACF04u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = G[16] + 0x14u; G[4] = G[17]; if (G[17] != G[2]) { G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
void func_08A3713C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[7]; G[16] = G[4]; G[4] = G[5] + 0x14u; G[5] = word(rt, G[6]); G[6] = word(rt, G[7]); call_here(rt, ctx, 0x08B488BCu); G[5] = G[2]; G[4] = G[16]; G[6] = frame.at(1u); if (G[2] == 0u) { G[5] = word(rt, G[17]); G[4] = G[16]; G[6] = frame.at(0u); } call_here(rt, ctx, 0x08B85EB8u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08A37DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] &= 0xFFu; G[17] = high_half(0x08CF6750u); if (G[4] != 0u) put(rt, 0x08CF6750u, 0u); else { G[2] = word(rt, 0x08CF6750u); G[5] = 4u; G[4] = 0x9DCu; if (G[2] != 0u) goto done; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08A37D94u); put(rt, 0x08CF6750u, G[16]); } G[2] = word(rt, 0x08CF6750u); done:; } G[16] = s0; G[17] = s1; }
void func_08A413B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0x14u; G[4] = G[16]; G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); G[6] = G[5]; if (G[3] == G[2]) { G[5] = G[3]; tail = true; } else { G[4] = G[3]; if (G[3] != 0u) call_here(rt, ctx, 0x08A40C24u); G[3] = word(rt, G[16] + 4u); G[3] += 4u; put(rt, G[16] + 4u, G[3]); } } G[16] = s0; if (tail) jump(ctx, 0x08C1ABE0u); }
void func_08A4A2EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); G[4] = 0x08CAED38u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = 0x08D69524u; G[5] = G[2]; tail = true; } } G[16] = s0; if (tail) jump(ctx, 0x08B49858u); }
void func_08A4D37C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08CF68E8u); G[2] = word(rt, 0x08CF68E8u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A4DD4Cu); G[16] = word(rt, 0x08CF68E8u); put(rt, 0x08CF68E8u, 0u); G[4] = G[16]; call_here(rt, ctx, 0x08A4D308u); G[4] = G[16]; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B64654u); }
void func_08A566A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = word(rt, G[4] + 0x14u); G[4] = 0x08CAF798u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = G[17]; G[2] = word(rt, G[3] + 0x13Cu); G[6] = G[18]; call_here(rt, ctx, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A5EBCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[8] = G[4]; G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x1Cu); G[4] = frame.at(0u); G[6] = G[2] - 1u; G[5] = G[6] < G[2] ? 1u : 0u; G[7] = G[3] - 1u; G[7] = G[5] + G[7]; put(rt, G[8] + 0x18u, G[6]); put(rt, G[8] + 0x1Cu, G[7]); call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
void func_08A83D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[8] = G[4]; G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x1Cu); G[4] = frame.at(0u); G[6] = G[2] - 1u; G[5] = G[6] < G[2] ? 1u : 0u; G[7] = G[3] - 1u; G[7] = G[5] + G[7]; put(rt, G[8] + 0x18u, G[6]); put(rt, G[8] + 0x1Cu, G[7]); call_here(rt, ctx, 0x08A83160u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; }
// 0x08A5EC90: decrements the 64-bit count at a0+0x18 (the borrow carries into the high word), calls 0x08A5DEE8 with a result
// slot on the stack and the old count, then 0x08A5BAD8 on the slot's word when a1 is not that slot, then 0x08A5B9EC on the slot.
void func_08A5EC90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 object = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 slot = frame.at(0u);
    const u32 old_low = word(rt, object + 0x18u);
    const u32 old_high = word(rt, object + 0x1Cu);
    const u32 new_low = old_low - 1u;
    const u32 borrow = new_low < old_low ? 1u : 0u;
    const u32 new_high = old_high - 1u + borrow;
    put(rt, object + 0x18u, new_low);
    put(rt, object + 0x1Cu, new_high);
    ctx.gpr[16] = owner;
    ctx.gpr[4] = slot;
    ctx.gpr[5] = borrow;
    ctx.gpr[6] = old_low;
    ctx.gpr[7] = old_high;
    call_here(rt, ctx, 0x08A5DEE8u);
    ctx.gpr[4] = owner;
    if (owner != slot) {
        ctx.gpr[5] = word(rt, slot);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}

// 0x08A61444: allocates 12 bytes (0x08A5BC20, align 4); when the block's end (block + 8) is not null, calls 0x08A61BD0 with
// it and a1 = a1 of the caller; then tail-jumps to 0x08B5C078 with a0 = the block and a1 = a0 + 0x18.
void func_08A61444(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 target = ctx.gpr[4] + 0x18u;
    const u32 owner = ctx.gpr[5];
    ctx.gpr[18] = target;
    ctx.gpr[16] = owner;
    ctx.gpr[4] = 0xCu;
    ctx.gpr[5] = 0x4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 block = ctx.gpr[2];
    ctx.gpr[17] = block;
    const u32 end = block + 0x8u;
    ctx.gpr[2] = end;
    ctx.gpr[5] = owner;
    ctx.gpr[4] = end;
    if (end != 0u) call_here(rt, ctx, 0x08A61BD0u);
    ctx.gpr[4] = block;
    ctx.gpr[5] = target;
    jump(ctx, 0x08B5C078u);
}

// 0x08A6538C: sets the object at a0 to the vtable 0x08CD29A8 with its flag byte at +4 set to 7; calls 0x08A6972C on a0 + 8,
// then 0x08A75D04 on a0 + 0xC with a1 = a1 of the caller; tail-jumps to 0x08A5D438 with a0 = a0 + 0x18.
void func_08A6538C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 7u; G[17] = G[6]; G[16] = G[4]; store8(G[4] + 4u, G[2]); G[2] = 0x08CD29A8u; G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[3] &= 0xFFu; put(rt, G[4] + 4u, G[3]); G[4] += 8u; call_here(rt, ctx, 0x08A6972Cu); G[4] = G[16] + 0xCu; G[5] = G[17]; call_here(rt, ctx, 0x08A75D04u); G[4] = G[16] + 0x18u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5D438u); }

// 0x08A78B20: loads the owner from *a1 (a null owner calls 0x08A5BB7C with 0x08CB0E38), calls 0x08A85B1C on owner + 4 with a
// result slot on the stack, copies the slot's word into a0 through 0x08A5BAD8 when a0 is not the slot, then 0x08A5B9EC.
void func_08A78B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 out = ctx.gpr[4];
    const u32 owner = word(rt, ctx.gpr[5]);
    ctx.gpr[17] = out;
    ctx.gpr[16] = owner;
    if (owner == 0u) {
        ctx.gpr[4] = 0x08CB0E38u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[5] = word(rt, owner + 0x4u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}

// 0x08A78B84: as 0x08A78B20, with the word at owner + 8 passed to 0x08A85B1C.
void func_08A78B84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 out = ctx.gpr[4];
    const u32 owner = word(rt, ctx.gpr[5]);
    ctx.gpr[17] = out;
    ctx.gpr[16] = owner;
    if (owner == 0u) {
        ctx.gpr[4] = 0x08CB0E38u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[5] = word(rt, owner + 0x8u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}

// 0x08A78D20: as 0x08A78B20, with 0x08A77444 called on a result slot and the owner (a1 = owner).
void func_08A78D20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = word(rt, G[5]); G[4] = 0x08CB0E38u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08A77444u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }

// 0x08A80608: calls 0x08A76ACC on a0, sets the vtable 0x08CCFA70 at a0, calls 0x08A76ABC on a0 + 0x14 with a1, then 0x08A802BC
// on a0 + 0x18 with a1 = a result slot holding a2.
void func_08A80608(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 object = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    ctx.gpr[18] = arg2;
    ctx.gpr[17] = arg1;
    ctx.gpr[16] = object;
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, object, 0x08CCFA70u);
    ctx.gpr[5] = arg1;
    ctx.gpr[4] = object + 0x14u;
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = object + 0x18u;
    ctx.gpr[5] = frame.at(0u);
    put(rt, frame.at(0u), arg2);
    call_here(rt, ctx, 0x08A802BCu);
}

// 0x08A83E34: decrements the 64-bit count at a0+0x18 (as 0x08A5EC90), calls 0x08A83160 with the slot and the old count,
// then 0x08A5BAD8 on the slot's word when a1 is not that slot, then 0x08A5B9EC on the slot.
void func_08A83E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 object = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 slot = frame.at(0u);
    const u32 old_low = word(rt, object + 0x18u);
    const u32 old_high = word(rt, object + 0x1Cu);
    const u32 new_low = old_low - 1u;
    const u32 borrow = new_low < old_low ? 1u : 0u;
    const u32 new_high = old_high - 1u + borrow;
    put(rt, object + 0x18u, new_low);
    put(rt, object + 0x1Cu, new_high);
    ctx.gpr[16] = owner;
    ctx.gpr[4] = slot;
    ctx.gpr[5] = borrow;
    ctx.gpr[6] = old_low;
    ctx.gpr[7] = old_high;
    call_here(rt, ctx, 0x08A83160u);
    ctx.gpr[4] = owner;
    if (owner != slot) {
        ctx.gpr[5] = word(rt, slot);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}

// 0x08A870C8: calls 0x08A76AA0 on a result slot; the object at a0+0x14 (a null one calls 0x08A5BB7C with 0x08CB190C) gets its
// vtable entry +0x38 called with a1 = the slot and a2 = a3 = 0; then 0x08A5B9EC on the slot.
void func_08A870C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 holder = ctx.gpr[4];
    ctx.gpr[16] = holder;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AA0u);
    ctx.gpr[4] = 0x08CB190Cu;
    const u32 object = word(rt, holder + 0x14u);
    ctx.gpr[16] = object;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = object;
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    call_here(rt, ctx, word(rt, word(rt, object) + 0x38u));
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}

// 0x08A8A278: calls 0x08A5CFB8 on a0 with a1 = 0x08CF6FDC, sets the vtable 0x08CD3438 at a0, calls 0x08A76ABC on a0 + 0x18
// with a1 = the caller's a1; then tail-jumps to 0x08A76ABC on a0 + 0x1C with a1 = the caller's a2.
void func_08A8A278(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 last = ctx.gpr[6];
    ctx.gpr[17] = value;
    ctx.gpr[18] = last;
    ctx.gpr[16] = object;
    ctx.gpr[5] = 0x08CF6FDCu;
    call_here(rt, ctx, 0x08A5CFB8u);
    put(rt, object, 0x08CD3438u);
    ctx.gpr[5] = value;
    ctx.gpr[4] = object + 0x18u;
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = object + 0x1Cu;
    ctx.gpr[5] = last;
    jump(ctx, 0x08A76ABCu);
}

// 0x08A94FEC: stores a1 in a result slot, calls 0x08A76AAC on the slot (a0 = slot, a1 = its address), then 0x08AA8168 with
// a0 = the caller's a0, a1 = the caller's a2 and a2 = the slot; then 0x08A5B9EC on the slot. Returns the caller's a0.
void func_08A94FEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = frame.at(4u); G[18] = G[4]; G[4] = G[16]; G[17] = G[6]; put(rt, frame.at(0u), G[5]); G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; G[5] = G[17]; G[6] = G[16]; call_here(rt, ctx, 0x08AA8168u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }

// 0x08A984F8: as 0x08A94FEC, with 0x08AA7464 in place of 0x08AA8168.
void func_08A984F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 object = ctx.gpr[4];
    const u32 slot = frame.at(0x4u);
    const u32 last = ctx.gpr[6];
    ctx.gpr[18] = object;
    ctx.gpr[16] = slot;
    ctx.gpr[17] = last;
    put(rt, frame.at(0u), ctx.gpr[5]);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AACu);
    ctx.gpr[4] = object;
    ctx.gpr[5] = last;
    ctx.gpr[6] = slot;
    call_here(rt, ctx, 0x08AA7464u);
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = object;
}

// 0x08A9DCB0: a0 & 0xFF nonzero: clears the word at 0x08CFF6EC and returns it. Otherwise returns that word, allocating 0x80
// bytes (0x08A5BC20) and running 0x08A9DBE0 on the block and storing it there when the word was still null.
void func_08A9DCB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 flag = ctx.gpr[4] & 0xFFu;
    ctx.gpr[17] = high_half(0x08CFF6ECu);
    if (flag != 0u) {
        put(rt, 0x08CFF6ECu, 0u);
    } else if (word(rt, 0x08CFF6ECu) == 0u) {
        ctx.gpr[5] = 0x4u;
        ctx.gpr[4] = 0x80u;
        call_here(rt, ctx, 0x08A5BC20u);
        const u32 block = ctx.gpr[2];
        ctx.gpr[16] = block;
        ctx.gpr[4] = block;
        call_here(rt, ctx, 0x08A9DBE0u);
        put(rt, 0x08CFF6ECu, block);
    }
    ctx.gpr[2] = word(rt, 0x08CFF6ECu);
}

// 0x08AA1A28: calls the vtable entry 0x110 of the object at a0 with a 2-byte buffer on the stack (a2 = 2); then stores at a1
// a half-word that is zero and then the buffer's two bytes read as a big-endian value, with the sign of the high byte
// propagated into the high part (sign extended 8-bit shift); returns that value.
void func_08AA1A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 destination = ctx.gpr[5];
    ctx.gpr[16] = destination;
    const u32 vtable = word(rt, ctx.gpr[4]);
    ctx.gpr[6] = 0x2u;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, word(rt, vtable + 0x110u));
    store16(destination, 0u);
    u32 value = 0u;
    for (u32 cursor = frame.at(0u), end = frame.at(2u); cursor != end; ++cursor) {
        const u32 byte = load8(cursor);
        value = (sext(value & 0xFFu, 8u) << 8) | byte;
        ctx.gpr[3] = byte;
    }
    store16(destination, value);
    ctx.gpr[2] = value;
}

// 0x08AA1AD8: as 0x08AA1A28 without the sign extension: the high byte is shifted in unsigned, masked to 16 bits.
void func_08AA1AD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 destination = ctx.gpr[5];
    ctx.gpr[16] = destination;
    const u32 vtable = word(rt, ctx.gpr[4]);
    ctx.gpr[6] = 0x2u;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, word(rt, vtable + 0x110u));
    store16(destination, 0u);
    u32 value = 0u;
    for (u32 cursor = frame.at(0u), end = frame.at(2u); cursor != end; ++cursor) {
        const u32 byte = load8(cursor);
        value = ((value << 8) & 0xFFFFu) | byte;
        ctx.gpr[3] = byte;
    }
    store16(destination, value);
    ctx.gpr[2] = value;
}

// 0x08AA5D2C: a tail call. The object at *a0 (a null one calls 0x08A5BB7C with 0x08CB2EB8) has its vtable entry +0x10C
// jumped to with a0 = object, a1 = the caller's a1 and a2 = the caller's a2.
void func_08AA5D2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[5]; G[16] = word(rt, G[4]); G[4] = 0x08CB2EB8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = G[17]; G[2] = word(rt, G[3] + 0x10Cu); G[6] = G[18]; G[25] = G[2]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, G[25]); }

// 0x08AB3560: calls 0x08A9E820 on a0, then sets the vtable 0x08CD5768 at a0 and stores a1, a2, a3 at +0x20, +0x24, +0x28 and
// zero at +0x2C.
void func_08AB3560(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[18] = G[6]; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08A9E820u); G[2] = 0x08CD5768u; put(rt, G[16], G[2]); put(rt, G[16] + 0x20u, G[17]); put(rt, G[16] + 0x24u, G[18]); put(rt, G[16] + 0x28u, G[19]); put(rt, G[16] + 0x2Cu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }

// 0x08AB83CC: a string scanner (a leaf). The cursor at *(a0+4) is advanced past blanks: returns 0x3B at the end (NUL), 0x20
// at ';', 9 at a space, 0xA at a tab, 0xD at a line feed (the cursor is not advanced there), and 0xD at a carriage return
// (advanced). A null cursor returns with v0 unchanged. Each advance stores the cursor back at +4.
void func_08AB83CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[5] = word(rt, ctx.gpr[4] + 0x4u);
    if (ctx.gpr[5] == 0u) return;
    u32 ch = sext(load8(ctx.gpr[5]), 8u);
    ctx.gpr[3] = ch;
    for (;;) {
        if (ch == 0u) {
            ctx.gpr[2] = 0x3Bu;
            return;
        }
        if (ch == 0x3Bu) {
            ctx.gpr[2] = 0x20u;
            return;
        }
        if (ch == 0x20u) {
            ctx.gpr[2] = 0x9u;
            return;
        }
        if (ch == 0x9u) {
            ctx.gpr[2] = 0xAu;
            return;
        }
        if (ch == 0xAu) {
            ctx.gpr[2] = 0xDu;
            return;
        }
        ctx.gpr[2] = 0xDu;
        ctx.gpr[5] += 1u;
        if (ch == 0xDu) return;
        put(rt, ctx.gpr[4] + 0x4u, ctx.gpr[5]);
        ch = sext(load8(ctx.gpr[5]), 8u);
        ctx.gpr[3] = ch;
    }
}

// 0x08ABF770: a leaf that links the node a2 into the list of the object at a0. a1 is the node before it (zero: the list
// head at +4); the successor's link goes to +0x1C of the node at a1 or to +8 (the tail). Node records are 8 bytes each,
// indexed by the word at +0xC. Leaves v0 = the address of a2's record and v1 = the old successor.
void func_08ABF770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 list = ctx.gpr[4];
    const u32 before = ctx.gpr[5];
    const u32 node = ctx.gpr[6];
    u32 successor;
    if (before == 0u) {
        successor = word(rt, list + 0x4u);
        put(rt, list + 0x4u, node);
    } else {
        const u32 record = (word(rt, list + 0xCu) << 3) + before;
        successor = word(rt, record + 0x1Cu);
        put(rt, record + 0x1Cu, node);
    }
    put(rt, ((word(rt, list + 0xCu) << 3) + node) + 0x18u, before);
    if (successor == 0u) {
        put(rt, list + 0x8u, node);
    } else {
        put(rt, ((word(rt, list + 0xCu) << 3) + successor) + 0x18u, node);
    }
    ctx.gpr[2] = (word(rt, list + 0xCu) << 3) + node;
    ctx.gpr[3] = successor;
    put(rt, ctx.gpr[2] + 0x1Cu, successor);
}

// 0x08ACAD3C: a0 = a1. A null a1 or a failed 0x08ACA4BC gives 0x80001000; otherwise 0x08B3412C runs on a0 and the result
// is xor'ed with the word at a1+4 and turned into 0x80001005 (or 0 when equal).
void func_08ACAD3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 handle = ctx.gpr[5];
    ctx.gpr[16] = handle;
    ctx.gpr[4] = handle;
    bool fail = handle == 0u;
    if (!fail) {
        call_here(rt, ctx, 0x08ACA4BCu);
        fail = ctx.gpr[2] == 0u;
    }
    if (fail) {
        ctx.gpr[2] = 0x80001000u;
        return;
    }
    call_here(rt, ctx, 0x08B3412Cu);
    ctx.gpr[3] = word(rt, handle + 0x4u);
    ctx.gpr[4] = 0x80001005u;
    ctx.gpr[2] ^= ctx.gpr[3];
    if (ctx.gpr[2] == 0u) ctx.gpr[4] = 0u;
    ctx.gpr[2] = ctx.gpr[4];
}
void func_08ACCE9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x2C8u; G[4] = G[18]; G[16] = G[6]; call_here(rt, ctx, 0x08C7AF90u); G[4] = G[18]; G[5] = G[16]; G[6] = frame.at(0u); G[3] = 0u; if (G[2] == 0u) { call_here(rt, ctx, 0x08C7AFB0u); G[3] = G[2] == 0u ? 1u : 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AD15FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[16] = G[5]; G[5] = G[4]; ctx.fpr[0] = float_at(rt, G[6]); ctx.fpr[1] = float_at(rt, G[6] + 4u); ctx.fpr[2] = float_at(rt, G[6] + 8u); G[4] = frame.at(0x10u); G[6] = frame.at(0u); put_float(rt, frame.at(0u), ctx.fpr[0]); put_float(rt, frame.at(4u), ctx.fpr[1]); put_float(rt, frame.at(8u), ctx.fpr[2]); put(rt, frame.at(0xCu), 0u); call_here(rt, ctx, 0x08B4A774u); ctx.fpr[1] = float_at(rt, frame.at(0x18u)); ctx.fpr[2] = float_at(rt, frame.at(0x10u)); ctx.fpr[0] = float_at(rt, frame.at(0x14u)); put_float(rt, G[16] + 8u, ctx.fpr[1]); put_float(rt, G[16] + 4u, ctx.fpr[0]); put_float(rt, G[16], ctx.fpr[2]); } G[16] = s0; }
void func_08AD6334(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; if (G[5] != 0u) { call_here(rt, ctx, 0x08C3E24Cu); G[5] = G[2]; G[4] = G[16] + 0x1Cu; G[6] = 0u; call_here(rt, ctx, 0x08B2A934u); G[4] = G[16]; G[5] = G[17]; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B2B800u); }
void func_08AD6D28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08CD6F28u; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put(rt, G[4], G[2]); put_float(rt, G[4] + 0x30u, ctx.fpr[0]); store16(G[4] + 0x34u, 0u); put(rt, G[4] + 0x4u, 0u); put(rt, G[4] + 0x8u, 0u); put(rt, G[4] + 0xCu, 0u); put(rt, G[4] + 0x10u, 0u); put(rt, G[4] + 0x14u, 0u); put(rt, G[4] + 0x18u, 0u); store8(G[4] + 0x1Cu, 0u); store8(G[4] + 0x1Du, 0u); store8(G[4] + 0x1Eu, 0u); store8(G[4] + 0x1Fu, 0u); store8(G[4] + 0x20u, 0u); store8(G[4] + 0x21u, 0u); store8(G[4] + 0x22u, 0u); store8(G[4] + 0x23u, 0u); put(rt, G[4] + 0x24u, 0u); put(rt, G[4] + 0x28u, 0u); put(rt, G[4] + 0x2Cu, 0u); }
void func_08ADC094(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = 0x08C90E80u; call_here(rt, ctx, 0x08ADB278u); G[5] = 0u; if (G[2] != 0u) { G[4] = word(rt, G[2] + 0x50u); if (G[4] != 0u) { G[3] = G[16] << 2; if (static_cast<std::int32_t>(G[16]) >= 0) { G[2] = word(rt, G[2] + 0x54u) - 1u; G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[16]) ? 1u : 0u; G[3] += G[4]; if (G[2] == 0u) G[5] = word(rt, G[3] + 8u); } } } G[2] = G[5]; } G[16] = s0; }
void func_08ADF794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; if (static_cast<std::int32_t>(G[5]) > 0) { G[17] = G[4]; G[16] = G[5]; do { G[4] = word(rt, G[17]); G[5] = G[18]; ctx.fpr[12] = ctx.fpr[20]; G[16] -= 1u; call_here(rt, ctx, 0x08ADF670u); G[17] += 4u; } while (G[16] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_08AE5BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x50u); G[17] = G[5]; G[2] = word(rt, G[4] + 0x34u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] = word(rt, G[16] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = sext(load16(G[16] + 0x1Au), 16u); G[3] = 0xDu; put(rt, frame.at(0u), G[3]); G[5] = frame.at(0u); G[3] = 5u; put(rt, frame.at(4u), G[17]); put(rt, frame.at(8u), G[3]); put(rt, frame.at(0xCu), G[2]); call_here(rt, ctx, 0x08AE85E8u); } G[16] = s0; G[17] = s1; }
void func_08AEE6E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x186A0u; G[17] = G[4]; G[16] = 0u; for (;;) { G[2] = word(rt, G[17]); G[4] = 0x186A0u; G[16] += 1u; if (G[2] != 0u) break; call_here(rt, ctx, 0x08C7A988u); G[3] = static_cast<std::int32_t>(G[16]) < 0xA ? 1u : 0u; if (G[3] == 0u) break; } } G[16] = s0; G[17] = s1; }
void func_08B08DEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[7] = 1u; G[6] = G[2] + 0x1A8u; G[8] = word(rt, G[6]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[6], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); store8(G[2] + 0x39u, G[5]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
void func_08B08F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[7] = 1u; G[6] = G[2] + 0x1A8u; G[8] = word(rt, G[6]); G[2] = G[7]; if (G[8] == 0u) { put(rt, G[6], G[2]); G[2] = 1u; } if (G[8] != 0u) return; G[2] = word(rt, G[4]); put(rt, G[2] + 4u, G[5]); G[3] = word(rt, G[4]) + 0x1A8u; G[2] = word(rt, G[3]); G[2] ^= 1u; G[2] = G[2] != 0u ? 1u : 0u; if (G[2] != 0u) return; put(rt, G[3], G[2]); G[2] = 1u; }
void func_08B093D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = 0x08D47420u; call_here(rt, ctx, 0x08B344E0u); G[16] = word(rt, 0x08D47418u); G[4] = 0x08D47420u; while (G[16] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 8u); G[16] = G[3]; } G[4] = 0x08D47420u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
void func_08B0A340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[16] = G[5]; G[5] = G[6]; call_here(rt, ctx, 0x08B09DE4u); G[2] = word(rt, 0x08D47348u); G[4] = frame.at(0u); G[3] = 0xFFFFFFFFu; if (G[2] != 0u) { G[2] = 5u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[16]); put(rt, frame.at(8u), 0u); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x14u), 0u); put(rt, frame.at(0x18u), 0u); put(rt, frame.at(0x1Cu), 0u); call_here(rt, ctx, 0x08B09538u); } } G[16] = s0; }
void func_08B0B154(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[5] = G[6]; G[16] = G[4]; G[4] = 0x10u; G[17] = G[6]; call_here(rt, ctx, 0x08B2B4D8u); put(rt, G[16] + 0xCu, G[2]); G[5] = G[18]; G[6] = G[17]; G[4] = G[2]; call_here(rt, ctx, 0x08B79A88u); G[3] = 1u; store8(G[16] + 8u, G[3]); put(rt, G[16] + 0x10u, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B0C174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x130u); G[17] = G[5]; G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0CC04u); G[4] = G[16]; G[5] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B0BB3Cu); G[16] = 0u; G[4] = frame.at(0u); if (G[2] != 0u) { G[16] = 1u; call_here(rt, ctx, 0x08B0C778u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0C808u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08B0C508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08B0C43Cu); G[4] = G[2]; G[5] = G[16]; G[6] = G[17]; if (G[2] != 0u) { G[3] = word(rt, G[2]); G[2] = word(rt, G[3] + 0x90u); G[25] = G[2]; target = G[2]; } else G[2] = 0xFFFFFFFFu; } G[16] = s0; G[17] = s1; if (target != 0u) jump(ctx, target); }
void func_08B106F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] = word(rt, 0x08D47460u); while (G[5] != 0u) { G[4] = word(rt, G[5]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x34u); G[16] = word(rt, G[5] + 8u); call_here(rt, ctx, G[2]); G[3] = word(rt, 0x08D47498u); G[5] = G[16]; if (G[2] != 0u) G[3] = G[2]; put(rt, 0x08D47498u, G[3]); } G[2] = 0x08D40000u; store8(0x08D47495u, 0u); } G[16] = s0; G[17] = s1; }
void func_08B11DD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; put(rt, G[4], 0x08CD7D60u); G[2] = 0x08CD7E40u; put(rt, G[16] + 0xA0u, G[2]); G[4] = G[16] + 0x280u; call_here(rt, ctx, 0x08B2B910u); G[4] = G[16] + 0x1E0u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[16] + 0x1B8u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[16] + 0xA0u; call_here(rt, ctx, 0x08B0CEB4u); G[4] = G[16]; call_here(rt, ctx, 0x08B11918u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
void func_08B20C48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    first_accepting(rt, ctx);
}
void func_08B2152C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5] << 1; G[5] = G[18]; G[17] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x08B214D8u); G[4] = G[16]; G[5] = G[18] + 1u; G[16] = G[2]; call_here(rt, ctx, 0x08B214D8u); G[4] = 0u; G[17] |= G[2]; G[2] = G[16]; G[3] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B21B10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u; if (G[4] != 1u) { if (G[4] != 0u) return; G[2] = 0xFFFFu; G[4] = 0x08D68B74u; if (G[5] != 0xFFFFu) return; jump(ctx, 0x08B219D0u); return; } G[2] = 0xFFFFu; G[4] = 0u; if (G[5] != 0xFFFFu) return; { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B21CA4u); } G[4] = 0x08D68B74u; jump(ctx, 0x08B21928u); }
void func_08B26CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5] - 1u; G[16] = G[4]; if (static_cast<std::int32_t>(G[18]) > 0) { G[17] = 0u; do { G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B26C84u); G[2] = G[17] + 1u; store16(G[16] + 6u, G[2]); G[17] = G[2]; G[16] += 0x10u; } while (G[18] != G[2]); } G[4] = G[16]; G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B26C84u); }
void func_08B28704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 4u); G[9] = G[6] >> 24; G[7] = (G[6] >> 8) % 0x100u; G[3] = G[2] ^ 9u; G[8] = (G[6] >> 16) % 0x100u; G[4] = 4u; if (G[2] != 0u) { G[4] = 3u; G[2] = 2u; if (G[3] == 0u) G[4] = G[2]; } G[2] = 0xFFFFFFFFu; G[3] = 0x1Fu; store8(G[5] + 9u, G[2]); G[2] = 0xFFFFFF8Bu; store8(G[5], G[3]); G[3] = 8u; store8(G[5] + 1u, G[2]); store8(G[5] + 2u, G[3]); store8(G[5] + 5u, G[7]); store8(G[5] + 6u, G[8]); store8(G[5] + 7u, G[9]); store8(G[5] + 8u, G[4]); store8(G[5] + 3u, 0u); store8(G[5] + 4u, G[6]); }
void func_08B29D9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = 0u; G[9] = 0u; if (G[5] != 0u) { G[10] = G[4]; G[12] = 0x08CD9688u; G[11] = G[4] + G[5]; do { G[4] = load8(G[10]); G[5] = G[9] << 24; G[2] = G[8] >> 8; G[4] = ((G[4] ^ G[8]) % 0x100u) << 3; G[4] += G[12]; G[6] = word(rt, G[4]); G[7] = word(rt, G[4] + 4u); G[2] |= G[5]; G[3] = G[9] >> 8; G[10] += 1u; G[8] = G[6] ^ G[2]; G[9] = G[7] ^ G[3]; } while (G[11] != G[10]); } G[2] = G[8]; G[3] = G[9]; }
void func_08B33624(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    notify_listeners(rt, ctx);
}
void func_08B39548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = 0x08CDA908u; G[2] = 0x08CDA928u; put(rt, G[4], G[2]); store16(G[4] + 8u, G[5]); G[2] = 0x08CDA8F8u; G[3] = 0x08CDA8E8u; store16(G[4] + 0xAu, G[6]); put(rt, G[4] + 4u, 0u); put(rt, G[4] + 0x10u, 0u); G[5] = word(rt, G[7] + 4u); put(rt, G[4] + 0x14u, G[2]); put(rt, G[4] + 0xCu, G[3]); put(rt, G[4] + 0x18u, G[5]); if (G[5] != 0u) { G[2] = word(rt, G[5] + 4u) + 1u; put(rt, G[5] + 4u, G[2]); } put(rt, G[4] + 0x1Cu, G[8]); put(rt, G[4] + 0x14u, G[8]); put(rt, G[4] + 0x20u, 0u); }
void func_08B3A6AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[6] = 1u; G[7] = 0u; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08B3DF80u); G[2] = 0x08D70000u; G[25] = word(rt, 0x08D694ECu); G[4] = G[16]; G[5] = G[17]; G[6] = 0u; } G[16] = s0; G[17] = s1; if (G[25] != 0u) jump(ctx, G[25]); }
void func_08B3FAC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[2] = 0u; G[16] = G[4]; if (G[5] != 0u) { G[17] = frame.at(4u); call_here(rt, ctx, 0x08B3F910u); G[4] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B3FA98u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B3F964u); } else { put(rt, frame.at(0u), 0u); G[2] = 0u; } } } G[16] = s0; G[17] = s1; }
void func_08B46A3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDAAB8u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B46880u); G[3] = G[16] + 0x489Cu; G[2] = G[16] + 0x494Cu; if (G[3] != 0u) { if (G[3] != G[2]) G[2] = 0xFFFFFFFFu; else G[2] = 8u; } G[4] = G[16] + 0x48u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[16]; call_here(rt, ctx, 0x08B486A8u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
void func_08B51508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = load16(G[5]); if (G[3] == 0x3C00u) { G[2] = 3u; return; } if (G[3] < 0x3C01u) { G[2] = G[3] == 0x3Cu ? 2u : 1u; return; } if (G[3] == 0xFEFFu) G[2] = 2u; else if (G[3] == 0xFFFEu) G[2] = 3u; else G[2] = 1u; }
void func_08B53528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x08B53210u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = G[16] + 4u; call_here(rt, ctx, 0x08C53CDCu); G[4] = G[16]; G[5] = 0u; G[6] = 0u; G[7] = 0u; G[8] = 0u; G[9] = 0u; call_here(rt, ctx, 0x08B53258u); put(rt, G[16] + 0x10u, 0u); } G[16] = s0; G[17] = s1; }
void func_08B5A270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08B5A018u); G[16] = G[2]; G[7] = G[2]; G[2] = 0xFFu; G[4] = G[17]; G[5] = G[17] + 0x202u; G[6] = 2u; G[3] = 0u; if (G[16] != 0xFFu) { call_here(rt, ctx, 0x08B59B38u); G[2] = (G[16] << 4) + G[17]; G[3] = word(rt, G[2] + 8u); } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_08B61FC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; if (G[4] != 0u) { G[4] = word(rt, G[4]); while (G[4] != 0u) { G[16] = word(rt, G[4] + 0x10u); G[4] += 0x30u; call_here(rt, ctx, 0x08B733F0u); G[4] = G[16]; } G[4] = G[17]; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B35254u); }
// 0x08B627A0: compares the words at +4 of a0 and a1 — equal returns 1; different returns 0 unless a3 is below 4, in
// which case a1's vtable entry at +0x14 is called (a0 = a1, a1 = the original a0) and its result returned.
void func_08B627A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 left = ctx.gpr[4], right = ctx.gpr[5];
    const bool small = ctx.gpr[7] < 4u;
    if (word(rt, left + 0x4u) == word(rt, right + 0x4u)) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (!small) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, word(rt, word(rt, right) + 0x14u), {right, left});
}
void func_08B66684(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; G[4] = bits_of(ctx.fpr[12]); G[6] = G[4]; ctx.fpr[0] = ctx.fpr[12]; G[2] = (G[4] >> 23) % 0x100u; G[5] = G[2] - 0x7Fu; G[3] = static_cast<std::int32_t>(G[5]) < 0x17 ? 1u : 0u; G[6] = G[6] >> 31 << 31; if (G[3] != 0u) { G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(0x7FFFFFu) >> (G[5] % 32u)); G[2] = ~G[2]; G[2] = G[4] & G[2]; G[2] = G[2] | G[6]; ctx.fpr[0] = std::bit_cast<float>(G[2]); if (static_cast<std::int32_t>(G[5]) < 0) ctx.fpr[0] = std::bit_cast<float>(G[6]); return; } G[2] = 0xFFu; if (G[5] == G[2]) ctx.fpr[0] = ctx.fpr[12] + ctx.fpr[12]; }
void func_08B7E820(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = 0u; bool rest; if (G[6] == 0u) { G[2] = sext(load8(G[5]), 8u); rest = true; } else { G[2] = sext(load8(G[5]), 8u); G[3] = G[4] + 1u; G[5] += 1u; store8(G[4], G[2]); rest = false; if (G[2] != 0u) for (;;) { G[7] += 1u; G[2] = sext(load8(G[5]), 8u); if (G[6] == G[7]) { rest = true; break; } G[5] += 1u; store8(G[3], G[2]); G[3] += 1u; if (G[2] == 0u) break; } } if (rest) { while (G[2] != 0u) { G[5] += 1u; G[2] = sext(load8(G[5]), 8u); G[7] += 1u; } } G[2] = G[7]; }
void func_08B81B0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x10u); G[3] = word(rt, G[5] + 0x10u); G[6] = G[2] - G[3]; G[3] <<= 2; if (G[6] == 0u) { G[4] += 0x14u; G[2] = G[5] + 0x14u; G[2] += G[3]; G[3] += G[4]; G[3] -= 4u; do { G[2] -= 4u; G[7] = word(rt, G[3]); G[5] = word(rt, G[2]); G[6] = G[4] < G[3] ? 1u : 0u; if (G[7] != G[5]) { G[3] = G[7] < G[5] ? 1u : 0u; G[2] = 1u; G[6] = G[3] == 0u ? 1u : 0xFFFFFFFFu; break; } G[3] -= 4u; } while (G[6] != 0u); } G[2] = G[6]; }
void func_08B85A90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x08A76ABCu, 4u);
}
void func_08BA5748(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = 0x08CC1488u; G[6] = frame.at(0u); G[4] = word(rt, G[4] + 0x50u); G[5] = word(rt, G[16] + 0x54u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08B9A574u); G[2] = word(rt, G[16] + 0x50u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = 0x08CC1238u; put(rt, G[16], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; }
void func_08BA6614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x1Cu; call_here(rt, ctx, 0x08AF1060u); G[6] = G[2] + 0xCu; if (G[2] != 0u) { G[4] = word(rt, G[16]); G[3] = 0x08CC1710u; put(rt, G[2], G[3]); put(rt, G[2] + 4u, G[4]); put(rt, G[2] + 8u, G[4]); put(rt, G[2] + 0xCu, G[4]); G[3] = word(rt, G[4] + 0x40u); put(rt, G[6] + 4u, G[3]); G[3] = 1u; G[5] = word(rt, G[4] + 0x44u); put(rt, G[6] + 0xCu, G[3]); put(rt, G[6] + 8u, G[5]); } } G[16] = s0; }
void func_08BC11DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[3] = 0xFFFFFFFFu; G[16] = G[5]; G[2] = word(rt, G[5] + 4u) - 1u; put(rt, G[5] + 4u, G[2]); if (G[2] == G[3]) { G[2] = word(rt, G[5]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[4] = G[16]; tail = true; } } G[16] = s0; if (tail) jump(ctx, 0x08B64654u); }
void func_08BC4CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    build_holder(rt, ctx, 0x08D77498u, 0x08BC4C54u);
}
void func_08BC4E30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    build_holder(rt, ctx, 0x08D75298u, 0x08BC4DDCu);
}
void func_08BE5EA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[4]; if (G[5] != G[4]) do { ctx.fpr[0] = float_at(rt, G[6] + 0xCu); ctx.fpr[1] = float_at(rt, G[6] + 0x10u); G[2] = word(rt, G[6] + 4u); G[3] = word(rt, G[6] + 8u); ctx.fpr[2] = float_at(rt, G[6] + 0x14u); ctx.fpr[3] = float_at(rt, G[6] + 0x18u); ctx.fpr[4] = float_at(rt, G[6] + 0x1Cu); put(rt, G[4] + 4u, G[2]); G[7] += 0x28u; put(rt, G[4] + 8u, G[3]); put_float(rt, G[4] + 0xCu, ctx.fpr[0]); put_float(rt, G[4] + 0x10u, ctx.fpr[1]); put_float(rt, G[4] + 0x14u, ctx.fpr[2]); put_float(rt, G[4] + 0x18u, ctx.fpr[3]); put_float(rt, G[4] + 0x1Cu, ctx.fpr[4]); ctx.fpr[0] = float_at(rt, G[6] + 0x20u); ctx.fpr[1] = float_at(rt, G[6] + 0x24u); put_float(rt, G[4] + 0x20u, ctx.fpr[0]); put_float(rt, G[4] + 0x24u, ctx.fpr[1]); G[4] = G[7]; } while (G[5] != G[7]); }
void func_08BF0E8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; if (G[4] != G[5]) { G[8] = G[4]; for (;;) { if (G[2] != 0u) { G[6] = G[2]; G[3] = G[4]; G[7] = 4u; do { ctx.fpr[0] = float_at(rt, G[3]); G[7] -= 1u; put_float(rt, G[6], ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[3] + 4u); G[3] += 8u; put_float(rt, G[6] + 4u, ctx.fpr[1]); G[6] += 8u; } while (G[7] != 0u); ctx.fpr[0] = float_at(rt, G[4] + 0x20u); put_float(rt, G[2] + 0x20u, ctx.fpr[0]); } G[8] += 0x24u; G[2] += 0x24u; if (G[5] == G[8]) break; G[4] = G[8]; } } }
void func_08BF100C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; if (G[4] != G[5]) { G[8] = G[4]; for (;;) { if (G[2] != 0u) { G[6] = G[2]; G[3] = G[4]; G[7] = 4u; do { ctx.fpr[0] = float_at(rt, G[3]); G[7] -= 1u; put_float(rt, G[6], ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[3] + 4u); G[3] += 8u; put_float(rt, G[6] + 4u, ctx.fpr[1]); G[6] += 8u; } while (G[7] != 0u); ctx.fpr[0] = float_at(rt, G[4] + 0x20u); put_float(rt, G[2] + 0x20u, ctx.fpr[0]); } G[8] += 0x24u; G[2] += 0x24u; if (G[5] == G[8]) break; G[4] = G[8]; } } }
void func_08C027C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x08A1A718u, 4u);
}
void func_08C0672C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x0896418Cu, 0x10u);
}
void func_08C0685C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x0896418Cu, 0x10u);
}
void func_08C121C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; if (G[4] != G[5]) { G[16] = G[4]; do { G[5] = G[4]; G[16] += 0x10u; G[4] = G[17]; if (G[17] != 0u) call_here(rt, ctx, 0x089FA280u); G[4] = G[16]; G[17] += 0x10u; } while (G[16] != G[18]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C12458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x089FA280u, 0x10u);
}
void func_08C2516C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x08A6972Cu, 4u);
}
void func_08C2DC4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; if (G[4] != G[5]) { G[16] = G[4]; do { G[5] = G[4]; G[16] += 0x4u; G[4] = G[17]; if (G[17] != 0u) call_here(rt, ctx, 0x08A76ABCu); G[4] = G[16]; G[17] += 0x4u; } while (G[16] != G[18]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C303C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); G[6] = G[5] << 2; G[7] = 0u; G[8] = G[5] << 1; if (static_cast<std::int32_t>(G[3]) >= static_cast<std::int32_t>(G[6])) { G[3] -= G[6]; G[7] = 4u; if (static_cast<std::int32_t>(G[3]) >= static_cast<std::int32_t>(G[6])) { G[3] -= G[6]; G[7] = 8u; } } G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[8]) ? 1u : 0u; if (G[2] == 0u) { G[3] -= G[8]; G[7] += 2u; } G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; if (G[2] == 0u) { G[3] -= G[5]; G[7] += 1u; } G[2] = G[7]; put(rt, G[4], G[3]); }
void func_08C30E74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x08B88F44u, 4u);
}
void func_08C3D0C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[5]; G[16] = G[6]; G[2] = word(rt, G[4] + 4u); G[4] = G[5]; G[5] = G[16]; G[6] = G[2] - G[6]; call_here(rt, ctx, 0x08B79BACu); G[3] = word(rt, G[18] + 4u); G[16] = (G[16] - G[17]) >> 2 << 2; G[3] -= G[16]; put(rt, G[18] + 4u, G[3]); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C3F524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = 0x08CD70F8u; G[6] = frame.at(0u); G[4] = word(rt, G[4] + 4u); G[5] = word(rt, G[16] + 8u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08B8E4D0u); G[2] = word(rt, G[16] + 4u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = 0x08CD7118u; put(rt, G[16], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; }
void func_08C4AE48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[12] = G[5]; if (G[5] != 0u) { G[9] = G[4]; G[11] = 0u; for (;;) { if (G[9] != 0u) { G[7] = G[6]; G[8] = G[9]; G[10] = G[6] + 0x70u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[10]); } G[11] += 1u; G[9] += 0x70u; if (G[12] == G[11]) break; } } }
void func_08C4F1B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = 0x08CD93D8u; G[6] = frame.at(0u); G[4] = word(rt, G[4] + 0x8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08C4F124u); G[2] = word(rt, G[16] + 0x8u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = 0x08CD9428u; put(rt, G[16], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; }
void func_08C50E40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = 0x08CD93D8u; G[6] = frame.at(0u); G[4] = word(rt, G[4] + 0x8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08C4F124u); G[2] = word(rt, G[16] + 0x8u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = 0x08CD9428u; put(rt, G[16], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; }
void func_08C52288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4]); G[18] = G[4]; if (G[16] != G[4]) { do { G[2] = word(rt, G[16] + 0x14u); G[17] = word(rt, G[16]); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[4] = G[16]; G[16] = G[17]; call_here(rt, ctx, 0x08B35254u); } while (G[17] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C54AFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08B65660u); G[2] = 0x08CDB088u; put(rt, G[17], G[2]); G[5] = G[16]; G[4] = G[17]; put(rt, G[17] + 0x70u, 0u); store8(G[17] + 0x74u, 0u); store8(G[17] + 0x75u, 0u); put(rt, G[17] + 0x78u, 0u); put(rt, G[17] + 0x7Cu, 0u); put(rt, G[17] + 0x80u, 0u); put(rt, G[17] + 0x84u, 0u); call_here(rt, ctx, 0x08C54A7Cu); } G[16] = s0; G[17] = s1; }
void func_08C54B74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08B65660u); G[2] = 0x08CDB088u; put(rt, G[17], G[2]); G[5] = G[16]; G[4] = G[17]; put(rt, G[17] + 0x70u, 0u); store8(G[17] + 0x74u, 0u); store8(G[17] + 0x75u, 0u); put(rt, G[17] + 0x78u, 0u); put(rt, G[17] + 0x7Cu, 0u); put(rt, G[17] + 0x80u, 0u); put(rt, G[17] + 0x84u, 0u); call_here(rt, ctx, 0x08C54A7Cu); } G[16] = s0; G[17] = s1; }
void func_08C74A04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[18] = G[4]; G[4] = G[5]; G[5] = 0xFFFFFFFFu; G[17] = G[6]; if (G[16] != 0u) { call_here(rt, ctx, 0x08B35F60u); G[5] = G[16] + G[2]; } G[4] = G[16]; G[6] = G[17]; G[7] = G[16]; call_here(rt, ctx, 0x08C7488Cu); put(rt, G[18], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C74A68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[18] = G[4]; G[4] = G[5]; G[5] = 0xFFFFFFFFu; G[17] = G[6]; if (G[16] != 0u) { call_here(rt, ctx, 0x08B35F60u); G[5] = G[16] + G[2]; } G[4] = G[16]; G[6] = G[17]; G[7] = G[16]; call_here(rt, ctx, 0x08C7488Cu); put(rt, G[18], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C76340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6] - G[5]; G[18] = G[7]; G[17] = G[4]; G[2] = word(rt, G[4]); G[4] = G[7]; G[16] = G[5] - G[2]; call_here(rt, ctx, 0x08B35F60u); G[8] = G[2]; G[4] = G[17]; G[5] = G[16]; G[6] = G[19]; G[7] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08C75FF8u); }
void func_08C78574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        stream_open(rt, ctx, 4u, 0x10u);
    }
}
void func_08C785D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        stream_open(rt, ctx, 8u, 0x8u);
    }
}
void func_08C79E44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[5]); G[5] = word(rt, G[5] + 0xCu); G[3] = word(rt, G[2] - 0xCu); put(rt, G[4], G[2]); G[4] += 4u; G[3] = G[16] + G[3]; put(rt, G[3], G[5]); call_here(rt, ctx, 0x08C786B4u); G[2] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); G[3] = word(rt, G[2] - 0xCu); put(rt, G[16], G[2]); G[3] = G[16] + G[3]; put(rt, G[3], G[4]); } G[16] = s0; G[17] = s1; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_190
} // namespace gt::game

#define HOT190(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_190::name, gt::ReturnKind::kind)
// HOT190(0x08805B1Cu, func_08805B1C, Word);  // no comparable synthetic case yet
// HOT190(0x08805C0Cu, func_08805C0C, Word);  // no comparable synthetic case yet
// HOT190(0x0881B950u, func_0881B950, Word);  // no comparable synthetic case yet
HOT190(0x088298E8u, func_088298E8, Word);
HOT190(0x0882C1D0u, func_0882C1D0, Word);
HOT190(0x08835550u, func_08835550, Word);
HOT190(0x088374A8u, func_088374A8, Word);
HOT190(0x0884C590u, func_0884C590, Word);
// HOT190(0x0884D550u, func_0884D550, Word);  // no comparable synthetic case yet
HOT190(0x0885BCC0u, func_0885BCC0, Word);
HOT190(0x0885D868u, func_0885D868, Word);
HOT190(0x0885DA18u, func_0885DA18, Word);
// HOT190(0x08860AD8u, func_08860AD8, Word);  // no comparable synthetic case yet
HOT190(0x08884B1Cu, func_08884B1C, Word);
// HOT190(0x08885EB0u, func_08885EB0, Word);  // no comparable synthetic case yet
HOT190(0x08890004u, func_08890004, Word);
HOT190(0x08890288u, func_08890288, Word);
HOT190(0x088963F0u, func_088963F0, Word);
HOT190(0x088996D8u, func_088996D8, Word);
HOT190(0x088AB1F0u, func_088AB1F0, Word);
// HOT190(0x088B0754u, func_088B0754, Word);  // no comparable synthetic case yet
HOT190(0x088B1A24u, func_088B1A24, Word);
HOT190(0x088B6600u, func_088B6600, Word);
HOT190(0x088CF9C4u, func_088CF9C4, Word);
HOT190(0x088DB2E4u, func_088DB2E4, Word);
HOT190(0x088ED6F4u, func_088ED6F4, Word);
HOT190(0x088FBE28u, func_088FBE28, Word);
// HOT190(0x088FD9F0u, func_088FD9F0, Word);  // no comparable synthetic case yet
HOT190(0x08900058u, func_08900058, Word);
HOT190(0x0890103Cu, func_0890103C, Float);
HOT190(0x089063A8u, func_089063A8, Word);
HOT190(0x0890B0F4u, func_0890B0F4, Word);
HOT190(0x08931CA0u, func_08931CA0, Word);
HOT190(0x0893C80Cu, func_0893C80C, Float);
// HOT190(0x089405ACu, func_089405AC, Word);  // no comparable synthetic case yet
HOT190(0x0895DCB8u, func_0895DCB8, Word);
HOT190(0x0895DD1Cu, func_0895DD1C, Word);
// HOT190(0x08961310u, func_08961310, Word);  // no comparable synthetic case yet
// HOT190(0x08974E9Cu, func_08974E9C, Word);  // no comparable synthetic case yet
HOT190(0x0898E2F4u, func_0898E2F4, Word);
// HOT190(0x0898E41Cu, func_0898E41C, Word);  // no comparable synthetic case yet
// HOT190(0x0899315Cu, func_0899315C, Word);  // no comparable synthetic case yet
HOT190(0x089A4284u, func_089A4284, Word);
HOT190(0x089B49ACu, func_089B49AC, Word);
HOT190(0x089BEA14u, func_089BEA14, Word);
HOT190(0x089BF39Cu, func_089BF39C, Word);
HOT190(0x089BF5D0u, func_089BF5D0, Word);
HOT190(0x089E8340u, func_089E8340, Float);
HOT190(0x089E83A4u, func_089E83A4, Float);
HOT190(0x089EC7BCu, func_089EC7BC, Word);
HOT190(0x089F9D1Cu, func_089F9D1C, Word);
HOT190(0x08A00BF4u, func_08A00BF4, Word);
HOT190(0x08A1256Cu, func_08A1256C, Word);
// HOT190(0x08A23F00u, func_08A23F00, Word);  // no comparable synthetic case yet
// HOT190(0x08A35978u, func_08A35978, Word);  // no comparable synthetic case yet
HOT190(0x08A3713Cu, func_08A3713C, Word);
HOT190(0x08A37DD0u, func_08A37DD0, Word);
HOT190(0x08A413B0u, func_08A413B0, Word);
HOT190(0x08A4A2ECu, func_08A4A2EC, Word);
// HOT190(0x08A4D37Cu, func_08A4D37C, Word);  // no comparable synthetic case yet
HOT190(0x08A566A8u, func_08A566A8, Word);
HOT190(0x08A5EBCCu, func_08A5EBCC, Word);
HOT190(0x08A83D70u, func_08A83D70, Word);
HOT190(0x08A5EC90u, func_08A5EC90, Word);
HOT190(0x08A61444u, func_08A61444, Word);
// HOT190(0x08A6538Cu, func_08A6538C, Word);  // no comparable synthetic case yet
HOT190(0x08A78B20u, func_08A78B20, Word);
HOT190(0x08A78B84u, func_08A78B84, Word);
// HOT190(0x08A78D20u, func_08A78D20, Word);  // no comparable synthetic case yet
HOT190(0x08A80608u, func_08A80608, Word);
HOT190(0x08A83E34u, func_08A83E34, Word);
HOT190(0x08A870C8u, func_08A870C8, Word);
HOT190(0x08A8A278u, func_08A8A278, Word);
HOT190(0x08A94FECu, func_08A94FEC, Word);
HOT190(0x08A984F8u, func_08A984F8, Word);
HOT190(0x08A9DCB0u, func_08A9DCB0, Word);
HOT190(0x08AA1A28u, func_08AA1A28, Word);
HOT190(0x08AA1AD8u, func_08AA1AD8, Word);
// HOT190(0x08AA5D2Cu, func_08AA5D2C, Word);  // no comparable synthetic case yet
HOT190(0x08AB3560u, func_08AB3560, Word);
HOT190(0x08AB83CCu, func_08AB83CC, Word);
HOT190(0x08ABF770u, func_08ABF770, Word);
HOT190(0x08ACAD3Cu, func_08ACAD3C, Word);
// HOT190(0x08ACCE9Cu, func_08ACCE9C, Word);  // no comparable synthetic case yet
HOT190(0x08AD15FCu, func_08AD15FC, Word);
HOT190(0x08AD6334u, func_08AD6334, Word);
HOT190(0x08AD6D28u, func_08AD6D28, Word);
HOT190(0x08ADC094u, func_08ADC094, Word);
HOT190(0x08ADF794u, func_08ADF794, Word);
HOT190(0x08AE5BFCu, func_08AE5BFC, Word);
HOT190(0x08AEE6E0u, func_08AEE6E0, Word);
HOT190(0x08B08DECu, func_08B08DEC, Word);
HOT190(0x08B08F1Cu, func_08B08F1C, Word);
HOT190(0x08B093D4u, func_08B093D4, Word);
HOT190(0x08B0A340u, func_08B0A340, Word);
HOT190(0x08B0B154u, func_08B0B154, Word);
HOT190(0x08B0C174u, func_08B0C174, Word);
HOT190(0x08B0C508u, func_08B0C508, Word);
HOT190(0x08B106F0u, func_08B106F0, Word);
HOT190(0x08B11DD8u, func_08B11DD8, Word);
HOT190(0x08B20C48u, func_08B20C48, Word);
HOT190(0x08B2152Cu, func_08B2152C, DoubleWord);
HOT190(0x08B21B10u, func_08B21B10, Word);
HOT190(0x08B26CA8u, func_08B26CA8, Word);
HOT190(0x08B28704u, func_08B28704, Word);
HOT190(0x08B29D9Cu, func_08B29D9C, DoubleWord);
HOT190(0x08B33624u, func_08B33624, Word);
HOT190(0x08B39548u, func_08B39548, Word);
HOT190(0x08B3A6ACu, func_08B3A6AC, Word);
HOT190(0x08B3FAC4u, func_08B3FAC4, Word);
HOT190(0x08B46A3Cu, func_08B46A3C, Word);
HOT190(0x08B51508u, func_08B51508, Word);
HOT190(0x08B53528u, func_08B53528, Word);
// HOT190(0x08B5A270u, func_08B5A270, Word);  // no comparable synthetic case yet
HOT190(0x08B61FC8u, func_08B61FC8, Word);
HOT190(0x08B627A0u, func_08B627A0, Word);
HOT190(0x08B66684u, func_08B66684, Float);
HOT190(0x08B7E820u, func_08B7E820, Word);
HOT190(0x08B81B0Cu, func_08B81B0C, Word);
HOT190(0x08B85A90u, func_08B85A90, Word);
HOT190(0x08BA5748u, func_08BA5748, Word);
HOT190(0x08BA6614u, func_08BA6614, Word);
HOT190(0x08BC11DCu, func_08BC11DC, Word);
HOT190(0x08BC4CA8u, func_08BC4CA8, Word);
HOT190(0x08BC4E30u, func_08BC4E30, Word);
HOT190(0x08BE5EA0u, func_08BE5EA0, Word);
// HOT190(0x08BF0E8Cu, func_08BF0E8C, Word);  // no comparable synthetic case yet
// HOT190(0x08BF100Cu, func_08BF100C, Word);  // no comparable synthetic case yet
HOT190(0x08C027C8u, func_08C027C8, Word);
HOT190(0x08C0672Cu, func_08C0672C, Word);
HOT190(0x08C0685Cu, func_08C0685C, Word);
// HOT190(0x08C121C8u, func_08C121C8, Word);  // no comparable synthetic case yet
HOT190(0x08C12458u, func_08C12458, Word);
HOT190(0x08C2516Cu, func_08C2516C, Word);
// HOT190(0x08C2DC4Cu, func_08C2DC4C, Word);  // no comparable synthetic case yet
HOT190(0x08C303C4u, func_08C303C4, Word);
HOT190(0x08C30E74u, func_08C30E74, Word);
// HOT190(0x08C3D0C8u, func_08C3D0C8, Word);  // no comparable synthetic case yet
HOT190(0x08C3F524u, func_08C3F524, Word);
HOT190(0x08C4AE48u, func_08C4AE48, Word);
HOT190(0x08C4F1B4u, func_08C4F1B4, Word);
HOT190(0x08C50E40u, func_08C50E40, Word);
// HOT190(0x08C52288u, func_08C52288, Word);  // no comparable synthetic case yet
HOT190(0x08C54AFCu, func_08C54AFC, Word);
HOT190(0x08C54B74u, func_08C54B74, Word);
HOT190(0x08C74A04u, func_08C74A04, Word);
HOT190(0x08C74A68u, func_08C74A68, Word);
// HOT190(0x08C76340u, func_08C76340, Word);  // no comparable synthetic case yet
HOT190(0x08C78574u, func_08C78574, Word);
HOT190(0x08C785D8u, func_08C785D8, Word);
// HOT190(0x08C79E44u, func_08C79E44, Word);  // no comparable synthetic case yet
