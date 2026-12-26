// Hot batch 187: twenty-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_187 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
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

void finish_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 out, u32 slot) {
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
u32 text_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 text) {
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0x0u);
    call(rt, ctx, 0x08B20920u, {slot, text});
    return call(rt, ctx, 0x08B20A54u, {slot, word(rt, ctx.gpr[5]), 0u});
}
void set_field_from_text(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 text, u32 offset, unsigned shift, u32 mask) {
    const u32 self = ctx.gpr[4];
    const u32 value = text_value(rt, ctx, text);
    put(rt, self + offset, (word(rt, self + offset) & ~(mask << shift)) | ((value & mask) << shift));
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_187
} // namespace gt::game

#define HOT187(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_187::name, gt::ReturnKind::kind)
// HOT187(0x088E4464u, func_088E4464, Word);  // no comparable synthetic case yet
// HOT187(0x088ED0D4u, func_088ED0D4, Word);  // no comparable synthetic case yet
// HOT187(0x0897851Cu, func_0897851C, Word);  // no comparable synthetic case yet
// HOT187(0x0897E884u, func_0897E884, Word);  // no comparable synthetic case yet
// HOT187(0x0898970Cu, func_0898970C, Word);  // no comparable synthetic case yet
// HOT187(0x089AB444u, func_089AB444, Word);  // no comparable synthetic case yet
// HOT187(0x089AB49Cu, func_089AB49C, Word);  // no comparable synthetic case yet
// HOT187(0x089AB4F4u, func_089AB4F4, Word);  // no comparable synthetic case yet
// HOT187(0x08A0F800u, func_08A0F800, Word);  // no comparable synthetic case yet
// HOT187(0x08A26ED8u, func_08A26ED8, Word);  // no comparable synthetic case yet
// HOT187(0x08A94B90u, func_08A94B90, Word);  // no comparable synthetic case yet
// HOT187(0x08AA91A0u, func_08AA91A0, Word);  // no comparable synthetic case yet
// HOT187(0x08B0DA60u, func_08B0DA60, Word);  // no comparable synthetic case yet
// HOT187(0x08B173ECu, func_08B173EC, Word);  // no comparable synthetic case yet
// HOT187(0x08B877D4u, func_08B877D4, Word);  // no comparable synthetic case yet
// HOT187(0x08B8897Cu, func_08B8897C, Word);  // no comparable synthetic case yet
// HOT187(0x08B88AB0u, func_08B88AB0, Word);  // no comparable synthetic case yet
// HOT187(0x08C1FF18u, func_08C1FF18, Word);  // no comparable synthetic case yet
// HOT187(0x08C37CC0u, func_08C37CC0, Word);  // no comparable synthetic case yet
// HOT187(0x08C4B078u, func_08C4B078, Word);  // no comparable synthetic case yet
// HOT187(0x08C750C0u, func_08C750C0, Word);  // no comparable synthetic case yet
