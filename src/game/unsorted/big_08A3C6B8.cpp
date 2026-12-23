// New batch 56 (big functions): 0x08A3C6B8, an Adhoc native (a0 = result slot, unused; a1 = a Ref holding self;
// a2 = the tag / argc; a3 = argv). Drafted by the equivalence fuzzer and checked against the asm; made reachable by
// the synthetic gate with a hand-built Adhoc object (config/synth_corpus/08A3C6B8.txt).
//
// a1 goes to the cast 0x08A3A9D0(sp+0xC, a1) which leaves the object in the holder at sp+0xC (null: the error
// 0x08A5BB7C). Its kind (+0x1C, 0x08A3A310), size byte (+0x24, 0x08A3A318) and value (+0x20, 0x08A3A320) are read;
// the tag (a2) then picks which of the argv members replace them (1 none, 2 the +4 member's slot 0x3C, 3 also the
// +8 member's slot 0x30, 4 also the +0xC member's slot 0x54). Tags <= 0 and > 4 skip the naming step. The naming
// step turns argv[0] into a string (its slot 0xC), assigns it to the destination string at sp+8 and calls
// 0x08A3A5BC(object, string, kind, size, f12 = value). Both strings are released, then the holder.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A3C6B8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 after a call are what the next instruction sees.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// The same for callees that take floats in $f12-$f19.
inline GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                              std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` (the callee starts with v0 = its own address).
inline GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                                std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keep(rt, ctx, ctx.gpr[2], arguments);
}

// s0-s7, $fp and f20 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
        saved_f20_ = ctx.fpr[20];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
        ctx_.fpr[20] = saved_f20_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
    float saved_f20_;
};

// One member of the payload, read through its vtable (asserted non-null).
GuestResult call_member(Runtime &rt, AllegrexContext &ctx, u32 payload, u32 offset, u32 slot) {
    u32 object = word(rt, payload + offset);   // s0
    ctx.gpr[16] = object;
    if (object == 0u) {
        call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
        object = word(rt, payload + offset);
        ctx.gpr[16] = object;
    }
    return call_virtual(rt, ctx, object, slot, {object});
}

// Release a temporary string: its block starts 0xC bytes before the text (0x08D74FD0 + 0xC is the empty sentinel),
// 0x08B60804 answers whether it is still shared, and 0x08B8542C frees it otherwise.
void release_text(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 frame_base) {
    const u32 text = word(rt, slot);
    if (text - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_keep(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame_base});
}

} // namespace
} // namespace big_08A3C6B8
} // namespace gt::game

