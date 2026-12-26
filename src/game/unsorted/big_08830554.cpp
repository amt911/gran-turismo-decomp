// Big function 0x08830554: an Adhoc native taking (a0 = the result slot, a1 = a pointer to the Ref holding `self`,
// a2 = argc, a3 = argv, an array of Refs).
//
// 0x088297A8 casts the Ref to its class (null reports through 0x08A5BB7C) and 0x088294D0 reads the field +0x18 of the
// object (the viewer the call works on). With at least one argument, its virtual slot +0x30 answers a number (the
// flag); the answer is 0 otherwise. A new Array (0x08A98A70) collects, for each index below the viewer's count
// (0x0885EC1C), the entry 0x0885EC28 finds (a null entry is skipped): a pair Array of two (0x08A98C1C) whose first
// slot is the index boxed as an Int (0x08A85B1C) and whose second is the entry boxed together with the flag
// (0x08857EE4). The pair is appended to the result Array's vector at +0x14 (a copy when there is room,
// 0x08B8A03C otherwise). The Array is assigned to the result slot (0x08A5BAD8) before the local Refs are released
// (0x08A5B9EC). v0 is the last call's, as the original's epilogue leaves it.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08830554 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kCastToSelf = 0x088297A8u;
constexpr u32 kViewer = 0x088294D0u;
constexpr u32 kCount = 0x0885EC1Cu;
constexpr u32 kEntry = 0x0885EC28u;
constexpr u32 kNewArrayEmpty = 0x08A98A70u;
constexpr u32 kNewArray = 0x08A98C1Cu;
constexpr u32 kBoxInt = 0x08A85B1Cu;
constexpr u32 kBoxEntry = 0x08857EE4u;
constexpr u32 kCopyRef = 0x08A76ABCu;
constexpr u32 kVectorInsert = 0x08B8A03Cu;
constexpr u32 kAssignRef = 0x08A5BAD8u;
constexpr u32 kReleaseRef = 0x08A5B9ECu;
constexpr u32 kNullRef = 0x08A5BB7Cu;

} // namespace

} // namespace big_08830554
} // namespace gt::game

