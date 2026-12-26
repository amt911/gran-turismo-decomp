// 0x08C21D48 (a0 = the call record, whose word +8 is the argument count n; a1 = the VM): an Adhoc native that stores the
// self value into n argument objects. The VM's value stack (VM+0x3C) is popped twice: 0x08A6158C gives the slot holding
// self, 0x08A6159C(vm, n) the first of the n argument slots (frame +0x20). If self does not answer virtual slot 0x78 with
// non-zero (it is not an Array) it is wrapped in a one-element array (0x08A98C1C). With m the number of elements self holds
// (virtual slot 0x7C) every argument object's virtual slot 0xC4 (set) takes a Ref to an element (slot 0x84 of self, into a
// frame temporary):
//   n <= 0: nothing; n == m: argument i takes element i;
//   m < n:  the first m take elements, the remaining n - m take a nil Ref (0x08A76AA0);
//   m > n:  the first n - 1 take elements, the elements n - 1 .. m - 1 are collected into a new array of m - n + 1 slots
//           (0x08A98C1C, slot k = element) which argument n - 1 takes.
// Finally the self slot is pushed back (0x08A61584) and the Ref copy released. A null object reports the error 0x08A5BB7C
// (a `jr ra`) and is dereferenced anyway, as the original does. v0 is the last call's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C21D48 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kPopOne = 0x08A6158Cu;       // (vm) -> the slot below the top
constexpr u32 kPopMany = 0x08A6159Cu;      // (vm, n) -> the first of the n slots
constexpr u32 kPush = 0x08A61584u;         // (vm, Ref *)
constexpr u32 kRefCopy = 0x08A76ABCu;      // (dest Ref, source slot)
constexpr u32 kRefNil = 0x08A76AA0u;
constexpr u32 kRefAssign = 0x08A5BAD8u;
constexpr u32 kRefRelease = 0x08A5B9ECu;
constexpr u32 kNewArray = 0x08A98C1Cu;     // (out Ref, count)
constexpr u32 kNullError = 0x08A5BB7Cu;
constexpr u32 kObjectNullText = 0x08CB0284u;
constexpr u32 kArrayNullText = 0x08CB0294u;
constexpr u32 kIsArraySlot = 0x78u;
constexpr u32 kSizeSlot = 0x7Cu;
constexpr u32 kGetSlot = 0x84u;
constexpr u32 kSetSlot = 0xC4u;

u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void report_null(Runtime &rt, AllegrexContext &ctx, u32 object, u32 text = kObjectNullText) {
    if (object == 0u) call_keep(rt, ctx, kNullError, {text});
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0` (v0 / v1 hold the table and the function when the callee does not write them).
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = method;
    return call_keep(rt, ctx, method, arguments);
}

// `temporary = self[index]` through slot 0x84, then `element->set(temporary)` through slot 0xC4 (the slot is read first).
void store_element(Runtime &rt, AllegrexContext &ctx, u32 vm_self_ref, u32 element, u32 temporary, u32 index) {
    report_null(rt, ctx, element);
    const u32 setter = word(rt, word(rt, element) + kSetSlot);
    const u32 self = word(rt, vm_self_ref);
    report_null(rt, ctx, self);
    call_slot(rt, ctx, self, kGetSlot, {temporary, self, index});
    call_keep(rt, ctx, setter, {element, temporary});
    call_keep(rt, ctx, kRefRelease, {temporary});
}

} // namespace
} // namespace big_08C21D48
} // namespace gt::game

