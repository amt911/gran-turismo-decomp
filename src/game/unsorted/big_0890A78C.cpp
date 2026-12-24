// Big function 0x0890A78C: the counted-pointer constructor of a 0x14C-byte object (see the comment on func_0890A78C).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0890A78C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves $a1 as the callee left it: several of these functions read a1 on a path that does not set
// it, so the register has to carry over from the previous callee exactly as the original's register file does.
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: the callee starts with v0 = its own address, which one that never
// writes v0 returns.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void store_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 min_signed(u32 a, u32 b) {
    const s32 x = static_cast<s32>(a), y = static_cast<s32>(b);
    return static_cast<u32>(x < y ? x : y);
}

// s0-s7 and fp: every epilogue of these functions restores them, and the harness compares them.
class Saved {
public:
    explicit Saved(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~Saved() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8]{};
    u32 saved_fp_{};
};

// One reference on a counted body: `ll / sc` on the counter at body + 4.
void add_reference(Runtime &rt, u32 body) { put(rt, body + 4u, word(rt, body + 4u) + 1u); }

// The control block's use count around 0x08B34888 / 0x08B34B24 (lock / unlock): raise the count at +0x2C by one.
void raise_count(Runtime &rt, AllegrexContext &ctx, u32 block) {
    call_keep(rt, ctx, 0x08B34888u, {block});
    const u32 raised = word(rt, block + 0x2Cu) + 1u;
    ctx.gpr[4] = block;
    put(rt, block + 0x2Cu, raised);
    call_keep(rt, ctx, 0x08B34B24u, {block});
}

} // namespace
} // namespace big_0890A78C
} // namespace gt::game

