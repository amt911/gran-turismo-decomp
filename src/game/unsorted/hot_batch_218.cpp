// Hot batch 218: fifty-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_218 {
namespace {

using namespace gt::game::hot;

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

// Writes four (x, y) float pairs, 8 bytes apart, at element a1 .. a1 + 3 of the table at +table_offset of the 12-byte entry picked by
// bit `bit` of the word at self+0x140 (self + 12 * bit). Element a1 gets y0 (f13) and x0 (f12); a1+1 gets y0 and x0 + f14; a1+2 gets
// x0 + f14 and y0 + f15; a1+3 gets y0 + f15 and x0 (f0). Every float add is `+ 0.0` where the asm adds f0 (keeps -0.0 as the asm does).
void write_four_pairs(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, unsigned bit, u32 table_offset) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const float zero = 0.0f;
    const auto selector = [&]() { return (word(rt, self + 0x140u) >> bit) & 1u; };
    const auto pair_at = [&](u32 element) { return word(rt, self + 12u * selector() + table_offset) + 8u * element; };
    const float x0 = ctx.fpr[12];
    const float y0 = ctx.fpr[13];
    const float x1 = x0 + ctx.fpr[14];
    const float y1 = y0 + ctx.fpr[15];
    put_float(rt, pair_at(index) + 4u, y0 + zero);
    put_float(rt, pair_at(index), x0 + zero);
    put_float(rt, pair_at(index + 1u) + 4u, y0 + zero);
    put_float(rt, pair_at(index + 1u), x1);
    put_float(rt, pair_at(index + 2u), x1);
    put_float(rt, pair_at(index + 2u) + 4u, y1);
    put_float(rt, pair_at(index + 3u) + 4u, y1);
    put_float(rt, pair_at(index + 3u), x0 + zero);
    ctx.fpr[0] = x0 + zero;
    ctx.fpr[1] = y0 + zero;
    ctx.fpr[12] = x1;
    ctx.fpr[13] = y1;
    ctx.gpr[2] = pair_at(index + 3u);
    ctx.gpr[3] = self + 12u * selector();
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_218
} // namespace gt::game

#define HOT218(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_218::name, gt::ReturnKind::kind)
// HOT218(0x08828024u, func_08828024, Word);  // no comparable synthetic case yet
// HOT218(0x089F9234u, func_089F9234, Word);  // no comparable synthetic case yet
// HOT218(0x08A5E338u, func_08A5E338, Word);  // no comparable synthetic case yet
// HOT218(0x088280F8u, func_088280F8, Word);  // no comparable synthetic case yet
// HOT218(0x088281CCu, func_088281CC, Word);  // no comparable synthetic case yet
// HOT218(0x088282A0u, func_088282A0, Word);  // no comparable synthetic case yet
// HOT218(0x089F9308u, func_089F9308, Word);  // no comparable synthetic case yet
// HOT218(0x08A5E40Cu, func_08A5E40C, Word);  // no comparable synthetic case yet
// HOT218(0x08A835B0u, func_08A835B0, Word);  // no comparable synthetic case yet
// HOT218(0x08A83684u, func_08A83684, Word);  // no comparable synthetic case yet
// HOT218(0x0880E024u, func_0880E024, Float);  // no comparable synthetic case yet
// HOT218(0x0886A464u, func_0886A464, Word);  // no comparable synthetic case yet
// HOT218(0x0886BB40u, func_0886BB40, Word);  // no comparable synthetic case yet
// HOT218(0x088725E4u, func_088725E4, Word);  // no comparable synthetic case yet
// HOT218(0x0888B88Cu, func_0888B88C, Word);  // no comparable synthetic case yet
// HOT218(0x088BF978u, func_088BF978, Word);  // no comparable synthetic case yet
// HOT218(0x08A22090u, func_08A22090, Word);  // no comparable synthetic case yet
// HOT218(0x08A78A4Cu, func_08A78A4C, Word);  // no comparable synthetic case yet
// HOT218(0x08A8B410u, func_08A8B410, Word);  // no comparable synthetic case yet
// HOT218(0x08AB6E80u, func_08AB6E80, Word);  // no comparable synthetic case yet
// HOT218(0x08BA6470u, func_08BA6470, Word);  // no comparable synthetic case yet
// HOT218(0x08C206DCu, func_08C206DC, Word);  // no comparable synthetic case yet
// HOT218(0x08C40088u, func_08C40088, Word);  // no comparable synthetic case yet
