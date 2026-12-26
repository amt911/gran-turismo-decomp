// Hot batch 320: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyg.py: labels and gotos over the same register-level operations as bodyx), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
// Two of them (0x08B31000, 0x08B40DD8) are rewritten as structured C from the disassembly (structured rewrites, batch 89), the ones the synthetic gate compares;
// the other emitter bodies were never compared by it (registrations commented out or not comparable) and stay as they are.
// 0x08C72194 are rewritten as structured C from the disassembly (structured rewrites, batch 90) and registered: the synthetic gate compares them in the garage / challenge / dirt / manual / challenge2 scenes.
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
namespace hot_batch_320 {
namespace {

using namespace gt::game::hot;

// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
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

u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x089B7CF8 (a0 = the object, a1 = a pass-through argument, a2 = a pointer to a byte array, a3 = a limit; v0 as the registers leave it, or a tail call to 0x089B7C80(object,
// a1, 0)): with word(object + 0x124) set, walks the nodes of the list headed by word(word(object + 0x124) + 0xF4) (next node 0x08968A38) for at most min(a3, 0x08B2080C(object + 0x138))
// steps; the node whose index equals the word +0x138 and whose byte is set marks the walk. Every node whose word +0xE0 lacks bit 0x1000 is given its byte of the array through
// 0x08968850(node, byte) and counts a step. When a byte at the marked index was non-zero the walk ends with the tail call. v0 is the head word when the step count is 0 or less,
// 1 when the nodes ran out first, 0 when the steps did.
namespace {
} // namespace
// 0x08B059D0 (v0 = a byte, a1 = a record whose word +0 is a base, a2 = the address of a signed halfword x): the byte goes to the
// frame's first byte and the word there is passed as a stack value. The chain starts at word(a1) + 240 * x. For each node: 0x08BBBEC4 on
// node+0x38 (and on node+0x50 when the float at self+0x44 is above what it returns); bit 2 of the halfword at node+0xE2 is cleared when
// that float is <= the callee's float (the node+0x50 test with self+0x48 comes second), otherwise set. Then 0x08C46D74(node, frame+0x20,
// self) gives the next step: word(a1) + 240 * (its signed halfword), and 0 when that is negative. When the last clear happened the
// result is 0; otherwise the halfword at a2+2 gets 0x4000 and that value is returned.
void func_08B059D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 halfword = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}, {31u, 0x3Cu}});
    store8(frame.at(0u), ctx.gpr[2]);
    const u32 packed = word(rt, frame.at(0u));
    const u32 x = signed_half(rt, halfword);
    const u32 chain_start = word(rt, record) + ((x << 8) - (x << 4));
    // The original leaves these stack copies behind; the callee reads frame+0x20 and the loop reads 0x24 and 0x28.
    put(rt, frame.at(0x20u), packed);
    put(rt, frame.at(0x24u), record);
    put(rt, frame.at(0x28u), chain_start);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(8u), chain_start);
    put(rt, frame.at(4u), record);
    put(rt, frame.at(0x10u), packed);
    put(rt, frame.at(0x14u), record);
    put(rt, frame.at(0x18u), chain_start);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    bool keep = true;
    u32 cursor = chain_start;
    while (cursor != 0u) {
        call_set(rt, ctx, 0x08BBBEC4u, {cursor + 0x38u, cursor + 0x38u});
        if (float_at(rt, self + 0x44u) <= ctx.fpr[0]) {
            keep = false;
            store16(cursor + 0xE2u, ins(load16(cursor + 0xE2u), 0u, 2u));
        } else {
            call_set(rt, ctx, 0x08BBBEC4u, {cursor + 0x50u, cursor + 0x50u});
            if (float_at(rt, self + 0x48u) <= ctx.fpr[0]) {
                keep = false;
                store16(cursor + 0xE2u, ins(load16(cursor + 0xE2u), 0u, 2u));
            } else {
                store16(cursor + 0xE2u, load16(cursor + 0xE2u) | 4u);
            }
        }
        put(rt, frame.at(0x2Cu), cursor);
        const u32 returned = call_set(rt, ctx, 0x08C46D74u, {cursor, frame.at(0x20u), self});
        const s32 step_halfword = static_cast<std::int16_t>(returned);
        cursor = step_halfword < 0 ? 0u : word(rt, record) + ((static_cast<u32>(step_halfword) << 8) - (static_cast<u32>(step_halfword) << 4));
        put(rt, frame.at(0x28u), cursor);
    }
    if (keep) {
        const u32 bits = load16(halfword + 2u) | 0x4000u;
        store16(halfword + 2u, bits);
        ctx.gpr[2] = bits;
    } else {
        ctx.gpr[2] = 0u;
    }
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_320
} // namespace gt::game

#define HOT320(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_320::name, gt::ReturnKind::kind)
// HOT320(0x08978D3Cu, func_08978D3C, Word);  // no comparable synthetic case yet
HOT320(0x08B059D0u, func_08B059D0, Word);
