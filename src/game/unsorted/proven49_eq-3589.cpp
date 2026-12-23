// Main-session batch 3589: drafted for the formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3589_p49 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A nested call leaving v0, v1 and f0 as the callee left them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const gt::GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

struct SavedRegisters {
    AllegrexContext &ctx;
    u32 s[8];
    u32 fp;
    explicit SavedRegisters(AllegrexContext &c) : ctx(c), fp(c.gpr[30]) {
        for (int i = 0; i < 8; ++i) s[i] = c.gpr[16 + i];
    }
    ~SavedRegisters() {
        for (int i = 0; i < 8; ++i) ctx.gpr[16 + i] = s[i];
        ctx.gpr[30] = fp;
    }
};


} // namespace
} // namespace new_batch_main_3589_p49
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3589_p49::name, gt::ReturnKind::kind)
