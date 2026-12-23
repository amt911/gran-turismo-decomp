// New batch 56 (big functions): 0x089EEA4C = MGraphFace::changePoints (Adhoc native, registrar 0x383108): a1 = the
// face's holder, a2 = the argument count, a3 = the argument array. The face's own list (count at +0x264, 8-byte
// points at +0x268) is copy-assigned from argv[0], an array of two-number arrays (each point takes element[0] and
// element[1]), starting at the index argv[1] answers through vtable slot 0x3C (fewer than two arguments mean index
// 0); the copy never passes the face's own point count. It ends with 0x089EDEDC, which rebuilds the segment
// lengths (+0xA68 flag, +0xA6C distances). a0 (the native's result holder) is not touched.
// Drafted by the equivalence fuzzer, checked against the asm; reachable in the synthetic gate through a hand-built
// Adhoc object graph (config/synth_corpus/089EEA4C.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089EEA4C {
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

// The release build's `assert(holder)` (0x08A5BB7C): a null holder keeps going, as the original does.
void check_holder(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 message) {
    if (holder == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {message});
}
constexpr u32 kEmptyHolderCheck = 0x08CA7EB4u;
constexpr u32 kObjectCheck = 0x08CA7F04u;
constexpr u32 kElementCheck = 0x08CA7E0Cu;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;

} // namespace
} // namespace big_089EEA4C
} // namespace gt::game

