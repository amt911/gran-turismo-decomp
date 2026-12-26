// Jump thunks: two-instruction functions (`j target; nop`) the compiler emits for C++ (adjustor and
// template-instance thunks: holder-copy instances, class getters, ...). Each one continues in its
// target with the arguments untouched. One body serves them all; the table gives each thunk's
// target (found as the functions whose whole code is that pair). Listed: the ones the race path
// calls (the harness compared them equal); the others stay recompiled until a run reaches them.

#include "decomp_registry.hpp"

#include <unordered_map>

namespace gt::core {
namespace {

std::unordered_map<std::uint32_t, std::uint32_t> &thunk_table() {
    static std::unordered_map<std::uint32_t, std::uint32_t> table;
    return table;
}

} // namespace

struct ThunkRegistrar {
    ThunkRegistrar(std::uint32_t entry, std::uint32_t target) { thunk_table()[entry] = target; }
};

// jump_thunk(...): continue in the target with every argument as it is.
void jump_thunk(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    tail_call(ctx, thunk_table().at(ctx.pc), {});
}

} // namespace gt::core

#define GT_DECOMP_THUNK(entry, target)                                                             \
    static const ::gt::core::ThunkRegistrar GT_DECOMP_CAT(gt_thunk_, __LINE__){(entry), (target)}; \
    GT_DECOMP(entry, gt::core::jump_thunk, gt::ReturnKind::Word)

GT_DECOMP_THUNK(0x08808524u, 0x08808518u);
GT_DECOMP_THUNK(0x0880B640u, 0x0880B5CCu);
// Batch 106: reached by the 11-route gate.
// Batch 135: reached only by the routes that start from the user's save.

// Batch 138 (2026-10-25): the rest of these families, which no route reaches — verified by synthetic cases
// (tools.decomp_gate synth); rows generated from each member's own words by tools.family_members. A commented row
// had no comparable synthetic case (every one faulted in the original), so nothing verifies it yet.
// GT_DECOMP_THUNK(0x088057A0u, 0x08A4D37Cu);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08A3D710u, 0x08B0B8CCu);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08AD096Cu, 0x08B2E9F8u);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08B2E2B8u, 0x08C7A988u);
// GT_DECOMP_THUNK(0x08B3027Cu, 0x08B301C4u);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08B35444u, 0x08C7A928u);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08C4FD3Cu, 0x08C4FC50u);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08C501D8u, 0x08C50034u);  // no comparable synthetic case yet

// Batch 151: more members of the 0x088057A8 family (tools.family_rows), verified by synthetic cases.
// GT_DECOMP_THUNK(0x088057A0u, 0x08A4D37Cu);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08887F0Cu, 0x088877DCu);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08A3D710u, 0x08B0B8CCu);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08AD096Cu, 0x08B2E9F8u);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08B2E2B8u, 0x08C7A988u);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08B3027Cu, 0x08B301C4u);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08B35444u, 0x08C7A928u);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08C31504u, 0x08AA29ECu);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08C4FD3Cu, 0x08C4FC50u);  // no comparable synthetic case yet
// GT_DECOMP_THUNK(0x08C501D8u, 0x08C50034u);  // no comparable synthetic case yet
