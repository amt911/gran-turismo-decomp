// New batch, main session 2453: functions the recompiler emitted that no file had decompiled yet, written by hand as
// structured C from `tools.disasm`. Draft only: the differential gate (fast, sabotage, synthetic) is run by the
// verifier, not here.
//
// The delay slot of a plain branch runs on both paths; a `bc1fl` / `bc1tl` delay slot only runs when the branch is taken.
// `v0` is set as the original leaves it on every exit path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"

#include <cmath>
#include <cstdint>

namespace gt::game {
namespace new_batch_main_2453 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

} // namespace
} // namespace new_batch_main_2453
} // namespace gt::game

#define NEW_MAIN2453(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2453::name, gt::ReturnKind::kind)
