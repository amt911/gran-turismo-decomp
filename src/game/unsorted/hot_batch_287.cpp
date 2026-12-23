// Hot batch 287: seventy-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a rolling average, curve coefficients, a capped speed and registration tables).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_287 {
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

// 0x08896228 (a0 = the object): when its word +0x6C is set and its virtual +0x24 returns non-zero, copies the 32 bytes that
// 0x08892BB10 gives for word +0x6C into a frame buffer, runs 0x0892B538 and 0x0892B4B0 on the object +0x100 with that buffer,
// and returns 1 only when 0x0892B538 returned non-zero and the buffer's halfwords +8 and +0xA are both <= 0 (else 0).
void func_08896228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}});
    put(rt, frame.at(0x24u), ctx.gpr[31]);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    u32 result = 0u;
    if (word(rt, self + 0x6Cu) != 0u) {
        const u32 vtable = word(rt, self);
        ctx.gpr[3] = vtable;
        call_here(rt, ctx, word(rt, vtable + 0x24u));
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = word(rt, self + 0x6Cu);
            call_here(rt, ctx, 0x0892BB10u);
            const u32 source = ctx.gpr[2];
            const u32 buffer = frame.at(0u);
            // The 32-byte copy: halfword steps when the source is not word-aligned, word steps otherwise; each step loads before it stores.
            if ((source & 3u) != 0u) {
                for (u32 offset = 0u; offset < 0x20u; offset += 8u) {
                    const auto h0 = load16(source + offset);
                    const auto h1 = load16(source + offset + 2u);
                    const auto h2 = load16(source + offset + 4u);
                    const auto h3 = load16(source + offset + 6u);
                    store16(buffer + offset, h0);
                    store16(buffer + offset + 2u, h1);
                    store16(buffer + offset + 4u, h2);
                    store16(buffer + offset + 6u, h3);
                }
            } else {
                for (u32 offset = 0u; offset < 0x20u; offset += 0x10u) {
                    const u32 w0 = word(rt, source + offset);
                    const u32 w1 = word(rt, source + offset + 4u);
                    const u32 w2 = word(rt, source + offset + 8u);
                    const u32 w3 = word(rt, source + offset + 0xCu);
                    put(rt, buffer + offset, w0);
                    put(rt, buffer + offset + 4u, w1);
                    put(rt, buffer + offset + 8u, w2);
                    put(rt, buffer + offset + 0xCu, w3);
                }
            }
            const u32 next = self + 0x100u;
            ctx.gpr[16] = next;
            ctx.gpr[4] = next;
            ctx.gpr[5] = buffer;
            call_here(rt, ctx, 0x0892B538u);
            const bool found = ctx.gpr[2] != 0u;
            ctx.gpr[4] = next;
            ctx.gpr[5] = buffer;
            call_here(rt, ctx, 0x0892B4B0u);
            if (found) {
                const s32 first = static_cast<s32>(sext(load16(buffer + 8u), 16));
                if (first <= 0) {
                    const s32 second = static_cast<s32>(sext(load16(buffer + 0xAu), 16));
                    result = second > 0 ? 0u : 1u;
                }
            }
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// 0x08941784 (a0, a1, a2 = three float outputs; f12 = c, f13 = a, f14 = d, f15 = b): the outputs are zeroed (a2, a1, a0 in that order),
// then when a, b, c and d are non-zero, d > c, b > a, A = a*d - b*c > 0 and N = d*a*a - c*b*b <= 0, it writes
// a2 = H(q), a0 = -(p*p)/q and a1 = -H(q) * H(p*p/q), where p = N/(2A), q = a*b*(b-a)/A, and H is the float helper 0x08B49D7C (f12 in, f0 out).
void func_08941784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {52u, 0x10u}, {53u, 0x14u}});
    put(rt, frame.at(0xCu), ctx.gpr[31]);
    const u32 out0 = ctx.gpr[4];
    const u32 out1 = ctx.gpr[5];
    const u32 out2 = ctx.gpr[6];
    ctx.gpr[17] = out0;
    ctx.gpr[18] = out1;
    ctx.gpr[16] = out2;
    ctx.fpr[2] = 0.0f;
    put_float(rt, out2, 0.0f);
    put_float(rt, out1, 0.0f);
    put_float(rt, out0, 0.0f);
    const float c = ctx.fpr[12];
    const float a = ctx.fpr[13];
    const float d = ctx.fpr[14];
    const float b = ctx.fpr[15];
    do {
        if (a == 0.0f || b == 0.0f || c == 0.0f || d == 0.0f) break;
        if (d <= c) break;
        if (b <= a) break;
        const float determinant = a * d - b * c;
        if (determinant <= 0.0f) break;
        const float numerator = d * (a * a) - c * (b * b);
        if (0.0f < numerator) break;
        const float twice = determinant + determinant;
        const float p = numerator / twice;
        const float q = (a * b) * (b - a) / determinant;
        const float p2 = p * p;
        ctx.fpr[12] = q;
        ctx.fpr[21] = -p2;
        call_here(rt, ctx, 0x08B49D7Cu);
        const float h_q = ctx.fpr[0];
        put_float(rt, out2, h_q);
        const float first_out = (-p2) / q;
        put_float(rt, out0, first_out);
        ctx.fpr[12] = -first_out;
        call_here(rt, ctx, 0x08B49D7Cu);
        put_float(rt, out1, (-h_q) * ctx.fpr[0]);
    } while (false);
}
// 0x089481FC (a0 = the object; returns a float in f0). part = word +8, ref = word +0xC. magnitude = |part+0x6C4 * H1 / ref+0x18 * part+0x6C4|,
// with H1 = 0x08B49F68 (f12 in, f0 out). flag = 1 when part+0x520 > 0; 0x08955300(object, flag) and then 0x0894268C(ref, flag) give the
// target object (the second takes a2 = byte +0xE9 of the first's result). bound = |2 * H3(|1.5 * part+0x520|, target+0x6C) * float(target)|,
// H3 = 0x089467AC. The result is min(magnitude, bound), negated when part+0x520 < 0.
void func_089481FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {19u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}, {52u, 0x20u}, {53u, 0x24u}});
    put(rt, frame.at(0x10u), ctx.gpr[31]);
    const u32 object = ctx.gpr[4];
    ctx.gpr[17] = object;
    ctx.fpr[21] = 0.0f;
    const u32 part = word(rt, object + 8u);
    const u32 ref = word(rt, object + 0xCu);
    ctx.gpr[18] = part;
    ctx.gpr[19] = ref;
    ctx.fpr[12] = float_at(rt, part + 0x520u);
    const float part_6c4 = float_at(rt, part + 0x6C4u);
    call_here(rt, ctx, 0x08B49F68u);
    float magnitude = part_6c4 * ctx.fpr[0];
    magnitude = magnitude / float_at(rt, ref + 0x18u);
    magnitude = magnitude * part_6c4;
    if (magnitude < 0.0f) magnitude = -magnitude;
    const float part_520 = float_at(rt, part + 0x520u);
    const u32 flag = 0.0f < part_520 ? 1u : 0u;
    ctx.gpr[16] = flag;
    ctx.gpr[5] = flag;
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08955300u);
    ctx.gpr[6] = load8(ctx.gpr[2] + 0xE9u);
    ctx.gpr[5] = flag;
    ctx.gpr[4] = ref;
    call_here(rt, ctx, 0x0894268Cu);
    const u32 target = ctx.gpr[2];
    ctx.gpr[16] = target;
    float scaled = float_at(rt, part + 0x520u) * 1.5f;
    ctx.gpr[1] = 0x3FC00000u;
    if (scaled < 0.0f) scaled = -scaled;
    ctx.fpr[12] = scaled;
    ctx.gpr[4] = target + 0x6Cu;
    call_here(rt, ctx, 0x089467ACu);
    float bound = ctx.fpr[0] * float_at(rt, target);
    bound = bound + bound;
    if (bound < 0.0f) bound = -bound;
    if (bound < magnitude) magnitude = bound;
    if (float_at(rt, part + 0x520u) < 0.0f) magnitude = -magnitude;
    ctx.fpr[0] = magnitude;
}
// 0x0897F34C (a0 = this, a1 = an object whose vtable word -0xC is a tag): when the tag is non-zero, 0x08BEEED0 runs on a frame text
// (sp+8), this is passed to 0x089BD4DC and that result to 0x08968668 (this+0x1E0, sp+2) ... a text is taken from sp+4 when that
// returns non-zero (0x08B85EB8, 0x0897F1D8). Then the two frame slots (sp+4 or the arg, then sp+8) are released: a slot's node
// is the pointer -0xC, and unless it is the list sentinel 0x08D74FD0, 0x08B60804(pointer-4, -1) is called and, when it is <= 0,
// 0x08B8542C(node, out) follows. The sentinel is also what keeps the walk from releasing the list head.
void func_0897F34C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {19u, 0x1Cu}});
    put(rt, frame.at(0x20u), ctx.gpr[31]);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 buffer = frame.at(0x8u);
    const u32 sentinel = 0x08D74FD0u;
    ctx.gpr[16] = self;
    ctx.gpr[17] = arg;
    ctx.gpr[18] = buffer;
    ctx.gpr[4] = buffer;
    ctx.gpr[6] = arg;
    const u32 vtable = word(rt, arg);
    ctx.gpr[2] = vtable;
    ctx.gpr[5] = 0x08CA369Cu;
    const u32 tag = word(rt, vtable - 0xCu);
    ctx.gpr[3] = tag;
    if (tag != 0u) {
        call_here(rt, ctx, 0x08BEEED0u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x089BD4DCu);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[6] = buffer;
        ctx.gpr[5] = self + 0x1E0u;
        call_here(rt, ctx, 0x08968668u);
        const u32 found = ctx.gpr[2];
        const u32 slot_a = frame.at(0x4u);
        ctx.gpr[19] = slot_a;
        ctx.gpr[5] = found;
        ctx.gpr[6] = frame.at(0x2u);
        ctx.gpr[4] = slot_a;
        // The release of the node a slot points at (see above); `out` is the second argument of the node's release.
        auto release = [&](u32 slot, u32 out) {
            ctx.gpr[17] = sentinel;
            const u32 node = word(rt, slot) - 0xCu;
            ctx.gpr[16] = node;
            if (node != sentinel) {
                ctx.gpr[4] = node + 0x8u;
                ctx.gpr[5] = 0xFFFFFFFFu;
                call_here(rt, ctx, 0x08B60804u);
                ctx.gpr[4] = node;
                ctx.gpr[5] = out;
                if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
            }
        };
        if (found != 0u) {
            call_here(rt, ctx, 0x08B85EB8u);
            ctx.gpr[4] = self;
            ctx.gpr[5] = slot_a;
            call_here(rt, ctx, 0x0897F1D8u);
            release(slot_a, frame.at(0x1u));
        } else {
            ctx.gpr[4] = self;
            ctx.gpr[5] = arg;
            call_here(rt, ctx, 0x0897F1D8u);
        }
        ctx.gpr[2] = word(rt, buffer);
        release(buffer, frame.at(0x0u));
    }
}
void func_089C8680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x20u), G[16]); G[20] = G[6]; put(rt, frame.at(0x10u), G[5]); G[5] = frame.at(0x10u); G[16] = word(rt, G[4] + 0x2Cu); G[18] = G[16] + 0x18u; G[4] = G[18]; call_here(rt, ctx, 0x08C009CCu); G[16] += 0x1Cu; G[17] = G[2]; bool insert = G[16] == G[2]; G[4] = G[2]; if (!insert) { G[6] = word(rt, frame.at(0x10u)); G[2] = word(rt, G[2] + 0x10u); G[2] = G[6] < G[2] ? 1u : 0u; insert = G[2] != 0u; G[5] = G[20]; } else G[6] = word(rt, frame.at(0x10u)); if (insert) { G[2] = 0x08D70000u; G[19] = 0x08D74FD0u; G[3] = G[19] + 0xCu; G[4] = frame.at(0xCu); G[5] = frame.at(4u); put(rt, frame.at(4u), G[3]); put(rt, frame.at(8u), G[6]); call_here(rt, ctx, 0x08B88F44u); G[4] = G[18]; G[5] = G[17]; G[6] = frame.at(8u); call_here(rt, ctx, 0x08C0154Cu); G[4] = word(rt, frame.at(0xCu)); G[16] = G[4] - 0xCu; G[17] = G[2]; if (G[16] != G[19]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(1u); call_here(rt, ctx, 0x08B8542Cu); } } G[2] = word(rt, frame.at(4u)); G[16] = G[2] - 0xCu; G[4] = G[17]; if (G[19] != G[16]) { G[4] = G[2] - 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } G[4] = G[17]; G[5] = G[20]; } G[4] += 0x14u; call_here(rt, ctx, 0x08B855E0u); G[20] = word(rt, frame.at(0x30u)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x2Cu)); G[16] = word(rt, frame.at(0x20u)); }  } }
// 0x08A29408 (a0 = the object, a1 = a count, a2 = the address of a pointer): for a positive count, the pointer at *a2 (set to
// 0x08CAB54C through 0x08A5BB7C when it is null) gets a virtual +0xC call with a0 = sp+0xC and a1 = the pointer; then 0x08B1D7BC
// on the text at sp+0xC decides between two release paths. The valid path builds a text at sp+4 (0x08B1D7F0, 0x08B85EB8,
// 0x08A6D2D4) and releases it (0x08A5BAD8 when the object differs, 0x08A5B9EC). Both paths release the node at sp+0xC. A node
// is released as: pointer - 0xC, unless it is the sentinel 0x08D74FD0; then 0x08B60804(pointer - 4, -1) and, when it is <= 0,
// 0x08B8542C(node, out).
void func_08A29408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 self = ctx.gpr[4];
    const u32 sentinel = 0x08D74FD0u;
    ctx.gpr[18] = self;
    if (static_cast<s32>(ctx.gpr[5]) <= 0) return;
    const u32 text_a = frame.at(0x4u);
    const u32 text_b = frame.at(0x8u);
    const u32 text_c = frame.at(0xCu);
    const u32 item = word(rt, ctx.gpr[6]);
    ctx.gpr[16] = item;
    if (item == 0u) {
        ctx.gpr[4] = 0x08CAB54Cu;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 method = word(rt, word(rt, item) + 0xCu);
    ctx.gpr[3] = word(rt, item);
    ctx.gpr[4] = text_c;
    ctx.gpr[5] = item;
    call_here(rt, ctx, method);
    ctx.gpr[4] = word(rt, text_c);
    call_here(rt, ctx, 0x08B1D7BCu);
    const bool valid = ctx.gpr[2] != 0u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[17] = sentinel;
    // A node is released: the pointer at `slot` minus 0xC is the node; `out` is the second argument of its final release.
    auto release = [&](u32 slot, u32 out) {
        const u32 node = word(rt, slot) - 0xCu;
        ctx.gpr[16] = node;
        if (node != sentinel) {
            ctx.gpr[4] = node + 0x8u;
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[4] = node;
                ctx.gpr[5] = out;
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
    };
    if (valid) {
        ctx.gpr[4] = word(rt, text_c);
        ctx.gpr[5] = 0u;
        ctx.gpr[16] = text_a;
        call_here(rt, ctx, 0x08B1D7F0u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = text_a;
        ctx.gpr[17] = text_b;
        ctx.gpr[6] = frame.at(0x2u);
        call_here(rt, ctx, 0x08B85EB8u);
        ctx.gpr[5] = text_a;
        ctx.gpr[4] = text_b;
        call_here(rt, ctx, 0x08A6D2D4u);
        ctx.gpr[5] = word(rt, text_b);
        if (self != text_b) {
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = text_b;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[17] = sentinel;
        release(text_a, frame.at(0x1u));
    }
    release(text_c, frame.at(0x0u));
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_287
} // namespace gt::game

#define HOT287(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_287::name, gt::ReturnKind::kind)
HOT287(0x08896228u, func_08896228, Word);
HOT287(0x08941784u, func_08941784, Word);
HOT287(0x089481FCu, func_089481FC, Float);
HOT287(0x0897F34Cu, func_0897F34C, Word);
// HOT287(0x089C8680u, func_089C8680, Word);  // no comparable synthetic case yet
HOT287(0x08A29408u, func_08A29408, Word);
