// Big function 0x08A26F3C (a0 = a timed object guarded by an LwMutex at its start; a1 = the "keep the stored value" flag): takes
// the object's mutex (0x08B344E0), then settles the value it answers.
//   * With the running byte at +0x2C set, the result is the negated answer of 0x08B0D4B8 (a poll of the registered
//     listeners at 0x08D7734C: 0 when none says yes); an answer of 0 gives 0 when the byte at +0x2D is set and -2 when not.
//   * With it clear and a1 == 0, the stored value at +0x34 is refreshed first: 0x08B0D678's float, times 100 and 10000,
//     truncated and capped at 999999 (0xF423F).
// The mutex is released (0x08B3457C); a word at +0x28 (the attached object) is then dropped through 0x08A26ED8 when the
// object was running or a1 is clear, after the registered listeners have been told (0x08B0D828) when a1 is set. A result of
// 0 becomes the stored value at +0x34.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A26F3C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kLockMutex = 0x08B344E0u;       // sceKernelLockLwMutex (a0 = the work area)
constexpr u32 kUnlockMutex = 0x08B3457Cu;     // sceKernelUnlockLwMutex
constexpr u32 kPollListeners = 0x08B0D4B8u;   // 0 when no registered listener answers
constexpr u32 kReadValue = 0x08B0D678u;       // the current value as a float in $f0
constexpr u32 kNotifyListeners = 0x08B0D828u;
constexpr u32 kDetach = 0x08A26ED8u;          // drops the object at +0x28

} // namespace
} // namespace big_08A26F3C
} // namespace gt::game

