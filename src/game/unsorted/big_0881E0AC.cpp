// New batch 56 (big functions): 0x0881E0AC (MCarCollection::getCarsForMenu, Adhoc native; a0 = the result Ref slot,
// a1 = a Ref holding self, a3 = the argument array). Drafted by the equivalence fuzzer, checked against the asm;
// reachable in the synthetic gate through hand-built Adhoc objects (config/synth_corpus/0881E0AC.txt).
//
// self (0x0881BD98) gives the engine object (0x0881B068), the arguments are cast to an array (0x08A98674) and an empty
// result array is built (0x08A98A70). For each argument its slot 0x50 answers two words (v0, v1), which 0x08930458 turns
// into a count and 0x0881A840 into a table of flag bytes: every entry whose low nibble at +2 is non-zero becomes an
// item (0x0884CD28 with the position and the nibble) pushed into the result array's vector at +0x14; an argument that
// built none gets one item with position 0 and count 0. The result array replaces *out and is released.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0881E0AC {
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

// Pushes the Ref `item` into the vector (begin +0, end +4, capacity +8) at `vector`: a full vector grows through
// 0x08B8A03C, otherwise the Ref is copied into the end slot.
void push_item(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 item) {
    const u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        call_keep(rt, ctx, 0x08B8A03Cu, {vector, end, item});
    } else {
        if (end != 0u) call_keep(rt, ctx, 0x08A76ABCu, {end, item});
        put(rt, vector + 4u, word(rt, vector + 4u) + 4u);
    }
}

} // namespace
} // namespace big_0881E0AC
} // namespace gt::game

