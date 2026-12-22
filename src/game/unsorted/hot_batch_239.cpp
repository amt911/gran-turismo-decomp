// Hot batch 239: fifty-eight- and fifty-nine-instruction functions no route reaches, written by hand from `tools.disasm` and
// verified by synthetic cases (64-bit averages, record copies, vector erases and teardown sequences).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_239 {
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

// Halves a signed 64-bit delta into self+0x920 (rounded toward zero): the delta is the record's +0x10 word pair minus a
// virtual call's result (vtable +0x1C of the object at self+0xB0), plus the record's +0x18 pair. The record's flag byte at
// +0x20 chooses the path: zero stores -1 at self+0xBC. Every path copies the flag to self+0xB9. Early return unless t0 == 0x28.
void func_08B40C48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[7];
    ctx.gpr[2] = 0x28u;
    if (ctx.gpr[8] != 0x28u) return;
    ctx.gpr[21] = self;
    ctx.gpr[20] = record;
    if (load8(record + 0x20u) == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        put(rt, self + 0xBCu, 0xFFFFFFFFu);
    } else {
        const u32 object = word(rt, self + 0xB0u);
        const u32 vtable = word(rt, object);
        const u32 method = word(rt, vtable + 0x1Cu);
        const u32 lo_a = word(rt, record + 0x10u);
        const u32 hi_a = word(rt, record + 0x14u);
        const u32 lo_b = word(rt, record + 0x18u);
        const u32 hi_b = word(rt, record + 0x1Cu);
        ctx.gpr[16] = lo_a;
        ctx.gpr[17] = hi_a;
        ctx.gpr[18] = lo_b;
        ctx.gpr[19] = hi_b;
        ctx.gpr[4] = object;
        ctx.gpr[2] = method;
        ctx.gpr[3] = vtable;
        call_here(rt, ctx, method);
        const std::uint64_t call_result = (static_cast<std::uint64_t>(ctx.gpr[3]) << 32) | ctx.gpr[2];
        const std::uint64_t delta = ((static_cast<std::uint64_t>(hi_a) << 32) | lo_a) - call_result;
        const std::uint64_t sum = ((static_cast<std::uint64_t>(hi_b) << 32) | lo_b) + delta;
        const std::uint64_t rounded = sum + ((sum >> 63) != 0u ? 1u : 0u);
        const std::uint64_t half = static_cast<std::uint64_t>(static_cast<std::int64_t>(rounded) >> 1);
        put(rt, self + 0x920u, static_cast<u32>(half));
        put(rt, self + 0x924u, static_cast<u32>(half >> 32));
        ctx.gpr[3] = static_cast<u32>(half >> 32);
    }
    const u32 flag = load8(record + 0x20u);
    store8(self + 0xB9u, flag);
    ctx.gpr[2] = flag;
}
// Copies records of 0xAC bytes from a0 up to a1 (exclusive) into the array at a2. A record whose destination is 0 is skipped;
// otherwise 0xA4 bytes are copied, then the word 0x08CC3528 at +0xA4 and the source's word +0xA8 at +0xA8.
// Returns the destination pointer after the last record.
void func_08BAAAE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { const auto load_u = [&](std::uint32_t a) { std::uint32_t v = 0u; for (std::uint32_t i = 0u; i < 4u; ++i) v |= static_cast<std::uint32_t>(load8(a + i)) << (i * 8u); return v; }; const auto store_u = [&](std::uint32_t a, std::uint32_t v) { for (std::uint32_t i = 0u; i < 4u; ++i) store8(a + i, v >> (i * 8u)); }; G[8] = G[4]; G[11] = G[5]; G[9] = G[6]; if (G[4] != G[5]) { G[2] = 0x08CC0000u; G[12] = 0x08CC3528u; do { G[2] = G[8] | G[9]; if (G[9] != 0u) { G[2] &= 3u; G[7] = G[8]; G[6] = G[9]; G[10] = G[8] + 0xA0u; if (G[2] != 0u) { do { G[2] = load_u(G[7]); G[3] = load_u(G[7] + 4u); G[4] = load_u(G[7] + 8u); G[5] = load_u(G[7] + 0xCu); store_u(G[6], G[2]); G[7] += 0x10u; store_u(G[6] + 4u, G[3]); G[6] += 0x10u; store_u(G[6] - 8u, G[4]); store_u(G[6] - 4u, G[5]); } while (G[7] != G[10]); G[2] = load_u(G[7]); store_u(G[6], G[2]); } else { do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[6], G[2]); G[7] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[7] != G[10]); G[2] = word(rt, G[7]); put(rt, G[6], G[2]); } G[2] = word(rt, G[8] + 0xA8u); put(rt, G[9] + 0xA4u, G[12]); put(rt, G[9] + 0xA8u, G[2]); } G[8] += 0xACu; G[9] += 0xACu; } while (G[11] != G[8]); } G[2] = G[9]; } }
// Range move of 0x14-byte records: count = (word(a0+4) - a2) / 20 (signed). For each record, a1's gets the sub-call
// 0x08B957D8 on the record, 0x08BBECF0 on its +4 part, and the word +0x10 of the source. Then 0x08BBF3A8 gets the new
// end, the old end word and the frame scratch; a0+4 moves back by (a2 - a1) with its low two bits cleared. Returns a1.
void func_08BBF46C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[23]); G[2] = 0xCCCCCCCDu; put(rt, frame.at(0x28u), G[22]); G[23] = G[4] + 4u; G[22] = G[6]; put(rt, frame.at(0x24u), G[21]); G[21] = G[4]; put(rt, frame.at(0x20u), G[20]); G[20] = G[5]; put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = sra(G[3], 2); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[19] = ctx.lo; G[16] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[17] = G[6]; G[18] = 0u; do { G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B957D8u); G[4] = G[16] + 4u; G[5] = G[17] + 4u; call_here(rt, ctx, 0x08BBECF0u); G[3] = word(rt, G[17] + 0x10u); G[18] += 1u; G[17] += 0x14u; put(rt, G[16] + 0x10u, G[3]); G[16] += 0x14u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[16]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08BBF3A8u); G[3] = word(rt, G[21] + 4u); G[2] = G[22] - G[20]; G[2] &= ~3u; G[3] -= G[2]; put(rt, G[21] + 4u, G[3]); G[2] = G[20]; G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Range move of 0x1C-byte records, count = (word(a0+4) - a2) / 28 (signed). For each record: the word +0 is copied,
// then 0x08BDDFDC runs on the +4 parts and 0x08BDEC3C on the +0x10 parts. Then 0x08BDDCC8 gets the new end, the old end
// word and the frame scratch; a0+4 moves back by (a2 - a1) with its low two bits cleared. Returns a1.
void func_08BDEE7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[23]); G[2] = 0xB6DB6DB7u; put(rt, frame.at(0x28u), G[22]); G[23] = G[4] + 4u; G[22] = G[6]; put(rt, frame.at(0x24u), G[21]); G[21] = G[4]; put(rt, frame.at(0x20u), G[20]); G[20] = G[5]; put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = sra(G[3], 2); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[19] = ctx.lo; G[16] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[17] = G[6]; G[18] = 0u; do { G[2] = word(rt, G[17]); G[4] = G[16] + 4u; G[5] = G[17] + 4u; put(rt, G[16], G[2]); call_here(rt, ctx, 0x08BDDFDCu); G[18] += 1u; G[4] = G[16] + 0x10u; G[5] = G[17] + 0x10u; call_here(rt, ctx, 0x08BDEC3Cu); G[17] += 0x1Cu; G[16] += 0x1Cu; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[16]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08BDDCC8u); G[3] = word(rt, G[21] + 4u); G[2] = G[22] - G[20]; G[2] &= ~3u; G[3] -= G[2]; put(rt, G[21] + 4u, G[3]); G[2] = G[20]; G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Teardown of the object at a0: 0x08B344E0 on self+0x12C and 0x08B3EAE4 on self+0x154; virtual +0xA4 on self, and if that
// returned non-zero, virtual +0x40. A non-null self+0xB0 gets virtual +0xC and +0 calls, then 0x08B2CE7C on self+0xCC
// (self+0xB0 is then cleared). Then 0x08B41AF4(self, -1), 0x08B3EBFC(self+0x8DC), 0x08B2CE7C on self+0xCC when the
// word at +0x930 is non-null (then cleared), 0x08B404C8 and 0x08B3FF98 on self. Tail-jumps 0x08B3457C on self+0x12C.
void func_08B4211C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(4u), G[17]); G[17] = G[4] + 0x12Cu; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(8u), G[31]); G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0x154u; call_here(rt, ctx, 0x08B3EAE4u); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xA4u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[16]; if (G[2] != 0u) { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x40u); call_here(rt, ctx, G[3]); } G[2] = word(rt, G[16] + 0xB0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0xCu); call_here(rt, ctx, G[3]); G[4] = word(rt, G[16] + 0xB0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); call_here(rt, ctx, G[2]); G[5] = word(rt, G[16] + 0xB0u); G[4] = G[16] + 0xCCu; call_here(rt, ctx, 0x08B2CE7Cu); put(rt, G[16] + 0xB0u, 0u); } G[5] = 0xFFFFFFFFu; G[4] = G[16]; call_here(rt, ctx, 0x08B41AF4u); G[4] = G[16] + 0x8DCu; call_here(rt, ctx, 0x08B3EBFCu); G[2] = word(rt, G[16] + 0x930u); G[4] = G[16] + 0xCCu; G[5] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B2CE7Cu); put(rt, G[16] + 0x930u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08B404C8u); G[4] = G[16]; call_here(rt, ctx, 0x08B3FF98u); G[4] = G[17]; G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08B3457Cu); } }
// Appends a 0x20-byte block to the command list at 0x08D6CE00: first 0x08B59118 when the word +0x6C is set; then the
// block below +0x60 (its words 0 and +0x10 carry the list's +0x2C4 word, its floats come from the two arguments, the
// command words are built from the block address), and the list head at +0x5C advances by 0x10. Returns the old head.
void func_08B5A878(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 state = 0x08D6CE00u;
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    ctx.gpr[16] = state;
    ctx.gpr[17] = first;
    ctx.gpr[18] = second;
    const u32 pending = word(rt, state + 0x6Cu);
    if (pending != 0u) call_set(rt, ctx, 0x08B59118u, {state, pending});
    const u32 block = word(rt, state + 0x60u);
    const u32 t2 = word(rt, state + 0x2C4u);
    const u32 rec = block - 0x20u;
    const u32 mid = block - 0x10u;
    put(rt, state + 0x60u, rec);
    put(rt, rec, t2);
    put_float(rt, rec + 4u, float_at(rt, first));
    put(rt, rec + 0xCu, 0u);
    put_float(rt, rec + 8u, float_at(rt, first + 4u));
    put(rt, mid, t2);
    put_float(rt, mid + 4u, float_at(rt, second));
    put(rt, mid + 0xCu, 0u);
    put_float(rt, mid + 8u, float_at(rt, second + 4u));
    const u32 t0 = 0x10000000u | (((rec >> 24) & 0xFFu) << 16);
    const u32 a2 = 0x1200019Cu;
    const u32 a3 = 0x01000000u | (rec & 0xFFFFFFu);
    const u32 a0 = 0x04060002u;
    const u32 head = word(rt, state + 0x5Cu);
    put(rt, head, t0);
    put(rt, head + 4u, a3);
    put(rt, head + 8u, a2);
    put(rt, head + 0xCu, a0);
    put(rt, state + 0x5Cu, head + 0x10u);
    ctx.gpr[2] = head;
    ctx.gpr[3] = head + 0x10u;
    ctx.fpr[0] = float_at(rt, second);
    ctx.fpr[1] = float_at(rt, second + 4u);
}
// Element `index` of the vector at self+0xA8 (64-byte records; begin word +0xA8, end word +0xAC). Calls func_089D76A8(sp),
// func_089FA09C(sp+0x20) after storing 0x08CCFC90 at sp, then func_089FA09C(sp+0x30). With count = (end - begin) >> 6:
// index < count calls func_08BE5CB8(vector, begin + index*64, end, sp), otherwise func_08BE8700(vector, end, index - count, sp).
// Then func_089F9B74(sp+0x30) and func_089F9B74(sp+0x20) after storing 0x08CCFC90 at sp; returns func_089D6684(sp)'s v0.
void func_08BE8A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x54u}, {20u, 0x50u}, {16u, 0x40u}, {31u, 0x58u}, {19u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}});
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 vector = self + 0xA8u;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x089D76A8u);
    ctx.gpr[2] = 0x08CCFC90u;
    put(rt, frame.at(0u), ctx.gpr[2]);
    ctx.gpr[4] = frame.at(0x20u);
    call_here(rt, ctx, 0x089FA09Cu);
    ctx.gpr[4] = frame.at(0x30u);
    call_here(rt, ctx, 0x089FA09Cu);
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    const u32 count = sra(end - begin, 6);
    if (index < count) {
        call_set(rt, ctx, 0x08BE5CB8u, {vector, begin + (index << 6), end, frame.at(0u)});
    } else {
        call_set(rt, ctx, 0x08BE8700u, {vector, end, index - count, frame.at(0u)});
    }
    ctx.gpr[2] = 0x08CCFC90u;
    ctx.gpr[4] = frame.at(0x30u);
    put(rt, frame.at(0u), ctx.gpr[2]);
    call_here(rt, ctx, 0x089F9B74u);
    ctx.gpr[4] = frame.at(0x20u);
    call_here(rt, ctx, 0x089F9B74u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x089D6684u);
}
void func_08C19A58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(4u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[19]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x08A23C8Cu); G[3] = word(rt, frame.at(4u)); G[4] = sra(G[16], 1); G[16] &= 1u; G[8] = G[17]; G[5] = G[3] + G[4]; if (G[16] != 0u) { G[5] = G[3] + G[4]; G[2] = word(rt, G[5]); G[2] += G[17]; G[8] = word(rt, G[2]); } G[16] = frame.at(8u); G[4] = G[16]; G[17] = frame.at(0xCu); call_here(rt, ctx, G[8]); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(0xCu)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Argument-count gated (a2 < 2, signed) call sequence: 0x088297A8 on a stack slot, then 0x088294D0 on its word (0x08A5BB7C
// reports it when zero), 0x08A5B9EC on the slot. When the word at a3 is set: 0x08847008 on the other slot, 0x08846E50 on its
// word and 0x08A5B9EC again; then virtual +0x3C of the object at a3+4 (0x08A5BB7C reports a zero object), and finally
// 0x0885F844 with the stored results and that value. Returns the last call's v0.
// Returns at once when the signed a2 is below 2 (a2 becomes 1). Otherwise a2 = 0: func_088297A8(sp+4); the word at sp+4 is an
// object, which goes to func_088294D0 (func_08A5BB7C when null), and the v0 of that call is the item for func_0885F844.
// func_08A5B9EC(sp+4) follows. When *a3 is nonzero: func_08847008(sp, a3), the object at sp goes to func_08846E50 (its v0 is
// s2), then func_08A5B9EC(sp). Last, the object at a3+4 gets its vtable+0x3C method called, and func_0885F844(item, s2, result).
void func_0882B5AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {31u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    ctx.gpr[6] = static_cast<s32>(ctx.gpr[6]) < 2 ? 1u : 0u;
    ctx.gpr[17] = ctx.gpr[7];
    if (ctx.gpr[6] != 0u) return;
    const u32 s1 = ctx.gpr[17];
    const u32 probe = frame.at(4u);
    call_set(rt, ctx, 0x088297A8u, {probe});
    const u32 object = word(rt, probe);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 item = call_set(rt, ctx, 0x088294D0u, {object});
    call_set(rt, ctx, 0x08A5B9ECu, {probe});
    u32 s2 = 0u;
    if (word(rt, s1) != 0u) {
        call_set(rt, ctx, 0x08847008u, {frame.at(0u), s1});
        const u32 inner = word(rt, frame.at(0u));
        if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A30Cu});
        s2 = call_set(rt, ctx, 0x08846E50u, {inner});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    const u32 target = word(rt, s1 + 4u);
    if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    ctx.gpr[3] = word(rt, target);
    const u32 method = word(rt, ctx.gpr[3] + 0x3Cu);
    const u32 result = call_set(rt, ctx, method, {target});
    call_set(rt, ctx, 0x0885F844u, {item, s2, result});
}
// Gated virtual call: when a2 == 1, s4 = virtual +0x3C of the object at a3 (0x08A5BB7C reports a zero object). Then
// 0x088297A8 on a stack slot with a1; 0x08A5BB7C reports a zero word of the slot; 0x088294D0, 0x0885EDF8 and 0x088D7794
// chain their results; 0x08A97A6C gets the slot +4 and the chain result; 0x08A5BAD8 runs when a0 != slot +4; then
// 0x08A5B9EC on slot +4 and on the slot. Returns the last call's v0.
void func_0882F97C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); G[2] = 1u; put(rt, frame.at(0x20u), G[20]); G[20] = 0xFFFFFFFFu; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; put(rt, frame.at(0x18u), G[18]); G[18] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); G[17] = G[5]; put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); if (G[6] == G[2]) { G[16] = word(rt, G[7]); G[4] = 0x08C9A2B4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[20] = G[2]; } G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C9A2F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[2]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; G[5] = G[20]; call_here(rt, ctx, 0x088D7794u); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Runs func_088CB430(self, 0); unless it returns 0, param (a1) is null, or self+0xC / self+0x8 are zero, loops over four
// indexes: vtable+0x18 of param gives a record for the index, and vtable+0x5C of that record tests it. The first four
// positive records (counted) go to func_088CB360 and then func_088CCE44 with self+0xC and self+0x8. Returns the last v0.
void func_088CD208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}, {20u, 0x10u}, {19u, 0xCu}, {31u, 0x14u}});
    const u32 self = ctx.gpr[4];
    const u32 param = ctx.gpr[5];
    u32 v0 = call_set(rt, ctx, 0x088CB430u, {self, 0u});
    if (v0 != 0u && param != 0u) {
        v0 = word(rt, self + 0xCu);
        if (v0 != 0u) {
            v0 = word(rt, self + 0x8u);
            if (v0 != 0u) {
                u32 count = 0u;
                for (u32 i = 0u; i != 4u; ++i) {
                    const u32 method = word(rt, word(rt, param) + 0x18u);
                    const u32 record = call_set(rt, ctx, method, {param, i});
                    v0 = record;
                    if (record != 0u) {
                        v0 = call_set(rt, ctx, word(rt, word(rt, record) + 0x5Cu), {record});
                        if (v0 != 0u) {
                            const u32 index = count++;
                            if (static_cast<s32>(index) < 4) {
                                const u32 item = call_set(rt, ctx, 0x088CB360u, {index});
                                v0 = call_set(rt, ctx, 0x088CCE44u, {item, param, i, 6u, word(rt, self + 0xCu), word(rt, self + 0x8u)});
                            }
                        }
                    }
                }
            }
        }
    }
    ctx.gpr[2] = v0;
}
// Returns 0 unless index (a1) is non-negative and below func_088D9F80(self, index). Then func_088D1FBC(self+0x618, index, 0),
// record = word(self+0xC0) + index * 760, func_088DE24C(self, 1, 0). Its flag byte +0x2B4 is the result. A nonzero flag with
// word +4 equal to 1 first runs func_088D9C24(self, +0x90, +0x94) and stores its pair at +0x2D0 / +0x2D4 (clearing the flag);
// then func_088D9BBC(self, 0, 0) runs.
void func_088D6ECC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}, {18u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    if (static_cast<s32>(index) < 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_here(rt, ctx, 0x088D9F80u);
    if (static_cast<s32>(index) >= static_cast<s32>(ctx.gpr[2])) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, 0x088D1FBCu, {word(rt, self + 0x618u), index, 0u});
    const u32 record = word(rt, self + 0xC0u) + (((index << 7) - (index << 5) - index) << 3);
    call_set(rt, ctx, 0x088DE24Cu, {self, 1u, 0u});
    const u32 flag = load8(record + 0x2B4u) & 0xFFu;
    if (flag != 0u && word(rt, record + 4u) == 1u) {
        put(rt, record + 0x2C8u, 0u);
        ctx.gpr[4] = self;
        ctx.gpr[6] = word(rt, self + 0x90u);
        ctx.gpr[7] = word(rt, self + 0x94u);
        call_here(rt, ctx, 0x088D9C24u);
        put(rt, record + 0x2D0u, ctx.gpr[2]);
        put(rt, record + 0x2D4u, ctx.gpr[3]);
        store8(record + 0x2B4u, 0u);
    }
    call_set(rt, ctx, 0x088D9BBCu, {self, 0u, 0u});
    ctx.gpr[2] = flag;
}
void func_088AD680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x1Cu), G[19]); G[2] = 0x08CE0000u; G[19] = G[5]; put(rt, frame.at(0x10u), G[16]); G[5] = G[7]; G[16] = G[4]; G[4] = G[8]; put(rt, frame.at(0x18u), G[18]); G[18] = G[7]; put(rt, frame.at(0x14u), G[17]); G[17] = G[6]; put_float(rt, frame.at(0x38u), ctx.fpr[22]); put_float(rt, frame.at(0x34u), ctx.fpr[21]); G[1] = 0x3F800000u; ctx.fpr[21] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0x30u), ctx.fpr[20]); put(rt, frame.at(0x20u), G[31]); ctx.fpr[22] = float_at(rt, 0x08CDD108u); call_here(rt, ctx, 0x08B4ABECu); ctx.fpr[2] = float_at(rt, G[16] + 0x430u); ctx.fpr[1] = float_at(rt, G[16] + 0x42Cu); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[0]); ctx.fpr[2] = ctx.fpr[21] / ctx.fpr[2]; ctx.fpr[1] = ctx.fpr[21] / ctx.fpr[1]; ctx.fpr[12] = std::bit_cast<float>(0u); G[4] = G[17]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[2]); ctx.fpr[20] = ctx.fpr[1] + ctx.fpr[0]; { const bool zero = ctx.fpr[20] == ctx.fpr[12]; G[5] = G[18]; if (!zero) { call_here(rt, ctx, 0x08B4ABCCu); ctx.fpr[1] = ctx.fpr[22] + ctx.fpr[21]; ctx.fpr[1] = -ctx.fpr[1]; ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); ctx.fpr[12] = ctx.fpr[1] / ctx.fpr[20]; } } ctx.fpr[0] = float_at(rt, G[18] + 4u); ctx.fpr[1] = float_at(rt, G[18]); G[4] = frame.at(0u); put_float(rt, frame.at(4u), ctx.fpr[0]); put_float(rt, frame.at(0u), ctx.fpr[1]); call_here(rt, ctx, 0x08B4A560u); ctx.fpr[1] = float_at(rt, frame.at(4u)); ctx.fpr[0] = float_at(rt, frame.at(0u)); put_float(rt, G[19] + 4u, ctx.fpr[1]); put_float(rt, G[19], ctx.fpr[0]); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); ctx.fpr[22] = float_at(rt, frame.at(0x38u)); ctx.fpr[21] = float_at(rt, frame.at(0x34u)); ctx.fpr[20] = float_at(rt, frame.at(0x30u)); } } }
void func_088EB868(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(8u), G[18]); G[18] = 0u; put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[4] = word(rt, G[4] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x90u); G[17] = G[5]; call_here(rt, ctx, G[2]); G[2] ^= G[17]; G[4] = word(rt, G[16] + 0xACu); G[2] = G[2] == 0u ? 1u : 0u; store8(G[16] + 0x522u, G[2]); G[6] = 1u; G[7] = 0u; G[5] = 0x15u; call_here(rt, ctx, 0x088EF438u); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA0u); call_here(rt, ctx, G[2]); if (G[2] != 0u) { G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x84u); G[5] = sext(load16(G[16] + 0x558u), 16); call_here(rt, ctx, G[2]); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x84u); G[5] = sext(load16(G[16] + 0x55Cu), 16); call_here(rt, ctx, G[2]); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x58u); G[5] = word(rt, G[16] + 0xA8u); call_here(rt, ctx, G[2]); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x50u); G[5] = G[17]; call_here(rt, ctx, G[2]); if (G[2] != 0u) G[18] = word(rt, G[2] + 0x38u); call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; G[5] = G[18]; G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08B09FA0u); } }
// 0x0896B324 (a0 = the object whose word +0xD0 is the two-slot float vector, a1 = a source of two floats at +0 and +8; v0 = that word):
// the word +0xD0 must be set; 0x0896A35C(object, 0, sp, sp + 4) reads two limits into sp and sp + 4 and each slot is normalised: a positive
// limit divides the source's +0 and +8 floats by it into the vector's +0 / +8 (each slot by four), a zero or negative one stores 0 at the
// slot and 1.0 at its +8.
void func_0896B324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    ctx.gpr[6] = 0u;
    ctx.gpr[17] = source;
    ctx.gpr[7] = frame.at(0u);
    ctx.gpr[8] = frame.at(0x4u);
    ctx.gpr[16] = self;
    if (word(rt, self + 0xD0u) == 0u) return;
    call_set(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, frame.at(0u), frame.at(0x4u)});
    u32 target = word(rt, self + 0xD0u);
    for (u32 i = 0u; i != 2u; ++i) {
        const float limit = float_at(rt, frame.at(i * 4u));
        target = word(rt, self + 0xD0u);
        if (0.0f < limit) {
            put_float(rt, target + i * 4u, float_at(rt, source + i * 4u) / limit);
            target = word(rt, self + 0xD0u);
            put_float(rt, target + 0x8u + i * 4u, float_at(rt, source + 0x8u + i * 4u) / float_at(rt, frame.at(i * 4u)));
        } else {
            put_float(rt, target + i * 4u, 0.0f);
            target = word(rt, self + 0xD0u);
            put_float(rt, target + 0x8u + i * 4u, 1.0f);
        }
    }
    ctx.gpr[2] = target;
}
void func_089965F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[16]); G[6] = 0u; G[7] = frame.at(0u); put(rt, frame.at(0x34u), G[31]); G[8] = frame.at(4u); G[5] = 0u; G[2] = word(rt, G[4] + 0x130u); G[16] = G[4]; if (G[2] != 0u) { call_here(rt, ctx, 0x0896A35Cu); G[4] = word(rt, G[16] + 0x130u); put(rt, frame.at(0x20u), 0u); put(rt, frame.at(0x24u), 0u); put(rt, frame.at(0x28u), 0u); put(rt, frame.at(0x2Cu), 0u); call_here(rt, ctx, 0x08A008BCu); G[4] = frame.at(0x10u); if (static_cast<std::int32_t>(G[2]) > 0) { G[5] = word(rt, G[16] + 0x130u); call_here(rt, ctx, 0x08A00D00u); ctx.fpr[0] = float_at(rt, frame.at(0x10u)); ctx.fpr[1] = float_at(rt, frame.at(0x14u)); put_float(rt, frame.at(0x20u), ctx.fpr[0]); put_float(rt, frame.at(0x24u), ctx.fpr[1]); ctx.fpr[0] = float_at(rt, frame.at(0x18u)); ctx.fpr[1] = float_at(rt, frame.at(0x1Cu)); put_float(rt, frame.at(0x28u), ctx.fpr[0]); put_float(rt, frame.at(0x2Cu), ctx.fpr[1]); } else { ctx.fpr[0] = float_at(rt, frame.at(0u)); ctx.fpr[1] = float_at(rt, frame.at(4u)); put(rt, frame.at(0x20u), 0u); put_float(rt, frame.at(0x28u), ctx.fpr[0]); put_float(rt, frame.at(0x2Cu), ctx.fpr[1]); put(rt, frame.at(0x24u), 0u); } G[4] = word(rt, G[16] + 0x130u); G[5] = frame.at(0x20u); G[6] = frame.at(0x24u); G[7] = frame.at(0x28u); G[8] = frame.at(0x2Cu); call_here(rt, ctx, 0x0896A9C4u); ctx.fpr[0] = float_at(rt, frame.at(0x28u)); ctx.fpr[2] = float_at(rt, frame.at(0u)); ctx.fpr[1] = float_at(rt, frame.at(4u)); ctx.fpr[3] = float_at(rt, frame.at(0x24u)); ctx.fpr[2] = ctx.fpr[2] - ctx.fpr[0]; ctx.fpr[0] = float_at(rt, frame.at(0x2Cu)); ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[0]; ctx.fpr[0] = float_at(rt, frame.at(0x20u)); put_float(rt, G[16] + 0x138u, ctx.fpr[3]); put_float(rt, G[16] + 0x134u, ctx.fpr[0]); put_float(rt, G[16] + 0x148u, ctx.fpr[1]); put_float(rt, G[16] + 0x144u, ctx.fpr[2]); } G[16] = word(rt, frame.at(0x30u)); } } }
// Makes the 0x240-byte list at self+0x5C on first use (words +0x10 and +0xC point to block+4; +0x14, +0x4, +0x8 cleared).
// Then func_08A7BCC0(*param), func_08A6972C(sp+8, that), func_089FCC10(sp+0xC, param), func_08BFE9FC(list, sp+8); the
// byte of its v1 result goes to a stack temporary; then func_08A5B9EC(sp+0xC) and func_08A69D68(sp+8). Returns the last v0.
void func_089BB9DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x34u}});
    const u32 self = ctx.gpr[4];
    const u32 param = ctx.gpr[5];
    u32 list = word(rt, self + 0x5Cu);
    if (list == 0u) {
        const u32 block = call_set(rt, ctx, 0x08A5BC20u, {0x240u, 4u});
        put(rt, block + 0x10u, block + 4u);
        put(rt, block + 0x14u, 0u);
        put(rt, block + 4u, 0u);
        put(rt, block + 8u, 0u);
        put(rt, block + 0xCu, block + 4u);
        put(rt, self + 0x5Cu, block);
        list = block;
    }
    const u32 object = word(rt, param);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5CE4u});
    const u32 first = call_set(rt, ctx, 0x08A7BCC0u, {object});
    call_set(rt, ctx, 0x08A6972Cu, {frame.at(8u), first});
    call_set(rt, ctx, 0x089FCC10u, {frame.at(0xCu), param});
    call_set(rt, ctx, 0x08BFE9FCu, {list, frame.at(8u)});
    put(rt, frame.at(0x14u), ctx.gpr[3]);
    const u32 low_byte = load8(frame.at(0x14u));
    const u32 result = ctx.gpr[2];
    put(rt, frame.at(0u), result);
    store8(frame.at(4u), low_byte);
    put(rt, frame.at(0x10u), result);
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    call_set(rt, ctx, 0x08A69D68u, {frame.at(8u)});
}
void func_089ECD64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[2] = 0x08CCFA30u; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = G[4] + 0x14u; put(rt, frame.at(0x18u), G[18]); put(rt, G[4], G[2]); call_here(rt, ctx, 0x089EC798u); G[6] = frame.at(2u); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[17] + 0x14u); call_here(rt, ctx, 0x08C0A850u); G[2] = word(rt, G[17] + 0x14u); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17] + 0x10u; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[17] + 8u); G[2] = 0x08D70000u; G[18] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[17] + 4u); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[18] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08AC683C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0xCu), G[19]); G[19] = 0x08D00000u; put(rt, frame.at(0x10u), G[20]); G[20] = G[6] & 0xFFu; put(rt, frame.at(8u), G[18]); G[18] = G[4]; G[4] = 0x08CFFCCCu; put(rt, frame.at(4u), G[17]); G[17] = G[5]; put_float(rt, frame.at(0x24u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[13]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0u), G[16]); if (G[5] == 0u) goto none; G[16] = 0u; call_here(rt, ctx, 0x08B344E0u); G[4] = 0x08CFFCF4u; G[2] = word(rt, G[4] + 0x18u); G[5] = 0u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B2B7D8u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08AC6658u); } G[4] = 0x08CFFCCCu; call_here(rt, ctx, 0x08B3457Cu); G[5] = G[17]; G[6] = 0x3FFu; G[4] = G[16] + 0x5Cu; if (G[16] == 0u) goto none; put(rt, G[16], G[18]); call_here(rt, ctx, 0x08B7C830u); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; call_here(rt, ctx, 0x08AC4E60u); put_float(rt, G[16] + 0x2598u, ctx.fpr[21]); G[4] = G[16]; store8(G[16] + 0x25B0u, G[20]); call_here(rt, ctx, 0x08AC67B0u); G[2] = G[16]; goto done; none: G[2] = 0u; done: G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); ctx.fpr[21] = float_at(rt, frame.at(0x24u)); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } } }
// Adds f12 to the float at +0xE4 and f13 to +0xE8, each only while its flag byte (+0xF8 / +0xF9) is zero. Calls func_08B344E0(0x08CF4A2C)
// and func_089A8A78(self, &E4, &E8). While a flag is zero, E4 / E8 are copied into the record at +0x74 / +0x80. Byte +0xFA is 1
// unless both flags are zero. Then a0 = 0x08CF4A2C and a tail jump to 0x08B3457C.
void func_089AAA94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}, {53u, 0x14u}, {52u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const float dx = ctx.fpr[12];
    const float dy = ctx.fpr[13];
    call_set(rt, ctx, 0x08B344E0u, {0x08CF4A2Cu});
    if (load8(self + 0xF8u) == 0u) put_float(rt, self + 0xE4u, float_at(rt, self + 0xE4u) + dx);
    if (load8(self + 0xF9u) == 0u) put_float(rt, self + 0xE8u, float_at(rt, self + 0xE8u) + dy);
    call_set(rt, ctx, 0x089A8A78u, {self, self + 0xE4u, self + 0xE8u});
    if (load8(self + 0xF8u) == 0u) {
        put(rt, self + 0x74u, 0u);
        put_float(rt, self + 0x7Cu, float_at(rt, self + 0xE4u));
        put(rt, self + 0x78u, 0u);
    }
    if (load8(self + 0xF9u) == 0u) {
        put(rt, self + 0x80u, 0u);
        put_float(rt, self + 0x88u, float_at(rt, self + 0xE8u));
        put(rt, self + 0x84u, 0u);
    }
    const u32 flag = (load8(self + 0xF8u) != 0u || load8(self + 0xF9u) != 0u) ? 1u : 0u;
    store8(self + 0xFAu, flag);
    ctx.gpr[4] = 0x08CF4A2Cu;
    jump(ctx, 0x08B3457Cu);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_239
} // namespace gt::game

