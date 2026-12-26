// New batch main 1631 (draft, unverified). Structured C from tools.disasm; no GuestFrame (the function has no stack frame).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace new_batch_main_1631 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

} // namespace
} // namespace new_batch_main_1631
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1631::name, gt::ReturnKind::kind)
