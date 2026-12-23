// New batch 1863: functions drafted before that mismatched the original in the gate (see gt-ops/drafts/fix_info.txt).
// Structured C from tools.disasm; registration at the bottom (GT_DECOMP).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_1863 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

} // namespace
} // namespace new_batch_1863
} // namespace gt::game

#define NEW1863(address, name, kind) GT_DECOMP(address, gt::game::new_batch_1863::name, gt::ReturnKind::kind)
