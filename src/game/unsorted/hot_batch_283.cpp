// Hot batch 283: seventy-two and seventy-three-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (shared-count releases, a retry state machine, a quad setup, list erasure).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_283 {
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

// The emitter's drop of the shared count at `address`: v1 = the address, a0 = the old count, v0 = 1; returns the old count.
u32 drop_count(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 address) {
    ctx.gpr[3] = address;
    ctx.gpr[4] = word(rt, address);
    put(rt, address, ctx.gpr[4] - 1u);
    ctx.gpr[2] = 1u;
    return ctx.gpr[4];
}
// A reference at `ref`: when its count at +4 drops to 1 (last), the vtable's +8 entry runs with `ref`; when the count at +8 then drops
// to 1, the vtable's +0xC entry runs with `ref`.
void release_ref(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 ref) {
    // `lw v1, 0(ref); lw v0, offset(v1); jalr v0` with a0 = ref
    auto run = [&](u32 offset) {
        const u32 table = word(rt, ref);
        ctx.gpr[3] = table;
        call_indirect(rt, ctx, word(rt, table + offset), {ref});
    };
    if (drop_count(rt, ctx, ref + 4u) != 1u) return;
    run(8u);
    if (drop_count(rt, ctx, ref + 8u) != 1u) return;
    run(0xCu);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Releases the object at a0: the references in its slots +0x50 and +0x58 are each dropped (see release_ref), those
// slots and the byte at +0x2DC are cleared, and it tail-calls 0x08B3457C with a0 = a0 + 0x20, after 0x08B344E0(a0 + 0x20).
void func_088AAF00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 inner = object + 0x20u;
    ctx.gpr[4] = inner;
    call_here(rt, ctx, 0x08B344E0u);

    const u32 first = word(rt, object + 0x50u);
    put(rt, object + 0x4Cu, 0u);
    put(rt, object + 0x50u, 0u);
    if (first != 0u) release_ref(rt, ctx, first);

    const u32 second = word(rt, object + 0x58u);
    put(rt, object + 0x54u, 0u);
    put(rt, object + 0x58u, 0u);
    if (second != 0u) release_ref(rt, ctx, second);

    store8(object + 0x2DCu, 0u);
    ctx.gpr[4] = inner;
    jump(ctx, 0x08B3457Cu);
}
// Takes a0 = a list head object (its word +0xC is the first node), a1 = a node, a2 = the end node. When a1 is the first node and a2 is the
// object's own sentinel (object + 4) the list is emptied through 0x08C345A8 and its links are reset. Otherwise nodes are walked from a1 up to
// a2: each step asks 0x08B5F100 for the next node and 0x08B5F444 for the one after, releases the node's +0x10 record (0x08B60804 and
// 0x08B8542C unless it is the 0x08D74FD0 sentinel), calls 0x08A5BC54(node, 0x1C, 4) and counts the object's word +0x14 down.
// Returns v0 = 0x08D70000 when there is nothing to walk, otherwise as the last call left it (the count after the walk).
void func_08C34650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); G[21] = G[6]; G[19] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[17] = G[5]; bool all = false; if (G[2] == G[5]) { G[22] = G[4] + 4u; all = G[6] == G[22]; } if (all) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C345A8u); put(rt, G[19] + 0x10u, G[22]); put(rt, G[19] + 0x14u, 0u); put(rt, G[19] + 0xCu, G[22]); put(rt, G[19] + 8u, 0u); } else { G[2] = 0x08D70000u; if (G[21] != G[5]) { G[23] = 0x08D74FD0u; G[20] = G[5]; G[22] = G[19] + 4u; do { G[4] = G[17]; call_here(rt, ctx, 0x08B5F100u); G[4] = G[20]; G[5] = G[22]; G[17] = G[2]; call_here(rt, ctx, 0x08B5F444u); G[18] = G[2]; G[2] = word(rt, G[2] + 0x10u); G[5] = 0xFFFFFFFFu; G[20] = G[17]; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[23]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; G[5] = 0x1Cu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[19] + 0x14u); G[2] -= 1u; put(rt, G[19] + 0x14u, G[2]); } while (G[21] != G[17]); } } G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_283
} // namespace gt::game

#define HOT283(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_283::name, gt::ReturnKind::kind)
HOT283(0x088AAF00u, func_088AAF00, Word);
HOT283(0x08C34650u, func_08C34650, Word);
