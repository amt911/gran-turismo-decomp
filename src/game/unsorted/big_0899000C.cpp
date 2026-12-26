// Big function 0x0899000C (a0 = this): bit 14 of word(this + 0xE0) is taken out and kept, the words at +0x220 and +0x224
// cleared, the block at +0x4A8..+0x4C0 zeroed (the word +0x4B4 is 1), the bytes at +0x1F4 and +0x166 set to 1, +0x168
// and +0x16C cleared, this + 0x120 gets 1 and 0x40000 is ORed into +0xE0. Then the 0x80 slots from this + 0x228 are each
// assigned the empty std::string (0x08B855E0 with a temporary holding the empty rep's characters at sp + 4); the
// temporary's rep is then released (0x08B60804(word - 4, -1) and 0x08B8542C(word - 0xC, sp) when it answers <= 0, the
// empty rep 0x08D74FD0 skipped). Bit 14 comes back at the end. v0 = the word it stores there.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0899000C {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kEmptyStringChars = 0x08D74FDCu;  // rep + 0xC
constexpr u32 kStringAssign = 0x08B855E0u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;

} // namespace big_0899000C
} // namespace gt::game

