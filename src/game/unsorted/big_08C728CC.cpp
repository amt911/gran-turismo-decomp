// Big function 0x08C728CC (a0 = an output stream, a1 = a C string): the stream's formatted write of a C string.
// Returns the stream.
//
// The stream's virtual base (the ios part, at the stream plus the word the vtable holds at -0xC) carries the state
// (+0x14), the width (+8), the format flags (+0xC), the fill byte (+0x74 once +0x75 is set), the stream buffer (+0x78)
// and the tie (+0x70). 0x08C70314 builds the sentry on the frame (its first byte says the stream is good). With a good
// stream and a string: the width is compared with the string's length (0x08B35F60); a longer width pads into a frame
// buffer (the fill is the ctype's widen of ' ', 0x08C5477C, remembered at +0x74/+0x75; 0x08C5F3E4 builds the padded
// text), and the stream buffer's virtual slot 0x30 writes the text; a short count sets the bad bit (0x08C54CFC) and the
// width goes back to 0. A null string sets the bad bit. The sentry's destructor closes it, as the original does inline:
// with the unit-buffer flag (0x2000) and no exception in flight (0x08B62318) the stream buffer's slot 0x18 (sync) runs
// and -1 sets the bad bit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>
#include <optional>

namespace gt::game {
namespace big_08C728CC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal` with its argument registers set as the original sets them (a0 in order): what the call does not pass
// keeps the value the context holds. Afterwards v0 / v1 / f0 are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

constexpr u32 kSentry = 0x08C70314u;
constexpr u32 kStrlen = 0x08B35F60u;
constexpr u32 kWiden = 0x08C5477Cu;
constexpr u32 kPad = 0x08C5F3E4u;
constexpr u32 kSetState = 0x08C54CFCu;
constexpr u32 kUncaughtException = 0x08B62318u;

constexpr u32 kBadBit = 1u;
constexpr u32 kUnitBuf = 0x2000u;

// The ios part of a stream: the stream plus the virtual base offset its vtable holds at -0xC.
u32 ios_of(Runtime &rt, u32 stream) { return stream + word(rt, word(rt, stream) - 0xCu); }

void set_bad(Runtime &rt, AllegrexContext &ctx, u32 stream) {
    const u32 ios = ios_of(rt, stream);
    (void)call_set(rt, ctx, kSetState, {ios, word(rt, ios + 0x14u) | kBadBit});
}

} // namespace

} // namespace big_08C728CC
} // namespace gt::game

