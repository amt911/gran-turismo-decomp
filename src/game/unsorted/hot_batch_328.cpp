// Hot batch 328: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyg.py: labels and gotos over the same register-level operations as bodyx), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
// 0x08B5CC1C, 0x08C78CC0 are rewritten as structured C from the disassembly (structured rewrites, batch 90) and registered: the synthetic gate compares them in the garage / challenge / dirt / manual / challenge2 scenes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_328 {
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

// 0x08C76E74 (a0 = a buffered input stream, a1 = a character or -1): pushes a character back. Fails with -1 unless the stream's mode word +0x2C has bit 8 and the
// byte +0x82 is clear. The previous character is the byte before the read position +8 when the position is past the start +4 (the position moves back), else the
// one the virtual +0x10 (the frame record at +0x20, then the virtual +0x24) gives (-1 from either is a failure). Then -1 as the character gives 0, the character
// matching the previous one gives itself, a stream already in pushback mode (byte +0x8C) gives -1; otherwise the pushback buffer (+0x83) takes over the stream
// bookkeeping (+0x84 / +0x88 / +0xC) and the character is stored. v0 = the answer.
void push_back_character(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 character = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x44u}, {16u, 0x40u}, {31u, 0x50u}, {19u, 0x4Cu}, {18u, 0x48u}});
    const auto finish = [&](u32 value) {
        ctx.gpr[2] = value;
        ctx.gpr[3] = value;
    };
    if ((word(rt, self + 0x2Cu) & 8u) == 0u || rt.memory().load8(self + 0x82u) != 0u) return finish(0xFFFFFFFFu);
    const u32 begin = word(rt, self + 4u);
    const u32 position = word(rt, self + 8u);
    const u32 pushback_active = rt.memory().load8(self + 0x8Cu);
    u32 previous;
    if (begin < position) {
        put(rt, self + 8u, position - 1u);
        previous = rt.memory().load8(position - 1u);
    } else {
        const u32 vtable = word(rt, self);
        ctx.gpr[2] = vtable;
        ctx.gpr[3] = word(rt, vtable + 0x10u);
        call_set(rt, ctx, ctx.gpr[3], {frame.at(0x20u), self, 0xFFFFFFFFu, 0xFFFFFFFFu, 1u, 0x18u});
        if (word(rt, frame.at(0x20u)) == 0xFFFFFFFFu && word(rt, frame.at(0x24u)) == 0xFFFFFFFFu) return finish(0xFFFFFFFFu);
        previous = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x24u), {self});
        if (previous == 0xFFFFFFFFu) return finish(0xFFFFFFFFu);
    }
    if (character == 0xFFFFFFFFu) return finish(0u);
    if (character == previous) return finish(character);
    if (pushback_active != 0u) return finish(0xFFFFFFFFu);
    if (rt.memory().load8(self + 0x8Cu) != 0u) {
        const u32 target = word(rt, self + 8u);
        rt.memory().store8(self + 0x81u, 1u);
        rt.memory().store8(target, static_cast<std::uint8_t>(character));
        return finish(character);
    }
    const u32 read_position = word(rt, self + 8u);
    const u32 saved_limit = word(rt, self + 0xCu);
    const u32 buffer = self + 0x83u;
    put(rt, self + 0x88u, saved_limit);
    put(rt, self + 0x84u, read_position);
    put(rt, self + 0xCu, self + 0x84u);
    rt.memory().store8(self + 0x8Cu, 1u);
    put(rt, self + 4u, buffer);
    put(rt, self + 8u, buffer);
    rt.memory().store8(self + 0x81u, 1u);
    rt.memory().store8(buffer, static_cast<std::uint8_t>(character));
    return finish(character);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08C76E74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    push_back_character(rt, ctx);
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_328
} // namespace gt::game

#define HOT328(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_328::name, gt::ReturnKind::kind)
// HOT328(0x08BD44C4u, func_08BD44C4, Word);  // no comparable synthetic case yet
// HOT328(0x08BD48FCu, func_08BD48FC, Word);  // no comparable synthetic case yet
HOT328(0x08C76E74u, func_08C76E74, Word);
// HOT328(0x08C7A274u, func_08C7A274, Word);  // no comparable synthetic case yet
// HOT328(0x08B480C0u, func_08B480C0, Word);  // no comparable synthetic case yet
// HOT328(0x08B76638u, func_08B76638, Word);  // no comparable synthetic case yet
