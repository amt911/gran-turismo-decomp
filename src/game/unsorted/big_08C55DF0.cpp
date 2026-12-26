// 0x08C55DF0 (a0 = out flag byte, a1 = the istream, a2 = noskipws): the std::istream::sentry constructor. *out is
// cleared; the virtual-base ios record sits at stream + word(vtable - 0xC) (state word +0x14, flags +0xC, tie +0x70,
// streambuf +0x78, ctype facet +0x7C). With state good, the tied stream is flushed through 0x08C70238 and, unless
// noskipws is set or the skipws flag (0x1000) is clear, leading white space is consumed: the streambuf's get area
// (words +8 / +0xC) is read through the next-character cursor, its underflow (vtable +0x24) and uflow (vtable +0x28)
// answer when the area is exhausted, and the facet's table (word +0x18, one byte per character, bit 8 = space) says
// which characters are white space. End of file while skipping adds eofbit (2) to the state. A state that is not
// good (or eof seen) ends with a tail call to 0x08C54CFC (the record, state | bits | 4: ios::clear); otherwise *out = 1
// and v0 = 1. A null facet throws bad_cast through 0x08B5A9FC: a plain call, then return (it never returns).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C55DF0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kFlushTied = 0x08C70238u;
constexpr u32 kSetState = 0x08C54CFCu;
constexpr u32 kThrowBadCast = 0x08B5A9FCu;
constexpr u32 kEof = 0xFFFFFFFFu;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` with a0 = object.
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], {object});
}
inline bool is_space(Runtime &rt, u32 table, u32 character) {
    const u32 flags = rt.memory().load8(word(rt, table + 0x18u) + (character & 0xFFu));
    return ((static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(flags)))) & 8u) != 0u;
}

} // namespace
} // namespace big_08C55DF0
} // namespace gt::game

#define BIG_08C55DF0(address, name, kind) GT_DECOMP(address, gt::game::big_08C55DF0::name, gt::ReturnKind::kind)
