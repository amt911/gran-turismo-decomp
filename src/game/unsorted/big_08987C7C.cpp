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

} // namespace
} // namespace big_08987C7C
} // namespace gt::game

