// New batch 6: constructor- and destructor-shaped functions the extra seeds made emittable, written from `tools.disasm` as short sequences of
// named steps on one object (`Scope`): store a vtable word, store a constant, call a function with `this` or `this + offset`, then return or
// finish with a tail call. Every step is one or two instructions of the original, in the original's order (a delay slot runs before its
// `jal`). `Scope` keeps what the asm keeps: s0 holds `this` for the calls and the caller's s-registers come back, the frame of 16 bytes is
// below sp while the calls run, and `v0` is the last vtable word loaded or the last call's result.
// Verified by synthetic cases (some through corpus recipes, config/synth_corpus/<ADDRESS>.txt). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_6 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

class Scope {
public:
    Scope(Runtime &rt, AllegrexContext &ctx) : rt_(rt), ctx_(ctx), this_(ctx.gpr[4]), frame_(ctx, 0x10u) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
        ctx.gpr[16] = this_;  // addu s0, a0, zero
    }
    ~Scope() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    Scope(const Scope &) = delete;
    Scope &operator=(const Scope &) = delete;

    // `lui/addiu v0, VTABLE; sw v0, offset(this)`: the word is stored and stays in v0.
    void store_vtable(u32 offset, u32 value) {
        put(rt_, this_ + offset, value);
        ctx_.gpr[2] = value;
    }
    void store(u32 offset, u32 value) { put(rt_, this_ + offset, value); }
    void set_v0(u32 value) { ctx_.gpr[2] = value; }
    // `jal target` with a0 still `this`.
    void call_base(u32 target) { call(target, {}); }
    // `jal target` with `addiu a0, this, offset` in its delay slot.
    void call_member(u32 target, u32 offset) { call(target, {this_ + offset}); }
    // `jal target` with a constant in a0.
    void call_value(u32 target, u32 value) { call(target, {value}); }
    // The frame is popped and the function ends with `j target`; a0.. are what the original sets before it (default: this).
    void tail(u32 target, std::initializer_list<u32> arguments = {}) { tail_call(ctx_, target, arguments); }
    u32 self() const { return this_; }

private:
    void call(u32 target, std::initializer_list<u32> arguments) { ctx_.gpr[2] = call_guest(rt_, ctx_, target, arguments); }

    Runtime &rt_;
    AllegrexContext &ctx_;
    u32 this_;
    GuestFrame frame_;
    u32 saved_[9];
};

} // namespace
} // namespace new_batch_6
} // namespace gt::game

#define NEW6(address, name, kind) GT_DECOMP(address, gt::game::new_batch_6::name, gt::ReturnKind::kind)
