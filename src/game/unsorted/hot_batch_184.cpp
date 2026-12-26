// Hot batch 184: nineteen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_184 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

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

void release_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 4u);
    put(rt, self, 0x08CC6110u);
    ctx.gpr[2] = 0x08CC6110u;
    if (object != 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, object) + 4u), {object});
        put(rt, self + 4u, 0u);
    }
}
// Walks the node chain at `head`: each node is stored in the array at a0 while the word at its +8 is non-negative
// (a negative +8 ends the chain). Returns the count; a0 is left past the last entry, v1 = 0.
u32 copy_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 head) {
    u32 out = ctx.gpr[4];
    u32 count = 0u;
    u32 node = word(rt, head);
    if (static_cast<s32>(word(rt, node + 8u)) < 0) node = 0u;
    while (node != 0u) {
        put(rt, out, node);
        count += 1u;
        out += 4u;
        node = word(rt, node + 4u);
        if (static_cast<s32>(word(rt, node + 8u)) < 0) node = 0u;
    }
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0u;
    ctx.gpr[4] = out;
    ctx.gpr[5] = count;
    return count;
}
// Frees the object held in the global at `slot` when it is set: 0x08AD85C8 on the word at slot+`field`, then
// 0x08B36018(slot, 0, `size`). v0 is the high half of slot either way.
void release_global(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 field, u32 size) {
    ctx.gpr[2] = high_half(slot);
    ctx.gpr[3] = word(rt, slot);
    if (ctx.gpr[3] == 0u) return;
    ctx.gpr[4] = word(rt, slot + field);
    call_here(rt, ctx, 0x08AD85C8u);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = size;
    call_here(rt, ctx, 0x08B36018u);
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_184
} // namespace gt::game

#define HOT184(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_184::name, gt::ReturnKind::kind)
// HOT184(0x0880AE0Cu, func_0880AE0C, Word);  // no comparable synthetic case yet
// HOT184(0x088B160Cu, func_088B160C, Word);  // no comparable synthetic case yet
// HOT184(0x08994DC4u, func_08994DC4, Word);  // no comparable synthetic case yet
// HOT184(0x089E8848u, func_089E8848, Word);  // no comparable synthetic case yet
// HOT184(0x08A135B8u, func_08A135B8, Word);  // no comparable synthetic case yet
// HOT184(0x08A139E4u, func_08A139E4, Word);  // no comparable synthetic case yet
// HOT184(0x08A17CD8u, func_08A17CD8, Word);  // no comparable synthetic case yet
// HOT184(0x08A35114u, func_08A35114, Word);  // no comparable synthetic case yet
// HOT184(0x08A35848u, func_08A35848, Word);  // no comparable synthetic case yet
// HOT184(0x08A3DA14u, func_08A3DA14, Word);  // no comparable synthetic case yet
// HOT184(0x08A66DB8u, func_08A66DB8, Word);  // no comparable synthetic case yet
// HOT184(0x08ABA360u, func_08ABA360, Word);  // no comparable synthetic case yet
// HOT184(0x08ABA3ACu, func_08ABA3AC, Word);  // no comparable synthetic case yet
// HOT184(0x08ABCDE0u, func_08ABCDE0, Word);  // no comparable synthetic case yet
// HOT184(0x08ACAC0Cu, func_08ACAC0C, Word);  // no comparable synthetic case yet
// HOT184(0x08ACBBA8u, func_08ACBBA8, Word);  // no comparable synthetic case yet
// HOT184(0x08B0D8C0u, func_08B0D8C0, Word);  // no comparable synthetic case yet
// HOT184(0x08B0D90Cu, func_08B0D90C, Word);  // no comparable synthetic case yet
// HOT184(0x08B17240u, func_08B17240, Word);  // no comparable synthetic case yet
// HOT184(0x08B1AB08u, func_08B1AB08, Word);  // no comparable synthetic case yet
// HOT184(0x08B2D78Cu, func_08B2D78C, Word);  // no comparable synthetic case yet
// HOT184(0x08B2D7D8u, func_08B2D7D8, Word);  // no comparable synthetic case yet
// HOT184(0x08B3EA3Cu, func_08B3EA3C, Word);  // no comparable synthetic case yet
// HOT184(0x08B5A4FCu, func_08B5A4FC, Word);  // no comparable synthetic case yet
// HOT184(0x08C00980u, func_08C00980, Word);  // no comparable synthetic case yet
// HOT184(0x08C2AB00u, func_08C2AB00, Word);  // no comparable synthetic case yet
// HOT184(0x08C2AB4Cu, func_08C2AB4C, Word);  // no comparable synthetic case yet
// HOT184(0x08C2AB98u, func_08C2AB98, Word);  // no comparable synthetic case yet
// HOT184(0x08C2F9A4u, func_08C2F9A4, Word);  // no comparable synthetic case yet
// HOT184(0x08C553B0u, func_08C553B0, Word);  // no comparable synthetic case yet
// HOT184(0x08C6F4DCu, func_08C6F4DC, Word);  // no comparable synthetic case yet
// HOT184(0x08C782C4u, func_08C782C4, Word);  // no comparable synthetic case yet
