// Big function 0x08B649D4 (written by hand from the asm; the C++ library's `istream::ignore(streamsize n)`, i.e.
// `ignore(n, EOF)`, whose general overload is 0x08B5FE68).
//
// a0 = the istream (its virtual-base offset is the word at vtable - 0xC; the basic_ios part holds the state bits at
// +0x14 and the streambuf at +0x78), a1 = n. A count of 1 is the single-character overload 0x08C56CB4 (its answer
// is the stream). Otherwise gcount (+4) is cleared, the sentry 0x08C55FDC answers whether to run, and a count of zero
// or less still answers the stream. The scan keeps gcount and skips the streambuf window (get pointer +8, end +0xC)
// in chunks of min(n - gcount, available); a chunk under two bytes counts the current byte, skips it and reads the
// next through the window or slot 0x24 (slot 0x28 first when the window was already empty). A count of 0x7FFFFFFF
// first ignores the limit (gcount = 0x80000000) unless the byte is the end marker, and puts it back to 0x7FFFFFFF
// when it stops. The end marker (-1) sets the state bit 2 through 0x08C54CFC. v0 = the stream on every exit.
// (The original's catch-all handler, reached only by an exception thrown out of a streambuf virtual, is not modelled:
// a guest throw is the helper call plus a return elsewhere.)
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B649D4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kIgnoreOne = 0x08C56CB4u;
constexpr u32 kSentry = 0x08C55FDCu;
constexpr u32 kSetState = 0x08C54CFCu;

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

} // namespace

} // namespace big_08B649D4
} // namespace gt::game

