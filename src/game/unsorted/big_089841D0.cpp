// Big function 0x089841D0 (a0 = the parser object, a1 = the character source): reads from the source into a temporary
// std::string until the token reader answers -1 or '}' (0x7D). Each token other than those two is offered to the parser's
// handler (the object at +0xC, virtual slot 8: handler(source, text)); when the handler declines (answers 0) the source is
// told to skip it (0x0898682C(source, 0)). The temporary starts as the shared empty string and is released at the end
// (the shared empty rep at 0x08D74FD0 is left alone; otherwise the count at chars-4 drops through 0x08B60804 and the last
// reference frees the rep with 0x08B8542C). The first reader call is made twice, as the original's loop is entered past
// its first test. Returns the last call's v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089841D0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kReadToken = 0x08987A74u;       // (source, text *): the next token, appended to the text
constexpr u32 kSkipToken = 0x0898682Cu;       // (source, 0)
constexpr u32 kExchangeAndAdd = 0x08B60804u;  // __exchange_and_add(int *, int): the value before
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kEndOfInput = 0xFFFFFFFFu;
constexpr u32 kCloseBrace = 0x7Du;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace
} // namespace big_089841D0
} // namespace gt::game

