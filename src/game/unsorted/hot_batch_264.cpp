// Hot batch 264: small functions no route reaches, written by hand from `tools.disasm` and verified by synthetic
// cases (jump tables over value kinds that read a word, a 64-bit pair or a float converted to unsigned, a state
// table that sets flags, a code-to-string table and a float fill through a lookup call).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_264 {
namespace {

using namespace gt::game::hot;

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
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

// 0x08B613D8 (a0 = a code; v0 = a rodata address or 0): the code masked with 0x3D and reduced by 8 indexes the 0x35-entry jump table at 0x08C95E04
// (above it the answer is 0); its ten handlers each return one rodata address, the rest of the table pointing at the handler that returns 0.
void func_08B613D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = (ctx.gpr[4] & 0x3Du) - 0x8u;
    if (index >= 0x35u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 results[0x35] = {
        0x08CB5AB4u, 0x0u,        0x0u,        0x0u,        0x08CB5AC8u, 0x0u,        0x0u,        0x0u,        0x08CB5AACu, 0x08CB5AB0u,
        0x0u,        0x0u,        0x08CB5AC0u, 0x08CB5AC4u, 0x0u,        0x0u,        0x08CB5AB8u, 0x0u,        0x0u,        0x0u,
        0x08CB5ACCu, 0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,
        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,
        0x08CB5AACu, 0x0u,        0x0u,        0x0u,        0x08CB5AC0u, 0x0u,        0x0u,        0x0u,        0x08CB5ABCu, 0x0u,
        0x0u,        0x0u,        0x08CB5AA8u,
    };
    ctx.gpr[2] = results[index];
}
// 0x08909628 (a0 = the object; v0 = 1 when the kind at +0xC is 3 or 4, else 0): the object's word +4 is set to 1 and its byte +0x15 cleared; a kind
// below 7 selects one of the jump table's handlers at 0x08C8A578, whose cases touch the byte +1, the byte +0x14, the byte +0x15 and the word +4. A
// kind of 3 or 4 with a non-zero word +0x10 then sets the byte +0x15 and the word +4 to 1.
void func_08909628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 kind = word(rt, object + 0xCu);
    put(rt, object + 0x4u, 0x1u);
    store8(object + 0x15u, 0u);
    if (kind < 0x7u) {
        switch (kind) {
        case 0x1u:
            store8(object + 0x1u, 0u);
            break;
        case 0x2u:
            store8(object + 0x1u, 0x1u);
            break;
        case 0x3u:
        case 0x6u:
            store8(object + 0x14u, 0x1u);
            put(rt, object + 0x4u, 0x2u);
            break;
        case 0x4u:
            put(rt, object + 0x4u, 0x2u);
            store8(object + 0x14u, 0u);
            break;
        case 0x5u:
            store8(object + 0x14u, 0x1u);
            store8(object + 0x15u, 0x1u);
            put(rt, object + 0x4u, 0x1u);
            break;
        default:
            break;
        }
    }
    if (kind - 0x3u >= 0x2u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (word(rt, object + 0x10u) != 0u) {
        store8(object + 0x15u, 0x1u);
        put(rt, object + 0x4u, 0x1u);
    }
    ctx.gpr[2] = 0x1u;
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_264
} // namespace gt::game

#define HOT264(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_264::name, gt::ReturnKind::kind)
HOT264(0x08B613D8u, func_08B613D8, Word);
HOT264(0x08909628u, func_08909628, Word);
