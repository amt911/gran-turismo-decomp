// New batch main-146 (draft, unverified): one function of the five assigned; the other four (0x0888329C, 0x08C48488, 0x08AF6474,
// 0x088AFBA4) are not registered (float/FPU-flag heavy, jumps into other functions, 500+ instructions each).
// Written by hand from `tools.disasm` as structured C. A `jal`'s delay slot runs before the callee; callee-saved s0-s6 are put back at the end;
// `v0` ends as the asm leaves it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_146 {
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

// s0-s6 are callee-saved: the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 7u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 7u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[7];
};

constexpr u32 kFatalNull = 0x08A5BB7Cu;       // called with a message when a pointer is null (the original goes on after it)
constexpr u32 kMessageNoOwner = 0x08CB293Cu;
constexpr u32 kMessageNoText = 0x08CB2944u;
constexpr u32 kStringDestroy = 0x08A5B9ECu;
constexpr u32 kEmptyRep = 0x08D74FD0u;        // the shared empty representation of the reference-counted string

// lw reg, 0(s4); a null owner reports kMessageNoOwner and the code goes on with the value it loaded.
u32 owner_of(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 owner = word(rt, self);
    if (owner == 0u) call(rt, ctx, kFatalNull, {kMessageNoOwner});
    return owner;
}

// The inline destructor of a reference-counted string whose data pointer is at `slot`: the representation sits 0xC before it; unless it is the
// shared empty one, a decrement of the count (at data - 4) that reaches 0 or less frees it (a1 = `scratch`, a stack slot).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 scratch) {
    const u32 data = word(rt, slot);
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

} // namespace
} // namespace new_batch_main_146
} // namespace gt::game

