// Hot batch 306: eighty-five and eighty-six-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings and property accessors, number formatting, qualified-name building,
// a sound-bank destructor, a table reset, a list compare and buffer concatenation).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_306 {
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

// 0x08AAECB0 (a0 = dest, a1 = source): writes dest's header (0x08D74FD0 + 0xC), then walks the chain of the source: 0x08AAE358 fills a
// cell, and when the cell holds a block it recurses (0x08AAECB0) on the next cell and releases the blocks (0x08B89054, 0x08B60804 and
// 0x08B8542C when the header is not the empty one); the second pass is 0x08AAE224. Returns dest in v0.
void func_08AAECB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 empty = 0x08D74FD0u;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x2Cu}, {17u, 0x24u}, {18u, 0x28u}, {16u, 0x20u}, {20u, 0x30u}, {21u, 0x34u}, {31u, 0x38u}});
    ctx.gpr[19] = empty;
    ctx.gpr[20] = source;
    ctx.gpr[18] = dest;
    put(rt, dest, empty + 0xCu);
    call_set(rt, ctx, 0x08AAE358u, {frame.at(0x10u), ctx.gpr[5]});
    const u32 first = word(rt, frame.at(0x10u));
    ctx.gpr[16] = first;
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
    if (first != 0) {
        const u32 tail = frame.at(0x8u);
        call_set(rt, ctx, 0x08AAE358u, {tail, source});
        const u32 r = word(rt, frame.at(0x8u));
        if (r == 0) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39A4u});
        call_set(rt, ctx, 0x08AAECB0u, {frame.at(0xCu), r});
        call_set(rt, ctx, 0x08B89054u, {dest, frame.at(0xCu)});
        const u32 block = word(rt, frame.at(0xCu));
        const u32 header = block - 0xCu;
        ctx.gpr[4] = block - 4u;
        if (header != empty) {
            const u32 count = call_set(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu});
            ctx.gpr[4] = header;
            if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0x1u)});
        }
        call_set(rt, ctx, 0x08A5B9ECu, {tail});
        call_set(rt, ctx, 0x08BEED1Cu, {dest, 0x08CB39C8u, 2u});
    }
    ctx.gpr[16] = frame.at(0x4u);
    call_set(rt, ctx, 0x08AAE224u, {frame.at(0x4u), source});
    call_set(rt, ctx, 0x08B89054u, {dest, frame.at(0x4u)});
    const u32 block2 = word(rt, frame.at(0x4u));
    const u32 header2 = block2 - 0xCu;
    if (header2 != empty) {
        const u32 count2 = call_set(rt, ctx, 0x08B60804u, {block2 - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count2) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header2, frame.at(0x0u)});
    }
    ctx.gpr[2] = dest;
}

void func_08A95220(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x14u), G[17]); G[22] = G[5]; G[20] = G[7]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[18] = G[4]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[20]); G[19] = G[2]; if (G[16] == 0u) { G[4] = 0x08CB211Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[19] + G[2]; G[4] = frame.at(0u); G[21] = G[2]; call_here(rt, ctx, 0x08A951B8u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CB2180u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[18]); G[5] = word(rt, G[17]); G[4] = G[18]; G[2] = word(rt, G[3] + 0xDCu); G[16] = word(rt, G[5] + 0xE0u); G[5] = 0u; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[17]; G[5] = 0u; G[7] = G[19]; call_here(rt, ctx, G[16]); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CB2180u; call_here(rt, ctx, 0x08A5BB7Cu); } G[2] = word(rt, G[17]); G[16] = word(rt, G[20]); G[18] = word(rt, G[2] + 0xE0u); if (G[16] == 0u) { G[4] = 0x08CB211Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[17]; G[5] = G[19]; G[7] = G[21]; call_here(rt, ctx, G[18]); G[5] = word(rt, frame.at(0u)); if (G[22] != frame.at(0u)) { G[4] = G[22]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[21] = word(rt, frame.at(0x24u)); G[17] = word(rt, frame.at(0x14u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_306
} // namespace gt::game

#define HOT306(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_306::name, gt::ReturnKind::kind)
HOT306(0x08AAECB0u, func_08AAECB0, Word);
// HOT306(0x08A95220u, func_08A95220, Word);  // no comparable synthetic case yet
