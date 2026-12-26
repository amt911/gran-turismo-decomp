// Hot batch 137: the last functions the 16 routes reach that were still recompiled (besides the SDK's longjmp, the
// module entry and a thread entry), written by hand from `tools.disasm`; role words describe access shapes, none is a
// game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_137 {

using namespace gt::game::hot;

} // namespace hot_batch_137
} // namespace gt::game

#define HOT137(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_137::name, gt::ReturnKind::kind)
