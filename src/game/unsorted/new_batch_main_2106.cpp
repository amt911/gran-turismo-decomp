// Main-session batch 2106 (src/game/unsorted/new_batch_main_2106.cpp): structured C from tools.disasm, drafted, unverified.
// Redraft of 0x08AB4950 (old draft cf531f5b, batch 2082): the gate saw the record block stored at self's list
// link wrongly. The jal at 0x08AB4994 has `addu $s0,$v0,$zero` in its delay slot, so s0 takes the block (the
// 0x08A5BC20 result), not the 0x08AB481C result, before the call; s0 is what 0x08AB49A4 stores at sp+8.
// Skipped (not drafted, too large to verify by hand this batch): 0x088BEC3C, 0x088DD144, 0x0890703C.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2106 {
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

// Saves the caller's callee-saved registers selected by `mask` (bit n = s_n) and restores them on scope exit.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, u32 mask) : ctx_(ctx), mask_(mask) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i)
            if (mask_ & (1u << i)) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 mask_;
    u32 saved_[8];
};

}  // namespace

#define NEW2106(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2106::name, gt::ReturnKind::kind)

}  // namespace
}  // namespace gt::game
