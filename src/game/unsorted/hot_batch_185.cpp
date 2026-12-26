// Hot batch 185: twenty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_185 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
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

u32 compare_with_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 absent) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    u32 result = absent;
    if (other != 0u) {
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, self) + 0xCu), {self});
        result = call(rt, ctx, 0x08B7B8C4u, {value, other}) == 0u ? 1u : 0u;
    }
    ctx.gpr[2] = result;
    return result;
}
u32 make_listener(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 factory, u32 vtable) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 1u;
    if (ctx.gpr[4] == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (ctx.gpr[5] == 0xFFFFu) {
            const u32 object = call(rt, ctx, factory);
            put(rt, object + 8u, call(rt, ctx, 0x08B9BF48u));
            put(rt, object + 4u, vtable);
            ctx.gpr[2] = vtable;
        }
    }
    return ctx.gpr[2];
}
// Stores `vtable` at a0 and, when the object at a0 + 8 exists, calls its virtual at +4 with that object in a0 (v1 = its vtable);
// then a0 = the first object, s0/s1 are restored and the code tail-jumps to 0x08B5C280.
void set_vtable_then_child(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[17] = self;
        ctx.gpr[2] = vtable;
        ctx.gpr[4] = word(rt, self + 8u);
        put(rt, self, vtable);
        if (ctx.gpr[4] != 0u) {
            ctx.gpr[3] = word(rt, ctx.gpr[4]);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 4u);
            call_here(rt, ctx, ctx.gpr[2]);
        }
        ctx.gpr[4] = ctx.gpr[17];
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    jump(ctx, 0x08B5C280u);
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_185
} // namespace gt::game

#define HOT185(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_185::name, gt::ReturnKind::kind)
// HOT185(0x08875D60u, func_08875D60, Word);  // a synthetic case mismatched: to fix
// HOT185(0x088A9DF8u, func_088A9DF8, Word);  // no comparable synthetic case yet
// HOT185(0x088B1418u, func_088B1418, Word);  // no comparable synthetic case yet
// HOT185(0x088E47B4u, func_088E47B4, Word);  // no comparable synthetic case yet
// HOT185(0x08925C2Cu, func_08925C2C, Float);  // no comparable synthetic case yet
// HOT185(0x08938088u, func_08938088, Word);  // no comparable synthetic case yet
// HOT185(0x08993F1Cu, func_08993F1C, Word);  // no comparable synthetic case yet
// HOT185(0x0899A490u, func_0899A490, Word);  // no comparable synthetic case yet
// HOT185(0x08A003F8u, func_08A003F8, Word);  // no comparable synthetic case yet
// HOT185(0x08A205ACu, func_08A205AC, Word);  // no comparable synthetic case yet
// HOT185(0x08A2B6A4u, func_08A2B6A4, Word);  // no comparable synthetic case yet
// HOT185(0x08A2B8D8u, func_08A2B8D8, Word);  // no comparable synthetic case yet
// HOT185(0x08A3D8F0u, func_08A3D8F0, Word);  // no comparable synthetic case yet
// HOT185(0x08A4A350u, func_08A4A350, Word);  // no comparable synthetic case yet
// HOT185(0x08A612C0u, func_08A612C0, Word);  // no comparable synthetic case yet
// HOT185(0x08AA8F38u, func_08AA8F38, Word);  // no comparable synthetic case yet
// HOT185(0x08AB6F7Cu, func_08AB6F7C, Word);  // no comparable synthetic case yet
// HOT185(0x08AB7054u, func_08AB7054, Word);  // no comparable synthetic case yet
// HOT185(0x08B10C74u, func_08B10C74, Word);  // no comparable synthetic case yet
// HOT185(0x08B2235Cu, func_08B2235C, Word);  // no comparable synthetic case yet
// HOT185(0x08B15360u, func_08B15360, Word);  // no comparable synthetic case yet
// HOT185(0x08B31A64u, func_08B31A64, Word);  // no comparable synthetic case yet
// HOT185(0x08BA7EE4u, func_08BA7EE4, Word);  // no comparable synthetic case yet
// HOT185(0x08BA8114u, func_08BA8114, Word);  // no comparable synthetic case yet
// HOT185(0x08BA8164u, func_08BA8164, Word);  // no comparable synthetic case yet
// HOT185(0x08BC099Cu, func_08BC099C, Word);  // no comparable synthetic case yet
// HOT185(0x08C24F48u, func_08C24F48, Word);  // no comparable synthetic case yet
// HOT185(0x08C50744u, func_08C50744, Word);  // no comparable synthetic case yet
// HOT185(0x08C6B8ACu, func_08C6B8AC, Word);  // no comparable synthetic case yet
// HOT185(0x08C6C51Cu, func_08C6C51C, Word);  // no comparable synthetic case yet
// HOT185(0x08C6D258u, func_08C6D258, Word);  // no comparable synthetic case yet
// HOT185(0x08C6E03Cu, func_08C6E03C, Word);  // no comparable synthetic case yet
// HOT185(0x08C751C8u, func_08C751C8, Word);  // no comparable synthetic case yet
// HOT185(0x08C75218u, func_08C75218, Word);  // no comparable synthetic case yet
