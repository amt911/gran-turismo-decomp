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

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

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

void func_08AB3420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(8u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[20]; put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(0xCu); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[17] = frame.at(4u); call_here(rt, ctx, 0x08AB2D80u); G[4] = 0x08CB3BA0u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08AB3330u); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08C0EBC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[23]); G[2] = 0xAAAAAAABu; put(rt, frame.at(0x28u), G[22]); G[23] = G[4] + 4u; G[22] = G[6]; put(rt, frame.at(0x24u), G[21]); G[21] = G[4]; put(rt, frame.at(0x20u), G[20]); G[20] = G[5]; put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = sra(G[3], 2); const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); G[19] = ctx.lo; G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[18] += 1u; G[4] = G[17]; G[5] = G[16]; if (G[16] != G[17]) call_here(rt, ctx, 0x08C0E654u); G[16] += 0xCu; G[17] += 0xCu; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C0DCF0u); G[3] = word(rt, G[21] + 4u); G[2] = (G[22] - G[20]) & ~3u; G[3] -= G[2]; put(rt, G[21] + 4u, G[3]); G[2] = G[20]; G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08BDB668(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[2] = G[5] << 1; G[7] = G[2] + 2u; G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[12] = G[4]; G[14] = G[5]; G[3] = G[5]; G[4] = G[7]; if (G[2] != 0u) { G[11] = G[5]; while (true) { G[2] = G[7] << 3; G[4] = G[12] + G[2]; G[10] = word(rt, G[4] - 4u); G[5] = word(rt, G[4] + 4u); G[2] = G[11] << 3; G[3] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[10]) ? 1u : 0u; G[13] = G[2] + G[12]; bool step = G[3] != 0u; if (!step) { if (G[10] != G[5]) G[2] = word(rt, G[4]); else { G[2] = word(rt, G[4] - 8u); G[3] = word(rt, G[4]); G[2] = G[3] < G[2] ? 1u : 0u; if (G[2] == 0u) G[2] = word(rt, G[4]); else step = true; } } if (step) { G[7] -= 1u; G[2] = G[7] << 3; G[4] = G[12] + G[2]; G[2] = word(rt, G[4]); } G[3] = word(rt, G[4] + 4u); G[4] = G[7] << 1; G[4] += 2u; G[5] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[11] = G[7]; put(rt, G[13], G[2]); put(rt, G[13] + 4u, G[3]); if (G[5] == 0u) break; G[7] = G[4]; } G[3] = G[7]; } if (G[6] == G[4]) { G[2] = (G[6] << 3) + G[12]; G[4] = word(rt, G[2] - 8u); G[5] = word(rt, G[2] - 4u); G[3] = (G[3] << 3) + G[12]; put(rt, G[3], G[4]); put(rt, G[3] + 4u, G[5]); G[3] = G[6] - 1u; } G[4] = G[12]; G[5] = G[3]; G[6] = G[14]; jump(ctx, 0x08BDB598u); } }
void func_08C4B284(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); G[2] = 0xB6DB6DB7u; put(rt, frame.at(0x14u), G[17]); G[18] = G[6]; G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); G[12] = G[4] + 4u; G[16] = G[5]; put(rt, frame.at(0x1Cu), G[31]); G[3] = word(rt, G[4] + 4u); G[3] -= G[6]; G[3] = sra(G[3], 4); const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); G[11] = ctx.lo; G[9] = G[5]; if (static_cast<std::int32_t>(G[11]) > 0) { G[2] = G[6]; G[10] = 0u; do { G[6] = G[2]; G[7] = G[9]; G[8] = G[2] + 0x70u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[10] += 1u; G[2] = G[8]; G[9] += 0x70u; } while (G[11] != G[10]); } G[5] = word(rt, G[12]); G[6] = frame.at(0u); G[4] = G[9]; call_here(rt, ctx, 0x08C4B274u); G[3] = word(rt, G[17] + 4u); G[2] = (G[18] - G[16]) & ~0xFu; G[3] -= G[2]; put(rt, G[17] + 4u, G[3]); G[2] = G[16]; G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_265
} // namespace gt::game

#define HOT265(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_265::name, gt::ReturnKind::kind)
// HOT265(0x08AB3420u, func_08AB3420, Word);  // no comparable synthetic case yet
// HOT265(0x08C0EBC0u, func_08C0EBC0, Word);  // no comparable synthetic case yet
// HOT265(0x08BDB668u, func_08BDB668, Word);  // no comparable synthetic case yet
// HOT265(0x08C4B284u, func_08C4B284, Word);  // no comparable synthetic case yet
