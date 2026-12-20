// Big function 0x08987C7C (a0 = the character stream the tokenizer 0x08987A74 reads, a1 = the float to fill): reads one token with a
// fresh std::string as its text and, when the token is the number kind 0x101, converts the text to a float into *a1.
//   * the std::string (the libstdc++ copy-on-write one) starts as the shared empty rep (0x08D74FD0, characters at +0xC), held in the
//     frame at +4; the tokenizer may replace it with its own rep;
//   * token 0x101: 0x08B77BF4 turns the characters into a double (v0:v1), 0x08B71EC8 narrows it to a float, stored at *a1; the result
//     of the function is 1 then, else 0;
//   * the string is released like ~std::string: a rep other than the shared empty one loses a reference (0x08B60804 exchange-and-add
//     of -1 on the count at chars - 4) and is destroyed (0x08B8542C, allocator slot = the frame's start) when that was the last one.
// v0 is the number flag.
#include "decomp_registry.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_08987C7C {
namespace {

using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;    // the shared empty rep
constexpr u32 kNextToken = 0x08987A74u;         // (stream, std::string *text): the token kind
constexpr u32 kStringToDouble = 0x08B77BF4u;    // (chars): the double in v0:v1
constexpr u32 kDoubleToFloat = 0x08B71EC8u;     // (low, high): the float in f0
constexpr u32 kExchangeAndAdd = 0x08B60804u;    // (int *, int): the old value
constexpr u32 kStringRepDestroy = 0x08B8542Cu;  // (rep, allocator *)
constexpr u32 kNumberToken = 0x101u;

void func_08987C7C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 stream = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 text = frame.at(4u);
    rt.memory().store32(text, kEmptyStringRep + 0xCu);
    const u32 token = call_guest(rt, ctx, kNextToken, {stream, text}, {}).v0;
    u32 is_number = 0u;
    if (token == kNumberToken) {
        is_number = 1u;
        const GuestResult number = call_guest(rt, ctx, kStringToDouble, {rt.memory().load32(text)}, {});
        const GuestResult narrowed = call_guest(rt, ctx, kDoubleToFloat, {number.v0, number.v1}, {});
        rt.memory().store32(out, std::bit_cast<u32>(narrowed.f0));
    }
    const u32 chars = rt.memory().load32(text);
    const u32 rep = chars - 0xCu;
    if (rep != kEmptyStringRep) {
        const std::int32_t old = static_cast<std::int32_t>(call_guest(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}, {}).v0);
        if (old <= 0) call_guest(rt, ctx, kStringRepDestroy, {rep, frame.at(0u)}, {});
    }
    ctx.gpr[2] = is_number;
}

} // namespace
} // namespace big_08987C7C
} // namespace gt::game

GT_DECOMP(0x08987C7Cu, gt::game::big_08987C7C::func_08987C7C, gt::ReturnKind::Word);
