// Big function 0x0899000C (a0 = this): bit 14 of word(this + 0xE0) is taken out and kept, the words at +0x220 and +0x224
// cleared, the block at +0x4A8..+0x4C0 zeroed (the word +0x4B4 is 1), the bytes at +0x1F4 and +0x166 set to 1, +0x168
// and +0x16C cleared, this + 0x120 gets 1 and 0x40000 is ORed into +0xE0. Then the 0x80 slots from this + 0x228 are each
// assigned the empty std::string (0x08B855E0 with a temporary holding the empty rep's characters at sp + 4); the
// temporary's rep is then released (0x08B60804(word - 4, -1) and 0x08B8542C(word - 0xC, sp) when it answers <= 0, the
// empty rep 0x08D74FD0 skipped). Bit 14 comes back at the end. v0 = the word it stores there.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0899000C {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kEmptyStringChars = 0x08D74FDCu;  // rep + 0xC
constexpr u32 kStringAssign = 0x08B855E0u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;

void func_0899000C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 flags = word(rt, self + 0xE0u);
    const u32 saved_bit = (flags >> 14) & 1u;
    put(rt, self + 0xE0u, flags & ~(1u << 14));
    put(rt, self + 0x220u, 0u);
    put(rt, self + 0x224u, 0u);
    put(rt, self + 0x4A8u, 0u);
    put(rt, self + 0x4ACu, 0u);
    put(rt, self + 0x4B0u, 0u);
    put(rt, self + 0x4B4u, 1u);
    put(rt, self + 0x4B8u, 0u);
    put(rt, self + 0x4BCu, 0u);
    rt.memory().store8(self + 0x4C0u, 0u);
    rt.memory().store8(self + 0x1F4u, 1u);
    rt.memory().store8(self + 0x168u, 0u);
    put(rt, self + 0x16Cu, 0u);
    rt.memory().store8(self + 0x166u, 1u);
    put(rt, self + 0x120u, 1u);
    put(rt, self + 0xE0u, word(rt, self + 0xE0u) | 0x00040000u);
    u32 slot = self + 0x228u;
    for (u32 index = 0u; index < 0x80u; ++index, slot += 4u) {
        put(rt, frame.at(4u), kEmptyStringChars);
        ctx.gpr[2] = call_guest(rt, ctx, kStringAssign, {slot, frame.at(4u)});
        const u32 chars = word(rt, frame.at(4u));
        if (chars - 0xCu != kEmptyStringRep) {
            ctx.gpr[2] = call_guest(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[2] = call_guest(rt, ctx, kStringRepDestroy, {chars - 0xCu, frame.at(0u)});
            }
        }
    }
    const u32 final_flags = (word(rt, self + 0xE0u) & ~(1u << 14)) | (saved_bit << 14);
    put(rt, self + 0xE0u, final_flags);
    ctx.gpr[2] = final_flags;
}

} // namespace big_0899000C
} // namespace gt::game

GT_DECOMP(0x0899000Cu, gt::game::big_0899000C::func_0899000C, gt::ReturnKind::Word);
