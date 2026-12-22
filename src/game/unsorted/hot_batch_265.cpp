// Hot batch 265: mid-sized functions no route reaches, written by hand from `tools.disasm` and verified by synthetic
// cases (a float unpacked into class, sign, exponent and fraction, an expiry sweep under a lock, recursive tree
// teardowns, a bit-stream writer, heap and merge steps, insertion sorts and vector erases).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_265 {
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

// Unpacks the float at word(a0) into a block at a1: [0] class (0 quiet NaN, 1 signalling NaN, 2 zero, 3 finite, 4 infinity),
// [4] sign, [8] unbiased exponent, [0xC] mantissa (0x40000000 | fraction << 7 for normals; denormals are normalised).
void func_08B71F2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = G[5];
    const u32 bits = word(rt, G[4]);
    const u32 sign = bits >> 31;
    const u32 exponent_field = (bits >> 23) & 0xFFu;
    const u32 fraction = bits & 0x007FFFFFu;
    put(rt, out + 4u, sign);
    // v0, v1, a0, a2, a3 as the original leaves them on every exit.
    u32 v0 = 0u, v1 = fraction, a0 = exponent_field, a2 = G[6], a3 = G[7];
    auto exit_with_registers = [&] { G[2] = v0; G[3] = v1; G[4] = a0; G[6] = a2; G[7] = a3; };

    if (exponent_field == 0u) {
        v0 = 2u;
        if (fraction == 0u) {
            put(rt, out, v0);
            exit_with_registers();
            return;
        }
        // Denormal: shift the fraction up until its top bit is at 30 and drop the exponent to match.
        a2 = fraction << 7;
        a3 = 0x3FFFFFFFu;
        v0 = 0xFFFFFF82u;
        v1 = 3u;
        a0 = a3 < a2 ? 1u : 0u;
        put(rt, out + 8u, v0);
        put(rt, out, v1);
        if (a0 == 0u) {
            a0 = a3;
            v1 = 0xFFFFFF82u;
            do {
                a2 = a2 << 1;
                v0 = a0 < a2 ? 1u : 0u;
                v1 = v1 - 1u;
            } while (v0 == 0u);
            put(rt, out + 8u, v1);
        }
        put(rt, out + 0xCu, a2);
        exit_with_registers();
        return;
    }

    v0 = fraction << 7;
    if (exponent_field != 0xFFu) {
        // Finite normal: mantissa with the implicit bit, exponent unbiased (-127).
        v1 = 0x40000000u;
        v0 = v0 | v1;
        a0 = exponent_field - 0x7Fu;
        put(rt, out + 0xCu, v0);
        v0 = 3u;
        put(rt, out + 8u, a0);
        put(rt, out, v0);
        exit_with_registers();
        return;
    }

    // Infinity (fraction 0) or NaN; the quiet bit (0x00100000) tells quiet from signalling.
    v0 = 0x00100000u;
    if (fraction == 0u) {
        v0 = 4u;
        put(rt, out, v0);
        exit_with_registers();
        return;
    }
    v0 = fraction & v0;
    if (v0 == 0u) {
        v0 = 1u;
        put(rt, out, v0);
    } else {
        put(rt, out, 0u);
    }
    put(rt, out + 0xCu, fraction);
    exit_with_registers();
}
// Calls 0x0895E3F4 and returns at once when it gives -1. Otherwise it sets the flags at +0x5F9 / +0x5F8 of the object at
// word(a0 + 8) (a state machine, with a call to 0x0895BBB4 on the object at word(a0 + 0xC) + 0x270) and the byte at +0x74F, then
// tail-calls 0x0895DCAC with a1 = the first call's result.
void func_08949F44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0xCu), G[19]);
        G[19] = 0xFFFFFFFFu;
        put(rt, frame.at(8u), G[18]);
        G[18] = G[4];
        put(rt, frame.at(4u), G[17]);
        put(rt, frame.at(0x10u), G[31]);
        put(rt, frame.at(0u), G[16]);
        G[16] = word(rt, G[4] + 8u);
        call_here(rt, ctx, 0x0895E3F4u);
        G[17] = G[2];
        auto restore = [&] {
            G[19] = word(rt, frame.at(0xCu));
            G[18] = word(rt, frame.at(8u));
            G[17] = word(rt, frame.at(4u));
            G[16] = word(rt, frame.at(0u));
        };
        if (G[2] == G[19]) {
            restore();
            return;
        }

        const u32 object = G[16];
        const u32 result = G[17];
        G[2] = load8(object + 0x5F9u);
        G[4] = G[18];
        if (G[2] != 0u) {
            bool mark = true;
            if (result != 0u) {
                G[2] = load8(object + 0x5F8u);
                mark = G[2] == 0u;
            }
            G[2] = 2u;
            if (mark) {
                store8(object + 0x5F9u, G[2]);
            } else {
                G[4] = word(rt, G[18] + 0xCu);
                G[4] = G[4] + 0x270u;
                call_here(rt, ctx, 0x0895BBB4u);
                if (G[2] == 0u) {
                    G[2] = 3u;
                    store8(object + 0x5F9u, G[2]);
                }
                G[3] = load8(object + 0x5F8u);
                const bool less = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(result);
                const bool greater = static_cast<std::int32_t>(result) < static_cast<std::int32_t>(G[3]);
                if (less) {
                    G[2] = 1u;
                    store8(object + 0x74Fu, G[2]);
                } else {
                    G[2] = greater ? 1u : 0u;
                    if (greater) store8(object + 0x74Fu, G[19]);
                }
            }
            G[4] = G[18];
        }
        G[5] = G[17];
        restore();
    }
    jump(ctx, 0x0895DCACu);
}
// Walks the list at word(a0 + 0x18) (next link at +0x2C; keys at +0x34 and +0x30 against a3 and a2). Entries that stay ahead of
// the key keep their place; the others are unlinked onto a second list. 0x08B34D40 runs on a0 + 4 first, 0x08B34D80 on it after
// the walk, and the second list is freed node by node with 0x08B28D04.
void func_08B1C68C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x14u}});
    const u32 owner = ctx.gpr[4];
    const u32 base = owner + 4u;
    const u32 key_a = ctx.gpr[7];
    const u32 key_b = ctx.gpr[6];
    call_set(rt, ctx, 0x08B34D40u, {base});

    u32 kept = 0u;
    u32 unlinked = 0u;
    for (u32 node = word(rt, owner + 0x18u); node != 0u;) {
        const u32 next = word(rt, node + 0x2Cu);
        const u32 key = word(rt, node + 0x34u);
        const bool keep = static_cast<s32>(key_a) < static_cast<s32>(key) || (key == key_a && key_b < word(rt, node + 0x30u));
        if (keep) {
            kept = node;
        } else {
            if (kept == 0u) put(rt, owner + 0x18u, next);
            else put(rt, kept + 0x2Cu, next);
            put(rt, node + 0x2Cu, unlinked);
            unlinked = node;
        }
        node = next;
    }

    call_set(rt, ctx, 0x08B34D80u, {base});
    while (unlinked != 0u) {
        const u32 following = word(rt, unlinked + 0x2Cu);
        call_set(rt, ctx, 0x08B28D04u, {unlinked});
        unlinked = following;
    }
}
// Edits the 4-bit fields at bits 4-7 and 8-11 of the word at +0xE0 of a0 under the mask a1, by mode a2: 0 clears the mask's bits
// in both fields, 1 sets them in the low field and clears them in the high, 2 clears in the low and sets in the high, 3 sets in
// both. Other modes change nothing; v0 is 1 below 0 and 3 above 3, as the asm leaves it.
void func_08965DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 mask = ctx.gpr[5];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    if (mode < 0 || mode > 3) {
        ctx.gpr[2] = mode < 0 ? 1u : 3u;
        return;
    }
    const auto field = [](u32 value, unsigned pos) { return (value >> pos) & 0xFu; };
    const auto with_field = [](u32 value, u32 bits, unsigned pos) { return (value & ~(0xFu << pos)) | ((bits & 0xFu) << pos); };
    const bool set_low = mode == 1 || mode == 3;
    const bool set_high = mode == 2 || mode == 3;
    u32 flags = word(rt, object + 0xE0u);
    const u32 low = field(flags, 4u);
    const u32 high = field(flags, 8u);
    flags = with_field(flags, set_low ? (low | mask) : (low & ~mask), 4u);
    flags = with_field(flags, set_high ? (high | mask) : (high & ~mask), 8u);
    put(rt, object + 0xE0u, flags);
    ctx.gpr[2] = flags;
}
// 0x088858B0 (a0 = the object): when the object's word +0x40 is set, its handle at +0x44 (when set) is closed with 0x08BA5FA0(handle,
// handle, 0x08884EF0) and cleared, the table at +0x68 plus (byte +0x25) * 8 + 0x10 has its words +4 and +8 cleared and its word +8 (a
// reference-counted child) released: the count at +4 drops and at zero the virtual +8 runs, then the count at +8 drops and at zero the
// virtual +0xC runs; +0x40 is cleared. The word +0x18C is cleared on every path.
void func_088858B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
    ctx.gpr[17] = self;
    const auto release = [&](u32 slot) {
        const u32 count = word(rt, slot);
        put(rt, slot, count - 1u);
        ctx.gpr[2] = 1u;
        return count == 1u;
    };
    if (word(rt, self + 0x40u) != 0u) {
        const u32 handle = word(rt, self + 0x44u);
        if (handle != 0u) {
            call_set(rt, ctx, 0x08BA5FA0u, {word(rt, self + 0x40u), handle, 0x08884EF0u});
            put(rt, self + 0x44u, 0u);
        }
        const u32 table = word(rt, self + 0x68u);
        const u32 offset = (load8(table + 0x25u) << 3) + 0x10u;
        const u32 slot = table + offset;
        const u32 child = word(rt, slot + 0x8u);
        put(rt, slot + 0x4u, 0u);
        put(rt, slot + 0x8u, 0u);
        ctx.gpr[2] = offset;
        ctx.gpr[16] = child;
        if (child != 0u && release(child + 0x4u)) {
            call_indirect(rt, ctx, word(rt, word(rt, child) + 0x8u), {child});
            if (release(child + 0x8u)) call_indirect(rt, ctx, word(rt, word(rt, child) + 0xCu), {child});
        }
        put(rt, self + 0x40u, 0u);
    }
    put(rt, self + 0x18Cu, 0u);
}
void func_089590A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x44u}, {31u, 0x54u}, {20u, 0x50u}, {19u, 0x4Cu}, {18u, 0x48u}, {16u, 0x40u}});
    const u32 count = word(rt, object + 0x8u);
    ctx.gpr[19] = count;
    ctx.gpr[17] = object;
    if (static_cast<s32>(count) > 0) {
        const u32 skip_kind = 0x4u;
        ctx.gpr[20] = skip_kind;
        for (u32 index = 0u; index != count; ++index) {
            const u32 entry = call_set(rt, ctx, 0x0894CF40u, {object, index});
            if (word(rt, entry + 0x8u) != 0u) {
                const u32 node = call_set(rt, ctx, 0x0894CFF8u, {object, index});
                ctx.gpr[16] = node;
                const u32 kind = signed_byte(rt, word(rt, node + 0x8u) + 0x3u);
                ctx.gpr[2] = kind;
                if (kind != skip_kind) {
                    call_set(rt, ctx, 0x08959B58u, {node});
                    const u32 value = call_set(rt, ctx, 0x08958D40u, {object});
                    call_set(rt, ctx, 0x0895A0D8u, {node, frame.at(0u), value});
                    const u32 handler = word(rt, object + 0x1Cu);
                    ctx.gpr[2] = handler;
                    if (handler != 0u) {
                        call_set(rt, ctx, word(rt, word(rt, handler) + 0x8u), {handler, index, frame.at(0u)});
                    }
                }
            }
            ctx.gpr[18] = index;
        }
    }
}
// Walks the entry count at +8: for every index it asks 0x0894CF40 for the entry and, when the entry's +8 word
// is not null, takes the node from 0x0894CFF8. A node whose +8 block's byte +3 is the kind 4 is skipped;
// otherwise it runs 0x08959B58 and, with the value 0x08958D40 builds, 0x0895A0D8 (node, frame, value) and then
// the +0x1C handler's virtual method at vtable + 8 with (index, frame).
// Shared body of 0x0896A09C and 0x0896A178 once their frame is open: 0x08965BD4 on the node in a0 and, unless it returns `skip`,
// 0x08969B98, 0x08966040 (with a1 = `mode`) and 0x08969D2C on a 3-float block in the frame. Then, for a1 & 0xFF != 0, the
// virtual method at +0x19C of the node runs; when it answers non-zero, `self_target` runs on each node of the +0xF4 chain
// (a1 = 1), each followed by 0x08968A38, which gives the next node.
namespace {
void run_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 self_target, u32 skip, u32 mode) {
    const u32 node = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    const u32 status = call_set(rt, ctx, 0x08965BD4u, {node});
    if (status != skip) {
        call_set(rt, ctx, 0x08969B98u, {node, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
        call_set(rt, ctx, 0x08966040u, {node, mode});
        const float a = float_at(rt, frame.at(0u));
        const float b = float_at(rt, frame.at(4u));
        put_float(rt, frame.at(0x1Cu), a);
        put_float(rt, frame.at(0x18u), b);
        const float c = float_at(rt, frame.at(8u));
        const float d = float_at(rt, frame.at(0xCu));
        put_float(rt, frame.at(0x14u), c);
        put_float(rt, frame.at(0x10u), d);
        call_set(rt, ctx, 0x08969D2Cu, {node, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x14u), frame.at(0x10u)});
    }
    if (flag == 0u) return;
    if (call_set(rt, ctx, word(rt, word(rt, node) + 0x19Cu), {node}) == 0u) return;
    u32 next = word(rt, node + 0xF4u);
    while (next != 0u) {
        call_set(rt, ctx, self_target, {next, 1u});
        next = call_set(rt, ctx, 0x08968A38u, {next});
    }
}
} // namespace

