// Main-session batch 1610: 30 functions drafted by hand from `tools.disasm` as structured C (draft only, unverified; the gate
// decides). Six keep their earlier drafts (func_08B102D0, func_08B1202C, func_08B28CD4, func_08BEF08C, func_088D5AC8,
// func_088D5D54) where the asm agrees with them. func_08ADB0D8 is re-drafted: its v0 is the value of the first lookup, not
// the block the second call receives. setjmp-like bodies are not drafted.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1610 {
namespace {

using namespace gt::game::hot;

// v0 / v1 / f0 of a call stay in the context like the callee left them: a callee that never writes v0 hands the caller's own
// value on, and a caller reads v1 after a `jal` that returns a 64-bit value.
inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                             std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                               std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A guest call with a0-a3 / t0-t3 set as the original sets them before the `jal`, in order.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                              std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// The same with $f12-$f15 as well.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                             std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
// Allegrex `wsbh`: the two bytes of each half swap places.
inline std::uint32_t swap_half_bytes(std::uint32_t value) {
    return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu);
}

// s0 / s1 are callee-saved and compared: the bodies that use them set them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(psprecomp::AllegrexContext &ctx) : ctx_(ctx), s0_(ctx.gpr[16]), s1_(ctx.gpr[17]) {}
    ~SavedRegisters() {
        ctx_.gpr[16] = s0_;
        ctx_.gpr[17] = s1_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t s0_;
    std::uint32_t s1_;
};

// --- forwarders and small stores -------------------------------------------------------------------------------------------

// 0x08AF4B1C (a0 = object): slot 8 of the object's vtable runs with a0 = a stack temporary, then func_08AF4B0C(temporary).

// 0x08B2BCA0 (a0 = object): func_08B344E0(object) and func_08B2BC5C(object) run, then func_08B3457C(object) is a tail call.

// 0x08AC1130 (a0-a2 pass through, a3 = a byte): four zero words at a stack block, then func_08AC1060(a0, a1, a2, block, byte).

// 0x08AA646C (a0 = source, a1 = output halfword): func_2A243C(a0, a1) answers; the halfword goes to a1; v0 = a0.
// 0x08AA6538 (a0 = source, a1 = output byte): func_2A24DC(a0, a1) answers; the byte goes to a1; v0 = a0.

// 0x08AC1164 (t0 = pointer to two words, a0-a3 pass through, t1 = a byte): the two words go to a stack block with zeros at +8 and
// +0xC, then func_08AC0F08(a0, a1, a2, a3, block, byte).

// 0x08B0FBC8 (a0-a2 pass through, a3 = pointer to two words, t0 = a byte): the two words go to a stack block with zeros at 0 and 4,
// then func_08B0F840(a0, a1, a2, block, byte).

// 0x0880BF34 (a0 = object): func_08A5B9EC(object + 0x208), func_088697E8(object + 0x30) and func_0880BEE8(object + 0x28) run,
// then func_08B28DC4(object) is a tail call.

// 0x088588AC (a0 = object, a1 = argument): func_08A76AB4(object, 0x08CF6ED8) runs, then func_08858784(object, argument) is a tail call.
// 0x08974918: func_089D8A60(object, 0x08CF6ED8) runs, then func_0897482C(object, argument) is a tail call.
// 0x0897DBDC: func_08A76AB4(object, 0x08CF6ED8) runs, then func_0897DAA4(object, argument) is a tail call.
// 0x089898DC: func_08969190(object, 0x08CF6ED8) runs, then func_08989620(object, argument) is a tail call.
// 0x08992860: func_08A0D868(object, 0x08CF6ED8) runs, then func_08992754(object, argument) is a tail call.
// 0x08995594: func_089948F4(object, 0x08CF6ED8) runs, then func_089953B4(object, argument) is a tail call.

// 0x0890F838 (a0 = first, a1 = second, a3 = third): func_0890F664(first, second, third) runs, func_08AB8774(second, 0) runs,
// then func_08AB8768(second) is a tail call with f12 = 30.0.

// 0x08B76A8C (a0 = pointer to a word): v0 = the word; a non-null word goes to func_08B76A84(pointer), then func_08B35254(answer)
// is a tail call. A null word returns as is.


} // namespace
} // namespace new_batch_main_1610
} // namespace gt::game

#define NEW1610(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1610::name, gt::ReturnKind::kind)
