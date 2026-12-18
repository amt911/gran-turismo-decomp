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

void func_089841D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    put(rt, text, kEmptyStringRep + 0xCu);
    ctx.gpr[2] = kEmptyStringRep + 0xCu;
    (void)call(rt, ctx, kReadToken, {source, text});
    u32 token = call(rt, ctx, kReadToken, {source, text});
    while (token != kEndOfInput && token != kCloseBrace) {
        const u32 handler = word(rt, self + 0xCu);
        const u32 handled = call_indirect(rt, ctx, word(rt, word(rt, handler) + 8u), {handler, source, text});
        if (handled == 0u) (void)call(rt, ctx, kSkipToken, {source, 0u});
        token = call(rt, ctx, kReadToken, {source, text});
    }
    const u32 chars = word(rt, text);
    const u32 rep = chars - 0xCu;
    if (rep != kEmptyStringRep) {
        const s32 before = static_cast<s32>(call(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}));
        if (before <= 0) (void)call(rt, ctx, kStringRepDestroy, {rep, frame.at(0u)});
    }
}

} // namespace
} // namespace big_089841D0
} // namespace gt::game

GT_DECOMP(0x089841D0u, gt::game::big_089841D0::func_089841D0, gt::ReturnKind::Word);
