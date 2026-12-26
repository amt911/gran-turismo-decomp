// Main-session batch 3561, drafted for the formal proof (tools.equiv). Structured C from tools.disasm.
// Not in this batch: 0x08C7B1E8-0x08C7B238 lie past .text (import stubs, nothing to decompile) and 0x08B35530 is a
// `break 0` trap with no faithful C form.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace new_batch_main_3561_p15 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

} // namespace
} // namespace new_batch_main_3561_p15
} // namespace gt::game

