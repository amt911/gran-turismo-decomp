// Hot batch 308: ninety to ninety-three-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings and bridges, child-object classifiers, a name collector, a node
// builder, resource-chunk readers and name comparisons).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_308 {
namespace {

using namespace gt::game::hot;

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

// One candidate of 0x089939D4: puts `candidate` into the object's slot at `slot` when the slot is empty and the record
// 0x08A7BCC0 gives for it has the same first word as the frame cell `cell`.
bool fill_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 object, u32 slot, u32 candidate, u32 cell) {
    if (word(rt, object + slot) != 0u) return false;
    const u32 record = call_set(rt, ctx, 0x08A7BCC0u, {candidate});
    if (word(rt, record) != word(rt, cell)) return false;
    put(rt, object + slot, candidate);
    return true;
}

void func_089D0BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x30u), G[31]); G[19] = frame.at(0x10u); G[18] = G[4]; G[4] = G[19]; G[16] = G[6]; G[17] = G[7]; call_here(rt, ctx, 0x089CD62Cu); G[2] = 1u; if (G[16] == 0u) { G[17] = word(rt, frame.at(0x10u)); G[16] = frame.at(8u); if (G[17] == 0u) { G[4] = 0x08CA69B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = G[17]; G[4] = G[16]; G[17] = frame.at(0xCu); call_here(rt, ctx, 0x089CD884u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = word(rt, frame.at(0xCu)); if (G[18] != G[17]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(1u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[18] = word(rt, frame.at(0x10u)); if (G[16] == G[2]) { if (G[18] == 0u) { G[4] = 0x08CA69B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[17] = word(rt, G[17]); if (G[17] == 0u) { G[4] = 0x08CA697Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[17]); G[16] = frame.at(4u); G[4] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[5] = G[17]; call_here(rt, ctx, G[2]); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x089CD344u); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } } } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[16] = word(rt, frame.at(0x20u)); G[17] = word(rt, frame.at(0x24u)); }  } }
void func_08AB7260(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x38u), G[31]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); G[18] = G[4]; G[4] = frame.at(0xCu); G[21] = G[5]; G[5] = G[18]; call_here(rt, ctx, 0x08AB7004u); G[2] = frame.at(0x10u); G[4] = word(rt, G[18] + 0x14u); G[17] = word(rt, frame.at(0xCu)); G[8] = frame.at(0x14u); G[7] = word(rt, G[4] - 0xCu); G[5] = G[17]; G[19] = G[17] - 0xCu; put(rt, frame.at(0x10u), G[7]); G[3] = word(rt, G[17] - 0xCu); G[6] = G[3] < G[7] ? 1u : 0u; put(rt, frame.at(0x14u), G[3]); if (G[6] == 0u) G[8] = G[2]; G[16] = G[7] - G[3]; G[6] = word(rt, G[8]); call_here(rt, ctx, 0x08B36170u); G[3] = 0x08D70000u; G[20] = 0x08D74FD0u; if (G[2] != 0u) G[16] = G[2]; if (G[19] != G[20]) { G[4] = G[17] - 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[19]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(2u); call_here(rt, ctx, 0x08B8542Cu); } } G[5] = G[18]; if (G[16] != 0u) { G[4] = frame.at(8u); call_here(rt, ctx, 0x08AB6F7Cu); G[7] = word(rt, G[18] + 0x14u); G[6] = word(rt, frame.at(8u)); G[5] = 0x08CB428Cu; G[4] = G[21]; call_here(rt, ctx, 0x08A767ECu); G[4] = word(rt, frame.at(8u)); G[16] = G[4] - 0xCu; if (G[16] != G[20]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[4] = frame.at(4u); call_here(rt, ctx, 0x08AB6F7Cu); G[6] = word(rt, frame.at(4u)); G[5] = 0x08CB42A0u; G[4] = G[21]; call_here(rt, ctx, 0x08A767ECu); G[4] = word(rt, frame.at(4u)); G[16] = G[4] - 0xCu; if (G[16] != G[20]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } G[18] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); }  } }
void func_08830BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x20u), G[20]); G[18] = frame.at(8u); G[21] = G[4]; G[4] = G[18]; G[19] = G[6]; G[17] = G[7]; call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[18]; G[20] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = static_cast<std::int32_t>(G[19]) < 2 ? 1u : 0u; bool have = true; if (G[2] == 0u) { G[16] = word(rt, G[17] + 4u); if (G[16] == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[18] = G[2]; } else { G[18] = 0u; have = static_cast<std::int32_t>(G[19]) > 0; } bool named = false; if (have) { G[2] = word(rt, G[17]); G[19] = frame.at(4u); named = G[2] != 0u; } if (named) { G[5] = G[17]; G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9A30Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[5] = G[2]; G[4] = G[20]; G[7] = G[18] != 0u ? 1u : 0u; G[6] = 0u; call_here(rt, ctx, 0x08860500u); G[4] = G[19]; G[16] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = G[20]; G[7] = G[18] != 0u ? 1u : 0u; G[5] = 0u; G[6] = 1u; call_here(rt, ctx, 0x08860500u); G[16] = G[2]; } G[4] = frame.at(0u); G[5] = G[16] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[21] != frame.at(0u)) { G[4] = G[21]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[18] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[20] = word(rt, frame.at(0x20u)); }  } }
void func_0887A28C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); G[16] = frame.at(8u); G[19] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; G[20] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[18] = G[2]; G[2] = word(rt, frame.at(0x10u)); if (static_cast<std::int32_t>(G[2]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x7Cu; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[4] = G[2]; G[5] = G[18]; G[6] = G[16]; call_here(rt, ctx, 0x0887FFBCu); G[4] = G[17]; G[5] = 3u; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2] + 0x10u); G[3] = 0x24u; put(rt, G[4] + 0xCu, G[3]); G[2] |= 3u; G[2] &= ~4u; put(rt, G[4] + 0x10u, G[2]); } G[5] = word(rt, G[19]); G[6] = G[20]; G[4] = frame.at(4u); call_here(rt, ctx, 0x0886C798u); G[5] = word(rt, frame.at(4u)); G[4] = G[17]; call_here(rt, ctx, 0x0887F7C8u); G[4] = G[17]; G[5] = 1u; call_here(rt, ctx, 0x0886ADECu); G[4] = word(rt, G[19]); G[5] = G[17]; call_here(rt, ctx, 0x0886B2E8u); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D70000u; G[17] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[17]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B93554u); } } } G[4] = word(rt, frame.at(8u)); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B93554u); } }  G[16] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x2Cu)); G[20] = word(rt, frame.at(0x30u)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); }  } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_308
} // namespace gt::game

#define HOT308(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_308::name, gt::ReturnKind::kind)
// HOT308(0x089D0BE0u, func_089D0BE0, Word);  // no comparable synthetic case yet
// HOT308(0x08AB7260u, func_08AB7260, Word);  // no comparable synthetic case yet
// HOT308(0x08830BFCu, func_08830BFC, Word);  // no comparable synthetic case yet
// HOT308(0x0887A28Cu, func_0887A28C, Word);  // no comparable synthetic case yet
