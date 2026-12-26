// Big function 0x08A5B5C0 (a0 = the result slot, a1 = the source, a2 = the descriptor, a3 = a count): builds an iterator-like
// record for the position `count` elements past the descriptor's current end and appends it to the result slot. The source's
// object at +0x38 (a null one is reported to 0x08A5BB7C with the message 0x08CAFB04; the original goes on and reads through it)
// answers the element size through its virtual slot 0x120; times the count it is added to the descriptor's word +0x1C or, when
// that is 0, to the word +0xC of the object at descriptor +0x18 (also null-checked, message 0x08CAFB0C). 0x08A57B54 builds the
// record on the frame from (frame slot, source + 0x38, descriptor + 0x18, end), 0x08A76ABC copies it to the slot and 0x08A5B9EC
// releases the frame record. Returns the slot.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A5B5C0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kSourceMessage = 0x08CAFB04u;
constexpr u32 kDescriptorMessage = 0x08CAFB0Cu;
constexpr u32 kBuildRecord = 0x08A57B54u;
constexpr u32 kCopyRecord = 0x08A76ABCu;
constexpr u32 kReleaseRecord = 0x08A5B9ECu;
constexpr u32 kElementSizeSlot = 0x120u;

} // namespace
} // namespace big_08A5B5C0
} // namespace gt::game

