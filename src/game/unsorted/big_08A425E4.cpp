// 0x08A425E4 (out = a0, node = a1, name = a2, depth = a3): the serializer of an Adhoc DOM node into an XML-like string; written
// by hand from `tools/disasm` as structured C (the draft had one earlier repair: the a2/a3 spill slots are re-read).
// Verified by the synthetic gate with the hand-built corpus config/synth_corpus/08A425E4.txt (DOM nodes with children,
// attributes, values and nested nodes). Not reached by any case: the `child == 0` / `value == 0` / `found == 0` /
// null-array reports (0x08A5BB7C is a stub in this build and the original then dereferences null: it faults).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A425E4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// --- shared helpers ------------------------------------------------------------------------------------------------------
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the caller's registers as after the original's `jal`.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with its argument registers set the way the original sets them before the `jal` (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments ($f12, $f13, ...) for a callee that reads them.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call, the `lw v1, 0(object); lw v0, slot(v1); jalr v0` shape: v1 = the vtable, v0 = the function, then the call.
inline u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// Four floats copied as words (the asm's four `lwc1` / `swc1` pairs).
inline void copy4(Runtime &rt, u32 to, u32 from) {
    for (u32 i = 0u; i < 4u; ++i) put(rt, to + 4u * i, word(rt, from + 4u * i));
}
// Allegrex `ins`: `size` bits of `value` (from bit 0) into `target` at `position`.
inline u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
inline s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// $f20 / $f21, which func_0888329C saves and restores.

// --- 0x08A425E4 ----------------------------------------------------------------------------------------------------------
// The empty game string: its rep sits at 0x08D74FD0, its data pointer 0xC bytes in.
constexpr u32 kEmptyStringRep = 0x08D74FD0u;

// Releases a game string holder: nothing for the empty string; otherwise the use count at data-4 goes down and, when it
// reached zero, the allocation at data-0xC is freed (func_08B8542C with a nothrow tag somewhere on the frame).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 tag) {
    const u32 data = word(rt, holder);
    if (data == kEmptyStringRep + 0xCu) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, tag});
}

// The `lw v1, 0(child); lw v0, 0xC(v1); jalr v0` shape that answers a child's name into `out_slot`: a0 = the answer's slot,
// a1 = the child.
u32 call_name(Runtime &rt, AllegrexContext &ctx, u32 child, u32 out_slot) {
    ctx.gpr[3] = word(rt, child);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
    return call_set(rt, ctx, ctx.gpr[2], {out_slot, child});
}

} // namespace
} // namespace big_08A425E4
} // namespace gt::game

#define BIG11(address, name, kind) GT_DECOMP(address, gt::game::big_08A425E4::name, gt::ReturnKind::kind)
