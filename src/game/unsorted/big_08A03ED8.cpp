// Big function 0x08A03ED8 (a0 = the output vector of four floats plus a word; a1 = a pointer to the Adhoc array object whose
// elements are floats): the "array to float vector" conversion. The output starts as (1, 1, 1, 1) with -1 in the word at
// +0x10, then the array's count (vtable slot 0x7C) says how many elements are read: each one is fetched through slot 0x84
// into a frame holder (the holder is released through 0x08A5B9EC after the element's float, vtable slot 0x54, has been
// stored at out[i]). A null array or element reports through 0x08A5BB7C (the original goes on with the null object). Returns
// the output vector.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A03ED8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kNullReport = 0x08A5BB7Cu;   // (text): reports a null object, then returns
constexpr u32 kNullText = 0x08CA8D38u;
constexpr u32 kReleaseHolder = 0x08A5B9ECu;
constexpr u32 kCountSlot = 0x7Cu;          // int count(this)
constexpr u32 kElementSlot = 0x84u;        // (holder out, this, index)
constexpr u32 kToFloatSlot = 0x54u;        // float toFloat(this)

// The object at `address` (null reports first, as the original does, and the access that follows reads address 0).
u32 virtual_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    if (object == 0u) (void)call_guest(rt, ctx, kNullReport, {kNullText});
    return word(rt, word(rt, object) + slot);
}

} // namespace
} // namespace big_08A03ED8
} // namespace gt::game

