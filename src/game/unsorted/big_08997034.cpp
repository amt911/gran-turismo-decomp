//
// 0x08997034(self, holder, descending): rebuilds self's stage table from holder's item list. holder[0] is the container; its
// virtual +0x7C answers the count n (a null holder[0] or n == 0 takes the release path below). A vector of 8-byte float pairs
// on the frame (sp + 0x34) is resized to span = (the smallest multiple of 3 >= n - 1) + 1, then for i in 0..n-1 the pair of
// item index (descending ? n - 1 - i : i) is stored at pair i: slot 0x84 fills a smart pointer (out, container, index) and
// slot 0x54 of that item answers each float; the freed temporaries go through 0x08A5B9EC. The tail is filled with the last
// pair (path A copies pair n-1 forward; path B pushes the pair at index 0 through 0x08BF15D4 when the vector is full).
// Then the stage array at self + 0x150 + 12 * bit (bit = bit 2 of the word at +0x12C, xored with 4) and its vector at +8 are
// resized to span / 3 elements of 0x24 bytes (0x08BF0CD0 shrink / 0x08BF1298 grow from the frame temporary at sp + 0x40 that
// 0x089961CC builds); the float at self + 4 * bit + 0x170 is cleared and, per element, four pairs go in through 0x089961E4
// (3 * g + k of the pair vector), 0x08996CBC and 0x08995CB0 run on it and its float is accumulated into self + 4 * bit + 0x170.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08997034 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kReportNull = 0x08A5BB7Cu;    // the null-object report, argument 0x08CA42E0
constexpr u32 kReportWhat = 0x08CA42E0u;
constexpr u32 kReleaseTemp = 0x08A5B9ECu;   // frees a smart pointer's slot

} // namespace
} // namespace big_08997034
} // namespace gt::game

