// Big function 0x08C77F9C (a0 = a buffered output stream, a1 = the characters, a2 = their count): the stream's
// `xsputn`-style write. The stream's holder at +0x90 (a null one throws through 0x08B5A9FC) answers a question through
// its vtable slot 0x18. Unless the holder answers yes AND the stream is in the "converting" mode (flag 0x10 of +0x2C)
// AND the byte at +0x81 is clear, the characters go through the buffered writer 0x08C73160(stream, text, count) and
// its result is returned.
// In the converting mode the writable room is min(0x400, free) where free is the span +0x14..+0x18 (or, with the byte at
// +0x82 clear and the word at +0x7C >= 2, that word - 1). A count below that room is buffered as above. Otherwise the
// characters, together with the pending ones between +0x10 and +0x14, go through the codec writer 0x08B617E4 (a0 =
// stream + 0x24 locale slot, a1 = pending start, a2 = pending size, a3 = text, t0 = count). When it did not accept
// everything, the answer is how many of the new characters it took (0 when it took fewer than the pending ones); when it
// did, the buffer pointers +4 / +8 / +0xC are reset to the word at +0x78 and the pending span is reset (+0x10 /
// +0x14 = +0x78, +0x18 = +0x78 + (+0x7C) - 1 and the byte at +0x82 = 1 when +0x7C >= 2 in the converting mode, otherwise
// all three zero and the byte at +0x82 = 1), and the answer is again the count of new characters accepted.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C77F9C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kBufferedWrite = 0x08C73160u;
constexpr u32 kCodecWrite = 0x08B617E4u;
constexpr u32 kThrow = 0x08B5A9FCu;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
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

}  // namespace
}  // namespace big_08C77F9C
}  // namespace gt::game

