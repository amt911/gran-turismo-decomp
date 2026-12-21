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

void func_08C32AFC(Runtime &rt, AllegrexContext &ctx) {
  const u32 source = ctx.gpr[5];
  const u32 array_ref = ctx.gpr[6];
  GuestFrame frame(ctx, 0x30u);
  const auto sp = [&](u32 offset) { return frame.at(offset); };
  const u32 local_ref = sp(0x0u);
  const u32 count_slot = sp(0x4u);
  const u32 value_ref = sp(0x8u);

  (void)call_set(rt, ctx, 0x08C319D8u, {source, count_slot});
  const u32 holder = word(rt, array_ref);
  if (holder == 0u) {
    (void)call_set(rt, ctx, 0x08A98C1Cu, {local_ref, word(rt, count_slot)});
    if (array_ref != local_ref)
      (void)call_set(rt, ctx, 0x08A5BAD8u, {array_ref, word(rt, local_ref)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {local_ref});
    if (word(rt, count_slot) != 0u) {
      u32 index = 0u;
      do {
        (void)call_set(rt, ctx, 0x08A76AA0u, {value_ref});
        (void)call_set(rt, ctx, 0x08C32AD4u, {source, value_ref});
        const u32 array = word(rt, array_ref);
        if (array == 0u)
          (void)call_set(rt, ctx, 0x08A5BB7Cu, {kArrayMessage});
        const u32 store = word(rt, word(rt, array) + 0x88u);
        (void)call_indirect(rt, ctx, store, {array, index, value_ref});
        ++index;
        (void)call_set(rt, ctx, 0x08A5B9ECu, {value_ref});
      } while (index < word(rt, count_slot));
    }
  } else {
    const u32 writable =
        call_indirect(rt, ctx, word(rt, word(rt, holder) + 0x78u), {holder});
    if (writable != 0u) {
      // The branch's delay slot reloads the count into v0, so the loop below
      // only runs for a nonzero count.
      if (word(rt, count_slot) != 0u) {
        u32 index = 0u;
        do {
          u32 array = word(rt, array_ref);
          if (array == 0u)
            (void)call_set(rt, ctx, 0x08A5BB7Cu, {kArrayMessage});
          (void)call_indirect(rt, ctx, word(rt, word(rt, array) + 0x8Cu),
                              {value_ref, array, index});
          if (word(rt, value_ref) != 0u) {
            (void)call_set(rt, ctx, 0x08C32AD4u, {source, value_ref});
          } else {
            (void)call_set(rt, ctx, 0x08C32AD4u, {source, value_ref});
            array = word(rt, array_ref);
            if (array == 0u)
              (void)call_set(rt, ctx, 0x08A5BB7Cu, {kArrayMessage});
            (void)call_indirect(rt, ctx, word(rt, word(rt, array) + 0x88u),
                                {array, index, value_ref});
          }
          (void)call_set(rt, ctx, 0x08A5B9ECu, {value_ref});
          ++index;
        } while (index < word(rt, count_slot));
      }
    } else if (word(rt, count_slot) != 0u) {
      u32 index = 0u;
      do {
        (void)call_set(rt, ctx, 0x08A76AA0u, {value_ref});
        (void)call_set(rt, ctx, 0x08C32AD4u, {source, value_ref});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {value_ref});
        ++index;
      } while (index < word(rt, count_slot));
    }
  }
  ctx.gpr[2] = 0u;
}

} // namespace
} // namespace big_08C32AFC
} // namespace gt::game

GT_DECOMP(0x08C32AFCu, gt::game::big_08C32AFC::func_08C32AFC,
          gt::ReturnKind::Word);
