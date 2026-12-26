// Big function 0x08909038 (a0 = a convex mesh: u16 face count at +4, the plane table at +0x1C (16-byte entries: a normal
// x, y, z and the offset w) and the face table at +0x24 (16-byte entries whose first half is the plane index); a1 = the
// query point (3 floats); a2 = the side flag, 0 flips the plane sign): finds the face of the mesh whose plane the point
// lies in front of with the smallest squared distance to its outline (0x08908DD0(face, point), the minimum over the face's
// points), and returns that face's plane entry (0 when no plane has the point in front of it).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08909038 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kFaceDistance = 0x08908DD0u;  // (face, point): the face outline's smallest squared distance, in $f0
constexpr float kFloatMax = 3.4028234663852886e38f;  // 0x7F7FFFFF

} // namespace
} // namespace big_08909038
} // namespace gt::game

