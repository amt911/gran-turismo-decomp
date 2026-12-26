// Hot batch 209: forty-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_209 {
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
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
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
namespace {
} // namespace

// Walks the children of a node (child pointers at +4, a list of extra words at +8, ended by a zero) and calls itself on
// each with the same wanted node and its extra word added; on the wanted node it calls the object's vtable slot +0xC
// instead and adds the extra to v0. Four instances of one template: they differ only in the function they call back.
void find_in_tree(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 itself) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 wanted = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    if (node == wanted) {
        const u32 vtable = word(rt, self);
        ctx.gpr[3] = vtable;
        call_here(rt, ctx, word(rt, vtable + 0xCu));
        ctx.gpr[2] += extra;
        return;
    }
    ctx.gpr[2] = 0u;
    u32 cursor = word(rt, node + 4u);
    if (cursor != 0u) {
        ctx.gpr[2] = word(rt, cursor);
        u32 extra_slot = word(rt, node + 8u);
        if (ctx.gpr[2] != 0u) {
            for (;;) {
                const u32 child = ctx.gpr[2];
                call_args(rt, ctx, itself, {self, child, wanted, word(rt, extra_slot) + extra});
                cursor += 4u;
                extra_slot += 4u;
                if (ctx.gpr[2] != 0u) break;
                ctx.gpr[2] = word(rt, cursor);
                if (ctx.gpr[2] == 0u) break;
            }
        }
    }
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_209
} // namespace gt::game

#define HOT209(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_209::name, gt::ReturnKind::kind)
// HOT209(0x08A3FB80u, func_08A3FB80, Word);  // no comparable synthetic case yet
// HOT209(0x08A3FD58u, func_08A3FD58, Word);  // no comparable synthetic case yet
// HOT209(0x0885FCA4u, func_0885FCA4, Word);  // no comparable synthetic case yet
// HOT209(0x0886E648u, func_0886E648, Word);  // no comparable synthetic case yet
// HOT209(0x0888CAFCu, func_0888CAFC, DoubleWord);  // no comparable synthetic case yet
// HOT209(0x088B3D38u, func_088B3D38, Word);  // no comparable synthetic case yet
// HOT209(0x088EC56Cu, func_088EC56C, Word);  // no comparable synthetic case yet
// HOT209(0x0893A4ACu, func_0893A4AC, Word);  // no comparable synthetic case yet
// HOT209(0x0896BABCu, func_0896BABC, Word);  // no comparable synthetic case yet
// HOT209(0x08A411A8u, func_08A411A8, Word);  // no comparable synthetic case yet
// HOT209(0x08A5E7BCu, func_08A5E7BC, Word);  // no comparable synthetic case yet
// HOT209(0x08A5E86Cu, func_08A5E86C, Word);  // no comparable synthetic case yet
// HOT209(0x08A5E9CCu, func_08A5E9CC, Word);  // no comparable synthetic case yet
// HOT209(0x08A83960u, func_08A83960, Word);  // no comparable synthetic case yet
// HOT209(0x08A83A10u, func_08A83A10, Word);  // no comparable synthetic case yet
// HOT209(0x08A83B70u, func_08A83B70, Word);  // no comparable synthetic case yet
// HOT209(0x08A840F4u, func_08A840F4, Word);  // no comparable synthetic case yet
// HOT209(0x08AC7548u, func_08AC7548, Word);  // no comparable synthetic case yet
// HOT209(0x08B471FCu, func_08B471FC, Word);  // no comparable synthetic case yet
// HOT209(0x08C20F98u, func_08C20F98, Word);  // no comparable synthetic case yet
