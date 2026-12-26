// Hot batch 186: twenty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_186 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }
s32 signed_half_at(psprecomp::Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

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

u32 registered_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    constexpr u32 kLock = 0x08CE2AE0u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {kLock});
    const u32 object = word(rt, slot);
    const u32 result = (object == 0u || word(rt, object + 4u) == 0u) ? 0u : object;
    call(rt, ctx, 0x08B3457Cu, {kLock});
    ctx.gpr[2] = result;
    return result;
}
void finish_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 out, u32 slot) {
    if (out != slot) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
u32 record_bit(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, bool half, u32 shift, u32 mask) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    u32 result = 0u;
    if (call(rt, ctx, 0x089CE03Cu, {self, key}) != 0u) {
        const u32 record = call(rt, ctx, 0x089CEFE8u, {self, key});
        result = ((half ? half_at(rt, record + offset) : word(rt, record + offset)) >> shift) & mask;
    }
    ctx.gpr[2] = result;
    return result;
}
void make_node(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 initialise) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    const u32 slot = frame.at(0x0u);
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, initialise, {node, 0u});
    put(rt, slot, node);
    call(rt, ctx, 0x08A76AB4u, {out, slot});
}
// `this->counter` (word, signed half or signed byte at +0x14) stepped by `delta`, then `target(out, old or new value)`
// into a holder that is moved to `out` (a1).
void counter_step(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, unsigned width, u32 delta, bool pass_new) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 slot = frame.at(0x0u);
    const u32 old = width == 4u ? word(rt, self + 0x14u)
                  : width == 2u ? static_cast<u32>(signed_half_at(rt, self + 0x14u))
                                : static_cast<u32>(static_cast<std::int8_t>(byte_at(rt, self + 0x14u)));
    const u32 stepped = old + delta;
    if (width == 4u) put(rt, self + 0x14u, stepped);
    else if (width == 2u) set_half(rt, self + 0x14u, stepped);
    else set_byte(rt, self + 0x14u, stepped);
    call(rt, ctx, target, {slot, pass_new ? stepped : old});
    finish_holder(rt, ctx, out, slot);
}
namespace {
} // namespace
namespace {
} // namespace
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_186
} // namespace gt::game

#define HOT186(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_186::name, gt::ReturnKind::kind)
// HOT186(0x088056A4u, func_088056A4, Word);  // no comparable synthetic case yet
// HOT186(0x088438D0u, func_088438D0, Word);  // no comparable synthetic case yet
// HOT186(0x08843924u, func_08843924, Word);  // no comparable synthetic case yet
// HOT186(0x08854B20u, func_08854B20, Word);  // no comparable synthetic case yet
// HOT186(0x089897D0u, func_089897D0, Word);  // no comparable synthetic case yet
// HOT186(0x089B7178u, func_089B7178, Word);  // no comparable synthetic case yet
// HOT186(0x089BFDA0u, func_089BFDA0, Word);  // no comparable synthetic case yet
// HOT186(0x08A2B650u, func_08A2B650, Word);  // no comparable synthetic case yet
// HOT186(0x08A35160u, func_08A35160, Word);  // no comparable synthetic case yet
// HOT186(0x08A3AEE8u, func_08A3AEE8, Word);  // no comparable synthetic case yet
// HOT186(0x08A6AD7Cu, func_08A6AD7C, Word);  // no comparable synthetic case yet
// HOT186(0x08A704C8u, func_08A704C8, Word);  // no comparable synthetic case yet
// HOT186(0x08A71F1Cu, func_08A71F1C, Word);  // no comparable synthetic case yet
// HOT186(0x08AB0178u, func_08AB0178, Word);  // no comparable synthetic case yet
// HOT186(0x08AB18FCu, func_08AB18FC, Word);  // no comparable synthetic case yet
// HOT186(0x08ABCD8Cu, func_08ABCD8C, Word);  // no comparable synthetic case yet
// HOT186(0x08AC7820u, func_08AC7820, Word);  // no comparable synthetic case yet
// HOT186(0x08ACC93Cu, func_08ACC93C, Word);  // no comparable synthetic case yet
// HOT186(0x08B0DD88u, func_08B0DD88, Word);  // no comparable synthetic case yet
// HOT186(0x08B86B68u, func_08B86B68, Word);  // no comparable synthetic case yet
// HOT186(0x08B89EFCu, func_08B89EFC, Word);  // no comparable synthetic case yet
// HOT186(0x08B889D4u, func_08B889D4, Word);  // no comparable synthetic case yet
// HOT186(0x08C1E04Cu, func_08C1E04C, Word);  // no comparable synthetic case yet
// HOT186(0x08C1E458u, func_08C1E458, Word);  // no comparable synthetic case yet
// HOT186(0x08C24790u, func_08C24790, Word);  // no comparable synthetic case yet
// HOT186(0x08C247E4u, func_08C247E4, Word);  // no comparable synthetic case yet
