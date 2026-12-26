// Hot batch 221: fifty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_221 {
namespace {

using namespace gt::game::hot;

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

// Helper for 08A06B1C and 08A06BF8: builds a record at sp+0x20 (vtable 0x08CCE190, four 1.0 floats, two -1 words) and calls the
// slot-8 method of the object in a1 with a1 = sp+4; then, unless the returned pointer minus 0xC is the static 0x08D74FD0, releases
// it through 0x08B60804 (asserting through 0x08B8542C when that returns <= 0); finally calls final_target with a0 = the caller's a0
// and a1 = the record.
void release_record_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 final_target) {
    const u32 owner = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 object = 0x08D74FD0u;
    const u32 record = frame.at(0x20u);
    put(rt, frame.at(0x8u), object + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(rt, frame.at(0x20u), 1.0f);
    put(rt, frame.at(0x4u), 0x08CCE190u);
    put_float(rt, frame.at(0x2Cu), 1.0f);
    put_float(rt, frame.at(0x28u), 1.0f);
    put_float(rt, frame.at(0x24u), 1.0f);
    put(rt, frame.at(0x10u), record);
    const u32 vtable = word(rt, argument);
    call_set(rt, ctx, word(rt, vtable + 0x8u), {argument, frame.at(0x4u), vtable});
    const u32 result = word(rt, frame.at(0x8u));
    const u32 self = result - 0xCu;
    put(rt, frame.at(0x4u), 0x08CCD990u);
    if (self != object) {
        const s32 status = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {result - 0x4u, 0xFFFFFFFFu}));
        ctx.gpr[4] = self;
        ctx.gpr[5] = frame.at(0x0u);
        if (status <= 0) call_set(rt, ctx, 0x08B8542Cu, {self, frame.at(0x0u)});
    }
    call_set(rt, ctx, final_target, {owner, record});
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_221
} // namespace gt::game

#define HOT221(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_221::name, gt::ReturnKind::kind)
// HOT221(0x08A06BF8u, func_08A06BF8, Word);  // no comparable synthetic case yet
// HOT221(0x0882E8B0u, func_0882E8B0, Word);  // no comparable synthetic case yet
// HOT221(0x089C0EA8u, func_089C0EA8, Word);  // no comparable synthetic case yet
// HOT221(0x089C1440u, func_089C1440, Word);  // no comparable synthetic case yet
