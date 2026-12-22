// Hot batch 277: sixty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a corner quad from four axes, a bounded per-entry fit, a constructor over a temporary, a binary
// search over strings, a filtered list collect, a size-class lookup, a quaternion product and a retried draw).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_277 {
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

// 0x0895469C (a0 = the object; +0x8 points at a float pair, +0xC at a table of float pairs): four steps, i = 0..3. Each calls
// 0x08955300(object, i) for a destination, stores two floats there (the object's +0x28/+0x2C scaled by the table entry at
// (i >> 1) * 4 + table + 0x28, negated for even i), then adds (i < 2) or subtracts the object's +0x1C/+0x20 products with the
// entry's +0x10 float. v0 = table + 4 at the end, f0 / f1 = the last destination's pair.
void func_0895469C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); auto &F = ctx.fpr; put(rt, frame.at(0x10u), G[20]); G[20] = 4u; put(rt, frame.at(8u), G[18]); G[18] = G[4]; put(rt, frame.at(0u), G[16]); G[16] = 0u; put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(4u), G[17]); G[17] = word(rt, G[4] + 8u); G[19] = word(rt, G[4] + 0xCu); G[5] = G[16]; do { G[4] = G[18]; call_here(rt, ctx, 0x08955300u); G[4] = G[2]; G[2] = sra(G[16], 1); G[5] = G[2] << 2; G[3] = G[5] + G[19]; F[2] = float_at(rt, G[3] + 0x28u); F[0] = float_at(rt, G[17] + 0x28u); F[1] = float_at(rt, G[17] + 0x2Cu); G[2] = G[16] & 1u; F[0] = F[0] * F[2]; F[1] = F[2] * F[1]; if (G[2] == 0u) { F[0] = -F[0]; F[1] = -F[1]; } put_float(rt, G[4], F[0]); put_float(rt, G[4] + 4u, F[1]); G[2] = G[5] + G[19]; F[0] = float_at(rt, G[2] + 0x10u); F[2] = float_at(rt, G[17] + 0x1Cu); F[1] = float_at(rt, G[17] + 0x20u); G[3] = static_cast<std::int32_t>(G[16]) < 2 ? 1u : 0u; F[2] = F[2] * F[0]; F[3] = F[0] * F[1]; F[0] = float_at(rt, G[4]); F[1] = float_at(rt, G[4] + 4u); if (G[3] != 0u) { F[0] = F[2] + F[0]; F[1] = F[3] + F[1]; } else { F[0] = F[0] - F[2]; F[1] = F[1] - F[3]; } put_float(rt, G[4], F[0]); put_float(rt, G[4] + 4u, F[1]); G[16] += 1u; G[5] = G[16]; } while (G[16] != G[20]); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
void func_089D9A84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); auto &F = ctx.fpr; put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(4u), G[17]); G[17] = 0u; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(8u), G[18]); put_float(rt, frame.at(0x20u), F[20]); put(rt, G[4] + 0x94u, 0u); call_here(rt, ctx, 0x089D83F4u); G[3] = word(rt, G[16]); put_float(rt, G[16] + 0x98u, F[0]); G[2] = word(rt, G[3] + 0x1C8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[19] = G[2]; put(rt, G[16] + 0xA4u, 0u); bool reload = true; if (static_cast<std::int32_t>(G[2]) > 0) { while (true) { F[20] = float_at(rt, G[16] + 0x98u); G[3] = word(rt, G[16]); G[2] = load8(G[16] + 0x8Cu); put_float(rt, G[16] + 0x94u, F[20]); G[4] = G[16]; G[5] = G[17]; G[18] = word(rt, G[3] + 0x1D4u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[5] = G[2] - 1u; } G[4] = G[16]; call_here(rt, ctx, G[18]); F[0] = float_at(rt, G[2] + 0xCu); F[1] = float_at(rt, G[2] + 0x10u); F[2] = float_at(rt, G[2] + 0x14u); F[3] = float_at(rt, G[16] + 0x90u); F[0] = F[0] + F[1]; F[0] = F[0] + F[2]; F[0] = F[20] + F[0]; const bool over = F[3] < F[0]; put_float(rt, G[16] + 0x98u, F[0]); if (over) break; G[17] = word(rt, G[16] + 0xA4u); G[17] += 1u; G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; put(rt, G[16] + 0xA4u, G[17]); if (G[2] == 0u) { reload = false; break; } } } if (reload) G[17] = word(rt, G[16] + 0xA4u); if (G[19] == G[17]) { G[2] = G[17] - 1u; put(rt, G[16] + 0xA4u, G[2]); } G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); F[20] = float_at(rt, frame.at(0x20u)); } } }
// 0x089F967C (a0 = the object): builds the object — 0x089D8E2C(object) first, then its vtable at +0, 0x08CC7E24 at +0x38 and the three words at +0xA8 /
// +0xAC / +0xB0 zeroed. 0x08A5BC20(0, 4) makes a block that is stored at all three (+0xA8, +0xAC and +0xB0). 0x089D76A8(sp + 4) fills a frame block whose
// following word is 0x08CCFC90, 0x089FA09C(sp + 0x24) and 0x089FA09C(sp + 0x34) fill two more, and 0x08BE834C(block, 0, sp + 4, sp) combines them. Then
// 0x089F9B74(sp + 0x34) and 0x089F9B74(sp + 0x24) run (each with sp + 4 = 0x08CCFC90 again), 0x089D6684(sp + 4) releases the block, the object's +0xAC word
// takes the block again and +0xB4 is zeroed. v0 = the object's word +0xA8.
void func_089F967C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x70u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x6Cu}, {22u, 0x68u}, {21u, 0x64u}, {20u, 0x60u}, {19u, 0x5Cu}, {18u, 0x58u}, {17u, 0x54u}, {16u, 0x50u}});
    const u32 block_a = frame.at(0x24u), block_b = frame.at(0x34u), block_c = frame.at(0x4u);
    ctx.gpr[22] = block_a;
    ctx.gpr[21] = block_b;
    ctx.gpr[20] = block_c;
    ctx.gpr[18] = self;
    const u32 inner = self + 0xA8u;
    ctx.gpr[19] = inner;
    ctx.gpr[17] = 0x08CCFC90u;
    call_set(rt, ctx, 0x089D8E2Cu, {self});
    put(rt, self, 0x08CC7C38u);
    put(rt, self + 0x38u, 0x08CC7E24u);
    put(rt, inner, 0u);
    put(rt, inner + 0x4u, 0u);
    put(rt, inner + 0x8u, 0u);
    const u32 made = call_set(rt, ctx, 0x08A5BC20u, {0u, 4u});
    put(rt, inner, made);
    ctx.gpr[16] = made;
    put(rt, inner + 0x4u, made);
    put(rt, inner + 0x8u, made);
    call_set(rt, ctx, 0x089D76A8u, {block_c});
    put(rt, frame.at(0x4u), ctx.gpr[17]);
    call_set(rt, ctx, 0x089FA09Cu, {block_a});
    call_set(rt, ctx, 0x089FA09Cu, {block_b});
    call_set(rt, ctx, 0x08BE834Cu, {made, 0u, block_c, frame.at(0x0u)});
    put(rt, frame.at(0x4u), ctx.gpr[17]);
    call_set(rt, ctx, 0x089F9B74u, {block_b});
    call_set(rt, ctx, 0x089F9B74u, {block_a});
    call_set(rt, ctx, 0x089D6684u, {block_c});
    put(rt, inner + 0x4u, word(rt, self + 0xA8u));
    put(rt, self + 0xB4u, 0u);
    ctx.gpr[2] = word(rt, self + 0xA8u);
}
// Binary search over the table at a0 (+0 base, +4 a word, +8 count, +0xC the entries, +0x10 a result word). Each probe is
// 0x08B35FD8(base + entry, a1) (a zero entry probes 0x08C90E14). An exact match (probe 0) stores the index at a2 and returns
// word(+0x10). Otherwise it returns 0 and, when word(+4) >= 0 and *a3 < 0, stores word(+4) at a3.
void func_08ADD6FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{30u, 0x20u}, {23u, 0x1Cu}, {21u, 0x14u}, {19u, 0xCu}, {31u, 0x24u}, {22u, 0x18u}, {20u, 0x10u}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 base = word(rt, object);
    ctx.gpr[30] = ctx.gpr[6];
    ctx.gpr[23] = ctx.gpr[7];
    ctx.gpr[21] = ctx.gpr[5];
    ctx.gpr[19] = object;
    ctx.gpr[20] = base;
    u32 result = 0u;
    if (base != 0u) {
        u32 lo = 0u;
        u32 hi = word(rt, object + 8u) - 1u;
        bool found = false;
        if (static_cast<s32>(hi) >= 0) {
            ctx.gpr[22] = 0x08C90E14u;
            while (true) {
                const u32 mid = lo + sra(hi - lo, 1);
                const u32 table = word(rt, object + 0xCu);
                const u32 entry = word(rt, table + (mid << 2));
                ctx.gpr[3] = entry;
                ctx.gpr[16] = mid;
                ctx.gpr[17] = hi;
                ctx.gpr[18] = lo;
                ctx.gpr[5] = ctx.gpr[21];
                ctx.gpr[4] = entry == 0u ? ctx.gpr[22] : base + entry;
                call_here(rt, ctx, 0x08B35FD8u);
                const s32 order = static_cast<s32>(ctx.gpr[2]);
                if (order == 0) {
                    put(rt, ctx.gpr[30], mid);
                    found = true;
                    break;
                }
                if (order > 0) hi = mid - 1u;
                else lo = mid + 1u;
                ctx.gpr[3] = hi - lo;
                if (static_cast<s32>(hi) < static_cast<s32>(lo)) break;
            }
        }
        if (found) {
            result = word(rt, object + 0x10u);
        } else {
            const u32 tail = word(rt, object + 4u);
            ctx.gpr[4] = tail;
            if (static_cast<s32>(tail) >= 0 && static_cast<s32>(word(rt, ctx.gpr[23])) < 0) put(rt, ctx.gpr[23], tail);
        }
    }
    ctx.gpr[2] = result;
}
// 0x08ADE3A8 (a0 = output array, a1 = argument, a2 = flag): walks the list that starts at the global 0x08D4067C (skipped when
// its +8 is negative) through +4, and for each node whose +0x8B has bit 1 clear (and, when a2 == 0, whose signed byte +0xE9
// is <= 0) with a nonzero +0x94, calls the selector (0x08AD8AF0 or 0x08AD8A84, by 0x08AD8BD0(a1) != 0) with (a1, +0x94);
// a nonzero result stores the node in the output array. v0 = the number of stored nodes.
void func_08ADE3A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 flag = ctx.gpr[6];
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0u}});
    const u32 selector = call_set(rt, ctx, 0x08AD8BD0u, {arg}) != 0u ? 0x08AD8AF0u : 0x08AD8A84u;
    const u32 head = word(rt, 0x08D4067Cu);
    u32 node = static_cast<s32>(word(rt, head + 0x8u)) < 0 ? 0u : head;
    u32 count = 0u;
    u32 dest = out;
    if (node != 0u) {
        do {
            if ((load8(node + 0x8Bu) & 2u) == 0u) {
                bool test = true;
                if (flag == 0u) test = static_cast<s32>(sext(load8(node + 0xE9u), 8)) <= 0;
                if (test) {
                    const u32 hook = word(rt, node + 0x94u);
                    if (hook != 0u && call_set(rt, ctx, selector, {arg, hook}) != 0u) {
                        put(rt, dest, node);
                        dest += 4u;
                        count += 1u;
                    }
                }
            }
            const u32 next = word(rt, node + 0x4u);
            node = static_cast<s32>(word(rt, next + 0x8u)) < 0 ? 0u : next;
        } while (node != 0u);
    }
    ctx.gpr[2] = count;
}
// Reads a record (a1; halfword +2 = size, entries from +4) and sets up a count: size - 8, or for size >= 16 and size - 16 < 0x38
// the unsigned quotient (size - 16) / 7 (multiply by 0x24924925), 0 otherwise. Two calls on a scratch buffer at sp (0x08B21894,
// then 0x08B217A0 with a0 = sp), a byte 0x4B at sp+4, 0x08B217AC when count != 0, then 0x08B215B8(a0, count, a1 + 4, sp, 0). v0 = a0.
void func_08B3A480(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x44u}, {20u, 0x40u}, {19u, 0x3Cu}, {17u, 0x34u}, {31u, 0x48u}, {18u, 0x38u}, {16u, 0x30u}});
    const u32 destination = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    ctx.gpr[21] = record + 4u;
    ctx.gpr[20] = destination;
    ctx.gpr[4] = record;
    const u32 size = load16(record + 2u);
    ctx.gpr[18] = size;
    const u32 tail = size - 0x10u;
    const u32 in_range = tail < 0x38u ? 1u : 0u;
    ctx.gpr[5] = in_range;
    u32 count = size - 8u;
    if (count >= 8u) {
        count = 0u;
        if (in_range != 0u) {
            const std::uint64_t product = static_cast<std::uint64_t>(tail) * 0x24924925u;
            const u32 high = static_cast<u32>(product >> 32);
            ctx.lo = static_cast<u32>(product);
            ctx.hi = high;
            count = (high + ((tail - high) >> 1)) >> 2;
        }
    }
    ctx.gpr[17] = count;
    ctx.gpr[19] = count;
    call_here(rt, ctx, 0x08B21894u);
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[16] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B217A0u);
    ctx.gpr[7] = in_range != 0u ? 0x96u : 0u;
    ctx.gpr[5] = ctx.gpr[16];
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[6] = 0x4Bu;
    ctx.gpr[8] = 0u;
    store8(frame.at(4u), 0x4Bu);
    if (count != 0u) call_here(rt, ctx, 0x08B217ACu);
    ctx.gpr[5] = count;
    ctx.gpr[6] = ctx.gpr[21];
    ctx.gpr[4] = ctx.gpr[20];
    ctx.gpr[7] = frame.at(0u);
    ctx.gpr[8] = 0u;
    call_here(rt, ctx, 0x08B215B8u);
    ctx.gpr[2] = destination;
}
// 0x08B4B6B0 (a0 = out, a1 = A, a2 = B; four floats each at +0/+4/+8/+C): the quaternion product out = A * B, component
// by component (x, y, z, w). Every component rereads its inputs, as the asm does, so an out that aliases A or B behaves the same.
void func_08B4B6B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a = ctx.gpr[5];
    const u32 b = ctx.gpr[6];
    const auto fa = [&](u32 k) { return float_at(rt, a + k); };
    const auto fb = [&](u32 k) { return float_at(rt, b + k); };
    put_float(rt, out, ((fb(0xCu) * fa(0x0u) + fa(0xCu) * fb(0x0u)) - fb(0x4u) * fa(0x8u)) + fa(0x4u) * fb(0x8u));
    put_float(rt, out + 0x4u, ((fb(0xCu) * fa(0x4u) + fa(0xCu) * fb(0x4u)) + fb(0x0u) * fa(0x8u)) - fa(0x0u) * fb(0x8u));
    put_float(rt, out + 0x8u, ((fa(0x0u) * fb(0x4u) - fb(0x0u) * fa(0x4u)) + fb(0xCu) * fa(0x8u)) + fa(0xCu) * fb(0x8u));
    put_float(rt, out + 0xCu, ((fa(0xCu) * fb(0xCu) - fa(0x0u) * fb(0x0u)) - fa(0x4u) * fb(0x4u)) - fa(0x8u) * fb(0x8u));
}
// 0x08C44434 (a0 = the object, a1, a2 = index, a3, t0, t1): returns 0 when index is not below the object's halfword +0x10, or
// when the entry at object +0x30 + index * 48 has no word at +0x18. Otherwise the entry's flags (+0x13, and +0x28 of the
// object's +0x68 word when a3 is 0) pick a gate: 0x08B543B4 or 0x08B542AC must pass unless the flags allow the call directly. Then
// 0x08C437F8(object, a1, index, a3, sp, t1) runs until it returns 0, and v0 = 1.
void func_08C44434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 object = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    if (!(index < load16(object + 0x10u))) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 entry = word(rt, object + 0x30u) + ((index << 6) - (index << 4));
    const u32 link = word(rt, entry + 0x18u);
    put(rt, frame.at(0u), link);
    if (link == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 s1 = a3 == 0u ? word(rt, object + 0x68u) : a3;
    const u32 kind = load8(entry + 0x13u);
    const u32 entry14 = word(rt, entry + 0x14u);
    if (kind != 0u) {
        const u32 flags = word(rt, s1 + 0x28u);
        if ((flags & 1u) == 0u) {
            if ((flags & 2u) == 0u) {
                if (call_set(rt, ctx, 0x08B543B4u, {kind, entry14}) == 0u) {
                    ctx.gpr[2] = 0u;
                    return;
                }
            } else if (call_set(rt, ctx, 0x08B542ACu, {kind, entry14}) == 0u) {
                ctx.gpr[2] = 0u;
                return;
            }
        }
    }
    u32 r = 0u;
    do {
        r = call_set(rt, ctx, 0x08C437F8u, {object, a1, index, s1, frame.at(0u), t0});
    } while (r != 0u);
    ctx.gpr[2] = 1u;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_277
} // namespace gt::game

#define HOT277(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_277::name, gt::ReturnKind::kind)
HOT277(0x0895469Cu, func_0895469C, Word);
// HOT277(0x089D9A84u, func_089D9A84, Word);  // no comparable synthetic case yet
HOT277(0x089F967Cu, func_089F967C, Word);
HOT277(0x08ADD6FCu, func_08ADD6FC, Word);
HOT277(0x08ADE3A8u, func_08ADE3A8, Word);
HOT277(0x08B3A480u, func_08B3A480, Word);
HOT277(0x08B4B6B0u, func_08B4B6B0, Word);
HOT277(0x08C44434u, func_08C44434, Word);
