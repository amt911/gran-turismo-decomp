// 0x08B62260: the C++ runtime's end-of-catch (__cxa_end_catch of GCC 3.3's libsupc++), hand-written from `tools.disasm`.
// Evidence for the name: the class word it checks is "GNUCC++\0" (0x432B2B00 / 0x474E5543), it works on the thread's caught-exception
// stack returned by 0x08B62178, and it hands the exception to the unwinder's delete routine 0x08B733F0 (cleanup pointer at +8).
//
// Exception header: +0x10 next caught, +0x14 handler count (negative while rethrown), +0x30 the unwinder's part (class word, cleanup).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace walls_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kCaughtStack = 0x08B62178u;      // () -> &top of the caught-exception stack
constexpr u32 kDeleteException = 0x08B733F0u;  // (unwinder part)
constexpr u32 kTerminate = 0x08B6459Cu;        // never returns
constexpr u32 kClassLow = 0x432B2B00u;         // "\0++C"
constexpr u32 kClassHigh = 0x474E5543u;        // "CUNG"

}  // namespace
}  // namespace walls_f1
}  // namespace gt::game

