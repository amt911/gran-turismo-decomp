// Big function 0x088E4EF8 (written by hand from the asm).
//
// a0 = a pair of objects (word +0 = A, word +4 = B or 0), a1 = a value handed to 0x088D5DF8 / 0x088D5028, a2 = a record
// or 0. The "world" is the word at A + 0xA8 (a pointer to the pointer to the driver state block the 0x08B08xxx helpers
// read and write). The world is set up with 0x08B08DEC(world, 0x088D5DF8(a1)); a record adds 0x08B08F1C / 0x08B08EB4 /
// 0x08B090A8 from its words +0x84 / +0x80 (byte) / +0x7C and, while 0x08B089F8(world) is zero, 0x088ED3F4 on A and B.
// 0x08B0979C and 0x08B09A7C refresh the clock state and 0x088ECAC8 is called on A and B. The virtual slot 0x24 of A and
// of B (arguments: the state 0x08B08A94 reads, and 0x088D4808's size) must answer non-zero, then 0x08B08AC0 and
// 0x088D5028(a1, mode), slot 0x28 of A (1) and of B (0), the words +0x530 of both are set to 1, 0x08B08D84(world, 1) and
// 0x08B089DC(world). v0 = 1 on success and 0 on a refusal (every exit sets v0; v1 is 1 on the success path).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088E4EF8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

constexpr u32 kSetMode = 0x08B08DECu;       // (world, value)
constexpr u32 kSetField4 = 0x08B08F1Cu;     // (world, value)
constexpr u32 kSetByte = 0x08B08EB4u;       // (world, byte)
constexpr u32 kSetThird = 0x08B090A8u;      // (world, 0, value)
constexpr u32 kIsIdle = 0x08B089F8u;        // (world)
constexpr u32 kPrepare = 0x088ED3F4u;       // (object, record)
constexpr u32 kClock = 0x08B0979Cu;
constexpr u32 kClockRefresh = 0x08B09A7Cu;  // (clock)
constexpr u32 kRefresh = 0x088ECAC8u;       // (object)
constexpr u32 kState = 0x08B08A94u;         // (world)
constexpr u32 kSize = 0x088D4808u;          // (world)
constexpr u32 kCreate = 0x088D5DF8u;        // (value)
constexpr u32 kModeOf = 0x08B08AC0u;        // (world)
constexpr u32 kApply = 0x088D5028u;         // (value, mode)
constexpr u32 kCommit = 0x08B08D84u;        // (world, 1)
constexpr u32 kFinish = 0x08B089DCu;        // (world)

} // namespace
} // namespace big_088E4EF8
} // namespace gt::game