void func_0896A09C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[17]); G[17] = G[5] & 0xFFu; put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x28u), G[31]); G[16] = G[4]; call_here(rt, ctx, 0x08965BD4u); G[3] = 1u; G[6] = frame.at(4u); if (G[2] != G[3]) { G[7] = frame.at(8u); G[8] = frame.at(0xCu); G[5] = frame.at(0u); G[4] = G[16]; call_here(rt, ctx, 0x08969B98u); G[4] = G[16]; G[5] = 1u; call_here(rt, ctx, 0x08966040u); F[0] = float_at(rt, frame.at(0u)); F[1] = float_at(rt, frame.at(4u)); G[4] = G[16]; put_float(rt, frame.at(0x1Cu), F[0]); G[5] = frame.at(0x1Cu); G[6] = frame.at(0x18u); put_float(rt, frame.at(0x18u), F[1]); G[7] = frame.at(0x14u); G[8] = frame.at(0x10u); F[0] = float_at(rt, frame.at(8u)); F[1] = float_at(rt, frame.at(0xCu)); put_float(rt, frame.at(0x14u), F[0]); put_float(rt, frame.at(0x10u), F[1]); call_here(rt, ctx, 0x08969D2Cu); } if (G[17] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x19Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] != 0u) { G[16] = word(rt, G[16] + 0xF4u); while (G[16] != 0u) { G[4] = G[16]; G[5] = 1u; call_here(rt, ctx, 0x0896A09Cu); G[4] = G[16]; call_here(rt, ctx, 0x08968A38u); G[16] = G[2]; } } } G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } }
// Records of 80 bytes at object + 0x4120 + 0x50 * index: a link offset at +0x24, a busy byte at +0x18 and a signed half at +0x1E
// that names a 392-byte node of the table at word(word(object + 0x3F50)). Stores the offset a2 as the link of record a1. A record
// that the old link points to (a1 when that record's index is -1) gets -1 at +0x30 of its node when it is not busy; the record
// the new link points to gets a1 at +0x30 of its node when it is not busy. v0 is that node, or the record itself when busy.
void func_08860664(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 link = ctx.gpr[6];
    const auto record = [&](u32 i) { return object + (i << 4) + (i << 6) + 0x4120u; };
    const auto node_of = [&](u32 rec) {
        const u32 table = word(rt, word(rt, object + 0x3F50u));
        const s32 k = static_cast<std::int16_t>(load16(rec + 0x1Eu));
        return table + 392u * static_cast<u32>(k);
    };

    const u32 entry = record(index);
    const u32 neighbour = entry + word(rt, entry + 0x24u);
    const s32 neighbour_index = static_cast<std::int8_t>(load8(neighbour + 4u));
    const u32 first = neighbour_index == -1 ? index : static_cast<u32>(neighbour_index);
    if (load8(record(first) + 0x18u) == 0u) put(rt, node_of(record(first)) + 0x30u, 0xFFFFFFFFu);

    const u32 linked = entry + link;
    const s32 target_index = static_cast<std::int8_t>(load8(linked + 4u));
    const u32 second = target_index == -1 ? index : static_cast<u32>(target_index);
    const u32 second_record = record(second);
    u32 result = second_record;
    if (load8(second_record + 0x18u) == 0u) {
        result = node_of(second_record);
        put(rt, result + 0x30u, index);
    }
    put(rt, entry + 0x24u, link);
    ctx.gpr[2] = result;
}
// Walks the table at a0 from index a1 - a2 (clamped to 0; nothing is done when that is 30 or more), up to index 30. While the
// walked index is below 30 it calls 0x088A6C18 on the left entry (+8 per step, from 0x354) and the right entry of that index;
// otherwise it calls 0x088A79AC, then 0x088A6C18 on the left entry and a block in the frame, then 0x088A7548 on that block.
void func_0881ACC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x28u}});
    const u32 table = ctx.gpr[4];
    const u32 offset = ctx.gpr[6];
    s32 count = static_cast<s32>(ctx.gpr[5] - offset);
    if (count < 0) {
        count = 0;
    } else if (count >= 0x1E) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 index = static_cast<u32>(count) + offset;
    u32 left = table + (static_cast<u32>(count) << 3) + 0x354u;
    u32 right = table + (index << 3) + 0x354u;
    for (s32 step = count; step != 0x1E; ++step, ++index, left += 8u, right += 8u) {
        if (static_cast<s32>(index) < 0x1E) {
            call_set(rt, ctx, 0x088A6C18u, {left, right});
        } else {
            call_set(rt, ctx, 0x088A79ACu, {frame.at(0u), 0u});
            call_set(rt, ctx, 0x088A6C18u, {left, frame.at(0u)});
            call_set(rt, ctx, 0x088A7548u, {frame.at(0u)});
        }
    }
}
// The same walk as 0x0896A09C (see run_pair), with 2 as the status that skips the block and mode 2 for 0x08966040; the chain
// recurses into this function.
void func_0896A178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {31u, 0x28u}});
    run_pair(rt, ctx, frame, 0x0896A178u, 2u, 2u);
}
// 0x08A34DBC (a0 = the object, a1 = the owner, f12/f13/f14 = three values): the object at +0x20 is released (0x08ABBEF8) and the word cleared; with an
// owner, 0x08ABC430(owner, frame +0, frame +4) must succeed for 0x08ABBE00(word +0, word +4) to give a new object, which takes the three values in f12
// (0x08ABBFAC, 0x08ABBF54 with f13 = 1.0f, 0x08ABBF80), gets 0x08ABC1A8 and goes to +0x20. Any failing step leaves the object's +0x20 cleared.
void func_08A34DBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], owner = ctx.gpr[5];
    const float first_value = ctx.fpr[12], second_value = ctx.fpr[13], third_value = ctx.fpr[14];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {54u, 0x28u}, {53u, 0x24u}, {52u, 0x20u}, {31u, 0x18u}});
    ctx.gpr[17] = self;
    ctx.gpr[16] = owner;
    const u32 old = word(rt, self + 0x20u);
    if (old != 0u) {
        call_set(rt, ctx, 0x08ABBEF8u, {old, 0u});
        put(rt, self + 0x20u, 0u);
    }
    if (owner == 0u) return;
    if (call_set(rt, ctx, 0x08ABC430u, {owner, frame.at(0x0u), frame.at(0x4u)}) == 0u) return;
    const u32 object = call_set(rt, ctx, 0x08ABBE00u, {word(rt, frame.at(0x0u)), word(rt, frame.at(0x4u))});
    ctx.gpr[16] = object;
    if (object == 0u) return;
    ctx.fpr[12] = first_value;
    call_set(rt, ctx, 0x08ABBFACu, {object});
    ctx.fpr[12] = second_value;
    ctx.fpr[13] = 1.0f;
    call_set(rt, ctx, 0x08ABBF54u, {object});
    ctx.fpr[12] = third_value;
    call_set(rt, ctx, 0x08ABBF80u, {object});
    call_set(rt, ctx, 0x08ABC1A8u, {object});
    put(rt, self + 0x20u, object);
}
// Calls 0x08A5D438 on a word at sp + 4 (the object's a1 as a1), then the virtual method at +0x18 of the object with (object,
// sp + 4, a1). When the word at sp + 4 is then non-zero it calls 0x08A76AAC on (sp + 8, sp), and 0x08A5BB7C when the handle it
// reads back is null; the handle's virtual method at +0x20 runs with (handle, sp + 8, a2), then 0x08A5B9EC on sp + 8. v0 is 1
// when that block ran, 0 otherwise. 0x08A5B9EC then runs on sp + 4.
void func_08A7761C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x28u}});
    const u32 object = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 limit = ctx.gpr[6];
    const u32 out = frame.at(4u);
    const u32 cell = frame.at(8u);
    call_set(rt, ctx, 0x08A5D438u, {out, owner});
    call_set(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, out, owner});
    u32 entered = 0u;
    if (word(rt, out) != 0u) {
        put(rt, frame.at(0u), object);
        call_set(rt, ctx, 0x08A76AACu, {cell, frame.at(0u)});
        entered = 1u;
        const u32 handle = word(rt, out);
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0E6Cu});
        call_set(rt, ctx, word(rt, word(rt, handle) + 0x20u), {handle, cell, limit});
        call_set(rt, ctx, 0x08A5B9ECu, {cell});
    }
    call_set(rt, ctx, 0x08A5B9ECu, {out});
    ctx.gpr[2] = entered;
}
void func_08AB3420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(8u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[20]; put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(0xCu); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[17] = frame.at(4u); call_here(rt, ctx, 0x08AB2D80u); G[4] = 0x08CB3BA0u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08AB3330u); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Walks `count` (a2) entries in steps: 0x08AD9E74 on the object and 0x08C90CE4 first (a zero result returns 0). Each step takes
// a length from 0x08ADAB3C (the rest of the count when that is shorter), calls 0x08ADA9A0 and 0x08B79A88 on the slice at
// a1 + done with the step, then 0x08ADA86C. Returns the number of entries done.
void func_08ADACC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x14u}, {19u, 0xCu}, {17u, 0x4u}, {31u, 0x18u}, {20u, 0x10u}, {18u, 0x8u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 base = ctx.gpr[5];
    const s32 total = static_cast<s32>(ctx.gpr[6]);
    u32 done = 0u;
    if (call_set(rt, ctx, 0x08AD9E74u, {object, 0x08C90CE4u}) != 0u && total > 0) {
        do {
            const u32 count = call_set(rt, ctx, 0x08ADAB3Cu, {object});
            const u32 left = static_cast<u32>(total) - done;
            u32 step = left;
            if (static_cast<s32>(left) >= static_cast<s32>(count)) step = call_set(rt, ctx, 0x08ADAB3Cu, {object});
            if (static_cast<s32>(step) <= 0) break;
            const u32 slice = base + done;
            done += step;
            const u32 extra = call_set(rt, ctx, 0x08ADA9A0u, {object});
            call_set(rt, ctx, 0x08B79A88u, {slice, extra, step});
            call_set(rt, ctx, 0x08ADA86Cu, {object, step});
        } while (static_cast<s32>(done) < total);
    }
    ctx.gpr[2] = done;
}
// Bit-stream writer: stores the low `count` bits of a1 (count = a2 as a signed byte, 0 writes nothing and returns 1) at the
// next free bit of the stream at a0. The buffer pointer is word(a0 + 0x80), the next free bit lb(a0 + 0x84) and the end
// word(a0 + 0x78). A write that would start at the end returns 0 with nothing stored; a spill continues into the following
// bytes, one per 8 bits, and returns 0 when the stream runs out there. On success the position and pointer are saved.
void func_08B278A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Registers the original leaves as they are on every exit, unless the write changes them.
    u32 v0 = 1u, v1 = G[3], a0 = G[4], a1 = G[5], a2 = G[6], a3 = G[7];
    u32 t1 = G[9], t2 = G[10];
    const u32 bits = sext(G[6], 8);    // t0: how many bits to write
    const u32 writer = G[4];           // t3
    auto finish = [&] {
        G[2] = v0; G[3] = v1; G[4] = a0; G[5] = a1; G[6] = a2; G[7] = a3;
        G[8] = bits; G[9] = t1; G[10] = t2; G[11] = writer;
    };

    if (bits == 0u) {
        finish();
        return;
    }
    a3 = word(rt, writer + 0x80u);
    a2 = sext(load8(writer + 0x84u), 8);
    v1 = (1u << (bits & 31u)) - 1u;
    a0 = load8(a3);
    t1 = word(rt, writer + 0x78u);
    v1 &= a1;
    v0 = (1u << (a2 & 31u)) - 1u;
    t2 = v0 & a0;                      // the bits of the byte below the write position
    a1 = v1 << (a2 & 31u);             // the value, moved to the write position
    if (a3 == t1) {
        v0 = 0u;
        finish();
        return;
    }
    v0 = 8u - a2;
    a0 = sext(v0, 8);                  // bits left in this byte
    v1 = t2 | a1;
    v0 = static_cast<std::int32_t>(a0) < static_cast<std::int32_t>(bits) ? 1u : 0u;
    store8(a3, v1);
    if (v0 == 0u) {
        // Fits in this byte: the position moves on by `bits`, the pointer by whole bytes.
        v0 = sext(bits + a2, 8);
        v1 = sra(v0, 3);
        a0 = a3 + v1;
        a2 = v0 & 7u;
    } else {
        // Spill into the next bytes: each takes 8 more bits.
        v0 = sext(bits - a0, 8);
        a2 = v0 & 7u;
        while (true) {
            a0 = a3 + 1u;
            v0 = sext(v0 - 8u, 8);
            v1 = t1 < a0 ? 1u : 0u;
            a1 = a1 >> 8;
            if (v1 != 0u) {
                v0 = 0u;
                finish();
                return;
            }
            store8(a3 + 1u, a1);
            if (static_cast<std::int32_t>(v0) <= 0) break;
            a3 = a0;
        }
        if (v0 == 0u) {
            // The bits end exactly on a byte: the next free byte is the one after.
            a0 = a3 + 2u;
            v0 = t1 < a0 ? 1u : 0u;
            if (v0 != 0u) {
                v0 = 0u;
                finish();
                return;
            }
        }
    }
    v0 = 1u;
    store8(writer + 0x84u, a2);
    put(rt, writer + 0x80u, a0);
    finish();
}
void func_08C0EBC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[23]); G[2] = 0xAAAAAAABu; put(rt, frame.at(0x28u), G[22]); G[23] = G[4] + 4u; G[22] = G[6]; put(rt, frame.at(0x24u), G[21]); G[21] = G[4]; put(rt, frame.at(0x20u), G[20]); G[20] = G[5]; put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = sra(G[3], 2); const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); G[19] = ctx.lo; G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[18] += 1u; G[4] = G[17]; G[5] = G[16]; if (G[16] != G[17]) call_here(rt, ctx, 0x08C0E654u); G[16] += 0xCu; G[17] += 0xCu; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C0DCF0u); G[3] = word(rt, G[21] + 4u); G[2] = (G[22] - G[20]) & ~3u; G[3] -= G[2]; put(rt, G[21] + 4u, G[3]); G[2] = G[20]; G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08C4E874 (a0 = the allocator, a1 = a list node): walks the list from the node (next = word(node + 8)) and, for each node,
// recursively destroys the child at +0xC (0x08C4E874 itself), releases the two counted strings at +0x14 and +0x10 (a header other
// than the empty 0x08D77498 whose count 0x08B60804 drops to zero is freed by 0x08C74884 with a pad byte on the frame), then
// 0x08B64654(node). v0 = the last call's, or the incoming v0 when the node is null.
void func_08C4E874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 allocator = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x20u}, {16u, 0x10u}, {31u, 0x28u}, {21u, 0x24u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}});
    ctx.gpr[20] = allocator;
    u32 current = ctx.gpr[5];
    ctx.gpr[16] = current;
    if (current == 0u) return;
    const u32 empty = 0x08D77498u;
    ctx.gpr[21] = empty;
    const auto release = [&](u32 text, u32 pad) {
        const u32 header = text - 0xCu;
        if (header == empty) return;
        const u32 count = call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08C74884u, {header, pad});
    };
    for (;;) {
        const u32 child = word(rt, current + 0xCu);
        const u32 text = current + 0x10u;
        ctx.gpr[18] = text;
        call_set(rt, ctx, 0x08C4E874u, {allocator, child});
        const u32 next = word(rt, current + 8u);
        ctx.gpr[19] = next;
        release(word(rt, current + 0x14u), frame.at(1u));
        release(word(rt, text), frame.at(0u));
        call_set(rt, ctx, 0x08B64654u, {current});
        current = next;
        ctx.gpr[16] = current;
        if (next == 0u) return;
    }
}
// Insertion of the 8-byte pairs from a0 + 8 up to a1 into the sorted run that starts at a0: 0x08B35FD8 compares each pair's
// first word with the run's first word; when it is not smaller, 0x08BDA4F0 places it; otherwise the run is shifted up one pair
// and the pair goes to the front. The byte in a2 is kept in the frame, as the asm does.
void func_08BDA574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); G[20] = G[5]; put(rt, frame.at(0x28u), G[18]); G[18] = G[4]; put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); store8(frame.at(0x10u), G[6]); if (G[4] != G[5]) { G[16] = G[4] + 8u; if (G[5] != G[16]) { do { G[17] = word(rt, G[16]); G[5] = word(rt, G[18]); G[19] = word(rt, G[16] + 4u); G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); G[6] = G[16]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[16]; G[5] = frame.at(0u); put(rt, frame.at(4u), G[19]); put(rt, frame.at(0u), G[17]); call_here(rt, ctx, 0x08BDA4F0u); G[6] = G[16] + 8u; } else { G[2] = G[16] - G[18]; G[7] = sra(G[2], 3); G[6] = G[16] + 8u; if (static_cast<std::int32_t>(G[7]) > 0) { G[4] = G[6]; G[5] = 0u; do { G[16] -= 8u; G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] -= 8u; G[5] += 1u; put(rt, G[4], G[2]); put(rt, G[4] + 4u, G[3]); } while (G[7] != G[5]); } put(rt, G[18] + 4u, G[19]); put(rt, G[18], G[17]); } G[16] = G[6]; } while (G[20] != G[6]); } } G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
void func_08BDB668(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[2] = G[5] << 1; G[7] = G[2] + 2u; G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[12] = G[4]; G[14] = G[5]; G[3] = G[5]; G[4] = G[7]; if (G[2] != 0u) { G[11] = G[5]; while (true) { G[2] = G[7] << 3; G[4] = G[12] + G[2]; G[10] = word(rt, G[4] - 4u); G[5] = word(rt, G[4] + 4u); G[2] = G[11] << 3; G[3] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[10]) ? 1u : 0u; G[13] = G[2] + G[12]; bool step = G[3] != 0u; if (!step) { if (G[10] != G[5]) G[2] = word(rt, G[4]); else { G[2] = word(rt, G[4] - 8u); G[3] = word(rt, G[4]); G[2] = G[3] < G[2] ? 1u : 0u; if (G[2] == 0u) G[2] = word(rt, G[4]); else step = true; } } if (step) { G[7] -= 1u; G[2] = G[7] << 3; G[4] = G[12] + G[2]; G[2] = word(rt, G[4]); } G[3] = word(rt, G[4] + 4u); G[4] = G[7] << 1; G[4] += 2u; G[5] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[11] = G[7]; put(rt, G[13], G[2]); put(rt, G[13] + 4u, G[3]); if (G[5] == 0u) break; G[7] = G[4]; } G[3] = G[7]; } if (G[6] == G[4]) { G[2] = (G[6] << 3) + G[12]; G[4] = word(rt, G[2] - 8u); G[5] = word(rt, G[2] - 4u); G[3] = (G[3] << 3) + G[12]; put(rt, G[3], G[4]); put(rt, G[3] + 4u, G[5]); G[3] = G[6] - 1u; } G[4] = G[12]; G[5] = G[3]; G[6] = G[14]; jump(ctx, 0x08BDB598u); } }
// Merge step over 8-byte elements in [a0, a1) with half-size a3 (two runs of a3 * 2 elements are merged by 0x08BF93C8 in blocks of
// 16 * a3 bytes); the last piece is merged with the shorter of the leftover and a3. a2 is passed through 0x08BF93C8 as the
// previous result, as the asm does (t0). Returns the last call's v0.
void func_08BF94D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x2Cu}, {17u, 0x24u}, {31u, 0x30u}, {18u, 0x28u}, {16u, 0x20u}});
    const u32 base = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 half = ctx.gpr[7];
    u32 carry = ctx.gpr[6];
    put(rt, frame.at(0x10u), half);
    const s32 pair = static_cast<s32>(half << 1);
    s32 count = static_cast<s32>(end - base) >> 3;
    u32 pos = base;
    while (count >= pair) {
        const u32 middle = pos + (half << 3);
        carry = call_set(rt, ctx, 0x08BF93C8u, {pos, middle, middle, pos + (half << 4), carry, pos});
        pos += half << 4;
        count = static_cast<s32>(end - pos) >> 3;
    }
    const bool half_is_shorter = static_cast<s32>(half) < count;
    put(rt, frame.at(0u), static_cast<u32>(count));
    const u32 span = half_is_shorter ? half : static_cast<u32>(count);
    put(rt, frame.at(0x10u), span);
    call_set(rt, ctx, 0x08BF93C8u, {pos, pos + (span << 3), pos + (span << 3), end, carry, pos});
}
void func_08C4B284(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); G[2] = 0xB6DB6DB7u; put(rt, frame.at(0x14u), G[17]); G[18] = G[6]; G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); G[12] = G[4] + 4u; G[16] = G[5]; put(rt, frame.at(0x1Cu), G[31]); G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = sra(G[3], 4); const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); G[11] = ctx.lo; G[9] = G[5]; if (static_cast<std::int32_t>(G[11]) > 0) { G[2] = G[6]; G[10] = 0u; do { G[6] = G[2]; G[7] = G[9]; G[8] = G[2] + 0x70u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[10] += 1u; G[2] = G[8]; G[9] += 0x70u; } while (G[11] != G[10]); } G[5] = word(rt, G[12]); G[6] = frame.at(0u); G[4] = G[9]; call_here(rt, ctx, 0x08C4B274u); G[3] = word(rt, G[17] + 4u); G[2] = (G[18] - G[16]) & ~0xFu; G[3] -= G[2]; put(rt, G[17] + 4u, G[3]); G[2] = G[16]; G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_265
} // namespace gt::game

