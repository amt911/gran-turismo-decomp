// Big function 0x08C32AFC (a1 = the Adhoc byte source whose word +4 is the
// reader, a2 = a pointer to a Ref holding an array object): a bidirectional
// array (de)serializer. An element count (four big-endian bytes through
// 0x08C319D8 -> 0x08AA91F8 -> 0x08C3134C, the reader's vtable slot 0x110) is
// read into the local at sp+4. With a null array Ref, a fresh array of `count`
// slots is built into the local Ref at sp+0 (0x08A98C1C), assigned to the
// caller's Ref (0x08A5BAD8, unless it is the local one) and the local released;
// then for each index an element is read from the stream (0x08C32AD4 ->
// 0x08AA9B68) into a temporary Ref and stored with the array's vtable slot
// 0x88. With an existing array, slot 0x78 decides: nonzero runs the loop (a
// do-while for a nonzero count) that fetches element `i` through slot 0x8C,
// then reads the stream into it (0x08C32AD4) and, when the fetched Ref was
// null, stores it back with slot 0x88; zero only reads `count` elements and
// drops them. A null array Ref reports an error through 0x08A5BB7C (0x08CB30B8)
// and carries on. Every exit returns v0 = 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C32AFC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kArrayMessage = 0x08CB30B8u;

// A guest `jal`: argument registers in order, v0 / v1 / f0 afterwards are the
// callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address,
             std::initializer_list<u32> arguments) {
  unsigned reg = 4u;
  for (const u32 argument : arguments) {
    if (reg <= 11u)
      ctx.gpr[reg++] = argument;
  }
  const GuestResult result = call_guest(rt, ctx, address, arguments, {});
  ctx.gpr[2] = result.v0;
  ctx.gpr[3] = result.v1;
  ctx.fpr[0] = result.f0;
  return result.v0;
}

} // namespace
} // namespace big_08C32AFC
} // namespace gt::game

