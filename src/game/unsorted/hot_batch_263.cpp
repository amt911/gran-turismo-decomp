// Hot batch 263: small functions no route reaches, written by hand from `tools.disasm` and verified by synthetic
// cases (jump tables on a code, a bit-by-bit callback dispatch, a float formula around two calls, a resource open
// and calls with a zeroed float argument).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_263 {
namespace {

using namespace gt::game::hot;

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

// 0x08926140 (f12 = x): calls 0x08B66604 with x / 2 * 0x3C8EFA35 (pi / 180); takes 1 / its result, times 0x3ED1F42C and
// 0x4013CD46, as 1 / that, the argument of 0x08B65F0C; answers twice that result times 0x42652EE1 (180 / pi).
void func_08926140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0u), ctx.gpr[31]);
    const float half_input = ctx.fpr[12] * 0.5f;
    ctx.fpr[12] = half_input * std::bit_cast<float>(0x3C8EFA35u);
    call_here(rt, ctx, 0x08B66604u);
    const float inverse = 1.0f / ctx.fpr[0];
    const float scale = (inverse * std::bit_cast<float>(0x3ED1F42Cu)) * std::bit_cast<float>(0x4013CD46u);
    ctx.fpr[12] = 1.0f / scale;
    call_here(rt, ctx, 0x08B65F0Cu);
    const float doubled = ctx.fpr[0] + ctx.fpr[0];
    ctx.fpr[0] = doubled * std::bit_cast<float>(0x42652EE1u);
}
// 0x08B59118 (a0 = the object, a1 = a bit mask): clears the mask's bits in the word at object + 0x6C. For each bit of the mask
// that was set, from the highest down, calls the handler word at 0x08CE0E50 - 4 * (leading zeros of the rest) with a0 = the
// object and a1 = the handler. Answers the leading-zero count of the last bits (32 after the last bit). Nothing to clear: no call,
// v0 untouched.
void func_08B59118(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto clz = [](std::uint32_t x) { return x == 0u ? 32u : static_cast<std::uint32_t>(__builtin_clz(x)); };
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = ctx.gpr[4];
    const u32 mask = ctx.gpr[5];
    const u32 flags = word(rt, object + 0x6Cu);
    ctx.gpr[3] = flags;
    ctx.gpr[18] = object;
    u32 bits = flags & mask;
    ctx.gpr[16] = bits;
    if (bits == 0u) return;
    put(rt, object + 0x6Cu, ~mask & flags);
    ctx.gpr[17] = 0x08CE0E54u;
    u32 shift = clz(bits);
    do {
        const u32 entry = ctx.gpr[17] - (shift << 2);
        const u32 handler = word(rt, entry - 4u);
        ctx.gpr[3] = entry;
        ctx.gpr[2] = bits << (shift & 31u);
        bits = ctx.gpr[2] << 1;
        ctx.gpr[16] = bits;
        ctx.gpr[17] = entry - 4u;
        ctx.gpr[4] = object;
        ctx.gpr[5] = handler;
        call_here(rt, ctx, handler);
        shift = clz(bits);
    } while (bits != 0u);
    ctx.gpr[2] = shift;
}

// 0x08949D40 (a0 = a record: +0x8 the object, +0xC the sub-object): f0 = 0.0, then for the sub-object's kind byte (+0x270, below
// 12; the jump table at 0x08C8B3B8 gives the handler) the float: 0x08949D78 takes object +0x600, 0x08949D80 object +0x5FC,
// 0x08949D88 (object +0x5FC + object +0x600) * 0.5, 0x08949DA4 object +0x600 + (sub-object +0x278) * (object +0x5FC - object +0x600).
// Any other kind, or one at 12 and above, leaves 0.
void func_08949D40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 sub = word(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = 0.0f;
    const u32 kind = load8(sub + 0x270u);
    if (kind >= 0xCu) return;
    switch (word(rt, 0x08C8B3B8u + (kind << 2))) {
    case 0x08949D78u: ctx.fpr[0] = float_at(rt, object + 0x600u); break;
    case 0x08949D80u: ctx.fpr[0] = float_at(rt, object + 0x5FCu); break;
    case 0x08949D88u: ctx.fpr[0] = (float_at(rt, object + 0x5FCu) + float_at(rt, object + 0x600u)) * 0.5f; break;
    case 0x08949DA4u: {
        const float first = float_at(rt, object + 0x600u);
        const float second = float_at(rt, object + 0x5FCu);
        const float weight = float_at(rt, sub + 0x278u);
        ctx.fpr[0] = first + weight * (second - first);
        break;
    }
    default: break;
    }
}
void func_08B2F774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[5] < 0xEu ? ctx.gpr[5] : 0u;
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_263
} // namespace gt::game

#define HOT263(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_263::name, gt::ReturnKind::kind)
HOT263(0x08926140u, func_08926140, Float);
HOT263(0x08B59118u, func_08B59118, Word);
HOT263(0x08949D40u, func_08949D40, Float);
HOT263(0x08B2F774u, func_08B2F774, Word);
