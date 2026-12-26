// 0x08C35A60 (a0 = first element, a1 = end): the insertion-sort pass of std::sort over 12-byte elements
// { word key (+0), smart pointer to an object (+4, use count at object + 4), byte (+8) }, ordered by the rank at
// object + 0x14 and, on equal ranks, by strcmp(key, first->key) (0x08B35FD8). Each element from first + 0xC on is copied
// into the frame (key at sp+0xC, smart pointer at sp+0x10 through 0x08AAE214, byte at sp+0x14). When its rank is below the
// first element's (or equal with a smaller key text) the elements before it move up by one (smart pointers through
// 0x08A5BAD8) and the copy becomes the first element; otherwise a second temporary {key, copy, byte} is built at sp and
// 0x08C35920(element, temporary, first->+4's object) inserts it from its own position. A null smart pointer reports
// through 0x08A5BB7C and goes on, as the original does. v0 is the last callee's (0x08A5B9EC releases the copy).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C35A60 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kAssign = 0x08A5BAD8u;     // smart pointer assignment: (slot, new object)
constexpr u32 kCopyPointer = 0x08AAE214u; // smart pointer copy-construct: (slot, source slot)
constexpr u32 kRelease = 0x08A5B9ECu;    // smart pointer release: (slot)
constexpr u32 kNullReport = 0x08A5BB7Cu; // reports a null smart pointer: (text)
constexpr u32 kNullText = 0x08CB39CCu;
constexpr u32 kStrcmp = 0x08B35FD8u;
constexpr u32 kInsertFrom = 0x08C35920u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The smart pointer at `slot` dereferenced, reporting a null one first (the original keeps going).
u32 object_of(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, kNullReport, {kNullText});
    return object;
}

} // namespace
} // namespace big_08C35A60

} // namespace gt::game
