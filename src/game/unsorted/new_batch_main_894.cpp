// Main-session batch 894: constructors and small forwarders whose call chains the earlier seeds could not reach.
// Hand-written structured C from tools.disasm; delay slots read as "before the branch / call". The callee-saved
// registers the original keeps values in are set where the asm sets them (a callee may read them) and put back at the
// end; v0 / v1 / f0 end as the asm leaves them on every path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_894 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets no v0 hands
// the caller's own v0 on to the code after it.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them (a callee may read them) and the
// caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// 0x08A55A30: the same shape as 0x08A55338, tail-calling 0x08A55984.

// 0x08985EE8 (a0 = object): base 0x089ECAE0, vtable at +0, a second table at +0x30 (+0xC into 0x08D74FD0) and the word
// at +0x34 cleared.

} // namespace
} // namespace new_batch_main_894
} // namespace gt::game

#define NEW894(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_894::name, gt::ReturnKind::kind)
