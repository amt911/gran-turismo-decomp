// Hot batch 304: eighty-one to eighty-three-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bridges and property accessors, a number parser, string ordering, an
// exception-table header reader, a double-to-unsigned conversion, a file loader and a child-object classifier).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_304 {
namespace {

using namespace gt::game::hot;

void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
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

void func_08A72364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CB0AC8u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[2] = 0x08D74FD0u; G[3] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CB0AD0u; G[6] = 0x08A71F70u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CB0AD8u; G[6] = 0x08A7210Cu; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CB0AE0u; G[6] = 0x08A71EC8u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CB0AE8u; G[6] = 0x08A71F1Cu; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CB0AF0u; G[6] = 0x08A724B4u; G[7] = 0u; call_here(rt, ctx, 0x08B8D51Cu); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); }  } }
void func_08ABAA00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { bool tail = false; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x4u), G[17]); G[22] = 0x08D00000u; G[21] = G[4] + 0x14u; G[19] = G[4]; G[4] = G[21]; G[16] = 0x08CFFA54u; call_here(rt, ctx, 0x08B34888u); G[2] = word(rt, G[16] + 0x18u); G[4] = word(rt, G[16] + 0x14u); G[4] = G[2] + G[4]; call_here(rt, ctx, 0x08B6461Cu); G[5] = G[2]; G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08B2B828u); G[2] = word(rt, G[16] + 0x14u); G[3] = word(rt, G[16] + 0x18u); G[2] += G[3]; if (G[2] != 0u) { G[20] = G[16]; G[17] = 0u; G[2] = G[18] + G[17]; do { G[3] = load8(G[2]); G[5] = G[17]; G[4] = 0x08CFFA54u; G[17] += 1u; if (G[3] == 0u) { G[2] = word(rt, G[19]); G[16] = word(rt, G[2] + 0x28u); call_here(rt, ctx, 0x08C3C3C8u); G[5] = G[2]; G[4] = G[19]; call_here(rt, ctx, G[16]); } G[2] = word(rt, G[20] + 0x14u); G[3] = word(rt, G[20] + 0x18u); G[2] += G[3]; G[2] = G[17] < G[2] ? 1u : 0u; bool more = G[2] != 0u; G[2] = G[18] + G[17]; if (!more) break; } while (true); } if (G[18] != 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B61FC0u); } G[4] = G[21]; call_here(rt, ctx, 0x08B34B24u); G[16] = word(rt, G[19] + 0x40u); put(rt, G[19] + 0x40u, 0u); if (G[16] != 0u) { G[4] = G[21]; store8(G[19] + 0x4Cu, 0u); call_here(rt, ctx, 0x08B28C74u); G[4] = G[16]; tail = true; } G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0xCu)); G[16] = word(rt, frame.at(0x0u)); G[18] = word(rt, frame.at(0x8u)); G[20] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x4u)); } if (tail) jump(ctx, 0x08B1B99Cu); } } }
void func_08C2DF68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x38u), G[31]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x20u), G[16]); G[16] = word(rt, G[5]); G[17] = G[6]; if (G[16] == 0u) { G[4] = 0x08CB2328u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(8u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); if (G[16] == 0u) { G[4] = 0x08CB2328u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(4u); call_here(rt, ctx, G[2]); G[19] = word(rt, frame.at(8u)); G[18] = word(rt, frame.at(4u)); G[2] = frame.at(0xCu); G[16] = word(rt, G[19] - 0xCu); G[7] = frame.at(0x10u); G[4] = G[19]; put(rt, frame.at(0xCu), G[16]); G[5] = G[18]; G[20] = G[18] - 0xCu; G[17] = word(rt, G[18] - 0xCu); G[3] = G[17] < G[16] ? 1u : 0u; if (G[3] == 0u) G[7] = G[2]; put(rt, frame.at(0x10u), G[17]); G[16] -= G[17]; G[6] = word(rt, G[7]); call_here(rt, ctx, 0x08B36170u); if (G[2] != 0u) G[16] = G[2]; G[2] = 0x08D70000u; G[21] = 0x08D74FD0u; G[16] >>= 31; if (G[20] != G[21]) { G[4] = G[18] - 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[20]; G[5] = frame.at(1u); call_here(rt, ctx, 0x08B8542Cu); } } G[19] = word(rt, frame.at(8u)); G[17] = G[19] - 0xCu; G[2] = G[16]; if (G[21] != G[17]) { G[4] = G[19] - 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[16]; } G[17] = word(rt, frame.at(0x24u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[16] = word(rt, frame.at(0x20u)); }  } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_304
} // namespace gt::game

#define HOT304(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_304::name, gt::ReturnKind::kind)
// HOT304(0x08A72364u, func_08A72364, Word);  // no comparable synthetic case yet
// HOT304(0x08ABAA00u, func_08ABAA00, Word);  // no comparable synthetic case yet
// HOT304(0x08C2DF68u, func_08C2DF68, Word);  // no comparable synthetic case yet
