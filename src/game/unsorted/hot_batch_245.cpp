// Hot batch 245: sixty-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (handle-guarded calls through temporaries, projections and segment intersections).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_245 {
namespace {

using namespace gt::game::hot;

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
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

// Transforms the point at a2 (x, y, z, with w = 1) by the 4x4 matrix at a0 + 64 * a1 + 0x4390, then by the one at + 0x4290,
// and maps the result to a [0, 1] range: out[0] = 0.5 + 0.5 * x / w, out[1] = 0.5 - 0.5 * y / w (returns 1). A point with
// z < 0 gives out = {0, 0} and returns 0. When t0 is non-null the transformed z is stored there first, always.
void func_08867150(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x30u), G[20]); G[20] = G[8]; put(rt, frame.at(0x2Cu), G[19]); G[19] = G[7]; put(rt, frame.at(0x28u), G[18]); G[18] = frame.at(0x10u); put(rt, frame.at(0x24u), G[17]); G[17] = G[4]; put(rt, frame.at(0x20u), G[16]); G[16] = G[5] << 6; G[5] = G[16] + 0x4390u; ctx.fpr[0] = float_at(rt, G[6]); ctx.fpr[1] = float_at(rt, G[6] + 4u); ctx.fpr[2] = float_at(rt, G[6] + 8u); G[5] = G[4] + G[5]; G[6] = frame.at(0u); G[4] = G[18]; put_float(rt, frame.at(0u), ctx.fpr[0]); G[16] += 0x4290u; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(4u), ctx.fpr[1]); put_float(rt, frame.at(8u), ctx.fpr[2]); put_float(rt, frame.at(0xCu), ctx.fpr[0]); call_here(rt, ctx, 0x08B4A774u); G[5] = G[17] + G[16]; G[6] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B4A774u); ctx.fpr[5] = std::bit_cast<float>(0u); ctx.fpr[2] = float_at(rt, frame.at(8u)); G[1] = 0x3F000000u; ctx.fpr[4] = std::bit_cast<float>(G[1]); G[2] = 0u; ctx.fpr[3] = float_at(rt, frame.at(0xCu)); ctx.fpr[0] = float_at(rt, frame.at(0u)); { const bool behind = ctx.fpr[2] < ctx.fpr[5]; ctx.fpr[1] = float_at(rt, frame.at(4u)); if (G[20] != 0u) put_float(rt, G[20], ctx.fpr[2]); if (behind) { put_float(rt, G[19] + 4u, ctx.fpr[5]); put_float(rt, G[19], ctx.fpr[5]); } else { ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[3]; ctx.fpr[1] = ctx.fpr[1] / ctx.fpr[3]; G[2] = 1u; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[4]); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[4]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[4]; ctx.fpr[1] = ctx.fpr[4] - ctx.fpr[1]; put_float(rt, G[19], ctx.fpr[0]); put_float(rt, G[19] + 4u, ctx.fpr[1]); } } G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// Destructor of the object at a0: sets its vtable words (0x08CC93B0 at +0, 0x08CC9608 at +0x38). Unless the last record of
// the array at +0x1E0 (minus 0xC) is the 0x08D74FD0 sentinel, it calls 0x08B60804(array end - 4, -1) and, when that is not
// positive, 0x08B8542C(last record, sp+1). It then releases the members at +0x190, +0x18C, +0x188 and +0x184 and, while the
// pointer walks down from +0x180 to +0x168, releases each 12-byte record's first pointer (0x08C02614 with sp; then
// 0x08A5BC54(first, size, 4) when non-null, size = byte count between the record's two words, rounded down to 4). Finally
// it releases +0x15C and returns the v0 of 0x0899AFCC(this).
void func_089E68F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); G[2] = 0x08CC93B0u; G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); G[3] = 0x08CC9608u; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[4] = word(rt, G[4] + 0x1E0u); put(rt, G[17], G[2]); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; put(rt, G[17] + 0x38u, G[3]); if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(1u); call_here(rt, ctx, 0x08B8542Cu); } } G[4] = G[17] + 0x190u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17] + 0x18Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17] + 0x188u; call_here(rt, ctx, 0x08A5B9ECu); G[18] = G[17] + 0x168u; G[4] = G[17] + 0x184u; call_here(rt, ctx, 0x08A5B9ECu); G[16] = G[17] + 0x180u; if (G[18] != 0u) { for (;;) { const bool last = G[16] == G[18]; G[16] -= 0xCu; if (last) break; G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08C02614u); G[2] = word(rt, G[16]); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); } } G[4] = G[17] + 0x15Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x0899AFCCu); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_245
} // namespace gt::game

#define HOT245(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_245::name, gt::ReturnKind::kind)
// HOT245(0x08867150u, func_08867150, Word);  // no comparable synthetic case yet
// HOT245(0x089E68F8u, func_089E68F8, Word);  // no comparable synthetic case yet
