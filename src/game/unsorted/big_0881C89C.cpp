// 0x0881C89C (a0 = result holder, a1 = a table record set, a2 = "stop at the first set slot" flag):
// an Adhoc helper that builds, per record of the table, a count of the set nibbles in its 0x20 flag
// bytes and stores it in the object the holder gets from 0x08A813F4:
//   * a1+0x0 is the record count, a1+0x30 the records (0x22 bytes each: a halfword key, then 0x20 flag bytes
//     at +2 whose low nibble is the weight);
//   * a record with no weight is skipped; with the flag set the count is 1 at the first weighted byte;
//   * the key is looked up (0x08930EBC), turned into a std::string (0x08B85EB8 from the text 0x0892C8B8
//     gives), and into an Adhoc string object; the holder's object (vtable +0x98) says whether it holds
//     the key (+0x9C reads its current value, +0x3C its number, which is added), and the new count is
//     stored back (+0xA0) as a new Int object (0x08A85B1C).
// Returns a0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0881C89C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kStringFromCString = 0x08B85EB8u;
constexpr u32 kNewStringObject = 0x08A6D2D4u;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kNewIntObject = 0x08A85B1Cu;
constexpr u32 kConstruct = 0x08A813F4u;
constexpr u32 kLookup = 0x08930EBCu;
constexpr u32 kKeyText = 0x0892C8B8u;
constexpr u32 kHolderText = 0x08C99200u;
constexpr u32 kValueText = 0x08C98EFCu;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The object behind the holder, with the original's null check before its vtable is read.
u32 holder_object(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 text) {
    const u32 object = word(rt, holder);
    if (object == 0u) (void)call(rt, ctx, kNullCheck, {text});
    return object;
}

} // namespace
} // namespace big_0881C89C
} // namespace gt::game

