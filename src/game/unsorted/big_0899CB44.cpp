// New batch (main session 3873): functions no game route reaches, drafted for the formal proof (tools.equiv).
// Every path is kept, error and early-exit paths included, so the proof can compare it with the original for every input.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3873_s3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The asm's `subu` + `sra 2`: the element count of a range of 4-byte words, rounded towards minus infinity.
s32 words_between(u32 high, u32 low) { return static_cast<s32>(high - low) >> 2; }

// s0-s7 are callee-saved: the body keeps the values the original holds in them (a callee spills them into its frame, and the
// harness sees that frame when it is not the dead stack) and gives the caller's back.
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
};

} // namespace
} // namespace new_batch_main_3873_s3
} // namespace gt::game

#define NEW3873(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3873_s3::name, gt::ReturnKind::kind)
