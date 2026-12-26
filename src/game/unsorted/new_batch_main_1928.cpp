// New batch main 1928 (draft only): functions drafted before that mismatched the original (or were skipped twice), written
// by hand from `tools.disasm` as structured C (named locals, `G[n]` only at the call boundary). Every call passes the
// argument registers the original sets before the jal, the delay slot runs before the call, v0 is what the original leaves
// on every exit path, and callee-saved registers come back as they went in. Input shapes live in
// shapes_main1928.txt (config/synth_shapes format): one line per function that dereferences an argument. In 0x08917300
// the two `lw $s0, 0xC($sp)` / `lw $s0, 4($sp)` are values a callee stored on the frame (the holder and the replaced
// node), which the body reads back through frame.at(), not unmodelled register reloads.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1928 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of the callee are what the next instruction sees, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with a0-a3 / t0-t3 set like the original sets them before the jal (a callee can read a register its
// prototype does not name).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}

// The callee-saved registers a body keeps values in; the caller's values come back on scope exit (the harness compares them).
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx) {
        for (const unsigned reg : registers) {
            indexes_[count_] = reg;
            values_[count_] = ctx.gpr[reg];
            ++count_;
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < count_; ++i) ctx_.gpr[indexes_[i]] = values_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned indexes_[8]{};
    u32 values_[8]{};
    unsigned count_{};
};

// 0x0887C0A8 (a0 = state, a1 = owner): two 0..1 lookups from owner+0x60's +0xF0 table become the floats at +8 / +0xC;
// then owner+0x60's +0xF4 word is diffed against the state's old +0x18 (changed bits at +0x20, shared at +0x1C), the
// per-bit counters at +0x34..+0x40 are bumped, and two deltas (+0x40-+0x38 and +0x3C-+0x34) are squared, clamped to
// 0.25 and signed into the floats at +0x10 / +0x14. v0 ends as the second delta (the last `mflo`).

// 0x0897B364 (a0 = object, a1 = a pointer stored at +0x14): constructor — two vtables, a self-linked pair at +0x18, two
// 0x58-byte tables copied from .rodata into +0x94 and +0xEC, the descriptor fields at +0x14A..+0x158, four one-argument
// initialisers at +0x19C..+0x1A8 and a block of zeroed/1.0f fields. v0 ends as the 0xFFFFFFFF stored at +0x17C.

// 0x088865C8 (a0 = object): constructor — a vtable at +0x50 over a 0xEC block, a second vtable at +0, a 0x10 node handed to
// 0x08B8E380, the 3.0f / 1.0f / 1/60 fields, a 0x20-word zero block at +0x198, sixteen 6-byte records at +0x2B8, three
// container initialisers and four zeroed words. v0 ends as 2 (the last clear loop's counter).

// 0x08917300 (a0 = container, a1 = count): fills the container's array (word at +0) with `count` pairs — an object from
// 08916A50(alloc(0x18)) and a 0x10 node (vtable 0x08CC5890, counts 1/1, +0xC = the object) assigned through 08B8E380 —
// chains each new object to the previous at +0, and releases the node it replaced (count at +4, virtuals at +8/+0xC when
// it reaches 1). v0 ends as &array[count-1], or the last call's answer when count <= 0.

} // namespace
} // namespace new_batch_main_1928
} // namespace gt::game

#define NEW1928(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1928::name, gt::ReturnKind::kind)