#define HOT265(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_265::name, gt::ReturnKind::kind)
HOT265(0x08B71F2Cu, func_08B71F2C, Word);
HOT265(0x08949F44u, func_08949F44, Word);
HOT265(0x08B1C68Cu, func_08B1C68C, Word);
HOT265(0x08965DF8u, func_08965DF8, Word);
HOT265(0x088858B0u, func_088858B0, Word);
HOT265(0x089590A4u, func_089590A4, Word);
HOT265(0x0896A09Cu, func_0896A09C, Word);
HOT265(0x08860664u, func_08860664, Word);
HOT265(0x0881ACC0u, func_0881ACC0, Word);
HOT265(0x0896A178u, func_0896A178, Word);
HOT265(0x08A34DBCu, func_08A34DBC, Word);
HOT265(0x08A7761Cu, func_08A7761C, Word);
// HOT265(0x08AB3420u, func_08AB3420, Word);  // no comparable synthetic case yet
HOT265(0x08ADACC8u, func_08ADACC8, Word);
HOT265(0x08B278A0u, func_08B278A0, Word);
// HOT265(0x08C0EBC0u, func_08C0EBC0, Word);  // no comparable synthetic case yet
HOT265(0x08C4E874u, func_08C4E874, Word);
HOT265(0x08BDA574u, func_08BDA574, Word);
// HOT265(0x08BDB668u, func_08BDB668, Word);  // no comparable synthetic case yet
HOT265(0x08BF94D8u, func_08BF94D8, Word);
// HOT265(0x08C4B284u, func_08C4B284, Word);  // no comparable synthetic case yet