#define HOT239(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_239::name, gt::ReturnKind::kind)
HOT239(0x08B40C48u, func_08B40C48, Word);
// HOT239(0x08BAAAE0u, func_08BAAAE0, Word);  // no comparable synthetic case yet
// HOT239(0x08BBF46Cu, func_08BBF46C, Word);  // no comparable synthetic case yet
// HOT239(0x08BDEE7Cu, func_08BDEE7C, Word);  // no comparable synthetic case yet
// HOT239(0x08B4211Cu, func_08B4211C, Word);  // no comparable synthetic case yet
HOT239(0x08B5A878u, func_08B5A878, Word);
HOT239(0x08BE8A4Cu, func_08BE8A4C, Word);
// HOT239(0x08C19A58u, func_08C19A58, Word);  // no comparable synthetic case yet
HOT239(0x0882B5ACu, func_0882B5AC, Word);
// HOT239(0x0882F97Cu, func_0882F97C, Word);  // no comparable synthetic case yet
HOT239(0x088CD208u, func_088CD208, Word);
HOT239(0x088D6ECCu, func_088D6ECC, Word);
HOT239(0x088AD680u, func_088AD680, Word);
// HOT239(0x088EB868u, func_088EB868, Word);  // no comparable synthetic case yet
HOT239(0x0896B324u, func_0896B324, Word);
HOT239(0x089965F0u, func_089965F0, Word);
HOT239(0x089BB9DCu, func_089BB9DC, Word);
// HOT239(0x089ECD64u, func_089ECD64, Word);  // no comparable synthetic case yet
HOT239(0x08AC683Cu, func_08AC683C, Word);
HOT239(0x089AAA94u, func_089AAA94, Word);
